/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup 2026-12-26: "pousser l'arpégiateur des blanches sur OMNI au max") HARP, the arpeggiator of OMNI's white keys
 * (harp.c). It runs on the strings of the chord, by their number, not on notes: a new chord and the run goes on over it.
 * One key held: SIZE strings from it up; several: those strings, again an octave up until SIZE. The firmware keeps the keys
 * and the clock; portable, no state (tests/arp_test.c). Its settings are OMNI's bytes (harmony.h, OMV_H*) */
#pragma once
#include <stdint.h>
#include "arp.h"
/* MODE: the arpeggiator's own (arp.h), then: converge and diverge in one go, thirds, threes climbing, a broken chord, every
 * string once in a new order each time */
enum { HM_CD = AM_N, HM_THIRDS, HM_STAIRS, HM_BROKEN, HM_SHUF, HM_N };
#define HR_N 9                                    /* RATE */
#define HY_N 12                                   /* RHYTHM */
#define HV_N 6                                    /* MOVE: the strings the run moves by each time round, four times, then home */
enum { HD_OFF, HD_HARM, HD_OCT, HD_BOTH, HD_N };  /* DOUBLE: with each string, the second above it, its octave, both */
#define HARP_KEYS 12                              /* the keys it holds, the strings of a run at most */
extern const char *const HARP_RATE[HR_N], *const HARP_RHYTHM[HY_N], *const HARP_MOVE[HV_N], *const HARP_DOUBLE[HD_N];
extern const uint16_t HARP_TICKS[HR_N];
const char *harp_mode(int m);
typedef struct { uint8_t n, vel, twice, go; int8_t s[4]; } harp_hit;   /* n strings (0: a rest), vel 0..100 of the key's; twice: again half a step later; go: the run goes on */
/* what the place pos of the grid plays, the run at its note step. held: the strings, as pressed; seed: this run's; walk: WALK's place, moved */
void harp_pick(const uint8_t *om, const int8_t *held, int n, uint32_t pos, uint32_t step, uint32_t seed, int *walk, harp_hit *h);
