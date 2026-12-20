/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) the sample pool: your samples in the flash, up to POOL_N of them, each as long as it needs (the ideas of
 * MASIF and zp12: one pool, no fixed slots). Each is a slot in SLOOP's "FSMP" layout (a header of up to 16 zones, its
 * IMA ADPCM at +512), placed in the pool's rooms; a directory says where each one is and how big its place is.
 *   the rooms: [0x98000, 0xE0000) and [0xE7000, 0xFC000), 372 KB: SLOOP 2.8's data there (its projects, its user
 *   presets) is not LoVE's; kept: 0xE0000-0xE4FFF (the update loader's), 0xE5000-0xE6FFF (SLOOP's FM6 bank, B1..B27)
 *   the directory: two copies, 0x79000 and 0x97000, one 4 KB sector each: "LVPL", the generation, the version, the
 *   slots' count, each slot's place and size (bytes, whole sectors; 0: empty), the CRC-32 of all that. The newest good
 *   copy counts; a change goes into the other one, so a cut leaves the one before.
 * Without a directory (a FM-1 from before), the pool is SLOOP's four slots, where they are (0xA0000, 0xB4000,
 * 0xC8000, 0xE7000, 80 KB): your samples stay. Portable: the firmware gives the flash, tests/pool_test.c the PC's. */
#pragma once
#include <stdint.h>

#define POOL_N 32                               /* slots: 0..23 your samples, then (LoVE) your DX7 banks 2..8, then bank 1 (app/xbank.h; 32 voices: two sectors) */
#define POOL_B1 31                              /* bank 1 once saved with 32 voices (before: 0x78000) */
#define POOL_NSMP 24
#define POOL_BK 24                              /* bank 2's slot */
#define POOL_DIR_A 0x79000u
#define POOL_DIR_B 0x97000u
#define POOL_MAGIC 0x4C50564Cu                  /* "LVPL" */
#define POOL_SECT 4096u
#define POOL_DIR_BYTES (16u + 8u * POOL_N + 4u)   /* the most: a directory without banks keeps 24 slots (an older LoVE reads it) */
#define POOL_DIR_LEN(n) (16u + 8u * (n) + 4u)
#define POOL_NROOMS 2
extern const uint32_t pool_room[POOL_NROOMS][2];  /* [from, to) */
#define POOL_TOTAL ((0xE0000u - 0x98000u) + (0xFC000u - 0xE7000u))
#define POOL_SLOT_MAX (0xE0000u - 0x98000u)     /* the largest room: the most one sample may take */

#define POOL_NOLD 4                             /* SLOOP's slots: where, how big */
#define POOL_OLD_SIZE 0x14000u
extern const uint32_t pool_old_at[POOL_NOLD];
typedef struct { uint32_t gen; uint32_t at[POOL_N], size[POOL_N]; uint8_t from; } pool_dir;   /* from: 0 A, 1 B, 2 none (SLOOP's slots) */
extern pool_dir pool;

int pool_parse(pool_dir *d, const uint8_t *b, uint32_t n);   /* a copy's bytes: 0 good */
/* both copies (0: unreadable or not one): the newest good one, else SLOOP's four slots (old_ok(k): slot k has a
 * sample there) */
void pool_pick(pool_dir *d, const uint8_t *a, const uint8_t *b, int (*old_ok)(int k));
int pool_valid(const pool_dir *d);              /* every slot in a room, on whole sectors, none over another */
uint32_t pool_write(const pool_dir *d, uint8_t *o);   /* its bytes (POOL_DIR_BYTES), generation d->gen */
uint32_t pool_next_at(const pool_dir *d);       /* where the next copy goes (the one not read) */
/* a place for slot k of `bytes` (sectors rounded up): where it is if it fits there, else the first free place that
 * does (slot k's own place counts as free); 0 if none. A DX7 bank (k >= POOL_NSMP): the highest place that fits, its
 * own counted free (written again, it moves up: the big room stays whole for your samples). */
uint32_t pool_place(const pool_dir *d, int k, uint32_t bytes);
uint32_t pool_free(const pool_dir *d);          /* bytes no slot holds */
uint32_t pool_largest(const pool_dir *d, int k);  /* the longest free run (slot k's own place counted free) */
uint32_t pool_crc(const uint8_t *b, uint32_t n);
