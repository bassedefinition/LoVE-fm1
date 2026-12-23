/* SPDX-License-Identifier: GPL-3.0-only
 * DRUM: the drum track (engine/drum.h). A key plays one of 16 sounds (the note modulo 16), in SLOOP's order of the
 * drum track's white keys: KICK, KICK 2, SNARE, CLAP, HAT, OPEN HAT, PEDAL, RIM, SNARE 2, LOW TOM, HI TOM, CRASH,
 * RIDE, SHAKER, CONGA, COWBELL.
 *   E0 KIT    0..4: PULSE, the LXR engine's one kit (engine/lxr, via Tack; 1..4 were 4 more kits). (5.51, Loup) PULSE
 *             is all synthesis: your sample kits and the SAMPLE model left it, for DUST's KIT (engine/slice.c)
 *   E1 TUNE   the whole kit, semitones          E2 DECAY  the whole kit: shorter, -4 .. 0
 * and each sound's own TUNE (-8 .. +7), DECAY and level, its own MODEL and values (dv: engine.h GB_DK_*), its PAN,
 * CHOKE group and VELO (dy). A HAT ends an OPEN HAT. The LXR tables are in the flash window: silent while a save has it off.
 * (LoVE: SLOOP's General MIDI sampled kit, its 32 synthesised kits and SYN1..SYN4 are gone: the drums are LXR's) */
#include "engine.h"
#include "sample.h"                                     /* (gb_flash_ok) */
#include "lxr/love_lxr.h"
#include "cymbal.h"
#include "fastmath.h"

static const gb_pd ED[8] = { { 0, GB_NKITS - 1, GB_KIT_LXR }, { -12, 12, 0 }, { -4, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                             { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
const char *const gb_dkit_names[GB_NKITS] = { "PULSE", "PULSE", "PULSE", "PULSE", "PULSE" };   /* (project 24: one kit; 1..4: old projects' PULSE 2 .. PULSE 5) */

/* (LoVE) an LXR kit (engine/lxr): its six sound engines are shared by every track that plays one. The 16 sounds
 * go to its seven triggers (3 drums, snare, cymbal, the hat closed and open), some a few semitones off theirs; a hit
 * that takes a trigger another voice holds ends that voice (an LXR engine plays one hit at a time, as the hats choke) */
static const int8_t LXR_TRIG[16] = { 0, 1, 3, 2, 5, 6, 5, 2, 3, 2, 2, 4, 4, 5, 2, 4 };
static const int8_t LXR_OFS[16] = { 0, 0, 0, 0, 0, 0, -3, 7, 3, -5, 5, 0, 5, 12, 10, 12 };
#define CYM_GAIN 1.0f                                       /* (cymbal.c's, level with the LXR's) */
#define LXR_GAIN 1.26f                                      /* (to level with the other kits: tests/level_tool.c; LoVE 2026-12-20, Loup
                                                             * "PULSE plus fort que les autres": 2.0 -> 1.26, -4 dB, measured in a mix: host/twin.c levels) */
static uint32_t lxr_gen[LLXR_ENGINES], lxr_last = 0xFFFFFFFFu;
/* (LoVE) a hit that takes a trigger still ringing (a long kick struck again, a tom over a tom): what rang went to 0 in one
 * sample, a click of up to its whole level. Its last value now fades under the new hit */
#define LXR_FADE 96                                         /* samples, ~2 ms */
static struct { float y, off; uint32_t at; int left; } lxr_end[LLXR_ENGINES];   /* the last value and its block; the fade */
static void lxr_block(int kit)
{
    (void)kit;
    if (!gb_flash_ok) return;                              /* (its tables are in the flash window: fw/ram.ld) */
    llxr_ready();
    if (lxr_last == gb_blocks) return;                     /* (once a block, however many tracks play it) */
    lxr_last = gb_blocks;
    llxr_block();
}
static void pan_to(gb_voice *v, float pn)                    /* the hit's pan, 0 (left) .. 1, equal power */
{
    pn = gb_clampf(pn, 0.0f, 1.0f);
    float g = v->pan_l * 1.41421356f;
    v->pan_l = g * gb_sqrtf(1.0f - pn); v->pan_r = g * gb_sqrtf(pn);
}
static void lxr_start(gb_voice *v, int lane, int tune, int ds, const uint8_t *dv, int pan, float gain)
{
    if (!gb_flash_ok) { v->s.dlxr.smp = 2; return; }      /* (during a save: silent, as the sampled kits) */
    float vel = gb_clampf(v->vel, 0.0f, 1.25f) * 101.6f;  /* 1: 102, the sequencer's accent (1.25): 127 */
    int eng = llxr_play(dv[0], dv + 1, ds, 60 + LXR_OFS[lane] + tune, (int)(vel + 0.5f), lane);   /* (LoVE) the sound's own model and values */
    v->s.dlxr.smp = 3; v->s.dlxr.eng = (uint8_t)eng; v->s.dlxr.gen = ++lxr_gen[eng];
    lxr_end[eng].left = gb_blocks - lxr_end[eng].at <= 1u ? LXR_FADE : 0; lxr_end[eng].off = lxr_end[eng].y;   /* (ringing until now) */
    v->s.dlxr.gain = gain * (llxr_vel_vol(eng) ? 1.0f : gb_clampf(v->vel, 0.0f, 1.25f));   /* (the velocity: the kit's, else
                                                                                               SLOOP's, the level) */
    pan_to(v, (float)(llxr_pan(eng) + pan) * (1.0f / 127.0f));   /* the kit's pan, (LoVE) and the sound's */
}
/* (LoVE, Loup 2026-12-09) CLAP: LoVE's own clap, on its voice (no LXR engine: it plays with the snare, and over
 * itself). Hands as the analogue machines clap them: white noise through a band-pass (TONE, RESO), struck CLAPS times
 * SPREAD apart (a little loose, as hands), each strike sharp then gone in SNAP's time, the last one a little longer;
 * from it the ROOM, the same noise fading in DECAY. DRIVE rounds it, LOFI holds its samples. Its rows are the CLAP's
 * (dv, as the LXR's): TONE RESO DRIVE, CLAPS = PUNCH, SPREAD = SWEEP, SNAP, ROOM = GRIT, LOFI, DECAY */
typedef struct {
    uint8_t smp, n, k, hold, hc;          /* smp 4; the strikes, the next one's number; LOFI's hold, its count */
    uint16_t gap;                         /* SPREAD, samples */
    uint32_t t, next, rnd;                /* samples since the hit; the next strike's; the noise */
    float a1, a2, a3, kq, ic1, ic2;       /* the band-pass (a TPT state-variable filter), its states */
    float eb, kb, kl, er, kr, room, drv, dn, gain, y;
    uint32_t ph1, ph2, inc1, inc2;        /* BELL: its two squares (0: the clap's noise) */
} clap_st;
_Static_assert(sizeof(clap_st) <= sizeof(((gb_voice *)0)->s), "the clap's state in a voice's");
GB_INLINE uint32_t clap_rnd(uint32_t x) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return x; }
GB_INLINE float blep(float t, float dt)                  /* a step's correction near it (t: the phase from it, 0..1) */
{
    if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}
GB_INLINE float sq_blep(uint32_t *ph, uint32_t inc)      /* a square, -0.5 .. 0.5, its two steps smoothed */
{
    float t = (float)*ph * (1.0f / 4294967296.0f), dt = (float)inc * (1.0f / 4294967296.0f), h = t + 0.5f;
    float y = (t < 0.5f ? 0.5f : -0.5f) + 0.5f * blep(t, dt) - 0.5f * blep(h >= 1.0f ? h - 1.0f : h, dt);
    *ph += inc;
    return y;
}
GB_SMALL static void clap_start(gb_voice *v, const uint8_t *r, int bell, int semis, int ds, int pan, float gain)
{
    clap_st *c = (clap_st *)(void *)&v->s;
    memset(c, 0, sizeof *c);
    c->smp = 4; c->rnd = v->seed ^ (v->age * 2654435761u) ^ 0x9E3779B9u; if (!c->rnd) c->rnd = 1;
    float fc = 400.0f * fm_exp2f((float)r[LLXR_TONE] * (4.0f / 127.0f) + (float)semis * (1.0f / 12.0f));   /* 400 Hz .. 6.4 kHz */
    fc = fc > 15000.0f ? 15000.0f : fc;
    float q = 0.7f + (float)r[LLXR_RESO] * (7.3f / 127.0f), g = fm_tanf(GB_PI * fc * GB_ISR);
    c->kq = 1.0f / q; c->a1 = 1.0f / (1.0f + g * (g + c->kq)); c->a2 = g * c->a1; c->a3 = g * c->a2;
    c->n = (uint8_t)(1 + ((int)r[LLXR_PUNCH] * 5 + 63) / 127);                       /* 1 .. 6 strikes */
    c->gap = (uint16_t)(GB_SR * (0.003f + (float)r[LLXR_SWEEP] * (0.027f / 127.0f)));   /* 3 .. 30 ms apart */
    float tau = 0.012f - (float)r[LLXR_SNAP] * (0.0105f / 127.0f);                     /* a strike: 12 .. 1.5 ms */
    c->kb = fm_expf(-GB_ISR / tau); c->kl = fm_expf(-GB_ISR / (tau * 1.6f));
    int d = llxr_decay(r[LLXR_DEC], ds, 0);
    c->kr = fm_expf(-GB_ISR / (0.015f * fm_expf((float)d * 0.042f)));                 /* the room: 15 ms .. 1.6 s */
    c->room = (float)r[LLXR_GRIT] * (1.2f / 127.0f);
    c->drv = 1.0f + (float)r[LLXR_DRIVE] * (8.0f / 127.0f);
    c->dn = (1.0f + c->drv) / c->drv;                                                  /* (DRIVE: as loud at full) */
    c->hold = (uint8_t)(1 + ((int)r[LLXR_LOFI] * 15 + 63) / 127);
    c->gain = gain * gb_clampf(v->vel, 0.0f, 1.25f) * 0.5f;
    if (bell) {                                       /* the cowbell: 540 Hz at PITCH 64 and a fifth-and-a-bit up (x1.48), as the 808's */
        float f1 = 540.0f * fm_exp2f((float)((int)r[LLXR_PITCH] - 64 + semis) * (1.0f / 12.0f));
        f1 = f1 > 9000.0f ? 9000.0f : f1;
        c->inc1 = (uint32_t)(f1 * (4294967296.0f / GB_SR)); c->inc2 = (uint32_t)(f1 * 1.48f * (4294967296.0f / GB_SR));
        c->n = 1; c->gain *= 1.4f;
    }   /* (level: tests/level_tool.c drums, as the snare) */
    pan_to(v, (float)(64 + pan) * (1.0f / 127.0f));
}
static int clap_render(gb_voice *v, float *out)
{
    clap_st *c = (clap_st *)(void *)&v->s;
    float ic1 = c->ic1, ic2 = c->ic2, eb = c->eb, er = c->er, y = c->y, kb = c->k > c->n ? c->kl : c->kb;
    uint32_t rnd = c->rnd, t = c->t;
    for (int i = 0; i < GB_BLOCK; i++, t++) {
        if (c->k <= c->n && t >= c->next) {               /* a strike: the next hand, a little early or late */
            eb = 1.0f;
            if (c->k == c->n) { er = 1.0f; kb = c->kl; }  /* (the last, longer: the room from it) */
            rnd = clap_rnd(rnd);
            c->next = t + c->gap - c->gap / 8 + (uint32_t)(((rnd >> 8) & 255u) * c->gap) / 1024u;
            c->k++;
        }
        float x;
        if (c->inc1) {                                    /* BELL: two squares, their steps smoothed (polyBLEP) */
            x = sq_blep(&c->ph1, c->inc1) + sq_blep(&c->ph2, c->inc2);
        } else { rnd = clap_rnd(rnd); x = (float)(int32_t)rnd * (1.0f / 2147483648.0f); }
        float v3 = x - ic2, v1 = c->a1 * ic1 + c->a2 * v3, v2 = ic2 + c->a2 * ic1 + c->a3 * v3;
        ic1 = 2.0f * v1 - ic1; ic2 = 2.0f * v2 - ic2;
        float e = eb + c->room * er, s = v1 * c->kq * e * c->drv;
        s = s / (1.0f + fm_fabsf(s)) * c->dn;
        if (++c->hc >= c->hold) { c->hc = 0; y = s; }
        out[i] = y * c->gain;
        eb *= kb; er *= c->kr;
    }
    c->ic1 = ic1; c->ic2 = ic2; c->eb = gb_flush(eb); c->er = gb_flush(er); c->y = y; c->rnd = rnd; c->t = t;
    return c->k <= c->n || eb + c->room * er > 1e-4f;
}
static int lxr_render(gb_voice *v, float *out)
{
    int e = v->s.dlxr.eng;
    if (v->s.dlxr.gen != lxr_gen[e]) { for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f; return 0; }   /* (its engine took another hit) */
    if (!gb_flash_ok) { for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f; return 1; }   /* (a save: it waits, silent) */
    int on = llxr_render(e, out);
    float g = v->s.dlxr.gain;
    for (int i = 0; i < GB_BLOCK; i++) out[i] *= g;
    int n = lxr_end[e].left; float off = lxr_end[e].off;
    for (int i = 0; i < GB_BLOCK && n > 0; i++, n--) { float w = (float)n * (1.0f / LXR_FADE); out[i] += off * w * w * (3.0f - 2.0f * w); }
    lxr_end[e].left = n; lxr_end[e].at = gb_blocks;
    float k = v->state != V_KILL ? 1.0f : v->kill > GB_BLOCK ? (float)(v->kill - GB_BLOCK) / (float)v->kfade : 0.0f;   /* (choked: nearly gone) */
    lxr_end[e].y = on ? out[GB_BLOCK - 1] * k : 0.0f;
    return on;
}
static void drum_block(const gb_patch *p, int t, float beat)    /* (the LXR kit's modulations, once a block) */
{
    (void)t; (void)beat;
    lxr_block(gb_ev(p, 0));
}

uint8_t drum_grp[3][4] = { { 100, 100, 100, 100 }, { 64, 64, 64, 64 }, { 64, 64, 64, 64 } };
static uint8_t grp_off(int v, int by, int max) { v += by - 64; return (uint8_t)(v < 0 ? 0 : v > max ? max : v); }
GB_SMALL static void drum_start(gb_voice *v, const gb_patch *p, int fresh)
{
    (void)fresh;
    int lane = v->note & 15, tune = gb_ev(p, 1) + p->dtune[lane];
    const int8_t *dy = p->dy[lane];
    if (dy[GB_DY_VELO] && v->vel > 0.0f) {                  /* (LoVE) VELO: the hit's velocity^e, e 0 (flat) .. 1 .. 4 */
        float e = dy[GB_DY_VELO] < 0 ? 1.0f + (float)dy[GB_DY_VELO] * (1.0f / 64.0f) : 1.0f + (float)dy[GB_DY_VELO] * (3.0f / 63.0f);
        v->vel = fm_powf(v->vel, e);
    }
    int dl = gb_dlev(p->ddec[lane]);                        /* (3.4.2, #25) the sound's own level */
    float g = LXR_GAIN * (dl ? gb_db((float)dl) : 1.0f);
    uint8_t dv[GB_DV_N]; memcpy(dv, p->dv[lane], GB_DV_N);
    int gr = (int)DRUM_GRP(lane);                           /* (LoVE) its group's level, decay, tone */
    float gv = (float)drum_grp[0][gr] * 0.01f; g *= gv * gv;
    if (drum_grp[1][gr] != 64) dv[1 + LLXR_DEC] = grp_off(dv[1 + LLXR_DEC], drum_grp[1][gr], LLXR_DEC_MAX);
    if (drum_grp[2][gr] != 64) {                           /* (the kicks, nearly a sine: nearly twice as far, and up a little DRIVE) */
        int by = drum_grp[2][gr];
        dv[1 + LLXR_TONE] = grp_off(dv[1 + LLXR_TONE], gr ? by : by + (by - 64) * 3 / 4, 127);
        if (!gr && by > 64) dv[1 + LLXR_DRIVE] = grp_off(dv[1 + LLXR_DRIVE], 64 + (by - 64) / 3, 127);
    }
    if (dv[1 + LLXR_WAVE] >= CYM_W_METAL && dv[1 + LLXR_WAVE] <= cym_wave_max(dv[0])) {   /* METAL, BRONZE, CRASH, RIDE: LoVE's (cymbal.c) */
        if (!gb_flash_ok) { v->s.dlxr.smp = 2; return; }
        v->s.dlxr.smp = 5; v->s.dlxr.gain = g * CYM_GAIN;
        v->s.dlxr.eng = (uint8_t)cym_start(dv[0], dv + 1, lane, (float)tune, llxr_decay(dv[1 + LLXR_DEC], gb_ev(p, 2), 0), gb_clampf(v->vel, 0.0f, 1.25f), &v->s.dlxr.gen);
        pan_to(v, (float)(64 + dy[GB_DY_PAN]) * (1.0f / 127.0f));
    } else if (dv[0] == LLXR_M_CLAP || dv[0] == LLXR_M_BELL) clap_start(v, dv + 1, dv[0] == LLXR_M_BELL, tune, gb_ev(p, 2), dy[GB_DY_PAN], g);
    else lxr_start(v, lane, tune, gb_ev(p, 2), dv, dy[GB_DY_PAN], g);
}
/* the choke: (LoVE, PULSE) a HAT sound ends an OPEN HAT one (the same engine: as before) */
int drum_is_kick(int note) { return (note & 15) < 2; }
static int drum_choke(const gb_patch *p, int note) { return p->dv[note & 15][0] == LLXR_M_HAT; }
static int drum_choked(const gb_patch *p, int note) { return p->dv[note & 15][0] == LLXR_M_OHAT; }
/* (LoVE) does a hit of note end the other's sound: the same CHOKE group (A B C), or the hats' (the open hat's 0) */
int drum_cuts(const gb_patch *p, int note, int other)
{
    int g = p->dy[note & 15][GB_DY_CHOKE], go = p->dy[other & 15][GB_DY_CHOKE];
    return go ? g == go : drum_choke(p, note) && drum_choked(p, other);
}

/* (LoVE, project 24) PULSE: the init kit's values of each trigger's sound (llxr_row_init: tests/sound_test.c checks
 * them), so that a sound's defaults need no engine (and no flash window) */
static const uint8_t INIT_ROWS[LLXR_TRIGS][LLXR_NROW] = {
    { 31, 0, 0, 127, 0, 0, 63, 44, 26, 0, 0, 0, 46, 0, 0, 22, 21 },
    { 41, 0, 0, 127, 0, 0, 63, 14, 93, 0, 0, 0, 11, 0, 0, 10, 13 },
    { 58, 0, 0, 127, 0, 0, 63, 127, 7, 0, 0, 0, 4, 0, 0, 14, 3 },
    { 45, 1, 127, 127, 0, 0, 63, 81, 14, 0, 0, 0, 10, 61, 0, 15, 10 },
    { 127, 4, 0, 68, 0, 1, 63, 0, 0, 0, 0, 0, 0, 0, 0, 0, 107 },
    { 50, 0, 56, 104, 0, 1, 63, 0, 0, 0, 0, 0, 6, 127, 0, 0, 5 },
    { 50, 0, 56, 104, 0, 1, 63, 0, 0, 0, 0, 0, 6, 127, 0, 0, 17 } };
_Static_assert(GB_DV_N == 1 + LLXR_NROW, "a drum sound's values: its model, then the rows");
static int model_trig(int model, int lane)            /* the init kit's sound a model starts from */
{
    static const uint8_t T[LLXR_NMODEL] = { 0, 3, 3, 5, 6, 4, 4 };
    int t = LXR_TRIG[lane & 15];
    return model == LLXR_M_DRUM ? (t < 3 ? t : 0) : T[model];
}
_Static_assert(DRUM_NMODEL == LLXR_NMODEL, "PULSE's models: LXR's");
/* (LoVE, Loup 2026-12-23) INIT's hats and cymbals: cymbal.c's BRONZE, as they were measured (the SHAKER keeps the init kit's) */
#define CYMK_N 5
static const uint8_t CYMK[CYMK_N] = { 4, 5, 6, 11, 12 };             /* HAT, OPEN HAT, PEDAL, CRASH, RIDE */
static const uint8_t INIT_CYM[CYMK_N][GB_DV_N] =
    { { 3, 64, 7, 64, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 64 },
      { 4, 64, 7, 64, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 60 },
      { 3, 60, 7, 76, 127, 0, 0, 0, 0, 0, 30, 8, 0, 0, 44, 0, 0, 60 },
      { 5, 64, 7, 64, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0, 0, 64 },
      { 5, 64, 8, 64, 127, 0, 0, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 64 } };
void drum_dv_model(uint8_t dv[GB_DV_N], int lane, int model)
{
    model = model < 0 ? 0 : model >= DRUM_NMODEL ? DRUM_NMODEL - 1 : model;
    const uint8_t *r = INIT_ROWS[model_trig(model, lane)];
    dv[0] = (uint8_t)model;
    for (int k = 0; k < LLXR_NROW; k++) dv[1 + k] = r[k];
    if (model == LLXR_M_CLAP) {                       /* (LoVE's own clap: its rows, clap_start) */
        static const uint8_t C[LLXR_NROW] = { [LLXR_TONE] = 55, [LLXR_RESO] = 12, [LLXR_DRIVE] = 24, [LLXR_PUNCH] = 76,
                                              [LLXR_SWEEP] = 30, [LLXR_SNAP] = 70, [LLXR_GRIT] = 70, [LLXR_DEC] = 46 };
        for (int k = 0; k < LLXR_NROW; k++) dv[1 + k] = C[k];
    }
    if (model == LLXR_M_BELL) {                       /* (LoVE's own cowbell: two squares, clap_start) */
        static const uint8_t C[LLXR_NROW] = { [LLXR_PITCH] = 64, [LLXR_TONE] = 66, [LLXR_RESO] = 22, [LLXR_DRIVE] = 30,
                                              [LLXR_SNAP] = 30, [LLXR_GRIT] = 40, [LLXR_DEC] = 50 };
        for (int k = 0; k < LLXR_NROW; k++) dv[1 + k] = C[k];
    }
    if (model == LLXR_M_HAT || model == LLXR_M_OHAT || model == LLXR_M_CYM) memcpy(dv, INIT_CYM[model == LLXR_M_HAT ? 0 : model == LLXR_M_OHAT ? 1 : 3], GB_DV_N);
}
/* (LoVE, Loup 2026-12-09) the CLAP key plays the CLAP model: on drum 3 (a tom's FM sine) its tail rang as a pitch */
void drum_dv_default(uint8_t dv[GB_DV_N], int lane)
{
    lane &= 15;
    for (int i = 0; i < CYMK_N; i++) if (CYMK[i] == lane) { memcpy(dv, INIT_CYM[i], GB_DV_N); return; }
    drum_dv_model(dv, lane, lane == 3 ? LLXR_M_CLAP : llxr_model_of(LXR_TRIG[lane]));
    if (lane == 13 || lane == 15) memcpy(dv + 1, INIT_ROWS[LXR_TRIG[lane]], LLXR_NROW);   /* (SHAKER, COWBELL: the init kit's) */
}
/* (LoVE, Loup 2026-12-09) PULSE's factory kits after the classic drum machines, from INIT's sounds: each line a key,
 * a row and its value (MDL: the key's MODEL first, from that model's values). Sounds made with PULSE's engines, the
 * machines' character (pitch, length, sweep, noise), not copies of them. Rows: engine/lxr/love_lxr.h */
#define MDL LLXR_NROW
#if defined(__PI32V2__)                                  /* (in the flash window: the RAM slot is full; read only at a kit's choice) */
#define FK_TAB __attribute__((section(".xtext.drumkits")))
#define FK_CODE __attribute__((section(".xtext.drumkit"), minsize))
#else
#define FK_TAB
#define FK_CODE
#endif
enum { R_P = LLXR_PITCH, R_W = LLXR_WAVE, R_RA = LLXR_RATIO, R_TN = LLXR_TONE, R_RS = LLXR_RESO, R_TY = LLXR_TYPE,
       R_DR = LLXR_DRIVE, R_CU = LLXR_CURVE, R_PU = LLXR_PUNCH, R_SW = LLXR_SWEEP, R_SN = LLXR_SNAP, R_G = LLXR_GRIT, R_LO = LLXR_LOFI, R_D = LLXR_DEC };
FK_TAB static const uint8_t FKIT_606[] = {
    0, R_P, 38, 0, R_PU, 15, 0, R_SW, 15, 0, R_D, 14,   /* KICK: small, short, little sweep (~75 Hz) */
    1, R_P, 41, 1, R_PU, 15, 1, R_SW, 12, 1, R_D, 10,
    2, R_P, 62, 2, R_G, 105, 2, R_D, 10, 2, R_TN, 110, 2, R_TY, 1,   /* SNARE: mostly noise (~290 Hz) */
    3, MDL, LLXR_M_CLAP, 3, R_TN, 62, 3, R_PU, 25, 3, R_SW, 20, 3, R_G, 35, 3, R_D, 30,   /* CLAP: two hands, dry */
    7, R_P, 72, 7, R_D, 1, 7, R_SN, 50, 7, R_PU, 0,   /* RIM: a tick */
    8, R_P, 66, 8, R_G, 120, 8, R_D, 8, 8, R_TN, 118, 8, R_TY, 1,
    9, R_P, 52, 9, R_PU, 10, 9, R_SW, 15, 9, R_D, 22,   /* TOM-L: ~125 Hz, short */
    10, R_P, 50, 10, R_PU, 10, 10, R_SW, 15, 10, R_D, 18,   /* TOM-H: ~195 Hz, short */
    13, R_D, 2, 13, R_TN, 124,
    14, R_P, 57, 14, R_PU, 10, 14, R_SW, 10, 14, R_D, 12,
    15, MDL, LLXR_M_BELL, 15, R_P, 66, 15, R_TN, 62, 15, R_D, 34,   /* BELL: a small cowbell */
    255 };
FK_TAB static const uint8_t FKIT_707[] = {
    0, R_P, 34, 0, R_PU, 60, 0, R_SW, 20, 0, R_SN, 60, 0, R_DR, 75, 0, R_D, 24, 0, R_LO, 8,   /* KICK: tight, a click, 120 -> 50 Hz, a little grain (LOFI: the 707 is samples) */
    1, R_P, 32, 1, R_PU, 75, 1, R_SW, 18, 1, R_SN, 90, 1, R_DR, 90, 1, R_D, 20, 1, R_LO, 8,
    2, R_P, 55, 2, R_G, 80, 2, R_SN, 60, 2, R_TN, 120, 2, R_D, 15, 2, R_LO, 8, 2, R_PU, 25, 2, R_SW, 12,   /* SNARE: crisp (~195 Hz) */
    3, MDL, LLXR_M_CLAP, 3, R_TN, 60, 3, R_PU, 76, 3, R_SW, 40, 3, R_SN, 85, 3, R_G, 85, 3, R_D, 48, 3, R_LO, 10,   /* CLAP: big, roomy */
    7, R_P, 78, 7, R_D, 3, 7, R_SN, 0, 7, R_PU, 0, 7, R_LO, 8,   /* RIM: a woody ~1.1 kHz knock (the transient's 12 kHz click off) */
    8, R_P, 60, 8, R_G, 95, 8, R_SN, 80, 8, R_TN, 124, 8, R_D, 12, 8, R_LO, 8, 8, R_PU, 25, 8, R_SW, 12,
    9, R_P, 48, 9, R_PU, 35, 9, R_SW, 30, 9, R_D, 34, 9, R_LO, 8,   /* TOM-L: ~100 Hz, a drop */
    10, R_P, 49, 10, R_PU, 35, 10, R_SW, 30, 10, R_D, 30, 10, R_LO, 8,
    13, R_D, 16, 13, R_TN, 120, 13, R_RS, 40, 13, R_LO, 8,   /* SHAKE: a tambourine */
    14, R_P, 50, 14, R_PU, 20, 14, R_SW, 15, 14, R_D, 16, 14, R_LO, 8,
    15, MDL, LLXR_M_BELL, 15, R_P, 65, 15, R_TN, 62, 15, R_SN, 50, 15, R_D, 38, 15, R_LO, 10,   /* BELL: the cowbell */
    255 };
FK_TAB static const uint8_t FKIT_808[] = {
    0, R_P, 31, 0, R_PU, 20, 0, R_SW, 30, 0, R_D, 50,   /* KICK: the long boom: 60 -> 50 Hz, ~0.9 s */
    1, R_P, 33, 1, R_PU, 30, 1, R_SW, 25, 1, R_D, 30,
    2, R_P, 54, 2, R_G, 60, 2, R_D, 14, 2, R_TN, 90, 2, R_TY, 1,   /* SNARE: tone (~185 Hz) and snap */
    3, MDL, LLXR_M_CLAP, 3, R_TN, 42, 3, R_PU, 50, 3, R_SW, 33, 3, R_D, 30,   /* CLAP: ~1 kHz, 4 hands ~10 ms apart, a ~0.25 s room */
    7, R_P, 85, 7, R_D, 4, 7, R_SN, 0, 7, R_PU, 0,   /* RIM: the rimshot's ~1.7 kHz ring, ~20 ms, no click on top */
    8, R_P, 56, 8, R_G, 80, 8, R_D, 16, 8, R_TN, 100, 8, R_TY, 1,
    9, R_P, 45, 9, R_PU, 15, 9, R_SW, 40, 9, R_D, 40,   /* TOM-L: sung: 104 -> 82 Hz, ~0.5 s */
    10, R_P, 47, 10, R_PU, 15, 10, R_SW, 40, 10, R_D, 36,   /* TOM-H: sung: 190 -> 165 Hz */
    13, R_D, 2, 13, R_TN, 124,   /* SHAKE: maracas */
    14, R_P, 54, 14, R_PU, 10, 14, R_SW, 20, 14, R_D, 16,   /* CONGA: the conga (~330 Hz) */
    15, MDL, LLXR_M_BELL, 15, R_SN, 50, 15, R_D, 40,   /* BELL: the cowbell: 540 + 800 Hz */
    255 };
FK_TAB static const uint8_t FKIT_909[] = {
    0, R_P, 34, 0, R_PU, 85, 0, R_SW, 22, 0, R_SN, 60, 0, R_DR, 85, 0, R_D, 28,   /* KICK: punch: 380 -> 50 Hz in 25 ms, a click, drive */
    1, R_P, 31, 1, R_PU, 100, 1, R_SW, 15, 1, R_SN, 90, 1, R_DR, 105, 1, R_D, 20,   /* KICK2: harder, shorter */
    2, R_P, 55, 2, R_PU, 20, 2, R_SW, 10, 2, R_G, 85, 2, R_SN, 40, 2, R_TN, 120, 2, R_D, 16,   /* SNARE: noisy, bright (~195 Hz) */
    3, MDL, LLXR_M_CLAP, 3, R_TN, 62, 3, R_PU, 76, 3, R_SW, 20, 3, R_SN, 100, 3, R_G, 64, 3, R_D, 42,   /* CLAP: tight, ~1.5 kHz (above the 808's 1 kHz) */
    7, R_P, 82, 7, R_W, 1, 7, R_D, 3, 7, R_SN, 0, 7, R_PU, 0,   /* RIM: a bright ~1.4 kHz knock, its harmonics (the 12 kHz click off) */
    8, R_P, 58, 8, R_G, 105, 8, R_SN, 70, 8, R_D, 12, 8, R_TN, 124, 8, R_PU, 25, 8, R_SW, 12,
    9, R_P, 50, 9, R_PU, 30, 9, R_SW, 30, 9, R_D, 38,   /* TOM-L: 150 -> 110 Hz */
    10, R_P, 52, 10, R_PU, 30, 10, R_SW, 30, 10, R_D, 32,   /* TOM-H: 300 -> 220 Hz */
    13, R_D, 3, 13, R_TN, 124,
    14, R_P, 41, 14, R_PU, 30, 14, R_SW, 30, 14, R_D, 30,
    15, MDL, LLXR_M_BELL, 15, R_P, 70, 15, R_TN, 60, 15, R_SN, 60, 15, R_D, 36,   /* BELL: a cowbell (no 909 has one) */
    255 };
/* (LoVE, Loup 2026-12-23) the machines' hats and cymbals, whole (cymbal.c). The hats of 606 707 808: the LXR's (Loup's ear, 2026-12-23:
 * better so), the 909's BRONZE, thin and pressed (HP, DRIVE). The cymbals: 606 and 808 METAL, six squares; 707 and 909 CRASH
 * and RIDE, as those two play recordings of real ones, with their converters' grain (LOFI) */
FK_TAB static const uint8_t FKIT_CYM[DRUM_NFKIT - 1][CYMK_N][GB_DV_N] = {
    { { 3, 50, 0, 56, 118, 70, 2, 72, 0, 0, 0, 0, 0, 6, 127, 0, 0, 3 },
      { 4, 50, 0, 56, 118, 70, 2, 72, 0, 0, 0, 0, 0, 6, 127, 0, 0, 36 },
      { 3, 50, 0, 56, 118, 70, 2, 63, 0, 0, 0, 0, 0, 6, 127, 0, 0, 2 },
      { 5, 76, 6, 56, 84, 10, 1, 40, 0, 0, 0, 0, 0, 0, 24, 0, 0, 66 },
      { 5, 82, 6, 48, 90, 20, 1, 36, 0, 0, 0, 0, 0, 0, 10, 0, 0, 76 } },   /* 606 */
    { { 3, 50, 0, 56, 114, 50, 2, 92, 0, 0, 0, 0, 0, 6, 127, 8, 0, 5 },
      { 4, 50, 0, 56, 114, 50, 2, 88, 0, 0, 0, 0, 0, 6, 127, 8, 0, 42 },
      { 3, 50, 0, 56, 114, 50, 2, 88, 0, 0, 0, 0, 0, 6, 127, 8, 0, 2 },
      { 5, 70, 7, 50, 127, 0, 0, 24, 0, 0, 0, 0, 0, 0, 48, 24, 0, 54 },
      { 5, 72, 8, 50, 127, 0, 0, 24, 0, 0, 12, 0, 0, 0, 30, 24, 0, 54 } },   /* 707 */
    { { 3, 50, 0, 56, 112, 80, 2, 75, 0, 0, 0, 0, 0, 6, 127, 0, 0, 5 },
      { 4, 50, 0, 56, 112, 80, 2, 74, 0, 0, 0, 0, 0, 6, 127, 0, 0, 40 },
      { 3, 50, 0, 56, 112, 80, 2, 86, 0, 0, 0, 0, 0, 6, 127, 0, 0, 3 },
      { 5, 64, 6, 64, 127, 0, 0, 30, 0, 0, 0, 0, 0, 0, 24, 0, 0, 82 },
      { 5, 56, 6, 64, 127, 0, 0, 24, 0, 0, 0, 0, 0, 0, 6, 0, 0, 92 } },   /* 808 */
    { { 3, 78, 7, 40, 97, 18, 1, 24, 0, 0, 0, 0, 0, 0, 50, 14, 0, 56 },
      { 4, 78, 7, 40, 97, 18, 1, 34, 0, 0, 0, 0, 0, 0, 50, 14, 0, 63 },
      { 3, 76, 7, 44, 95, 18, 1, 20, 0, 0, 0, 0, 0, 0, 50, 14, 0, 52 },
      { 5, 74, 7, 40, 64, 0, 1, 36, 0, 0, 0, 0, 0, 0, 52, 14, 0, 66 },
      { 5, 76, 8, 40, 74, 10, 1, 36, 0, 0, 20, 0, 0, 0, 36, 14, 0, 66 } },   /* 909 */
};
/* (LoVE, Loup 2026-12-23) BREAK: a real kit in a room, for played breaks. Every sound's values whole (its MODEL, then the
 * rows), found by measure: the engine's hits against recordings of acoustic drums (their bands over time), then levelled as
 * the other kits. SNARE 2 is the SNARE struck softly: the ghost notes */
FK_TAB static const uint8_t FKIT_BREAK[16][GB_DV_N] = {
    { 0, 39, 1, 2, 31, 91, 5, 96, 9, 20, 70, 8, 2, 1, 64, 0, 32, 18 },   /* KICK: a felt beater on a 22" (~75 Hz), short, its stick from the acoustic click */
    { 0, 33, 1, 0, 25, 36, 2, 125, 18, 53, 39, 8, 2, 1, 123, 1, 3, 13 },   /* KICK 2: rounder, looser */
    { 1, 53, 1, 85, 30, 113, 5, 66, 52, 5, 3, 6, 2, 7, 64, 0, 21, 27 },   /* SNARE: a rimshot, the wires ringing ~0.3 s */
    { 2, 26, 5, 113, 46, 18, 5, 127, 82, 24, 127, 10, 5, 119, 20, 1, 111, 10 },   /* CLAP: a few hands in a room */
    { 3, 58, 7, 78, 122, 0, 0, 30, 0, 0, 0, 0, 0, 0, 40, 0, 0, 64 },   /* HAT: closed, dry */
    { 4, 58, 7, 78, 122, 0, 0, 30, 0, 0, 0, 0, 0, 0, 40, 0, 0, 56 },   /* OPEN HAT: ~0.6 s, the HAT and the PEDAL end it */
    { 3, 54, 7, 86, 120, 0, 0, 26, 0, 0, 40, 8, 0, 0, 50, 0, 0, 58 },   /* PEDAL: the foot's chick */
    { 0, 121, 4, 46, 44, 9, 3, 72, 89, 47, 23, 8, 2, 5, 78, 0, 56, 11 },   /* RIM: a cross stick */
    { 1, 50, 1, 85, 26, 113, 5, 6, 52, 5, 3, 6, 2, 7, 78, 0, 21, 17 },   /* SNARE 2: the same snare struck softly, the ghost notes */
    { 0, 46, 0, 22, 100, 79, 5, 99, 25, 41, 43, 4, 0, 3, 87, 0, 7, 45 },   /* LOW TOM */
    { 0, 40, 0, 37, 22, 59, 1, 120, 27, 65, 52, 2, 0, 1, 62, 1, 4, 26 },   /* HI TOM */
    { 5, 60, 7, 74, 121, 0, 0, 36, 0, 0, 0, 0, 0, 0, 44, 0, 0, 58 },   /* CRASH: thin, dark, 1.5 s */
    { 5, 58, 8, 72, 121, 0, 0, 30, 0, 0, 16, 0, 0, 0, 30, 0, 0, 58 },   /* RIDE: the stick, then the wash */
    { 3, 45, 3, 83, 106, 61, 1, 0, 45, 15, 23, 10, 19, 24, 107, 0, 38, 7 },   /* SHAKER: a maraca */
    { 0, 47, 0, 23, 31, 108, 1, 36, 19, 126, 16, 4, 2, 2, 88, 0, 69, 18 },   /* CONGA: a hand drum */
    { 6, 55, 3, 96, 12, 126, 4, 60, 117, 35, 127, 2, 24, 107, 66, 2, 109, 19 },   /* COWBELL: short, muffled */
};
FK_TAB static const uint8_t *const FKITS[DRUM_NFKIT - 1] = { FKIT_606, FKIT_707, FKIT_808, FKIT_909 };   /* (then BREAK) */
const char *const drum_fkit_names[DRUM_NFKIT] = { "606", "707", "808", "909", "BREAK" };
FK_CODE void drum_kit_factory(uint8_t dv[16][GB_DV_N], int kit)
{
    if (kit == DRUM_NFKIT - 1) { memcpy(dv, FKIT_BREAK, sizeof FKIT_BREAK); return; }
    for (int l = 0; l < 16; l++) drum_dv_default(dv[l], l);
    if (kit < 0 || kit >= DRUM_NFKIT) return;
    for (const uint8_t *q = FKITS[kit]; *q != 255; q += 3) {
        if (q[1] == MDL) drum_dv_model(dv[q[0] & 15], q[0], q[2]);
        else dv[q[0] & 15][1 + q[1]] = (uint8_t)(q[2] > llxr_row_max(q[1]) ? llxr_row_max(q[1]) : q[2]);
    }
    for (int i = 0; i < CYMK_N; i++) memcpy(dv[CYMK[i]], FKIT_CYM[kit][i], GB_DV_N);
}

/* (LoVE, project 24) a sound's own knobs (engine.h GB_DK_*): MODEL, the rows (dv), PAN CHOKE VELO (dy) */
static int dk_row(int f) { return f >= GB_DK_PITCH && f <= GB_DK_LOFI ? f - 1 : f == GB_DK_BEND ? LLXR_BEND : f == GB_DK_DECAY ? LLXR_DEC : -1; }
static int dk_dy(int f) { return f == GB_DK_PAN ? GB_DY_PAN : f == GB_DK_CHOKE ? GB_DY_CHOKE : f == GB_DK_VELO ? GB_DY_VELO : -1; }
int drum_knob_min(int f) { return dk_dy(f) >= 0 ? (f == GB_DK_CHOKE ? 0 : GB_DY_MIN) : 0; }
int drum_knob_max(const gb_patch *p, int lane, int f)
{
    if (f == GB_DK_MODEL) return DRUM_NMODEL - 1;
    if (f == GB_DK_CHOKE) return GB_DY_NCHOKE - 1;
    if (dk_dy(f) >= 0) return GB_DY_MAX;
    if (f == GB_DK_WAVE) return cym_wave_max(p->dv[lane & 15][0]);   /* (METAL, BRONZE, CRASH, RIDE: the hats and cymbals only) */
    return dk_row(f) >= 0 ? llxr_row_max(dk_row(f)) : 0;
}
int drum_knob_get(const gb_patch *p, int lane, int f)
{
    lane &= 15;
    if (f == GB_DK_MODEL) return p->dv[lane][0];
    if (dk_dy(f) >= 0) return p->dy[lane][dk_dy(f)];
    return dk_row(f) >= 0 ? p->dv[lane][1 + dk_row(f)] : 0;
}
void drum_knob_turn(gb_patch *p, int lane, int f, int d)
{
    if (f < 0 || f >= GB_DK_N || !drum_knob_name(p, lane, f)) return;
    lane &= 15;
    int lo = drum_knob_min(f), hi = drum_knob_max(p, lane, f), v = drum_knob_get(p, lane, f);
    int st = f == GB_DK_PAN || f == GB_DK_VELO ? 2 : 1;   /* (PAN VELO: 2 a detent, as before; the rest 1) */
    v += d * st; v = v < lo ? lo : v > hi ? hi : v;
    if (f == GB_DK_MODEL) { if (v != p->dv[lane][0]) drum_dv_model(p->dv[lane], lane, v); }   /* (a new model: its own values) */
    else if (dk_dy(f) >= 0) p->dy[lane][dk_dy(f)] = (int8_t)v;
    else p->dv[lane][1 + dk_row(f)] = (uint8_t)v;
}
const char *drum_knob_name(const gb_patch *p, int lane, int f)
{
    static const char *const N[GB_DK_N] = { "MODEL", "PITCH", "WAVE", "RATIO", "TONE", "RESO", "TYPE", "DRIVE", "PUNCH",
        "SWEEP", "SNAP", "CLICK", "ATTACK", "CURVE", "GRIT", "LOFI", "PAN", "CHOKE", "VELO", "BEND", "DECAY" };
    if (f < 0 || f >= GB_DK_N) return 0;
    if (dk_dy(f) >= 0) return N[f];                                                     /* (any kit) */
    int m = p->dv[lane & 15][0];
    if (f == GB_DK_MODEL) return N[f];
    if (m == LLXR_M_BELL) {                            /* (LoVE's own cowbell: its knobs) */
        switch (f) {
        case GB_DK_PITCH: case GB_DK_TONE: case GB_DK_RESO: case GB_DK_DRIVE: case GB_DK_SNAP: case GB_DK_LOFI: case GB_DK_DECAY: return N[f];
        case GB_DK_GRIT: return "RING";
        default: return 0;
        }
    }
    if (m == LLXR_M_CLAP) {                            /* (LoVE's own clap: its knobs) */
        switch (f) {
        case GB_DK_TONE: case GB_DK_RESO: case GB_DK_DRIVE: case GB_DK_SNAP: case GB_DK_LOFI: case GB_DK_DECAY: return N[f];
        case GB_DK_PUNCH: return "CLAPS";
        case GB_DK_SWEEP: return "SPREAD";
        case GB_DK_GRIT: return "ROOM";
        default: return 0;
        }
    }
    if (!llxr_row_has(m, dk_row(f))) return 0;
    int w = p->dv[lane & 15][1 + LLXR_WAVE];           /* (cymbal.c's: BODY, the low bands against the high; WASH, noise under the modes) */
    if (f == GB_DK_RATIO) return m == LLXR_M_DRUM ? "FM RAT" : m == LLXR_M_SNARE ? "COLOUR" : w >= CYM_W_BRONZE ? "BODY" : "SPREAD";
    if (f == GB_DK_GRIT && w >= CYM_W_BRONZE) return "WASH";
    if (f == GB_DK_GRIT) return m == LLXR_M_DRUM ? "FM" : m == LLXR_M_SNARE ? "NOISE" : "RING";
    return N[f];
}
const char *drum_knob_text(const gb_patch *p, int lane, int f, char buf[8])
{
    static const char *const MOD[DRUM_NMODEL] = { "DRUM", "SNARE", "CLAP", "HAT", "OPEN HAT", "CYMBAL", "BELL" };
    static const char *const WAV[9] = { "SINE", "TRI", "SAW", "SQUARE", "NOISE", "PWM", "METAL", "BRONZE", "RIDE" };
    static const char *const TYP[7] = { "LP", "HP", "BP", "BP2", "NOTCH", "PEAK", "LP2" };
    static const char *const CHK[GB_DY_NCHOKE] = { "KIT", "A", "B", "C" };
    int v = drum_knob_get(p, lane, f);
    switch (f) {
    case GB_DK_MODEL: return MOD[v < DRUM_NMODEL ? v : 0];
    case GB_DK_PUNCH:                                         /* (the CLAP's CLAPS: how many hands) */
        if (p->dv[lane & 15][0] != LLXR_M_CLAP) return 0;
        buf[0] = (char)('1' + (v * 5 + 63) / 127); buf[1] = 0; return buf;
    case GB_DK_WAVE: return v == CYM_W_BRONZE && p->dv[lane & 15][0] == LLXR_M_CYM ? "CRASH" : WAV[v < 9 ? v : 0];
    case GB_DK_TYPE: return TYP[v < 7 ? v : 0];
    case GB_DK_CHOKE: return CHK[v < GB_DY_NCHOKE ? v : 0];
    case GB_DK_CLICK:
        if (v < 2) return v ? "OFFSET" : "SNAP";
        buf[0] = 'T'; v -= 1; if (v >= 10) { buf[1] = '1'; buf[2] = (char)('0' + v - 10); buf[3] = 0; } else { buf[1] = (char)('0' + v); buf[2] = 0; }
        return buf;
    case GB_DK_PAN:
        if (!v) return "C";
        buf[0] = v < 0 ? 'L' : 'R'; v = v < 0 ? -v : v;
        if (v >= 10) { buf[1] = (char)('0' + v / 10); buf[2] = (char)('0' + v % 10); buf[3] = 0; } else { buf[1] = (char)('0' + v); buf[2] = 0; }
        return buf;
    default: return 0;
    }
}

static void drum_release(gb_voice *v, const gb_patch *p) { (void)v; (void)p; }   /* a drum rings to its end */

GB_HOT static int drum_render(gb_voice *v, const gb_patch *p, const gb_mod *m, float *out)
{
    (void)m;
    (void)p;
    if (v->s.dlxr.smp == 3) return lxr_render(v, out);
    if (v->s.dlxr.smp == 4) return clap_render(v, out);
    if (v->s.dlxr.smp == 5) {                                    /* a hat or cymbal of LoVE's (cymbal.c) */
        if (!gb_flash_ok) { for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f; return 1; }
        int on = cym_render(v->s.dlxr.eng, v->s.dlxr.gen, out);
        for (int i = 0; i < GB_BLOCK; i++) out[i] *= v->s.dlxr.gain;
        return on;
    }
    for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f;           /* (smp 2: a hit during a save, silent) */
    return 0;
}
const gb_engine gb_eng_drum = { "DRUM", ED, 8, 1, drum_start, drum_render, drum_release, 0, drum_block };
