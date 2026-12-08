/* SPDX-License-Identifier: GPL-3.0-only
 * The drum track's kits (engine/drum.c): the LXR engine's (engine/lxr, via Tack), then your sample slots as kits.
 * (LoVE: SLOOP's General MIDI sampled kit, its 32 synthesised kits (drumkits.c) and SYN1..SYN4 are gone) */
#pragma once
#include <stdint.h>
#define GB_KIT_LXR 0            /* PULSE PULSE 2 PULSE 3 PULSE 4 PULSE 5 */
#define GB_NKLXR 5
#define GB_KIT_USR GB_NKLXR     /* U1..U24: a user sample slot (the pool's, engine/sample.h) as a kit */
#define GB_NKITS (GB_KIT_USR + 24)
extern const char *const gb_dkit_names[GB_NKITS];
