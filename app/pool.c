/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) the sample pool's directory: see pool.h. */
#include "pool.h"
#include "store.h"
#define XT __attribute__((section(".xtext.pool")))       /* (LoVE: the editor's and the start's, the window on: from the flash) */

const uint32_t pool_room[POOL_NROOMS][2] = { { 0x98000u, 0xE0000u }, { 0xE7000u, 0xFC000u } };
const uint32_t pool_old_at[POOL_NOLD] = { 0xA0000u, 0xB4000u, 0xC8000u, 0xE7000u };
pool_dir pool;

uint32_t pool_crc(const uint8_t *b, uint32_t n) { return crc32_ieee(0, b, n); }
static uint32_t r32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }
static void w32(uint8_t *b, uint32_t v) { b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); b[2] = (uint8_t)(v >> 16); b[3] = (uint8_t)(v >> 24); }
XT static int in_room(uint32_t at, uint32_t size)
{
    for (int r = 0; r < POOL_NROOMS; r++) if (at >= pool_room[r][0] && size <= pool_room[r][1] - at && at < pool_room[r][1]) return 1;
    return 0;
}
XT int pool_valid(const pool_dir *d)
{
    for (int k = 0; k < POOL_N; k++) {
        if (!d->size[k]) continue;
        if (d->at[k] % POOL_SECT || d->size[k] % POOL_SECT || !in_room(d->at[k], d->size[k])) return 0;
        for (int j = 0; j < k; j++) if (d->size[j] && d->at[j] < d->at[k] + d->size[k] && d->at[k] < d->at[j] + d->size[j]) return 0;
    }
    return 1;
}
XT int pool_parse(pool_dir *d, const uint8_t *b, uint32_t n)
{
    if (!b || n < POOL_DIR_LEN(POOL_NSMP) || r32(b) != POOL_MAGIC || (b[8] | b[9] << 8) != 1u) return -1;
    uint32_t c = (uint32_t)(b[10] | b[11] << 8), len = POOL_DIR_LEN(c);
    if ((c != POOL_NSMP && c != POOL_N && c != 31u) || n < len || r32(b + len - 4u) != pool_crc(b, len - 4u)) return -1;
    pool_dir t;
    t.gen = r32(b + 4); t.from = 2;
    for (int k = 0; k < POOL_N; k++) { t.at[k] = k < (int)c ? r32(b + 16 + 8 * k) : 0u; t.size[k] = k < (int)c ? r32(b + 20 + 8 * k) : 0u; if (!t.size[k]) t.at[k] = 0; }
    if (!pool_valid(&t)) return -1;
    *d = t;
    return 0;
}
XT void pool_pick(pool_dir *d, const uint8_t *a, const uint8_t *b, int (*old_ok)(int k))
{
    pool_dir x, y; int ga = !pool_parse(&x, a, POOL_DIR_BYTES), gb = !pool_parse(&y, b, POOL_DIR_BYTES);
    if (ga && (!gb || (int32_t)(x.gen - y.gen) >= 0)) { *d = x; d->from = 0; return; }
    if (gb) { *d = y; d->from = 1; return; }
    for (int k = 0; k < POOL_N; k++) { d->at[k] = 0; d->size[k] = 0; }   /* SLOOP's four slots, where they are */
    for (int k = 0; k < POOL_NOLD; k++) if (old_ok && old_ok(k)) { d->at[k] = pool_old_at[k]; d->size[k] = POOL_OLD_SIZE; }
    d->gen = 0; d->from = 2;
}
XT uint32_t pool_write(const pool_dir *d, uint8_t *o)
{
    int c = POOL_NSMP;                                  /* (no bank in the pool: 24 slots, as an older LoVE reads them) */
    for (int k = POOL_NSMP; k < POOL_N; k++) if (d->size[k]) c = POOL_N;
    uint32_t len = POOL_DIR_LEN((uint32_t)c);
    for (uint32_t i = 0; i < len; i++) o[i] = 0;
    w32(o, POOL_MAGIC); w32(o + 4, d->gen); o[8] = 1; o[10] = (uint8_t)c;
    for (int k = 0; k < c; k++) { w32(o + 16 + 8 * k, d->size[k] ? d->at[k] : 0u); w32(o + 20 + 8 * k, d->size[k]); }
    w32(o + len - 4u, pool_crc(o, len - 4u));
    return len;
}
uint32_t pool_next_at(const pool_dir *d) { return d->from == 0 ? POOL_DIR_B : POOL_DIR_A; }
/* the free runs, room by room, slot k's place counted free: calls f(from, to) for each; stops when it returns 1 */
XT static uint32_t runs(const pool_dir *d, int k, uint32_t need, uint32_t *largest, uint32_t *total, int high)
{
    uint32_t best = 0;                                  /* (high: the last run that fits, its top: the pool's end) */
    if (largest) *largest = 0;
    if (total) *total = 0;
    for (int r = 0; r < POOL_NROOMS; r++) {
        uint32_t at = pool_room[r][0], end = pool_room[r][1];
        while (at < end) {
            uint32_t next = end;                        /* the nearest slot at or after `at` */
            int hit = -1;
            for (int j = 0; j < POOL_N; j++) {
                if (j == k || !d->size[j] || d->at[j] + d->size[j] <= at || d->at[j] >= end) continue;
                if (d->at[j] <= at) { hit = j; break; }
                if (d->at[j] < next) next = d->at[j];
            }
            if (hit >= 0) { at = d->at[hit] + d->size[hit]; continue; }
            uint32_t len = next - at;
            if (largest && len > *largest) *largest = len;
            if (total) *total += len;
            if (need && len >= need) { if (!high) return at; best = next - need; }
            at = next;
        }
    }
    return best;
}
XT uint32_t pool_place(const pool_dir *d, int k, uint32_t bytes)
{
    uint32_t need = (bytes + POOL_SECT - 1u) / POOL_SECT * POOL_SECT;
    if (!need || need > POOL_SLOT_MAX) return 0;
    int high = k >= POOL_NSMP;                          /* (a DX7 bank: as high as it goes, its own place counted free) */
    if (!high && k >= 0 && d->size[k] >= need) return d->at[k];   /* where it is: it fits */
    return runs(d, k, need, 0, 0, high);
}
XT uint32_t pool_free(const pool_dir *d) { uint32_t t; runs(d, -1, 0, 0, &t, 0); return t; }
XT uint32_t pool_largest(const pool_dir *d, int k) { uint32_t l; runs(d, k, 0, &l, 0, 0); return l; }
