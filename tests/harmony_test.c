/* SPDX-License-Identifier: GPL-3.0-only
 * The key, scales and chords (app/harmony.c): what the keys play, as SLOOP's guide describes it. */
#include "../app/harmony.h"
#include <stdio.h>
#include <string.h>

static int checks, fails;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("  FAIL: " __VA_ARGS__); printf("\n"); } } while (0)
/* the keys: F3 = 0 ... the white ones */
enum { F3 = 0, Fs3 = 1, G3 = 2, Gs3 = 3, A3 = 4, As3 = 5, B3 = 6, C4 = 7, Cs4 = 8, D4 = 9, Ds4 = 10, E4 = 11, G4 = 14, A4 = 16 };
static int notes(const harm_cfg *c, int key, int plus, uint8_t *o) { return harm_notes(c, key, 0, plus, o); }

int main(void)
{
    uint8_t o[5]; int n; char lab[12];
    printf("harmony: keys, scales, chords, CHORD+\n");
    harm_cfg c = { 0, 0, KEYS_OFF, CH_OFF, 0 };
    n = notes(&c, C4, 0, o); CHECK(n == 1 && o[0] == 60, "C4 chromatic: %d", o[0]);
    n = notes(&c, Fs3, 0, o); CHECK(n == 1 && o[0] == 54, "F#3: %d", o[0]);
    /* SNAP in D minor: C#4 rounds down to C4 */
    c = (harm_cfg){ 2, 2, KEYS_SNAP, CH_OFF, 0 };
    n = notes(&c, Cs4, 0, o); CHECK(n == 1 && o[0] == 60, "snap C#4 in D minor: %d", o[0]);
    n = notes(&c, D4, 0, o); CHECK(o[0] == 62, "snap D4: %d", o[0]);
    /* WHITE in D minor: C4 is D4, D4 is E4, E4 is F4; B3 is C4; the black keys silent */
    c.keys = KEYS_WHITE;
    n = notes(&c, C4, 0, o); CHECK(n == 1 && o[0] == 62, "white C4 = root D: %d", o[0]);
    n = notes(&c, E4, 0, o); CHECK(o[0] == 65, "white E4 = F: %d", o[0]);
    n = notes(&c, B3, 0, o); CHECK(o[0] == 60, "white B3 = C below: %d", o[0]);
    CHECK(notes(&c, Cs4, 0, o) == 0, "a black key with WHITE");
    /* chords in C major: C4 = C E G, D4 = D F A, G4 = G B D */
    c = (harm_cfg){ 0, 1, KEYS_OFF, CH_TRIAD, 0 };
    n = notes(&c, C4, 0, o); CHECK(n == 3 && o[0] == 60 && o[1] == 64 && o[2] == 67, "C: %d %d %d", o[0], o[1], o[2]);
    n = notes(&c, D4, 0, o); CHECK(n == 3 && o[0] == 62 && o[1] == 65 && o[2] == 69, "Dm: %d %d %d", o[0], o[1], o[2]);
    n = notes(&c, G4, 0, o); CHECK(n == 3 && o[0] == 67 && o[1] == 71 && o[2] == 74, "G: %d %d %d", o[0], o[1], o[2]);
    /* CHORD+: G4 + G# = G7; F# + G# = Gm7; on C4, F# + G#: C Eb G B (the 7th of the scale) */
    n = notes(&c, G4, harm_plus_of_key(Gs3), o); CHECK(n == 4 && o[3] == 77, "G7: top %d", o[3]);
    n = notes(&c, G4, harm_plus_of_key(Fs3) | harm_plus_of_key(Gs3), o); CHECK(n == 4 && o[1] == 70 && o[3] == 77, "Gm7: %d %d %d %d", o[0], o[1], o[2], o[3]);
    n = notes(&c, C4, CP_MINMAJ | CP_7TH, o); CHECK(n == 4 && o[0] == 60 && o[1] == 63 && o[2] == 67 && o[3] == 71, "C-Eb-G-B: %d %d %d %d", o[0], o[1], o[2], o[3]);
    n = notes(&c, C4, CP_SUS4, o); CHECK(o[1] == 65, "Csus4: %d", o[1]);
    n = notes(&c, C4, CP_INV, o); CHECK(n == 3 && o[0] == 64 && o[2] == 72, "C first inversion: %d %d %d", o[0], o[1], o[2]);
    CHECK(notes(&c, Cs4, 0, o) == 0, "a black key in chord mode plays nothing (it changes the chord)");
    /* 9TH: 1 3 7 9; POWER: 1 5 8; the chromatic scale gives minor chords */
    c.chord = CH_9TH; n = notes(&c, C4, 0, o); CHECK(n == 4 && o[1] == 64 && o[2] == 71 && o[3] == 74, "C9 (1 3 7 9): %d %d %d %d", o[0], o[1], o[2], o[3]);
    c.chord = CH_POWER; n = notes(&c, C4, 0, o); CHECK(n == 3 && o[1] == 67 && o[2] == 72, "C5: %d %d %d", o[0], o[1], o[2]);
    c = (harm_cfg){ 9, 0, KEYS_OFF, CH_TRIAD, 0 };
    n = notes(&c, C4, 0, o); CHECK(o[0] == 69 && o[1] == 72 && o[2] == 76, "A minor from the chromatic scale: %d %d %d", o[0], o[1], o[2]);
    /* transpose, the octave */
    c = (harm_cfg){ 0, 1, KEYS_OFF, CH_OFF, -12 };
    n = harm_notes(&c, C4, 1, 0, o); CHECK(o[0] == 60, "transpose -12, octave +1: %d", o[0]);
    /* the labels SEL shows */
    c = (harm_cfg){ 0, 1, KEYS_OFF, CH_TRIAD, 0 };
    harm_chord_label(&c, 4, lab); CHECK(!strcmp(lab, "C"), "label I: %s", lab);
    harm_chord_label(&c, 5, lab); CHECK(!strcmp(lab, "Dm"), "label II: %s", lab);
    harm_chord_label(&c, 10, lab); CHECK(!strcmp(lab, "Bdim"), "label VII: %s", lab);
    c.chord = CH_7TH; harm_chord_label(&c, 8, lab); CHECK(!strcmp(lab, "G7"), "label V7: %s", lab);
    harm_chord_label(&c, 5, lab); CHECK(!strcmp(lab, "Dm7"), "label II7: %s", lab);
    /* every key, every setting: notes in range, sorted, no more than 5 */
    int bad = 0;
    for (int r = 0; r < 12; r++) for (int s = 0; s < SCALE_N; s++) for (int k = 0; k < KEYS_N; k++) for (int ch = 0; ch < CH_N; ch++)
        for (int key = 0; key < 27; key++) for (int pl = 0; pl < 32; pl += 3) {
            harm_cfg x = { (uint8_t)r, (uint8_t)s, (uint8_t)k, (uint8_t)ch, 0 };
            n = harm_notes(&x, key, 3, pl, o);
            if (n > 5) bad++;
            for (int i = 1; i < n; i++) if (o[i] < o[i - 1] || o[i] > 127) bad++;
        }
    CHECK(!bad, "%d bad note lists", bad);
    /* (LoVE) SPLIT: OFFWORLD's; OMNI: FoMni's chord buttons and strings, the banks of progressions, AUTO's walk */
    {
        uint8_t om[OMNI_BYTES], ch[5]; char nm[12];
        omni_default(om);
        CHECK(om[OMV_MODE] == OM_OFF && om[OMV_PADS] == OMNI_CH(5, OC_MAJ) && om[OMV_PADS + 9] == OMNI_CH(9, OC_7) && !om[OMV_BANK], "the settings at first: F .. A7");
        om[SPV_POINT] = 200; om[OMV_PADS + 3] = 0xFF; om[OMV_BANK] = 200; om[OMV_AUTO] = 9; om[OMV_UBASE] = (uint8_t)omni_user(); omni_check(om);
        CHECK(om[SPV_POINT] == 60 && om[OMV_PADS + 3] == OMNI_CH(2, OC_MIN) && !om[OMV_BANK] && !om[OMV_AUTO] && !om[OMV_UBASE], "out of range: the defaults");
        /* the keys: ten of the eleven black ones on the FM-1; a MIDI keyboard counts from C, an octave a progression, over again further on */
        { int b = 0, m = 0; for (int n = 53; n < 80; n++) if (omni_button(n, OMNI_FM1) >= 0) CHECK(omni_button(n, OMNI_FM1) == b++, "the FM-1's %d: button %d", n, omni_button(n, OMNI_FM1));
          CHECK(b == 10 && omni_button(78, OMNI_FM1) == -1, "%d buttons, the eleventh silent", b);
          for (int n = 48; n < 73; n++) if (omni_button(n, OMNI_MIDI) >= 0) CHECK(omni_button(n, OMNI_MIDI) == m++, "MIDI %d: button %d", n, omni_button(n, OMNI_MIDI));
          CHECK(m == 10 && omni_button(73, OMNI_MIDI) == 0 && omni_button(46, OMNI_MIDI) == 9 && omni_button(37, OMNI_MIDI) == 5, "25 keys: %d buttons", m); }
        omni_chord(0, OC_MAJ, ch); CHECK(ch[0] == 36 && ch[1] == 55 && ch[2] == 60 && ch[3] == 64, "C: C2 G3 C4 E4 (%d %d %d %d)", ch[0], ch[1], ch[2], ch[3]);
        omni_chord(9, OC_MIN7, ch); CHECK(ch[0] == 45 && ch[1] == 55 && ch[2] == 60 && ch[3] == 64, "Am7: A2 G3 C4 E4 (%d %d %d %d)", ch[0], ch[1], ch[2], ch[3]);
        /* the white keys: three an octave, always rising; the FM-1's first and a MIDI keyboard's C the same note */
        CHECK(omni_string(0, OC_MAJ, 53, OMNI_FM1, 0) == 43 && omni_string(0, OC_MAJ, 55, OMNI_FM1, 0) == 48 && omni_string(0, OC_MAJ, 57, OMNI_FM1, 0) == 52 && omni_string(0, OC_MAJ, 59, OMNI_FM1, 0) == 55 && omni_string(0, OC_MAJ, 54, OMNI_FM1, 0) == -1, "C's first strings: G2 C3 E3 G3");
        CHECK(omni_string(0, OC_MAJ, 48, OMNI_MIDI, 0) == 43 && omni_string(0, OC_MAJ, 53, OMNI_FM1, 1) == 55, "a MIDI keyboard's C, an octave up");
        /* OFFWORLD's own test (tests/split.txt): A under the split, C4 the point: C4 plays A3, D4 B3; G minor, SNAP: C#4 plays C4 */
        CHECK(omni_follow(OF_WHITE, 0, 9, 60, 60) == 57 && omni_follow(OF_WHITE, 0, 9, 60, 62) == 59 && omni_follow(OF_WHITE, 0, 9, 60, 61) == -1, "WHITE over A");
        CHECK(omni_follow(OF_SNAP, 2, 7, 60, 61) == 60 && omni_follow(OF_OFF, 2, 7, 60, 61) == 61, "SNAP over G, OFF");
        { static const uint8_t L[3] = { 45, 48, 52 }; omni_name(L, 3, 9, "A", nm); CHECK(!strcmp(nm, "Am"), "named %s", nm); }
        CHECK(omni_fifth(2, 9, 71) == 79 || omni_fifth(2, 9, 71) == 77, "EPIC on B in A minor: F or G"); CHECK(omni_fifth(-1, 0, 60) == 67, "a perfect fifth");
        CHECK(omni_shift(1, 0, 2, 4) == 1 && omni_shift(1, 0, 2, 0) == 2 && omni_shift(1, 0, 7, 0) == -5 && omni_shift(1, 0, 10, 4) == -2, "the bass over D, G, Bb in C major");
        /* names: as the key writes them */
        static const struct { uint8_t root, type, key, minor; const char *n; } NM[] = { { 8, OC_MAJ7, 0, 1, "AbM7" }, { 8, OC_7, 9, 0, "G#7" }, { 10, OC_MIN7, 5, 0, "Bbm7" }, { 6, OC_M7B5, 7, 0, "F#m7b5" }, { 3, OC_MAJ, 0, 0, "Eb" },
            { 11, OC_DIM7, 0, 1, "Bdim7" }, { 8, OC_MAJ, 9, 1, "G#" }, { 1, OC_MIN, 9, 0, "C#m" }, { 1, OC_MAJ9, 0, 1, "DbM9" }, { 0, OC_ADD9, 0, 0, "Cadd9" }, { 6, OC_AUG, 1, 0, "Gb+" } };
        for (unsigned i = 0; i < sizeof NM / sizeof NM[0]; i++) { omni_chord_name(NM[i].root, NM[i].type, NM[i].key, NM[i].minor, nm); CHECK(!strcmp(nm, NM[i].n), "%s named %s", NM[i].n, nm); }
        /* each type: found back from its notes (a clip's chords), with a white key's note on the same beat too; its strings rise, on its own notes or a triad's over it */
        for (int r = 0; r < 12; r++) for (int t = 0; t < OC_N; t++) {
            uint32_t up = 0; int k = omni_chord(r, t, ch), last = 0; CHECK(k == 4 && ch[0] >= 36 && ch[0] < 48 && ch[1] >= 54 && ch[3] < 66 && ch[1] < ch[2] && ch[2] < ch[3], "chord %d %s: %d %d %d %d", r, omni_type_name[t], ch[0], ch[1], ch[2], ch[3]);
            for (int i = 1; i < 4; i++) up |= 1u << (ch[i] % 12);
            int f = omni_find(ch[0], up); uint8_t c2[5]; if (f >= 0) omni_chord(r, f, c2); CHECK(f >= 0 && !memcmp(ch, c2, 4), "%d %s found as %d", r, omni_type_name[t], f);
            for (int n = 53; n < 80; n++) { int x = omni_string(r, t, n, OMNI_FM1, 0); if (x < 0) continue; CHECK(x > last && x >= 42 && x <= 108, "%d %s: the key %d plays %d after %d", r, omni_type_name[t], n, x, last); last = x; if (f >= 0 && x >= 54 && x < 66) CHECK(omni_find(ch[0], up | 1u << (x % 12)) >= 0, "%d %s: lost with its own string %d", r, omni_type_name[t], x); }
        }
        /* the banks: names that fit, chords in range, no chord twice running, the voices close (Loup: "des banques de suites d'accords") */
        for (int b = 0; b < omni_banks(); b++) {
            om[OMV_BANK] = (uint8_t)b; CHECK(strlen(omni_bank_name(b)) <= 7, "bank %d", b);
            for (int c = 0; c < b; c++) CHECK(strcmp(omni_bank_name(b), omni_bank_name(c)), "two banks %s", omni_bank_name(b));
            for (int i = 0; i < OMNI_BTN; i++) {
                CHECK(omni_ch(om, i) < 12 * OC_N, "%s, chord %d", omni_bank_name(b), i);
                for (int j = 0; j < i; j++) CHECK(omni_ch(om, i) != omni_ch(om, j), "%s: chord %d is chord %d (Loup: no chord twice)", omni_bank_name(b), i, j);
            }
            for (int loop = 0; loop < 3; loop++) for (int from = 0; from < OMNI_BTN; from++) {
                int p = omni_pos(from), seen = 0; CHECK(omni_at(p) == from, "a place for button %d: %d", from, omni_at(p));
                for (int i = 0; i < 34; i++) { int q = omni_step(p, loop); CHECK(omni_ch(om, omni_at(p)) != omni_ch(om, omni_at(q)), "%s: %d then %d, the same chord", omni_bank_name(b), omni_at(p), omni_at(q)); p = q; if (i > 16) seen |= 1 << omni_at(p); }
                CHECK(seen == (loop == 2 ? 0x1FF : from < 5 || from == 9 ? (loop ? 0x1F : 0xF) : 0x1E0), "LOOP %d from %d: %x", loop, from, seen);
            }
        }
        /* the groups: each bank in one, once; the walk goes through them all and stops at the ends */
        { int in[256] = { 0 }, n = 0, i; for (int g = 0; g < omni_groups(); g++) for (i = 0; i < omni_group_size(g); i++) { int b = omni_group_bank(g, i), j; in[b]++; n++; CHECK(omni_group_of(b, &j) == g && j == i, "%s in its group", omni_bank_name(b)); }
          for (int b = 0; b < omni_banks(); b++) CHECK(in[b] == 1, "%s in %d groups", omni_bank_name(b), in[b]);
          int b = 0, k = 1; while (omni_walk(b, 1) != b && k < 999) { CHECK(omni_walk(omni_walk(b, 1), -1) == b, "back to %s", omni_bank_name(b)); b = omni_walk(b, 1); k++; }
          CHECK(k == n && b == omni_user() && omni_walk(0, -3) == 0 && omni_walk(0, 999) == b, "the walk: %d of %d", k, n); }
        /* USER: a bank copied into it, its chords, key and kind; written on, the bank is not */
        for (int b = 0; b < omni_user(); b++) {
            uint8_t w[OMNI_BTN]; om[OMV_BANK] = (uint8_t)b; for (int i = 0; i < OMNI_BTN; i++) w[i] = (uint8_t)omni_ch(om, i);
            omni_copy(om); int same = om[OMV_BANK] == omni_user() && omni_base(om) == b; for (int i = 0; i < OMNI_BTN; i++) same &= omni_ch(om, i) == w[i];
            CHECK(same, "%s into USER", omni_bank_name(b));
            om[OMV_PADS] ^= 1; CHECK(omni_ch(om, 0) != w[0], "USER not written"); om[OMV_BANK] = (uint8_t)b; CHECK(omni_ch(om, 0) == w[0], "%s written on", omni_bank_name(b));
            int sc = omni_bank_scale(b), g = omni_group_of(b, &(int){ 0 }); if (sc) {   /* a mode: SEL's name for it, over SEL's ROOT whatever its SCALE; its chords hold its root */
                int t = 0; CHECK(!strcmp(omni_group_name(g), harm_scale_name[sc]), "%s in %s", omni_bank_name(b), omni_group_name(g));
                for (int s = 0; s < SCALE_N; s++) CHECK(omni_tonic(b, s, 5) == 5, "%s over F, SCALE %d: %d", omni_bank_name(b), s, omni_tonic(b, s, 5));
                CHECK(omni_minor(sc) == omni_bank_minor(b), "%s: its third", omni_bank_name(b));
                for (int i = 0; i < OMNI_BTN; i++) t |= w[i] % 12 == 0;
                CHECK(t, "%s without its tonic", omni_bank_name(b)); }
        }
        { static const struct { const char *b, *n[2]; } SP[] = { { "LOC 2", { "Gb", "Db" } }, { "LYD 2", { "F#", "C#" } }, { "DOR 2", { "F#", "Eb" } }, { "PHRY 1", { "Gb", "Db" } }, { "MIN 1", { "F#", "Ab" } } };   /* C's modes: named by the major key they share */
          static const uint8_t PC[][2] = { { 6, 1 }, { 6, 1 }, { 6, 3 }, { 6, 1 }, { 6, 8 } };
          for (int i = 0; i < 5; i++) for (int b = 0; b < omni_user(); b++) if (!strcmp(omni_bank_name(b), SP[i].b)) { int m = omni_bank_minor(b), k = omni_spell(b, 0, &m); for (int j = 0; j < 2; j++) CHECK(!strcmp(omni_note(PC[i][j], k, m), SP[i].n[j]), "%s: %s for %s", SP[i].b, omni_note(PC[i][j], k, m), SP[i].n[j]); } }
        CHECK(omni_tonic(0, 1, 0) == 0 && omni_tonic(4, 1, 0) == 9 && omni_tonic(0, 2, 0) == 3 && omni_tonic(4, 2, 0) == 0 && omni_tonic(4, 0, 5) == 5, "a minor bank in C major: A; a major one in C minor: Eb");
        int bad2 = 0;
        for (int r = 0; r < 12; r++) for (int n = 0; n < 128; n++) {
            for (int ty = 0; ty < OC_N; ty++) for (int o2 = -3; o2 <= 3; o2++) for (int f = 48; f < 54; f += 5) { int x = omni_string(r, ty, n, f, o2); if (x != -1 && (x < 24 || x > 108)) bad2++; }
            for (int s = 0; s < SCALE_N; s++) { int d = omni_shift(s, 3, r, n % 12); if (d < -9 || d > 9) bad2++; if (n >= 60) for (int f = 0; f < OF_N; f++) { int x = omni_follow(f, s, r, 60, n); if (x < -1 || x > 127) bad2++; } }
            int b = omni_button(n, OMNI_FM1), m = omni_button(n, OMNI_MIDI); if (b < -1 || b > 9 || m < -1 || m > 9 || (b < 0 && n != 78) != (m < 0)) bad2++;
        }
        CHECK(!bad2, "%d notes out of range", bad2);
    }
    printf("%d checks, %d failed\n", checks, fails);
    return fails != 0;
}
