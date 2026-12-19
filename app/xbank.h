/* SPDX-License-Identifier: GPL-3.0-only
 * Your FM6 bank, SLOOP 3's own copy (xbank.c), written from the web editor. SLOOP 2.8's is never written: until you
 * save yours, SLOOP 3 plays SLOOP 2.8's (read in place), else its defaults.
 * In the flash, after the application area (one sector each; an install never reaches them, fw/build.sh checks it):
 *   0x78000  FM6: "S3F6", version 1 (u16), 27 (u16), the slots used (u32, bit k = B(k+1)), CRC-32 of what follows,
 *            then 27 packed voices of 128 bytes (the classic DX7 VMEM layout, as SLOOP's bank); (LoVE) version 2: then
 *            the bank's name (10 characters, 0-padded, then 6 zero bytes), in the CRC. LoVE's banks 2..8: the same image,
 *            each in a sector of the sample pool (app/pool.h, slots POOL_BK..)
 *   0x79000  (SLOOP 3's SYN kits: "S3SY"; LoVE has no synthesised kits, xb_check(.., 0, ..) only knows their size) */
#pragma once
#include <stdint.h>
#define XB_FM6_AT 0x78000u
#define XB_SYN_AT 0x79000u
#define XB_NFM6 27u
#define XB_FM6_LEN (16u + XB_NFM6 * 128u)
#define XB_FM6_LEN2 (XB_FM6_LEN + 16u)                  /* version 2: with the bank's name */
#define XB_NFM6_3 32u                                   /* (LoVE, Loup) version 3: 32 voices, a whole DX7 bank, then the name: two sectors */
#define XB_FM6_LEN3 (16u + XB_NFM6_3 * 128u + 16u)
#define XB_SYN_LEN (16u + 4u * (4u + 16u * 22u))
void xb_head(uint8_t *img, int fm6, uint32_t used, uint32_t len);        /* the header of an image whose body is there */
int xb_check(const uint8_t *img, uint32_t len, int fm6, uint32_t *used); /* 0: the image is whole (FM6: len XB_FM6_LEN, version 1, or XB_FM6_LEN2, version 2) */
uint32_t xb_len(const uint8_t *head);                                    /* an FM6 image's length by its header's version (0: not one) */
uint32_t xb_nv(uint32_t len);                                            /* its voices (27 or 32) */
