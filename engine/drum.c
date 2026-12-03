/* SPDX-License-Identifier: GPL-3.0-only
 * DRUM: the drum track (engine/drum.h). A key plays one of 16 sounds (the note modulo 16), in SLOOP's order of the
 * drum track's white keys: KICK, KICK 2, SNARE, CLAP, HAT, OPEN HAT, PEDAL, RIM, SNARE 2, LOW TOM, HI TOM, CRASH,
 * RIDE, SHAKER, CONGA, COWBELL.
 *   E0 KIT    0..4: the LXR engine's kits (engine/lxr, via Tack); 5..28: your sample slots as kits (U1..U24: a slot is as long as it needs, so one kit is one slot)
 *   E1 TUNE   the whole kit, semitones          E2 DECAY  the whole kit: shorter, -4 .. 0
 * and each sound's own TUNE (-8 .. +7), DECAY and level, and on an LXR kit its TONE, RESO, DRIVE and PUNCH (dx), its SWP T, SNAP,
 * ATTACK, CURVE and FM / NOISE / METAL (dy); on any kit its PAN, CHOKE group and VELO (dy). A closed or pedal hat ends the open one. Both kinds read the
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
const char *const gb_dkit_names[GB_NKITS] = { "X-INIT", "X-BUD", "X-BLOOM", "X-BUD2", "X-BLOOM2", "U1", "U2", "U3", "U4", "U5", "U6", "U7", "U8", "U9", "U10", "U11", "U12", "U13", "U14", "U15", "U16", "U17", "U18", "U19", "U20", "U21", "U22", "U23", "U24" };

/* (LoVE) an LXR kit (engine/lxr): its six sound engines are shared by every track that plays one. The 16 sounds
 * go to its seven triggers (3 drums, snare, cymbal, the hat closed and open), some a few semitones off theirs; a hit
 * that takes a trigger another voice holds ends that voice (an LXR engine plays one hit at a time, as the hats choke) */
static const int8_t LXR_TRIG[16] = { 0, 1, 3, 2, 5, 6, 5, 2, 3, 2, 2, 4, 4, 5, 2, 4 };
static const int8_t LXR_OFS[16] = { 0, 0, 0, 0, 0, 0, -3, 7, 3, -5, 5, 0, 5, 12, 10, 12 };
#define LXR_GAIN 2.0f                                       /* (to level with the other kits: tests/level_tool.c) */
static uint32_t lxr_gen[LLXR_ENGINES], lxr_last = 0xFFFFFFFFu;
static void lxr_block(int kit)
{
    if (!gb_flash_ok) return;                              /* (its tables are in the flash window: fw/ram.ld) */
    llxr_select_kit(kit - GB_KIT_LXR);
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
static void lxr_start(gb_voice *v, int kit, int lane, int tune, int ds, const int8_t *dx, int fine, float gain)
{
    if (!gb_flash_ok) { v->s.dlxr.smp = 2; return; }      /* (during a save: silent, as the sampled kits) */
    llxr_select_kit(kit - GB_KIT_LXR);
    int trig = LXR_TRIG[lane], eng = llxr_engine_of(trig);
    float vel = gb_clampf(v->vel, 0.0f, 1.25f) * 101.6f;  /* 1: 102, the sequencer's accent (1.25): 127 */
    v->s.dlxr.smp = 3; v->s.dlxr.eng = (uint8_t)eng; v->s.dlxr.gen = ++lxr_gen[eng];
    v->s.dlxr.gain = gain * (llxr_vel_vol(eng) ? 1.0f : gb_clampf(v->vel, 0.0f, 1.25f));   /* (the velocity: the kit's, else
                                                                                               SLOOP's, the level) */
    llxr_shape(trig, ds, dx, fine);                          /* (LoVE) this sound's own decay and shape */
    llxr_trigger(trig, 60 + LXR_OFS[lane] + tune, (int)(vel + 0.5f));
    pan_to(v, (float)(llxr_pan(eng) + dx[LLXR_NSHAPE]) * (1.0f / 127.0f));   /* the kit's pan, (LoVE) and the sound's */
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
    if (kit < GB_KIT_USR) {
        int8_t o[LLXR_NSHAPE + 1];                           /* (LoVE) SHAPE, MOTION, GRIT, then the PAN */
        for (int k = 0; k < GB_DX_N; k++) o[k] = p->dx[lane][k];
        for (int k = 0; k < 4; k++) o[GB_DX_N + k] = dy[GB_DY_SWPT + k];
        o[GB_DX_N + 4] = dy[GB_DY_GRIT]; o[LLXR_NSHAPE] = dy[GB_DY_PAN];
        int dl = gb_dlev(p->ddec[lane]); lxr_start(v, kit, lane, tune, ds, o, p->ddk[lane], LXR_GAIN * (dl ? gb_db((float)dl) : 1.0f)); return;
    }
    if (dy[GB_DY_PAN]) pan_to(v, 0.5f + (float)dy[GB_DY_PAN] * (1.0f / 127.0f));   /* (LoVE) your kit's sound's PAN */
    memset(&v->s.dsmp, 0, sizeof v->s.dsmp);                 /* a user slot's kit */
    v->s.dsmp.smp = 1; v->s.dsmp.ended = 1;
    int zi = -1, gm = GM[lane];
    if (kit >= GB_NKITS || !gb_flash_ok || !smp_bank_ok()) return;
    zi = usr_zone(kit - GB_KIT_USR, gm);
    if (zi < 0) return;
    const smp_zone *z = smp_zone_of((uint32_t)zi);
    float semi = gb_clampf((float)(gm + tune) - (float)z->root16 * (1.0f / 16.0f), -96.0f, 127.0f);
    v->s.dsmp.zone = (uint16_t)zi; v->s.dsmp.ended = 0;
    v->s.dsmp.step = gb_minf(gb_exp2f(semi * (1.0f / 12.0f)) * (float)z->rate * (1.0f / 65536.0f), 8.0f);   /* (3.3.6: the zone's rate is 65536 x its rate / 44.1 kHz, as SAMPLE reads it; was / 44100: 1.49 x too fast) */
    v->s.dsmp.denv = 1.0f;
    v->s.dsmp.dkf = ds < 0 ? kdec(DK_SMP[ds + 4]) : 1.0f;
    v->s.dsmp.gain = lg * 2.43f;   /* (3.4.0: as loud as SLOOP's synthesised kits, K-weighted (tests/level_tool.c drums); was 1.35, their peaks) */
}
/* (LoVE) does a sound have that part of its shape: an LXR kit, and PUNCH on the 3 drums and the snare only */
int drum_has_shape(const gb_patch *p, int lane, int k) { return gb_ev(p, 0) < GB_KIT_USR && llxr_has_shape(LXR_TRIG[lane & 15], k); }
/* the choke: a closed hat (or the pedal) ends the open hat on the same track */
int drum_is_kick(int note) { return (note & 15) < 2; }
static int drum_choke(int note) { int l = note & 15; return l == 4 || l == 6; }    /* the closed hat, the pedal */
static int drum_choked(int note) { return (note & 15) == 5; }                      /* the open hat */
/* (LoVE) does a hit of note end the other's sound: the same CHOKE group (A B C), or the hats' (the open hat's 0) */
int drum_cuts(const gb_patch *p, int note, int other)
{
    int g = p->dy[note & 15][GB_DY_CHOKE], go = p->dy[other & 15][GB_DY_CHOKE];
    return go ? g == go : drum_choke(note) && drum_choked(other);
}

/* (LoVE) a sound's 12 own knobs: SHAPE (dx), MOTION and MIX (dy) */
static int8_t *dk_at(gb_patch *p, int lane, int f) { lane &= 15; return f < GB_DX_N ? &p->dx[lane][f] : &p->dy[lane][f - GB_DX_N]; }
int drum_knob_min(int f) { return f == GB_DX_N + GB_DY_CHOKE ? 0 : -64; }
int drum_knob_max(int f) { return f == GB_DX_N + GB_DY_CHOKE ? GB_DY_NCHOKE - 1 : 63; }
int drum_knob_get(const gb_patch *p, int lane, int f) { return f < 0 || f >= GB_DK_N ? 0 : *dk_at((gb_patch *)p, lane, f); }
void drum_knob_turn(gb_patch *p, int lane, int f, int d)
{
    if (f < 0 || f >= GB_DK_N || !drum_knob_name(p, lane, f)) return;
    int8_t *x = dk_at(p, lane, f);
    int v = *x + (f == GB_DX_N + GB_DY_CHOKE ? d : 2 * d), lo = drum_knob_min(f), hi = drum_knob_max(f);   /* (2 a detent; CHOKE 1) */
    *x = (int8_t)(v < lo ? lo : v > hi ? hi : v);
}
const char *drum_knob_name(const gb_patch *p, int lane, int f)
{
    static const char *const N[GB_DK_N] = { "TONE", "RESO", "DRIVE", "PUNCH", "SWP T", "SNAP", "ATTACK", "CURVE", "PAN", "CHOKE", "VELO", 0 };
    static const char *const GRIT[3] = { "FM", "NOISE", "METAL" };
    if (f < 0 || f >= GB_DK_N) return 0;
    int lxr = gb_ev(p, 0) < GB_KIT_USR, t = LXR_TRIG[lane & 15];
    if (f >= GB_DX_N + GB_DY_PAN && f <= GB_DX_N + GB_DY_VELO) return N[f];            /* (any kit) */
    if (!lxr) return 0;
    int k = f < GB_DX_N ? f : f == GB_DX_N + GB_DY_GRIT ? GB_DX_N + 4 : f;              /* (its row in llxr_shape) */
    if (!llxr_has_shape(t, k)) return 0;
    return f == GB_DX_N + GB_DY_GRIT ? GRIT[t < 3 ? 0 : t == 3 ? 1 : 2] : N[f];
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
        if (dkf < 1.0f) { s *= denv; denv *= dkf; if (denv < 2.5e-4f) end = 1; }
        out[i] = s;
    }
    v->s.dsmp.pos = pos; v->s.dsmp.pred = (int16_t)pr; v->s.dsmp.idx = (uint8_t)ix; v->s.dsmp.frac = fr; v->s.dsmp.s0 = s0; v->s.dsmp.s1 = s1;
    v->s.dsmp.denv = denv; v->s.dsmp.ended = (uint8_t)end;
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
