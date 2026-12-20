/* SPDX-License-Identifier: GPL-3.0-only
 * The sample pool's directory (app/pool.c): a copy comes back as written; a broken or foreign copy is refused; the
 * newest good copy counts, the next one goes to the other place; without one, SLOOP's four slots stay where they are;
 * places are found in the rooms, never over another slot nor the update loader's sectors. */
#include "../app/pool.h"
#include <stdio.h>
#include <string.h>
static int checks, fails;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int old_mask;
static int old_ok(int k) { return old_mask >> k & 1; }
static void empty(pool_dir *d) { memset(d, 0, sizeof *d); }
static int clear_of_loader(uint32_t at, uint32_t n) { return at + n <= 0xE0000u || at >= 0xE7000u; }   /* (and SLOOP's FM6 bank) */

int main(void)
{
    uint8_t a[POOL_DIR_BYTES], b[POOL_DIR_BYTES];
    pool_dir d, e;

    /* round trip */
    empty(&d); d.gen = 7; d.at[0] = 0x98000u; d.size[0] = 0x3000u; d.at[23] = 0xE7000u; d.size[23] = 0x15000u;
    CHECK(pool_valid(&d), "a good directory");
    CHECK(pool_write(&d, a) == POOL_DIR_LEN(POOL_NSMP), "size: no bank, 24 slots (an older LoVE reads it)");
    CHECK(!pool_parse(&e, a, POOL_DIR_BYTES), "parses");
    CHECK(e.gen == 7 && e.at[0] == 0x98000u && e.size[0] == 0x3000u && e.at[23] == 0xE7000u && e.size[23] == 0x15000u && !e.size[5], "same");

    /* (LoVE) a DX7 bank in the pool: every slot written, read back */
    { pool_dir w = d; w.at[POOL_BK + 2] = 0x9B000u; w.size[POOL_BK + 2] = 0x1000u;
      CHECK(pool_valid(&w) && pool_write(&w, b) == POOL_DIR_BYTES, "with a bank: all slots");
      CHECK(!pool_parse(&e, b, POOL_DIR_BYTES) && e.at[POOL_BK + 2] == 0x9B000u && e.size[POOL_BK + 2] == 0x1000u && e.size[0] == 0x3000u, "the bank read back");
      CHECK(pool_place(&w, POOL_BK + 3, 0x2000u) == 0xDE000u, "the next bank: at the top, the room left whole: %x", pool_place(&w, POOL_BK + 3, 0x2000u));
      CHECK(pool_place(&w, POOL_BK + 2, 0x1000u) == 0xDF000u, "a bank low in the room, written again: moves up");
      w.size[23] = 0; CHECK(pool_place(&w, POOL_BK + 3, 0x2000u) == 0xFA000u, "the next bank: the pool's very end"); }

    /* refused: a flipped bit, erased flash, a short buffer, a bad place */
    memcpy(b, a, sizeof a); b[20] ^= 1; CHECK(pool_parse(&e, b, POOL_DIR_BYTES), "bad CRC");
    memset(b, 0xFF, sizeof b); CHECK(pool_parse(&e, b, POOL_DIR_BYTES), "erased");
    CHECK(pool_parse(&e, a, POOL_DIR_LEN(POOL_NSMP) - 1), "short");
    CHECK(pool_parse(&e, 0, POOL_DIR_BYTES), "none");
    pool_dir bad = d; bad.at[1] = 0xDF000u; bad.size[1] = 0x2000u;    /* into the loader's sectors */
    CHECK(!pool_valid(&bad), "over the room's end");
    bad = d; bad.at[1] = 0xE5000u; bad.size[1] = 0x1000u;    /* SLOOP's FM6 bank */
    CHECK(!pool_valid(&bad), "over the room's end");
    bad = d; bad.at[1] = 0x99000u; bad.size[1] = 0x1000u;             /* inside slot 0 */
    CHECK(!pool_valid(&bad), "overlap");
    bad = d; bad.at[1] = 0xA0800u; bad.size[1] = 0x1000u; CHECK(!pool_valid(&bad), "off sector");
    bad = d; bad.at[1] = 0x90000u; bad.size[1] = 0x1000u; CHECK(!pool_valid(&bad), "below the pool");
    bad = d; bad.at[1] = 0xFB000u; bad.size[1] = 0x2000u; CHECK(!pool_valid(&bad), "over the settings");
    bad = d; bad.at[1] = 0xFFFFF000u; bad.size[1] = 0x2000u; CHECK(!pool_valid(&bad), "wraps");
    pool_write(&bad, b); CHECK(pool_parse(&e, b, POOL_DIR_BYTES), "a bad place is refused even with a good CRC");

    /* the newest good copy; the next write goes to the other place, generation wrap included */
    pool_dir n = d; n.gen = 8; n.size[0] = 0x4000u; pool_write(&n, b);
    pool_pick(&e, a, b, 0); CHECK(e.from == 1 && e.gen == 8 && e.size[0] == 0x4000u, "B newer");
    CHECK(pool_next_at(&e) == POOL_DIR_A, "next goes to A");
    pool_pick(&e, b, a, 0); CHECK(e.from == 0 && e.gen == 8, "A newer");
    CHECK(pool_next_at(&e) == POOL_DIR_B, "next goes to B");
    b[30] ^= 0x40; pool_pick(&e, a, b, 0); CHECK(e.from == 0 && e.gen == 7, "B broken: A");
    n.gen = 0; pool_write(&n, b); d.gen = 0xFFFFFFFFu; pool_write(&d, a);
    pool_pick(&e, a, b, 0); CHECK(e.from == 1 && e.gen == 0, "wrap: 0 is after 0xFFFFFFFF");

    /* no directory: SLOOP's four slots, only those holding a sample */
    old_mask = 0xB; pool_pick(&e, 0, 0, old_ok);
    CHECK(e.from == 2 && e.at[0] == 0xA0000u && e.at[1] == 0xB4000u && !e.size[2] && e.at[3] == 0xE7000u && e.size[3] == 0x14000u, "old slots");
    CHECK(pool_valid(&e), "the old slots are a good pool");
    CHECK(pool_next_at(&e) == POOL_DIR_A, "first write to A");
    CHECK(pool_free(&e) == POOL_TOTAL - 3 * 0x14000u, "free %u", pool_free(&e));

    /* places */
    empty(&d);
    CHECK(pool_free(&d) == POOL_TOTAL, "all free");
    CHECK(pool_largest(&d, -1) == POOL_SLOT_MAX, "largest");
    CHECK(pool_place(&d, 0, 1) == 0x98000u, "first place");
    CHECK(!pool_place(&d, 0, 0), "nothing");
    CHECK(!pool_place(&d, 0, POOL_SLOT_MAX + 1), "too big");
    CHECK(pool_place(&d, 0, POOL_SLOT_MAX) == 0x98000u, "the whole room");
    d.at[0] = 0x98000u; d.size[0] = 0x2000u;
    CHECK(pool_place(&d, 0, 0x1800u) == 0x98000u, "fits where it is");
    CHECK(pool_place(&d, 1, 0x1800u) == 0x9A000u, "after slot 0");
    CHECK(pool_place(&d, 0, 0x5000u) == 0x98000u, "grows over its own place");
    d.at[1] = 0x9A000u; d.size[1] = 0x1000u;
    CHECK(pool_place(&d, 0, 0x5000u) == 0x9B000u, "can't grow: moves on");
    CHECK(pool_place(&d, 2, 0x47000u) == 0, "no run that long: %x", pool_place(&d, 2, 0x47000u));
    CHECK(pool_place(&d, 2, 0x17000u) == 0x9B000u, "first fit");
    d.at[2] = 0x9B000u; d.size[2] = 0x45000u;   /* room 1 full */
    CHECK(pool_place(&d, 3, 0x1000u) == 0xE7000u, "room 2");
    CHECK(pool_largest(&d, -1) == 0x15000u, "largest %x", pool_largest(&d, -1));
    CHECK(pool_largest(&d, 2) == 0x45000u, "largest with slot 2 freed %x", pool_largest(&d, 2));
    CHECK(pool_free(&d) == 0x15000u, "free %x", pool_free(&d));

    /* fill with random sizes, free some, refill: never invalid, never into the loader */
    uint32_t s = 1;
    empty(&d);
    for (int round = 0; round < 2000; round++) {
        s = s * 1103515245u + 12345u;
        int k = (int)(s >> 8) % POOL_N;
        uint32_t want = 1 + (s >> 12) % 0x30000u;
        if ((s >> 4) & 1) { d.size[k] = 0; d.at[k] = 0; continue; }
        uint32_t at = pool_place(&d, k, want);
        if (!at) { CHECK(pool_largest(&d, k) < want, "refused with room"); continue; }
        uint32_t need = (want + POOL_SECT - 1u) / POOL_SECT * POOL_SECT;
        CHECK(clear_of_loader(at, need), "loader");
        d.at[k] = at; d.size[k] = need;
        if (!pool_valid(&d)) { CHECK(0, "invalid after round %d", round); break; }
    }

    printf("pool: %d checks, %d failures\n", checks, fails);
    return fails != 0;
}
