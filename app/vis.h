/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's heart (vis.c): the start's animation (drawn a tile at a time like every screen) and the heart for the pages.
 * Written for this project; portable (the PC draws the same screens). */
#pragma once
#include <stdint.h>

void vis_splash(uint32_t ms, const char *ver, const uint16_t *col);   /* the start: the heart drawn in, at ms (col: the tracks') */
void vis_splash_draw(void);
void vis_pxheart(int cx, int y0, int p, uint16_t c, uint16_t bg, unsigned lvl, int sweep, unsigned in);   /* the pixel heart, 13 x 12 blocks of p px (pages and start) */
void vis_sparks(int cx, int cy, int d, int q, uint16_t c);
#define VIS_SPLASH_MS 2600u
