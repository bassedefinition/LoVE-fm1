/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's heart (vis.h): the start's title screen and the heart the pages show, one pixel art for both (Loup,
 * 2026-12-07: "la DA du cœur de l'allumage et du cœur des menus doit être unifiée"). Written for this project. */
#include "vis.h"
#include "gfx.h"
#include "ui.h"
#include "logo_px.h"

#define ROSE RGB(255, 79, 176)
#define WH   RGB(255, 255, 255)
/* ---------------------------------------------------------------- the heart: 13 x 12 blocks of p px, its tones
 * 1 outline, 2 shade (bottom right), 3 body, 4 light, 5 shine (top left), as a 16-bit console sprite */
static const char HT[12][14] = {
    "..111...111..", ".14431.14331.", "1455331433331", "1453333333321", "1433333333321", "1333333333221",
    ".13333333221.", "..133333221..", "...1333221...", "....13321....", ".....121.....", "......1......" };
void vis_pxheart(int cx, int y0, int p, uint16_t c, uint16_t bg, unsigned lvl, int sweep, unsigned in)
{
    int x0 = cx - 13 * p / 2;
    if (!gfx_visible(x0, y0, 13 * p, 12 * p)) return;
    uint16_t body = gfx_mix(bg, c, lvl), T[6];
    T[1] = gfx_mix(bg, body, 11u); T[2] = gfx_mix(bg, body, 22u); T[3] = body; T[4] = gfx_mix(body, WH, 10u); T[5] = gfx_mix(body, WH, 24u);
    for (int r = 0; r < 12; r++) for (int k = 0; k < 13; k++) {
        int t = HT[r][k] - '0'; if (t <= 0) continue;
        if (in < 32u && ((unsigned)(r * 7 + k * 13 + (r * k) % 5) * 37u % 32u) >= in) continue;   /* (the start: the blocks come in, scattered) */
        uint16_t col = T[t];
        int d = k + r / 2 - sweep; if (t >= 2 && d >= 0 && d < 3) col = gfx_mix(col, WH, d == 1 ? 22u : 12u);   /* a light passing over it */
        gfx_fill(x0 + k * p, y0 + r * p, p, p, col);
    }
}
/* the sparks round it, on a beat */
void vis_sparks(int cx, int cy, int d, int q, uint16_t c)
{
    static const int8_t DX[4] = { -1, 1, -1, 1 }, DY[4] = { -1, -1, 1, 1 };
    for (int k = 0; k < 4; k++) gfx_fill(cx + DX[k] * d - q / 2, cy + DY[k] * d * 3 / 5 - q / 2, q, q, c);
}
static float ease(float x) { x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; return 1.0f - (1.0f - x) * (1.0f - x) * (1.0f - x); }
static float back(float x) { x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; float c = 1.7f; return 1.0f + (c + 1.0f) * (x - 1.0f) * (x - 1.0f) * (x - 1.0f) + c * (x - 1.0f) * (x - 1.0f); }
/* ---------------------------------------------------------------- the title (tools/mklogo.py), 2 x 2 px a pixel,
 * stretched in from its middle line (s 0..1), a light passing over it at column sw (in its own pixels) */
static void logo(int x0, int cy, float s, int sw)
{
    if (s <= 0.02f) return;
    int y = 0, x = 0;
    for (unsigned i = 0; i < sizeof LOGO_RLE; i++) {
        int c = LOGO_RLE[i] >> 4, n = (LOGO_RLE[i] & 15) + 1;
        while (n > 0) {
            int m = LOGO_W - x < n ? LOGO_W - x : n;
            if (c) {
                int yt = cy + (int)((float)(2 * y - LOGO_H) * s), yb = cy + (int)((float)(2 * y + 2 - LOGO_H) * s);
                if (yb > yt) {
                    int a = sw + y / 2, b = a + 5;          /* the light: a slanted band, as the letters */
                    for (int j = x; j < x + m; ) {
                        int lit = j >= a && j < b, e = lit ? (b < x + m ? b : x + m) : j < a ? (a < x + m ? a : x + m) : x + m;
                        gfx_fill(x0 + 2 * j, yt, 2 * (e - j), yb - yt, lit && c > 2 ? gfx_mix(LOGO_PAL[c], WH, 20u) : LOGO_PAL[c]);
                        j = e;
                    }
                }
            }
            x += m; n -= m; if (x == LOGO_W) { x = 0; y++; }
        }
    }
}
static void glint(int x, int y, unsigned a)          /* a star of light, 4 points */
{
    uint16_t c = gfx_mix(0, WH, a), d = gfx_mix(0, ROSE, a);
    gfx_fill(x - 1, y - 1, 2, 2, c); gfx_fill(x - 5, y - 1, 4, 2, d); gfx_fill(x + 1, y - 1, 4, 2, d); gfx_fill(x - 1, y - 5, 2, 4, d); gfx_fill(x - 1, y + 1, 2, 4, d);
}
/* the start (vis_splash_draw for ms since the start), a title screen: the heart comes in block by block, the title
 * stretches open under it, a light runs over both, the heart beats once with its sparks, two glints on the title;
 * the tracks' four colours under it, a city at night at the foot */
static uint32_t SPL_MS; static const char *SPL_VER; static uint16_t SPL_COL[5];
void vis_splash(uint32_t ms, const char *ver, const uint16_t *col) { SPL_MS = ms; SPL_VER = ver; for (int k = 0; k < 5; k++) SPL_COL[k] = col[k]; }
void vis_splash_draw(void)
{
    gfx_fill(0, 0, GFX_W, GFX_H, 0);
    float t = (float)SPL_MS * 0.001f;
    if (gfx_visible(0, 204, GFX_W, 36)) {            /* the city: blocks of a seeded height, lit windows in the tracks' colours */
        uint32_t h = 0x4C6F5645u;
        for (int x = 0; x < GFX_W; ) {
            h = h * 1103515245u + 12345u; int w = 10 + (int)(h >> 27), top = 212 + (int)((h >> 20) & 15);
            gfx_fill(x, top, w - 1, GFX_H - top, RGB(26, 8, 30));
            for (int wy = top + 4; wy < GFX_H - 3; wy += 5) for (int wx = x + 2; wx < x + w - 3; wx += 4) {
                h = h * 1103515245u + 12345u;
                if ((h >> 28) == 0) gfx_fill(wx, wy, 2, 2, gfx_mix(0, SPL_COL[(h >> 24) & 3], (t * 3.0f > (float)((h >> 16) & 7)) ? 12u : 0u));
            }
            x += w;
        }
    }
    float sw = (t - 1.0f) * 90.0f;                      /* the light: over the heart, then the title */
    float b = 1.0f - (t - 1.45f) / 0.18f * ((t - 1.45f) < 0.0f ? -1.0f : 1.0f);   /* (the beat: up and down in 0.36 s) */
    unsigned in = t < 0.5f ? (unsigned)(t * 64.0f) : 32u;
    int p = b > 0.4f ? 8 : 7;
    vis_pxheart(120, 10 + (7 - p) * 6, p, ROSE, 0, 32u, (int)(sw / (float)p) - 4, in);
    if (b > 0.0f) vis_sparks(120, 50, 72, 6, gfx_mix(0, ROSE, (unsigned)(32.0f * b)));
    logo(120 - LOGO_W, 146, back((t - 0.4f) / 0.45f), (int)(sw * 0.5f) - 70);
    if (t > 1.6f) { float g = (t - 1.6f) * 3.0f; unsigned a = (unsigned)(32.0f * (g < 1.0f ? g : g < 2.0f ? 2.0f - g : 0.0f)); if (a) glint(46, 110, a);
                    g = (t - 1.9f) * 3.0f; a = g > 0.0f ? (unsigned)(32.0f * (g < 1.0f ? g : g < 2.0f ? 2.0f - g : 0.0f)) : 0u; if (a) glint(206, 112, a); }
    for (int k = 0; k < 4; k++) { float r = ease((t - 0.8f - 0.1f * (float)k) / 0.3f); if (r > 0.0f) gfx_fill(64 + 29 * k, 194, (int)(25.0f * r), 3, SPL_COL[k]); }
    if (SPL_VER && t > 1.6f) gfx_text_c(&font_s, 120, 222, SPL_VER, gfx_mix(0, RGB(150, 150, 160), (unsigned)(t > 2.0f ? 32.0f : (t - 1.6f) * 80.0f)));
}
