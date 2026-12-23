/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup 2026-12-23) PULSE's hats and cymbals, LoVE's own (cymbal.c): the WAVE values past the LXR's, on the HAT,
 * OPEN HAT and CYMBAL models. METAL: the analogue machines' six squares; BRONZE (CRASH and RIDE on a CYMBAL): a cast
 * cymbal, a thousand modes ringing at once. Each through six bands, every band with its own decay */
#pragma once
#include <stdint.h>
enum { CYM_W_METAL = 6, CYM_W_BRONZE, CYM_W_RIDE };      /* WAVE (BRONZE on a CYMBAL: CRASH) */
int cym_wave_max(int model);                             /* WAVE's last value on a model */
/* a hit: its instrument (-1: none free), rows as the LXR's (love_lxr.h), semis: its tune, dec: DECAY 0..112, vel 0..1.25;
 * *gen tells the hit from the next one the same instrument takes */
int cym_start(int model, const uint8_t *rows, int lane, float semis, int dec, float vel, uint32_t *gen);
int cym_render(int slot, uint32_t gen, float *out);      /* a block; 0: it is over (or another hit took it) */
