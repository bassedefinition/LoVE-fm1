/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup 2026-12-24: "le son de certains presets a changé, blinde le moteur DX7") HALO's sounds, held to what they are:
 * each of the 160 DX7 voices (app/love_pads.c) and FM6's own, played as a player does (a low note, a chord, the same key struck
 * again in its release, a run that takes voices), measured in short windows, in three bands, against tests/fm6_lock.txt.
 * fm6_lock check: a sound that moved by more than 0.5 dB anywhere is named (a test). fm6_lock: writes the file again
 * (make fm6lock), only when a change of sound is wanted: the diff says which sounds it moves. */
#include "../engine/engine.h"
#include "../engine/fm6.h"
#include "../app/love_pads.h"
#include "../app/presets.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define TRK 1
#define WIN 40                                              /* blocks a window: 58 ms */
#define NWIN 40
#define NVAL (NWIN * 3)
#define FLOOR -1000                                         /* 1/10 dB: under it all is silence */
static int16_t fx[GB_FX_MEM];
static gb_sound S;
static double lp1, lp2, en[3]; static int blocks, nval; static int16_t val[NVAL];
static void load(int v)
{
    snd_init(&S, fx, 0); sm_jump(&S.master, 0.1f);
    gb_patch *p = &S.trk[TRK].patch;
    if (v < LOVE_PADS_N) {                                  /* (as fw/main.c apply_pad) */
        int k = v - LOVE_HALO, pt = k >= 0 ? FM6_NFACTORY + (k < FM6_NBANK ? k : FM6_NBANK - 1) : FM6_NFACTORY + FM6_NBANK + v;
        gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, pt); gb_patch_set(p, SP_TRIM, love_pads_trim[v]);
        fm6_user_set(TRK, pt, love_pads[v]);
    } else { p->engine = ENG_FM6; preset_apply(&S, TRK, v - LOVE_PADS_N); }
    sm_jump(&S.trk[TRK].level, 1.0f); sm_jump(&S.trk[TRK].send_cho, 0.0f); sm_jump(&S.trk[TRK].send_dly, 0.0f); sm_jump(&S.trk[TRK].send_rev, 0.0f);
    lp1 = lp2 = en[0] = en[1] = en[2] = 0.0; blocks = nval = 0;
}
static void run(int n)
{
    int32_t o[GB_BLOCK * 2];
    while (n--) {
        snd_render(&S, o);
        for (int i = 0; i < GB_BLOCK; i++) {                /* under 300 Hz, to 3 kHz, over */
            double x = snd_last_l[i]; lp1 += (x - lp1) * 0.0418; lp2 += (x - lp2) * 0.3478;
            en[0] += lp1 * lp1; en[1] += (lp2 - lp1) * (lp2 - lp1); en[2] += (x - lp2) * (x - lp2);
        }
        if (++blocks % WIN) continue;
        for (int b = 0; b < 3; b++) {
            int d = (int)lround(100.0 * log10(en[b] / (WIN * GB_BLOCK) + 1e-20));
            if (nval < NVAL) val[nval++] = (int16_t)(d < FLOOR ? FLOOR : d);
            en[b] = 0.0;
        }
    }
}
static void on(int n) { snd_note_on(&S, GB_OWNER(OWN_KEY, 0), TRK, n, 0.8f); }
static void off(int n) { snd_note_off(&S, GB_OWNER(OWN_KEY, 0), TRK, n); }
static void play(int v)
{
    static const int CH[4] = { 48, 55, 60, 64 };
    load(v);
    on(36); run(240); off(36); run(80);                     /* a low note */
    for (int r = 0; r < 6; r++) {                           /* a chord, struck again in its release */
        for (int k = 0; k < 4; k++) on(CH[k]);
        run(60); for (int k = 0; k < 4; k++) off(CH[k]);
        run(40);
    }
    for (int r = 0; r < 20; r++) { on(60 + r * 7 % 25); run(20); if (r > 7) off(60 + (r - 8) * 7 % 25); }   /* a run, 8 held */
    run(280);
}
static const char *name(int v)
{
    static char b[24]; if (v >= LOVE_PADS_N) return gb_presets[v - LOVE_PADS_N].name;
    snprintf(b, sizeof b, "DX7 %d %.10s", v + 1, (const char *)&love_pads[v][118]); return b;
}
int main(int argc, char **argv)
{
    int check = argc > 1 && !strcmp(argv[1], "check"), n = 0, bad = 0;
    FILE *f = fopen("tests/fm6_lock.txt", check ? "r" : "w");
    if (!f) { printf("fm6 lock: no tests/fm6_lock.txt\n"); return 1; }
    for (int v = 0; v < LOVE_PADS_N + gb_npresets; v++) {
        if (v >= LOVE_PADS_N && gb_presets[v - LOVE_PADS_N].engine != ENG_FM6) continue;
        play(v); n++;
        if (!check) { for (int i = 0; i < NVAL; i++) fprintf(f, "%d%c", val[i], i < NVAL - 1 ? ' ' : '\n'); continue; }
        int worst = 0, at = 0;
        for (int i = 0; i < NVAL; i++) {
            int was; if (fscanf(f, "%d", &was) != 1) { printf("  %s: not in the file\n", name(v)); fclose(f); return 1; }
            int d = val[i] - was; if (was < FLOOR + 200 && val[i] < FLOOR + 200) d = 0;   /* (under -80 dB both: not heard) */
            if (abs(d) > abs(worst)) { worst = d; at = i; }
        }
        if (abs(worst) > 5) { bad++; printf("  %s: %+.1f dB, %s, %.2f s in\n", name(v), worst * 0.1, at % 3 ? at % 3 > 1 ? "treble" : "middle" : "bass", at / 3 * WIN * GB_BLOCK / GB_SR); }
    }
    fclose(f);
    printf("fm6 lock: %d HALO sounds, %s%d moved\n", n, check ? "" : "written, ", bad);
    return bad != 0;
}
