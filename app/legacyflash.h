/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) What is left of SLOOP 3's SLOOP 2.8 import (legacyflash.c): reading one of SLOOP 2.8's storage objects
 * from the flash, for its FM6 bank (object 8: B1..B27, your FM6 / DX7 voices), and SLOOP's arpeggiator numbers that
 * the presets and your sounds keep. SLOOP 2.8's projects, sounds, kits, MIDI and settings are no longer imported. */
#pragma once
#include <stdint.h>

typedef int (*legacy_rd)(uint32_t addr, void *dst, uint32_t n);   /* 0 = read */
/* the payload of one of SLOOP's objects (8: its FM6 bank) into buf (cap bytes): its length, 0 if none whole (its
 * header's and its payload's CRCs) */
int legacy_obj(legacy_rd rd, int obj, uint8_t *buf, uint32_t cap);
extern uint32_t legacy_obj_at;                       /* (the payload's flash address, after a legacy_obj found it) */
extern const uint8_t legacy_amode[15], legacy_arate[6];   /* SLOOP's arpeggiator's MODE and RATE in ours (arp.h) */
