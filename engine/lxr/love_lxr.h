/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's bridge to the LXR sound engine (engine/lxr: the LXR firmware by Erica Synths, as Tack ports it; modified
 * for LoVE, see NOTICE-LoVE.md). Plain C, none of the engine's headers: LoVE's engine/drumx.c calls only these.
 * The engine is one, shared: six sound engines (3 drums, snare, cymbal, hi-hat) and seven triggers (the hat's two). */
#pragma once
#include <stdint.h>

#define LLXR_ENGINES 6                   /* drum 1..3, snare, cymbal, hi-hat */
#define LLXR_TRIGS 7                     /* their triggers: the hat closed (5) and open (6) */

void llxr_init(void);                     /* the engine, its one kit (the init kit: LoVE's PULSE) */
void llxr_ready(void);                    /* the engine started if it wasn't (its first call builds its tables) */
void llxr_set_param(int param, int value);
/* (LoVE, project 24) one kit, each of its 16 sounds its own: a MODEL (the sound engine it plays) and its rows, absolute
 * values set on that engine just before its hit (llxr_play). The 3 DRUM engines are shared by every DRUM sound (the
 * oldest or a silent one takes a hit); SNARE and CLAP play the snare engine, HAT and OPEN HAT the hat's, CYMBAL the
 * cymbal's: two sounds on one of those end each other, as before. What no row sets is the init kit's. */
enum { LLXR_M_DRUM, LLXR_M_SNARE, LLXR_M_CLAP, LLXR_M_HAT, LLXR_M_OHAT, LLXR_M_CYM, LLXR_M_BELL, LLXR_NMODEL };   /* (CLAP, BELL: LoVE's own, drum.c) */
enum { LLXR_PITCH, LLXR_WAVE, LLXR_RATIO, LLXR_TONE, LLXR_RESO, LLXR_TYPE, LLXR_DRIVE, LLXR_PUNCH, LLXR_SWEEP,
       LLXR_SNAP, LLXR_CLICK, LLXR_ATK, LLXR_CURVE, LLXR_GRIT, LLXR_LOFI, LLXR_BEND, LLXR_DEC, LLXR_NROW };
#define LLXR_DEC_MAX 112                 /* the longest decay a sound takes (higher: some never end) */
int llxr_row_has(int model, int row);    /* does that model have the row (PUNCH SWEEP BEND: DRUM SNARE CLAP) */
int llxr_row_min(int row);
int llxr_row_max(int row);
/* the init kit's value of a row on the engine a trigger plays (0..6: the 3 drums, snare, cymbal, hat closed, open) */
int llxr_row_init(int trig, int row);
int llxr_model_of(int trig);             /* the model a trigger's engine is (DRUM, SNARE, CYM, HAT, OHAT) */
/* (LoVE) a decay value dsteps steps from b (-4 .. +3: a fifth shorter a step down, a quarter of the room to
 * LLXR_DEC_MAX up), then fine eighths of an octave of its time (-32 .. +31) on the LXR's own curve (time
 * (1 + 1998 x) / (1 - x), x the value / 127) */
int llxr_decay(int b, int dsteps, int fine);
/* a sound's hit: its rows on the engine it takes (dsteps: the kit's DECAY, steps), its note and velocity (1..127);
 * key: the sound (a DRUM sound hit again takes its own engine back). Returns the engine (0..5). */
int llxr_play(int model, const uint8_t *rows, int dsteps, int note, int vel, int key);
int llxr_get_param(int param);
void llxr_block(void);                    /* once a block, before llxr_render: the LFOs, the modulations, the envelopes */
/* one block (64 frames) of a sound engine into out (-1..1); returns 0 once it has ended (its envelope stopped and
 * its tail rung out): a silent engine is not computed at all */
int llxr_render(int eng, float *out);
int llxr_sounding(int eng);
/* (LoVE) a SNAP on out, for a sound that has no LXR engine (cymbal.c): CLICK's recording (2..13; below: a tick of the noise x), at level
 * vol; *ph where it is, *env the tick's, falling by k a sample. Returns vol, 0 once it is over */
float llxr_click(int click, uint32_t *ph, float vol, float *env, float k, const float *x, float *out);
int llxr_vel_vol(int eng);                /* 1: the kit turns its velocity into its volume (else the caller does) */
int llxr_pan(int eng);                    /* 0 (left) .. 127 */
