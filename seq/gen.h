/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's generators (gen.c): one small generator a track, linked by a bus. They write ordinary SLOOP events (a
 * seq_pat's ev[]), so what they make stays editable, undoable and saved like a pattern played by hand.
 *   DRUMS   GRIDS (Mutable Instruments' 5x5 map, X / Y, a density a voice) or EUCLID (pulses a voice)
 *   BASS    ACID: a 16-step 303 line in the project's scale, gates, accents and slides (after the TB-3PO idea)
 *   PAD     CHORDS: a progression in the scale (I to VII), voice-led, on a chosen rhythm
 *   SAMPLE  CHOP: Euclidean hits that walk or shuffle the slices, with stutters (ratchets)
 * The bus, written in that order (DRUMS -> PAD -> BASS -> SAMPLE), links them: the kick's steps (the bass avoids or
 * follows them), the drums' accents (the bass's), the PAD's chord roots (the bass's notes on the strong steps), the
 * hats' energy (the sample's stutters). A global DENSITY moves every generator at once.
 * Everything comes from the seed and the settings: the same ones give the same pattern (deterministic, no state).
 * MUTATE mixes a new line into the pattern as it is (a hand-played one too): about a quarter of the steps, the
 * anchors kept (the drums' 1-2-3-4, the bass's 1 and 3).
 * Ideas from X0X-RMX (Grids, TB-3PO), SHIFL (GEN / MUT / EVL by role), MYCEL-8 (DENSITY, locks), ALTER (dice,
 * CHAOS). No hardware, no allocation: the PC tests it (tests/gen_test.c). */
#pragma once
#include <stdint.h>
#include "seq.h"

enum { GEN_DRUMS, GEN_BASS, GEN_PAD, GEN_SAMPLE, GEN_NROLE };
/* each role's settings, p[] (0..255 unless said) */
enum { GD_MODE, GD_X, GD_Y, GD_KICK, GD_SNARE, GD_HAT, GD_CHAOS };          /* MODE: GEN_GRIDS / GEN_EUCLID */
enum { GB_DENS, GB_SLIDE, GB_ACCENT, GB_OCT, GB_KICK, GB_FOLLOW };          /* SLIDE, ACCENT %; OCT 0..2; KICK 0..200:
                                                                               0 avoids the kick, 100 ignores, 200 on it;
                                                                               FOLLOW: bit 0 the PAD's roots, bit 1 the
                                                                               drums' accents */
enum { GP_LEN, GP_COLOR, GP_RHYTHM, GP_DENS };                              /* LEN 1..8 chords; COLOR 0 triad 1 7th 2 9th;
                                                                               RHYTHM 0 held 1 halves 2 pushed 3 euclid */
enum { GS_DENS, GS_SLICES, GS_ROT, GS_SHUFFLE, GS_STUTTER, GS_ENERGY };     /* SLICES 1..32; ROT 0..15; SHUFFLE,
                                                                               STUTTER %; ENERGY: the hats' pull, % */
enum { GEN_GRIDS, GEN_EUCLID };
#define GEN_NP 8

typedef struct {
    uint32_t seed;
    uint8_t lock;                        /* DICE and CHAOS pass it by */
    uint8_t evolve;                      /* 0 off, else a MUTATE every that many loops (4, 8, 16: the firmware counts) */
    uint8_t p[GEN_NP];
} gen_part;
typedef struct {
    uint8_t root, scale;                 /* the project's key (harmony.h: 0..11, SCALE_*) */
    uint8_t density;                     /* every generator's density pushed: 64 as set, 0 sparse .. 127 full */
    gen_part part[GEN_NROLE];
} gen_cfg;

/* what one generator leaves the next ones: bits a step (128 steps) and the PAD's roots */
typedef struct {
    uint32_t kick[4], accent[4], hat[4];
    uint8_t root[SEQ_MAXSTEPS];          /* the chord's root sounding at each step (a MIDI note), 0xFF none */
    uint8_t has_drums, has_pad;
} gen_bus;

void gen_defaults(gen_cfg *g, uint32_t seed);
void gen_bus_clear(gen_bus *b);
/* role's pattern of `steps` steps into out->ev / out->n (its steps, locks untouched); the bus read, and written
 * for the roles after it. The events are in tick order; 0 if the pattern was full (the rest left out) */
int gen_render(const gen_cfg *g, int role, gen_bus *bus, int steps, seq_pat *out);
/* the bus as a pattern already there would leave it (a hand-played drum track still steers the bass) */
void gen_bus_from(gen_bus *bus, int role, const seq_pat *p);
/* MUTATE: about amount % of `cur`'s steps (anchors kept) replaced by a new line's (the seed moved on: *seed); out:
 * the events, cur's steps, no locks (the caller keeps the pattern's own) */
int gen_mutate(const gen_cfg *g, int role, gen_bus *bus, uint32_t *seed, int amount, const seq_pat *cur, seq_pat *out);
/* DICE: a new seed for a part (not a locked one); CHAOS: every part not locked */
void gen_dice(gen_cfg *g, int role, uint32_t entropy);
void gen_chaos(gen_cfg *g, uint32_t entropy);
uint32_t gen_rand(uint32_t *r);         /* xorshift32 (0 seeds as 1) */
