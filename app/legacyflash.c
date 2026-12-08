/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) SLOOP 2.8's storage objects read from the flash (legacyflash.h); from SLOOP 3's sloopimport.c, written for
 * that project. An object's two copies (4 KB sectors), each a 32-byte header ("FELU", its object, its copy, a
 * sequence, the payload's length and zlib CRC, the header's CRC) and the payload at +256. */
#include "legacyflash.h"
#include "store.h"               /* crc32_ieee */
#include "arp.h"

static uint32_t rd32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }
/* SLOOP's objects: 0 its settings (0xFC000, 0xFD000), 1..4 its sections, 5 and 6 its user presets' banks (0xDC000..),
 * 7 its working project (0x9F000, 0xFE000), 8 its FM6 bank (0xE5000, 0xE6000) */
static uint32_t sector_of(int obj, int copy)
{
    uint32_t c = (uint32_t)copy * 4096u;
    return obj == 0 ? 0xFC000u + c : obj == 7 ? (copy ? 0xFE000u : 0x9F000u) : obj == 8 ? 0xE5000u + c :
           obj >= 5 ? 0xDC000u + (uint32_t)(obj - 5) * 8192u + c : 0x97000u + (uint32_t)(obj - 1) * 8192u + c;
}
uint32_t legacy_obj_at;
int legacy_obj(legacy_rd rd, int obj, uint8_t *buf, uint32_t cap)
{
    uint8_t h[2][32]; int ok[2];
    for (int c = 0; c < 2; c++)
        ok[c] = !rd(sector_of(obj, c), h[c], 32) && rd32(h[c]) == 0x554C4546u && (h[c][4] | h[c][5] << 8) == obj && (h[c][6] | h[c][7] << 8) == c &&
                rd32(h[c] + 12) <= 3840u && rd32(h[c] + 12) <= cap && rd32(h[c] + 28) == crc32_ieee(0, h[c], 28);
    for (int k = 0; k < 2; k++) {                             /* the newer valid copy first */
        int c = ok[1] && (!ok[0] || rd32(h[1] + 8) > rd32(h[0] + 8)) ? (k ? 0 : 1) : (k ? 1 : 0);
        uint32_t n = ok[c] ? rd32(h[c] + 12) : 0u;
        if (ok[c] && n && !rd(sector_of(obj, c) + 256u, buf, n) && crc32_ieee(0, buf, n) == rd32(h[c] + 16)) { legacy_obj_at = sector_of(obj, c) + 256u; return (int)n; }
    }
    return 0;
}
/* SLOOP's arpeggiator in ours: its MODE (its order) and RATE (1/4 1/8 1/16 1/32 8T 16T) */
const uint8_t legacy_amode[15] = { AM_OFF, AM_UP, AM_DN, AM_UPDN, AM_RND, AM_ORD, AM_REPEAT, AM_DNUP, AM_UP8, AM_CONV,
                                  AM_DIVG, AM_PINKY, AM_THUMB, AM_WALK, AM_CHORD };
const uint8_t legacy_arate[6] = { 0, 1, 3, 5, 2, 4 };
