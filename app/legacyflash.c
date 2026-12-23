/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) SLOOP's arpeggiator numbers in ours (legacyflash.h). */
#include "legacyflash.h"
#include "arp.h"

/* SLOOP's arpeggiator in ours: its MODE (its order) and RATE (1/4 1/8 1/16 1/32 8T 16T) */
const uint8_t legacy_amode[15] = { AM_OFF, AM_UP, AM_DN, AM_UPDN, AM_RND, AM_ORD, AM_REPEAT, AM_DNUP, AM_UP8, AM_CONV,
                                  AM_DIVG, AM_PINKY, AM_THUMB, AM_WALK, AM_CHORD };
const uint8_t legacy_arate[6] = { 0, 1, 3, 5, 2, 4 };
