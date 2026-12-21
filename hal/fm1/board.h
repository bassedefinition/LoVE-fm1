/* SPDX-License-Identifier: GPL-3.0-only
 * The FM-1 board, first part (board.c): time, the panel. */
#pragma once
#include <stdint.h>

void time_init(uint32_t lsb_mhz);
uint32_t time_ticks(void);               /* the LSB clock (60 MHz from the bootloader) */
uint32_t time_mhz(void);
void time_wait_us(uint32_t us);

void lcd_init(void);
void lcd_fill(int x, int y, int w, int h, uint16_t rgb565);
void lcd_tile_start(int x, int y, int w, int h, const void *px);   /* w x h pixels (bytes ready for the panel) by
                                                                     * DMA, at most 32 KB; returns at once */
int lcd_tile_busy(void);                 /* 1 while a tile is being sent (then: nothing else on the panel) */
#ifndef RGB
#define RGB(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))
#endif
