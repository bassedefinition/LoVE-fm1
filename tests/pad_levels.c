/* SPDX-License-Identifier: GPL-3.0-only
 * The 96 DX7 pads' loudness on FM6 (app/love_pads.c): each as heard, as tests/level_tool.c measures the factory
 * sounds (K-weighted, the loudest 400 ms of 4 s, held 3 s (a pad can rise slowly), on C3 C4 C5, the power mean), against FM6's own SOFT PAD
 * (F5). pad_levels: writes data/pads-dx7/trims.txt (each pad's trim, 1/2 dB, -40..40), which tools/mkpads.py puts in
 * love_pads_trim[]; pad_levels check: each pad, with its trim, within 1.5 dB of SOFT PAD (a test). */
#include "../engine/engine.h"
#include "../engine/fm6.h"
#include "../app/love_pads.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
static int16_t fx[GB_FX_MEM];
static gb_sound S;
typedef struct { double b0, b1, b2, a1, a2, x1, x2, y1, y2; } bq;
static double bq_run(bq *f, double x) { double y = f->b0 * x + f->b1 * f->x1 + f->b2 * f->x2 - f->a1 * f->y1 - f->a2 * f->y2; f->x2 = f->x1; f->x1 = x; f->y2 = f->y1; f->y1 = y; return y; }
static void kw_init(bq *k)
{
    double fs = GB_SR, A = pow(10.0, 3.99984 / 40.0), w = 2 * M_PI * 1681.974 / fs, al = sin(w) / (2 * 0.7071752), c = cos(w), sa = 2 * sqrt(A) * al;
    double a0 = (A + 1) - (A - 1) * c + sa;
    k[0] = (bq){ A * ((A + 1) + (A - 1) * c + sa) / a0, -2 * A * ((A - 1) + (A + 1) * c) / a0, A * ((A + 1) + (A - 1) * c - sa) / a0, 2 * ((A - 1) - (A + 1) * c) / a0, ((A + 1) - (A - 1) * c - sa) / a0, 0, 0, 0, 0 };
    w = 2 * M_PI * 38.13547 / fs; al = sin(w) / (2 * 0.5003270); c = cos(w); a0 = 1 + al;
    k[1] = (bq){ (1 + c) / 2 / a0, -(1 + c) / a0, (1 + c) / 2 / a0, -2 * c / a0, (1 - al) / a0, 0, 0, 0, 0 };
}
/* pad v (-1: SOFT PAD) on track 1, one note, with a trim in 1/2 dB: its power as heard */
static double heard(int v, int note, int trim)
{
    snd_init(&S, fx, 0); sm_jump(&S.master, 0.3f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); p->poly = 8;
    gb_patch_set(p, SP_TRIM, trim);
    int32_t o[GB_BLOCK * 2];
    if (v >= 0) { gb_patch_set(p, SP_E7, 0); snd_render(&S, o); fm6_user_set(1, FM6_NFACTORY, love_pads[v]); gb_patch_set(p, SP_E7, FM6_NFACTORY); }
    else gb_patch_set(p, SP_E7, 4);
    sm_jump(&S.trk[1].level, 1.0f);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, note, 0.8f);
    bq kl[2], kr[2]; kw_init(kl); kw_init(kr);
    enum { NB = 2756, WIN = 276 }; static double eb[NB]; double best = 0, run = 0;
    for (int b = 0; b < NB; b++) {
        if (b == 2067) snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, note);
        snd_render(&S, o); double e = 0;
        for (int n = 0; n < GB_BLOCK; n++) { double l = bq_run(&kl[1], bq_run(&kl[0], snd_last_l[n])), r = bq_run(&kr[1], bq_run(&kr[0], snd_last_r[n])); e += l * l + r * r; }
        eb[b] = e; run += e; if (b >= WIN) run -= eb[b - WIN];
        if (run > best) best = run;
    }
    return best / (2.0 * WIN * GB_BLOCK) / 0.09;
}
static double heard3(int v, int trim) { double p = 0; for (int k = 0; k < 3; k++) p += heard(v, 48 + 12 * k, trim); return 10.0 * log10(p / 3.0 + 1e-20); }
int main(int argc, char **argv)
{
    int check = argc > 1 && !strcmp(argv[1], "check");
    static int trim[LOVE_PADS_N];
    if (check) for (int v = 0; v < LOVE_PADS_N; v++) trim[v] = love_pads_trim[v];
    double ref = heard3(-1, 0); int bad = 0;
    FILE *f = check ? 0 : fopen("data/pads-dx7/trims.txt", "w");
    for (int v = 0; v < LOVE_PADS_N; v++) {
        double l = heard3(v, trim[v]);
        if (check) { if (fabs(l - ref) > 1.5) { printf("  pad %d: %+.1f dB from SOFT PAD\n", v + 1, l - ref); bad++; } continue; }
        int t = (int)lround(2.0 * (ref - l)); t = t < -40 ? -40 : t > 40 ? 40 : t;
        double l2 = heard3(v, t);                       /* (once more with it: the trim is not a pure gain at the limiter) */
        t += (int)lround(2.0 * (ref - l2)); t = t < -40 ? -40 : t > 40 ? 40 : t;
        fprintf(f, "%d %d\n", v + 1, t);
    }
    if (f) fclose(f);
    printf("pad levels: %d pads, %s%d off by more than 1.5 dB\n", LOVE_PADS_N, check ? "" : "trims written, ", bad);
    return bad != 0;
}
