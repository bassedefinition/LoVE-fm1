/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's bridge to the LXR sound engine (engine/lxr: the LXR firmware by Erica Synths, as Tack ports it; modified
 * for LoVE, see NOTICE-LoVE.md). Plain C, none of the engine's headers: LoVE's engine/drumx.c calls only these.
 * The engine is one, shared: six sound engines (3 drums, snare, cymbal, hi-hat) and seven triggers (the hat's two). */
#pragma once
#include <stdint.h>

#define LLXR_ENGINES 6                   /* drum 1..3, snare, cymbal, hi-hat */
#define LLXR_TRIGS 7                     /* their triggers: the hat closed (5) and open (6) */

#define LLXR_NKITS 5                     /* INIT (the engine's), BUD, BLOOM, BUD2, BLOOM2 (kits.c) */
extern const uint8_t *const llxr_kits[LLXR_NKITS - 1];
extern const uint16_t llxr_kit_len[LLXR_NKITS - 1];

void llxr_init(void);                     /* the engine, the init kit */
void llxr_select_kit(int k);              /* the engine started if it wasn't, kit k loaded if it isn't the one playing */
int llxr_kit_size(void);                 /* bytes a kit holds (its parameters) */
void llxr_load_kit(const uint8_t *kit);  /* a whole kit (as the device loads one) */
void llxr_init_kit(uint8_t *kit);        /* the factory init kit's values */
void llxr_set_param(int param, int value);
/* (LoVE) a sound's own shape on the engine its trigger plays, just before llxr_trigger: its decay in steps from the
 * kit's (-4 .. +3), and the LLXR_NSHAPE offsets (TONE, RESO, DRIVE, PUNCH; -64 .. 63) added to the kit's */
#define LLXR_NSHAPE 9                    /* (LoVE) and SWP T, SNAP, ATTACK, CURVE, GRIT (FM, NOISE, METAL): the MOTION page */
#define LLXR_DEC_MAX 112                 /* the longest a sound's own decay takes one (higher: some never end) */
/* (LoVE) fine: the sound's own decay time, in eighths of an octave from the one dsteps gives (-32 .. +31: x1/16 ..
 * x15), on the LXR's own curve (its envelope's time is (1 + 1998 x) / (1 - x), x the value / 127): even steps of
 * time wherever the kit's value is (the value's own steps are 17 x apart at its bottom, 2 % in its middle) */
void llxr_shape(int trig, int dsteps, const int8_t *off, int fine);
int llxr_has_shape(int trig, int k);      /* does that engine have it (PUNCH: the 3 drums and the snare) */
int llxr_get_param(int param);
void llxr_block(void);                    /* once a block, before llxr_render: the LFOs, the modulations, the envelopes */
void llxr_trigger(int trig, int note, int vel);   /* note 60: the voice's own pitch; vel 1..127 */
int llxr_engine_of(int trig);             /* the sound engine a trigger plays (the hats share one) */
/* one block (64 frames) of a sound engine into out (-1..1); returns 0 once it has ended (its envelope stopped and
 * its tail rung out): a silent engine is not computed at all */
int llxr_render(int eng, float *out);
int llxr_sounding(int eng);
int llxr_vel_vol(int eng);                /* 1: the kit turns its velocity into its volume (else the caller does) */
int llxr_pan(int eng);                    /* 0 (left) .. 127 */
