/* SPDX-License-Identifier: GPL-3.0-only
 * The send effects: a stereo tempo delay and an eight-line feedback-delay-network reverb. Lines in 16 bits, the
 * delay's in 12 (RAM is the scarce resource); a tail that has fallen to its last bits is rounded towards zero, so a
 * loop can never hold a tiny pattern for ever (OpenPocket's lesson). Written for this project. */
#include "engine.h"

static const uint16_t REV_N[8] = { 1117, 1289, 1453, 1607, 1777, 1949, 2111, 2297 };   /* mutually prime, ~25..52 ms */
_Static_assert(GB_REV_LOW == 1117 + 1289 + 1453 + 1607 + 1777 + GB_REV_AP && GB_REV_SAMPLES == GB_REV_LOW + 1949 + 2111 + 2297, "the reverb's lines");

GB_INLINE int16_t to16(float x)
{
    float y = gb_clampf(x, -1.0f, 1.0f) * 32767.0f;
    int32_t i = (int32_t)y;                                  /* towards zero: tails die out (see above) */
    return (int16_t)i;
}
GB_INLINE float from16(int16_t v) { return (float)v * (1.0f / 32767.0f); }

/* Silence is skipped. An effect whose input is zero and whose lines hold only zeros (every cell written as 0 in
 * the last full turn of its lines) gives zero and writes zeros: the block is not computed, only its clocks move.
 * The same numbers to the bit, at the cost of a test per sample of the input (LoVE: 8.6 % of a core when idle). */
#if defined(__clang__)
#define FX_ONCE _Pragma("clang loop unroll(disable)")
#else
#define FX_ONCE
#endif
#define DLY_QUIET ((GB_DLY_FRAMES + GB_BLOCK - 1) / GB_BLOCK)
#define REV_QUIET ((2297 + GB_BLOCK - 1) / GB_BLOCK)
GB_HOT __attribute__((noinline)) static int fx_silent(const float *a, const float *b)
{
    uint32_t m = 0;
    FX_ONCE
    for (int n = 0; n < GB_BLOCK; n++) { uint32_t x, y; memcpy(&x, &a[n], 4); memcpy(&y, &b[n], 4); m |= (x | y) << 1; }   /* (-0 is 0) */
    return m == 0;
}

GB_SMALL void fx_init(gb_sound *s, int16_t *mem, int16_t *rev_low)
{
    s->dly = mem; s->dly_len = GB_DLY_FRAMES; s->dly_pos = 0;
    memset(s->dly, 0, sizeof(int16_t) * GB_DLY_MEM);
    sm_init(&s->dly_time, GB_SR * 0.375f, 120.0f);           /* a dotted eighth at 120 BPM */
    s->dly_fb = 0.45f; s->dly_damp = 0.3f; s->dly_mix = 1.0f;
    /* the lines: the first five in the block below (low RAM on the FM-1), the last three after the delay */
    int16_t *hi = mem + GB_DLY_MEM, *lo = rev_low ? rev_low : hi + (GB_REV_SAMPLES - GB_REV_LOW);
    for (int i = 0; i < 8; i++) {
        if (i < 5) { s->rev_line[i] = lo; lo += REV_N[i]; } else { s->rev_line[i] = hi; hi += REV_N[i]; }
        s->rev_n[i] = REV_N[i]; s->rev_pos[i] = 0; s->rev_lp[i] = 0.0f;
        memset(s->rev_line[i], 0, sizeof(int16_t) * REV_N[i]);
    }
    s->rev_fb = 0.82f; s->rev_damp = 0.35f;
    s->rev_ap = lo; memset(lo, 0, sizeof(int16_t) * GB_REV_AP);   /* (after the five: ap_pos 0, as snd_init left it) */
    s->dly_quiet = s->rev_quiet = 0;
}

/* The delay. Its length is a power of two, so the read index wraps with a mask (no test per sample); the time is
 * kept at GB_BLOCK + 2 frames or more, so nothing this block writes is read in this block. */
_Static_assert((GB_DLY_FRAMES & (GB_DLY_FRAMES - 1)) == 0, "the delay's length must be a power of two");
GB_HOT uint32_t dl_write(int16_t *m, uint32_t i, const float *l, const float *r, uint32_t c)
{
    union { float f; uint32_t u; } p, x, y; p.u = 0;
    for (uint32_t n = 0; n < c; n++) {                           /* the loudest */
        x.f = l[n]; y.f = r[n]; x.u &= 0x7FFFFFFFu; y.u &= 0x7FFFFFFFu;
        if (x.u > p.u) p.u = x.u;
        if (y.u > p.u) p.u = y.u;
    }
    /* a soft block counts in 16 bits' steps, towards zero (tails die out); a louder one in its own, to the nearest */
    float st = 4096.0f, h = 0.0f;
    if (p.f > 2047.0f / 32767.0f) { st = (float)(1 + (int32_t)gb_minf(p.f * (32767.0f * 4096.0f / 2047.0f), 65534.0f)); h = 0.5f; }
    m[GB_DLY_FRAMES * 3 / 2 + i / GB_BLOCK] = (int16_t)(uint16_t)st;
    float k = 32767.0f * 4096.0f / st; uint32_t nz = 0;
    int16_t *lo = m + i; uint8_t *hi = (uint8_t *)(m + GB_DLY_FRAMES) + i;
    for (uint32_t n = 0; n < c; n++) {
        float a = gb_clampf(l[n] * k, -2047.0f, 2047.0f), b = gb_clampf(r[n] * k, -2047.0f, 2047.0f);
        uint32_t w = ((uint32_t)(int32_t)(a + (a < 0.0f ? -h : h)) & 0xFFFu) | (uint32_t)(int32_t)(b + (b < 0.0f ? -h : h)) << 12;
        lo[n] = (int16_t)w; hi[n] = (uint8_t)(w >> 16); nz |= w;
    }
    return nz;
}
#define DLY_MIN ((float)(GB_BLOCK + 2))
GB_HOT void fx_delay(gb_sound *s, const float *dl, const float *dr, float *ol, float *or_)
{
    /* the time glides (no click when it changes, G3); clamped at the block's two ends, so not per sample */
    const float tmax = (float)(GB_DLY_FRAMES - 2);
    float st = sm_step(&s->dly_time);
    float t0 = gb_clampf(s->dly_time.cur, DLY_MIN, tmax), t1 = gb_clampf(s->dly_time.cur + st * GB_BLOCK, DLY_MIN, tmax);
    float tm = t0, dt = (t1 - t0) * (1.0f / GB_BLOCK);
    if (s->pk.lend == 2) { sm_end(&s->dly_time, st); return; }   /* its memory lent to a punch-in */
    int lend = s->pk.lend == 1;                                  /* lent from the next block: this one fades out */
    float fb = gb_clampf(s->dly_fb, 0.0f, 0.95f), dmp1 = 1.0f - gb_clampf(s->dly_damp, 0.0f, 0.95f);
    int quiet = 0;
    if (lend) s->dly_quiet = 0;
    else if (fx_silent(dl, dr)) {
        float z = 0.0f, lq0 = s->dly_lp[0], lq1 = s->dly_lp[1];   /* (its filters settled: they hold through the block) */
        if (s->dly_quiet >= DLY_QUIET && lq0 + (z + GB_BIAS - lq0) * dmp1 == lq0 && lq1 + (z + GB_BIAS - lq1) * dmp1 == lq1) {
            sm_end(&s->dly_time, st); s->dly_pos = (s->dly_pos + GB_BLOCK) & (GB_DLY_FRAMES - 1u);
            return;
        }
        quiet = 1;
    }
    fb = gb_maxf(fb, 0.7f * s->throw_dly.cur);                    /* the echo throw: 70 % at least */
    if (s->pk.fx == PK_ECHO) fb = gb_maxf(fb, 0.55f * s->pk.mix);
    int16_t *d = s->dly;
    const uint32_t mask = GB_DLY_FRAMES - 1;
    uint32_t pos = s->dly_pos;
    /* in three passes, each with few live values (16 registers): nothing this block writes is read in it */
    float yl[GB_BLOCK], yr[GB_BLOCK], a = 0.0f, b = 0.0f;
    uint32_t last = ~0u;                                        /* the frame read last: the next one's older neighbour */
    for (int n = 0; n < GB_BLOCK; n++) {                        /* 1. the taps, interpolated */
        tm += dt;
        uint32_t di = (uint32_t)tm; float fr = tm - (float)di;
        uint32_t r0 = (pos + (uint32_t)n - di) & mask, r1 = (r0 - 1u) & mask;
        if (r1 != last) dl_read(d, r1, &a, &b);                 /* (the first; the time gliding) */
        float a1 = a, b1 = b;
        dl_read(d, r0, &a, &b); last = r0;
        yl[n] = a + (a1 - a) * fr; yr[n] = b + (b1 - b) * fr;
    }
    if (lend) {
        for (int n = 0; n < GB_BLOCK; n++) { float g = 1.0f - (float)(n + 1) * (1.0f / GB_BLOCK); ol[n] += yl[n] * g; or_[n] += yr[n] * g; }
        sm_end(&s->dly_time, st); s->pk.lend = 2;
        return;
    }
    float lp0 = s->dly_lp[0], lp1 = s->dly_lp[1], mx = gb_clampf(s->dly_mix, 0.0f, 1.5f);
    GB_UNROLL4
    for (int n = 0; n < GB_BLOCK; n++) {                        /* 2. the echo out (its level: MIX); the feedback softened */
        ol[n] += yl[n] * mx; or_[n] += yr[n] * mx;
        lp0 += (yl[n] + GB_BIAS - lp0) * dmp1; lp1 += (yr[n] + GB_BIAS - lp1) * dmp1;
        yl[n] = lp0; yr[n] = lp1;
    }
    /* (LoVE) PING-PONG: both sides into the left line alone (at -3 dB), so the crossed feedback throws each echo
     * to the other side: a mono sound bounces left, right, left. Off: each side to its own line (as before, exactly) */
    float pp = s->dly_pp ? 1.0f : 0.0f, ca = 1.0f - 0.29289f * pp, cb = 0.70711f * pp, cc = 1.0f - pp;
    GB_UNROLL2
    for (int n = 0; n < GB_BLOCK; n++) {                        /* 3. in, crossed: left's echo feeds the right */
        float x = dl[n] * ca + dr[n] * cb + yr[n] * fb;
        yr[n] = dr[n] * cc + yl[n] * fb; yl[n] = x;
    }
    uint32_t nz = dl_write(d, pos, yl, yr, GB_BLOCK);
    s->dly_quiet = quiet && nz == 0 ? (uint16_t)(s->dly_quiet + (s->dly_quiet < DLY_QUIET)) : 0;
    sm_end(&s->dly_time, st);
    s->dly_lp[0] = lp0; s->dly_lp[1] = lp1; s->dly_pos = (pos + GB_BLOCK) & mask;
}

/* The reverb: eight lines, a Householder matrix (energy-preserving), damping in each line. Every line is longer
 * than a block, so the block is done line by line: read the 64 outputs of each line (each in its own short loop,
 * its filter in a register), mix, then write the 64 inputs back to the same places. The same numbers as sample by
 * sample, without eight indexes to test and eight filters to keep in memory at every sample. */
static float rev_y[8][GB_BLOCK] GB_LOWRAM;                  /* (written before read, each block) */
/* (LoVE, after Griesinger's and Dattorro's plate as Mutable Instruments' Rings has it, MIT) the input diffused
 * first: four allpasses in a row turn a hit into a dense wash before it reaches the lines, so a snare's reverb is
 * a bloom, not a flutter of separate echoes. Allpasses: the tail's level, length and colour as they were */
static const uint16_t AP_N[4] = { 139, 197, 293, 487 };
_Static_assert(GB_REV_AP == 139 + 197 + 293 + 487, "the allpasses");
GB_HOT __attribute__((noinline)) static int32_t rev_diffuse(gb_sound *s, float *x)
{
    int16_t *b = s->rev_ap; int32_t nz = 0;
    FX_ONCE
    for (int a = 0; a < 4; a++) {
        uint32_t len = AP_N[a], pos = s->ap_pos[a];
        FX_ONCE
        for (int n = 0; n < GB_BLOCK; n++) {                    /* y = d - g x, the line takes x + g y (g 0.625) */
            float y = from16(b[pos]) - 0.625f * x[n];
            int16_t v = to16(x[n] + 0.625f * y); b[pos] = v; nz |= v;
            x[n] = y; pos = pos + 1u < len ? pos + 1u : 0u;
        }
        s->ap_pos[a] = (uint16_t)pos; b += len;
    }
    return nz;
}
GB_HOT __attribute__((noinline)) static void rev_read(const int16_t *line, uint32_t pos, uint32_t len, float *lpp, float k, float *y)
{
    float lp = *lpp;
    int n = 0;
    while (n < GB_BLOCK) {                                     /* one or two runs: the wrap is between them */
        int run = (int)(len - pos) < GB_BLOCK - n ? (int)(len - pos) : GB_BLOCK - n;
        const int16_t *src = line + pos;
        GB_UNROLL4
        for (int j = 0; j < run; j++) { lp += (from16(src[j]) - lp) * k; y[n + j] = lp; }
        n += run; pos += (uint32_t)run; if (pos >= len) pos = 0;
    }
    *lpp = gb_flush(lp);                                       /* (no bias here: the lines' filters are heard, and what is
                                                                  heard reaches the master's filter: a trace of it kept that one busy) */
}
GB_HOT __attribute__((noinline)) static uint32_t rev_write(int16_t *line, uint32_t pos, uint32_t len, const float *y, const float *sum, const float *in, float g, int32_t *nzp)
{
    int n = 0; int32_t nz = 0;
    while (n < GB_BLOCK) {
        int run = (int)(len - pos) < GB_BLOCK - n ? (int)(len - pos) : GB_BLOCK - n;
        int16_t *dst = line + pos;
        GB_UNROLL4
        for (int j = 0; j < run; j++) { int16_t v = to16((y[n + j] - sum[n + j]) * g + in[n + j]); dst[j] = v; nz |= v; }
        n += run; pos += (uint32_t)run; if (pos >= len) pos = 0;
    }
    *nzp |= nz;
    return pos;
}
/* lines and filters at 0 with nothing coming in: so is this block (its positions still move) */
GB_HOT __attribute__((noinline)) static int rev_idle(gb_sound *s)
{
    float a = 0.0f;
    FX_ONCE
    for (int i = 0; i < 8; i++) a += gb_absf(s->rev_lp[i]);
    if (a != 0.0f) return 0;
    FX_ONCE
    for (int i = 0; i < 8; i++) { uint32_t p = s->rev_pos[i] + GB_BLOCK; s->rev_pos[i] = p >= s->rev_n[i] ? p - s->rev_n[i] : p; }
    return 1;
}
/* (LoVE) the block's reverb into ev and od (the even and the odd lines' sums), added to the mix by fx_rev_add; 0: it
 * is idle, nothing to add. Apart from the delay, so that the second core can make it while the first does the delay
 * and the tracks' parts (snd_mix): the same numbers, added in the same order */
GB_HOT int fx_reverb(gb_sound *s, const float *rl, const float *rr, float *ev, float *od)
{
    float g = gb_clampf(s->rev_fb, 0.0f, 0.97f), k = 1.0f - gb_clampf(s->rev_damp, 0.0f, 0.95f);
    if (s->freeze) { g = 0.995f; k = 0.85f; }                   /* FREEZE: held (a little damping: it never rings) */
    int quiet = fx_silent(rl, rr);
    if (quiet && s->rev_quiet >= REV_QUIET && rev_idle(s)) return 0;
    float sum[GB_BLOCK], inp[GB_BLOCK], inm[GB_BLOCK];
    for (int i = 0; i < 8; i++) rev_read(s->rev_line[i], s->rev_pos[i], s->rev_n[i], &s->rev_lp[i], k, rev_y[i]);
    GB_UNROLL4
    for (int n = 0; n < GB_BLOCK; n++) ev[n] = ((rev_y[0][n] + rev_y[2][n] + rev_y[4][n] + rev_y[6][n]) + GB_BIAS) - GB_BIAS;
    GB_UNROLL4   /* (LoVE: + GB_BIAS - GB_BIAS: a sum far below hearing becomes an exact 0, not a denormal for the products below) */
    for (int n = 0; n < GB_BLOCK; n++) od[n] = ((rev_y[1][n] + rev_y[3][n] + rev_y[5][n] + rev_y[7][n]) + GB_BIAS) - GB_BIAS;
    GB_UNROLL4
    for (int n = 0; n < GB_BLOCK; n++) {
        sum[n] = (ev[n] + od[n]) * 0.25f;                      /* 2/N */
        inp[n] = (rl[n] + rr[n]) * 0.35f;
    }
    int32_t nz = rev_diffuse(s, inp);
    for (int n = 0; n < GB_BLOCK; n++) inm[n] = -inp[n];
    for (int i = 0; i < 8; i++)
        s->rev_pos[i] = rev_write(s->rev_line[i], s->rev_pos[i], s->rev_n[i], rev_y[i], sum, i & 1 ? inm : inp, g, &nz);
    s->rev_quiet = quiet && nz == 0 ? (uint16_t)(s->rev_quiet + (s->rev_quiet < REV_QUIET)) : 0;
    return 1;
}
GB_HOT void fx_rev_add(const float *ev, const float *od, float *ol, float *or_)
{
    GB_UNROLL4
    for (int n = 0; n < GB_BLOCK; n++) { ol[n] += ev[n] * 0.5f; or_[n] += od[n] * 0.5f; }
}
