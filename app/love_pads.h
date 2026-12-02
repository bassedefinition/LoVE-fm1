/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's DX7 pads (app/love_pads.c, tools/mkpads.py): 128 packed DX7 voices (VMEM, 128 bytes each, the layout
 * fm6_user_set takes), in 4 banks of 32: HISTO (Yamaha factory), LIBRES (SynprezFM, from Dexed), HOMMAGES, KEYS (pianos, EPs, clavs, organs, mallets: SynprezFM).
 * The voice name is bytes 118..127. Provenance: docs/PADS-DX7.md. */
#pragma once
#include <stdint.h>
#define LOVE_PADS_NBANK 4
#define LOVE_PADS_N (LOVE_PADS_NBANK * 32)
extern const char *const love_pads_bank_name[LOVE_PADS_NBANK];
extern const uint8_t love_pads[LOVE_PADS_N][128];
extern const int8_t love_pads_trim[LOVE_PADS_N];   /* 1/2 dB, for the track's TRIM: all as loud (tests/pad_levels.c) */
