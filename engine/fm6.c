/* SPDX-License-Identifier: GPL-3.0-only
 * FM6: SLOOP's six-operator FM (docs/origin/SPEC-MOTEURS.md), written for this project after the classic design (the
 * 32 algorithms, each operator's four-rate / four-level envelope in the log domain, keyboard level and rate scaling,
 * velocity, ratio or fixed frequency, detune, feedback, the pitch envelope, the LFO). The patch is the sound
 * (fm6.h: F1..F8, SLOOP's own); SLOOP's eight values are macros over it:
 *   E0 ALG  PAT (the patch's) or 1..32     E2 MLVL the modulators' levels, +-36 dB   E4 MEG  their envelopes slower / faster
 *   E1 FB   added to the feedback          E3 MRAT added to their coarse ratio       E5 VMOD added to their velocity
 *   E6 DTUN the carriers spread apart      E7 PTCH the patch
 * The operators' envelopes are the voice's (ownenv); (LoVE) ATK DEC SUS REL are laid over them in real times (own_make,
 * lay_adsr). The track's FLT moves MLVL, SHP the feedback, PIT the pitch. */
#include "engine.h"
#include "fastmath.h"
#include "fm6.h"
#include "sample.h"                                     /* (gb_flash_ok) */

static const gb_pd ED[8] = { { 0, 32, 0 }, { -7, 7, 0 }, { -64, 63, 0 }, { -16, 16, 0 }, { -64, 63, 0 }, { -7, 7, 0 },
                             { 0, 127, 0 }, { 0, FM6_NPTCH - 1, 0 } };

/* the 32 algorithms: for each operator (OP1..OP6), the operators that modulate it (bits), the carriers, the
 * operator with the feedback and the one it comes from (the same, or a loop: 4 into 6, 5 into 6) */
typedef struct { uint8_t mod[6], car, fbo, fbs; } alg_t;
#define B(o) (1u << ((o) - 1))
static const alg_t ALGS[32] = {
    { { B(2), 0, B(4), B(5), B(6), 0 }, B(1) | B(3), 6, 6 },                               /* 1 */
    { { B(2), 0, B(4), B(5), B(6), 0 }, B(1) | B(3), 2, 2 },                               /* 2 */
    { { B(2), B(3), 0, B(5), B(6), 0 }, B(1) | B(4), 6, 6 },                               /* 3 */
    { { B(2), B(3), 0, B(5), B(6), 0 }, B(1) | B(4), 6, 4 },                               /* 4 */
    { { B(2), 0, B(4), 0, B(6), 0 }, B(1) | B(3) | B(5), 6, 6 },                           /* 5 */
    { { B(2), 0, B(4), 0, B(6), 0 }, B(1) | B(3) | B(5), 6, 5 },                           /* 6 */
    { { B(2), 0, B(4) | B(5), 0, B(6), 0 }, B(1) | B(3), 6, 6 },                           /* 7 */
    { { B(2), 0, B(4) | B(5), 0, B(6), 0 }, B(1) | B(3), 4, 4 },                           /* 8 */
    { { B(2), 0, B(4) | B(5), 0, B(6), 0 }, B(1) | B(3), 2, 2 },                           /* 9 */
    { { B(2), B(3), 0, B(5) | B(6), 0, 0 }, B(1) | B(4), 3, 3 },                           /* 10 */
    { { B(2), B(3), 0, B(5) | B(6), 0, 0 }, B(1) | B(4), 6, 6 },                           /* 11 */
    { { B(2), 0, B(4) | B(5) | B(6), 0, 0, 0 }, B(1) | B(3), 2, 2 },                       /* 12 */
    { { B(2), 0, B(4) | B(5) | B(6), 0, 0, 0 }, B(1) | B(3), 6, 6 },                       /* 13 */
    { { B(2), 0, B(4), B(5) | B(6), 0, 0 }, B(1) | B(3), 6, 6 },                           /* 14 */
    { { B(2), 0, B(4), B(5) | B(6), 0, 0 }, B(1) | B(3), 2, 2 },                           /* 15 */
    { { B(2) | B(3) | B(5), 0, B(4), 0, B(6), 0 }, B(1), 6, 6 },                           /* 16 */
    { { B(2) | B(3) | B(5), 0, B(4), 0, B(6), 0 }, B(1), 2, 2 },                           /* 17 */
    { { B(2) | B(3) | B(4), 0, 0, B(5), B(6), 0 }, B(1), 3, 3 },                           /* 18 */
    { { B(2), B(3), 0, B(6), B(6), 0 }, B(1) | B(4) | B(5), 6, 6 },                        /* 19 */
    { { B(3), B(3), 0, B(5) | B(6), 0, 0 }, B(1) | B(2) | B(4), 3, 3 },                    /* 20 */
    { { B(3), B(3), 0, B(6), B(6), 0 }, B(1) | B(2) | B(4) | B(5), 3, 3 },                 /* 21 */
    { { B(2), 0, B(6), B(6), B(6), 0 }, B(1) | B(3) | B(4) | B(5), 6, 6 },                 /* 22 */
    { { 0, B(3), 0, B(6), B(6), 0 }, B(1) | B(2) | B(4) | B(5), 6, 6 },                    /* 23 */
    { { 0, 0, B(6), B(6), B(6), 0 }, B(1) | B(2) | B(3) | B(4) | B(5), 6, 6 },             /* 24 */
    { { 0, 0, 0, B(6), B(6), 0 }, B(1) | B(2) | B(3) | B(4) | B(5), 6, 6 },                /* 25 */
    { { 0, B(3), 0, B(5) | B(6), 0, 0 }, B(1) | B(2) | B(4), 6, 6 },                       /* 26 */
    { { 0, B(3), 0, B(5) | B(6), 0, 0 }, B(1) | B(2) | B(4), 3, 3 },                       /* 27 */
    { { B(2), 0, B(4), B(5), 0, 0 }, B(1) | B(3) | B(6), 5, 5 },                           /* 28 */
    { { 0, 0, B(4), 0, B(6), 0 }, B(1) | B(2) | B(3) | B(5), 6, 6 },                       /* 29 */
    { { 0, 0, B(4), B(5), 0, 0 }, B(1) | B(2) | B(3) | B(6), 5, 5 },                       /* 30 */
    { { 0, 0, 0, 0, B(6), 0 }, B(1) | B(2) | B(3) | B(4) | B(5), 6, 6 },                   /* 31 */
    { { 0, 0, 0, 0, 0, 0 }, 0x3F, 6, 6 },                                                  /* 32 */
};

/* the classic curves: an output / envelope level 0..99 on its log scale; the velocity's; the keyboard scaling's */
static int scale_level(int l) { static const uint8_t LUT[20] = { 0, 5, 9, 13, 17, 20, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 42, 43, 45, 46 }; return l >= 20 ? 28 + l : LUT[l < 0 ? 0 : l]; }
static int vel_scale(int vel, int sens)
{
    static const uint8_t VD[64] = { 0, 70, 86, 97, 106, 114, 121, 126, 132, 138, 142, 148, 152, 156, 160, 163, 166, 170, 173, 174, 178,
        181, 184, 186, 189, 190, 194, 196, 198, 200, 202, 205, 206, 209, 211, 214, 216, 218, 220, 222, 224, 225, 227, 229, 230, 232, 233,
        235, 237, 238, 240, 241, 242, 243, 244, 246, 246, 248, 249, 250, 251, 252, 253, 254 };
    int v = VD[(vel < 0 ? 0 : vel > 127 ? 127 : vel) >> 1] - 239;
    return ((sens * v + 7) >> 3) * 16;              /* (v < 0: a multiply, not a shift) */
}
static int scale_curve(int group, int depth, int curve)
{
    static const uint8_t EXPS[33] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 14, 16, 19, 23, 27, 33, 39, 47, 56, 66, 80, 94, 110, 126, 142, 158,
                                      174, 190, 206, 222, 238, 250 };
    int s = curve == 0 || curve == 3 ? (group * depth * 329) >> 12 : (EXPS[group > 32 ? 32 : group] * depth * 329) >> 15;
    return curve < 2 ? -s : s;
}
static int scale_kbd(int note, const fm6_op *o)
{
    int off = note - o->bp - 17;
    return off >= 0 ? scale_curve((off + 1) / 3, o->rd, o->rc) : scale_curve(-(off - 1) / 3, o->ld, o->lc);
}
static int scale_rate(int note, int sens) { int x = note / 3 - 7; x = x < 0 ? 0 : x > 31 ? 31 : x; return (sens * x) >> 3; }

/* a track's patch, through the macros (made once a block when anything changed: one core) */
typedef struct {
    fm6_patch p; float dt[6]; int16_t e[12]; uint8_t ok, alg, gen, pend, un; int16_t uid;   /* (gen: its sound or algorithm changed; pend: the old one kept a block for the notes' fade) */
    int16_t tl[6][4]; float ib[6][4], rk[11]; uint8_t env, late;      /* (LoVE) the envelopes, the ADSR in: each stage's level, its speed
                                                             * at a key without rate scaling (0: its rate's own); rk: the carriers' climbs' shape; env: they changed; late: the ADSR's not in yet */
    volatile uint16_t made, snd;                            /* (count what fm6_make made, and the sounds: the screen's picture) */
} eff_t;
#define FM6_NT 4                                            /* (LoVE: the FM-1's tracks, not the engine's 8: 2 KB of RAM less) */
/* the bank's voices in use (B1..B27), a track each */
fm6_patch fm6_user[FM6_NT];
volatile int16_t fm6_user_id[FM6_NT] = { -1, -1, -1, -1 };
static volatile uint8_t user_n[FM6_NT];             /* (LoVE) counts the voices read: the same slot rewritten (the editor) is heard */
/* the classic packed voice: six operators of 17 bytes (OP6 first), then the pitch envelope, the algorithm, the
 * feedback and key sync, the LFO, the transpose, the name */
GB_SMALL void fm6_user_set(int t, int ptch, const uint8_t *m)
{
    fm6_patch *p = &fm6_user[t];
    fm6_user_id[t] = -1;                                   /* (the sound uses the init voice meanwhile) */
    for (int k = 0; k < 6; k++) {
        const uint8_t *b = m + 17 * (5 - k);
        fm6_op *o = &p->op[k];
        for (int j = 0; j < 4; j++) { o->r[j] = b[j] > 99 ? 99 : b[j]; o->l[j] = b[4 + j] > 99 ? 99 : b[4 + j]; }
        o->bp = b[8] > 99 ? 99 : b[8]; o->ld = b[9] > 99 ? 99 : b[9]; o->rd = b[10] > 99 ? 99 : b[10];
        o->lc = b[11] & 3; o->rc = (b[11] >> 2) & 3; o->rs = b[12] & 7; o->det = (b[12] >> 3) & 15;
        o->ams = b[13] & 3; o->kvs = (b[13] >> 2) & 7; o->ol = b[14] > 99 ? 99 : b[14];
        o->mode = b[15] & 1; o->fc = (b[15] >> 1) & 31; o->ff = b[16] > 99 ? 99 : b[16];
        if (o->det > 14) o->det = 7;
    }
    for (int j = 0; j < 4; j++) { p->pr[j] = m[102 + j] > 99 ? 99 : m[102 + j]; p->pl[j] = m[106 + j] > 99 ? 99 : m[106 + j]; }
    p->alg = (uint8_t)((m[110] & 31) + 1); p->fb = m[111] & 7; p->oks = (m[111] >> 3) & 1;
    p->lfs = m[112] > 99 ? 99 : m[112]; p->lfd = m[113] > 99 ? 99 : m[113]; p->lpmd = m[114] > 99 ? 99 : m[114]; p->lamd = m[115] > 99 ? 99 : m[115];
    p->lks = m[116] & 1; p->lfw = (m[116] >> 1) & 7; p->lpms = (m[116] >> 4) & 7; p->trnsp = m[117] > 48 ? 24 : m[117];
    if (p->lfw > 5) p->lfw = 0;
    p->name = "BANK";
    user_n[t]++; fm6_user_id[t] = (int16_t)ptch;
}
static eff_t EF[FM6_NT];
typedef struct { float ph, delay, held, v, d; uint32_t rnd, t; } lfo_t;
static lfo_t LF[FM6_NT];
static const float LFO_HZ[100] = {
    0.062541f, 0.125031f, 0.312393f, 0.437120f, 0.624610f, 0.750694f, 0.936330f, 1.125302f, 1.249609f, 1.436782f,
    1.560915f, 1.752081f, 1.875117f, 2.062494f, 2.247191f, 2.374451f, 2.560492f, 2.686728f, 2.873976f, 2.998950f,
    3.188013f, 3.369840f, 3.500175f, 3.682224f, 3.812065f, 4.000800f, 4.186202f, 4.310716f, 4.501260f, 4.623209f,
    4.814636f, 4.930480f, 5.121901f, 5.315191f, 5.434783f, 5.617346f, 5.750431f, 5.946717f, 6.062811f, 6.248438f,
    6.431695f, 6.564264f, 6.749460f, 6.868132f, 7.052186f, 7.250580f, 7.375719f, 7.556294f, 7.687577f, 7.877738f,
    7.993605f, 8.181967f, 8.372405f, 8.504848f, 8.685079f, 8.810573f, 8.986341f, 9.122423f, 9.300595f, 9.500285f,
    9.607994f, 9.798158f, 9.950249f, 10.117361f, 11.251125f, 11.384335f, 12.562814f, 13.676149f, 13.904338f, 15.092062f,
    16.366612f, 16.638935f, 17.869907f, 19.193858f, 19.425019f, 20.833333f, 21.034918f, 22.502250f, 24.003841f, 24.260068f,
    25.746653f, 27.173913f, 27.578599f, 29.052876f, 30.693677f, 31.191516f, 32.658393f, 34.317090f, 34.674064f, 36.416606f,
    38.197097f, 38.550501f, 40.387722f, 40.749796f, 42.625746f, 44.326241f, 44.883303f, 46.772685f, 48.590865f, 49.261084f };

/* code run only when an ADSR value is turned or drawn: in the flash window, not in the RAM the voices need. The audio calls
 * it while the window is on (gb_flash_ok; tools/xipcheck.py) */
#if defined(__PI32V2__)
#define FM6_XT __attribute__((section(".xtext.fm6"), minsize, noinline))
#elif defined(HOST)
#define FM6_XT __attribute__((section("tw_xt"), noinline))
#else
#define FM6_XT
#endif
/* ---- (LoVE, Loup 2026-12-24) HALO's ADSR: real times and a real level laid over the sound's own envelopes.
 * ATK: from the key to the top. DEC: from the top to the level held (or 40 dB down). SUS: the level held, of the top.
 * REL: 40 dB down after the key. A value 1..127 is a place on that scale; 0 the sound's own: the knob then stands where the
 * sound is (own_t.x), and every carrier goes from its own time to the end of the scale as the knob goes from there to its
 * end: the whole travel is heard on every sound, and its carriers keep their differences on the way. */
#define HA_T(ms) ((ms) * (GB_SR / 1000.0f / (float)GB_BLOCK))        /* ms in blocks */
#define HA_40 1701.0f                                                /* 40 dB, 1/256 octave */
#define HA_NODEC 96.0f                                               /* a top held within 2 dB: no decay of its own */
#define REL_OWN 70                                                   /* untouched: never under some 0.1 s (organs, basses stopped dead, a click) */
static const float HA_LO[4] = { 2.0f, 10.0f, 0.0f, 10.0f }, HA_HI[4] = { 5000.0f, 10000.0f, 0.0f, 10000.0f };   /* the scales' ends, ms */
#define HA_MOD_D 0.6f                                                /* how much of DEC up, of SUS up, the modulators take */
#define HA_MOD_S 0.3f
#define HA_DEC0 1000.0f                                              /* a sound held at its top: its decay once SUS is down */
/* (called, not copied in at each use) */
FM6_XT static float ex2(float x) { return gb_exp2f(x); }
FM6_XT static float lg2(float x) { return fm_log2f(x); }
static float env_inc(int r, int rscale)                              /* a rate's speed, 1/256 octave a block of 64 */
{
    int q = ((r * 41) >> 6) + rscale; q = q > 63 ? 63 : q;
    return (float)((4 + (q & 3)) << (2 + 6 + (q >> 2))) * (1.0f / 65536.0f);
}
/* a rise's speed, an octave of level at a time: n = 10 where it starts (44 dB down), 1 at the loudest. The DX7's (this one) slows
 * down as it climbs. ATK turned up makes it even in loudness (lay_adsr): over seconds, the DX7's is silent for its first quarter */
#define RISE0 1716.0f
static const float RISE_DX[11] = { 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f };
/* how far along a level is, in blocks at a speed of 1; and back */
static float rise_g(const float *rk, float l)
{
    float g = 0.0f, lo = RISE0;
    for (int i = 6;; i++) {
        float hi = (float)((i + 1) * 256), k = rk[16 - i];
        if (l <= hi || i == 15) return l <= lo ? g : g + (l - lo) / k;
        g += (hi - lo) / k; lo = hi;
    }
}
FM6_XT static float rise_l(const float *rk, float g)
{
    float lo = RISE0;
    for (int i = 6;; i++) {
        float hi = (float)((i + 1) * 256), k = rk[16 - i], d = (hi - lo) / k;
        if (g <= d || i == 15) return lo + g * k;
        g -= d; lo = hi;
    }
}
/* the carriers' stages at one key (C4, a firm hand): their levels, speeds and lengths in blocks (3: after the key) */
typedef struct { uint8_t n, k[6], pk[6]; float l[6][3], i[6][4], t[6][3], rk[11]; } lay_t;   /* (rk: their climbs' shape) */
FM6_XT static float stage_t(const lay_t *y, float a, float b, float inc) { return b > a ? (rise_g(y->rk, b) - rise_g(y->rk, a)) / inc : (a - b) / inc; }
static int op_ol(const fm6_op *o, int note, int vel)                 /* an operator's output level at a key and a velocity */
{
    int ol = scale_level(o->ol) + scale_kbd(note, o);
    ol = ol > 127 ? 127 : ol;
    return ol * 32 + vel_scale(vel, o->kvs);              /* (LoVE: a multiply, not a shift: ol may be below 0, a low key) */
}
#define LAY_KEY(p) (60 + (p)->trnsp - 24)
#define LAY_VEL 100
static float lv_floor(float x) { return x < 16.0f ? 16.0f : x; }
FM6_XT static void lay_of(const eff_t *E, lay_t *y)
{
    y->n = 0; for (int n = 0; n < 11; n++) y->rk[n] = RISE_DX[n];
    for (int k = 0; k < 6; k++) if ((ALGS[E->alg].car >> k) & 1u) {
        const fm6_op *o = &E->p.op[k]; int c = y->n++, rs = scale_rate(LAY_KEY(&E->p), o->rs);
        float ol = (float)op_ol(o, LAY_KEY(&E->p), LAY_VEL) - 4256.0f, l = 0.0f, mx = 0.0f;
        y->k[c] = (uint8_t)k;
        for (int j = 0; j < 4; j++) {
            y->i[c][j] = env_inc(o->r[j], rs);
            if (j == 3) break;
            float to = lv_floor((float)((scale_level(o->l[j]) >> 1) << 6) + ol);
            y->l[c][j] = to; y->t[c][j] = stage_t(y, l, to, y->i[c][j]); l = to; mx = gb_maxf(mx, to);
        }
        int pk = 0; while (y->l[c][pk] < mx - 128.0f) pk++;           /* its top: the first level within 3 dB of the loudest, */
        while (pk < 2 && y->l[c][pk + 1] > y->l[c][pk]) pk++;         /* and the climb from it if it goes on */
        y->pk[c] = (uint8_t)pk;
    }
}
/* carrier c's level t blocks after the key, held; the sound's power then, all of them */
FM6_XT static float lay_at(const lay_t *y, int c, float t)
{
    float l = 0.0f;
    for (int j = 0; j < 3; j++) {
        float to = y->l[c][j];
        if (t < y->t[c][j]) return to > l ? rise_l(y->rk, rise_g(y->rk, l) + t * y->i[c][j]) : l - t * y->i[c][j];
        t -= y->t[c][j]; l = to;
    }
    return l;
}
FM6_XT static float lay_pow(const lay_t *y, float t)
{
    float s = 0.0f; for (int c = 0; c < y->n; c++) s += ex2((lay_at(y, c, t) - 3584.0f) * (1.0f / 128.0f)); return s;
}
/* the sound as it is heard, its layers together (blocks): a: up to within 2 dB of its top; b: where that climb ends; p: its top;
 * d: from there to within 1 dB of the level held, or 40 dB down (0: held at its top); e: all is said; r: 40 dB down after the
 * key, let go once held (half a second on, if it dies away); s: the level held, of the top */
typedef struct { float a, b, p, d, e, r, s; } ear_t;
FM6_XT static void ear_make(const lay_t *y, ear_t *m)
{
    float top = 0.0f, ct[18], cp[18]; int n = 0;
    m->p = m->e = 0.0f;
    for (int c = 0; c < y->n; c++) {
        float at = 0.0f, l = 0.0f;
        for (int j = 0; j < 3; j++) {
            at += y->t[c][j];
            if (y->l[c][j] > l) { ct[n] = at; cp[n] = lay_pow(y, at); if (cp[n] > top * 1.02f) { top = cp[n]; m->p = at; } n++; }
            l = y->l[c][j];
        }
        m->e = gb_maxf(m->e, at);
    }
    m->b = m->p; for (int i = 0; i < n; i++) if (cp[i] >= 0.63f * top && ct[i] < m->b) m->b = ct[i];
    float lo = 0.0f; m->a = m->b;
    for (int i = 0; i < 9; i++) { float t = 0.5f * (lo + m->a); if (lay_pow(y, t) < 0.63f * top) lo = t; else m->a = t; }
    float held = lay_pow(y, m->e), s = gb_sqrtf(held / gb_maxf(top, 1e-20f));
    m->s = s < 0.01f ? 0.0f : s > 0.9f ? 1.0f : s; m->d = 0.0f;
    if (s < 0.9f) {
        float to = gb_maxf(held * 1.26f, top * 1e-4f), u = -2.0f, v = lg2(gb_maxf(m->e - m->p, 0.5f));
        for (int i = 0; i < 10; i++) { float t = 0.5f * (u + v); if (lay_pow(y, m->p + ex2(t)) > to) u = t; else v = t; }
        m->d = ex2(v);
    }
    float off = m->s > 0.0f ? m->e : m->p + HA_T(500.0f), l = 3584.0f + 128.0f * lg2(gb_maxf(lay_pow(y, off), 1e-20f)) - HA_40;
    m->r = 0.0f; for (int c = 0; c < y->n; c++) m->r = gb_maxf(m->r, (lay_at(y, c, off) - l) / y->i[c][3]);
}
/* the sound's own ADSR: each carrier's times (log2 of blocks), the whole sound's, its places on the knobs */
typedef struct { float t[6][4], all[4]; uint8_t x[4]; } own_t;       /* (t[][SUS]: a carrier's level held, of its top) */
enum { HA_A, HA_D, HA_S, HA_R };
FM6_XT static uint8_t ha_place(int k, float lt)                      /* a time (log2 of blocks) on knob k */
{
    float lo = lg2(HA_T(HA_LO[k])), hi = lg2(HA_T(HA_HI[k]));
    return (uint8_t)gb_iv((lt - lo) / (hi - lo), 1, 127);
}
/* how long carrier c takes to within 2 dB of its top (blocks) */
FM6_XT static float lay_up(const lay_t *y, int c)
{
    float at = 0.0f, up = 0.0f, b = y->l[c][y->pk[c]] - HA_NODEC;
    for (int j = 0; j <= y->pk[c]; j++) {
        float a = j ? y->l[c][j - 1] : 0.0f;
        if (a < b) up = at + (y->l[c][j] > b ? stage_t(y, a, b, y->i[c][j]) : y->t[c][j]);
        at += y->t[c][j];
    }
    return gb_maxf(up, 0.1f);
}
FM6_XT static void own_make(const lay_t *y, own_t *w)
{
    for (int c = 0; c < y->n; c++) {
        /* the decay: from the top to the level held, no further than 40 dB down */
        float lp = y->l[c][y->pk[c]], drop = lp - y->l[c][2], d = 0.0f, l = lp, left = HA_40;
        if (drop > HA_NODEC || (y->pk[c] == 0 && lp - y->l[c][1] > HA_NODEC)) for (int j = y->pk[c] + 1; j < 3; j++) {
            float f = l - y->l[c][j];
            if (f > 0.0f && f >= left) { d += y->t[c][j] * left / f; break; }
            d += y->t[c][j]; l = y->l[c][j]; left -= f;
        }
        w->t[c][HA_A] = lg2(lay_up(y, c)); w->t[c][HA_D] = d > 0.1f ? lg2(d) : -99.0f;
        w->t[c][HA_S] = drop <= 0.0f ? 1.0f : ex2(-drop * (1.0f / 256.0f)); w->t[c][HA_R] = lg2(HA_40 / y->i[c][3]);
    }
    ear_t m; ear_make(y, &m);
    w->all[HA_A] = lg2(gb_maxf(m.a, 0.1f)); w->all[HA_D] = lg2(m.d > 0.0f ? m.d : HA_T(HA_DEC0)); w->all[HA_S] = m.s; w->all[HA_R] = lg2(gb_maxf(m.r, 0.1f));
    for (int k = 0; k < 4; k++) w->x[k] = k == HA_S ? (uint8_t)gb_iv(m.s, 1, 127) : ha_place(k, w->all[k]);
}
/* how far a knob is from the sound's own place towards the end it was turned to, -1 .. 1 */
FM6_XT static float ha_way(int x, int own) { return !x || x == own ? 0.0f : (float)(x - own) / (float)(x > own ? 127 - own : own - 1); }
/* a time (log2) that far on its way to the end of knob k */
FM6_XT static float ha_to(int k, float lt, float a)
{
    float end = lg2(HA_T(a > 0.0f ? HA_HI[k] : HA_LO[k])), d = end - lt;
    return lt + gb_absf(a) * (a > 0.0f ? gb_maxf(d, 0.0f) : gb_minf(d, 0.0f));
}
/* DEC up: the whole sound's fall goes to the end of the scale, a layer that falls sooner by the same ratio (a strike stays one) */
FM6_XT static float ha_dec(const own_t *w, float lt, float a)
{
    float all = w->all[HA_D];
    return a > 0.0f && lt < all ? lt + ha_to(HA_D, all, a) - all : ha_to(HA_D, lt, a);
}
/* the ADSR's four values over the carriers' own stages */
FM6_XT static void lay_adsr(lay_t *y, const own_t *w, const uint8_t x[4])
{
    float a[4], rk[11]; for (int k = 0; k < 4; k++) a[k] = ha_way(x[k], w->x[k]);
    /* (ATK up: the climb even in loudness, the more so the further it is and the longer: nothing to gain under 50 ms) */
    float even = a[HA_A] > 0.0f ? a[HA_A] * gb_clampf((ha_to(HA_A, w->all[HA_A], a[HA_A]) - lg2(HA_T(50.0f))) * (1.0f / 3.0f), 0.0f, 1.0f) : 0.0f;
    rk[0] = 0.0f; for (int n = 1; n < 11; n++) rk[n] = even > 0.0f ? ex2((1.0f - even) * lg2((float)n) + even * ((float)n - 1.4f)) : (float)n;
    for (int c = 0; c < y->n; c++) {
        const float *t = w->t[c]; float *l = y->l[c], *i = y->i[c], *d = y->t[c]; int pk = y->pk[c];
        if (a[HA_D] != 0.0f || a[HA_S] != 0.0f) {
            float lp = l[pk], s = t[HA_S], own = -256.0f * lg2(gb_maxf(s, 1e-6f));
            s += a[HA_S] > 0.0f ? (1.0f - s) * a[HA_S] : s * a[HA_S];
            float drop = s < 0.009f ? 4096.0f : s >= 1.0f ? 0.0f : -256.0f * lg2(s), heard = gb_minf(drop, HA_40);
            float len = ex2(ha_dec(w, t[HA_D] > -90.0f ? t[HA_D] : w->all[HA_D], a[HA_D])), was = t[HA_D] > -90.0f ? ex2(t[HA_D]) : 0.0f;
            int dip = pk == 0 && l[1] < l[2];                        /* struck, then swelling back to the level held */
            if (pk == 2 && drop > 0.0f && l[1] > l[0]) {             /* its top is the level held: up to it in the two first stages */
                d[0] += d[1]; l[0] = l[1]; i[0] = rise_g(RISE_DX, l[0]) / gb_maxf(d[0], 0.5f); l[1] = l[2]; d[1] = d[2]; i[1] = i[2];
                y->pk[c] = pk = 1;
            } else if (pk == 2 && drop > 0.0f) {                     /* struck a second time, after a dip: that one is the level held */
                l[2] = lv_floor(lp - drop); i[2] = (l[2] > l[1] ? rise_g(RISE_DX, l[2]) - rise_g(RISE_DX, l[1]) : gb_maxf(l[1] - l[2], 1.0f)) / gb_maxf(d[2], 0.5f);
            }
            if (dip) {
                float f = was > 0.0f ? was / len : 1.0f;
                l[2] = lv_floor(lp - drop); l[1] = a[HA_S] > 0.0f ? l[1] + (l[2] - l[1]) * a[HA_S] : gb_minf(l[1], l[2]);
                i[1] *= f; i[2] *= f; d[1] = stage_t(y, lp, l[1], i[1]); d[2] = stage_t(y, l[1], l[2], i[2]);
            } else {
                /* the fall keeps its shape: how much of it, and of its time, is in the first of its two stages */
                float p = 0.0f, u = 0.0f, full = gb_minf(own, HA_40);
                if (pk == 0 && was > 0.0f && full > 1.0f) { p = gb_minf((lp - l[1]) / full, 1.0f); u = gb_minf(d[1] / was, 1.0f); }
                if (p > 0.98f) p = u = 1.0f; else if (p < 0.02f) p = u = 0.0f;
                if (pk < 2) {
                    float d1 = gb_maxf(u * len, 0.7f), d2 = gb_maxf((1.0f - u) * len, 0.7f);
                    if (pk == 0) { l[1] = p == 1.0f ? lv_floor(lp - drop) : lv_floor(lp - p * heard); if (p > 0.0f) i[1] = gb_maxf(p * heard, 1.0f) / d1; d[1] = (lp - l[1]) / i[1]; }
                    l[2] = lv_floor(lp - drop);
                    if (p < 1.0f) i[2] = gb_maxf((1.0f - p) * heard, 1.0f) / d2;
                    d[2] = (l[1] - l[2]) / i[2];
                }
            }
        }
        if (a[HA_R] != 0.0f) i[3] = HA_40 / ex2(ha_to(HA_R, t[HA_R], a[HA_R]));
    }
    if (even > 0.0f) {                                               /* (the climbs' other shape, in the same times: no silent stage first) */
        for (int c = 0; c < y->n; c++) {
            float *l = y->l[c], *i = y->i[c]; const float *d = y->t[c]; int pk = y->pk[c]; float all = 0.0f, at = 0.0f, u = 0.0f;
            for (int j = 0; j <= pk; j++) all += d[j];
            for (int j = 0; j < 3; u = l[j++]) {
                at += d[j];
                if (j < pk && at > 0.0f) l[j] += even * gb_maxf(l[pk] + 256.0f * lg2(at / all) - l[j], 0.0f);
                float g = l[j] > u ? rise_g(rk, l[j]) - rise_g(rk, u) : j < pk ? u - l[j] : 0.0f;
                if (g > 0.0f && d[j] > 0.0f) i[j] = g / d[j];
            }
        }
        for (int n = 0; n < 11; n++) y->rk[n] = rk[n];
    }
    for (int c = 0; c < y->n && a[HA_A] != 0.0f; c++) {
        float f = ex2(ha_to(HA_A, w->t[c][HA_A], a[HA_A])) / lay_up(y, c);
        for (int j = 0; j <= y->pk[c]; j++) { y->i[c][j] /= f; y->t[c][j] *= f; }
    }
}
/* the ADSR's over the envelopes' stages as the engine runs them (tl, ib) */
static own_t OW; static uint8_t ow_t = 255;                          /* (the sound's own times, track ow_t's: worked out once a sound) */
FM6_XT static void env_adsr(eff_t *E, int t)
{
    lay_t y; uint8_t x[4];
    lay_of(E, &y); if (ow_t != t) { own_make(&y, &OW); ow_t = (uint8_t)t; }
    for (int k = 0; k < 4; k++) x[k] = (uint8_t)E->e[8 + k];
    lay_adsr(&y, &OW, x);
    for (int c = 0; c < y.n; c++) {
        int k = y.k[c]; const fm6_op *o = &E->p.op[k];
        float ol = (float)op_ol(o, LAY_KEY(&E->p), LAY_VEL) - 4256.0f, rs = ex2(-0.25f * (float)scale_rate(LAY_KEY(&E->p), o->rs));
        for (int j = 0; j < 4; j++) { if (j < 3) E->tl[k][j] = (int16_t)(y.l[c][j] <= 16.0f ? 0 : (int)(y.l[c][j] - ol + 0.5f)); E->ib[k][j] = y.i[c][j] * rs; }
    }
    for (int n = 0; n < 11; n++) E->rk[n] = y.rk[n];
    /* a sound made longer keeps its colour: the modulators follow. REL up: their tails too (a long tail went dull at once).
     * DEC, SUS up: those that make its body (falling over 1/4 s or more; not a strike's ping) fall slower, and are held a
     * little above their own floor */
    float r = ha_way(x[HA_R], OW.x[HA_R]), dc = gb_maxf(ha_way(x[HA_D], OW.x[HA_D]), 0.0f), su = gb_maxf(ha_way(x[HA_S], OW.x[HA_S]), 0.0f);
    for (int k = 0; k < 6; k++) if (!((ALGS[E->alg].car >> k) & 1u)) {
        const fm6_op *o = &E->p.op[k];
        if (r > 0.0f) E->ib[k][3] = HA_40 * ex2(-ha_to(HA_R, lg2(HA_40 / env_inc(o->r[3], 0)), r));
        for (int j = 1; j < 3 && (dc > 0.0f || su > 0.0f); j++) {
            int fall = E->tl[k][j - 1] - E->tl[k][j], rs = scale_rate(LAY_KEY(&E->p), o->rs);
            if (fall <= 0) continue;
            float in = env_inc(o->r[j], rs), t = lg2(HA_40 / in), body = gb_clampf((t - lg2(HA_T(250.0f))) * 0.5f, 0.0f, 1.0f);
            if (dc > 0.0f) E->ib[k][j] = env_inc(o->r[j], 0) * ex2(-HA_MOD_D * body * (ha_dec(&OW, t, dc) - t));
            if (su > 0.0f) { float q = ex2((float)-(E->tl[k][0] - E->tl[k][j]) * (1.0f / 256.0f)); q += (1.0f - q) * su * body * HA_MOD_S;
                             int l = E->tl[k][0] + (int)(256.0f * lg2(gb_maxf(q, 1e-5f))); if (l > E->tl[k][j]) E->tl[k][j] = (int16_t)(l < 0 ? 0 : l); }
        }
    }
}
/* the ADSR's value k (ATK DEC SUS REL) of a sound: its place 1..127, 0 the sound's own (REL's default too: every sound of before) */
int fm6_adsr_v(const float *p, int k)
{
    int x = gb_pv(p, k < 3 ? SP_X0 + k : SP_REL);
    return k == 3 && x == gb_sp[SP_REL].def ? 0 : x;
}
/* the envelopes' stages as the engine runs them: the sound's own rates and levels, the ADSR's over them. While a save has the
 * flash window off, the ADSR waits for it (another sound: its own envelopes meanwhile) */
static void env_make(eff_t *E, int t, int other)
{
    int on = E->e[8] | E->e[9] | E->e[10] | E->e[11];
    E->late = on && !gb_flash_ok; E->made++;
    if (E->late && !other) return;
    for (int k = 0; k < 6; k++) for (int j = 0; j < 4; j++) { E->tl[k][j] = (int16_t)((scale_level(E->p.op[k].l[j]) >> 1) << 6); E->ib[k][j] = 0.0f; }
    for (int n = 0; n < 11; n++) E->rk[n] = RISE_DX[n];
    if (on && !E->late) env_adsr(E, t);
}
/* the track's patch made again if anything changed; now: a note starts, the new sound at once (no block of the old) */
GB_SMALL static void fm6_make(const gb_patch *gp, int t, int now)
{
    eff_t *E = &EF[t];
    int16_t e[12]; for (int k = 0; k < 8; k++) e[k] = (int16_t)gb_ev(gp, k);
    for (int k = 0; k < 4; k++) e[8 + k] = (int16_t)(gb_pv(gp->p, SP_H_OFF) ? 0 : fm6_adsr_v(gp->p, k));   /* (LoVE, Loup) the ADSR's places, 0 the sound's own; switched off: all its own */
    int16_t uid = e[7] >= FM6_NFACTORY && fm6_user_id[t] == e[7] ? e[7] : -1;
    uint8_t un = uid < 0 ? 0 : user_n[t];
    int same = E->ok && E->uid == uid && E->un == un; for (int k = 0; k < 12 && same; k++) same = E->e[k] == e[k];
    if (same) E->pend = 0;
    else if (E->ok && !E->pend && !now && (E->e[7] != e[7] || E->uid != uid || E->un != un || E->e[0] != e[0])) {
        /* (LoVE, Loup: "ça bug quand on touche aux paramètres de HALO") another sound or algorithm: the notes playing
         * fade out in a block (they would go on with the new one's operators and envelopes: a burst, a click).
         * (Loup 2026-12-20: "ça craque quand je change les presets de HALO") that block with the OLD sound's operators,
         * the new one from the next block: faded with the new one's, the fade was itself a click */
        E->gen++; E->pend = 1; same = 1;
    }
    if (!same) {
        E->pend = 0;
        int other = !E->ok || E->e[7] != e[7] || E->uid != uid || E->un != un || E->e[0] != e[0];
        const fm6_patch *src = e[7] < FM6_NFACTORY ? &fm6_factory[e[7]] : uid >= 0 ? &fm6_user[t] : &fm6_init_voice;   /* (a bank slot not read yet: the init voice) */
        E->uid = uid; E->un = un;
        E->p = *src;
        for (int k = 4; k < 12; k++) if ((k == 4 || k > 7) && E->e[k] != e[k]) { E->env++; break; }   /* (the notes sounding take it: fm6_aim) */
        for (int k = 0; k < 12; k++) E->e[k] = e[k];
        E->alg = (uint8_t)(e[0] >= 1 ? e[0] - 1 : (src->alg - 1) & 31);
        int fb = src->fb + e[1]; E->p.fb = (uint8_t)(fb < 0 ? 0 : fb > 7 ? 7 : fb);
        uint8_t car = ALGS[E->alg].car;
        int meg = e[4] * 40 / 64, n = 0;
        float step = (float)e[6] * (12.0f / 127.0f);                     /* DTUN: cents a step */
        static const int8_t SPREAD[6] = { 0, 1, -1, 2, -2, 3 };
        for (int k = 0; k < 6; k++) {
            fm6_op *o = &E->p.op[k];
            E->dt[k] = 0.0f;
            if ((car >> k) & 1u) {
                E->dt[k] = (float)SPREAD[n++] * step;
                if (o->r[3] > REL_OWN) o->r[3] = REL_OWN;
                o->l[3] = 0;                                             /* (a note let go always ends: two pads hummed on) */
                continue;
            }
            if (!o->mode) { int c = o->fc + e[3]; o->fc = (uint8_t)(c < 0 ? 0 : c > 31 ? 31 : c); }
            for (int j = 0; j < 4; j++) { int r = o->r[j] - meg; o->r[j] = (uint8_t)(r < 0 ? 0 : r > 99 ? 99 : r); }
            int kv = o->kvs + e[5]; o->kvs = (uint8_t)(kv < 0 ? 0 : kv > 7 ? 7 : kv);
        }
        if (other) { E->snd++; if (ow_t == t) ow_t = 255; }
        env_make(E, t, other); E->ok = 1;
    } else if (E->late && gb_flash_ok) { env_make(E, t, 1); E->env++; }
}
/* ---- (LoVE, Loup 2026-12-24) the ADSR's picture: the envelope as it is heard (the carriers together), its four parts side
 * by side, each as wide as its knob is far and drawn in its own time */
/* the curve y of the stages l, its parts' first columns */
FM6_XT static void pic_curve(const lay_t *l, const uint8_t at[4], uint8_t *y, uint8_t part[3])
{
    int a = 2 + at[HA_A] * 26 / 127, d = a + 3 + at[HA_D] * 26 / 127, r = FM6_PIC - 3 - at[HA_R] * 28 / 127;
    ear_t m; ear_make(l, &m);
    float set = gb_maxf(m.p + m.d, m.b), end = gb_maxf(m.e, set), mx = 1e-9f, h[FM6_PIC];
    for (int k = 0; k < FM6_PIC; k++) {
        float p = 0.0f;
        if (k < r) p = lay_pow(l, k < a ? m.b * (float)(k + 1) / (float)a : k < d ? m.b + (set - m.b) * (float)(k - a + 1) / (float)(d - a) : set + (end - set) * (float)(k - d + 1) / (float)(r - d));
        else for (int c = 0; c < l->n; c++) p += ex2((l->l[c][2] - l->i[c][3] * m.r * (float)(k - r + 1) / (float)(FM6_PIC - r) - 3584.0f) * (1.0f / 128.0f));
        h[k] = p; mx = gb_maxf(mx, p);
    }
    for (int k = 0; k < FM6_PIC; k++) y[k] = (uint8_t)(gb_sqrtf(h[k] / mx) * 92.0f + 0.5f);
    part[0] = (uint8_t)a; part[1] = (uint8_t)d; part[2] = (uint8_t)r;
}
FM6_XT int fm6_adsr_pic(int t, const uint8_t x[4], fm6_pic *o)
{
    const eff_t *E = &EF[t]; lay_t y; own_t w; uint16_t snd = E->snd;
    if (!E->ok) return 0;
    if (o->t == t && o->made == E->made && !memcmp(o->x, x, 4)) return 1;
    int same = o->t == t && o->snd == snd;                 /* (the sound's own curve: drawn once) */
    o->made = E->made; o->t = (uint8_t)t; o->snd = snd; o->moved = 0;
    lay_of(E, &y); own_make(&y, &w);
    for (int k = 0; k < 4; k++) { o->x[k] = x[k]; o->own[k] = w.x[k]; o->all[k] = w.all[k]; o->at[k] = x[k] ? x[k] : w.x[k]; if (o->at[k] != o->own[k]) o->moved = 1; }
    if (!same) pic_curve(&y, o->own, o->y0, o->part0);
    lay_adsr(&y, &w, o->at); pic_curve(&y, o->at, o->y, o->part);
    if (o->made != E->made || snd != E->snd) o->t = 255;   /* (the sound changed under it: again at the next look) */
    return 1;
}
FM6_XT float fm6_adsr_at(const fm6_pic *o, int k, int x)
{
    float a = ha_way(x, o->own[k]), s = o->all[k];
    return k == HA_S ? 100.0f * (a > 0.0f ? s + (1.0f - s) * a : s * (1.0f + a)) : ex2(ha_to(k, s, a)) * (1.0f / HA_T(1.0f));
}
GB_SMALL static void fm6_block(const gb_patch *gp, int t, float beat)
{
    (void)beat;
    if (t >= FM6_NT) return;
    eff_t *E = &EF[t];
    fm6_make(gp, t, 0);
    /* the LFO: its speed, wave, delay (once a block) */
    lfo_t *L = &LF[t];
    const fm6_patch *p = &E->p;
    float dph = LFO_HZ[p->lfs % 100] * (float)GB_BLOCK * GB_ISR;
    L->ph += dph;
    if (L->ph >= 1.0f) { L->ph -= (float)(int)L->ph; L->rnd = L->rnd * 1664525u + 1013904223u; L->held = (float)(int32_t)L->rnd * (1.0f / 2147483648.0f); }
    float ph = L->ph, v;
    switch (p->lfw) {
    case 0: v = ph < 0.5f ? 4.0f * ph - 1.0f : 3.0f - 4.0f * ph; break;   /* TRI */
    case 1: v = 1.0f - 2.0f * ph; break;                                  /* SAW DOWN */
    case 2: v = 2.0f * ph - 1.0f; break;                                  /* SAW UP */
    case 3: v = ph < 0.5f ? 1.0f : -1.0f; break;                          /* SQUARE */
    case 4: v = gb_sin_turn(ph); break;                                   /* SINE */
    default: v = L->held; break;                                          /* S&H */
    }
    L->v = v;
    float dl = (float)p->lfd * (1.0f / 99.0f), dsec = dl * dl * 4.0f;     /* the delay: up to ~4 s, then it fades in */
    L->t += GB_BLOCK;
    float tt = (float)L->t * GB_ISR;
    L->d = dsec <= 0.0f ? 1.0f : tt < dsec ? 0.0f : gb_minf(1.0f, (tt - dsec) / (0.5f * dsec + 0.01f));
}

/* ---------------------------------------------------------------- an operator's envelope (log domain, 1/256 octave) */
typedef struct { float level, target, inc; uint8_t ix, rising; } env_t;   /* (rising: 1 as the DX7, 2 a carrier: E->rk) */
static __attribute__((noinline)) void env_advance(env_t *e, const eff_t *E, int k, int ix, float outlevel, int rscale)
{
    e->ix = (uint8_t)ix;
    if (ix >= 4) return;
    float actual = (float)E->tl[k][ix] + outlevel - 4256.0f, ib = E->ib[k][ix];
    e->target = actual < 16.0f ? 16.0f : actual;
    e->rising = (uint8_t)(e->target > e->level ? 1u + ((ALGS[E->alg].car >> k) & 1u) : 0u);
    e->inc = ib > 0.0f ? ib * gb_exp2f(0.25f * (float)rscale) : env_inc(E->p.op[k].r[ix], rscale);
}
static void env_step(env_t *e, const eff_t *E, int k, int down, float outlevel, int rscale)
{
    if (e->ix < 3 || (e->ix < 4 && !down)) {
        if (e->rising) {
            if (e->level < RISE0) e->level = RISE0;
            e->level += (e->rising > 1 ? E->rk : RISE_DX)[(int)(17.0f - e->level * (1.0f / 256.0f))] * e->inc;
            if (e->level >= e->target) { e->level = e->target; env_advance(e, E, k, e->ix + 1, outlevel, rscale); }
        } else {
            e->level -= e->inc;
            if (e->level <= e->target) { e->level = e->target; env_advance(e, E, k, e->ix + 1, outlevel, rscale); }
        }
    }
}

/* the voice: six operators (their phase, envelope, last gain), the feedback's last two, the pitch envelope */
typedef struct { uint32_t ph[6]; env_t env[6]; float g[6], out[6], fb0, fb1, pe, pe_t, pe_inc, dc; int16_t ol[6]; uint8_t pe_ix, down, rs[6], live, gen, ev; } note_t;
_Static_assert(sizeof(note_t) <= sizeof(((gb_voice *)0)->s), "an FM6 voice in the voice's state");
#define N(v) ((note_t *)(void *)(v)->s.raw)
/* the pitch envelope as the DX7 does it (msfa's tables, Dexed's core): a level's pitch in 1/32 octave, a rate's
 * speed in 1/21.3 octave a second */
static const int8_t PE_LV[100] = {
    -128, -116, -104, -95, -85, -76, -68, -61, -56, -52, -49, -46, -43, -41, -39, -37, -35, -33, -32, -31, -30, -29, -28,
    -27, -26, -25, -24, -23, -22, -21, -20, -19, -18, -17, -16, -15, -14, -13, -12, -11, -10, -9, -8, -7, -6, -5, -4, -3,
    -2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
    30, 31, 32, 33, 34, 35, 38, 40, 43, 46, 49, 53, 58, 65, 73, 82, 92, 103, 115, 127 };
static const uint8_t PE_RT[100] = {
    1, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 16, 16, 17, 18, 18, 19, 20,
    21, 22, 23, 24, 25, 26, 27, 28, 30, 31, 33, 34, 36, 37, 38, 39, 41, 42, 44, 46, 47, 49, 51, 53, 54, 56, 58, 60, 62, 64,
    66, 68, 70, 72, 74, 76, 79, 82, 85, 88, 91, 94, 98, 102, 106, 110, 115, 120, 125, 130, 135, 141, 147, 153, 159, 165,
    171, 178, 185, 193, 202, 211, 232, 243, 254, 255 };
static float pe_semis(int l) { return (float)PE_LV[l > 99 ? 99 : l] * (12.0f / 32.0f); }
static void pe_advance(note_t *n, const fm6_patch *p, int ix)
{
    n->pe_ix = (uint8_t)ix;
    if (ix >= 4) return;
    n->pe_t = pe_semis(p->pl[ix]);
    n->pe_inc = (float)PE_RT[p->pr[ix] > 99 ? 99 : p->pr[ix]] * (12.0f / 21.3f) * ((float)GB_BLOCK / GB_SR);   /* semitones a block */
}
GB_SMALL static void fm6_start(gb_voice *v, const gb_patch *gp, int fresh)
{
    int t = v->track;
    if (t >= FM6_NT) { N(v)->live = 0; return; }
    fm6_block(gp, t, 0.0f);                                           /* (the patch as it is now) */
    if (EF[t].pend) fm6_make(gp, t, 1);                               /* (a sound changed in this block: the note on the new one) */
    const eff_t *E = &EF[t];
    const fm6_patch *p = &E->p;
    note_t *n = N(v);
    int note = v->note + p->trnsp - 24, vel = (int)(v->vel * 127.0f + 0.5f);
    if (fresh || !n->live) { memset(n, 0, sizeof *n); n->pe = pe_semis(p->pl[3]); }
    for (int k = 0; k < 6; k++) {
        const fm6_op *o = &p->op[k];
        int ol = op_ol(o, note, vel);
        n->ol[k] = (int16_t)(ol < 0 ? 0 : ol);
        n->rs[k] = (uint8_t)scale_rate(note, o->rs);
        if (fresh || !n->live) n->env[k].level = 0.0f;
        env_advance(&n->env[k], E, k, 0, (float)n->ol[k], n->rs[k]);
        if (n->live == 2 && !n->env[k].rising) n->env[k].level = n->env[k].target;   /* (struck again: no fall to its first level before the attack) */
        if (p->oks && (fresh || !n->live)) n->ph[k] = 0;
    }
    pe_advance(n, p, 0);
    n->down = 1; n->live = 1; n->gen = E->gen; n->ev = E->env;
    if (p->lks) { LF[t].ph = 0.0f; LF[t].t = 0; }
}
/* (LoVE, Loup 2026-12-24: "le son de certains presets a changé") a voice about to be struck again: its envelopes go on from their
 * level, its operators start together as on a first strike, their gain from 0 (the old sound fades in a tail: no click).
 * With their phases left to run, detuned carriers met at random: a brass 8 dB down, then up, from one strike to the next */
GB_SMALL void fm6_again(gb_voice *v)
{
    note_t *n = N(v);
    for (int k = 0; k < 6; k++) { n->ph[k] = 0; n->g[k] = n->out[k] = 0.0f; }
    n->fb0 = n->fb1 = n->dc = 0.0f;
    if (n->live) n->live = 2;
}
static void fm6_release(gb_voice *v, const gb_patch *gp)
{
    (void)gp;
    note_t *n = N(v);
    if (!n->live) return;
    const fm6_patch *p = &EF[v->track].p;
    n->down = 0;
    for (int k = 0; k < 6; k++) env_advance(&n->env[k], &EF[v->track], k, 3, (float)n->ol[k], n->rs[k]);
    pe_advance(n, p, 3);
}
/* (LoVE, Loup 2026-12-24: whose place a new note takes) its carriers' envelopes, not the last samples: a low note's wave crosses
 * 0, a pad's note just struck is silent but on its way: held, a voice counts for the loudest it is or has still to reach */
GB_SMALL float fm6_loud(const gb_voice *v)
{
    const note_t *n = N(v);
    const eff_t *E = &EF[v->track];
    float s = 0.0f;
    if (!n->live) return 0.0f;
    for (int k = 0; k < 6; k++) if ((ALGS[E->alg].car >> k) & 1u) {
        float l = n->env[k].level;
        if (n->down) for (int j = n->env[k].ix; j < 3; j++) l = gb_maxf(l, (float)(E->tl[k][j] + n->ol[k]) - 4256.0f);
        if (l > 16.0f) s += gb_exp2f((l - 3584.0f) * (1.0f / 256.0f));
    }
    return s * 0.125f;
}
static void fm6_spread(gb_voice *v, uint32_t r) { for (int k = 0; k < 6; k++) N(v)->ph[k] += r * (uint32_t)(k + 1); }

/* (LoVE, Loup) an ADSR value (or MOTION) turned while the note sounds: heard at once. Each envelope aims again from where
 * it is; a note held at its level glides to the new one in some 30 ms, a tail takes the new release */
GB_SMALL static void fm6_aim(note_t *n, const eff_t *E)
{
    for (int k = 0; k < 6; k++) {
        env_t *e = &n->env[k]; int ix = e->ix, held = n->down && ix == 3;
        if (ix > 3) continue;
        if (held) ix = 2;
        env_advance(e, E, k, ix, (float)n->ol[k], n->rs[k]);
        if (held || (n->down && ix && e->rising && E->tl[k][ix] <= E->tl[k][ix - 1]))
            { const float *rk = e->rising > 1 ? E->rk : RISE_DX; e->inc = (e->rising ? rise_g(rk, e->target) - rise_g(rk, e->level) : e->level - e->target) * (1.0f / HA_T(30.0f)); }
    }
    n->ev = E->env;
}
GB_HOT static int fm6_render(gb_voice *v, const gb_patch *gp, const gb_mod *m, float *out)
{
    note_t *n = N(v);
    if (!n->live) { for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f; return 0; }
    const eff_t *E = &EF[v->track];
    const fm6_patch *p = &E->p;
    const alg_t *A = &ALGS[E->alg];
    const lfo_t *L = &LF[v->track];
    if (n->ev != E->env) fm6_aim(n, E);
    /* the pitch: the voice's (glide, bend, LFO PIT) + the patch's transpose, pitch envelope and LFO */
    if (n->pe_ix < 4 || n->pe != n->pe_t) {
        float d = n->pe_t - n->pe;
        if (gb_absf(d) <= n->pe_inc) { n->pe = n->pe_t; if (n->pe_ix < 3 || (n->pe_ix == 3 && !n->down)) pe_advance(n, p, n->pe_ix + 1); }
        else n->pe += d > 0.0f ? n->pe_inc : -n->pe_inc;
    }
    static const float PMS[8] = { 0.0f, 0.04f, 0.08f, 0.13f, 0.22f, 0.36f, 0.6f, 1.0f };
    float pitch = m->pitch + (float)(p->trnsp - 24) + n->pe + L->v * L->d * (float)p->lpmd * (1.0f / 99.0f) * PMS[p->lpms & 7] * 12.0f;
    float base = gb_note_hz(pitch);
    int fb = gb_clampi(p->fb + (int)((m->shape - 64.0f) * (1.0f / 8.0f)), 0, 7);
    float fbk = fb ? gb_exp2f((float)(fb - 8)) : 0.0f;                 /* the feedback: turns per unit of the last two's mean */
    float mlvl = m->ke[2] * 24.0f + gb_clampf(m->cut, -150.0f, 150.0f) * 16.0f;   /* the modulators, 1/256 octave */
    static const float AMS[4] = { 0.0f, 0.3f, 0.7f, 1.4f };
    float amu = 0.5f * (L->v + 1.0f) * L->d * (float)p->lamd * (1.0f / 99.0f);
    uint32_t inc[6]; float g0[6], dg[6];
    int alive = 0;
    const float lf = 3.031f + pitch * (1.0f / 12.0f), dtk = gb_exp2f(-0.571f * lf);   /* (the detune's, in octaves) */
    for (int k = 0; k < 6; k++) {
        const fm6_op *o = &p->op[k];
        env_step(&n->env[k], E, k, n->down, (float)n->ol[k], n->rs[k]);
        float f;
        if (o->mode) f = gb_exp2f(((float)((o->fc & 3) * 100 + o->ff)) * 0.0332193f + (float)(o->det - 7) * 0.0008f);
        else {
            f = base * (o->fc ? (float)o->fc : 0.5f) * (1.0f + (float)o->ff * 0.01f);
            if (o->det != 7) f *= gb_exp2f((float)(o->det - 7) * 0.0209f * dtk / 7.0f * lf);
        }
        if (E->dt[k] != 0.0f) f *= gb_exp2f(E->dt[k] * (1.0f / 1200.0f));
        inc[k] = (uint32_t)(gb_minf(f * GB_ISR, 0.49f) * 4294967296.0f);
        float lv = n->env[k].level - 3584.0f + (((A->car >> k) & 1u) ? 0.0f : mlvl) - AMS[o->ams & 3] * amu * 256.0f;
        float g = lv < -3600.0f ? 0.0f : gb_exp2f(lv * (1.0f / 256.0f));   /* (at full: 2, a modulator two turns) */
        g0[k] = n->g[k]; dg[k] = (g - n->g[k]) * (1.0f / GB_BLOCK); n->g[k] = g;
        const env_t *ek = &n->env[k];
        if (((A->car >> k) & 1u) && (ek->ix < 4 || g > 0.0002f || g0[k] > 0.0002f)) alive = 1;
    }
    /* the samples: OP6 down to OP1 (a modulator's number is above its carrier's) */
    float y[6], f0 = n->fb0, f1 = n->fb1, dc = n->dc;
    for (int k = 0; k < 6; k++) y[k] = n->out[k];
    int fo = A->fbo - 1, fs = A->fbs - 1;
    /* (LoVE) only the operators heard this block (a silent one, its envelope down at 0 as a pad's modulators soon
     * are, plays 0: its phase just turns), each with its list of modulators: the same samples, a third of the cost
     * on most patches (tests/sound_test.c fm6_cost) */
    uint8_t ka[6], km[6][5], kn[6], kc[6]; int na = 0;
    uint32_t on = 0, used = 0;                               /* (used: the operators another one reads) */
    for (int k = 5; k >= 0; k--) {
        if (g0[k] < 1e-6f && n->g[k] < 1e-6f) { y[k] = 0.0f; n->ph[k] += inc[k] * (uint32_t)GB_BLOCK; continue; }
        on |= 1u << k;
        uint8_t mm = A->mod[k], c = 0;
        for (int j = k + 1; j < 6; j++) if (((mm & on) >> j) & 1u) { km[na][c++] = (uint8_t)j; used |= 1u << j; }
        ka[na] = (uint8_t)k; kn[na] = c; kc[na] = (uint8_t)((A->car >> k) & 1u); na++;
    }
    if (!((on >> fs) & 1u)) { f0 = f1 = 0.0f; }
    int fbon = fbk > 0.0f && ((on >> fo) & 1u);
    /* (LoVE) each operator's output also as a phase, 2^29 a unit (a turn at 1/8 of its full 2: up to 2^30, no overflow),
     * the modulators' sum wrapping as the phase does: one conversion an operator, no turns cut off */
    const float PU = 536870912.0f;
    if (!fbon || fs == fo) {
        /* (LoVE) no feedback through other operators (all but 2 of the 32 algorithms): an operator at a time over the
         * whole block, OP6 down to OP1, each reading its modulators' 64: the same samples, in tight loops. (2026-12-24,
         * Loup: more voices for HALO) four samples a turn of each loop (a taken branch costs as much as three products),
         * a modulator that is not heard with its gain already in the phase's unit (a power of two: exact) */
        int32_t YM[6][GB_BLOCK];
        uint32_t MS[GB_BLOCK];
        for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f;
        for (int a = 0; a < na; a++) {
            const int k = ka[a], nm = kn[a], ws = kc[a], wo = !ws || ((used >> k) & 1u);   /* (ws: heard, added to the sum; wo: read by another) */
            const uint32_t ik = inc[k];
            const float u = ws ? 1.0f : PU, d = dg[k] * u;
            uint32_t pk = n->ph[k];
            float g = g0[k] * u, yk = 0.0f;
            int32_t *o = YM[k];
            const uint32_t *m0 = (const uint32_t *)YM[nm ? km[a][0] : 0];   /* (none: unread) */
            if (nm > 1) {                                             /* (LoVE) 2 to 5 modulators: summed first, then one loop as for one */
                const uint32_t *m1 = (const uint32_t *)YM[km[a][1]];
                GB_UNROLL4
                for (int i = 0; i < GB_BLOCK; i++) MS[i] = m0[i] + m1[i];
                for (int j = 2; j < nm; j++) {
                    const uint32_t *mj = (const uint32_t *)YM[km[a][j]];
                    GB_UNROLL4
                    for (int i = 0; i < GB_BLOCK; i++) MS[i] += mj[i];
                }
                m0 = MS;
            }
#define FM6_L(IN, OUT) GB_UNROLL4 for (int i = 0; i < GB_BLOCK; i++) { uint32_t in = (IN); g += d; yk = gb_sin_u32(pk + (in << 3)) * g; OUT; pk += ik; }
#define FM6_OP(IN) if (!ws) { FM6_L(IN, o[i] = (int32_t)yk) } \
                   else if (!wo) { FM6_L(IN, out[i] += yk) } \
                   else { FM6_L(IN, o[i] = (int32_t)(yk * PU); out[i] += yk) }
            if (fbon && k == fo) {                                    /* its own feedback: f0 f1 are its last two */
                const float fbh = 0.5f * fbk * PU;
                if (!nm && !ws) {                                     /* (a modulator with none above it: most patches) */
                    const float fh = 0.5f * fbk;
                    f0 *= PU; f1 *= PU;
                    FM6_L((uint32_t)(int32_t)((f0 + f1) * fh), o[i] = (int32_t)yk; f1 = f0; f0 = yk)
                    f0 *= 1.0f / PU; f1 *= 1.0f / PU;
                } else {
                    const float c = ws ? 1.0f : 0.0f, w = ws ? PU : 1.0f, fh = ws ? fbh : 0.5f * fbk;
                    if (!ws) { f0 *= PU; f1 *= PU; }
                    if (!nm) { for (int i = 0; i < GB_BLOCK; i++) MS[i] = 0; m0 = MS; }
                    FM6_L((uint32_t)(int32_t)((f0 + f1) * fh) + m0[i], o[i] = (int32_t)(yk * w); out[i] += yk * c; f1 = f0; f0 = yk)
                    if (!ws) { f0 *= 1.0f / PU; f1 *= 1.0f / PU; }
                }
            } else if (nm == 0) { FM6_OP(0u) } else { FM6_OP(m0[i]) }
#undef FM6_L
#undef FM6_OP
            n->ph[k] = pk; y[k] = ws ? yk : yk * (1.0f / PU);
        }
        if (!fbon) f0 = f1 = y[fs];                                   /* (the feedback's last two, should it start in the next block) */
        GB_UNROLL4
        for (int i = 0; i < GB_BLOCK; i++) { float x = out[i] - dc; dc += x * (1.0f / 1024.0f); out[i] = x * 0.125f; }
    } else {
    int32_t ym[6] = { 0 };
    float gk[6];
    const float fbh = 0.5f * fbk * PU;
    for (int k = 0; k < 6; k++) { gk[k] = g0[k]; ym[k] = (on >> k) & 1u ? (int32_t)(y[k] * PU) : 0; }
    for (int i = 0; i < GB_BLOCK; i++) {
        float s = 0.0f;
        for (int a = 0; a < na; a++) {
            int k = ka[a];
            uint32_t in = 0;
            for (int j = 0; j < kn[a]; j++) in += (uint32_t)ym[km[a][j]];
            if (fbon && k == fo) in += (uint32_t)(int32_t)((f0 + f1) * fbh);
            uint32_t ph = n->ph[k] + (in << 3);                          /* (a modulator at 1.0 moves a turn) */
            float g = gk[k] += dg[k];                                     /* (the gain's ramp, a step a sample) */
            float yk = gb_sin_u32(ph) * g;
            y[k] = yk; ym[k] = (int32_t)(yk * PU);
            n->ph[k] += inc[k];
            if (kc[a]) s += yk;
        }
        f1 = f0; f0 = y[fs];
        float x = s - dc; dc += x * (1.0f / 1024.0f);                 /* (~7 Hz: FM puts sidebands at 0 Hz) */
        out[i] = x * 0.125f;                                          /* (a carrier at full: half SLOOP's unit) */
    }
    }
    for (int k = 0; k < 6; k++) n->out[k] = y[k];
    n->fb0 = gb_flush(f0); n->fb1 = gb_flush(f1); n->dc = gb_flush(dc);
    if (n->gen != E->gen) {                                           /* (its sound changed under it: out in this block) */
        for (int i = 0; i < GB_BLOCK; i++) out[i] *= (float)(GB_BLOCK - 1 - i) * (1.0f / (GB_BLOCK - 1));
        alive = 0;
    }
    if (!alive) n->live = 0;
    return alive;
}

const gb_engine gb_eng_fm6 = { "FM6", ED, 6, 1, fm6_start, fm6_render, fm6_release, fm6_spread, fm6_block };
