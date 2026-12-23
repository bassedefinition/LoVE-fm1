/* SPDX-License-Identifier: GPL-3.0-only
 * Your DX7 banks (xbank.c), written from the web editor: 8, each an image in the pool (app/pool.h, slots POOL_B1 and POOL_BK..):
 *            "S3F6", version 1 (u16), 27 (u16), the slots used (u32, bit k = B(k+1)), CRC-32 of what follows,
 *            then 27 packed voices of 128 bytes (the classic DX7 VMEM layout); version 2: then the bank's name (10
 *            characters, 0-padded, then 6 zero bytes), in the CRC; version 3: 32 voices, then the name */
#pragma once
#include <stdint.h>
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
