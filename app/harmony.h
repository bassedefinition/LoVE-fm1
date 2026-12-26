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

/* ---- (LoVE) HALO's two split keyboards, after two FM-1 firmwares (README, Credits): two modes that share nothing but the
 * track they play on, one on at a time. Notes in, notes out: the FM-1's keys are the notes 53..79 (F3..G5), a MIDI
 * keyboard's its own. Portable, no state.
 *   SPLIT (OFFWORLD's): left of the POINT the keys play DROP octaves down, their lowest note the ROOT; from it up the
 *         melody FOLLOWs: OFF as played, SNAP down to the scale from the root, WHITE the scale on the white keys. EPIC:
 *         root, fifth and octave from one key
 *   OMNI  (FoMni's, the Omnichord's): the black keys are chords, a BANK of them: from the left, five to an octave, a
 *         progression of four and the chord that turns it (A), then another (B) of four, the last a surprise. The white keys are
 *         the notes of the chord, three to an octave, always rising. AUTO plays the progression by itself */
enum { OM_OFF, OM_SPLIT, OM_OMNI };
enum { OF_OFF, OF_SNAP, OF_WHITE, OF_N };
/* the chord types (engine order: the ones a player looks for first in each family) */
enum { OC_MAJ, OC_MIN, OC_SUS2, OC_SUS4, OC_ADD9, OC_6, OC_M6, OC_7, OC_MAJ7, OC_MIN7, OC_9, OC_MAJ9, OC_MIN9, OC_11, OC_MIN11,
       OC_MMAJ7, OC_7B9, OC_DIM, OC_DIM7, OC_M7B5, OC_AUG, OC_N };
#define OMNI_BTN 10
#define OMNI_CH(root, type) ((uint8_t)((root) + 12 * (type)))   /* a chord in a byte: its root from the key's, its type */
/* the settings, a byte each, as a project keeps them: the mode, SPLIT's own (SPV_*), OMNI's own (OMV_*) */
enum { OMV_MODE,
       SPV_HOLD, SPV_POINT, SPV_XPOINT, SPV_FOLLOW, SPV_DROP, SPV_EPIC, SPV_LEVEL, SPV_ACID,   /* POINT: a note, the FM-1's; XPOINT: a MIDI keyboard's */
       OMV_HOLD, OMV_SUS, OMV_RING, OMV_LEVEL, OMV_ACID, OMV_BANK, OMV_AUTO, OMV_LOOP, OMV_UBASE,   /* RING: 0 RING 1 FOLLOW; AUTO: OA_*; LOOP: 0 four chords, 1 eight, 2 sixteen; UBASE: the bank USER was copied from, whose scale and kind it keeps */
       OMV_HMODE, OMV_HRATE, OMV_HSIZE, OMV_HRHY, OMV_HGATE, OMV_HSWING, OMV_HACC, OMV_HVARY, OMV_HHOLD, OMV_HMOVE, OMV_HDBL, OMV_HLOCK,   /* HARP, the white keys' arpeggiator (harp.h); LOCK: on the tempo's grid always, a new chord starts it over; 0: from the key, on its own */
       OMV_PADS, OMNI_BYTES = OMV_PADS + OMNI_BTN };                                        /* PADS: USER's chords, OMNI_CH */
enum { OA_OFF, OA_HALF, OA_1, OA_2, OA_4, OA_N };           /* AUTO: a chord lasts half a bar, 1, 2, 4 bars */
#define OMNI_FM1 53                               /* where a keyboard's chords and notes start: the FM-1's first key, */
#define OMNI_MIDI 48                              /* a MIDI keyboard's C (its black and white keys count from it) */
extern const char *const omni_type_name[OC_N], *const omni_suffix[OC_N];   /* a type's name (TYPE), what it adds to its root's (Abm7) */
void omni_default(uint8_t *o);
void omni_check(uint8_t *o);                      /* out of range: the default */
int omni_banks(void);                             /* all of them, USER the last */
int omni_user(void);                              /* USER, the one the player writes; the others are fixed */
const char *omni_bank_name(int b);
/* the groups the banks are kept in: a name, its banks in order; where a bank is (its place in it: i); d banks further, from a group into the next */
int omni_groups(void);
const char *omni_group_name(int g);
int omni_group_size(int g);
int omni_group_bank(int g, int i);
int omni_group_of(int b, int *i);
int omni_walk(int b, int d);
int omni_bank_minor(int b);                       /* written in a minor key */
int omni_bank_scale(int b);                       /* a bank of a mode: its scale, over SEL's ROOT; 0: a style's, in SEL's key and scale */
int omni_spell(int b, int key, int *minor);       /* the key a bank's names are written in: a mode's, the major key it has the notes of */
int omni_base(const uint8_t *o);                  /* the fixed bank chosen, USER: the one it was copied from (for the three around) */
int omni_ch(const uint8_t *o, int i);             /* the button i's chord, OMNI_CH */
void omni_copy(uint8_t *o);                       /* the bank chosen into USER, USER chosen */
int omni_tonic(int bank, int scale, int key);     /* what a chord's root counts from: the key, or its relative major or minor for a bank of the other kind; a mode: the key, always */
int omni_button(int n, int first);                /* a black key's chord 0..9, -1 a white key or the FM-1's eleventh black one */
int omni_chord(int root, int type, uint8_t *out); /* the bass (C2..B2) and the three notes (F#3..F4), lowest first: 4 */
int omni_find(int root, uint32_t up);             /* the type of a chord over root whose notes above the bass are the pitch classes up, -1 */
int omni_string_no(int n, int first, int oct);    /* a white key's string: 0 the keyboard's first, three to an octave */
int omni_string_note(int root, int type, int s);  /* the note of the string s */
int omni_string(int root, int type, int n, int first, int oct);   /* the note a white key n plays, -1 a black key */
/* AUTO's walk: a place 0..15 (0-7 the progression A twice, the second time to its fifth chord; 8-15 B twice), 16 the surprise */
int omni_pos(int btn);
int omni_at(int pos);
int omni_step(int pos, int loop);
int omni_follow(int follow, int scale, int root, int point, int n);   /* the melody's note for the key n, -1: none */
int omni_fifth(int scale, int root, int n);       /* EPIC's fifth over n: the scale's note nearest it (scale < 0: perfect) */
int omni_shift(int scale, int key, int root, int pc);   /* how far a bass written in key moves its note pc to follow root */
/* names, spelled as the key writes them (Ab in C minor, G# in A): minor: the key's third (omni_minor), or the bank's */
int omni_minor(int scale);                        /* 1 minor, 0 major, -1 neither (chromatic) */
const char *omni_note(int pc, int key, int minor);
void omni_chord_name(int root, int type, int key, int minor, char *out);   /* "Abm7" (9 bytes) */
void omni_name(const uint8_t *n, int cnt, int root, const char *rn, char *out);   /* SPLIT: the chord these notes make over root (rn: its name): "Am7" (9 bytes) */
