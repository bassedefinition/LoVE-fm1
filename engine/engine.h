/* SPDX-License-Identifier: GPL-3.0-only
 * The sound: voices, their owners, the engines' interface, the tracks and the mix. Float, block by block. */
#pragma once
#include "../core/gb.h"
#include "drum.h"

#ifndef GB_NVOICE
#define GB_NVOICE 32                /* voices that can sound (phase 0 measures what the FM-1 holds) */
#endif
#define GB_NTAIL 8                  /* extra slots where a stolen voice fades out (G2) */
#define GB_NTRACK 8
#define GB_VIS_RING 512
#define GB_KILL_FRAMES 96           /* a stolen or retriggered voice fades out over ~2.2 ms */
#define GB_KILL_SOFT 2048           /* (LoVE) HALO's and DUST's, when a new note takes its place: ~46 ms, a pad's tail is not chopped */
#define GB_SOFT_TAILS 4             /* (LoVE) as many slow fades at once: a voice in one costs as much as a note */
#define GB_KILL_MID 256             /* (LoVE) the voices past those, and the load guard's: ~6 ms, a half of the output */

/* ---- who owns a sounding note (G5): only the owner ends it */
enum { OWN_NONE, OWN_KEY, OWN_SEQ, OWN_MIDI, OWN_ARP, OWN_HOLD, OWN_PREVIEW };
typedef uint16_t gb_owner;          /* kind << 8 | sub (the MIDI channel, the sequencer's track, ...) */
#define GB_OWNER(kind, sub) ((gb_owner)(((kind) << 8) | ((sub) & 0xFF)))
#define GB_OWN_LOW GB_OWNER(OWN_KEY, 1)                 /* (LoVE) HALO's split keyboards: the chord, the left hand: its voices are the last taken */
#define GB_FM6_POLY 12                                  /* (LoVE, Loup: "rajouter des voies de polyphonie") HALO's notes at once: OMNI's chord (4) and 8 more */

/* ---- a smoothed parameter (G3): moves to its target with a time constant, linearly inside each block */
typedef struct { float cur, tgt, k; } gb_smooth;
GB_INLINE void sm_init(gb_smooth *s, float v, float ms)
{
    s->cur = s->tgt = v;
    float blocks = ms * 0.001f * GB_SR / (float)GB_BLOCK;     /* the time constant in blocks */
    s->k = blocks <= 1.0f ? 1.0f : 1.0f / blocks;
}
GB_INLINE void sm_set(gb_smooth *s, float v) { s->tgt = v; }
GB_INLINE void sm_jump(gb_smooth *s, float v) { s->tgt = s->cur = v; }
/* this block's per-frame step; the value at frame i is cur + step * (i + 1); sm_end moves cur to the block's end */
GB_INLINE float sm_step(const gb_smooth *s)
{
    float d = s->tgt - s->cur, next = gb_absf(d) < 1e-7f ? s->tgt : s->cur + d * s->k;
    return (next - s->cur) * (1.0f / (float)GB_BLOCK);
}
GB_INLINE void sm_end(gb_smooth *s, float step) { s->cur += step * (float)GB_BLOCK; if (gb_absf(s->tgt - s->cur) < 1e-7f) s->cur = s->tgt; }

/* (LoVE) core/gb.h's gb_exp2f, gb_db, gb_sin_turn as one copy each, called (common.c): for what is worked out once a block, small */
float gb_exp2(float x); float gb_dbx(float db); float gb_sin1(float t);
/* ---- the sound of a track: SLOOP's sound model (docs/origin/SPEC-SON.md). Its values are SLOOP's track parameters
 * that make the sound, each kept normalised 0..1 over its range (gb_sp[], or the engine's own ed[] for E0..E7):
 * a value of SLOOP comes back exactly (gb_pv). Its presets, projects and user sounds load as they are. */
enum {
    SP_E0, SP_E1, SP_E2, SP_E3, SP_E4, SP_E5, SP_E6, SP_E7,       /* the engine's eight (gb_engine.ed) */
    SP_ATK, SP_DEC, SP_SUS, SP_REL,                               /* 0..127: T(v) ms, SUS v/128 */
    SP_EFLT, SP_EPIT, SP_ESHP, SP_TRIM,                           /* ENV > FILTER, PITCH, SHAPE (-64..63); TRIM 1/2 dB */
    SP_LRATE, SP_LWAVE, SP_LPHASE, SP_LFADE, SP_LPIT, SP_LFLT, SP_LSHP, SP_LAMP,   /* the track's LFO */
    SP_LSYNC, SP_LTRIG, SP_LPOL, SP_ESYNC,
    SP_VOICE, SP_GLIDE, SP_GLMODE, SP_PRIO, SP_ALLOC, SP_DETUNE,  /* POLY MONO LEGATO UNISON; GLIDE RATE / TIME */
    SP_FTYPE, SP_DIST,                                            /* ANALOG's filter LP BP HP; the track's DIST */
    SP_ITYPE, SP_IA, SP_IB, SP_IC, SP_IMIX,                       /* the track's INSERT */
    SP_SLCR, SP_SLPAT, SP_SLRATE, SP_SLDEPTH,                     /* the track's SLICER */
    SP_X0, SP_X1, SP_X2,                                          /* (LoVE, project 25) an engine's own extras (0..127, 0; 0 in
                                                                   * every older file): ACID's SUB TRACK MUFFLER */
    SP_N
};
/* (LoVE, project 25) ACID's Devilfish extras: 3 slots of their own, and 5 the 303 left unused (it has no ADSR, no
 * LFO > AMP, no ENV SYNC: those knobs were hidden on it). Each at its ACID value (gb_acid_def) plays Open303 as before;
 * an older project's, a user sound's from before, are set to it on load (gb_acid_old). All 0..127 but WIDE (0..1). */
#define SP_A_SUB     SP_X0          /* a square an octave down, into the filter (0 = none) */
#define SP_A_TRACK   SP_X1          /* the cutoff follows the note, 0 .. 100 % around C3 */
#define SP_A_MUFFLE  SP_X2          /* MUFFLER: the VCA's soft clip */
/* (LoVE) HALO's ADSR: SP_X0 ATTACK, SP_X1 DECAY, SP_X2 SUSTAIN, SP_REL RELEASE: 1..127 real times, 0 (REL: 60) the sound's own (fm6.h) */
#define SP_H_OFF     SP_ALLOC       /* (LoVE, Loup 2026-12-25) HALO's ADSR switched off: 1 = the sound's own envelopes, the four values kept */
#define SP_A_SOFT    SP_ATK         /* SOFT ATK: the notes not accented rise in 0.3 .. 30 ms (0 = the 303's click) */
#define SP_A_ACCDEC  SP_DEC         /* ACC DEC: the accented notes' decay, 30 .. 3000 ms (7 = 194 ms, the 303's) */
#define SP_A_PW      SP_SUS         /* PW: the square's width (64 = the 303's) */
#define SP_A_FM      SP_LAMP        /* FM: the oscillator into the cutoff */
#define SP_A_SAT     SP_REL         /* (LoVE, project 35) SAT: the filter's squeeze (DIODE, ANALOG), 127 = full, 0 = clean */
#define SP_A_WIDE    SP_ESYNC       /* DEC WIDE: DEC's range 30 ms .. 3 s (Devilfish) instead of 200 ms .. 2 s */
#define SP_A_DIST    SP_GLMODE      /* (LoVE, Loup 2026-12-23) DIST: DRIVE's pedal, 0 OD, 1 DS, 2 TURBO, 3 METAL (0 in every older file: a 303 has no GLIDE) */
int gb_acid_def(int k);             /* an ACID extra's value as before (-1: k is none) */
#define GB_NPARAM 48                /* SP_N and room */
_Static_assert(SP_N <= GB_NPARAM, "the sound's parameters fit");
typedef struct { int16_t min, max, def; } gb_pd;   /* a parameter's range and default, in SLOOP's units */
extern const gb_pd gb_sp[SP_N];                    /* (sound.c; E0..E7 there: 0..127, the engine's ed[] are used) */
const gb_pd *gb_pd_of(int engine, int k);   /* a value's range on that engine */
enum { VM_POLY, VM_MONO, VM_LEGATO, VM_UNISON };
enum { PR_LAST, PR_LOW, PR_HIGH };
/* a value in its units, and back */
GB_INLINE int gb_iv(float x, int lo, int hi) { int v = lo + (int)(x * (float)(hi - lo) + 0.5f); return v < lo ? lo : v > hi ? hi : v; }
GB_INLINE float gb_nv(int v, int lo, int hi) { return hi > lo ? (float)(v - lo) / (float)(hi - lo) : 0.0f; }
#define gb_pv(q, k) gb_iv((q)[k], gb_sp[k].min, gb_sp[k].max)
GB_INLINE int gb_vmode(const float *p) { return gb_pv(p, SP_VOICE); }
GB_INLINE int gb_prio(const float *p) { return gb_pv(p, SP_PRIO); }
/* the curves (SPEC-SON): a value 0..127 to its unit */
GB_INLINE float gb_time_ms(float v) { return gb_exp2f(v * (13.287712f / 127.0f)); }        /* 10000^(v/127) */
GB_INLINE float gb_lfo_hz(float v) { return 0.05f * gb_exp2f(v * (9.6438562f / 127.0f)); } /* 0.05 x 800^(v/127) */
GB_INLINE float gb_cut_hz(float v) { return 30.0f * gb_exp2f(v * (9.0588936f / 127.0f)); } /* 30 x 533^(v/127) */
/* (LoVE, project 24) a drum sound's PAN, CHOKE group and VELO, on any kit (dy: -64 .. 63, CHOKE 0..3) */
enum { GB_DY_PAN, GB_DY_CHOKE, GB_DY_VELO, GB_DY_N };
#define GB_DY_NCHOKE 4                  /* CHOKE: 0 the kit's (a closed hat ends the open one), 1..3 groups A B C */
#define GB_DY_MIN (-64)
#define GB_DY_MAX 63
/* (LoVE, project 24) PULSE, the one LXR kit: each sound's own MODEL (dv[0], LLXR_M_*) and its values (dv[1 + row],
 * the rows of engine/lxr/love_lxr.h: PITCH WAVE RATIO TONE RESO TYPE DRIVE PUNCH SWEEP SNAP CLICK ATTACK CURVE GRIT
 * LOFI BEND DECAY), absolute (drum_dv_default: the init kit's sound that key played) */
#define GB_DV_N 18
typedef struct {
    uint8_t engine;                 /* index in gb_engines[] */
    uint8_t poly;                   /* the most voices this track takes (POLY) */
    uint8_t unison;                 /* (kept for the projects' bytes; UNISON is a voice mode) */
    uint8_t protect;                /* stolen last (a kick, a bass) (G4) */
    float gain;                     /* the sound's own level (its preset's: all presets as loud) */
    int8_t dtune[16], ddec[16];     /* DRUM: each sound's tune (semitones, -8 .. +7) and decay (-4 .. +3 steps): GB_DDEC,
                                     * and (3.4.2, issue #25) its level in the bits above (gb_dlev, dB) */
    uint16_t dmute;                 /* DRUM: the sounds the sequencer does not play (bit = sound) */
    float p[GB_NPARAM];             /* the sound's parameters, 0..1 (SP_*) */
    int8_t dy[16][GB_DY_N];         /* (LoVE) DRUM: each sound's PAN CHOKE VELO (GB_DY_*; project 23, 24) */
    uint8_t dv[16][GB_DV_N];        /* (LoVE) DRUM, PULSE: each sound's MODEL and values (project 24) */
} gb_patch;
#define GB_DDK_MIN (-32)
#define GB_DDK_MAX 31
/* (3.4.2, issue #25) a drum sound's decay and level, in its ddec byte: the decay in the low 3 bits (-4 .. +3, as
 * before: a project from before reads the same), the level (dB, GB_DLEV_MIN .. GB_DLEV_MAX) above, 0 in an old byte */
#define GB_DDEC(b) ((int)(int8_t)((uint8_t)((uint8_t)(b) << 5)) >> 5)
#define GB_DLEV_MIN (-12)
#define GB_DLEV_MAX 6
static inline int gb_dlev(int8_t b) { int x = ((uint8_t)b >> 3) ^ (GB_DDEC(b) < 0 ? 31 : 0); return x & 16 ? x - 32 : x; }
static inline int8_t gb_dpack(int dec, int lev)
{
    dec = dec < -4 ? -4 : dec > 3 ? 3 : dec; lev = lev < GB_DLEV_MIN ? GB_DLEV_MIN : lev > GB_DLEV_MAX ? GB_DLEV_MAX : lev;
    return (int8_t)(uint8_t)((dec & 7) | (((lev ^ (dec < 0 ? -1 : 0)) & 31) << 3));
}
GB_INLINE int gb_ev(const gb_patch *p, int k);     /* an engine value E0..E7 in its units (after gb_engines) */
void gb_patch_default(gb_patch *p, int engine);    /* every value its default (the engine's for E0..E7) */
void gb_patch_set(gb_patch *p, int k, int v);      /* a value in its units */

/* ---- a voice */
enum { V_FREE, V_ON, V_REL, V_KILL };
enum { EG_IDLE, EG_ATT, EG_DEC, EG_REL };
typedef struct gb_voice {
    uint8_t state, track, note, uni;    /* uni: index inside a unison stack */
    uint8_t eng;                        /* the engine that started it (its state is that engine's, whatever comes) */
    uint8_t eg;                         /* the amplitude envelope's stage (EG_*) */
    uint8_t others;                     /* at its start: another voice of the track was held (WHEEL's single trigger) */
    uint8_t flat;                       /* the engine's own volume this block (LOFI STEP): the ADSR only gates it,
                                         * held at full, its release ending the voice at 1 % */
    gb_owner owner;
    uint32_t age;                       /* the order of starts: older = smaller */
    float vel, pan_l, pan_r, level;     /* level: the last block's loudness estimate (for stealing) */
    float env;                          /* the amplitude envelope, 0..1 */
    float penv;                         /* the pitch envelope (ENV > PIT): 1 at the note's start, falling (~40 ms) */
    float pitch, pitch_tgt, gstep;      /* semitones; the glide: gstep a block (0: there at once) */
    float fine;                         /* UNISON: this voice's detune, semitones */
    int16_t kill, kfade;                /* frames left in the KILL fade; its whole length */
    uint32_t seed;
    union {                             /* the engine's own state (LoVE: SLOOP 3's cut engines gone; FM6 and ACID use raw) */
        struct { uint8_t smp, eng; uint32_t gen; float gain; } dlxr;   /* (LoVE) DRUM, an LXR kit's sound (smp 3, drum.c) */
        struct { uint32_t pos; float frac, s0, s1, lp; int16_t pred; uint16_t zone; uint8_t idx, ended, primed; } smp;
        struct {                        /* SLICE (slice.c): a slice of the material, forwards or backwards */
            uint32_t pos, a, b, tgt, ws;    /* the decoder's position; the slice [a, b); where the seek goes; the window */
            float frac, s0, s1, lp, dec, ramp;
            int16_t pred, apred;            /* the decoder; its state at a (LOOP) */
            uint8_t idx, aidx, src, phase, rev, mode;
            uint16_t zone;
            int8_t cpitch; uint8_t cdec;    /* (5.39) its cell's PITCH, DECAY (0: the track's) */
            uint32_t ck[20];                /* backwards: the decoder's states at a + k (b - a) / 20 (predictor | index << 16;
                                             * 0xFFFFFFFF: not yet) */
            int16_t rb[40];                 /* backwards: the window, decoded forwards, read from its top */
        } slc;
        uint8_t raw[232];
    } s;
} gb_voice;

/* ---- what the voice layer gives an engine for a block (sound.c, SPEC-SON): the pitch with its modulations, the
 * amplitude envelope at the block's two ends (a modulation source), the cutoff's and SHAPE's offsets in steps of
 * their 0..127 curves */
typedef struct {
    float pitch;                        /* semitones (MIDI note), glide, LFO, ENV > PIT, bend, unison detune */
    float dt;                           /* its frequency / the sample rate */
    float env0, env1;                   /* the amplitude envelope (0..1) at the block's start and end */
    float cut0, cut;                    /* LFO > FLT + ENV > FLT (+ the accent's), steps of the cutoff curve: at the
                                         * block's start and end */
    float shape;                        /* 64 + LFO > SHP + ENV > SHP, steps 0..127 */
    float lfo;                          /* the track's LFO, -1..1 (or 0..1, POL UNI) with its fade */
    const float *ke;                    /* (LoVE) E0..E7 in their units, glided (gb_track.ks): the knobs without steps */
} gb_mod;

/* ---- an engine: start (fresh: from silence; else a voice that sounds, played again: phases and filters kept),
 * render one block of the raw sound into out (the voice layer applies the amplitude), release (optional) */
typedef struct {
    const char *name;
    const gb_pd *ed;                    /* E0..E7: range and default, in SLOOP's units */
    uint8_t poly;                       /* the voices it allows a track (POLY, UNISON); 0 = 8. FM6: UNISON's, a chord has GB_FM6_POLY */
    uint8_t ownenv;                     /* 1: its own envelopes (render's return ends the voice; no ADSR); 2: the ADSR, but a
                                         * note played again starts from silence (a sample: the old one in a tail) */
    void (*start)(gb_voice *v, const gb_patch *p, int fresh);
    int (*render)(gb_voice *v, const gb_patch *p, const gb_mod *m, float *out);
    void (*release)(gb_voice *v, const gb_patch *p);
    void (*spread)(gb_voice *v, uint32_t r);    /* UNISON: start phases moved by r (a turn = 2^32) */
    void (*block)(const gb_patch *p, int t, float beat);   /* once a block for each track it plays (one core) */
} gb_engine;
extern const gb_engine *const gb_engines[];
float fm6_loud(const gb_voice *v);                   /* (LoVE) how loud an FM6 voice is, as gb_voice.level; held: at least what it is still to reach (fm6.c) */
void fm6_again(gb_voice *v);                         /* (LoVE) an FM6 voice struck again: its operators together (fm6.c) */
extern const int gb_nengines;
extern uint32_t gb_blocks;                          /* blocks rendered (sound.c): the engines' own slots age by it */
enum { ENG_FM6, ENG_DRUM, ENG_SAMPLE, ENG_SLICE, ENG_ACID, ENG_N };   /* (LoVE: FM6, the drums, the samples, the 303) */
GB_INLINE int gb_ev(const gb_patch *p, int k) { const gb_pd *d = &gb_engines[p->engine]->ed[k]; return gb_iv(p->p[k], d->min, d->max); }
extern int16_t gb_sine[1025];                       /* one turn, +-32767, and its first value again */
extern float gb_sinf[1024], gb_sind[1024];           /* (LoVE) the same turn as floats (-1..1), and each one's step to the next
                                                     * over 65536 (the fraction's scale, in the table: one product less, the
                                                     * same values): gb_sin_u32 with no conversions but the fraction's (FM6:
                                                     * 6 a sample a voice). Two tables: the phase's top bits index both as they are */
void gb_tables_init(void);
GB_INLINE float gb_sin_u32(uint32_t ph)             /* a sine from a 32-bit phase: the table, interpolated */
{
    uint32_t i = ph >> 22; float f = (float)((ph >> 6) & 0xFFFFu);
#ifdef __PI32V2__
    __asm__("" : "+r"(i));                          /* (the index kept as it is: one shift, two loads, no mask) */
#endif
    return gb_sinf[i] + gb_sind[i] * f;
}
GB_INLINE uint32_t gb_inc_u32(float hz) { float x = hz * GB_ISR; x = x < 0.0f ? 0.0f : x > 0.49f ? 0.49f : x; return (uint32_t)(x * 4294967296.0f); }
GB_INLINE int gb_choice(float p, int n) { int i = (int)(p * (float)n * 0.9999f); return i < 0 ? 0 : i >= n ? n - 1 : i; }
/* tan(pi x) for 0 <= x < 0.5, from the quarter-wave sine */
GB_INLINE float gb_tan_pi(float x) { float c = gb_sin_turn(0.5f * x + 0.25f); return gb_sin_turn(0.5f * x) / (c > 1e-4f ? c : 1e-4f); }
/* polyBLEP: the residual that removes a step's aliasing; t the phase (0..1), dt the increment */
GB_INLINE float gb_blep(float t, float dt)
{
    if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}
GB_INLINE float gb_softclip(float x) { x = x > 1.5f ? 1.5f : x < -1.5f ? -1.5f : x; return x - x * x * x * (4.0f / 27.0f); }   /* (flat at +-1 past 1.5) */

/* (LoVE) a track's glided knobs (gb_track.ks): E0..E7, then these of SP_* */
enum { KS_EFLT = 8, KS_EPIT, KS_ESHP, KS_LPIT, KS_LFLT, KS_LSHP, KS_LAMP, KS_SUS, KS_DIST, KS_IA, KS_IB, KS_IC, KS_N };

/* ---- a track's strip in the mix */
#define GB_MONO_HELD 8
typedef struct {
    gb_patch patch;
    gb_smooth level, pan, send_dly, send_rev, send_cho;
    gb_smooth filt;                         /* its one-knob filter: -1 low-pass .. 0 off .. 1 high-pass */
    float filt_st[4];
    gb_smooth lcut;                         /* (LoVE, HOME LO CUT) a high-pass of its own: 0 off .. 1, with the filter's low-pass side at once */
    float lcut_st[4];
    uint8_t mute;
    float bend;                             /* the pitch bend, semitones (MIDI: +-2), on every voice of the track */
    /* MONO / LEGATO: the notes held, oldest first, and the one sounding (-1 none) */
    uint8_t mono_n; uint8_t mono_note[GB_MONO_HELD]; gb_owner mono_own[GB_MONO_HELD]; float mono_vel[GB_MONO_HELD];
    int16_t mono_cur;
    /* the sound's track-wide parts (sound.c, SPEC-SON), made once a block before the voices */
    uint32_t lfo_ph;                        /* the LFO: its phase (a turn = 2^32), value (with its fade), S&H, fade */
    float lfo, lfo_rnd, lfo_fade;
    float wheel;                            /* (LoVE, Loup) the mod wheel (CC 1, the pressure) 0..1: how much of the LFO is heard (1 until moved) */
    float att_inc, dec_k, rel_k, sus;       /* the envelope's steps this block (a sample's) */
    float last_pitch;                       /* POLY glide: from the last note played */
    uint8_t slide;                          /* the sequencer's slide into the next note (a glide without GLIDE) */
    /* (LoVE, Loup 2026-12-26) DIST (sound.c dist_block): its amount the sound's (SP_DIST), the rest the track's, as its sends */
    uint8_t dst_type, dst_tone, dst_mix, dst_cur;   /* GB_DST_*, 0..127 (64: the type's own), 0..127; the type heard now */
    float dst_w, dst_k;                     /* how much of it is heard, its tone's pole: both glide */
    float dist_st[14];                      /* a side: the lows, the emphasis, the last inputs (ADAA), the DC, the tone (two poles) */
    uint8_t swing;                          /* the sequencer's swing on this track, its own + the global (0..100: the SLICER) */
    uint8_t fx_tail;                        /* blocks the INSERT runs on after the last voice (a flanger's feedback) */
    float meter;                            /* its peak after its level, falling (the web editor's meters) */
    /* (LoVE) the knobs that move the sound while it plays, glided (~7 ms, once a block: tracks_tick): a knob's
     * step (1/127, a MIDI CC's) or a jump no longer heard as a stair. In their units; equal to the patch's at rest */
    float ks[KS_N];
    float lfo_prev;                         /* the LFO at the block's start (the filter's LFO ramps across it) */
    uint8_t ks_eng;                         /* the engine ks[0..7] are of (+1; 0: snap at the next tick) */
} gb_track;

/* ---- the punch-in effects (master.c): one at a time, on the whole mix, while its key is held */
enum { PK_LOOP4, PK_LOOP8, PK_LOOP16, PK_LOOP32, PK_STUTTER, PK_REVERSE, PK_TAPESTOP, PK_HALF,
       PK_LPSWEEP, PK_HPSWEEP, PK_PHONE, PK_CRUSH, PK_ALIAS, PK_GATE, PK_ECHO, PK_WOBBLE,       /* the white keys */
       PK_KILLLOW, PK_KILLMID, PK_KILLHIGH, PK_REWIND, PK_OCTUP, PK_FLANGER, PK_AUTOPAN, PK_FREEZE,
       PK_LOOP8T, PK_MONO, PK_FADEOUT, PK_N };                                                   /* the black keys */
typedef struct {
    int8_t fx, want;                        /* the effect running, the effect held (-1 none) */
    uint8_t stage, lend;                    /* lend: the delay's memory borrowed (1 asked, 2 ours) */
    float mix;                              /* how much of it is heard, 0..1 (the fade) */
    uint32_t t, wait, len, w, k, at;        /* frames since it began; before its capture; the loop; written; chunk;
                                             * at: where its capture begins, in step with the memory's blocks */
    float r, prev_pitch;                    /* a read position */
    float st[16];                           /* filters */
    float g, hold[2], ph;
    float saved_time;                       /* (ECHO: the delay's time before it) */
    float force, amt;                       /* how hard it was hit, 0..1 (a pad's; the keys: 1), and that as it is followed */
} gb_punch;

enum { GB_DST_TAPE, GB_DST_TUBE, GB_DST_AMP, GB_DST_FUZZ, GB_DST_N };        /* DIST's types (sound.c) */
float dist_curve(int type, float v, float x);
enum { GB_CHO_WARM, GB_CHO_WIDE, GB_CHO_STRING, GB_CHO_DETUNE, GB_CHO_N };   /* the chorus's (master.c) */
/* ---- the whole sound */
typedef struct gb_sound {
    gb_voice v[GB_NVOICE + GB_NTAIL];
    gb_track trk[GB_NTRACK];
    uint32_t next_age;
    gb_smooth master;
    /* the effects (fx.c): lines in 16 bits, the delay's in 12 (OpenPocket's lesson: RAM is the scarce resource) */
    int16_t *dly; uint32_t dly_len, dly_pos;           /* dly_len stereo frames (dl_write); dly_pos: a multiple of GB_BLOCK */
    gb_smooth dly_time;                                /* in frames */
    float dly_fb, dly_damp, dly_lp[2];
    int16_t *rev_line[8]; uint32_t rev_n[8], rev_pos[8];
    float rev_lp[8], rev_fb, rev_damp;
    int16_t *rev_ap; uint16_t ap_pos[4];               /* the reverb's input allpasses (fx.c AP_N) */
    uint16_t dly_quiet, rev_quiet;
    uint8_t dly_pp;                                    /* the delay's PING-PONG (fx.c), saved with the project */                     /* blocks written all zero (fx.c: a silent effect is skipped) */
    /* the limiter */
    float lim_gain, lim_env;        /* lim_env (LoVE): how long the limiter has held the gain down, blocks (its release slows) */
    /* (LoVE) the master's finish: the lows in mono, the sends' low cut, GLUE (a bus compressor before the limiter) */
    float mono_lp, send_hp[6];      /* the side's lows; the reverb's and the chorus's low cuts (l, r, chorus) */
    float glue;                     /* GLUE amount 0 (off) .. 1: its threshold from 0 to -24 dBFS, 2:1, half made up */
    uint32_t glue_excl;             /* the tracks GLUE leaves untouched (their bits): they still drive it (the kick) */
    float glue_env, glue_gain;
    /* (LoVE) the master's colour, after GLUE and before the limiter: TILT -1 .. 1 (+-6 dB at the two ends, about
     * 800 Hz), LOW -1 .. 1 (a shelf under ~100 Hz, +-6 dB), DRIVE 0 (off) .. 1 (a soft saturation, up to +18 dB in,
     * its level made up). All 0: nothing runs. The UI sets them as it likes: they glide here (no stair) */
    float tilt, lowsh, odrive;
    float col_v[3], col_st[4], od_x[2];
    float mix_gain;                 /* (3.4.2, issue #16) the mix before the limiter: 1 (snd_init), the FM-1's 2 (fw/main.c) */
    uint8_t lowcut;                                    /* HOME > AUDIO SPEAKER: the speaker's low cut (12 dB/oct ~110 Hz), the drums' lows carried up;
                                                        * 2 (4.0.2): the drums' only, the firmware cuts the DAC's out itself (the USB audio stays whole) */
    float lc[4];
    float flt_q;                                       /* HOME > AUDIO > FILTER RESO: the tracks' filters' Q */
    uint8_t usb_full;                                  /* HOME > AUDIO > USB FULL: usb_l / usb_r the mix before MASTER */
    uint8_t tx[7];                                     /* TEXTURE (texture.c): SRC LEVEL TONE (int8) MOVE RATE WHEN DUCK */
    float usb_l[GB_BLOCK], usb_r[GB_BLOCK];
    /* the visualiser (app/vis.h): the mix before MASTER at half the rate, 8 bits, into vis_ring (GB_VIS_RING left, then right;
     * 0: none); the notes started on each track (a counter), the last one's velocity and pitch; the kicks */
    int8_t *vis_ring; uint16_t vis_w; uint8_t vis_kick, vis_hit[GB_NTRACK], vis_vel[GB_NTRACK], vis_note[GB_NTRACK];
    /* the master bus (master.c): DUST, DUCK (the synth tracks pumped by the kick), the DJ filter, the punch-ins */
    float dust, duck;                                  /* 0..1 */
    gb_smooth mfilt;                                   /* -1 low-pass .. 0 off .. 1 high-pass */
    float mfilt_st[4];
    float duck_pos;                                    /* frames since the last kick */
    uint8_t duck_trk[GB_NTRACK], duck_len;             /* (LoVE, the Digitakt's and the TR-8's way) each synth track's DUCK, %
                                                          of the master's (100: all of it, 0: not pumped); how long: 0 a 1/16,
                                                          1 a 1/8 (SLOOP's), 2 a 1/4 */
    float beat;                                        /* frames a beat (the firmware: from the tempo) */
    float grid;                                        /* the transport's position at this block, frames; < 0 stopped */
    uint32_t bar;                                      /* .. its bar (the SLICER's steps) */
    uint8_t playing, freeze, pk_fade;                  /* pk_fade: the punch-ins' fade, 0 (an anti-click) .. 15 */
    gb_smooth throw_dly, throw_rev;                    /* the throws: every send towards full while > 0 */
    float du_hold[2], du_ph, du_lp[2], du_click;
    uint32_t du_seed;
    gb_punch pk;
    int16_t *hist; uint32_t hist_pos; uint8_t hist_odd, hist_stop;   /* the mix's past, mono, half rate (REWIND) */
    int16_t *modl; uint32_t mod_pos;                   /* a short stereo line (FLANGER, WOBBLE, OCT UP) */
    /* (LoVE, Loup 2026-12-26) the chorus (a send, master.c): its line; its two LFOs; the four taps' places and levels now */
    int16_t *cho; uint32_t cho_pos; float cho_ph, cho_ph2, cho_d[4], cho_g[4], cho_dep, cho_st[3];
    uint8_t cho_type, cho_cur, cho_run;                /* GB_CHO_*; the type heard now; blocks left to run with nothing in */
    float cho_w, cho_tone;                             /* the fade from a type to another; its TONE 0..1 */
    float cho_depth;                                   /* 0..1 */
    float cho_rate, dly_mix;                           /* the chorus's rate (Hz); the echoes' level (1: as they come) */
    /* counters (shown in SYSTEM) */
    uint32_t steals, tails_cut, voices_peak;
    /* the load guard: at most voice_cap voices sound (a new note beyond steals the least audible); 0 = all */
    int voice_cap;
    uint8_t guard_calm;                                /* the light halves since the last (snd_guard) */
    uint32_t shed;                                     /* voices the guard faded out */
    uint32_t panics; uint16_t panic_quiet;             /* 3.3.3: snd_panic's count; blocks before its lines are cleared again */
    uint64_t vpart;                                    /* (LoVE) the voices the second core renders this block (snd_split) */
    uint32_t vcost[2][GB_NTRACK + 1];                  /* (LoVE) each part's time on each track's voices (gb_clock ticks), added up
                                                          until the firmware reads and clears them (the last: before the first voice) */
} gb_sound;

#define GB_DLY_FRAMES 32768          /* 0.74 s of stereo delay */
#define GB_DLY_MEM (GB_DLY_FRAMES * 3 / 2 + GB_DLY_FRAMES / GB_BLOCK)   /* int16 values it takes: 97 KB (dl_write) */
#define GB_REV_SAMPLES 14716         /* the reverb's eight lines and its input's allpasses (fx.c REV_N AP_N, added up): 29 KB */
#define GB_REV_AP 1116               /* the reverb's input allpasses (fx.c AP_N) */
#define GB_REV_LOW 8359              /* of them, lines 1..5 and the allpasses: in the master bus's memory when there is one */
#define GB_FX_MEM (GB_DLY_MEM + GB_REV_SAMPLES)            /* int16 values the caller gives snd_init (with a master
                                                               bus's memory, GB_FX_MEM - GB_REV_LOW are used) */
#define GB_HIST 8192                 /* the past, for REWIND: 0.37 s, mono, at half the rate (16 KB) */
#define GB_MODL 1024                 /* the short line: 23 ms stereo (4 KB) */
#define GB_CHO 2048                  /* the chorus's line: 46 ms, mono in (4 KB) */
#define GB_PUNCH_MEM (GB_HIST + 2 * GB_MODL + GB_CHO + GB_REV_LOW)   /* int16 values for the master bus (snd_init) */
void snd_init(gb_sound *s, int16_t *fx_mem, int16_t *punch_mem);
/* The delay's memory, which the punch-ins' loops borrow (Loup 2026-12-23: the same 0.74 s in 31 KB less): a stereo frame
 * in 3 bytes, 12 bits a side, and for each GB_BLOCK frames the step they count in, so that the loudest just fits. The
 * step is never finer than 16 bits' own: what is under -24 dB is kept as in 16 bits, the same to the bit; what is louder
 * has its noise some 75 dB under it. In m: the frames' low 16 bits, their high 8, the steps (in 1/4096 of 16 bits'). */
uint32_t dl_write(int16_t *m, uint32_t i, const float *l, const float *r, uint32_t c);   /* c frames at i, within a block; 0: all silent */
GB_INLINE void dl_read(const int16_t *m, uint32_t i, float *l, float *r)
{
    uint32_t w = (uint16_t)m[i] | (uint32_t)((const uint8_t *)(m + GB_DLY_FRAMES))[i] << 16;
    float q = (float)(uint16_t)m[GB_DLY_FRAMES * 3 / 2 + i / GB_BLOCK] * (1.0f / (32767.0f * 4096.0f));
    *l = (float)((int32_t)(w << 20) >> 20) * q; *r = (float)((int32_t)(w << 8) >> 20) * q;
}
/* the punch-ins: fx < 0 lets go of the one held */
void snd_punch(gb_sound *s, int fx);
/* hit by a pad, force 0..1: how far LP and HP sweep, how much of PHONE CRUSH ALIAS ECHO WOBBLE OCT+ FLANGER PAN is heard;
 * the loops and all that plays with time or cuts (stutters, REV, STOP, GATE, FREEZE, the kills...) whole, however hit (Loup) */
void snd_punch_hit(gb_sound *s, int fx, float force);
/* events, from the sequencer, the keys, MIDI: the owner rules (G5) */
void snd_note_on(gb_sound *s, gb_owner o, int track, int note, float vel);
void snd_note_off(gb_sound *s, gb_owner o, int track, int note);
void snd_slide(gb_sound *s, int track, int on);      /* the sequencer's slide: the next note glides (no GLIDE: ~50 ms) */
void snd_owner_off(gb_sound *s, gb_owner o);         /* every note of an owner: panic, a lost MIDI message */
void snd_all_off(gb_sound *s);
void snd_panic(gb_sound *s);            /* a value gone wrong: voices stopped, every effect's line and filter cleared (3.3.2) */
void snd_kill(gb_sound *s);                        /* every voice silent at once, the grains dropped */
/* the load guard (never a crackle, G14): fade out the voice least missed (released ones first, protected tracks
 * last); 1 if one was faded. With voice_cap, new notes stay within the budget the guard found. */
int snd_shed(gb_sound *s);
/* after each half of the output: the load it took (% of its time), the fewest voices to leave. Too heavy: the slow fades
 * cut short first, a voice only if that was not enough; light again: the budget grows back */
void snd_guard(gb_sound *s, uint32_t pct, int floor);
int snd_voices(const gb_sound *s);                    /* voices sounding (not tails) */
/* one block: interleaved int32 stereo out, 24-bit values, rounded to nearest (G1) */
void snd_render(gb_sound *s, int32_t *out);
/* the block in two halves, for two cores (sound.c): each core renders its part of the voices into its own bus,
 * then one core mixes both and makes the output */
typedef struct { float l[GB_NTRACK][GB_BLOCK], r[GB_NTRACK][GB_BLOCK]; uint32_t live; float pk[GB_NTRACK]; } gb_bus;   /* pk: the voices' peaks, added up (3.1.8) */
/* a track's SLICER and INSERT (trackfx.c) */
int tfx_slicer(gb_sound *s, int t, float *l, float *r), tfx_insert(gb_sound *s, int t, float *l, float *r);
int tfx_busy(const gb_sound *s, int t);
int tfx_pooled(const gb_sound *s, int t);
uint32_t tfx_slicer_view(int t, int pat);
void tfx_reset(void);
void texture_mix(gb_sound *s, float *ml, float *mr, float duck0, float duck1);
void texture_reset(void);
void snd_split(gb_sound *s);
void snd_render_voices(gb_sound *s, gb_bus *b, int part, int nparts);
void snd_mix(gb_sound *s, gb_bus *b, const gb_bus *other, int32_t *out);
/* (LoVE) the second core for a part of the mix (the reverb, while this one does the delay and the tracks' parts): set
 * by the firmware; run: 1 it took fn(arg); wait: 0 done, else not (then done here). Unset: all on this core */
extern int (*gb_par_run)(void (*fn)(void *), void *arg);
extern int (*gb_par_wait)(void);
/* (LoVE, MENU > LOAD) the counter the voices' time is read from (one read a voice, no call), into vcost; unset: not measured */
extern const volatile uint32_t *gb_clock;
void master_init(gb_sound *s, int16_t *mem);
void master_pre(gb_sound *s, const float *ml, const float *mr, float *dl, float *dr, float *rl, float *rr, float *dry_l, float *dry_r);
void master_post(gb_sound *s, float *ml, float *mr, const float *dry_l, const float *dry_r);
void chorus_block(gb_sound *s, const float *in, float *ml, float *mr);
void gb_svf_dj(float *l, float *r, float x, float *st, float q);   /* a one-knob filter, in place: -1 LP .. 0 off .. 1 HP */
int drum_is_kick(int note);
int drum_cuts(const gb_patch *p, int note, int other);   /* (LoVE) does a hit of note end the other (CHOKE) */
/* (LoVE, project 24) a drum sound's own knobs, in the order of its pages: SOURCE (MODEL PITCH WAVE RATIO), SHAPE
 * (TONE RESO TYPE DRIVE), MOTION (PUNCH SWEEP SNAP CLICK), AMP (ATTACK CURVE GRIT LOFI), MIX (PAN CHOKE VELO BEND),
 * and DECAY (the SOUND page's, on PULSE). Its name for that sound (0: none, a dead knob shown as --; PAN CHOKE VELO
 * on any kit, the others on PULSE), its range, its value; a detent turns it a step (MODEL: the sound back to that
 * model's own values); drum_knob_text: its value as a word where it is one (MODEL TYPE WAVE CLICK CHOKE PAN), else 0 */
enum { GB_DK_MODEL, GB_DK_PITCH, GB_DK_WAVE, GB_DK_RATIO, GB_DK_TONE, GB_DK_RESO, GB_DK_TYPE, GB_DK_DRIVE,
       GB_DK_PUNCH, GB_DK_SWEEP, GB_DK_SNAP, GB_DK_CLICK, GB_DK_ATTACK, GB_DK_CURVE, GB_DK_GRIT, GB_DK_LOFI,
       GB_DK_PAN, GB_DK_CHOKE, GB_DK_VELO, GB_DK_BEND, GB_DK_DECAY, GB_DK_N };
const char *drum_knob_name(const gb_patch *p, int lane, int f);
int drum_knob_get(const gb_patch *p, int lane, int f);
void drum_knob_turn(gb_patch *p, int lane, int f, int d);
int drum_knob_min(int f);
int drum_knob_max(const gb_patch *p, int lane, int f);
const char *drum_knob_text(const gb_patch *p, int lane, int f, char buf[8]);
void drum_dv_default(uint8_t dv[GB_DV_N], int lane);     /* a key's sound as the init kit plays it */
void drum_dv_model(uint8_t dv[GB_DV_N], int lane, int model);   /* a sound to another model, its values that model's */
/* PULSE's models (LLXR_M_*); (5.51) the 7th, SAMPLE (projects 27..32: 6), is gone: samples are DUST's KIT */
#define DRUM_NMODEL 7
#define DRUM_NFKIT 5                                      /* (LoVE) PULSE's factory kits: 606 707 808 909 BREAK */
extern const char *const drum_fkit_names[DRUM_NFKIT];
/* (LoVE, Loup) PULSE's 4 groups from a controller (kicks; snares claps rim; hats cymbals; the rest): their level (100: as
 * the kit has it), decay, tone (64: as the kit); over the kit, whose sounds keep their balance; not saved */
extern uint8_t drum_grp[3][4];
#define DRUM_GRP(lane) ((0xFEBD6A50u >> (2 * ((lane) & 15))) & 3u)
void drum_kit_factory(uint8_t dv[16][GB_DV_N], int kit);  /* a factory kit's 16 sounds (from INIT's) */
/* (project 24) an older project's sound into PULSE's: its kit's shape offsets (TONE RESO DRIVE PUNCH; SWP T SNAP
 * ATTACK CURVE GRIT, 0 none) on the init kit's values, its decay steps and fine decay into its DECAY */
/* the float master of the last block, before the conversion (tests read it) */
#ifndef __PI32V2__
extern float snd_last_l[GB_BLOCK], snd_last_r[GB_BLOCK];
#endif
