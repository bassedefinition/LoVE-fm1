/* SPDX-License-Identifier: GPL-3.0-only
 * The 96 DX7 pads (app/love_pads.c): every value in the DX7's ranges, a printable name, no voice twice. */
#include <stdio.h>
#include <string.h>
#include "../app/love_pads.h"
int main(void)
{
    int bad = 0;
    for (int v = 0; v < LOVE_PADS_N; v++) {
        const uint8_t *m = love_pads[v];
        for (int k = 0; k < 6; k++) {
            const uint8_t *o = m + 17 * k;
            for (int j = 0; j < 11; j++) if (o[j] > 99) { printf("pad %d op %d byte %d = %d\n", v + 1, 6 - k, j, o[j]); bad++; }
            if (o[14] > 99 || o[16] > 99 || ((o[15] >> 1) & 31) > 31 || ((o[12] >> 3) & 15) > 14) { printf("pad %d op %d\n", v + 1, 6 - k); bad++; }
        }
        for (int j = 102; j < 110; j++) if (m[j] > 99) { printf("pad %d pitch eg %d\n", v + 1, j); bad++; }
        if ((m[110] & 31) > 31 || m[112] > 99 || m[113] > 99 || m[114] > 99 || m[115] > 99 || ((m[116] >> 1) & 7) > 5 || m[117] > 48) { printf("pad %d global\n", v + 1); bad++; }
        int printable = 0;
        for (int j = 118; j < 128; j++) { if (m[j] < 32 || m[j] > 126) { printf("pad %d name byte %d\n", v + 1, j); bad++; } else if (m[j] != ' ') printable = 1; }
        if (!printable) { printf("pad %d no name\n", v + 1); bad++; }
        for (int w = 0; w < v; w++) if (!memcmp(m, love_pads[w], 118)) { printf("pads %d and %d are the same voice\n", w + 1, v + 1); bad++; }
    }
    printf("pads: %d voices, %d problems\n", LOVE_PADS_N, bad);
    return bad != 0;
}
