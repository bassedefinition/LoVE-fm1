/* SPDX-License-Identifier: GPL-3.0-only
 * Your FM6 bank as bytes (xbank.h). Written for this project. */
#include "xbank.h"
#include "store.h"

static void w16(uint8_t *b, uint32_t v) { b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); }
static void w32(uint8_t *b, uint32_t v) { w16(b, v); w16(b + 2, v >> 16); }
static uint32_t r32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }
void xb_head(uint8_t *img, int fm6, uint32_t used, uint32_t len)
{
    img[0] = 'S'; img[1] = '3'; img[2] = fm6 ? 'F' : 'S'; img[3] = fm6 ? '6' : 'Y';
    w16(img + 4, fm6 && len == XB_FM6_LEN3 ? 3u : fm6 && len == XB_FM6_LEN2 ? 2u : 1u); w16(img + 6, fm6 ? xb_nv(len) : 4u); w32(img + 8, fm6 ? used : 0u);
    w32(img + 12, crc32_ieee(0, img + 16, len - 16));
}
int xb_check(const uint8_t *img, uint32_t len, int fm6, uint32_t *used)
{
    uint32_t ver = fm6 && len == XB_FM6_LEN3 ? 3u : fm6 && len == XB_FM6_LEN2 ? 2u : 1u;
    if (len != (fm6 ? (ver == 3u ? XB_FM6_LEN3 : ver == 2u ? XB_FM6_LEN2 : XB_FM6_LEN) : XB_SYN_LEN)) return -1;
    if (img[0] != 'S' || img[1] != '3' || img[2] != (fm6 ? 'F' : 'S') || img[3] != (fm6 ? '6' : 'Y')) return -1;
    if ((uint32_t)(img[4] | img[5] << 8) != ver || (uint32_t)(img[6] | img[7] << 8) != (fm6 ? xb_nv(len) : 4u)) return -1;
    if (crc32_ieee(0, img + 16, len - 16) != r32(img + 12)) return -1;
    if (used) *used = fm6 ? (xb_nv(len) == 32u ? r32(img + 8) : r32(img + 8) & ((1u << XB_NFM6) - 1u)) : 0u;
    return 0;
}
uint32_t xb_len(const uint8_t *h)
{
    if (h[0] != 'S' || h[1] != '3' || h[2] != 'F' || h[3] != '6') return 0;
    int v = h[4] | h[5] << 8;
    return v == 1 ? XB_FM6_LEN : v == 2 ? XB_FM6_LEN2 : v == 3 ? XB_FM6_LEN3 : 0u;
}
uint32_t xb_nv(uint32_t len) { return len == XB_FM6_LEN3 ? XB_NFM6_3 : XB_NFM6; }
