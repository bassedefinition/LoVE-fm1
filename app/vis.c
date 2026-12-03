/* SPDX-License-Identifier: GPL-3.0-only
 * The visualiser (vis.h): six full-screen pictures of what LoVE plays (3.3.6: Sam's six of the twelve). vis_frame works a picture out once
 * (the wave caught on a rising edge, its spectrum, the meters, what moves); vis_draw draws it into each tile.
 * Written for this project. */
#include "vis.h"
#include "gfx.h"
#include "ui.h"
#include "../engine/engine.h"

const char *const vis_name[VIS_N] = { "OSCILLOSCOPE", "LoVE", "WIRES", "VU METERS", "SPECTRUM", "LCD" };
enum { VS_SCOPE, VS_LOVE, VS_WIRES, VS_VU, VS_SPEC, VS_LCD };
/* (3.3.6) a style kept by 3.0 to 3.3.5 (twelve): its place now, the oscilloscope for the six taken out */
const uint8_t vis_from12[12] = { VS_SCOPE, VS_SPEC, VS_SCOPE, VS_SCOPE, VS_VU, VS_SCOPE, VS_SCOPE, VS_LCD, VS_SCOPE, VS_SCOPE, VS_WIRES, VS_LOVE };
#define NB 40                               /* the spectrum's bands: 40 Hz .. 10 kHz, by octave thirds or so */
#define MAGIC 0x56495333u
static const uint8_t EDGE[NB + 1] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 26,
                                      29, 34, 39, 44, 51, 58, 67, 77, 88, 101, 116, 134, 153, 176, 202, 232 };

typedef struct {
    uint32_t magic, t;
    uint8_t style, kick, hit[5], fl[5];
    int16_t re[512], im[512];
    int8_t l[512], r[512];                  /* the ring, oldest first */
    uint8_t band[NB];
    uint8_t sc[240];                        /* the scope's rows */
    int16_t cap[NB], capv[NB], vu[7], pk[7], pkt[7];
    int32_t scale;
    int16_t wa[5]; uint8_t wn[5], lv[5], mix;
} vis_mem;
_Static_assert(sizeof(vis_mem) <= VIS_MEM, "the visualiser's memory");
static vis_mem *M;
static vis_in I;

/* sin of a (1024 a turn), Q15: the engine's table (engine/common.c, filled at the start) */
#define isin(a) ((int)gb_sine[(a) & 1023])
#define icos(a) isin((a) + 256)
static int db8f(float a)                    /* an amplitude -> 0..255 over 54 dB */
{
    if (!(a > 0.002f)) return 0;
    union { float f; uint32_t u; } x = { a };
    int lg16 = (int)((x.u >> 23) & 255) * 16 - 127 * 16 + (int)((x.u >> 19) & 15);   /* log2 x 16 */
    int v = 255 + lg16 * 255 / (9 * 16);    /* (6 dB a log2: 54 dB is 9) */
    return v < 0 ? 0 : v > 255 ? 255 : v;
}
static int lg16u(uint32_t p)                /* log2 x 16 of a power */
{
    if (!p) return 0;
    int b = 31 - __builtin_clz(p);
    return b * 16 + (int)((b >= 4 ? p >> (b - 4) : p << (4 - b)) & 15);
}
/* colours */
#define BG (ui_pal.bg)
#define TXT (ui_pal.txt)
#define DIM (ui_pal.dim)
static uint16_t ramp(const uint16_t *st, int n, int v)   /* v 0..255 along n stops */
{
    int s = v * (n - 1), i = s >> 8; if (i >= n - 1) return st[n - 1];
    return gfx_mix(st[i], st[i + 1], (unsigned)((s & 255) >> 3));
}
static uint16_t hot(int v) { const uint16_t st[5] = { I.col[0], I.col[1], I.col[2], I.col[3], RGB(255, 70, 70) };   /* (LoVE: the 4 tracks' colours, then red) */ return ramp(st, 5, v); }
static int amp(void) { int lv = 0; for (int i = 0; i < 5; i++) if (M->lv[i] > lv) lv = M->lv[i]; return lv > M->mix ? lv : M->mix; }

/* ---------------------------------------------------------------- once a picture */
static void fft(void)                       /* 512 points, in place, scaled by 1/512 */
{
    int16_t *re = M->re, *im = M->im;
    for (int i = 1, j = 0; i < 512; i++) {
        int b = 256; for (; j & b; b >>= 1) j ^= b; j |= b;
        if (i < j) { int16_t t = re[i]; re[i] = re[j]; re[j] = t; t = im[i]; im[i] = im[j]; im[j] = t; }
    }
    for (int len = 2; len <= 512; len <<= 1) {
        int h = len >> 1, st = 1024 / len;
        for (int k = 0; k < h; k++) {
            int wr = icos(k * st), wi = -isin(k * st);
            for (int i = k; i < 512; i += len) {
                int j = i + h, tr = (re[j] * wr - im[j] * wi) >> 15, ti = (re[j] * wi + im[j] * wr) >> 15;
                re[j] = (int16_t)((re[i] - tr) >> 1); im[j] = (int16_t)((im[i] - ti) >> 1);
                re[i] = (int16_t)((re[i] + tr) >> 1); im[i] = (int16_t)((im[i] + ti) >> 1);
            }
        }
    }
}
static void reset(void)
{
    uint8_t *p = (uint8_t *)M; for (uint32_t i = 0; i < sizeof *M; i++) p[i] = 0;
    M->magic = MAGIC; M->style = I.style; M->scale = 40;
    for (int i = 0; i < 5; i++) M->hit[i] = I.hit[i];
    M->kick = I.kick;
}
void vis_frame(uint8_t *mem, const vis_in *in)
{
    M = (vis_mem *)mem; I = *in;
    if (M->magic != MAGIC || M->style != I.style) reset();
    vis_mem *m = M; m->t++;
    for (int i = 0; i < VIS_RING; i++) { int k = (I.w + i) & (VIS_RING - 1); m->l[i] = I.ring[k]; m->r[i] = I.ring[VIS_RING + k]; }
    int mx = 0; for (int i = 0; i < VIS_RING; i++) { int a = m->l[i] < 0 ? -m->l[i] : m->l[i], b = m->r[i] < 0 ? -m->r[i] : m->r[i]; if (a > mx) mx = a; if (b > mx) mx = b; }
    m->mix = (uint8_t)db8f((float)mx * (1.0f / 127.0f));
    for (int i = 0; i < 5; i++) {
        m->lv[i] = (uint8_t)db8f(I.lvl[i]);
        if (I.hit[i] != m->hit[i]) { m->hit[i] = I.hit[i]; m->fl[i] = 255; m->wa[i] = (int16_t)(400 + I.vel[i] * 5); m->wn[i] = (uint8_t)(1 + I.note[i] % 4); }
        else m->fl[i] = (uint8_t)(m->fl[i] * 7 / 8);
    }
    m->kick = I.kick;
    switch (I.style) {
    case VS_SCOPE: {                        /* the wave, still: caught on a rising edge */
        int st = 0;
        for (int i = 1; i < VIS_RING - 240; i++) if (m->l[i - 1] + m->r[i - 1] < 0 && m->l[i] + m->r[i] >= 0) { st = i; if (i > 40) break; }
        int want = mx < 3 ? 40 : mx * 2; m->scale += (want - m->scale) / 4; if (m->scale < 8) m->scale = 8;
        for (int x = 0; x < 240; x++) { int v = 120 - (m->l[st + x] + m->r[st + x]) * 92 / m->scale; m->sc[x] = (uint8_t)(v < 2 ? 2 : v > 237 ? 237 : v); }
        break; }
    case VS_SPEC: {                         /* the spectrum */
        for (int i = 0; i < 512; i++) { int w = (32767 - icos(i * 2)) >> 1; m->re[i] = (int16_t)(((m->l[i] + m->r[i]) * 128 * w) >> 15); m->im[i] = 0; }
        fft();
        for (int b = 0; b < NB; b++) {
            uint32_t p = 0; for (int k = EDGE[b]; k < EDGE[b + 1]; k++) { uint32_t q = (uint32_t)(m->re[k] * m->re[k] + m->im[k] * m->im[k]); if (q > p) p = q; }
            int v = (lg16u(p) - 212) * 255 / 200 + b * 3 / 2; m->band[b] = (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v);
            if (m->band[b] >= m->cap[b]) { m->cap[b] = m->band[b]; m->capv[b] = 0; } else { m->capv[b] += 2; m->cap[b] -= m->capv[b]; if (m->cap[b] < 0) m->cap[b] = 0; }
        }
        break; }
    case VS_VU: {                           /* the meters: each track, the mix's two sides */
        int l = 0, r = 0; for (int i = 0; i < VIS_RING; i++) { int a = m->l[i] < 0 ? -m->l[i] : m->l[i], b = m->r[i] < 0 ? -m->r[i] : m->r[i]; if (a > l) l = a; if (b > r) r = b; }
        int v[7] = { m->lv[0], m->lv[1], m->lv[2], m->lv[3], m->lv[4], db8f((float)l / 127.0f), db8f((float)r / 127.0f) };
        for (int i = 0; i < 7; i++) {
            m->vu[i] = (int16_t)(v[i] > m->vu[i] ? v[i] : m->vu[i] - 9 > v[i] ? m->vu[i] - 9 : v[i]);
            if (v[i] >= m->pk[i]) { m->pk[i] = (int16_t)v[i]; m->pkt[i] = 40; } else if (m->pkt[i]) m->pkt[i]--; else if (m->pk[i] > 4) m->pk[i] -= 4; else m->pk[i] = 0;
        }
        break; }
    case VS_WIRES:                          /* WIRES: each string dies away */
        for (int i = 0; i < 5; i++) m->wa[i] = (int16_t)(m->wa[i] * 29 / 32);
        break;
    default: break;
    }
}

/* ---------------------------------------------------------------- the six pictures */
static void seg7(int x, int y, int w, int h, int d, uint16_t on, uint16_t off)   /* a digit (d < 0: blank, 10: '-') */
{
    static const uint8_t S[11] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x40 };
    int m = d >= 0 && d <= 10 ? S[d] : 0, t = w / 5 > 2 ? w / 5 : 2, hh = h / 2;
    const int R[7][4] = { { t, 0, w - 2 * t, t }, { w - t, t, t, hh - t }, { w - t, hh, t, hh - t }, { t, h - t, w - 2 * t, t },
                          { 0, hh, t, hh - t }, { 0, t, t, hh - t }, { t, hh - t / 2, w - 2 * t, t } };
    for (int s = 0; s < 7; s++) gfx_rfill(x + R[s][0], y + R[s][1], R[s][2], R[s][3], t / 2, (m >> s) & 1 ? on : off);
}
static void scope(void)
{
    for (int y = 30; y < 240; y += 30) gfx_fill(0, y, 240, 1, ui_pal.panel);
    gfx_fill(0, 120, 240, 1, ui_pal.line);
    uint16_t c = hot(amp()), g = gfx_mix(BG, c, 9);
    for (int x = 1; x < 240; x++) { gfx_line((x - 1) * 16, M->sc[x - 1] * 16 + 24, x * 16, M->sc[x] * 16 + 24, g); gfx_line((x - 1) * 16, M->sc[x - 1] * 16 - 24, x * 16, M->sc[x] * 16 - 24, g); }
    for (int x = 1; x < 240; x++) { gfx_line((x - 1) * 16, M->sc[x - 1] * 16, x * 16, M->sc[x] * 16, c); gfx_line((x - 1) * 16, M->sc[x - 1] * 16 + 10, x * 16, M->sc[x] * 16 + 10, c); }
}
static void spectrum(void)
{
    for (int b = 0; b < NB; b++) {
        int x = b * 6, h = M->band[b] * 200 / 255, ct = M->cap[b] * 200 / 255;
        if (!gfx_visible(x, 30, 6, 210)) continue;
        for (int y = 0; y < h; y += 4) gfx_fill(x, 236 - y - 3, 5, 3, hot(y * 255 / 200));
        gfx_fill(x, 236 - ct - 2, 5, 2, TXT);
    }
}
static void vu(void)
{
    static const char *const N[7] = { "1", "2", "3", "4", "", "L", "R" };   /* (LoVE: the 4 tracks, then the mix; SLOOP's 5th gone) */
    for (int i = 0; i < 7; i++) {
        if (i == 4) continue;
        int x = 8 + i * 32 - (i >= 5 ? 22 : 0), w = 24; uint16_t tc = i < 4 ? I.col[i] : TXT;
        if (!gfx_visible(x, 30, w, 210)) continue;
        int lit = M->vu[i] * 36 / 255, pk = M->pk[i] * 36 / 255;
        for (int s = 0; s < 36; s++) {
            uint16_t c = s >= 33 ? RGB(255, 60, 60) : s >= 27 ? RGB(255, 210, 60) : tc;
            gfx_rfill(x, 212 - s * 5, w, 4, 1, s < lit ? c : s == pk && pk ? TXT : gfx_mix(BG, c, 4));
        }
        gfx_text_c(&font_s, x + w / 2, 222, N[i], tc);
    }
    static const char *const D[4] = { "0", "-6", "-12", "-24" }; static const uint8_t S[4] = { 36, 32, 28, 20 };
    for (int i = 0; i < 4; i++) gfx_text_r(&font_s, 238, 212 - S[i] * 5 + 2, D[i], DIM);
}
static void lcd(void)
{
    uint16_t on = gfx_mix(I.col[1], TXT, 8), off = gfx_mix(BG, on, 3);
    gfx_rfill(6, 30, 228, 204, 8, gfx_mix(BG, on, 2));
    int v = I.bpm10; int d[4] = { v / 1000 % 10, v / 100 % 10, v / 10 % 10, v % 10 };
    for (int i = 0; i < 4; i++) seg7(18 + i * 52 + (i == 3 ? 6 : 0), 44, 40, 74, i == 0 && !d[0] ? -1 : d[i], on, off);
    gfx_rfill(172, 112, 6, 6, 2, on);
    gfx_text(&font_s, 18, 124, "BPM", on);
    int bar = I.bar + 1; int bd[3] = { bar / 100 % 10, bar / 10 % 10, bar % 10 };
    for (int i = 0; i < 3; i++) seg7(120 + i * 22, 126, 16, 28, (i < 2 && bar < (i ? 10 : 100)) ? -1 : bd[i], on, off);
    seg7(192, 126, 16, 28, (I.beat & 3) + 1, on, off); gfx_rfill(186, 150, 4, 4, 1, on);
    for (int t = 0; t < 4; t++) { int y = 168 + t * 15, lit = M->lv[t] * 24 / 255;   /* (LoVE: 4 tracks) */
        gfx_rfill(16, y, 8, 8, 2, I.col[t]);
        for (int s = 0; s < 24; s++) gfx_fill(30 + s * 8, y, 6, 8, s < lit ? (s >= 21 ? RGB(255, 80, 60) : on) : off); }
}
static void wires(void)
{
    int ph = (int)(M->t * 90);
    for (int i = 0; i < 4; i++) {                       /* (LoVE: a wire a track, 4) */
        int y0 = 60 + i * 44, a = M->wa[i], n = M->wn[i] ? M->wn[i] : 1, sw = a * icos(ph * (n + 1) / 2) >> 15;
        gfx_rfill(4, y0 - 4, 8, 8, 2, DIM); gfx_rfill(228, y0 - 4, 8, 8, 2, DIM);
        int px = 12 * 16, py = y0 * 16;
        for (int s = 1; s <= 32; s++) { int x = 12 * 16 + s * 216 * 16 / 32, y = y0 * 16 + (sw * isin(s * 512 * n / 32) >> 15) * 30 / 1000 * 16;
            gfx_line(px, py, x, y, I.col[i]); gfx_line(px, py + 16, x, y + 16, gfx_mix(BG, I.col[i], 12)); px = x; py = y; }
    }
}
/* ---------------------------------------------------------------- (LoVE) the heart: LoVE's mark (the charte: rose
 * #FF4FB0 after the wordmark), two discs and a triangle, anti-aliased; the start's animation and the visualiser LoVE.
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
/* the visualiser LoVE: the heart beating with the mix, the four tracks' levels under it in their colours */
static void love(void)
{
    float a = (float)amp() * (1.0f / 255.0f);
    heart(120.0f, 78.0f, 30.0f + 9.0f * a, gfx_mix(BG, ROSE, 20u + (unsigned)(12.0f * a)));
    for (int k = 0; k < 4; k++) { int h = 4 + (int)M->lv[k] * 40 / 255; gfx_fill(58 + 34 * k, 210 - h, 22, h, I.col[k]); }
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
void vis_draw(void)
{
    gfx_fill(0, 0, GFX_W, GFX_H, BG);
    if (!M || M->magic != MAGIC) return;
    switch (I.style) {
    case VS_SCOPE: scope(); break; case VS_SPEC: spectrum(); break; case VS_VU: vu(); break;
    case VS_LCD: lcd(); break; case VS_WIRES: wires(); break; default: love(); break;
    }
    if (I.name && gfx_visible(20, 2, 200, 26)) {
        gfx_rfill(20, 2, 200, 24, 8, ui_pal.panel2);
        gfx_text_c(&font_s, 120, 8, vis_name[I.style < VIS_N ? I.style : 0], TXT);
    }
}
