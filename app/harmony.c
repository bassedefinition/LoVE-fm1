/* SPDX-License-Identifier: GPL-3.0-only
 * The key, scales and chords (harmony.h). Written for this project, after the behaviour SLOOP's guide describes. */
#include "harmony.h"

const char *const harm_scale_name[SCALE_N] = { "CHROM", "MAJ", "MIN", "DOR", "MIX", "PENTA", "MPENTA", "HARM", "PHRY", "LYD",
                                               "LOC", "MEL", "BLUES", "WHOLE", "DIMHW", "DIMWH" };
const char *const harm_keys_name[KEYS_N] = { "OFF", "SNAP", "WHITE" };
const char *const harm_chord_name[CH_N] = { "OFF", "TRIAD", "7TH", "9TH", "SUS4", "POWER" };
const char *const harm_note_name[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };

/* each scale's steps from its root, in semitones */
static const uint8_t STEPS[SCALE_N][12] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 }, { 0, 2, 4, 5, 7, 9, 11 }, { 0, 2, 3, 5, 7, 8, 10 }, { 0, 2, 3, 5, 7, 9, 10 },
    { 0, 2, 4, 5, 7, 9, 10 }, { 0, 2, 4, 7, 9 }, { 0, 3, 5, 7, 10 }, { 0, 2, 3, 5, 7, 8, 11 }, { 0, 1, 3, 5, 7, 8, 10 },
    { 0, 2, 4, 6, 7, 9, 11 }, { 0, 1, 3, 5, 6, 8, 10 }, { 0, 2, 3, 5, 7, 9, 11 }, { 0, 3, 5, 6, 7, 10 }, { 0, 2, 4, 6, 8, 10 },
    { 0, 1, 3, 4, 6, 7, 9, 10 }, { 0, 2, 3, 5, 6, 8, 9, 11 } };
static const uint8_t SIZE[SCALE_N] = { 12, 7, 7, 7, 7, 5, 5, 7, 7, 7, 7, 7, 6, 6, 8, 8 };

static int degree(int scale, int base, int d)            /* the scale's d-th note above base (d < 0: below) */
{
    int n = SIZE[scale], o = d >= 0 ? d / n : -((-d + n - 1) / n), i = d - o * n;
    return base + 12 * o + STEPS[scale][i];
}
int harm_degree(int scale, int base, int d) { return degree((unsigned)scale < SCALE_N ? scale : 0, base, d); }
int harm_scale_size(int scale) { return SIZE[(unsigned)scale < SCALE_N ? scale : 0]; }
static int white_index(int key)                           /* 0..15, or -1 for a black key */
{
    int pc = (53 + key) % 12, w = 0;
    if (pc == 1 || pc == 3 || pc == 6 || pc == 8 || pc == 10) return -1;
    for (int k = 0; k < key; k++) { int p = (53 + k) % 12; if (!(p == 1 || p == 3 || p == 6 || p == 8 || p == 10)) w++; }
    return w;
}
int harm_plus_of_key(int key)
{
    switch ((53 + key) % 12) {
    case 6: return CP_MINMAJ;
    case 8: return CP_7TH;
    case 10: return CP_SUS4;
    case 1: return CP_9TH;
    case 3: return CP_INV;
    default: return 0;
    }
}
static void sort(uint8_t *a, int n) { for (int i = 1; i < n; i++) { uint8_t x = a[i]; int j = i; while (j > 0 && a[j - 1] > x) { a[j] = a[j - 1]; j--; } a[j] = x; } }
static int has(const int *a, int n, int v) { for (int i = 0; i < n; i++) if (a[i] == v) return 1; return 0; }

/* the chord of degree d (before the transposition), in v; its count */
static int chord(const harm_cfg *c, int d, int oct, int plus, int *v)
{
    int sc = c->scale == 0 ? 2 : c->scale;                /* chromatic: the chords come from the minor scale */
    int base = 60 + c->root + 12 * oct, n = 0, r = degree(sc, base, d);
    switch (c->chord) {
    case CH_TRIAD: v[n++] = r; v[n++] = degree(sc, base, d + 2); v[n++] = degree(sc, base, d + 4); break;
    case CH_7TH: v[n++] = r; v[n++] = degree(sc, base, d + 2); v[n++] = degree(sc, base, d + 4); v[n++] = degree(sc, base, d + 6); break;
    case CH_9TH: v[n++] = r; v[n++] = degree(sc, base, d + 2); v[n++] = degree(sc, base, d + 6); v[n++] = degree(sc, base, d + 8); break;
    case CH_SUS4: v[n++] = r; v[n++] = degree(sc, base, d + 3); v[n++] = degree(sc, base, d + 4); break;
    default: v[n++] = r; v[n++] = r + 7; v[n++] = r + 12; break;   /* POWER */
    }
    int third = c->chord == CH_POWER || c->chord == CH_SUS4 ? -1 : 1;   /* where the third is */
    if ((plus & CP_MINMAJ) && third > 0) v[third] = v[third] - r == 4 ? r + 3 : v[third] - r == 3 ? r + 4 : v[third];
    if ((plus & CP_SUS4) && third > 0) v[third] = r + 5;
    if ((plus & CP_7TH) && n < 5) { int x = degree(sc, base, d + 6); if (!has(v, n, x)) v[n++] = x; }
    if ((plus & CP_9TH) && n < 5) { int x = degree(sc, base, d + 8); if (!has(v, n, x)) v[n++] = x; }
    if (plus & CP_INV) { int lo = 0; for (int i = 1; i < n; i++) if (v[i] < v[lo]) lo = i; v[lo] += 12; }
    return n;
}
int harm_notes(const harm_cfg *c, int key, int oct, int plus, uint8_t *out)
{
    int w = white_index(key), v[5], n = 0;
    if (c->chord != CH_OFF) {
        if (w < 0) return 0;                              /* (a black key changes the chord: CHORD+) */
        n = chord(c, w - 4, oct, plus, v);
    } else if (c->keys == KEYS_WHITE) {
        if (w < 0) return 0;
        v[n++] = degree(c->scale, 60 + c->root + 12 * oct, w - 4);
    } else {
        int x = 53 + key + 12 * oct;
        if (c->keys == KEYS_SNAP) {                       /* down to the nearest note of the scale */
            int rel = ((x - c->root) % 12 + 12) % 12, best = 0;
            for (int i = 0; i < SIZE[c->scale]; i++) if (STEPS[c->scale][i] <= rel) best = STEPS[c->scale][i];
            x -= rel - best;
        }
        v[n++] = x;
    }
    int m = 0;
    for (int i = 0; i < n; i++) { int x = v[i] + c->transpose; if (x >= 0 && x <= 127) out[m++] = (uint8_t)x; }
    sort(out, m);
    return m;
}
void harm_chord_label(const harm_cfg *c, int white, char *out)
{
    static const int8_t WKEY[16] = { 0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26 };   /* white index -> key */
    uint8_t n[5]; int k = harm_notes(c, WKEY[white & 15], 0, 0, n);
    char *p = out;
    if (!k) { *p = 0; return; }
    if (c->chord == CH_OFF) { const char *s = harm_note_name[n[0] % 12]; while (*s) *p++ = *s++; *p = 0; return; }
    int v[5], m = chord(c, white - 4, 0, 0, v), r = v[0];
    const char *s = harm_note_name[(r + c->transpose + 1200) % 12];
    while (*s) *p++ = *s++;
    if (c->chord == CH_POWER) { *p++ = '5'; *p = 0; return; }
    if (c->chord == CH_SUS4) { *p++ = 's'; *p++ = 'u'; *p++ = 's'; *p = 0; return; }
    int t3 = v[1] - r, t5 = m > 2 && c->chord != CH_9TH ? v[2] - r : 7;
    if (t3 == 3 && t5 == 6) { *p++ = 'd'; *p++ = 'i'; *p++ = 'm'; }
    else if (t3 == 3) *p++ = 'm';
    else if (t5 == 8) *p++ = '+';
    if (c->chord == CH_7TH) *p++ = '7';
    if (c->chord == CH_9TH) *p++ = '9';
    *p = 0;
}

/* ---- (LoVE) SPLIT after OFFWORLD (swtdr34mz); OMNI's chord buttons and strings after FoMni (Charles Vestal, GPL-3.0-only;
 * its voicing from Chordian, Jan125, CC0) */
const char *const omni_type_name[OC_N] = { "MAJ", "MIN", "SUS2", "SUS4", "ADD9", "6", "MIN6", "7", "MAJ7", "MIN7", "9", "MAJ9", "MIN9", "11", "MIN11",
                                           "MINMAJ", "7b9", "DIM", "DIM7", "m7b5", "AUG" };
const char *const omni_suffix[OC_N] = { "", "m", "sus2", "sus", "add9", "6", "m6", "7", "M7", "m7", "9", "M9", "m9", "11", "m11", "mM7", "7b9", "dim", "dim7", "m7b5", "+" };
/* the bass plays the root: the three notes over it say the rest of the chord (a seventh whole, a ninth without its fifth) */
static const uint8_t TONES[OC_N][3] = { { 0, 4, 7 }, { 0, 3, 7 }, { 0, 2, 7 }, { 0, 5, 7 }, { 2, 4, 7 }, { 4, 7, 9 }, { 3, 7, 9 }, { 4, 7, 10 }, { 4, 7, 11 }, { 3, 7, 10 },
    { 2, 4, 10 }, { 2, 4, 11 }, { 2, 3, 10 }, { 2, 5, 10 }, { 3, 5, 10 }, { 3, 7, 11 }, { 1, 4, 10 }, { 0, 3, 6 }, { 3, 6, 9 }, { 3, 6, 10 }, { 0, 4, 8 } };
/* the white keys' three in an octave: the chord's, or where they would rub side by side, a triad that sings over it */
static const uint8_t PLUCK[OC_N][3] = { { 0, 4, 7 }, { 0, 3, 7 }, { 0, 2, 7 }, { 0, 5, 7 }, { 2, 4, 7 }, { 4, 7, 9 }, { 3, 7, 9 }, { 0, 4, 10 }, { 4, 7, 11 }, { 0, 3, 10 },
    { 2, 4, 10 }, { 2, 7, 11 }, { 2, 7, 10 }, { 2, 5, 10 }, { 3, 5, 10 }, { 3, 7, 11 }, { 1, 4, 10 }, { 0, 3, 6 }, { 3, 6, 9 }, { 3, 6, 10 }, { 0, 4, 8 } };
/* the banks: chord progressions by style (Loup: "des banques de suites d'accords"), written in C or C minor: A's four chords and
 * the fifth that turns it round, B's four, the surprise, which leads back to A, then the one that turns B round: the tenth button
 * is the last a 25-key keyboard has (Loup: the surprise there, "pour pouvoir la jouer au minilab"). Loup, 2026-12-25: "que toutes les autres soient
 * fixes", USER alone is written on. Then the modes ("tous les modes"): a bank of a mode brings its scale (0: SEL's), its C is SEL's ROOT */
enum { rC, rDb, rD, rEb, rE, rF, rFs, rG, rAb, rA, rBb, rB };
#define C_(r, t) OMNI_CH(r, OC_##t)
enum { bMAJ, bMIN };                                      /* a bank's kind */
enum { S_MAJ = 1, S_MIN = 2, S_DOR = 3, S_MIX = 4, S_PHRY = 8, S_LYD = 9, S_LOC = 10 };   /* harm_scale_name's */
static const struct { char name[8]; uint8_t kind, scale, ch[OMNI_BTN]; } BANK[] = {
    { "CLASSIC", 0, 0, { C_(rF, MAJ), C_(rC, MAJ), C_(rG, MAJ), C_(rD, MIN), C_(rA, MIN), C_(rE, MIN), C_(rG, 7), C_(rE, 7), C_(rD, 7), C_(rA, 7), C_(rBb, MAJ) } },   /* (5.81's buttons, the last two swapped) */
    { "POP", 0, 0, { C_(rC, MAJ), C_(rG, MAJ), C_(rA, MIN), C_(rF, MAJ), C_(rF, MIN), C_(rA, MIN), C_(rE, MIN), C_(rF, MAJ), C_(rC, MAJ), C_(rBb, MAJ), C_(rG, MAJ) } },
    { "CITY", 0, 0, { C_(rF, MAJ7), C_(rE, 7), C_(rA, MIN7), C_(rC, 7), C_(rG, MIN9), C_(rF, MAJ7), C_(rG, 7), C_(rE, MIN7), C_(rA, MIN7), C_(rEb, MAJ7), C_(rC, 9) } },
    { "SOUL", 0, 0, { C_(rC, MAJ7), C_(rE, MIN7), C_(rF, MAJ7), C_(rG, 11), C_(rF, M6), C_(rA, MIN7), C_(rD, 9), C_(rF, MAJ7), C_(rC, MAJ7), C_(rBb, 9), C_(rG, 11) } },
    { "RNB", 1, 0, { C_(rC, MIN9), C_(rF, 9), C_(rAb, MAJ9), C_(rG, 7B9), C_(rDb, MAJ9), C_(rF, MIN9), C_(rBb, 11), C_(rEb, MAJ9), C_(rAb, MAJ9), C_(rB, DIM7), C_(rC, 7B9) } },
    { "LOFI", 0, 0, { C_(rF, MAJ7), C_(rF, M6), C_(rE, MIN7), C_(rA, MIN9), C_(rC, 9), C_(rD, MIN9), C_(rG, 9), C_(rC, MAJ9), C_(rA, 7B9), C_(rDb, MAJ9), C_(rEb, DIM7) } },
    { "JAZZ", 0, 0, { C_(rD, MIN7), C_(rG, 7), C_(rC, MAJ7), C_(rF, MAJ7), C_(rA, 7B9), C_(rB, M7B5), C_(rE, 7B9), C_(rA, M6), C_(rF, MAJ7), C_(rEb, 9), C_(rD, 9) } },
    { "BOSSA", 0, 0, { C_(rC, MAJ7), C_(rD, 9), C_(rD, MIN7), C_(rDb, 9), C_(rG, 7B9), C_(rA, M6), C_(rAb, DIM7), C_(rG, MIN7), C_(rC, 9), C_(rF, M6), C_(rF, MAJ7) } },
    { "DISCO", 1, 0, { C_(rC, MIN7), C_(rF, MIN7), C_(rBb, 7), C_(rEb, MAJ7), C_(rG, 7), C_(rAb, MAJ7), C_(rD, M7B5), C_(rG, 11), C_(rG, 7), C_(rDb, MAJ7), C_(rBb, 11) } },
    { "HOUSE", 1, 0, { C_(rC, MIN7), C_(rG, MIN7), C_(rAb, MAJ7), C_(rBb, 11), C_(rG, 7), C_(rF, MIN9), C_(rG, MIN7), C_(rC, MIN9), C_(rEb, MAJ9), C_(rG, 11), C_(rAb, MAJ7) } },
    { "DEEP", 1, 0, { C_(rC, MIN9), C_(rEb, MIN9), C_(rF, MIN9), C_(rBb, MIN9), C_(rG, MIN9), C_(rF, MIN9), C_(rG, MIN7), C_(rAb, MAJ9), C_(rBb, 11), C_(rDb, MAJ9), C_(rC, MIN11) } },
    { "TECHNO", 1, 0, { C_(rC, MIN9), C_(rDb, MAJ7), C_(rC, MIN11), C_(rBb, MIN9), C_(rAb, MAJ9), C_(rF, MIN9), C_(rEb, MAJ9), C_(rDb, MAJ9), C_(rC, MIN11), C_(rFs, MIN9), C_(rG, MIN7) } },
    { "TRANCE", 1, 0, { C_(rC, MIN), C_(rAb, MAJ), C_(rEb, MAJ), C_(rBb, MAJ), C_(rG, MAJ), C_(rAb, MAJ), C_(rBb, MAJ), C_(rC, MIN), C_(rG, MIN), C_(rG, SUS4), C_(rEb, MAJ) } },
    { "RAVE", 1, 0, { C_(rC, MIN), C_(rEb, MAJ), C_(rBb, MAJ), C_(rF, MAJ), C_(rG, MAJ), C_(rC, MIN7), C_(rEb, MIN7), C_(rF, MIN7), C_(rAb, MIN7), C_(rB, MIN7), C_(rBb, MIN7) } },
    { "JUNGLE", 1, 0, { C_(rAb, MAJ9), C_(rG, MIN7), C_(rC, MIN9), C_(rBb, MIN9), C_(rEb, MAJ9), C_(rF, MIN9), C_(rDb, MAJ9), C_(rAb, MAJ9), C_(rEb, MAJ9), C_(rAb, MIN9), C_(rC, 7B9) } },
    { "AMBIENT", 0, 0, { C_(rC, SUS2), C_(rA, MIN11), C_(rF, ADD9), C_(rG, SUS4), C_(rE, MIN7), C_(rF, MAJ9), C_(rC, MAJ9), C_(rD, MIN9), C_(rA, MIN9), C_(rBb, MAJ9), C_(rG, 11) } },   /* (A: the same three notes held, the bass alone moves) */
    { "SYNTH", 1, 0, { C_(rC, MIN), C_(rAb, MAJ7), C_(rF, MIN7), C_(rBb, SUS4), C_(rBb, MAJ), C_(rAb, MAJ), C_(rBb, MAJ), C_(rG, MIN), C_(rC, MIN), C_(rDb, MAJ), C_(rEb, MAJ) } },
    { "CINEMA", 1, 0, { C_(rC, MIN), C_(rG, MIN), C_(rBb, MAJ), C_(rF, MAJ), C_(rF, MIN), C_(rAb, MAJ7), C_(rEb, MAJ), C_(rBb, MAJ), C_(rC, MIN), C_(rC, MMAJ7), C_(rG, MAJ) } },
    { "DARK", 1, 0, { C_(rC, MIN), C_(rBb, MAJ), C_(rAb, MAJ), C_(rG, MAJ), C_(rDb, MAJ), C_(rC, MIN), C_(rC, MMAJ7), C_(rC, MIN7), C_(rC, M6), C_(rFs, DIM7), C_(rAb, MAJ7) } },
    { "SPACE", 0, 0, { C_(rC, MAJ9), C_(rAb, MAJ9), C_(rE, MAJ9), C_(rDb, MAJ9), C_(rF, M6), C_(rC, MIN9), C_(rAb, MIN9), C_(rE, MIN9), C_(rBb, MIN9), C_(rFs, MAJ9), C_(rG, AUG) } },
    /* the ones dance music leans on most (looked up, 2026-12-25): GARAGE and LIQUID i v VI VII, i VI iv v; FRENCH i7 III v7 IV, dorian, then
     * vi V II ii; ITALO i iv VII III, i VI VII; PROG i III VII VI; EDM vi IV V I, IV V vi; FUTURE IV V iii vi; AFRO i VII i VI;
     * TRIPHOP a bass going down by half steps; DUB and HARD one shape moved whole */
    { "GARAGE", 1, 0, { C_(rC, MIN9), C_(rG, MIN7), C_(rAb, MAJ9), C_(rBb, 6), C_(rG, 7B9), C_(rC, MIN9), C_(rF, 9), C_(rG, MIN7), C_(rC, MIN11), C_(rDb, 9), C_(rBb, 11) } },
    { "FRENCH", 1, 0, { C_(rC, MIN7), C_(rEb, MAJ), C_(rG, MIN7), C_(rF, MAJ), C_(rBb, MAJ), C_(rC, MIN), C_(rBb, MAJ), C_(rF, MAJ), C_(rF, MIN7), C_(rAb, MAJ7), C_(rG, 7) } },
    { "ITALO", 1, 0, { C_(rC, MIN), C_(rF, MIN), C_(rBb, MAJ), C_(rEb, MAJ), C_(rG, MAJ), C_(rC, MIN), C_(rAb, MAJ7), C_(rBb, MAJ), C_(rAb, MAJ), C_(rDb, MAJ), C_(rG, MAJ) } },
    { "PROG", 1, 0, { C_(rC, MIN), C_(rEb, MAJ), C_(rBb, MAJ), C_(rAb, MAJ), C_(rG, MIN), C_(rEb, ADD9), C_(rF, MIN7), C_(rG, MIN), C_(rAb, MAJ), C_(rDb, MAJ7), C_(rBb, MAJ) } },
    { "MELODIC", 1, 0, { C_(rC, MIN), C_(rC, SUS2), C_(rAb, MAJ7), C_(rAb, 6), C_(rBb, MAJ), C_(rAb, ADD9), C_(rC, MIN7), C_(rBb, ADD9), C_(rG, MIN), C_(rDb, MAJ7), C_(rBb, SUS4) } },
    { "EDM", 0, 0, { C_(rA, MIN), C_(rF, MAJ), C_(rG, MAJ), C_(rC, MAJ), C_(rE, MIN), C_(rF, MAJ), C_(rG, MAJ), C_(rA, MIN), C_(rC, MAJ), C_(rD, MIN), C_(rG, SUS4) } },
    { "FUTURE", 0, 0, { C_(rF, MAJ9), C_(rG, 6), C_(rE, MIN7), C_(rA, MIN9), C_(rC, 9), C_(rC, MAJ9), C_(rF, MAJ9), C_(rG, 6), C_(rA, MIN9), C_(rAb, MAJ9), C_(rG, 11) } },
    { "LIQUID", 1, 0, { C_(rC, MIN9), C_(rAb, MAJ9), C_(rF, MIN9), C_(rG, MIN9), C_(rBb, 11), C_(rEb, MAJ9), C_(rBb, 6), C_(rF, MIN9), C_(rAb, MAJ9), C_(rDb, MAJ9), C_(rG, 7B9) } },
    { "DUB", 1, 0, { C_(rC, MIN9), C_(rF, MIN9), C_(rC, MIN11), C_(rEb, MAJ9), C_(rBb, MIN9), C_(rC, MIN9), C_(rBb, MIN9), C_(rC, MIN11), C_(rG, MIN9), C_(rAb, MIN9), C_(rF, MIN11) } },
    { "AFRO", 1, 0, { C_(rC, MIN9), C_(rBb, 6), C_(rAb, MAJ7), C_(rBb, 11), C_(rG, MIN7), C_(rC, MIN11), C_(rBb, MAJ), C_(rC, MIN7), C_(rAb, MAJ9), C_(rEb, 6), C_(rF, MIN9) } },
    { "TRIPHOP", 1, 0, { C_(rC, MIN), C_(rBb, SUS4), C_(rA, M7B5), C_(rAb, MAJ7), C_(rG, 7), C_(rC, MIN9), C_(rF, MIN7), C_(rD, M7B5), C_(rG, 7), C_(rFs, DIM7), C_(rG, 7B9) } },
    { "HARD", 1, 0, { C_(rC, MIN), C_(rEb, MIN), C_(rBb, MIN), C_(rDb, MIN), C_(rB, MIN), C_(rC, MIN), C_(rAb, MIN), C_(rC, DIM), C_(rEb, MIN), C_(rFs, MIN), C_(rB, DIM7) } },
    { "IDM", 0, 0, { C_(rC, ADD9), C_(rG, MIN9), C_(rEb, MAJ9), C_(rBb, ADD9), C_(rF, MAJ9), C_(rA, MIN11), C_(rF, MAJ7), C_(rD, ADD9), C_(rG, 6), C_(rAb, MAJ7), C_(rE, MIN11) } },
    { "MAJ 1", bMAJ, S_MAJ, { C_(rC, MAJ), C_(rF, MAJ), C_(rA, MIN), C_(rG, MAJ), C_(rE, MIN), C_(rF, MAJ), C_(rC, MAJ), C_(rG, MAJ), C_(rA, MIN), C_(rAb, MAJ7), C_(rG, 7) } },   /* (pop, bright) */
    { "MAJ 2", bMAJ, S_MAJ, { C_(rC, MAJ), C_(rG, MAJ), C_(rA, MIN), C_(rE, MIN), C_(rD, MIN7), C_(rF, MAJ), C_(rC, MAJ), C_(rD, MIN), C_(rG, MAJ), C_(rDb, 7), C_(rG, 7) } },   /* (triads, hands in the air) */
    { "MAJ 3", bMAJ, S_MAJ, { C_(rD, MIN9), C_(rG, 11), C_(rC, MAJ9), C_(rA, MIN7), C_(rE, MIN7), C_(rF, MAJ9), C_(rE, MIN7), C_(rD, MIN7), C_(rC, MAJ9), C_(rEb, DIM7), C_(rG, 9) } },   /* (deep, soulful) */
    { "MAJ 4", bMAJ, S_MAJ, { C_(rF, MAJ7), C_(rC, MAJ7), C_(rG, 6), C_(rA, MIN7), C_(rD, MIN11), C_(rC, MAJ9), C_(rG, 6), C_(rF, ADD9), C_(rE, MIN7), C_(rF, M6), C_(rG, SUS4) } },   /* (wide, floating) */
    { "DOR 1", bMIN, S_DOR, { C_(rC, MIN9), C_(rF, 9), C_(rC, MIN11), C_(rBb, MAJ9), C_(rG, MIN7), C_(rEb, MAJ9), C_(rF, 9), C_(rG, MIN9), C_(rC, MIN11), C_(rAb, MAJ7), C_(rBb, 11) } },   /* (deep: its fourth major) */
    { "DOR 2", bMIN, S_DOR, { C_(rC, MIN7), C_(rD, MIN7), C_(rEb, MAJ7), C_(rF, 7), C_(rG, MIN7), C_(rC, MIN9), C_(rF, 9), C_(rBb, MAJ7), C_(rEb, MAJ7), C_(rDb, 9), C_(rG, MIN7) } },   /* (house, jazz) */
    { "DOR 3", bMIN, S_DOR, { C_(rC, MIN), C_(rF, MAJ), C_(rBb, MAJ), C_(rEb, MAJ), C_(rD, MIN), C_(rEb, MAJ), C_(rBb, MAJ), C_(rF, MAJ), C_(rG, MIN), C_(rAb, MAJ), C_(rBb, SUS4) } },   /* (triads) */
    { "DOR 4", bMIN, S_DOR, { C_(rC, SUS2), C_(rEb, MAJ9), C_(rF, ADD9), C_(rG, MIN7), C_(rBb, 6), C_(rF, MAJ), C_(rEb, MAJ7), C_(rD, MIN7), C_(rC, MIN9), C_(rDb, MAJ9), C_(rG, MIN11) } },   /* (wide, floating) */
    { "PHRY 1", bMIN, S_PHRY, { C_(rC, MIN11), C_(rDb, MAJ7), C_(rC, MIN7), C_(rBb, MIN7), C_(rDb, MAJ9), C_(rAb, MAJ7), C_(rBb, MIN9), C_(rC, MIN11), C_(rDb, MAJ9), C_(rG, M7B5), C_(rBb, MIN7) } },   /* (hypnotic) */
    { "PHRY 2", bMIN, S_PHRY, { C_(rF, MIN), C_(rEb, MAJ), C_(rDb, MAJ), C_(rC, MAJ), C_(rC, 7B9), C_(rDb, MAJ), C_(rEb, MAJ), C_(rF, MIN), C_(rBb, MIN), C_(rBb, M6), C_(rC, 7B9) } },   /* (flamenco: down to its root, major) */
    { "PHRY 3", bMIN, S_PHRY, { C_(rC, MIN), C_(rDb, MAJ), C_(rBb, MIN), C_(rAb, MAJ), C_(rG, DIM), C_(rF, MIN), C_(rDb, MAJ), C_(rAb, MAJ), C_(rEb, MAJ), C_(rDb, 7), C_(rBb, MIN) } },   /* (heavy triads) */
    { "PHRY 4", bMIN, S_PHRY, { C_(rC, SUS4), C_(rDb, MAJ9), C_(rF, MIN9), C_(rAb, MAJ7), C_(rBb, MIN9), C_(rDb, MAJ7), C_(rAb, ADD9), C_(rEb, 7), C_(rF, MIN11), C_(rFs, MAJ7), C_(rBb, MIN7) } },   /* (wide, floating) */
    { "LYD 1", bMAJ, S_LYD, { C_(rC, MAJ7), C_(rD, 6), C_(rC, MAJ9), C_(rB, MIN7), C_(rD, MAJ), C_(rE, MIN7), C_(rD, MAJ), C_(rC, MAJ7), C_(rG, MAJ7), C_(rAb, MAJ7), C_(rB, MIN7) } },   /* (its second major over the root) */
    { "LYD 2", bMAJ, S_LYD, { C_(rC, MAJ), C_(rD, MAJ), C_(rE, MIN), C_(rG, MAJ), C_(rB, MIN), C_(rA, MIN), C_(rD, MAJ), C_(rG, MAJ), C_(rE, MIN), C_(rEb, MAJ), C_(rD, SUS4) } },   /* (triads) */
    { "LYD 3", bMAJ, S_LYD, { C_(rC, MAJ9), C_(rE, MIN9), C_(rA, MIN9), C_(rD, 9), C_(rB, MIN7), C_(rG, MAJ9), C_(rFs, M7B5), C_(rB, MIN7), C_(rE, MIN9), C_(rDb, MAJ9), C_(rD, 11) } },   /* (deep) */
    { "LYD 4", bMAJ, S_LYD, { C_(rC, ADD9), C_(rD, ADD9), C_(rA, MIN11), C_(rG, MAJ9), C_(rE, MIN11), C_(rC, MAJ7), C_(rG, 6), C_(rD, SUS2), C_(rB, MIN11), C_(rBb, MAJ9), C_(rA, MIN7) } },   /* (wide, floating) */
    { "MIX 1", bMAJ, S_MIX, { C_(rC, MAJ), C_(rBb, MAJ), C_(rF, MAJ), C_(rG, MIN), C_(rBb, SUS2), C_(rF, MAJ), C_(rC, MAJ), C_(rBb, MAJ), C_(rD, MIN), C_(rAb, MAJ), C_(rG, MIN7) } },   /* (triads: its seventh flat) */
    { "MIX 2", bMAJ, S_MIX, { C_(rC, 7), C_(rG, MIN7), C_(rF, 6), C_(rBb, MAJ7), C_(rG, MIN9), C_(rC, 9), C_(rBb, 6), C_(rG, MIN7), C_(rF, MAJ7), C_(rDb, 9), C_(rBb, MAJ9) } },   /* (funk) */
    { "MIX 3", bMAJ, S_MIX, { C_(rC, 11), C_(rF, MAJ9), C_(rD, MIN7), C_(rBb, MAJ9), C_(rG, MIN7), C_(rA, MIN7), C_(rD, MIN9), C_(rG, MIN9), C_(rC, 9), C_(rEb, MAJ9), C_(rBb, 6) } },   /* (deep) */
    { "MIX 4", bMAJ, S_MIX, { C_(rC, SUS4), C_(rBb, ADD9), C_(rF, ADD9), C_(rG, MIN11), C_(rBb, MAJ7), C_(rF, MAJ), C_(rG, MIN), C_(rBb, MAJ), C_(rC, MAJ), C_(rAb, MAJ7), C_(rD, MIN7) } },   /* (wide, floating) */
    { "MIN 1", bMIN, S_MIN, { C_(rC, MIN9), C_(rAb, MAJ9), C_(rEb, MAJ9), C_(rBb, 11), C_(rG, MIN7), C_(rF, MIN9), C_(rC, MIN9), C_(rAb, MAJ9), C_(rG, MIN7), C_(rDb, MAJ9), C_(rBb, 9) } },   /* (deep) */
    { "MIN 2", bMIN, S_MIN, { C_(rC, MIN), C_(rEb, MAJ), C_(rF, MIN), C_(rAb, MAJ), C_(rG, MAJ), C_(rAb, MAJ), C_(rBb, MAJ), C_(rC, MIN), C_(rEb, MAJ), C_(rD, M7B5), C_(rG, SUS4) } },   /* (triads) */
    { "MIN 3", bMIN, S_MIN, { C_(rC, MIN), C_(rG, MIN), C_(rAb, MAJ), C_(rEb, MAJ), C_(rBb, MAJ), C_(rF, MIN), C_(rAb, MAJ), C_(rEb, MAJ), C_(rBb, MAJ), C_(rA, M7B5), C_(rG, MIN7) } },   /* (triads: the fifth minor) */
    { "MIN 4", bMIN, S_MIN, { C_(rC, MIN), C_(rAb, MAJ7), C_(rF, M6), C_(rG, 7), C_(rB, DIM7), C_(rF, MIN7), C_(rBb, 7), C_(rEb, MAJ7), C_(rAb, MAJ7), C_(rC, MMAJ7), C_(rG, 7B9) } },   /* (harmonic: its fifth leads home) */
    { "MIN 5", bMIN, S_MIN, { C_(rC, MIN), C_(rC, MIN7), C_(rAb, MAJ), C_(rDb, MAJ), C_(rG, 7), C_(rF, MIN), C_(rC, MIN), C_(rD, M7B5), C_(rAb, MAJ), C_(rB, DIM7), C_(rG, 7) } },   /* (moonlight) */
    { "MIN 6", bMIN, S_MIN, { C_(rAb, MAJ7), C_(rBb, 6), C_(rC, MIN9), C_(rG, MIN7), C_(rEb, MAJ9), C_(rDb, MAJ9), C_(rC, MIN9), C_(rF, MIN9), C_(rBb, 11), C_(rBb, MIN9), C_(rC, MIN11) } },   /* (house) */
    { "MIN 7", bMIN, S_MIN, { C_(rC, MIN), C_(rBb, MAJ), C_(rF, MIN), C_(rAb, MAJ), C_(rG, SUS4), C_(rAb, MAJ), C_(rEb, MAJ), C_(rBb, MAJ), C_(rC, MIN), C_(rDb, MAJ), C_(rG, MAJ) } },   /* (triads) */
    { "MIN 8", bMIN, S_MIN, { C_(rC, MIN9), C_(rEb, MAJ9), C_(rD, M7B5), C_(rG, 7B9), C_(rDb, 9), C_(rF, MIN9), C_(rBb, 9), C_(rEb, MAJ9), C_(rAb, MAJ9), C_(rC, M6), C_(rG, 7B9) } },   /* (soul) */
    { "LOC 1", bMIN, S_LOC, { C_(rC, M7B5), C_(rDb, MAJ7), C_(rBb, MIN7), C_(rEb, MIN7), C_(rFs, MAJ7), C_(rEb, MIN9), C_(rDb, MAJ9), C_(rC, M7B5), C_(rAb, 7), C_(rG, 7), C_(rBb, MIN7) } },   /* (unresolved) */
    { "LOC 2", bMIN, S_LOC, { C_(rC, DIM), C_(rDb, MAJ), C_(rEb, MIN), C_(rFs, MAJ), C_(rBb, MIN), C_(rF, MIN), C_(rFs, MAJ), C_(rEb, MIN), C_(rDb, MAJ), C_(rB, MAJ), C_(rAb, MAJ) } },   /* (dark triads) */
    { "LOC 3", bMIN, S_LOC, { C_(rC, M7B5), C_(rFs, MAJ), C_(rC, DIM), C_(rDb, MAJ), C_(rAb, 7), C_(rBb, MIN), C_(rC, DIM), C_(rDb, MAJ), C_(rEb, MIN), C_(rE, MIN), C_(rFs, MAJ) } },   /* (heavy: back to its root) */
    { "LOC 4", bMIN, S_LOC, { C_(rDb, MAJ9), C_(rC, M7B5), C_(rF, MIN7), C_(rBb, MIN9), C_(rEb, M6), C_(rFs, MAJ7), C_(rF, MIN7), C_(rEb, MIN11), C_(rDb, 6), C_(rA, MAJ7), C_(rC, M7B5) } },   /* (wide, floating) */
};
#undef C_
#define NBANK ((int)(sizeof BANK / sizeof BANK[0]))
int omni_banks(void) { return NBANK + 1; }                /* (the last: USER) */
int omni_user(void) { return NBANK; }
const char *omni_bank_name(int b) { return (unsigned)b < (unsigned)NBANK ? BANK[b].name : "USER"; }
/* the groups (Loup, 2026-12-25: "ranger ces banques en banques"): eight banks at most in each, by their place in BANK; USER's own the last.
 * A new bank goes in one (harmony_test counts them) */
static const struct { char name[8]; uint8_t n, b[8]; } GROUP[] = {
    { "SONGS", 8, { 0, 1, 2, 3, 4, 5, 6, 7 } },               /* CLASSIC POP CITY SOUL RNB LOFI JAZZ BOSSA */
    { "CLUB", 8, { 8, 9, 10, 21, 20, 22, 29, 28 } },          /* DISCO HOUSE DEEP FRENCH GARAGE ITALO AFRO DUB */
    { "PEAK", 7, { 11, 24, 23, 12, 25, 13, 31 } },            /* TECHNO MELODIC PROG TRANCE EDM RAVE HARD */
    { "BREAKS", 5, { 14, 27, 26, 30, 32 } },                  /* JUNGLE LIQUID FUTURE TRIPHOP IDM */
    { "MOOD", 5, { 15, 19, 17, 16, 18 } },                    /* AMBIENT SPACE CINEMA SYNTH DARK */
    { "MAJ", 4, { 33, 34, 35, 36 } }, { "DOR", 4, { 37, 38, 39, 40 } }, { "PHRY", 4, { 41, 42, 43, 44 } },   /* the modes, by SEL's names, over SEL's ROOT */
    { "LYD", 4, { 45, 46, 47, 48 } }, { "MIX", 4, { 49, 50, 51, 52 } }, { "MIN", 8, { 53, 54, 55, 56, 57, 58, 59, 60 } }, { "LOC", 4, { 61, 62, 63, 64 } },
    { "USER", 1, { NBANK } },
};
int omni_groups(void) { return (int)(sizeof GROUP / sizeof GROUP[0]); }
const char *omni_group_name(int g) { return GROUP[g].name; }
int omni_group_size(int g) { return GROUP[g].n; }
int omni_group_bank(int g, int i) { return GROUP[g].b[i < GROUP[g].n ? i : 0]; }
int omni_group_of(int b, int *i)
{
    for (int g = 0; g < omni_groups(); g++) for (*i = 0; *i < GROUP[g].n; ++*i) if (GROUP[g].b[*i] == b) return g;
    return *i = 0;
}
int omni_walk(int b, int d)
{
    int i, g = omni_group_of(b, &i);
    for (; d > 0; d--) if (i + 1 < GROUP[g].n) i++; else if (g + 1 < omni_groups()) { g++; i = 0; } else break;
    for (; d < 0; d++) if (i) i--; else if (g) { g--; i = GROUP[g].n - 1; } else break;
    return GROUP[g].b[i];
}
int omni_base(const uint8_t *o) { int b = o[OMV_BANK] < NBANK ? o[OMV_BANK] : o[OMV_UBASE]; return b < NBANK ? b : 0; }
int omni_ch(const uint8_t *o, int i) { return o[OMV_BANK] < NBANK ? BANK[o[OMV_BANK]].ch[i] : o[OMV_PADS + i]; }
int omni_bank_minor(int b) { return BANK[b].kind != bMAJ; }
int omni_bank_scale(int b) { return BANK[b].scale; }
int omni_spell(int b, int key, int *minor)
{
    static const uint8_t PARENT[11] = { [S_DOR] = 10, [S_MIX] = 5, [S_PHRY] = 8, [S_LYD] = 7, [S_LOC] = 1 };
    int up = PARENT[BANK[b].scale];
    if (up) *minor = 0;
    return (key + up) % 12;
}
void omni_copy(uint8_t *o)
{
    int b = omni_base(o);
    for (int i = 0; i < OMNI_BTN; i++) o[OMV_PADS + i] = (uint8_t)omni_ch(o, i);
    o[OMV_UBASE] = (uint8_t)b; o[OMV_BANK] = (uint8_t)NBANK;
}
static const uint8_t OMNI0[OMV_PADS] = { OM_OFF, 0, 60, 60, OF_WHITE, 1, 0, 70, 0, 0, 30, 0, 70, 0, 0, OA_OFF, 1, 0 };
static const uint8_t OMNI_MAX[OMV_PADS] = { OM_OMNI, 1, 78, 108, OF_N - 1, 3, 1, 100, 1, 1, 100, 1, 100, 1, NBANK, OA_N - 1, 2, NBANK - 1 };
void omni_default(uint8_t *o) { for (int i = 0; i < OMV_PADS; i++) o[i] = OMNI0[i]; for (int i = 0; i < OMNI_BTN; i++) o[OMV_PADS + i] = BANK[0].ch[i]; }
void omni_check(uint8_t *o)
{
    for (int i = 0; i < OMV_PADS; i++) if (o[i] > OMNI_MAX[i] || (i == SPV_POINT && o[i] < 54) || (i == SPV_XPOINT && o[i] < 24)) o[i] = OMNI0[i];
    for (int i = 0; i < OMNI_BTN; i++) if (o[OMV_PADS + i] >= 12 * OC_N) o[OMV_PADS + i] = BANK[o[OMV_UBASE]].ch[i];
}
int omni_minor(int scale)
{
    int m = 0, M = 0;
    for (int i = 0; i < SIZE[scale]; i++) { m |= STEPS[scale][i] == 3; M |= STEPS[scale][i] == 4; }
    return m == M ? -1 : m;
}
int omni_tonic(int bank, int scale, int key)
{
    if (BANK[bank].scale) return key;
    int m = omni_minor(scale), b = omni_bank_minor(bank);
    return (key + (m < 0 || m == b ? 0 : b ? 9 : 3)) % 12;   /* (C major: a minor bank in A minor; C minor: a major one in Eb) */
}
static int fold(int pc, int lo) { return lo + ((pc - lo) % 12 + 12) % 12; }
static const int8_t WHITE_AT[12] = { 0, -1, 1, -1, 2, 3, -1, 4, -1, 5, -1, 6 };
static const uint8_t BLACK_AT[12] = { 0, 0, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5 };   /* (the black keys below it in its octave) */
static int whites(int n) { return 7 * (n / 12) + WHITE_AT[n % 12]; }   /* a white key's place on the keyboard */
static int blacks(int n) { return 5 * (n / 12) + BLACK_AT[n % 12]; }
int omni_button(int n, int first)
{
    if (n < 0 || n > 127 || WHITE_AT[n % 12] >= 0) return -1;
    int b = blacks(n) - blacks(first);
    return b >= 0 && b < (first == OMNI_FM1 ? OMNI_BTN : 10) ? b : (b % 10 + 10) % 10;   /* (a wider keyboard: A and B over again, an octave each) */
}
int omni_chord(int root, int type, uint8_t *out)
{
    out[0] = (uint8_t)fold(root, 36);
    for (int i = 0; i < 3; i++) out[1 + i] = (uint8_t)fold(root + TONES[type][i], 54);
    sort(out, 4);
    return 4;
}
int omni_find(int root, uint32_t up)
{
    for (int t = 0; t < OC_N; t++) {                      /* all its notes there, and none but its own, its root and the white keys' */
        uint32_t c = 0, w = 1u << (root % 12);
        for (int i = 0; i < 3; i++) { c |= 1u << ((root + TONES[t][i]) % 12); w |= 1u << ((root + PLUCK[t][i]) % 12); }
        if ((up & c) == c && !(up & ~(c | w))) return t;
    }
    return -1;
}
int omni_string(int root, int type, int n, int first, int oct)
{
    if (n < 0 || n > 127 || WHITE_AT[n % 12] < 0) return -1;
    int s = whites(n) - whites(first), k = s >= 0 ? s / 3 : -((2 - s) / 3);
    uint8_t o[3];
    for (int i = 0; i < 3; i++) o[i] = (uint8_t)fold(root + PLUCK[type][i], 42);
    sort(o, 3);                                           /* (rising, whatever the chord: the Omnichord's strings) */
    int x = o[s - 3 * k] + 12 * (k + oct);
    while (x > 108) x -= 12;
    while (x < 24) x += 12;
    return x;
}
int omni_pos(int btn) { return btn == 9 ? 16 : btn == 10 ? 15 : btn / 5 * 8 + (btn % 5 < 4 ? btn % 5 : 7); }
int omni_at(int pos) { static const uint8_t P[8] = { 0, 1, 2, 3, 0, 1, 2, 4 }; return pos >= 16 ? 9 : pos == 15 ? 10 : P[pos & 7] + (pos & 8 ? 5 : 0); }
int omni_step(int pos, int loop)
{
    if (pos >= 16) return 0;
    if (loop == 2) return (pos + 1) & 15;
    int p = pos & 7;
    return (pos & 8) | (loop ? (p + 1) & 7 : p == 7 ? 0 : (p + 1) & 3);
}
int omni_follow(int follow, int scale, int root, int point, int n)
{
    int sc = scale ? scale : 2;                           /* (chromatic: the minor one, as the chords) */
    if (follow == OF_SNAP) {
        int rel = ((n - root) % 12 + 12) % 12, best = 0;
        for (int i = 0; i < SIZE[sc]; i++) if (STEPS[sc][i] <= rel) best = STEPS[sc][i];
        return n - rel + best;
    }
    if (follow != OF_WHITE) return n;
    if (WHITE_AT[n % 12] < 0) return -1;
    int first = point; while (WHITE_AT[first % 12] < 0) first++;
    int x = degree(sc, fold(root, first - 6), whites(n) - whites(first));   /* (the root nearest the first white key) */
    return x > 127 ? -1 : x;
}
int omni_fifth(int scale, int root, int n)
{
    int t = n + 7, best = t, bd = 99;
    if (scale < 0) return t;
    int sc = scale ? scale : 2;
    for (int c = t - 2; c <= t + 2; c++) for (int i = 0; i < SIZE[sc]; i++) {
        int d = c > t ? c - t : t - c;
        if (STEPS[sc][i] == ((c - root) % 12 + 12) % 12 && (d < bd || (d == bd && c > best))) { bd = d; best = c; }
    }
    return best;
}
int omni_shift(int scale, int key, int root, int pc)
{
    int up = ((root - key) % 12 + 12) % 12, rel = ((pc - key) % 12 + 12) % 12, d = -1, i = 0;
    for (int k = 0; k < SIZE[scale]; k++) { if (STEPS[scale][k] == up) d = k; if (STEPS[scale][k] <= rel) i = k; }
    if (d < 0) return up > 6 ? up - 12 : up;              /* (a root out of the scale: every note as far) */
    if (up > 6) d -= SIZE[scale];
    return degree(scale, 0, i + d) - STEPS[scale][i];     /* (the scale's own steps: C E G over C, D F A over D minor's) */
}
const char *omni_note(int pc, int key, int minor)
{
    static const char *const FLAT[12] = { "C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B" };
    static const uint8_t NSH[12] = { 1, 0, 3, 1, 5, 1, 0, 2, 0, 4, 1, 5 };   /* a major key's sharps (F# C# G# D# A#), one more for its raised fourth */
    static const uint8_t AT[12] = { 9, 1, 9, 3, 9, 9, 0, 9, 2, 9, 4, 9 };     /* a black note's place among them */
    pc = ((pc % 12) + 12) % 12; key = ((key % 12) + 12) % 12;
    int sharp = AT[pc] < NSH[(key + (minor ? 3 : 0)) % 12] || (minor && pc == (key + 11) % 12);   /* (a minor key: its leading note too) */
    return sharp ? harm_note_name[pc] : FLAT[pc];
}
static char *put(char *p, const char *s) { while (*s) *p++ = *s++; *p = 0; return p; }
void omni_chord_name(int root, int type, int key, int minor, char *out) { put(put(out, omni_note(root, key, minor)), omni_suffix[type]); }
void omni_name(const uint8_t *n, int cnt, int root, const char *rn, char *out)
{
    uint32_t s = 0; char *p = out; *p = 0;
    for (int i = 0; i < cnt; i++) s |= 1u << (((n[i] - root) % 12 + 12) % 12);
    if (!s) return;
#define H_(i) ((s >> (i)) & 1u)
    p = put(p, rn);
    int maj = H_(4), min = H_(3) && !maj;
    if (min && H_(6) && !H_(7)) p = put(p, "dim"); else if (min) p = put(p, "m"); else if (maj && H_(8) && !H_(7)) p = put(p, "+");
    if (H_(10)) p = put(p, "7"); else if (H_(11)) p = put(p, "M7");
    if (!maj && !min) { if (H_(5)) p = put(p, "sus"); else if (H_(7) && !(s & ~129u)) p = put(p, "5"); }
    else if (H_(2)) { if (H_(10) || H_(11)) p[-1] = '9'; else p = put(p, "add9"); }
#undef H_
}
