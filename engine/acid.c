/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) ACID: the BASS track's 303. The sound is X0X's bass303.c (Mr-Roboto / Charles Vestal's X0X, GPL-3.0: a
 * port of Robin Schmidt's Open303, MIT, with schwung-303's drive), taken as it is; this file puts it behind
 * SLOOP's engine interface.
 *   E0 CUT    E1 RES    E2 ENV (env mod)    E3 DEC (decay)      : the 303's four knobs, on the MiniLab's encoders
 *   E4 ACC (accent)     E5 WAVE (SAW, REESE, 808, SQR)  E6 DRIV (soft drive) E7 SLID (slide time, Devilfish: 2 .. 360 ms)
 * Mono: one 303 a track (two at most at once). Its own envelopes (the 303's decay and accent; no ADSR). A note played
 * while another is held (LEGATO, the default, or the sequencer's SLIDE) slides to it without a new attack, as a 303.
 * (project 25) the Devilfish extras, on values the 303 left unused (engine.h SP_A_*): DEC WIDE, ACC DEC, SOFT ATK,
 * SUB, TRACK, PW, MUFFLER, FM.
 * ACCENT: the sequencer's accent (velocity above 127), or a note at velocity 127 (Bassbot TT-303). The voice layer's filter offsets (LFO > FLT, ENV > FLT, the
 * accent's) move CUT. */
#include "engine.h"
#include "bass303.h"

#define ACID_N 2
/* (LoVE, Loup 2026-12-19, as his Bassbot TT-303) accented: the sequencer's ACCENT (above 127) or a note at velocity 127,
 * from MIDI, a recorded take or the roll (127 / 127 in float: just under 1, hence the margin) */
#define ACID_ACC_VEL 0.996f
#ifndef ACID_DIODE
#define ACID_DIODE -1.0f                     /* (LoVE) bass303_set_analog: 0 .. 1; DIODE, the default (Loup 2026-12-19: "vraiment parfaite") */
#endif
static bass303_t acid[ACID_N];
static uint8_t acid_trk[ACID_N] = { 0xFF, 0xFF }, acid_note[ACID_N];
static uint32_t acid_age[ACID_N];

static const gb_pd ED[8] = { { 0, 127, 64 }, { 0, 127, 80 }, { 0, 127, 64 }, { 0, 127, 50 },
                             { 0, 127, 64 }, { 0, 3, 0 }, { 0, 127, 0 }, { 0, 127, 21 } };
#define SLOT(v) ((v)->s.raw[0])
/* (LoVE, Loup 2026-12-19: artefacts in the release) the note that owns its 303: a voice of an older note (POLY, UNISON,
 * or a released one turned into a stolen voice's tail) renders it no more, else the one 303 ran twice a block */
#define GEN(v) ((v)->s.raw[1])
static uint8_t acid_gen[ACID_N];

static int slot_for(int t)
{
    int old = 0;
    for (int i = 0; i < ACID_N; i++) if (acid_trk[i] == t) return i;
    for (int i = 0; i < ACID_N; i++) if (acid_trk[i] == 0xFF) return i;
    for (int i = 1; i < ACID_N; i++) if (gb_blocks - acid_age[i] > gb_blocks - acid_age[old]) old = i;
    return old;                           /* (a third track on ACID: the one not heard the longest gives its 303) */
}
/* (LoVE) the pots between their steps: the track's glided knobs (gb_track.ks) and the cutoff's ENV / LFO, not
 * rounded to the pot's 1/127 (a stair as a knob turned, as an LFO swept); each set only when it moved */
static float acid_pf[ACID_N][8];
/* (LoVE, Loup 2026-12-07) WAVE: SAW REESE 808 SQR (SQR last: the 0..1 that SQR was stays SQR in older projects) */
static const uint8_t WAVES[4] = { BASS303_WAVE_SAW, BASS303_WAVE_REESE, BASS303_WAVE_SINE, BASS303_WAVE_SQUARE };
static void pot(bass303_t *b, float *last, int i, float v) { if (*last != v) { *last = v; bass303_setf(b, i, v); } }
static void pots(bass303_t *b, float *pf, const float *e, float cut)
{
    pot(b, &pf[0], BASS303_CUTOFF, gb_clampf(e[0] + cut, 0.0f, 127.0f));
    pot(b, &pf[1], BASS303_RESO, e[1]);
    pot(b, &pf[2], BASS303_ENVMOD, e[2]);
    pot(b, &pf[3], BASS303_DECAY, e[3]);
    pot(b, &pf[4], BASS303_ACCENT, e[4]);
    { int w = (int)(e[5] + 0.5f); pot(b, &pf[5], BASS303_WAVE, (float)WAVES[w < 0 ? 0 : w > 3 ? 3 : w]); }
    pot(b, &pf[6], BASS303_DRIVE, e[6]);
    pot(b, &pf[7], BASS303_SLIDE, e[7]);
}
/* (LoVE, project 25) the Devilfish extras, from the sound's values (engine.h SP_A_*): each set when it moved */
static const uint8_t XS[7] = { SP_A_WIDE, SP_A_SOFT, SP_A_SUB, SP_A_TRACK, SP_A_PW, SP_A_MUFFLE, SP_A_FM },
                     XB[7] = { BASS303_DECWIDE, BASS303_SOFTATK, BASS303_SUB, BASS303_TRACK, BASS303_PW, BASS303_MUFFLE, BASS303_FM };
static float acid_x[ACID_N][8];
static void extras(bass303_t *b, float *last, const float *q)
{
    for (int k = 0; k < 7; k++) if (last[k] != q[XS[k]]) { last[k] = q[XS[k]]; bass303_set(b, XB[k], gb_pv(q, XS[k])); }
    if (last[7] != q[SP_A_ACCDEC]) { last[7] = q[SP_A_ACCDEC]; bass303_set(b, BASS303_ACCDEC, gb_pv(q, SP_A_ACCDEC)); }
}
static void acid_start(gb_voice *v, const gb_patch *p, int fresh)
{
    int i = slot_for(v->track);
    bass303_t *b = &acid[i];
    v->pan_l *= 1.4125f; v->pan_r *= 1.4125f;   /* (LoVE 2026-12-20, Loup "ACID le plus faible": +3 dB, measured in a mix: host/twin.c levels) */
    if (acid_trk[i] != v->track) {        /* a 303 of its own: from power-on */
        bass303_init(b);
        bass303_set_analog(b, ACID_DIODE);    /* (LoVE) the filter's squelch: the diodes' (DIODE, the default) */
        acid_trk[i] = v->track;
        for (int k = 0; k < 8; k++) { acid_pf[i][k] = -1.0f; acid_x[i][k] = -1.0f; }
    }
    extras(b, acid_x[i], p->p);
    SLOT(v) = (uint8_t)i;
    GEN(v) = ++acid_gen[i];
    acid_age[i] = gb_blocks;
    { float e[8]; for (int k = 0; k < 8; k++) e[k] = (float)gb_ev(p, k); pots(b, acid_pf[i], e, 0.0f); }
    bass303_note_on(b, v->note, v->vel > ACID_ACC_VEL, !fresh && b->gate);   /* (played again while held: a slide) */
    acid_note[i] = v->note;
}
static int acid_render(gb_voice *v, const gb_patch *p, const gb_mod *m, float *out)
{
    int i = SLOT(v);
    if (i >= ACID_N || acid_trk[i] != v->track || GEN(v) != acid_gen[i]) { for (int k = 0; k < GB_BLOCK; k++) out[k] = 0.0f; return 0; }   /* (its 303 went to another track) */
    bass303_t *b = &acid[i];
    /* (LoVE, Loup 2026-12-02: "laisse un switch pour l'autre mode") the filter's mode, on the track's FILTER TYPE
     * (free on ACID): 0 DIODE (the diodes' squeeze, the default), 1 PURE (Open303, linear), 2 ANALOG (the squeeze full) */
    static const float AN[3] = { ACID_DIODE, 0.0f, 1.0f };   /* (LoVE, Loup 2026-12-19: DIODE first, the default) */
    bass303_set_analog(b, AN[gb_pv(p->p, SP_FTYPE) % 3]);
    b->sat = p->p[SP_A_SAT];   /* (LoVE, Loup 2026-12-20) SAT: the squeeze, 0 = clean (0..127 kept as 0..1) */
    bass303_set_dist(b, (int)(p->p[SP_A_DIST] * 3.0f + 0.5f));
    pots(b, acid_pf[i], m->ke, m->cut);
    extras(b, acid_x[i], p->p);
    if (v->state == V_ON && v->note != acid_note[i]) {       /* LEGATO: the voice layer moved the note, the 303 slides */
        bass303_note_on(b, v->note, v->vel > ACID_ACC_VEL, 1);
        acid_note[i] = v->note;
    }
    bass303_render(b, out, GB_BLOCK);
    acid_age[i] = gb_blocks;
    return b->gate || b->amp_y > 1e-4f;   /* (-80 dB: 808's tail ends there) */
}
static void acid_release(gb_voice *v, const gb_patch *p)
{
    int i = SLOT(v);
    if (i < ACID_N && acid_trk[i] == v->track && GEN(v) == acid_gen[i]) bass303_note_off(&acid[i]);
}
const gb_engine gb_eng_acid = { "ACID", ED, 1, 1, acid_start, acid_render, acid_release, 0, 0 };
