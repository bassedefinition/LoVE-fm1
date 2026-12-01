/* SPDX-License-Identifier: GPL-3.0-only
 * The key, scales and chords (harmony.c), as SLOOP's SEL: what a key of the FM-1 plays on a synth track.
 *   KEYS  OFF: every key chromatic · SNAP: rounded down to the scale · WHITE: the white keys walk the scale from
 *         C4 (C4 = the root), the black keys silent
 *   CHORD OFF, TRIAD (1 3 5), 7TH (1 3 5 7), 9TH (1 3 7 9), SUS4 (1 4 5), POWER (1 5 8): the white keys play the
 *         chords of the scale, C4 the I chord, D4 the II...; with the chromatic scale, the chords come from the
 *         minor one
 *   CHORD+ a black key held changes the chord: F# major <-> minor, G# adds the 7th, A# sus4, C# adds the 9th,
 *         D# an inversion (both octaves of black keys; several at once)
 * Portable, no state: the PC tests it (tests/harmony_test.c). */
#pragma once
#include <stdint.h>

enum { KEYS_OFF, KEYS_SNAP, KEYS_WHITE, KEYS_N };
enum { CH_OFF, CH_TRIAD, CH_7TH, CH_9TH, CH_SUS4, CH_POWER, CH_N };
enum { CP_MINMAJ = 1, CP_7TH = 2, CP_SUS4 = 4, CP_9TH = 8, CP_INV = 16 };   /* CHORD+ */
#define SCALE_N 16

typedef struct { uint8_t root, scale, keys, chord; int8_t transpose; } harm_cfg;   /* root 0..11 (C..B) */

extern const char *const harm_scale_name[SCALE_N], *const harm_keys_name[KEYS_N], *const harm_chord_name[CH_N];
extern const char *const harm_note_name[12];

/* the notes a key plays (out: up to 5, lowest first); 0: none (a black key with KEYS WHITE or a chord mode).
 * key: 0..26 (F3..G5); oct: the octave shift; plus: the CHORD+ black keys held (CP_*) */
int harm_notes(const harm_cfg *c, int key, int oct, int plus, uint8_t *out);
/* (LoVE) the scale's d-th note above base (d < 0: below), and how many notes it has: the generators' (seq/gen.c) */
int harm_degree(int scale, int base, int d);
int harm_scale_size(int scale);
int harm_plus_of_key(int key);                    /* the CHORD+ bit of a black key, 0 for a white one */
/* a white key's chord, named (C, Dm, Bdim, G7...): what the SEL screen shows on its tile */
void harm_chord_label(const harm_cfg *c, int white, char *out);

/* ---- (LoVE) OMNI: the PAD as an Omnichord. The keys (0..26: F3..G5) are chord buttons and a harp.
 *   SPLIT (as OFFWORLD's split): left of the split point, the white keys pick the scale's chords (F3 = I, G3 = II ..
 *         E4 = VII with the split at 12, F4), the black keys are CHORD+ (F# minor / major, G# 7th, A# sus4, C# 9th,
 *         D# inversion); from the split point up, every key is a string
 *   FOMNI (as FoMni-1): the 11 black keys pick the chords (I .. VII, then I .. IV with their 7th), the 16 white keys
 *         are the strings
 * A string plays the chord's notes upwards, as the Omnichord's strum plate: string s = the chord's (s mod n)-th note,
 * (s / n) octaves up, from the octave of `oct` (0: the chord's root around C3). Portable, no state. */
enum { OMNI_SPLIT, OMNI_FOMNI };
enum { OMNI_NONE, OMNI_CHORD, OMNI_PLUS, OMNI_STRING };
typedef struct { uint8_t layout, split; int8_t oct; } omni_cfg;     /* split: the harp's first key (SPLIT), 12 = F4 */
/* what a key is: OMNI_CHORD (*v the degree, *plus a CHORD+ it brings: FOMNI's 7ths), OMNI_PLUS (*v the CHORD+ bit),
 * OMNI_STRING (*v the string) */
int omni_key(const omni_cfg *o, int key, int *v, int *plus);
/* the chord of a degree (0 = I) in c's key and scale (c->chord: its colour, CH_OFF as TRIAD), with CHORD+: its notes,
 * lowest first (up to 5), the root in the octave from C3 */
int omni_chord(const harm_cfg *c, int degree, int plus, uint8_t *out);
/* a string's note over a chord (its notes, n of them, as omni_chord gave them) */
int omni_string(const omni_cfg *o, const uint8_t *chord, int n, int string);
