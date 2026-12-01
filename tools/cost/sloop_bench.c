/* SPDX-License-Identifier: GPL-3.0-only
 * What LoVE's own engines cost a block, counted by callgrind the same way as lxr_bench.c (only the render loop):
 *   sloop_bench pad | acid | drum | all
 * pad: FM6, a 6-note chord held (6 voices); acid: the 303, a 16th line with slides and accents; drum: SLOOP's DRUM
 * engine, kick, snare and hats on 16ths (for comparison with LXR); all: the three at once, through the effects. */
#include <stdio.h>
#include <string.h>
#include <valgrind/callgrind.h>
#include "../../engine/engine.h"

#define BLOCKS 2000
#define SIXTEENTH 86
static int16_t fxmem[GB_FX_MEM], pmem[GB_PUNCH_MEM];
static gb_sound S;
static int32_t out[GB_BLOCK * 2];

static void track(int t, int eng, int poly)
{
    gb_patch *p = &S.trk[t].patch;
    gb_patch_default(p, eng);
    if (poly) p->poly = (uint8_t)poly;
    gb_patch_set(p, SP_SUS, 127);
    sm_jump(&S.trk[t].level, 1.0f);
}

static void hit(int n, float v) { snd_note_on(&S, GB_OWNER(OWN_SEQ, 0), 3, n, v); snd_note_off(&S, GB_OWNER(OWN_SEQ, 0), 3, n); }

int main(int argc, char **argv)
{
    const char *sc = argc > 1 ? argv[1] : "all";
    int pad = !strcmp(sc, "pad") || !strcmp(sc, "all"), acid = !strcmp(sc, "acid") || !strcmp(sc, "all"),
        drum = !strcmp(sc, "drum") || !strcmp(sc, "all");
    snd_init(&S, fxmem, pmem); sm_jump(&S.master, 1.0f);
    track(1, ENG_FM6, 6); track(2, ENG_ACID, 0); track(3, ENG_DRUM, 0);
    static const int chord[6] = { 48, 55, 60, 63, 67, 70 }, line[16] = { 36, 36, 48, 36, 39, 36, 43, 46, 36, 48, 36, 41, 36, 39, 43, 36 };
    if (pad) for (int k = 0; k < 6; k++) snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, chord[k], 0.8f);
    for (int b = 0; b < 50; b++) snd_render(&S, out);
    long long sum = 0; int last = -1;
    CALLGRIND_TOGGLE_COLLECT;
    for (int b = 0; b < BLOCKS; b++) {
        if (b % SIXTEENTH == 0) {
            int st = (b / SIXTEENTH) % 16;
            if (acid) {
                int n = line[st], slide = st % 4 == 3;
                if (!slide && last >= 0) snd_note_off(&S, GB_OWNER(OWN_SEQ, 0), 2, last);
                snd_note_on(&S, GB_OWNER(OWN_SEQ, 0), 2, n, st % 8 == 4 ? 1.25f : 0.8f);
                if (slide && last >= 0 && last != n) snd_note_off(&S, GB_OWNER(OWN_SEQ, 0), 2, last);
                last = n;
            }
            if (drum) {
                if (st % 4 == 0) hit(0, 1.0f);
                if (st % 8 == 4) hit(2, 1.0f);
                hit(st % 4 == 2 ? 5 : 4, 0.7f);
            }
        }
        snd_render(&S, out);
        sum += out[0];
    }
    CALLGRIND_TOGGLE_COLLECT;
    printf("sloop %s: %d blocks, %d voices at the end (%lld)\n", sc, BLOCKS, snd_voices(&S), sum);
    return 0;
}
