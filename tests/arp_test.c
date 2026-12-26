/* SPDX-License-Identifier: GPL-3.0-only
 * The arpeggiator's modes, against SLOOP's own examples: C, E and G held. */
#include "../app/arp.h"
#include "../app/harp.h"
#include "../app/harmony.h"
#include <stdio.h>
#include <string.h>
static int checks, fails;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static void run(int mode, int oct, int ord, const uint8_t *held, int n, int steps, char *got)
{
    arp_cfg c = { (uint8_t)mode, 3, (uint8_t)oct, 50, 0, 100, 0, (uint8_t)ord };
    uint32_t r = 1; int w = 0; got[0] = 0;
    static const char *const NM[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    for (int k = 0; k < steps; k++) {
        uint8_t o[4]; int m = arp_pick(&c, held, n, (uint32_t)k, &r, &w, o);
        for (int i = 0; i < m; i++) { strcat(got, NM[o[i] % 12]); if (o[i] >= 72) strcat(got, "'"); if (i + 1 < m) strcat(got, "+"); }
        strcat(got, " ");
    }
}
int main(void)
{
    printf("arp: the modes, C E G held\n");
    const uint8_t ceg[3] = { 60, 64, 67 }, gce[3] = { 67, 60, 64 };
    static const struct { int mode; const char *want; } T[] = {
        { AM_UP, "C E G C " }, { AM_DN, "G E C G " }, { AM_UPDN, "C E G E C " }, { AM_DNUP, "G E C E G " },
        { AM_UP8, "C E G C' C " }, { AM_CONV, "C G E C " }, { AM_DIVG, "E G C E " }, { AM_PINKY, "C G E G C " },
        { AM_THUMB, "C E C G C " }, { AM_REPEAT, "G G G " } };
    char got[256];
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        int steps = 0; for (const char *p = T[i].want; *p; p++) steps += *p == ' ';
        run(T[i].mode, 1, 0, ceg, 3, steps, got);
        CHECK(!strcmp(got, T[i].want), "%s: '%s' (want '%s')", ARP_MODE[T[i].mode], got, T[i].want);
    }
    run(AM_ORD, 1, 0, gce, 3, 4, got);  CHECK(!strcmp(got, "G C E G "), "ORD: '%s'", got);
    run(AM_UP, 1, 1, gce, 3, 3, got);   CHECK(!strcmp(got, "G C E "), "UP, ORD PLAY: '%s'", got);
    run(AM_UP, 2, 0, ceg, 3, 7, got);   CHECK(!strcmp(got, "C E G C' E' G' C "), "UP, 2 octaves: '%s'", got);
    run(AM_CHORD, 2, 0, ceg, 3, 3, got); CHECK(!strcmp(got, "C+E+G C'+E'+G' C+E+G "), "CHORD: '%s'", got);
    /* WALK: one step at a time, never out of the notes held */
    arp_cfg c = { AM_WALK, 3, 2, 50, 0, 100, 0, 0 }; uint32_t r = 7; int w = 0, prev = -1, ok = 1;
    for (int k = 0; k < 200; k++) { uint8_t o[4]; arp_pick(&c, ceg, 3, (uint32_t)k, &r, &w, o); if (w < 0 || w > 5 || (prev >= 0 && (w - prev > 1 || prev - w > 1))) ok = 0; prev = w; }
    CHECK(ok, "WALK left its path");
    uint8_t one = 60, o[4]; uint32_t rr = 1; int ww = 0;
    for (int m = 1; m < AM_N; m++) { if (m == AM_UP8) continue;   /* (its C' is meant) */
        arp_cfg cc = { (uint8_t)m, 3, 1, 50, 0, 100, 0, 0 }; for (int k = 0; k < 8; k++) if (arp_pick(&cc, &one, 1, (uint32_t)k, &rr, &ww, o) < 1 || o[0] != 60) { CHECK(0, "%s with one note held", ARP_MODE[m]); break; } }
    /* (LoVE) HARP, on the strings: each mode from the string 0, SIZE 5 */
    {
        uint8_t om[OMNI_BYTES]; int8_t k0[1] = { 0 }, two[2] = { 4, 0 }; int wk = 0; harp_hit h;
        static const struct { int m; const char *want; } W[] = { { AM_UP, "012340" }, { AM_DN, "432104" }, { AM_UPDN, "0123432101" }, { AM_DNUP, "4321012343" }, { AM_CONV, "041320" }, { AM_DIVG, "231402" },
            { AM_REPEAT, "0000" }, { AM_UP8, "0123460" }, { AM_PINKY, "041424340" }, { AM_THUMB, "010203040" }, { HM_CD, "0413231404" }, { HM_THIRDS, "0213240" }, { HM_STAIRS, "0121232340" }, { HM_BROKEN, "02123444" } };
        omni_default(om); om[OMV_HSIZE] = 5;
        harp_pick(om, k0, 1, 0, 0, 1, &wk, &h); CHECK(!h.n, "OFF plays");
        for (unsigned i = 0; i < sizeof W / sizeof W[0]; i++) {
            om[OMV_HMODE] = (uint8_t)W[i].m; int j = 0; char g[24];
            for (; W[i].want[j]; j++) { harp_pick(om, k0, 1, (uint32_t)j, (uint32_t)j, 1, &wk, &h); g[j] = (char)('0' + h.s[0]); } g[j] = 0;
            CHECK(!strcmp(g, W[i].want), "HARP %s: %s (want %s)", harp_mode(W[i].m), g, W[i].want);
        }
        /* two keys: those strings, then an octave up; ORD as pressed */
        om[OMV_HMODE] = AM_UP; { static const int U[5] = { 0, 3, 4, 6, 7 }; for (int i = 0; i < 5; i++) { harp_pick(om, two, 2, 0, (uint32_t)i, 1, &wk, &h); CHECK(h.s[0] == U[i], "two keys, %d: %d", i, h.s[0]); } }
        om[OMV_HMODE] = AM_ORD; { static const int U[5] = { 4, 0, 7, 3, 10 }; for (int i = 0; i < 5; i++) { harp_pick(om, two, 2, 0, (uint32_t)i, 1, &wk, &h); CHECK(h.s[0] == U[i], "ORD, %d: %d", i, h.s[0]); } }
        /* RND, WALK, SHUFFL never strike a string twice running; SHUFFL plays them all; the same seed, the same run */
        for (int q = 0; q < 3; q++) {
            static const int M[3] = { AM_RND, AM_WALK, HM_SHUF }; int was = -9, bad = 0, all = 0; om[OMV_HMODE] = (uint8_t)M[q];
            for (int i = 0; i < 400; i++) { harp_pick(om, k0, 1, (uint32_t)i, (uint32_t)i, 77, &wk, &h); bad += h.s[0] == was || h.s[0] < 0 || h.s[0] > 4; was = h.s[0]; all |= 1 << was; if (q == 2 && i % 5 == 4) { bad += all != 31; all = 0; } }
            CHECK(!bad, "%s: %d bad", harp_mode(M[q]), bad);
        }
        /* everything it can be set to: never past its strings, never more than four at once, each mode and rhythm sounds */
        for (int m = 1; m < HM_N; m++) for (int y = 0; y < HY_N; y++) for (int sz = 2; sz <= HARP_KEYS; sz += 5) for (int d = 0; d < HD_N * HV_N; d++) for (int rt = 5; rt < 7; rt++) {
            om[OMV_HMODE] = (uint8_t)m; om[OMV_HRHY] = (uint8_t)y; om[OMV_HSIZE] = (uint8_t)sz; om[OMV_HDBL] = (uint8_t)(d % HD_N); om[OMV_HMOVE] = (uint8_t)(d / HD_N); om[OMV_HRATE] = (uint8_t)rt; om[OMV_HVARY] = (uint8_t)(d * 4);
            uint32_t st = 0; int n = 0, bad = 0; for (uint32_t p = 0; p < 48; p++) { harp_pick(om, two, 1 + (d & 1), p, st, 5, &wk, &h); st += h.go; n += h.n; if (h.n > 4) bad++; for (int i = 0; i < h.n; i++) if (h.s[i] < -8 || h.s[i] > 50) bad++; }
            if (bad || !n) { CHECK(0, "%s %s SIZE %d: %d notes, %d bad", harp_mode(m), HARP_RHYTHM[y], sz, n, bad); }
        }
        CHECK(omni_string_note(0, OC_MAJ, 0) == 43 && omni_string_note(0, OC_MAJ, 3) == 55 && omni_string_note(0, OC_MAJ, -3) == 31, "the strings by number");
    }
    printf("%d checks, %d failed\n", checks, fails);
    return fails != 0;
}
