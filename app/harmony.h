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

/* ---- (LoVE) OMNI: HALO's two split keyboards, after two FM-1 firmwares (README, Credits). Notes in, notes out: the FM-1's
 * keys are the notes 53..79 (F3..G5), a MIDI keyboard's its own. Portable, no state.
 *   SPLIT (OFFWORLD's): left of the POINT the keys play DROP octaves down, their lowest note the ROOT; from it up the
 *         melody FOLLOWs: OFF as played, SNAP down to the scale from the root, WHITE the scale on the white keys, or (LoVE's
 *         own) HARP: the white keys strum the notes held on the left. EPIC: root, fifth and octave from one key
 *   OMNI  (FoMni's, the Omnichord): the black keys are 11 chord buttons, the white ones the strum plate: each three keys the
 *         chord's root, 3rd and 5th, folded into a window an octave higher each time */
enum { OM_OFF, OM_SPLIT, OM_OMNI };
enum { OF_OFF, OF_SNAP, OF_WHITE, OF_HARP, OF_N };
#define OC_N 9                                    /* the chord types: "" m 7 M7 m7 dim aug sus4 add9 */
#define OMNI_BTN 11
/* the settings, a byte each, as a project keeps them */
enum { OMV_MODE, OMV_HOLD, OMV_POINT, OMV_XPOINT, OMV_FOLLOW, OMV_DROP, OMV_EPIC, OMV_SUS, OMV_RING, OMV_LEVEL, OMV_BASS,
       OMV_PADS, OMNI_BYTES = OMV_PADS + OMNI_BTN };   /* POINT: a note, the FM-1's; XPOINT: a MIDI keyboard's; RING: 0 RING 1 FOLLOW; PADS: root | type << 4 */
extern const char *const omni_type_name[OC_N];
void omni_default(uint8_t *o);
void omni_check(uint8_t *o);                      /* out of range: the default */
int omni_button(int n);                           /* a black key's chord button 0..10, -1 a white key */
int omni_chord(int root, int type, uint8_t *out); /* the bass (C2..B2) and the three notes (F#3..F4), lowest first: 4 */
int omni_string(int root, int type, int n, int oct);   /* the note a white key n plucks */
int omni_follow(int follow, int scale, int root, int point, int n);   /* the melody's note for the key n, -1: none */
int omni_harp(const uint8_t *low, int nlow, int root, int point, int n);   /* FOLLOW HARP, -1: none */
int omni_fifth(int scale, int root, int n);       /* EPIC's fifth over n: the scale's note nearest it (scale < 0: perfect) */
int omni_shift(int scale, int key, int root, int pc);   /* how far a bass written in key moves its note pc to follow root */
void omni_name(const uint8_t *n, int cnt, int root, char *out);   /* the chord these notes make: "Am7" (9 bytes) */
