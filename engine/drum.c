/* SPDX-License-Identifier: GPL-3.0-only
 * DRUM: the drum track (engine/drum.h). A key plays one of 16 sounds (the note modulo 16), in SLOOP's order of the
 * drum track's white keys: KICK, KICK 2, SNARE, CLAP, HAT, OPEN HAT, PEDAL, RIM, SNARE 2, LOW TOM, HI TOM, CRASH,
 * RIDE, SHAKER, CONGA, COWBELL.
 *   E0 KIT    0..4: PULSE, the LXR engine's one kit (engine/lxr, via Tack; 1..4 were 4 more kits); 5..28: your sample slots as kits (U1..U24: a slot is as long as it needs, so one kit is one slot)
 *   E1 TUNE   the whole kit, semitones          E2 DECAY  the whole kit: shorter, -4 .. 0
 * and each sound's own TUNE (-8 .. +7), DECAY and level; on PULSE (LoVE, project 24: the one LXR kit) its own MODEL
 * and values (dv: engine.h GB_DK_*); on any kit its PAN, CHOKE group and VELO (dy). A closed or pedal hat ends the open one. Both kinds read the
 * flash window (the LXR tables, your samples): they are silent while a save has it off.
 * (LoVE: SLOOP's General MIDI sampled kit, its 32 synthesised kits and SYN1..SYN4 are gone: the drums are LXR's) */
#include "engine.h"
#include "sample.h"
#include "lxr/love_lxr.h"
#include "fastmath.h"

static const gb_pd ED[8] = { { 0, GB_NKITS - 1, GB_KIT_LXR }, { -12, 12, 0 }, { -4, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
                             { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
/* each key's General MIDI note (the sampled kit's zones) */
static const uint8_t GM[16] = { 36, 35, 38, 39, 42, 46, 44, 37, 40, 43, 48, 49, 51, 70, 63, 56 };
/* your kits' shorter DECAYs (-4 .. -1): a fade to -60 dB in 60, 120, 250, 500 ms (times' indices) */
static const uint8_t DK_SMP[4] = { 47, 60, 74, 87 };
const char *const gb_dkit_names[GB_NKITS] = { "PULSE", "PULSE", "PULSE", "PULSE", "PULSE",   /* (project 24: one kit; 1..4: old projects' PULSE 2 .. PULSE 5) */
                                               "U1", "U2", "U3", "U4", "U5", "U6", "U7", "U8", "U9", "U10", "U11", "U12", "U13", "U14", "U15", "U16", "U17", "U18", "U19", "U20", "U21", "U22", "U23", "U24" };

/* (LoVE) an LXR kit (engine/lxr): its six sound engines are shared by every track that plays one. The 16 sounds
 * go to its seven triggers (3 drums, snare, cymbal, the hat closed and open), some a few semitones off theirs; a hit
 * that takes a trigger another voice holds ends that voice (an LXR engine plays one hit at a time, as the hats choke) */
static const int8_t LXR_TRIG[16] = { 0, 1, 3, 2, 5, 6, 5, 2, 3, 2, 2, 4, 4, 5, 2, 4 };
static const int8_t LXR_OFS[16] = { 0, 0, 0, 0, 0, 0, -3, 7, 3, -5, 5, 0, 5, 12, 10, 12 };
#define LXR_GAIN 2.0f                                       /* (to level with the other kits: tests/level_tool.c) */
static uint32_t lxr_gen[LLXR_ENGINES], lxr_last = 0xFFFFFFFFu;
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
    v->s.dlxr.gain = gain * (llxr_vel_vol(eng) ? 1.0f : gb_clampf(v->vel, 0.0f, 1.25f));   /* (the velocity: the kit's, else
                                                                                               SLOOP's, the level) */
    pan_to(v, (float)(llxr_pan(eng) + pan) * (1.0f / 127.0f));   /* the kit's pan, (LoVE) and the sound's */
}
static int lxr_render(gb_voice *v, float *out)
{
    int e = v->s.dlxr.eng;
    if (v->s.dlxr.gen != lxr_gen[e]) { for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f; return 0; }   /* (its engine took another hit) */
    if (!gb_flash_ok) { for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f; return 1; }   /* (a save: it waits, silent) */
    int on = llxr_render(e, out);
    float g = v->s.dlxr.gain;
    for (int i = 0; i < GB_BLOCK; i++) out[i] *= g;
    return on;
}
static void drum_block(const gb_patch *p, int t, float beat)    /* (the LXR kit's modulations, once a block) */
{
    (void)t; (void)beat;
    int kit = gb_ev(p, 0);
    if (kit < GB_KIT_USR) lxr_block(kit);
}

GB_INLINE float tk(int idx) { idx = idx < 0 ? 0 : idx > 127 ? 127 : idx; return 5.0f * gb_exp2f((float)idx * (9.6438562f / 127.0f)); }  /* ms */
GB_INLINE float kdec(int idx) { return gb_exp2f(-9.9657843f / (tk(idx) * 0.001f * GB_SR)); }   /* -60 dB in that time */
static int usr_zone(int k, int gm)                /* a user slot's zone for a key's GM note, exactly (-1: none) */
{
    int zi = -1;
    for (int i = 0; i < smp_user_nz(k); i++) {
        uint32_t id = SMP_USR | (uint32_t)k << 5 | (uint32_t)i; const smp_zone *z = smp_zone_of(id);
        if (gm >= z->lo && gm <= z->hi) zi = (int)id;
    }
    return zi;
}
/* (3.4.0, Sam: "the drum kits barely heard, above all the kicks, even with the drums higher than the other tracks")
 * the kits 3 times (+9.5 dB) as loud as before (0.5), so that the drum track at the synths' level (45) is heard over
 * them; a new project's drums at 45 like the others (were 85), a project from before scaled down to sound as it did
 * (app/project.c); the kicks (lanes 1-2) +3 dB more */
#define GB_DRUM_GAIN 1.5f
#define GB_KICK_GAIN 1.41f
GB_SMALL static void drum_start(gb_voice *v, const gb_patch *p, int fresh)
{
    (void)fresh;
    int lane = v->note & 15, kit = gb_ev(p, 0), tune = gb_ev(p, 1) + p->dtune[lane];
    const int8_t *dy = p->dy[lane];
    if (dy[GB_DY_VELO] && v->vel > 0.0f) {                  /* (LoVE) VELO: the hit's velocity^e, e 0 (flat) .. 1 .. 4 */
        float e = dy[GB_DY_VELO] < 0 ? 1.0f + (float)dy[GB_DY_VELO] * (1.0f / 64.0f) : 1.0f + (float)dy[GB_DY_VELO] * (3.0f / 63.0f);
        v->vel = fm_powf(v->vel, e);
    }
    int ds = gb_ev(p, 2) + GB_DDEC(p->ddec[lane]); ds = ds < -4 ? -4 : ds > 3 ? 3 : ds;
    float vel = v->vel, lg = vel * (lane < 2 ? GB_DRUM_GAIN * GB_KICK_GAIN : GB_DRUM_GAIN);   /* (3.4.0) the hit's gain */
    { int dl = gb_dlev(p->ddec[lane]); if (dl) lg *= gb_db((float)dl); }   /* (3.4.2, #25) the sound's own level */
    const uint8_t *dv = p->dv[lane];
    int sm = kit < GB_KIT_USR;                              /* (LoVE, project 27) a PULSE cell on SAMPLE: a slot of yours */
    if (sm && dv[0] != DRUM_M_SAMPLE) {                     /* (LoVE) PULSE: the sound's own model and values */
        int dl = gb_dlev(p->ddec[lane]);
        lxr_start(v, lane, tune, gb_ev(p, 2), dv, dy[GB_DY_PAN], LXR_GAIN * (dl ? gb_db((float)dl) : 1.0f)); return;
    }
    if (dy[GB_DY_PAN]) pan_to(v, 0.5f + (float)dy[GB_DY_PAN] * (1.0f / 127.0f));   /* (LoVE) your kit's sound's PAN */
    memset(&v->s.dsmp, 0, sizeof v->s.dsmp);                 /* a user slot's kit */
    v->s.dsmp.smp = 1; v->s.dsmp.ended = 1;
    int zi = -1, gm = GM[lane];
    int k = sm ? dv[1 + LLXR_RATIO] : kit - GB_KIT_USR;
    if (k >= GB_NKITS - GB_KIT_USR || !gb_flash_ok || !smp_bank_ok()) return;
    zi = usr_zone(k, gm);
    if (sm) {
        if (zi < 0 && smp_user_nz(k) > 0) zi = (int)(SMP_USR | (uint32_t)k << 5);   /* (one sound in the slot: that one) */
        if (zi >= 0) gm = smp_zone_of((uint32_t)zi)->root16 >> 4;   /* (as recorded, then PITCH) */
        tune += dv[1 + LLXR_PITCH] - 64;
        int dc = dv[1 + LLXR_DEC];                          /* DECAY: below its top a fade to -60 dB, 5 ms .. 1.3 s */
        v->s.dsmp.dkf = dc < LLXR_DEC_MAX ? kdec(dc) : 1.0f;
        int tn = dv[1 + LLXR_TONE], lo = dv[1 + LLXR_LOFI];
        v->s.dsmp.lpk = tn < 127 ? gb_clampf(gb_cut_hz((float)tn) * (6.2831853f / GB_SR), 0.0f, 1.0f) : 1.0f;
        v->s.dsmp.drv = (float)dv[1 + LLXR_DRIVE] * (8.0f / 127.0f);
        v->s.dsmp.hn = (uint8_t)(lo ? 1 + (lo >> 3) : 0);
    }
    if (zi < 0) return;
    const smp_zone *z = smp_zone_of((uint32_t)zi);
    float semi = gb_clampf((float)(gm + tune) - (float)z->root16 * (1.0f / 16.0f), -96.0f, 127.0f);
    v->s.dsmp.zone = (uint16_t)zi; v->s.dsmp.ended = 0;
    v->s.dsmp.step = gb_minf(gb_exp2f(semi * (1.0f / 12.0f)) * (float)z->rate * (1.0f / 65536.0f), 8.0f);   /* (3.3.6: the zone's rate is 65536 x its rate / 44.1 kHz, as SAMPLE reads it; was / 44100: 1.49 x too fast) */
    v->s.dsmp.denv = 1.0f;
    if (!sm) v->s.dsmp.dkf = ds < 0 ? kdec(DK_SMP[ds + 4]) : 1.0f;
    v->s.dsmp.gain = lg * 2.43f;   /* (3.4.0: as loud as SLOOP's synthesised kits, K-weighted (tests/level_tool.c drums); was 1.35, their peaks) */
}
/* the choke: a closed hat (or the pedal) ends the open hat on the same track: (LoVE, PULSE) a HAT sound ends an OPEN
 * HAT one (the same engine: as before), on your kits the keys' own */
int drum_is_kick(int note) { return (note & 15) < 2; }
int drum_is_pulse(const gb_patch *p) { return gb_ev(p, 0) < GB_KIT_USR; }
static int drum_choke(const gb_patch *p, int note)
{
    int l = note & 15;
    return drum_is_pulse(p) ? p->dv[l][0] == LLXR_M_HAT : l == 4 || l == 6;   /* (your kits: the closed hat, the pedal) */
}
static int drum_choked(const gb_patch *p, int note) { int l = note & 15; return drum_is_pulse(p) ? p->dv[l][0] == LLXR_M_OHAT : l == 5; }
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
    static const uint8_t T[LLXR_NMODEL] = { 0, 3, 3, 5, 6, 4 };
    int t = LXR_TRIG[lane & 15];
    return model == LLXR_M_DRUM ? (t < 3 ? t : 0) : T[model];
}
_Static_assert(DRUM_M_SAMPLE == LLXR_NMODEL, "SAMPLE after LXR's models");
void drum_dv_model(uint8_t dv[GB_DV_N], int lane, int model)
{
    model = model < 0 ? 0 : model >= DRUM_NMODEL ? DRUM_NMODEL - 1 : model;
    if (model == DRUM_M_SAMPLE) {                        /* (project 27) U1, as recorded, open, clean, to its end */
        memset(dv, 0, GB_DV_N); dv[0] = DRUM_M_SAMPLE;
        dv[1 + LLXR_PITCH] = 64; dv[1 + LLXR_TONE] = 127; dv[1 + LLXR_DEC] = LLXR_DEC_MAX; return;
    }
    const uint8_t *r = INIT_ROWS[model_trig(model, lane)];
    dv[0] = (uint8_t)model;
    for (int k = 0; k < LLXR_NROW; k++) dv[1 + k] = r[k];
    if (model == LLXR_M_CLAP) { dv[1 + LLXR_DEC] = 30; dv[1 + LLXR_TONE] = 96; dv[1 + LLXR_TYPE] = 2; dv[1 + LLXR_GRIT] = 127; }   /* (a clap: noise, band-passed, longer) */
}
void drum_dv_default(uint8_t dv[GB_DV_N], int lane) { drum_dv_model(dv, lane, llxr_model_of(LXR_TRIG[lane & 15])); }
void drum_dv_from_old(uint8_t dv[GB_DV_N], int lane, const int8_t dx4[4], const int8_t dy5[5], int dsteps, int fine)
{
    drum_dv_default(dv, lane);
    static const uint8_t RX[4] = { LLXR_TONE, LLXR_RESO, LLXR_DRIVE, LLXR_PUNCH }, RY[5] = { LLXR_SWEEP, LLXR_SNAP, LLXR_ATK, LLXR_CURVE, LLXR_GRIT };
    for (int k = 0; k < 9; k++) {
        int r = k < 4 ? RX[k] : RY[k - 4], o = k < 4 ? (dx4 ? dx4[k] : 0) : (dy5 ? dy5[k - 4] : 0), v = dv[1 + r] + o;
        dv[1 + r] = (uint8_t)(v < 0 ? 0 : v > 127 ? 127 : v);
    }
    dv[1 + LLXR_DEC] = (uint8_t)llxr_decay(dv[1 + LLXR_DEC], dsteps, fine);
}

/* (LoVE, project 24) a sound's own knobs (engine.h GB_DK_*): MODEL, the rows (dv), PAN CHOKE VELO (dy) */
static int dk_row(int f) { return f >= GB_DK_PITCH && f <= GB_DK_LOFI ? f - 1 : f == GB_DK_BEND ? LLXR_BEND : f == GB_DK_DECAY ? LLXR_DEC : -1; }
static int dk_dy(int f) { return f == GB_DK_PAN ? GB_DY_PAN : f == GB_DK_CHOKE ? GB_DY_CHOKE : f == GB_DK_VELO ? GB_DY_VELO : -1; }
int drum_knob_min(int f) { return dk_dy(f) >= 0 ? (f == GB_DK_CHOKE ? 0 : GB_DY_MIN) : 0; }
int drum_knob_max(const gb_patch *p, int lane, int f)
{
    if (f == GB_DK_MODEL) return DRUM_NMODEL - 1;
    if (f == GB_DK_RATIO && p->dv[lane & 15][0] == DRUM_M_SAMPLE) return GB_NKITS - GB_KIT_USR - 1;   /* (the slot) */
    if (f == GB_DK_CHOKE) return GB_DY_NCHOKE - 1;
    if (dk_dy(f) >= 0) return GB_DY_MAX;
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
    if (!drum_is_pulse(p)) return 0;
    int m = p->dv[lane & 15][0];
    if (f == GB_DK_MODEL) return N[f];
    if (m == DRUM_M_SAMPLE)                                  /* (project 27) PITCH SAMPLE, TONE DRIVE, LOFI, DECAY */
        return f == GB_DK_RATIO ? "SAMPLE" : f == GB_DK_PITCH || f == GB_DK_TONE || f == GB_DK_DRIVE || f == GB_DK_LOFI || f == GB_DK_DECAY ? N[f] : 0;
    if (!llxr_row_has(m, dk_row(f))) return 0;
    if (f == GB_DK_RATIO) return m == LLXR_M_DRUM ? "FM RAT" : m == LLXR_M_SNARE || m == LLXR_M_CLAP ? "COLOUR" : "METAL";
    if (f == GB_DK_GRIT) return m == LLXR_M_DRUM ? "FM" : m == LLXR_M_SNARE || m == LLXR_M_CLAP ? "NOISE" : "RING";
    return N[f];
}
const char *drum_knob_text(const gb_patch *p, int lane, int f, char buf[8])
{
    static const char *const MOD[DRUM_NMODEL] = { "DRUM", "SNARE", "CLAP", "HAT", "OPEN HAT", "CYMBAL", "SAMPLE" };
    static const char *const WAV[6] = { "SINE", "TRI", "SAW", "SQUARE", "NOISE", "PWM" };
    static const char *const TYP[7] = { "LP", "HP", "BP", "BP2", "NOTCH", "PEAK", "LP2" };
    static const char *const CHK[GB_DY_NCHOKE] = { "KIT", "A", "B", "C" };
    int v = drum_knob_get(p, lane, f);
    switch (f) {
    case GB_DK_MODEL: return MOD[v < DRUM_NMODEL ? v : 0];
    case GB_DK_PITCH:                                        /* (SAMPLE) semitones from as recorded */
        if (p->dv[lane & 15][0] != DRUM_M_SAMPLE) return 0;
        v -= 64; buf[0] = v < 0 ? '-' : '+'; v = v < 0 ? -v : v;
        if (v >= 10) { buf[1] = (char)('0' + v / 10); buf[2] = (char)('0' + v % 10); buf[3] = 0; } else { buf[1] = (char)('0' + v); buf[2] = 0; }
        return buf;
    case GB_DK_RATIO:                                        /* (SAMPLE) the slot: U1 .. U24 */
        if (p->dv[lane & 15][0] != DRUM_M_SAMPLE) return 0;
        v++; buf[0] = 'U'; if (v >= 10) { buf[1] = (char)('0' + v / 10); buf[2] = (char)('0' + v % 10); buf[3] = 0; } else { buf[1] = (char)('0' + v); buf[2] = 0; }
        return buf;
    case GB_DK_WAVE: return WAV[v < 6 ? v : 0];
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

/* your kit: the zone's ADPCM at its pitch */
GB_HOT static int smp_kit_render(gb_voice *v, float *out)
{
    for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f;
    if (v->s.dsmp.ended) return 0;
    if (!gb_flash_ok) return 1;                                  /* (a save: silent, waiting) */
    const smp_zone *z = smp_zone_of(v->s.dsmp.zone);
    const uint8_t *d = smp_zone_data(v->s.dsmp.zone) + z->off;
    int pr = v->s.dsmp.pred, ix = v->s.dsmp.idx, end = 0;
    uint32_t pos = v->s.dsmp.pos;
    float fr = v->s.dsmp.frac, s0 = v->s.dsmp.s0, s1 = v->s.dsmp.s1, st = v->s.dsmp.step;
    float denv = v->s.dsmp.denv, dkf = v->s.dsmp.dkf, g = v->s.dsmp.gain;
    float lpk = v->s.dsmp.lpk, lp = v->s.dsmp.lp, drv = v->s.dsmp.drv, hv = v->s.dsmp.hv; int hold = v->s.dsmp.hold, hn = v->s.dsmp.hn;
    for (int i = 0; i < GB_BLOCK; i++) {
        if (end) break;
        fr += st;
        while (fr >= 1.0f) {
            fr -= 1.0f; s0 = s1;
            if (pos >= z->n) { end = 1; break; }
            uint32_t b = d[pos >> 1], c = (pos & 1u) ? b >> 4 : b & 15u;
            int step = smp_ima_step[ix], vd = step >> 3;
            if (c & 4u) vd += step;
            if (c & 2u) vd += step >> 1;
            if (c & 1u) vd += step >> 2;
            pr += (c & 8u) ? -vd : vd; pr = pr < -32768 ? -32768 : pr > 32767 ? 32767 : pr;
            ix += smp_ima_idx[c & 7u]; ix = ix < 0 ? 0 : ix > 88 ? 88 : ix;
            s1 = (float)pr * (1.0f / 32768.0f); pos++;
        }
        if (end) break;
        float s = (s0 + (s1 - s0) * fr) * g;
        if (lpk > 0.0f) {                                        /* (LoVE) a PULSE SAMPLE cell: LOFI, TONE, DRIVE */
            if (hn) { if (!hold) { hv = (float)(int)(s * (float)(64 / hn) + (s < 0.0f ? -0.5f : 0.5f)) / (float)(64 / hn); hold = hn; } hold--; s = hv; }   /* (rate, bits) */
            lp += (s - lp) * lpk; s = lp;
            if (drv > 0.0f) s = s * (1.0f + drv) / (1.0f + drv * gb_absf(s));
        }
        if (dkf < 1.0f) { s *= denv; denv *= dkf; if (denv < 2.5e-4f) end = 1; }
        out[i] = s;
    }
    v->s.dsmp.pos = pos; v->s.dsmp.pred = (int16_t)pr; v->s.dsmp.idx = (uint8_t)ix; v->s.dsmp.frac = fr; v->s.dsmp.s0 = s0; v->s.dsmp.s1 = s1;
    v->s.dsmp.denv = denv; v->s.dsmp.ended = (uint8_t)end;
    v->s.dsmp.lp = lp; v->s.dsmp.hv = hv; v->s.dsmp.hold = (uint8_t)hold;
    return !end;
}

GB_HOT static int drum_render(gb_voice *v, const gb_patch *p, const gb_mod *m, float *out)
{
    (void)m;
    (void)p;
    if (v->s.dsmp.smp == 1) return smp_kit_render(v, out);
    if (v->s.dlxr.smp == 3) return lxr_render(v, out);
    for (int i = 0; i < GB_BLOCK; i++) out[i] = 0.0f;           /* (smp 2: a hit during a save, silent) */
    return 0;
}
const gb_engine gb_eng_drum = { "DRUM", ED, 8, 1, drum_start, drum_render, drum_release, 0, drum_block };
