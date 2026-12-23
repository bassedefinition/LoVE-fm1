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

/* ---- (LoVE) OMNI: SPLIT after OFFWORLD (swtdr34mz), the strum plate and the chord buttons after FoMni (Charles Vestal,
 * GPL-3.0-only; its voicing from Chordian, Jan125, CC0) */
const char *const omni_type_name[OC_N] = { "MAJ", "MIN", "7", "MAJ7", "MIN7", "DIM", "AUG", "SUS4", "ADD9" };
static const uint8_t TONES[OC_N][3] = { { 0, 4, 7 }, { 0, 3, 7 }, { 0, 4, 10 }, { 0, 4, 11 }, { 0, 3, 10 }, { 0, 3, 6 }, { 0, 4, 8 }, { 0, 5, 7 }, { 0, 4, 2 } };
static const uint8_t OMNI0[OMNI_BYTES] = { OM_OFF, 0, 60, 60, OF_WHITE, 1, 0, 50, 0, 70, 0,
    5, 0, 7, 2 | 1 << 4, 9 | 1 << 4, 4 | 1 << 4, 7 | 2 << 4, 4 | 2 << 4, 2 | 2 << 4, 10, 9 | 2 << 4 };   /* F C G Dm Am Em G7 E7 D7 Bb A7 */
static const uint8_t OMNI_MAX[OMV_PADS] = { OM_OMNI, 1, 78, 108, OF_N - 1, 3, 1, 100, 1, 100, 1 };
void omni_default(uint8_t *o) { for (int i = 0; i < OMNI_BYTES; i++) o[i] = OMNI0[i]; }
void omni_check(uint8_t *o)
{
    for (int i = 0; i < OMNI_BYTES; i++)
        if (i < OMV_PADS ? o[i] > OMNI_MAX[i] || (i == OMV_POINT && o[i] < 54) || (i == OMV_XPOINT && o[i] < 24) : (o[i] & 15) > 11 || (o[i] >> 4) >= OC_N) o[i] = OMNI0[i];
}
static int fold(int pc, int lo) { return lo + ((pc - lo) % 12 + 12) % 12; }
static const int8_t WHITE_AT[12] = { 0, -1, 1, -1, 2, 3, -1, 4, -1, 5, -1, 6 };
static int whites(int n) { return 7 * (n / 12) + WHITE_AT[n % 12]; }   /* a white key's place on the keyboard */
int omni_button(int n)
{
    static const int8_t B[12] = { -1, 3, -1, 4, -1, -1, 0, -1, 1, -1, 2, -1 };   /* F#3 the first */
    if (n < 0 || n > 127 || WHITE_AT[n % 12] >= 0) return -1;
    while (n < 53) n += 24;                               /* (a wider keyboard: two octaves of buttons, over again) */
    while (n > 79) n -= 24;
    return B[n % 12] + 5 * ((n - 54) / 12);
}
int omni_chord(int root, int type, uint8_t *out)
{
    out[0] = (uint8_t)fold(root, 36);
    for (int i = 0; i < 3; i++) out[1 + i] = (uint8_t)fold(root + TONES[type][i], 54);
    sort(out, 4);
    return 4;
}
int omni_string(int root, int type, int n, int oct)
{
    if (n < 0 || n > 127 || WHITE_AT[n % 12] < 0) return -1;
    int s = whites(n) - whites(53), k = s >= 0 ? s / 3 : -((2 - s) / 3);
    int x = fold(root + TONES[type][s - 3 * k], 42 + 12 * (k + oct));
    while (x > 108) x -= 12;
    while (x < 24) x += 12;
    return x;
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
int omni_harp(const uint8_t *low, int nlow, int root, int point, int n)
{
    if (WHITE_AT[n % 12] < 0 || nlow <= 0) return -1;
    uint8_t iv[12]; int m = 0;
    for (int r = 0; r < 12; r++) for (int i = 0; i < nlow; i++) if (((low[i] - root) % 12 + 12) % 12 == r) { iv[m++] = (uint8_t)r; break; }
    int first = point; while (WHITE_AT[first % 12] < 0) first++;
    int s = whites(n) - whites(first), x = fold(root, first - 6) + 12 * (s / m) + iv[s % m];
    while (x > 108) x -= 12;
    return x;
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
void omni_name(const uint8_t *n, int cnt, int root, char *out)
{
    uint32_t s = 0; char *p = out;
    for (int i = 0; i < cnt; i++) s |= 1u << (((n[i] - root) % 12 + 12) % 12);
    if (!s) { *p = 0; return; }
#define H_(i) ((s >> (i)) & 1u)
#define P_(t) do { const char *q = t; while (*q) *p++ = *q++; } while (0)
    P_(harm_note_name[(root % 12 + 12) % 12]);
    int maj = H_(4), min = H_(3) && !maj;
    if (min && H_(6) && !H_(7)) P_("dim"); else if (min) P_("m"); else if (maj && H_(8) && !H_(7)) P_("+");
    if (H_(10)) P_("7"); else if (H_(11)) P_("M7");
    if (!maj && !min) { if (H_(5)) P_("sus"); else if (H_(7) && !(s & ~129u)) P_("5"); }
    else if (H_(2)) { if (H_(10) || H_(11)) p[-1] = '9'; else P_("add9"); };
    *p = 0;
#undef H_
#undef P_
}
