/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's heart (vis.h): the start's animation and the heart the pages show. (The visualiser HOME opened on TRACKS,
 * oscilloscope and the rest, is gone: Loup, 2026-12-04, it made the sound stutter and told nothing useful.)
 * Written for this project. */
#include "vis.h"
#include "gfx.h"
#include "ui.h"

/* ---------------------------------------------------------------- (LoVE) the heart: LoVE's mark (the charte: rose
 * #FF4FB0 after the wordmark), two discs and a triangle, anti-aliased; the start's animation and the pages' heart.
 * (SLOOP's sailboat logo and its "sloop" word, 3.1.6, are gone with it) */
#define LW RGB(242, 242, 242)
#define ROSE RGB(255, 79, 176)
static void heart(float cx, float cy, float r, uint16_t col)
{
    if (r < 1.0f) return;
    int ri = (int)(r + 0.5f);
    gfx_disc((int)(cx - 0.72f * r + 0.5f), (int)(cy + 0.5f), ri, col); gfx_disc((int)(cx + 0.72f * r + 0.5f), (int)(cy + 0.5f), ri, col);
    float yt = cy + 0.6f * r, yb = cy + 2.05f * r, hw = 1.54f * r;   /* the point: a triangle under the lobes, its sides tangent to them */
    int tx, ty, tw, th; gfx_tile(&tx, &ty, &tw, &th);
    int y0 = (int)yt, y1 = (int)yb + 1; if (y0 < ty) y0 = ty; if (y1 > ty + th) y1 = ty + th;
    for (int y = y0; y < y1; y++) {
        float w = hw * (yb - ((float)y + 0.5f)) / (yb - yt); if (w <= 0.0f) continue;
        int x0 = (int)(cx - w) - 1, x1 = (int)(cx + w) + 2; if (x0 < tx) x0 = tx; if (x1 > tx + tw) x1 = tx + tw;
        for (int x = x0; x < x1; x++) { float d = (float)x + 0.5f - cx; if (d < 0.0f) d = -d; float c = w - d + 0.5f;
            if (c >= 1.0f) gfx_fill_a(x, y, col, 32u); else if (c > 0.0f) gfx_fill_a(x, y, col, (unsigned)(c * 32.0f)); }
    }
}
void vis_heart(float cx, float cy, float r, uint16_t col) { heart(cx, cy, r, col); }
static float ease(float x) { x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; return 1.0f - (1.0f - x) * (1.0f - x) * (1.0f - x); }
static float back(float x) { x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x; float c = 1.7f; return 1.0f + (c + 1.0f) * (x - 1.0f) * (x - 1.0f) * (x - 1.0f) + c * (x - 1.0f) * (x - 1.0f); }
/* "LoVE": L, o and E white, the V rose, as the editor's wordmark; centred on cx, its top at y; k 0..32: faded in */
static void wordmark(int cx, int y, unsigned k)
{
    int w = gfx_text_w(&font_l, "LoVE"), x = cx - w / 2;
    x = gfx_text(&font_l, x, y, "Lo", gfx_mix(0, LW, k)); x = gfx_text(&font_l, x, y, "V", gfx_mix(0, ROSE, k)); gfx_text(&font_l, x, y, "E", gfx_mix(0, LW, k));
}
/* the start (vis_splash_draw for ms since the start): the heart grows in, the wordmark fades in, the tracks' four
 * colours drawn in under it, then the heart beats once */
static uint32_t SPL_MS; static const char *SPL_VER; static uint16_t SPL_COL[5];
void vis_splash(uint32_t ms, const char *ver, const uint16_t *col) { SPL_MS = ms; SPL_VER = ver; for (int k = 0; k < 5; k++) SPL_COL[k] = col[k]; }
void vis_splash_draw(void)
{
    gfx_fill(0, 0, GFX_W, GFX_H, 0);
    float t = (float)SPL_MS * 0.001f, b = 1.0f - (t - 1.45f) / 0.18f * ((t - 1.45f) < 0.0f ? -1.0f : 1.0f);   /* (the beat: up and down in 0.36 s) */
    heart(120.0f, 64.0f, 28.0f * back((t - 0.05f) / 0.45f) * (1.0f + (b > 0.0f ? 0.16f * b : 0.0f)), ROSE);
    if (t > 0.45f) wordmark(120, 150, (unsigned)(32.0f * ease((t - 0.45f) / 0.5f)));
    for (int k = 0; k < 4; k++) { float r = ease((t - 0.8f - 0.1f * (float)k) / 0.3f); if (r > 0.0f) gfx_fill(64 + 29 * k, 198, (int)(25.0f * r), 4, SPL_COL[k]); }
    if (SPL_VER && t > 1.6f) gfx_text_c(&font_s, 120, 222, SPL_VER, gfx_mix(0, RGB(150, 150, 160), (unsigned)(t > 2.0f ? 32.0f : (t - 1.6f) * 80.0f)));
}
