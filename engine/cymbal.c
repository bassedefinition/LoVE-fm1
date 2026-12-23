/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup 2026-12-23) PULSE's hats and cymbals (cymbal.h). What a real cymbal does and one filtered oscillator can't:
 * its body (400-1000 Hz) is there for the stick then gone in 50 ms, its heart (3-7 kHz) swells then rings for seconds, its
 * top is gone first. So: a source with no pitch, six bands, each band its attack and its two decays (SHAPE: fitted to
 * recordings of real ones). The source: METAL, six squares sharing no harmonic; BRONZE, four
 * short delay lines that feed each other without loss (a Hadamard matrix): ~900 still, inharmonic modes for 8 adds a sample,
 * as peaky as a recorded cymbal's spectrum once a little noise lies under them */
#include "engine.h"
#include "lxr/love_lxr.h"
#include "cymbal.h"
#include "fastmath.h"

#define NB 6
#define NL 4
#define LINES 2048
#define CYM_SLOTS 3                                      /* 0: the hats (one pair of cymbals), 1 2: the cymbals */
typedef struct { int8_t db; uint8_t fast; uint16_t t1, t2; uint8_t atk; } band_shape;   /* dB; the fast decay's share /255; ms; ms/4 */
enum { SH_MHAT, SH_MOHAT, SH_MCYM, SH_HAT, SH_OHAT, SH_CRASH, SH_RIDE, SH_N };
#include "cymbal_shapes.h"
typedef struct { float a1, a2, a3, k, ic1, ic2, f, s, kf, ks, ka, g; } band;
typedef struct {
    band b[NB];
    float t1, t2, t3, tk, ti1, ti2;                      /* TONE's filter */
    float sq, rg, nz, drv, dn, hold, hc, y, clk, ck, kc, step, top, ktop, ly;
    uint32_t ph[6], inc[6], rnd, gen, cph;
    int16_t d[LINES]; uint16_t at[NL], end[NL], p[NL];   /* the lines, one after the other */
    uint8_t metal, type, open, live, click, tone; int8_t lane;
} cym;
static cym C[CYM_SLOTS];

int cym_wave_max(int m) { return m == LLXR_M_CYM ? CYM_W_RIDE : m == LLXR_M_HAT || m == LLXR_M_OHAT ? CYM_W_BRONZE : CYM_W_METAL - 1; }
static void svf_set(float *a1, float *a2, float *a3, float *kq, float f, float q)
{
    f = f > 18500.0f ? 18500.0f : f;
    float g = fm_tanf(GB_PI * f * GB_ISR), k = 1.0f / q;
    *kq = k; *a1 = 1.0f / (1.0f + g * (g + k)); *a2 = g * *a1; *a3 = g * *a2;
}
static void lines_set(cym *c, float scale)               /* the lines' lengths (a smaller cymbal: shorter), filled anew if they change */
{
    static const uint16_t LEN[NL] = { 409, 331, 593, 503 };   /* (LINES in all at the lowest) */
    uint32_t at = 0, r = 0x2545F491u;
    int same = 1;
    scale = scale < 0.35f ? 0.35f : scale > 1.11f ? 1.11f : scale;
    for (int i = 0; i < NL; i++) {
        uint32_t n = (uint32_t)((float)LEN[i] * scale) | 1u;
        if (c->at[i] != at || c->end[i] != at + n) same = 0;
        c->at[i] = (uint16_t)at; c->end[i] = (uint16_t)(at + n); at += n;
        if (!same) c->p[i] = c->at[i];
    }
    if (same) return;
    for (uint32_t i = 0; i < at; i++) { r ^= r << 13; r ^= r >> 17; r ^= r << 5; c->d[i] = (int16_t)((int32_t)r >> 19); }   /* (their energy never changes: 2400 rms, no clipping) */
}
GB_SMALL int cym_start(int model, const uint8_t *r, int lane, float semis, int dec, float vel, uint32_t *gen)
{
    static const float OCT[6] = { 0.0f, 0.5673f, 0.8483f, 1.3482f, 1.3950f, 1.9622f };   /* the 808's: 205.3 304.2 369.6 522.7 540 800 Hz */
    static const float FC[NB] = { 500.0f, 1050.0f, 2200.0f, 3900.0f, 6300.0f, 9800.0f }, FQ[NB] = { 1.2f, 1.2f, 1.4f, 1.4f, 1.4f, 0.9f };
    int metal = r[LLXR_WAVE] == CYM_W_METAL, hat = model != LLXR_M_CYM, i = 0;
    if (!hat) i = C[1].live && C[1].lane != lane && (C[2].lane == lane || !C[2].live || C[2].gen < C[1].gen) ? 2 : 1;
    cym *c = &C[i];
    static uint32_t hits;
    const band_shape *sh = SHAPE[hat ? (metal ? SH_MHAT : SH_HAT) + (model == LLXR_M_OHAT) : metal ? SH_MCYM : r[LLXR_WAVE] == CYM_W_RIDE ? SH_RIDE : SH_CRASH];
    if (!c->live) { for (int k = 0; k < NB; k++) memset(&c->b[k], 0, sizeof c->b[k]); c->ti1 = c->ti2 = 0.0f; }
    int fresh = !c->live;
    float size = fm_exp2f(((float)r[LLXR_PITCH] - 64.0f) * (1.0f / 24.0f) + semis * (1.0f / 12.0f));
    float grit = (float)r[LLXR_GRIT] * (1.0f / 127.0f), body = ((float)r[LLXR_RATIO] - 64.0f) * (1.0f / 64.0f);
    if (metal) {                                          /* RATIO: SPREAD, the six apart; GRIT: RING, then noise */
        float st = 0.5f + (float)r[LLXR_RATIO] * (1.0f / 128.0f), g = grit < 0.5f ? 2.0f * grit : 1.0f, n = grit < 0.5f ? 0.0f : 2.0f * grit - 1.0f;
        for (int k = 0; k < 6; k++) { float f = 205.3f * size * fm_exp2f(OCT[k] * st); c->inc[k] = (uint32_t)((f > 15000.0f ? 15000.0f : f) * (4294967296.0f / GB_SR)); }
        c->sq = (1.0f - g) * 0.8f; c->rg = g * 0.45f * (1.0f - 0.5f * n); c->nz = n; body = 0.0f;
    } else { lines_set(c, 1.0f / size); c->sq = 0.0f; c->rg = 1.0f - 0.7f * grit; c->nz = 0.04f + 1.3f * grit * grit; }   /* RATIO: BODY; GRIT: WASH */
    c->nz *= 1.0f / 2147483648.0f; c->metal = (uint8_t)metal;
    float len = fm_exp2f(((float)dec - 64.0f) * (1.0f / 12.0f)), cv = 1.0f - (float)r[LLXR_CURVE] * (1.0f / 127.0f), at = (float)r[LLXR_ATK] * (1.0f / 127.0f);
    float shut = hat ? (model == LLXR_M_HAT ? 0.0f : 0.3f) : 1.0f;   /* (a hat's hit: the two cymbals meet, what rang stops) */
    c->live = 0;
    for (int k = 0; k < NB; k++) {
        band *b = &c->b[k];
        svf_set(&b->a1, &b->a2, &b->a3, &b->k, FC[k] * (metal ? gb_sqrtf(size) : size), FQ[k]);
        float a = vel * fm_exp2f((float)sh[k].db * (1.0f / 6.0206f) + body * (k < 3 ? 2.0f : k < 4 ? 0.0f : -1.0f)), w = (float)sh[k].fast * (1.0f / 255.0f) * cv;
        float t1 = (float)sh[k].t1 * len, t2 = (float)sh[k].t2 * len, ta = (float)sh[k].atk * 0.25f + at * at * 600.0f;
        const float BMS = 1000.0f * (float)GB_BLOCK * GB_ISR;
        b->kf = fm_expf(-BMS / (t1 < 1.0f ? 1.0f : t1)); b->ks = fm_expf(-BMS / (t2 < 1.0f ? 1.0f : t2 > 6000.0f ? 6000.0f : t2));
        b->f = b->f * shut + a * w; b->s = b->s * shut + a * (1.0f - w);
        b->ka = ta < 1.0f ? 1.0f : 1.0f - fm_expf(-BMS / ta);
        if (fresh && b->ka == 1.0f) b->g = b->f + b->s;
    }
    c->live = 1; c->top = metal ? 0.0f : 0.5f; c->ktop = fm_expf(-1000.0f * (float)GB_BLOCK * GB_ISR / ((hat ? 60.0f : 250.0f) * len));
    c->type = r[LLXR_TYPE]; c->tone = !(c->type == 0 && r[LLXR_TONE] >= 126 && r[LLXR_RESO] < 8);
    svf_set(&c->t1, &c->t2, &c->t3, &c->tk, 120.0f * fm_exp2f((float)r[LLXR_TONE] * (7.2f / 127.0f)), 0.6f + (float)r[LLXR_RESO] * (5.4f / 127.0f));
    c->drv = r[LLXR_DRIVE] ? 1.0f + (float)r[LLXR_DRIVE] * (9.0f / 127.0f) : 0.0f; c->dn = (1.0f + 0.2f * c->drv) / (c->drv > 0.0f ? c->drv : 1.0f);
    c->step = fm_exp2f((float)r[LLXR_LOFI] * (-4.5f / 127.0f)); c->hold = r[LLXR_LOFI] ? 1.0f : 0.0f;
    c->clk = (float)r[LLXR_SNAP] * (1.0f / 127.0f) * vel; c->click = r[LLXR_CLICK]; c->cph = 0; c->ck = c->clk; c->kc = fm_expf(-GB_ISR / 0.0015f);
    c->lane = (int8_t)lane; *gen = c->gen = ++hits;
    if (!c->rnd) c->rnd = 0x9E3779B9u;
    return i;
}
GB_HOT static void src_bronze(cym *c, float *x)
{
    uint32_t rnd = c->rnd;
    const float g = c->rg * (0.5f / 6000.0f), nz = c->nz;
    for (int i = 0; i < GB_BLOCK;) {
        int n = GB_BLOCK - i;                              /* up to a line's end */
        for (int k = 0; k < NL; k++) { if (c->p[k] >= c->end[k]) c->p[k] = c->at[k]; int m = c->end[k] - c->p[k]; n = m < n ? m : n; }
        int16_t *p0 = c->d + c->p[0], *p1 = c->d + c->p[1], *p2 = c->d + c->p[2], *p3 = c->d + c->p[3];
        for (int k = 0; k < NL; k++) c->p[k] = (uint16_t)(c->p[k] + n);
        for (int e = i + n; i < e; i++) {
            int32_t a = *p0 + *p1, b = *p0 - *p1, d = *p2 + *p3, f = *p2 - *p3;
            rnd = rnd * 1664525u + 1013904223u;
            x[i] = (float)(b + d) * g + (float)(int32_t)rnd * nz;
            *p0++ = (int16_t)((a + d) >> 1); *p1++ = (int16_t)((b + f + 1) >> 1); *p2++ = (int16_t)((a - d + 1) >> 1); *p3++ = (int16_t)((b - f) >> 1);
        }
    }
    c->rnd = rnd;
}
GB_HOT static void src_metal(cym *c, float *x)           /* signs only, no table */
{
    uint32_t p0 = c->ph[0], p1 = c->ph[1], p2 = c->ph[2], p3 = c->ph[3], p4 = c->ph[4], p5 = c->ph[5], rnd = c->rnd;
    const float sq = c->sq, rg = c->rg, nz = c->nz;
    for (int i = 0; i < GB_BLOCK; i++) {
        p0 += c->inc[0]; p1 += c->inc[1]; p2 += c->inc[2]; p3 += c->inc[3]; p4 += c->inc[4]; p5 += c->inc[5];
        int s = 3 - (int)((p0 >> 31) + (p1 >> 31) + (p2 >> 31) + (p3 >> 31) + (p4 >> 31) + (p5 >> 31));
        int m = 5 - 2 * (int)(((p0 ^ p3) >> 31) + ((p1 ^ p4) >> 31) + ((p2 ^ p5) >> 31) + ((p0 ^ p2 ^ p4) >> 31) + ((p1 ^ p3 ^ p5) >> 31));
        rnd = rnd * 1664525u + 1013904223u;
        x[i] = (float)s * sq + (float)m * rg + (float)(int32_t)rnd * nz;
    }
    c->ph[0] = p0; c->ph[1] = p1; c->ph[2] = p2; c->ph[3] = p3; c->ph[4] = p4; c->ph[5] = p5; c->rnd = rnd;
}
GB_HOT int cym_render(int slot, uint32_t gen, float *out)
{
    cym *c = &C[slot];
    float x[GB_BLOCK], top = 0.0f;
    for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f;
    if (gen != c->gen || !c->live) return 0;
    if (c->metal) src_metal(c, x); else src_bronze(c, x);
    for (int k = 0; k < NB; k++) {
        band *b = &c->b[k];
        float e = b->f + b->s, g0 = b->g, g1 = g0 + b->ka * (e - g0), st = (g1 - g0) * (1.0f / (float)GB_BLOCK), ic1 = b->ic1, ic2 = b->ic2;
        b->f *= b->kf; b->s *= b->ks; b->g = g1;
        if (e > top) top = e;
        if (e < 1.5e-3f) { b->f *= 0.94f; b->s *= 0.94f; }  /* (under the ear's reach: gone in 40 ms, not in 3 s) */
        if (g1 < 1e-4f && g0 < 1e-4f) continue;            /* (a band gone, or that this sound hasn't: no filter) */
        const float a1 = b->a1, a2 = b->a2, a3 = b->a3, kq = b->k;
        if (k < NB - 1) for (int i = 0; i < GB_BLOCK; i++) {
            float v3 = x[i] - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * v1 - ic1; ic2 = 2.0f * v2 - ic2; g0 += st; out[i] += v1 * kq * g0;
        } else for (int i = 0; i < GB_BLOCK; i++) {        /* the top one: a high-pass */
            float v3 = x[i] - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * v1 - ic1; ic2 = 2.0f * v2 - ic2; g0 += st; out[i] += (x[i] - kq * v1 - v2) * g0;
        }
        b->ic1 = gb_flush(ic1); b->ic2 = gb_flush(ic2);
    }
    if (!c->metal) {                                       /* the very top closes as it rings (22 kHz to 5) */
        float k = 0.5f + c->top, y = c->ly;
        for (int i = 0; i < GB_BLOCK; i++) { y += k * (out[i] - y); out[i] = y; }
        c->ly = gb_flush(y); c->top *= c->ktop;
    }
    if (c->tone) {
        const float a1 = c->t1, a2 = c->t2, a3 = c->t3, kq = c->tk; float ic1 = c->ti1, ic2 = c->ti2;
        /* what TYPE keeps of the input, the band and the low: LP HP BP BP2 NOTCH PEAK LP2 */
        static const float MIX[7][3] = { { 0, 0, 1 }, { 1, -1, -1 }, { 0, 1, 0 }, { 0, 1.6f, 0 }, { 1, -1, 0 }, { 1, 1, 0 }, { 0, 0.5f, 1 } };
        const float m0 = MIX[c->type < 7 ? c->type : 0][0], m1 = MIX[c->type < 7 ? c->type : 0][1] * kq, m2 = MIX[c->type < 7 ? c->type : 0][2];
        for (int i = 0; i < GB_BLOCK; i++) {
            float v3 = out[i] - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * v1 - ic1; ic2 = 2.0f * v2 - ic2; out[i] = m0 * out[i] + m1 * v1 + m2 * v2;
        }
        c->ti1 = gb_flush(ic1); c->ti2 = gb_flush(ic2);
    }
    if (c->clk > 0.0f) c->clk = llxr_click(c->click, &c->cph, c->clk, &c->ck, c->kc, x, out);
    if (c->drv > 0.0f) for (int i = 0; i < GB_BLOCK; i++) { float s = out[i] * c->drv; out[i] = s / (1.0f + fm_fabsf(s)) * c->dn; }
    if (c->hold > 0.0f) for (int i = 0; i < GB_BLOCK; i++) { c->hc += c->step; if (c->hc >= 1.0f) { c->hc -= 1.0f; c->y = out[i]; } out[i] = c->y; }
    if (top < 4e-4f && !(c->clk > 0.0f)) c->live = 0;
    return c->live;
}
