/* SPDX-License-Identifier: GPL-3.0-only
 * FM6's patches (fm6.c): the classic six-operator voice, its 155 values as named fields (OP1 first). */
#pragma once
#include <stdint.h>
typedef struct {
    uint8_t r[4], l[4];                     /* the envelope: four rates, four levels (0..99) */
    uint8_t ol, fc, ff, det, mode, kvs, ams, rs;   /* output level, coarse, fine, detune (0..14, 7 none), fixed, velocity,
                                                    * amplitude modulation, rate scaling */
    uint8_t bp, ld, rd, lc, rc;             /* keyboard level scaling: break point, depths, curves */
} fm6_op;
typedef struct {
    const char *name;
    fm6_op op[6];
    uint8_t alg, fb, oks;                   /* algorithm 1..32, feedback 0..7, oscillator key sync */
    uint8_t pr[4], pl[4];                   /* the pitch envelope */
    uint8_t lfs, lfd, lpmd, lamd, lks, lfw, lpms;   /* the LFO: speed, delay, depths, key sync, wave, pitch sensitivity */
    uint8_t trnsp;                          /* transpose, 24 = none */
} fm6_patch;
#define FM6_NFACTORY 8
#define FM6_NBANK 27                        /* B1..B27: SLOOP's FM6 bank (its object 8), read in place */
#define FM6_NPADS 128                       /* (LoVE) then the 128 DX7 voices (app/love_pads.c: 96 pads, 32 keys), PTCH 35..162 */
#define FM6_NPTCH (FM6_NFACTORY + FM6_NBANK + FM6_NPADS)
/* (LoVE, Loup 2026-12-24) HALO's ADSR (SP_X0 X1 X2, SP_REL): real times over the sound's own envelopes (fm6.c lay_adsr).
 * k: 0 ATK, 1 DEC, 2 SUS, 3 REL; a value 1..127 is a place on its scale, 0 the sound's own */
int fm6_adsr_v(const float *p, int k);
/* the screen's: track t's envelope with its values at x (0: the sound's own), worked out again only if something changed
 * (0: the track has not sounded yet). own, at: the sound's places on the knobs, the values'; all: the sound's own times (log2
 * of blocks; SUS 0..1); y: the curve, 112 columns 0..92 high, y0 the sound's own; part, part0: where D, S, R begin on each; moved: not its own */
#define FM6_PIC 112
typedef struct { uint16_t made, snd; uint8_t t, x[4], own[4], at[4], moved, part[3], part0[3], y[FM6_PIC], y0[FM6_PIC]; float all[4]; } fm6_pic;
int fm6_adsr_pic(int t, const uint8_t x[4], fm6_pic *o);
float fm6_adsr_at(const fm6_pic *o, int k, int x);         /* value k at place x (0: the sound's own): ms, SUS in % */
extern const fm6_patch fm6_init_voice, fm6_factory[FM6_NFACTORY];
/* a bank voice for track t (the main loop: fm6_user_set; the sound: from its next block). PTCH 8.. plays it once
 * fm6_user_id[t] says it holds that slot, else the init voice */
extern fm6_patch fm6_user[];
extern volatile int16_t fm6_user_id[];
void fm6_user_set(int t, int ptch, const uint8_t *vmem);   /* a packed voice (128 bytes, the classic VMEM) */
