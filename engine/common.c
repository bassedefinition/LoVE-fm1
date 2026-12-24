/* SPDX-License-Identifier: GPL-3.0-only
 * What the engines share: the sine table, the state-variable filter's coefficients. Written for this project. */
#include "engine.h"

int16_t gb_sine[1025] GB_LOWRAM;                       /* (filled by gb_tables_init, at snd_init) */
float gb_sinf[1024] GB_LOWRAM, gb_sind[1024] GB_LOWRAM;                  /* (LoVE, 8 KB of the low RAM's 20 KB left) */
GB_SMALL void gb_tables_init(void)
{
    for (int i = 0; i <= 1024; i++) gb_sine[i] = (int16_t)(gb_sin_turn((float)(i & 1023) * (1.0f / 1024.0f)) * 32767.0f + (i < 512 ? 0.5f : -0.5f));
    for (int i = 0; i < 1024; i++) { gb_sinf[i] = (float)gb_sine[i] * (1.0f / 32767.0f); gb_sind[i] = (float)(gb_sine[i + 1] - gb_sine[i]) * (1.0f / 32767.0f) * (1.0f / 65536.0f); }
}
__attribute__((noinline)) float gb_flush(float x) { return (x < GB_TINY && x > -GB_TINY) ? 0.0f : x; }
