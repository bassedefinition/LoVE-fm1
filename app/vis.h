/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's heart (vis.c): the start's animation (drawn a tile at a time like every screen) and the heart for the pages.
 * Written for this project; portable (the PC draws the same screens). */
#pragma once
#include <stdint.h>

void vis_splash(uint32_t ms, const char *ver, const uint16_t *col);   /* the start: the heart drawn in, at ms (col: the tracks') */
void vis_splash_draw(void);
/* the heart in volume, 26 x 24 cells of p/16 px (p: a block of the old 13 x 12 in quarter px) centred on cx, cy (pages and start): turned (yaw in 96ths of a turn), a light
 * at column sweep, in of 32 blocks shown, its glow (0..32) and its ring of sparks (phase in 96ths, 0..32) */
void vis_heart3d(int cx, int cy, int p, uint16_t c, uint16_t bg, unsigned lvl, int yaw, int sweep, unsigned in, unsigned glow, int ph, unsigned sp);
#define VIS_SPLASH_MS 2600u
