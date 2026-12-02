/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) ACID: the BASS track's 303. The sound is X0X's bass303.c (Mr-Roboto / Charles Vestal's X0X, GPL-3.0: a
 * port of Robin Schmidt's Open303, MIT, with schwung-303's drive), taken as it is; this file puts it behind
 * SLOOP's engine interface.
 *   E0 CUT    E1 RES    E2 ENV (env mod)    E3 DEC (decay)      : the 303's four knobs, on the MiniLab's encoders
 *   E4 ACC (accent)     E5 WAVE (SAW, SQR)  E6 DRIV (soft drive) E7 SLID (slide time, Devilfish: 2 .. 360 ms)
 * Mono: one 303 a track (two at most at once). Its own envelopes (the 303's decay and accent; no ADSR). A note played
 * while another is held (LEGATO, the default, or the sequencer's SLIDE) slides to it without a new attack, as a 303.
 * ACCENT: the sequencer's accent (velocity above 127). The voice layer's filter offsets (LFO > FLT, ENV > FLT, the
 * accent's) move CUT. */
#include "engine.h"
#include "bass303.h"

#define ACID_N 2
#ifndef ACID_ANALOG
#define ACID_ANALOG 0.0f                     /* (LoVE) bass303_set_analog: 0 .. 1; Loup prefers Open303 pure (2026-12-02) */
#endif
static bass303_t acid[ACID_N];
static uint8_t acid_trk[ACID_N] = { 0xFF, 0xFF }, acid_note[ACID_N];
static uint32_t acid_age[ACID_N];

static const gb_pd ED[8] = { { 0, 127, 64 }, { 0, 127, 80 }, { 0, 127, 64 }, { 0, 127, 50 },
                             { 0, 127, 64 }, { 0, 1, 0 }, { 0, 127, 0 }, { 0, 127, 21 } };
#define SLOT(v) ((v)->s.raw[0])

static int slot_for(int t)
{
    int old = 0;
    for (int i = 0; i < ACID_N; i++) if (acid_trk[i] == t) return i;
    for (int i = 0; i < ACID_N; i++) if (acid_trk[i] == 0xFF) return i;
    for (int i = 1; i < ACID_N; i++) if (gb_blocks - acid_age[i] > gb_blocks - acid_age[old]) old = i;
    return old;                           /* (a third track on ACID: the one not heard the longest gives its 303) */
}
static void pot(bass303_t *b, int i, int v) { if (b->pot[i] != v) bass303_set(b, i, v); }
static void pots(bass303_t *b, const gb_patch *p, float cut)
{
    int c = gb_ev(p, 0) + (int)(cut + (cut >= 0.0f ? 0.5f : -0.5f));
    pot(b, BASS303_CUTOFF, c < 0 ? 0 : c > 127 ? 127 : c);
    pot(b, BASS303_RESO, gb_ev(p, 1));
    pot(b, BASS303_ENVMOD, gb_ev(p, 2));
    pot(b, BASS303_DECAY, gb_ev(p, 3));
    pot(b, BASS303_ACCENT, gb_ev(p, 4));
    pot(b, BASS303_WAVE, gb_ev(p, 5));
    pot(b, BASS303_DRIVE, gb_ev(p, 6));
    pot(b, BASS303_SLIDE, gb_ev(p, 7));
}
static void acid_start(gb_voice *v, const gb_patch *p, int fresh)
{
    int i = slot_for(v->track);
    bass303_t *b = &acid[i];
    if (acid_trk[i] != v->track) {        /* a 303 of its own: from power-on */
        bass303_init(b);
        bass303_set(b, BASS303_DRVTYPE, BASS303_DRV_SOFT);
        bass303_set_analog(b, ACID_ANALOG);   /* (LoVE) the filter's squelch: off, Open303 exactly (Loup's choice) */
        acid_trk[i] = v->track;
    }
    SLOT(v) = (uint8_t)i;
    acid_age[i] = gb_blocks;
    pots(b, p, 0.0f);
    bass303_note_on(b, v->note, v->vel > 1.0f, !fresh && b->gate);   /* (played again while held: a slide) */
    acid_note[i] = v->note;
}
static int acid_render(gb_voice *v, const gb_patch *p, const gb_mod *m, float *out)
{
    int i = SLOT(v);
    if (i >= ACID_N || acid_trk[i] != v->track) { for (int k = 0; k < GB_BLOCK; k++) out[k] = 0.0f; return 0; }   /* (its 303 went to another track) */
    bass303_t *b = &acid[i];
    pots(b, p, m->cut);
    if (v->state == V_ON && v->note != acid_note[i]) {       /* LEGATO: the voice layer moved the note, the 303 slides */
        bass303_note_on(b, v->note, v->vel > 1.0f, 1);
        acid_note[i] = v->note;
    }
    bass303_render(b, out, GB_BLOCK);
    acid_age[i] = gb_blocks;
    return b->gate || b->amp_y > 1e-5f;
}
static void acid_release(gb_voice *v, const gb_patch *p)
{
    int i = SLOT(v);
    if (i < ACID_N && acid_trk[i] == v->track) bass303_note_off(&acid[i]);
}
const gb_engine gb_eng_acid = { "ACID", ED, 1, 1, acid_start, acid_render, acid_release, 0, 0 };
