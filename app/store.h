/* SPDX-License-Identifier: GPL-3.0-only
 * Projects in flash (store.c), safe from a power cut (G12). 3.3.5: one project, in two banks of 13 sectors (52 KB):
 * a save goes to the bank that does not hold the latest version, its header written last, after the data is read
 * back and its CRC found right. A bank counts only with its header and its CRC right, so a cut at any byte leaves
 * the version before. The flash work is started and polled (store_step), between two audio halves: the sound never
 * waits.
 * The flash (LoVE 2026-12-23, laid out again; up to 5.80: the project from 0x7A000, the pool in two rooms around it):
 *   0x04000  the firmware, up to 0x70000 (the empty sample bank its last 256 bytes; the installer writes both). It ends on
 *            a 64 KB block: an installer that erases by such blocks takes nothing of what follows
 *   0x70000  the project, bank 1 (52 KB)
 *   0x7D000  the pool: your samples (396 KB in one piece, app/pool.h)
 *   0xE0000  nothing, 20 KB: where SLOOP 2.8 put an update for the boot code to run. Never written
 *   0xE5000  the project, bank 2 (52 KB)
 *   0xF2000  your sounds, two copies (8 KB)
 *   0xF4000  the pool's directory, two copies (8 KB)
 *   0xF6000  the pool's second room: your DX7 banks first (24 KB)
 *   0xFC000  not LoVE's (16 KB): never written */
#pragma once
#include <stdint.h>

#define STORE_APP_MAX (0x70000u - 0x4000u)       /* the firmware's room, the empty sample bank in it (LoVE 5.37 to 5.80: to 0x65000) */
#define STORE_P1 0x70000u                        /* the project's two banks */
#define STORE_P2 0xE5000u

typedef struct {
    int (*read)(uint32_t a, void *dst, uint32_t n);
    int (*erase_start)(uint32_t a);
    int (*program_start)(uint32_t a, const void *src, uint32_t n);
    int (*busy)(void);
} store_flash;

void store_init(const store_flash *f);
/* 3.3.5: ONE project ("8 loops of 8 bars on every track, each its own sound: it must fit"): two banks of 13 sectors
 * (STORE_P1, STORE_P2), each a header page then up to STORE_PMAX bytes. A save goes to the bank that does not hold the
 * newest whole copy: its sectors erased, the file given part by part (store_step returns 3: store_proj_need says from
 * where; store_proj_give hands those bytes, kept until written), read back, and only if its CRC is the one the save
 * began with (the project unchanged meanwhile, the flash right) the header page, last: a cut at any point leaves the
 * copy before. A file's size is bounded: the largest project the sequencer can hold fits (tests/store_test.c). */
#define STORE_PBANK 0xD000u
#define STORE_PMAX (STORE_PBANK - 256u)          /* 52992 bytes */
int store_proj_find(uint32_t *data_at, uint32_t *len, uint32_t *crc);   /* the newest whole copy: its data's flash address */
int store_proj_prep(void);                        /* (3.3.8) stopped and idle: the next save's bank erased, a sector a call; 1 busy */
int store_proj_ready(void);                       /* (3.3.8) that bank all erased: a save writes pages only */
int store_erasing(void);                          /* (3.3.8) a save's erase under way (the window off for milliseconds) */
int store_proj_begin(uint32_t len, uint32_t crc, int known);          /* known 0 (an upload): the CRC comes with store_proj_end */
uint32_t store_proj_need(void);                  /* the file's offset the store waits for, when store_step returned 3 */
void store_proj_give(const void *d, uint32_t n); /* those bytes (they must stay as they are until store_step returns 3 or ends) */
int store_proj_end(uint32_t crc);                /* (an upload) every byte given: its CRC; 0 = taken */
uint32_t store_proj_given(void);                 /* the bytes given so far */
int store_proj_written(void);                    /* (an upload) every byte given is in the flash: its CRC awaited */
uint32_t store_proj_target(void);                /* (an upload) the flash address its data goes to (checked there before the end) */
int store_proj_wants(void);                      /* 1: the bytes given before are written (or none): more may be given */
void store_proj_abort(void);                     /* (an upload stopped) the bank left without a header: not a copy */
int store_step(void);                            /* 1 working, 2 done, 3 data needed, -1 the flash failed, -2 not the data begun with */
/* (the web editor's sample slots) a 4 KB sector at `sector`: erased if asked, then n bytes at off programmed and read back */
int store_raw_begin(uint32_t sector, uint32_t off, const void *data, uint32_t n, int erase);                            /* 0 idle, 1 working, 2 just done, -1 failed */
uint32_t store_progress(void);                   /* 0..100 */
uint32_t crc32_ieee(uint32_t crc, const void *d, uint32_t n);
const uint32_t *crc32_table(void);
extern void (*store_yield)(void);
extern int store_no_erase;                         /* (3.4.3) set: store_proj_begin gives -3 rather than erase */                  /* (3.4.3) called every KB while a copy is checked whole (the sound served) */                 /* (3.4.3) the table, made if not yet: a byte at a time without a call */
/* the user sounds (usersnd.c): two copies of a sector, STORE_SOUNDS_AT and the next, saved as a project is (store_step) */
#define STORE_SOUNDS_AT 0xF2000u
#define STORE_SOUNDS_SLOT 0x53u
#define STORE_SOUNDS_MAX (4096u - 256u)
int store_sounds_load(void *buf, uint32_t cap);     /* its length, or -1 */
int store_sounds_begin(const void *data, uint32_t len);
