/* SPDX-License-Identifier: GPL-3.0-only
 * What the LXR engine (Tack's port, pinned in .github/workflows/cost.yml) costs a block, counted by callgrind:
 *   lxr_bench idle | busy | kick
 * idle: the init kit, no note; busy: the seven voices hit every 16th at 120 BPM; kick: drum 1 alone, on the beat.
 * Only the render loop is counted (run with --collect-atstart=no). Tack's own figure for its FM-1 build, the init kit
 * with no FX: 103,287 x86 instructions a block = CPU 42 on the device (one core, 360 MHz). */
#include <stdio.h>
#include <string.h>
#include <valgrind/callgrind.h>
#include "lxr_core.h"

#define BLOCKS 2000
#define SIXTEENTH 86                     /* blocks: 44,100 / 64 / 8 at 120 BPM */

int main(int argc, char **argv)
{
    const char *sc = argc > 1 ? argv[1] : "idle";
    static int16_t d1[OUTPUT_DMA_SIZE * 2], d2[OUTPUT_DMA_SIZE * 2];
    lxr_host_init();
    for (int b = 0; b < 400; b++) lxr_host_renderBlock(d1, d2);      /* (the first hit after init comes late) */
    long long sum = 0;
    CALLGRIND_TOGGLE_COLLECT;
    for (int b = 0; b < BLOCKS; b++) {
        if (b % SIXTEENTH == 0) {
            int step = b / SIXTEENTH;
            if (!strcmp(sc, "busy")) for (int v = 0; v < 7; v++) lxr_host_noteOn((uint8_t)v, 60, 100);
            else if (!strcmp(sc, "kick") && step % 4 == 0) lxr_host_noteOn(0, 60, 100);
        }
        lxr_host_renderBlock(d1, d2);
        sum += d1[0];
    }
    CALLGRIND_TOGGLE_COLLECT;
    printf("lxr %s: %d blocks (%lld)\n", sc, BLOCKS, sum);
    return 0;
}
