/* SPDX-License-Identifier: GPL-3.0-only
 * Voices and their owners, stealing with tails, the voice layer of SLOOP's sound model (docs/origin/SPEC-SON.md: the
 * envelope, the pitch envelope, the track's LFO, the voice modes, the glide), the track strips, the master and the
 * output. Written for this project.
 *   G1 float mix, one rounding at the output    G2 a stolen voice fades in a tail slot
 *   G3 every gain smoothed                      G4 stealing by audibility, protected tracks last
 *   G5 only a note's owner ends it */
#include "engine.h"
#include "fastmath.h"

#ifndef __PI32V2__
float snd_last_l[GB_BLOCK], snd_last_r[GB_BLOCK];        /* (the PC tests read the last block's mix) */
#endif
void fx_init(gb_sound *s, int16_t *mem, int16_t *rev_low);

void fx_delay(gb_sound *s, const float *dl, const float *dr, float *ol, float *or_);
int fx_reverb(gb_sound *s, const float *rl, const float *rr, float *ev, float *od);
void fx_rev_add(const float *ev, const float *od, float *ol, float *or_);
int (*gb_par_run)(void (*fn)(void *), void *arg);
const volatile uint32_t *gb_clock;
int (*gb_par_wait)(void);
typedef struct { gb_sound *s; const float *rl, *rr; float *ev, *od; int on; } rev_job;
static void rev_job_run(void *a) { rev_job *j = a; j->on = fx_reverb(j->s, j->rl, j->rr, j->ev, j->od); }

/* ---------------------------------------------------------------- the sound's parameters (SLOOP's ranges) */
const gb_pd gb_sp[SP_N] = {
    [SP_E0] = { 0, 127, 0 }, [SP_E1] = { 0, 127, 0 }, [SP_E2] = { 0, 127, 0 }, [SP_E3] = { 0, 127, 0 },
    [SP_E4] = { 0, 127, 0 }, [SP_E5] = { 0, 127, 0 }, [SP_E6] = { 0, 127, 0 }, [SP_E7] = { 0, 127, 0 },
    [SP_ATK] = { 0, 127, 10 }, [SP_DEC] = { 0, 127, 70 }, [SP_SUS] = { 0, 127, 90 }, [SP_REL] = { 0, 127, 60 },
    [SP_EFLT] = { -64, 63, 0 }, [SP_EPIT] = { -64, 63, 0 }, [SP_ESHP] = { -64, 63, 0 }, [SP_TRIM] = { -64, 63, 0 },
    [SP_LRATE] = { 0, 127, 60 }, [SP_LWAVE] = { 0, 4, 0 }, [SP_LPHASE] = { 0, 127, 0 }, [SP_LFADE] = { 0, 127, 0 },
    [SP_LPIT] = { -64, 63, 0 }, [SP_LFLT] = { -64, 63, 0 }, [SP_LSHP] = { -64, 63, 0 }, [SP_LAMP] = { 0, 127, 0 },
    [SP_LSYNC] = { 0, 10, 0 }, [SP_LTRIG] = { 0, 1, 0 }, [SP_LPOL] = { 0, 1, 0 }, [SP_ESYNC] = { 0, 1, 0 },
    [SP_VOICE] = { 0, 3, 0 }, [SP_GLIDE] = { 0, 127, 0 }, [SP_GLMODE] = { 0, 1, 0 }, [SP_PRIO] = { 0, 2, 0 },
    [SP_ALLOC] = { 0, 1, 0 }, [SP_DETUNE] = { 0, 127, 40 }, [SP_FTYPE] = { 0, 2, 0 }, [SP_DIST] = { 0, 127, 0 },
    [SP_ITYPE] = { 0, 8, 0 }, [SP_IA] = { 0, 127, 64 }, [SP_IB] = { 0, 127, 96 }, [SP_IC] = { 0, 127, 96 },
    [SP_IMIX] = { 0, 127, 127 }, [SP_SLCR] = { 0, 2, 0 }, [SP_SLPAT] = { 1, 16, 1 }, [SP_SLRATE] = { 0, 5, 1 },
    [SP_SLDEPTH] = { 0, 127, 127 }, [SP_X0] = { 0, 127, 0 }, [SP_X1] = { 0, 127, 0 }, [SP_X2] = { 0, 127, 0 },
};
int gb_acid_def(int k)
{
    switch (k) {
    case SP_A_SUB: case SP_A_TRACK: case SP_A_MUFFLE: case SP_A_SOFT: case SP_A_FM: case SP_A_WIDE: return 0;
    case SP_A_ACCDEC: return 7;
    case SP_A_SAT: return 127;
    case SP_A_PW: return 64;
    default: return -1;
    }
}
const gb_pd *gb_pd_of(int engine, int k)
{
    static const gb_pd dist = { 0, 3, 0 };
    if (engine == ENG_ACID && k == SP_A_DIST) return &dist;
    return k < 8 && engine < gb_nengines ? &gb_engines[engine]->ed[k] : &gb_sp[k];
}
#define pd_of(p, k) gb_pd_of((p)->engine, k)
void gb_patch_set(gb_patch *p, int k, int v)
{
    if (k < 0 || k >= SP_N) return;
    const gb_pd *d = pd_of(p, k);
    v = v < d->min ? d->min : v > d->max ? d->max : v;
    p->p[k] = gb_nv(v, d->min, d->max);
}
GB_SMALL void gb_patch_default(gb_patch *p, int engine)
{
    p->engine = (uint8_t)(engine >= 0 && engine < gb_nengines ? engine : 0);
    const gb_engine *e = gb_engines[p->engine];
    p->poly = e->poly ? e->poly : 8; p->unison = 1; p->protect = 0; p->gain = 1.0f;
    for (int k = 0; k < GB_NPARAM; k++) p->p[k] = 0.0f;
    for (int k = 0; k < SP_N; k++) gb_patch_set(p, k, pd_of(p, k)->def);
    if (p->engine == ENG_ACID) {
        gb_patch_set(p, SP_VOICE, VM_LEGATO);                     /* (LoVE) a 303: a held note slides into the next */
        for (int k = 0; k < SP_N; k++) if (gb_acid_def(k) >= 0) gb_patch_set(p, k, gb_acid_def(k));   /* (its extras: as Open303) */
    }
}

/* ---------------------------------------------------------------- the tracks' parts, once a block (SPEC-SON) */
static const uint16_t ESYNC_U[25] = { 0, 4, 6, 8, 9, 12, 16, 18, 24, 32, 36, 48, 64, 72, 96, 128, 144, 192, 256, 288,
                                      384, 576, 768, 1152, 1536 };   /* ENV SYNC: note values in 1/96 of a beat */
static const uint16_t LSYNC_P[11] = { 0, 384, 192, 96, 48, 24, 12, 8, 6, 4, 3 };   /* LFO SYNC: a cycle in 1/24 beat */
static float seg_frames(const gb_sound *s, const float *q, int k)  /* a segment's time in frames (ATK DEC REL) */
{
    int v = gb_pv(q, k);
    if (gb_pv(q, SP_ESYNC)) {
        float beat = s->beat > 1.0f ? s->beat : 22050.0f;
        return beat * (float)ESYNC_U[v * 25 >> 7] * (1.0f / 96.0f);
    }
    return gb_time_ms((float)v) * (0.001f * GB_SR);
}
/* 99 % of the way in n frames: the factor a frame */
static float seg_k(float n) { return n < 1.0f ? 0.0f : gb_exp2(-6.6365f / n); }   /* e^(-4.6 / n) */
static int track_voices(const gb_sound *s, int t);
/* (LoVE, Loup: "sans escaliers ... beaucoup d'escaliers a neutraliser sur les differents instruments") the knobs
 * that move a playing sound, glided: each block 1/7.4 of the way to the patch's value (a time constant of 7.3 ms,
 * ~20 ms to settle), then exactly on it. A MIDI knob's 1/127 steps and its jumps were heard as a stair on a held
 * note (the cutoff, the drive, the levels: a click a step). At rest every value is the patch's own: nothing else
 * changes. A new engine on the track: its values at once (another engine's mean nothing to it); a silent track, or
 * its first note: at once too (a sound loaded, then played: as it was saved, from its first sample) */
static const uint8_t KS_SP[KS_N - 8] = { SP_EFLT, SP_EPIT, SP_ESHP, SP_LPIT, SP_LFLT, SP_LSHP, SP_LAMP, SP_SUS, SP_DIST, SP_IA, SP_IB, SP_IC };
#define KS_K 0.135f
static void ks_tick(gb_track *k, int snap)
{
    const gb_patch *p = &k->patch;
    snap |= k->ks_eng != (uint8_t)(p->engine + 1);
    k->ks_eng = (uint8_t)(p->engine + 1);
    for (int i = 0; i < KS_N; i++) {
        float tg = (float)(i < 8 ? gb_ev(p, i) : gb_pv(p->p, KS_SP[i - 8])), d = tg - k->ks[i];
        k->ks[i] = snap || gb_absf(d) < 0.002f ? tg : k->ks[i] + d * KS_K;
    }
}
GB_SMALL static void tracks_tick(gb_sound *s)
{
    for (int t = 0; t < GB_NTRACK; t++) {
        gb_track *k = &s->trk[t];
        const float *q = k->patch.p;
        ks_tick(k, !track_voices(s, t) && !k->fx_tail);
        k->lfo_prev = k->lfo;
        float na = seg_frames(s, q, SP_ATK);
        k->att_inc = na < 1.0f ? 1.0f : 1.0f / na;
        k->dec_k = seg_k(seg_frames(s, q, SP_DEC));
        k->rel_k = seg_k(seg_frames(s, q, SP_REL));
        k->sus = k->ks[KS_SUS] * (1.0f / 128.0f);
        /* the LFO: a block's step of its phase, S&H at each new cycle, its fade, its polarity */
        int sy = gb_pv(q, SP_LSYNC);
        float turns = sy && s->beat > 1.0f ? (float)GB_BLOCK / (s->beat * (float)LSYNC_P[sy] * (1.0f / 24.0f))
                                           : gb_lfo_hz((float)gb_pv(q, SP_LRATE)) * (float)GB_BLOCK * GB_ISR;
        uint32_t old = k->lfo_ph;
        k->lfo_ph += (uint32_t)(turns * 4294967296.0f);
        if (k->lfo_ph < old) { uint32_t r = k->lfo_ph * 1664525u + 1013904223u + (uint32_t)t; r ^= r >> 15; k->lfo_rnd = (float)(int32_t)(r * 0x2C1B3C6Du) * (1.0f / 2147483648.0f); }
        float ph = (float)k->lfo_ph * (1.0f / 4294967296.0f), l;
        switch (gb_pv(q, SP_LWAVE)) {
        case 1: l = ph < 0.5f ? 4.0f * ph - 1.0f : 3.0f - 4.0f * ph; break;
        case 2: l = 2.0f * ph - 1.0f; break;
        case 3: l = ph < 0.5f ? 1.0f : -1.0f; break;
        case 4: l = k->lfo_rnd; break;
        default: l = gb_sin1(ph); break;
        }
        if (gb_pv(q, SP_LPOL)) l = 0.5f * (l + 1.0f);
        if (k->lfo_fade < 1.0f) {
            int f = gb_pv(q, SP_LFADE);
            k->lfo_fade = f ? gb_minf(1.0f, k->lfo_fade + (float)GB_BLOCK / (gb_time_ms((float)f) * 0.001f * GB_SR)) : 1.0f;
        }
        k->lfo = l * k->lfo_fade;
        const gb_engine *e = gb_engines[k->patch.engine];
        if (e->block) e->block(&k->patch, t, s->beat);
    }
}

/* ---------------------------------------------------------------- init */
GB_SMALL void snd_init(gb_sound *s, int16_t *fx_mem, int16_t *punch_mem)
{
    memset(s, 0, sizeof *s);
    tfx_reset(); texture_reset();
    for (int t = 0; t < GB_NTRACK; t++) {
        gb_track *k = &s->trk[t];
        sm_init(&k->level, 0.7f, 20.0f);
        sm_init(&k->pan, 0.5f, 20.0f);
        sm_init(&k->send_dly, 0.0f, 20.0f);
        sm_init(&k->send_rev, 0.0f, 20.0f);
        sm_init(&k->send_cho, 0.0f, 20.0f);
        k->dst_type = k->dst_cur = GB_DST_TUBE; k->dst_tone = 64; k->dst_mix = 127;
        sm_init(&k->filt, 0.0f, 40.0f);
        sm_init(&k->lcut, 0.0f, 40.0f);
        k->mono_cur = -1; k->lfo_fade = 1.0f; k->wheel = 1.0f; k->last_pitch = -1.0f;
        gb_patch_default(&k->patch, ENG_FM6);
        for (int l = 0; l < 16; l++) drum_dv_default(k->patch.dv[l], l);   /* (LoVE) PULSE's sounds as the init kit's */
    }
    sm_init(&s->master, 0.8f, 30.0f);
    s->lim_gain = 1.0f; s->mix_gain = 1.0f; s->glue = 0.0f; s->glue_excl = 0; s->glue_gain = 1.0f; s->glue_env = 0.0f; s->mono_lp = 0.0f; s->lim_env = 0.0f;
    for (int i = 0; i < 6; i++) s->send_hp[i] = 0.0f;
    master_init(s, punch_mem);
    fx_init(s, fx_mem, punch_mem ? punch_mem + GB_HIST + 2 * GB_MODL + GB_CHO : 0);   /* (after: master_init clears its memory) */
    gb_tables_init();
    tracks_tick(s);
}

/* ---------------------------------------------------------------- voices */
static int track_voices(const gb_sound *s, int t)
{
    int n = 0;
    for (int i = 0; i < GB_NVOICE; i++) if (s->v[i].state != V_FREE && s->v[i].track == t) n++;
    return n;
}
int snd_voices(const gb_sound *s)
{
    int n = 0;
    for (int i = 0; i < GB_NVOICE; i++) n += s->v[i].state != V_FREE;
    return n;
}
/* move the voice in slot i into a tail slot, fading over GB_KILL_FRAMES; slot i is then free (G2) */
static void to_tail_in(gb_sound *s, int i, int frames)
{
    gb_voice *v = &s->v[i];
    if (v->state == V_FREE) return;
    int best = GB_NVOICE; float left = 1e30f;
    for (int j = GB_NVOICE; j < GB_NVOICE + GB_NTAIL; j++) {
        if (s->v[j].state == V_FREE) { best = j; break; }
        float l = s->v[j].level * (float)s->v[j].kill / (float)s->v[j].kfade;
        if (l < left) { left = l; best = j; }                            /* (LoVE) the tail least heard now: the nearest its end was often one just begun, at its full level */
    }
    if (s->v[best].state != V_FREE) s->tails_cut++;                       /* all tails busy: that one ends now */
    s->v[best] = *v;
    if (s->v[best].state != V_KILL) { s->v[best].state = V_KILL; s->v[best].kill = s->v[best].kfade = (int16_t)frames; }
    v->state = V_FREE;
}
static void to_tail(gb_sound *s, int i) { to_tail_in(s, i, GB_KILL_FRAMES); }
/* (LoVE, Loup: "la release cut au lieu de fade out") a voice whose place a new note takes: HALO's and DUST's fade slowly, four at
 * once, the others in 6 ms (a drum's, ACID's: as before, their engine is already the new note's; one hardly heard: at once) */
static float loud_of(const gb_voice *v)
{
    if (v->eng == ENG_FM6) return fm6_loud(v);
    return v->state == V_ON && v->eg == EG_ATT && gb_engines[v->eng]->ownenv != 1 ? gb_maxf(v->level, 0.25f * v->vel) : v->level;
}
static void to_tail_soft(gb_sound *s, int i)
{
    int busy = 0, f = GB_KILL_FRAMES;
    for (int j = GB_NVOICE; j < GB_NVOICE + GB_NTAIL; j++) busy += s->v[j].state != V_FREE && s->v[j].kfade == GB_KILL_SOFT;
    if (s->v[i].eng != ENG_DRUM && s->v[i].eng != ENG_ACID && loud_of(&s->v[i]) > 0.001f) f = busy < GB_SOFT_TAILS ? GB_KILL_SOFT : GB_KILL_MID;
    to_tail_in(s, i, f);
}
/* (LoVE, Loup: "en omni des touches blanches sortent des accords") the chord held under the right hand's notes (HALO's OMNI and
 * SPLIT): the melody's notes took its voices one by one, and what was left was a chord of melody notes */
static int low_held(const gb_voice *v) { return v->owner == GB_OWN_LOW && v->state == V_ON; }
/* (LoVE, Loup 2026-12-24: "les règles de priorités qu'elles subissent et qui peuvent déformer") the voice least missed, of track t
 * (-1: of all): the one rule for a track's own limit, the whole's and the load guard. In steps of 6 dB, as heard through
 * its track's level, the oldest first within a step; a released note goes 30 dB before one held, the lowest note held of a
 * track is worth 18 dB more (the chord's bass), HALO's chord under a melody comes after every other note, a protected
 * track (the kick, the bass) last, but for its tails nearly silent. t2, note: the sound about to play again (a hat): choked first */
GB_SMALL static int least_missed(const gb_sound *s, int t, int t2, int note)
{
    uint8_t low[GB_NTRACK];
    memset(low, 255, sizeof low);
    for (int i = 0; i < GB_NVOICE; i++) { const gb_voice *v = &s->v[i]; if (v->state == V_ON && v->note < low[v->track]) low[v->track] = v->note; }
    int best = -1, rank = 0; uint32_t oldest = 0;
    for (int i = 0; i < GB_NVOICE; i++) {
        const gb_voice *v = &s->v[i];
        if (v->state == V_FREE || (t >= 0 && v->track != t)) continue;
        const gb_track *k = &s->trk[v->track];
        float l = loud_of(v) * v->pan_l * (k->mute ? 0.0f : k->level.tgt);
        int r = (int)(fm_log2f(gb_maxf(l, 1e-6f)) + 20.0f);              /* (0: -120 dB) */
        if (v->state == V_ON) r += 5 + (v->note == low[v->track] && v->eng != ENG_DRUM ? 3 : 0) + (low_held(v) ? 40 : 0);
        if (k->patch.protect && (v->state == V_ON || l > 0.003f)) r += 80;
        if (v->track == t2 && v->note == note) r -= 7;
        uint32_t a = s->next_age - v->age;
        if (best < 0 || r < rank || (r == rank && a > oldest)) { best = i; rank = r; oldest = a; }
    }
    return best;
}
/* the slot to give a new voice of track t: a free one, else the least missed (G4) */
GB_SMALL static int pick_slot(gb_sound *s, int t, int note)
{
    int used = 0, free_slot = -1;
    for (int i = 0; i < GB_NVOICE; i++) { if (s->v[i].state == V_FREE) { if (free_slot < 0) free_slot = i; } else used++; }
    if (free_slot >= 0 && (s->voice_cap <= 0 || used < s->voice_cap)) return free_slot;
    int best = least_missed(s, -1, t, note);
    s->steals++;
    to_tail_soft(s, best);
    return best;
}
static uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x7FEB352Du; h ^= h >> 15; h *= 0x846CA68Bu; h ^= h >> 16; return h; }

/* the glide from `from` (< 0: none) to the voice's target (SPEC-SON): RATE an octave in T(GLIDE), TIME the whole way
 * in T(GLIDE); a slide without GLIDE: TIME, ~50 ms */
static void glide_to(const gb_track *k, gb_voice *v, float from, int glide)
{
    const float *q = k->patch.p;
    int g = gb_pv(q, SP_GLIDE);
    if (!glide || from < 0.0f || (!g && !k->slide)) { v->pitch = v->pitch_tgt; v->gstep = 0.0f; return; }
    v->pitch = from;
    float blocks = gb_time_ms((float)(g ? g : 54)) * (0.001f * GB_SR / (float)GB_BLOCK), d = gb_absf(v->pitch_tgt - from);
    v->gstep = (g && !gb_pv(q, SP_GLMODE) ? 12.0f : d) / gb_maxf(blocks, 1.0f);
    if (v->gstep <= 0.0f) v->pitch = v->pitch_tgt;
}
/* a note on voice slot i: fresh (from silence) or a voice of the track played again (its level, phases kept) */
GB_SMALL static void voice_go(gb_sound *s, int i, int fresh, gb_owner o, int t, int note, float vel, int uni, float fine)
{
    gb_track *k = &s->trk[t];
    const gb_patch *p = &k->patch;
    gb_voice *v = &s->v[i];
    if (fresh) {
        memset(v, 0, sizeof *v);
        v->seed = mix32((s->next_age + 1u) * 0x9E3779B9u ^ (uint32_t)note * 0x85EBCA6Bu) | 1u;
        v->pitch = -1.0f;
    }
    v->state = V_ON; v->track = (uint8_t)t; v->note = (uint8_t)note; v->uni = (uint8_t)uni; v->eng = p->engine;
    v->owner = o; v->age = s->next_age++;
    v->vel = vel; v->fine = fine; v->penv = 1.0f; v->eg = EG_ATT;
    v->pitch_tgt = (float)note;
    float gn = (p->gain > 0.0f ? p->gain : 1.0f) * gb_dbx(0.5f * (float)gb_pv(p->p, SP_TRIM));
    v->pan_l = v->pan_r = 0.70710678f * gn;                            /* (a part is mono, as SLOOP's) */
    if (fresh) v->level = 1.0f;
    v->others = 0;
    for (int j = 0; j < GB_NVOICE; j++) if (j != i && s->v[j].state == V_ON && s->v[j].track == t) v->others = 1;
    if (track_voices(s, t) <= 1) ks_tick(k, 1);                        /* (LoVE) the first note: the knobs as they are */
    gb_engines[p->engine]->start(v, p, fresh);
}
/* the track's voice for unison index u that can be played again (not a tail), -1 none */
static int voice_of(const gb_sound *s, int t, int u)
{
    for (int i = 0; i < GB_NVOICE; i++) if ((s->v[i].state == V_ON || s->v[i].state == V_REL) && s->v[i].track == t && s->v[i].uni == u) return i;
    return -1;
}
static void peak_count(gb_sound *s) { int n = snd_voices(s); if ((uint32_t)n > s->voices_peak) s->voices_peak = (uint32_t)n; }

/* POLY (and the drums): a voice a note. The same note of the same owner again: its voice played again (a sound
 * with its own envelopes, or the drums: from silence, the old one in a tail) */
static void poly_on(gb_sound *s, gb_owner o, int t, int note, float vel)
{
    gb_track *k = &s->trk[t];
    const gb_patch *p = &k->patch;
    const gb_engine *e = gb_engines[p->engine];
    if (p->engine == ENG_DRUM) {                                       /* a choke group: the closed hat ends the open one, (LoVE) a sound its CHOKE group's */
        for (int i = 0; i < GB_NVOICE; i++)
            if (s->v[i].state != V_FREE && s->v[i].track == t && s->v[i].note != note && drum_cuts(p, note, s->v[i].note)) to_tail(s, i);
        if (drum_is_kick(note)) s->duck_pos = 0.0f;                    /* DUCK: the synth tracks pump from here */
    }
    int again = -1;
    for (int i = 0; i < GB_NVOICE; i++) {
        gb_voice *v = &s->v[i];
        if ((v->state == V_ON || v->state == V_REL) && v->track == t && v->note == note && v->owner == o && v->eng == p->engine) {
            /* (FM6: the same note again, held or in its release, goes on from its level, as on the DX7: from silence
             * each time a pad's release was chopped, then swelled again; under the ARP SOFT PAD was 25 dB down: HALO mute) */
            if (again < 0 && (!e->ownenv || p->engine == ENG_FM6)) again = i; else to_tail(s, i);
        }
    }
    /* (LoVE) the ARP on FM6: the next note's envelopes go on from the level of the track's last ARP note released (as a DX7
     * reassigns a voice). A pad with a slow attack (SOFT PAD) swells under a fast ARP, as the held chord does; each note from
     * silence never rose (30 times quieter, the twin's arpall). (Loup 2026-12-24) that note itself rings on, as the keys' do:
     * its place taken, it was cut in 2 ms and REL did nothing under the ARP */
    gb_voice from_v; int ring = 0;
    if ((o >> 8) == OWN_ARP && p->engine == ENG_FM6) {
        uint32_t best = 0xFFFFFFFFu;
        for (int i = 0; i < GB_NVOICE; i++) {
            const gb_voice *v = &s->v[i];
            if (v->state != V_REL || v->track != t || v->eng != ENG_FM6 || (v->owner >> 8) != OWN_ARP) continue;
            uint32_t a = s->next_age - v->age;
            if (a < best) { best = a; from_v = *v; ring = 1; }
        }
        if (ring && again >= 0) to_tail_soft(s, again);                /* (this note's last turn, further down in its release) */
        if (ring) again = -1;
    }
    if (again < 0) {                                                   /* the track's own limit */
        int limit = p->engine == ENG_FM6 ? GB_FM6_POLY : gb_clampi(p->poly, 1, GB_NVOICE);
        while (track_voices(s, t) + 1 > limit) {
            int old = least_missed(s, t, -1, -1);
            if (old < 0) break;
            to_tail_soft(s, old);
        }
    }
    int i = again >= 0 ? again : pick_slot(s, t, note);
    float from = again >= 0 ? s->v[i].pitch : k->last_pitch;
    if (again >= 0 && p->engine == ENG_FM6) { to_tail(s, i); fm6_again(&s->v[i]); }   /* (LoVE: a copy fades in 2 ms, the voice itself goes on from its level) */
    if (ring) { s->v[i] = from_v; fm6_again(&s->v[i]); }
    voice_go(s, i, again < 0 && !ring, o, t, note, vel, 0, 0.0f);
    glide_to(k, &s->v[i], from, gb_pv(p->p, SP_GLIDE) != 0 && p->engine != ENG_DRUM);
    k->last_pitch = (float)note;
    peak_count(s);
}

/* MONO / LEGATO / UNISON: one note (UNISON: on n voices, detuned across DETUNE). SLOOP's rules (SPEC-SON) */
static int uni_voices(const gb_patch *p) { return gb_vmode(p->p) == VM_UNISON ? gb_clampi(p->poly, 2, 8) : 1; }
GB_SMALL static void mono_play(gb_sound *s, gb_owner o, int t, int note, float vel, int retrig, int glide)
{
    gb_track *k = &s->trk[t];
    const gb_patch *p = &k->patch;
    int nv = uni_voices(p);
    for (int i = 0; i < GB_NVOICE; i++)                                /* voices of another mode, or past the count */
        if (s->v[i].state != V_FREE && s->v[i].state != V_KILL && s->v[i].track == t && (s->v[i].uni >= nv || s->v[i].eng != p->engine)) to_tail(s, i);
    float lvl = nv >= 8 ? vel * 0.36f : nv > 1 ? vel * 0.5f : vel;
    float det = (float)gb_pv(p->p, SP_DETUNE) * (56.0f / 889.0f / 4096.0f) * 17.312340f;   /* (ln 2 / 12: a ratio -> semitones) */
    for (int u = 0; u < nv; u++) {
        int kk = 2 * u - (nv - 1);
        if (nv > 1 && nv < 8) kk = kk * 7 / (nv - 1);                   /* fewer voices: the outer ones as wide */
        float fine = nv > 1 ? (float)kk * det : 0.0f;
        int i = voice_of(s, t, u);
        if (i >= 0 && retrig && gb_engines[p->engine]->ownenv == 2) { to_tail(s, i); i = -1; }   /* (a sample: from its start) */
        if (retrig || i < 0 || s->v[i].state != V_ON) {
            int fresh = i < 0;
            if (!fresh && nv == 1 && !glide && p->engine == ENG_FM6) { to_tail(s, i); fm6_again(&s->v[i]); }   /* (LoVE: as poly_on) */
            if (fresh) i = pick_slot(s, t, note);
            float from = fresh ? k->last_pitch : s->v[i].pitch;
            voice_go(s, i, fresh, o, t, note, lvl, u, fine);
            glide_to(k, &s->v[i], from, glide);
            const gb_engine *e = gb_engines[p->engine];
            if (fresh && u && nv > 1 && e->spread) e->spread(&s->v[i], mix32(s->v[i].seed * 0x2545F491u));
        } else {                                                       /* legato: the new pitch, the same envelope */
            gb_voice *v = &s->v[i];
            float from = v->pitch;
            v->note = (uint8_t)note; v->owner = o; v->pitch_tgt = (float)note;
            if (vel > v->vel && nv == 1) v->vel = vel;
            glide_to(k, v, from, glide);
        }
    }
    k->mono_cur = (int16_t)note;
    k->last_pitch = (float)note;
    peak_count(s);
}
static int mono_pick(const gb_track *k)
{
    if (!k->mono_n) return -1;
    int pr = gb_prio(k->patch.p), best = k->mono_n - 1;
    for (int i = 0; i < k->mono_n && pr != PR_LAST; i++)
        if ((pr == PR_LOW && k->mono_note[i] < k->mono_note[best]) || (pr == PR_HIGH && k->mono_note[i] > k->mono_note[best])) best = i;
    return best;
}
static void mono_drop(gb_track *k, int i)
{
    for (int j = i; j + 1 < k->mono_n; j++) { k->mono_note[j] = k->mono_note[j + 1]; k->mono_own[j] = k->mono_own[j + 1]; k->mono_vel[j] = k->mono_vel[j + 1]; }
    k->mono_n--;
}
static void release_voice(gb_sound *s, gb_voice *v)
{
    v->state = V_REL; v->eg = EG_REL;
    const gb_engine *e = gb_engines[v->eng];
    if (e->release && s->trk[v->track].patch.engine == v->eng) e->release(v, &s->trk[v->track].patch);   /* (another engine's patch: not its own to read) */
}
static int track_sounding(const gb_sound *s, int t)
{
    for (int i = 0; i < GB_NVOICE; i++) if (s->v[i].state == V_ON && s->v[i].track == t) return 1;
    return 0;
}
static void mono_off(gb_sound *s, gb_owner o, int t, int note)
{
    gb_track *k = &s->trk[t];
    int i = 0;
    while (i < k->mono_n && !(k->mono_note[i] == note && k->mono_own[i] == o)) i++;
    if (i == k->mono_n) return;
    mono_drop(k, i);
    if (note != k->mono_cur) return;
    int b = mono_pick(k);
    if (b >= 0) {                                                      /* back to a held note, legato */
        mono_play(s, k->mono_own[b], t, k->mono_note[b], k->mono_vel[b], 0, gb_pv(k->patch.p, SP_GLIDE) != 0);
        return;
    }
    for (int j = 0; j < GB_NVOICE; j++) if (s->v[j].state == V_ON && s->v[j].track == t) release_voice(s, &s->v[j]);
    k->mono_cur = -1;
}

GB_SMALL void snd_note_on(gb_sound *s, gb_owner o, int t, int note, float vel)
{
    if (t < 0 || t >= GB_NTRACK || note < 0 || note > 127) return;
    gb_track *k = &s->trk[t];
    const gb_patch *p = &k->patch;
    if (p->engine >= gb_nengines) return;
    vel = gb_clampf(vel, 0.0f, 1.25f);                                 /* (LoVE) 1.25: the sequencer's ACCENT (fw/main.c sq_on), kept for the engines (ACID) */
    s->vis_hit[t]++; s->vis_vel[t] = (uint8_t)(vel * 127.0f); s->vis_note[t] = (uint8_t)note;
    if (p->engine == ENG_DRUM && drum_is_kick(note)) s->vis_kick++;
    if (!track_sounding(s, t)) {                                       /* a fresh phrase: the LFO's TRIG and FADE */
        if (!gb_pv(p->p, SP_LTRIG)) k->lfo_ph = (uint32_t)gb_pv(p->p, SP_LPHASE) << 25;
        k->lfo_fade = gb_pv(p->p, SP_LFADE) ? 0.0f : 1.0f;
    }
    int mode = gb_vmode(p->p);
    if (p->engine == ENG_DRUM || mode == VM_POLY) { k->mono_n = 0; k->mono_cur = -1; poly_on(s, o, t, note, vel); return; }
    int sounding = k->mono_cur >= 0 && track_sounding(s, t);
    for (int i = 0; i < k->mono_n; i++) if (k->mono_note[i] == note && k->mono_own[i] == o) { mono_drop(k, i); break; }
    if (k->mono_n == GB_MONO_HELD) mono_drop(k, 0);                    /* (the oldest forgotten) */
    k->mono_note[k->mono_n] = (uint8_t)note; k->mono_own[k->mono_n] = o; k->mono_vel[k->mono_n] = vel; k->mono_n++;
    int b = mono_pick(k);
    if (sounding && k->mono_note[b] == k->mono_cur && b != k->mono_n - 1) return;   /* LOW / HIGH: this key does not win */
    int gl = gb_pv(p->p, SP_GLIDE) != 0 || k->slide;
    if (mode == VM_MONO) mono_play(s, k->mono_own[b], t, k->mono_note[b], k->mono_vel[b], 1, gl);
    else mono_play(s, k->mono_own[b], t, k->mono_note[b], k->mono_vel[b], !sounding, sounding && gl);
}
void snd_slide(gb_sound *s, int t, int on) { if (t >= 0 && t < GB_NTRACK) s->trk[t].slide = (uint8_t)(on != 0); }

GB_SMALL void snd_note_off(gb_sound *s, gb_owner o, int t, int note)
{
    if (t < 0 || t >= GB_NTRACK) return;
    gb_track *k = &s->trk[t];
    if (k->mono_n || k->mono_cur >= 0) mono_off(s, o, t, note);
    for (int i = 0; i < GB_NVOICE; i++) {
        gb_voice *v = &s->v[i];
        if (v->state == V_ON && v->owner == o && v->track == t && v->note == note && !(k->mono_cur == note && k->mono_n)) release_voice(s, v);
    }
}
GB_SMALL void snd_owner_off(gb_sound *s, gb_owner o)
{
    for (int t = 0; t < GB_NTRACK; t++) {                              /* MONO / LEGATO: its held notes forgotten */
        gb_track *k = &s->trk[t];
        for (int i = k->mono_n - 1; i >= 0; i--) if (k->mono_own[i] == o) mono_drop(k, i);
        if (k->mono_cur >= 0 && !k->mono_n) k->mono_cur = -1;
    }
    for (int i = 0; i < GB_NVOICE; i++) {
        gb_voice *v = &s->v[i];
        if (v->state == V_ON && v->owner == o) release_voice(s, v);
    }
}
int snd_shed(gb_sound *s)
{
    int best = least_missed(s, -1, -1, -1);
    if (best < 0) return 0;
    to_tail_in(s, best, s->v[best].eng == ENG_DRUM || s->v[best].eng == ENG_ACID ? GB_KILL_FRAMES : GB_KILL_MID);
    s->shed++;
    return 1;
}
GB_SMALL void snd_guard(gb_sound *s, uint32_t pct, int floor)
{
    if (pct > 85u) {
        int n = snd_voices(s), soft = 0;
        s->guard_calm = 0;
        for (int j = GB_NVOICE; j < GB_NVOICE + GB_NTAIL; j++) {          /* (from the level it has: no step) */
            gb_voice *v = &s->v[j];
            if (v->state == V_KILL && v->kill > GB_KILL_MID) { v->kfade = (int16_t)(GB_KILL_MID * v->kfade / v->kill); v->kill = GB_KILL_MID; soft = 1; }
        }
        if (soft && pct <= 100u) return;                                 /* (no half late yet: that may do) */
        snd_shed(s);
        s->voice_cap = n - 1 > floor ? n - 1 : floor;
    } else if (s->voice_cap && pct < 72u && ++s->guard_calm >= 64u) {     /* (a voice costs some 3 %: at 55 %, a project that runs at 60 kept the budget of its worst moment for good) */
        s->guard_calm = 0;
        if (++s->voice_cap >= GB_NVOICE) s->voice_cap = 0;
    }
}
void snd_kill(gb_sound *s)                                /* every voice silent at once (a sample slot rewritten) */
{
    for (int i = 0; i < GB_NVOICE; i++) s->v[i].state = V_FREE;
    for (int t = 0; t < GB_NTRACK; t++) { s->trk[t].mono_n = 0; s->trk[t].mono_cur = -1; }
}
void snd_all_off(gb_sound *s)
{
    for (int i = 0; i < GB_NVOICE; i++) if (s->v[i].state != V_FREE) to_tail(s, i);
    for (int t = 0; t < GB_NTRACK; t++) { s->trk[t].mono_n = 0; s->trk[t].mono_cur = -1; }
}

/* ---------------------------------------------------------------- the block
 * In two halves, so that two cores can share it: one renders a part of the voices (snd_split: by their cost)
 * (snd_render_voices) into a bus of track buffers, each core its own bus and its own voices; snd_mix (one core) adds the other bus's
 * tracks in, then the strips, the effects, the master and the output, and makes the tracks' parts for the next
 * block. No voice is touched by two cores, and the notes change only between blocks. snd_render is the one-core block. */
static gb_bus bus0;
uint32_t gb_blocks;

/* the amplitude envelope over a block, a value a frame into eb (runs of one stage, no test a frame) */
GB_HOT static void env_run(gb_voice *v, const gb_track *k, float *eb)
{
    int n = 0;
    float e = v->env;
    while (n < GB_BLOCK) {
        switch (v->eg) {
        case EG_ATT: {
            float inc = k->att_inc;
            int run = (int)((1.0f - e) / inc) + 1, end = n + run < GB_BLOCK ? n + run : GB_BLOCK;
            for (; n < end; n++) { e += inc; eb[n] = e < 1.0f ? e : 1.0f; }
            if (e >= 1.0f) { e = 1.0f; v->eg = EG_DEC; }
            break; }
        case EG_DEC: {
            float kk = k->dec_k, su = k->sus;
            GB_UNROLL4
            for (; n < GB_BLOCK; n++) { e = su + (e - su) * kk; eb[n] = e; }
            /* (3.1.8: AT the sustain once within -120 dB of it. With SUS at 0, a pluck held went on falling into the
             * denormals for as long as the key stayed down: tests/denorm_test.c) */
            { float d = e - su; if (d < 1e-6f && d > -1e-6f) e = su; }
            break; }
        case EG_REL: {
            float kk = k->rel_k;
            GB_UNROLL4
            for (; n < GB_BLOCK; n++) { e *= kk; eb[n] = e; }
            if (e < (1.0f / 4096.0f)) { e = 0.0f; v->eg = EG_IDLE; }
            break; }
        default: for (; n < GB_BLOCK; n++) eb[n] = 0.0f; e = 0.0f; break;
        }
    }
    v->env = e;
}

/* (LoVE) which core renders which voice, before the two start: by what each costs (instructions a block, measured on
 * the twin: an ACID voice is 2.6 HALO voices), the next to the core with less so far; every LXR hit on the second
 * (its engines share their state). One voice in two, as before, left a core with the ACID and the drums */
GB_HOT void snd_split(gb_sound *s)
{
    static const uint8_t COST[ENG_N] = { [ENG_FM6] = 10, [ENG_DRUM] = 14, [ENG_SAMPLE] = 6, [ENG_SLICE] = 6, [ENG_ACID] = 33 };
    uint32_t c0 = 0, c1 = 0; uint64_t m = 0;
    for (int i = 0; i < GB_NVOICE + GB_NTAIL; i++) {
        const gb_voice *v = &s->v[i];
        if (v->state != V_FREE && v->eng == ENG_DRUM && v->s.dlxr.smp == 3) { m |= 1ull << i; c1 += COST[ENG_DRUM]; }
    }
    for (int i = 0; i < GB_NVOICE + GB_NTAIL; i++) {
        const gb_voice *v = &s->v[i];
        if (v->state == V_FREE || ((m >> i) & 1u)) continue;
        uint32_t c = v->eng < ENG_N ? COST[v->eng] : 12u;
        if (c1 < c0) { m |= 1ull << i; c1 += c; } else c0 += c;
    }
    s->vpart = m;
}
GB_HOT void snd_render_voices(gb_sound *s, gb_bus *b, int part, int nparts)
{
    float vb[GB_BLOCK], eb[GB_BLOCK];
    uint32_t live = 0;                                                 /* the tracks a voice wrote into this block */
    const volatile uint32_t *clk = gb_clock; uint32_t *ct = s->vcost[part & 1], tp = clk ? *clk : 0u, last = GB_NTRACK;
    for (int t = 0; t < GB_NTRACK; t++) b->pk[t] = 0.0f;
    const float pfall = 0.9653f;                                       /* the pitch envelope a block: e^(-64 / (40.3 ms x 44.1)) */
    for (int i = 0; i < GB_NVOICE + GB_NTAIL; i++) {
        gb_voice *v = &s->v[i];
        if (v->state == V_FREE) continue;
        if (nparts > 1 && (int)((s->vpart >> i) & 1u) != part) continue;   /* (snd_split) */
        if (clk) { uint32_t now = *clk; ct[last] += now - tp; tp = now; last = v->track; }   /* (the time since: the voice before's) */
        const gb_track *k = &s->trk[v->track];
        const gb_patch *p = &k->patch;
        const gb_engine *e = gb_engines[v->eng];
        gb_patch vp;
        if (p->engine != v->eng) {           /* the track's sound changed engine under this voice (3.1.2): read with its
                                              * own engine's ranges (another's would index past its tables), and out
                                              * in a short fade */
            vp = *p; vp.engine = v->eng; p = &vp;
            if (v->state != V_KILL) { v->state = V_KILL; v->kill = v->kfade = GB_KILL_FRAMES; }
        }
        const float *q = p->p;
        if (v->pitch != v->pitch_tgt) {                                 /* the glide, a block at a time */
            float d = v->pitch_tgt - v->pitch;
            v->pitch = gb_absf(d) <= v->gstep || v->gstep <= 0.0f ? v->pitch_tgt : v->pitch + (d > 0.0f ? v->gstep : -v->gstep);
        }
        gb_mod m;
        float penv = v->penv, w = k->wheel, lfo = k->lfo * w;   /* (LoVE) the mod wheel doses the LFO */
        v->penv = gb_flush(penv * pfall);
        m.env0 = v->env;
        int own = e->ownenv == 1;
        if (!own) env_run(v, k, eb);
        m.env1 = own ? 0.0f : v->env;
        if (!own && v->eg == EG_DEC && v->env < 1e-6f && m.env0 < 1e-6f && k->sus <= 0.0f) {   /* held at a silent sustain */
            v->level = 0.0f;
            if (v->state == V_KILL) { v->kill = (int16_t)(v->kill > GB_BLOCK ? v->kill - GB_BLOCK : 0); if (!v->kill) v->state = V_FREE; }
            continue;
        }
        m.lfo = lfo;
        const float *ks = k->ks;
        float kx[8];
        if (p == &vp) { for (int j = 0; j < 8; j++) kx[j] = (float)gb_ev(p, j); m.ke = kx; }   /* (its own engine's) */
        else m.ke = ks;
        m.pitch = v->pitch + v->fine + k->bend + 0.1875f * (lfo * ks[KS_LPIT] + penv * ks[KS_EPIT]);
        m.dt = gb_minf(gb_note_hz(m.pitch) * GB_ISR, 0.45f);
        float ef = ks[KS_EFLT] + (v->vel > (110.0f / 127.0f) ? 24.0f : 0.0f);
        m.cut0 = k->lfo_prev * w * ks[KS_LFLT] + (own ? 0.0f : m.env0) * ef;   /* (LoVE: the LFO's too, from the block's start) */
        m.cut = lfo * ks[KS_LFLT] + m.env1 * ef;
        m.shape = 64.0f + lfo * ks[KS_LSHP] + m.env1 * ks[KS_ESHP];
        int alive = e->render(v, p, &m, vb);                         /* (render writes every frame of vb) */
        float la = ks[KS_LAMP] * w * (1.0f / 127.0f);
        if (la > 0.0f && (!own || p->engine == ENG_FM6)) {              /* LFO > AMP (LoVE, Loup: HALO too; ACID's is its FM), a ramp over the block: no steps */
            float up = 0.0f; if (!gb_pv(q, SP_LPOL)) { la *= 0.5f; up = 1.0f; }   /* (-1..1, or 0..1) */
            float g = 1.0f - (k->lfo_prev + up) * la, dg = (k->lfo_prev - k->lfo) * la * (1.0f / GB_BLOCK);
            for (int n = 0; n < GB_BLOCK; n++) { vb[n] *= g; g += dg; }
        }
        if (!own) {                                                    /* the amplitude: envelope x velocity */
            float g = v->vel;
            if (v->flat) {                                             /* the engine's volume: the ADSR gates */
                GB_UNROLL4
                for (int n = 0; n < GB_BLOCK; n++) vb[n] *= g;
                if (v->eg == EG_REL) alive = alive && v->env > 0.01f;
                else { v->env = 1.0f; v->eg = EG_DEC; }
            } else {
                GB_UNROLL4
                for (int n = 0; n < GB_BLOCK; n++) vb[n] *= eb[n] * g;
                alive = v->eg != EG_IDLE;
            }
        }
        if (v->state == V_KILL) {                                       /* the tail's fade (G2) */
            float dg = 1.0f / (float)v->kfade, g = (float)v->kill * dg;
            GB_UNROLL4
            for (int n = 0; n < GB_BLOCK; n++) { vb[n] *= g; g -= dg; g = g > 0.0f ? g : 0.0f; }
            v->kill = (int16_t)(v->kill > GB_BLOCK ? v->kill - GB_BLOCK : 0);
            if (v->kill == 0) alive = 0;
        }
        float *l = b->l[v->track], *r = b->r[v->track], pl = v->pan_l, pr = v->pan_r, pk = 0.0f;
        if (!(live & (1u << v->track))) {                               /* the first voice of its track writes */
            live |= 1u << v->track;
            GB_UNROLL4
            for (int n = 0; n < GB_BLOCK; n++) { float x = vb[n]; l[n] = x * pl; r[n] = x * pr; float a = gb_absf(x); pk = a > pk ? a : pk; }
        } else {
            GB_UNROLL4
            for (int n = 0; n < GB_BLOCK; n++) { float x = vb[n]; l[n] += x * pl; r[n] += x * pr; float a = gb_absf(x); pk = a > pk ? a : pk; }
        }
        v->level = pk; b->pk[v->track] += pk;
        if (!alive) v->state = V_FREE;
    }
    if (clk) ct[last] += *clk - tp;
    b->live = live;
}

GB_HOT void snd_render(gb_sound *s, int32_t *out)
{
    snd_render_voices(s, &bus0, 0, 1);
    snd_mix(s, &bus0, 0, out);
}

/* DIST (SPEC-SON): a low cut, a gain of 1x .. 8x (exponential), an asymmetric soft clip.
 * (LoVE) and the DC the asymmetric clip makes, taken off after it (one pole, ~14 Hz, as the inserts do: trackfx.c).
 * Taking c0 off removes the bias' offset in silence only: a loud note shifts the mean (measured on a 100 Hz sine:
 * -20 to -25 dB under its peak at DRIVE 96..127), a slow thump at each note that ate the limiter's room.
 * (LoVE) the clip with first-order antiderivative anti-aliasing (ADAA): the mean of the curve between two inputs,
 * (F(x) - F(x')) / (x - x'), in place of the curve at x. Measured on a 6 kHz sine, DRIVE 96..127: the aliases
 * 10 dB lower (-14..-17 dB -> -24..-27 dB under the harmonics), for a divide a sample; half a sample later */
GB_INLINE float dist_q(float a, float b)              /* the curve's mean between a and b, both in [-1.5, 1.5] */
{
    /* (F(a) - F(b)) / (a - b) worked out: (a + b) / 2 - (a + b)(a^2 + b^2) / 27, no divide and no cancellation
     * when a is near b (a divide there loses the float's digits: -70 dB of noise) */
    float sm = a + b;
    return 0.5f * sm - sm * (a * a + b * b) * (1.0f / 27.0f);
}
__attribute__((noinline)) GB_SMALL static float dist_knee(float x, float p)
{
    /* across a knee: the mean over each piece (-1 below, the curve, +1 above), weighted by its length; every
     * length >= 0, so nothing cancels however near the knee the two inputs are */
    float lo = gb_minf(x, p), hi = gb_maxf(x, p), sum = 0.0f, len = 0.0f;
    if (lo < -1.5f) { float l = gb_minf(hi, -1.5f) - lo; sum -= l; len += l; }
    float a = gb_maxf(lo, -1.5f), b = gb_minf(hi, 1.5f);
    if (b > a) { float l = b - a; sum += l * dist_q(a, b); len += l; }
    if (hi > 1.5f) { float l = hi - gb_maxf(lo, 1.5f); sum += l; len += l; }
    return len > 0.0f ? sum / len : gb_softclip(x);
}
GB_INLINE float dist_adaa(float x, float *xp)
{
    float p = *xp;
    *xp = x;
    if (gb_absf(x) <= 1.5f && gb_absf(p) <= 1.5f) return dist_q(x, p);
    if (x > 1.5f && p > 1.5f) return 1.0f;
    if (x < -1.5f && p < -1.5f) return -1.0f;
    return dist_knee(x, p);
}
/* (LoVE, Loup 2026-12-26: "un peu de la bouillie") DIST, on every track, PULSE too. What made it a mush: the whole sound into one
 * curve, so the lows chopped the rest. Now the lows go round it, clean (less and less as it goes up, `keep` left at the top),
 * the rest is brightened, driven, then dulled again. A type is a row: */
typedef struct { float low, keep, pf, pre, db, bias, db2, lp, ref, trim; } dst_type;
static const dst_type DST[GB_DST_N] = {
    /* the lows' pole, what is left of them; the highs' pole, their push; the gain at the top (dB), the bias, the second
     * stage's gain (dB); the tone (Hz); the level its loudness is held at, a trim at the top (dB) */
    [GB_DST_TAPE] = { 0.0085f, 0.5f, 0.35f, 1.2f, 24.0f, 0.04f, 0.0f,  9000.0f, 0.12f, 2.0f },   /* round: the highs give way first */
    [GB_DST_TUBE] = { 0.0140f, 0.4f, 0.20f, 0.5f, 30.0f, 0.45f, 0.0f, 11000.0f, 0.12f, 1.0f },   /* warm, lopsided: the octave above */
    [GB_DST_AMP]  = { 0.0420f, 0.4f, 0.10f, 0.8f, 30.0f, 0.20f, 9.0f,  4800.0f, 0.12f, 0.0f },   /* two stages into a speaker: the middle */
    [GB_DST_FUZZ] = { 0.0200f, 0.3f, 0.10f, 0.6f, 40.0f, 0.30f, 14.0f, 8000.0f, 0.12f, 0.5f },   /* nearly a square */
};
/* one value through a type at DST v (0..127), for the screen's picture (in the flash window) */
__attribute__((section(".xtext.dist"), noinline)) GB_SMALL float dist_curve(int type, float v, float x)
{
    const dst_type *d = &DST[type]; float n = v * (1.0f / 127.0f), b = d->bias * n, y = gb_softclip(x * gb_exp2(d->db * n * (1.5f - 0.5f * n) * 0.16609640f) + b);
    return d->db2 > 0.0f ? gb_softclip(y * gb_exp2(d->db2 * n * 0.16609640f) - b) : y;
}
GB_HOT __attribute__((noinline)) static void dist_side(const dst_type *d, float *x, float *st, const float *c)
{
    const float keep = c[0], g = c[1], bias = c[2], g2 = c[3], o = c[4], k = c[5], w1 = c[7]; float w = c[6];
    float lo = st[0], e = st[1], p1 = st[2], p2 = st[3], dc = st[4], y1 = st[5], y2 = st[6];
    for (int n = 0; n < GB_BLOCK; n++) {
        float v = x[n] + GB_BIAS;
        lo += (v - lo) * d->low;
        float q = lo * keep, u = v - q;
        e += (u - e) * d->pf;
        float y = dist_adaa((u + (u - e) * d->pre) * g + bias, &p1);
        if (g2 > 0.0f) y = dist_adaa(y * g2 - bias, &p2);
        dc += (y - dc) * (1.0f / 512.0f);
        y1 += ((y - dc) * o - y1) * k; y2 += (y1 - y2) * k;
        w += w1;
        x[n] += (q + y2 - x[n]) * w;
    }
    st[0] = gb_flush(lo); st[1] = gb_flush(e); st[2] = p1; st[3] = p2; st[4] = gb_flush(dc); st[5] = gb_flush(y1); st[6] = gb_flush(y2);
}
__attribute__((noinline)) GB_SMALL static void dist_block(gb_track *t, float *l, float *r, float v)
{
    if (t->dst_type != t->dst_cur && t->dst_w <= 0.0f) { t->dst_cur = t->dst_type < GB_DST_N ? t->dst_type : 0; memset(t->dist_st, 0, sizeof t->dist_st); t->dst_k = 0.0f; }
    const dst_type *d = &DST[t->dst_cur];
    float n = v * (1.0f / 127.0f), g = gb_dbx(d->db * n * (1.5f - 0.5f * n));
    /* what is heard of it: MIX, all of it from DRIVE 8 up; another type: down to nothing first */
    float w = t->dst_type != t->dst_cur ? 0.0f : (float)t->dst_mix * (1.0f / 127.0f) * gb_minf(v * 0.125f, 1.0f), dw = gb_clampf(w - t->dst_w, -0.1f, 0.1f);
    float hz = gb_minf(d->lp * gb_exp2(((float)t->dst_tone - 64.0f) * (1.0f / 24.0f)), 18000.0f);
    float k = 1.0f - gb_exp2(-GB_TWO_PI * 1.442695f * GB_ISR * hz);
    t->dst_k = t->dst_k <= 0.0f ? k : t->dst_k + (k - t->dst_k) * 0.135f;
    float g2 = d->db2 > 0.0f ? gb_dbx(d->db2 * n) : 0.0f, ref = gb_softclip(d->ref * g);
    if (g2 > 0.0f) ref = gb_softclip(ref * g2);
    float c[8] = { 1.0f - (1.0f - d->keep) * n, g, d->bias * n, g2, gb_softclip(d->ref) / ref * gb_dbx(d->trim * n), t->dst_k, t->dst_w, dw * (1.0f / GB_BLOCK) };
    /* (a track in mono, ACID, most of DUST: one side worked out, the other the same) */
    float *st = t->dist_st, df = 0.0f; int mono = 1;
    for (int i = 0; i < 7; i++) df = gb_maxf(df, gb_absf(st[i] - st[7 + i]));
    if (df > 1e-5f) mono = 0;
    for (int i = 0; mono && i < GB_BLOCK; i++) if (l[i] != r[i]) mono = 0;
    dist_side(d, l, st, c);
    if (mono) { memcpy(r, l, sizeof(float) * GB_BLOCK); memcpy(st + 7, st, sizeof(float) * 7); } else dist_side(d, r, st + 7, c);
    t->dst_w = gb_absf(w - t->dst_w - dw) < 1e-6f ? w : t->dst_w + dw;
}
static float duck_gain(const gb_sound *s, float pos)
{
    if (s->duck <= 0.0f) return 1.0f;
    float len = gb_maxf(s->beat * (s->duck_len == 0 ? 0.25f : s->duck_len == 2 ? 1.0f : 0.5f), 1000.0f);   /* a 1/16, 1/8, 1/4 */
    if (pos >= len) return 1.0f;
    float x = 1.0f - pos / len, att = pos < 88.0f ? pos * (1.0f / 88.0f) : 1.0f;   /* (2 ms down: no click) */
    return 1.0f - 0.85f * s->duck * x * x * att;
}
/* SPEAKER (HOME > AUDIO, with the low cut, 3.1.3): a drum track's lows, which the FM-1's small speaker cannot play
 * (an 808 kick: 50 Hz), carried up as their harmonics: the low band (two poles at 140 Hz) rectified and softly
 * limited (its 2nd, 4th... harmonics), its own lows taken out (two poles at 120 Hz), added. The kick is heard again
 * on the speaker, ~10 dB more there (Sam, 11 nov.: "on n'entend quasiment pas le drum") */
static float spk_st[GB_NTRACK][4];
static void drum_speaker(float *l, float *r, float *st)
{
    float l1 = st[0], l2 = st[1], h1 = st[2], h2 = st[3];
    for (int n = 0; n < GB_BLOCK; n++) {
        float m = 0.5f * (l[n] + r[n]);
        l1 += 0.0197f * (m - l1); l2 += 0.0197f * (l1 - l2);
        float x = 2.0f * gb_absf(l2), hh = 0.5f * x / (1.0f + x);
        h1 += 0.0170f * (hh - h1); h2 += 0.0170f * (h1 - h2);
        float e = 5.0f * (hh - h2);
        l[n] += e; r[n] += e;
    }
    st[0] = gb_flush(l1); st[1] = gb_flush(l2); st[2] = gb_flush(h1); st[3] = gb_flush(h2);
}

/* (LoVE) the master's lows in mono: below ~120 Hz the side (l - r) is taken off (one pole), so the kick and the bass
 * stay one in a mono speaker or a club's system, and a wide chorus cannot cancel them */
static void mono_lows(float *l, float *r, float *st)
{
    float lp = *st;
    for (int n = 0; n < GB_BLOCK; n++) {
        float m = 0.5f * (l[n] + r[n]), sd = 0.5f * (l[n] - r[n]);
        lp += (sd - lp) * 0.0170f;                                     /* (~120 Hz) */
        sd -= lp;
        l[n] = m + sd; r[n] = m - sd;
    }
    *st = gb_flush(lp);
}
/* (LoVE) the master's colour (the groovebox lessons: an Elektron's master overdrive, a mastering tilt): TILT and LOW
 * as two one-pole splits (the parts weighted, the sum flat at 0), then DRIVE: the DIST's curve, symmetric, with its
 * antiderivative anti-aliasing, mixed in as it grows (no step from off), up to +18 dB in, gain^-0.75 out: a mix
 * peaking near -10 dBFS keeps its loudness (measured on a saw: 0 dB rms), a quieter one comes up, a louder one down.
 * The three values glide (~7 ms a block, then exactly on); all at 0 and settled: nothing runs */
__attribute__((noinline)) GB_SMALL static void color_block(gb_sound *s, float *l, float *r)
{
    const float tg[3] = { gb_clampf(s->tilt, -1.0f, 1.0f), gb_clampf(s->lowsh, -1.0f, 1.0f), gb_clampf(s->odrive, 0.0f, 1.0f) };
    float *v = s->col_v;
    int on = 0;
    for (int i = 0; i < 3; i++) {
        float d = tg[i] - v[i];
        on |= v[i] != 0.0f;
        v[i] = gb_absf(d) < 1e-4f ? tg[i] : v[i] + d * 0.135f;
        on |= v[i] != 0.0f;
    }
    if (!on) { s->col_st[0] = s->col_st[1] = s->col_st[2] = s->col_st[3] = 0.0f; s->od_x[0] = s->od_x[1] = 0.0f; return; }
    /* the gains for this block (the values glide a block at a time: steps of a fraction of a dB) */
    float lo = gb_dbx(-6.0f * v[0]), hi = gb_dbx(6.0f * v[0]), sh = gb_dbx(6.0f * v[1]) - 1.0f;
    float g = gb_dbx(18.0f * v[2]), mk = gb_dbx(-13.5f * v[2]), w = gb_minf(v[2] * 8.0f, 1.0f);
    for (int ch = 0; ch < 2; ch++) {
        float *x = ch ? r : l, tp = s->col_st[ch], sp = s->col_st[2 + ch], xp = s->od_x[ch];
        for (int n = 0; n < GB_BLOCK; n++) {
            float y = x[n];
            tp += (y - tp) * 0.1077f;                                  /* (~800 Hz) */
            y = tp * lo + (y - tp) * hi;
            sp += (y - sp) * 0.01415f;                                 /* (~100 Hz) */
            y += sp * sh;
            if (w > 0.0f) {                                            /* the curve's mean between two inputs (ADAA) */
                float u = y * g, p = xp, z;
                xp = u;
                if (gb_absf(u) <= 1.5f && gb_absf(p) <= 1.5f) z = dist_q(u, p);
                else if (u > 1.5f && p > 1.5f) z = 1.0f;
                else if (u < -1.5f && p < -1.5f) z = -1.0f;
                else z = gb_softclip(0.5f * (u + p));                  /* (across the knee: rare, the middle's value) */
                y += (z * mk - y) * w;
            }
            x[n] = y;
        }
        s->col_st[ch] = gb_flush(tp); s->col_st[2 + ch] = gb_flush(sp); s->od_x[ch] = w > 0.0f ? xp : 0.0f;
    }
}
/* (LoVE) the reverb's and the chorus's sends cut below ~150 Hz (one pole): the kick and the bass do not fill them.
 * Each result goes through + GB_BIAS - GB_BIAS: what is far below hearing (under ~1e-25) becomes an exact 0, with no
 * operation on a denormal on the way; a send's last trace no longer reaches the reverb's input as one (the twin's
 * monkey, TWIN_DENORM=1: fx.c reverb_block, its input) */
#define ACID_CHO 1.8f                 /* (LoVE, Loup: CHO barely heard on the bass, whose lows it leaves alone) */
static void send_lowcut(float *rl, float *rr, float *cl, float *st, int cho)
{
    float a = st[0], b = st[1], c = st[2];
    for (int n = 0; n < GB_BLOCK; n++) {
        a += (rl[n] - a) * 0.0211f; rl[n] = ((rl[n] - a) + GB_BIAS) - GB_BIAS;
        b += (rr[n] - b) * 0.0211f; rr[n] = ((rr[n] - b) + GB_BIAS) - GB_BIAS;
    }
    if (cho) for (int n = 0; n < GB_BLOCK; n++) { c += (cl[n] - c) * 0.0211f; cl[n] = ((cl[n] - c) + GB_BIAS) - GB_BIAS; }
    st[0] = gb_flush(a); st[1] = gb_flush(b); st[2] = gb_flush(c);
}
/* (LoVE) GLUE: a bus compressor on the tracks' dry mix, before the effects and the limiter. Its detector hears every
 * track (the excluded ones too: the kick drives it, as on a Digitakt II); its gain falls on the others only, then the
 * excluded are added back untouched. 2:1, attack ~10 ms, release ~100 ms (the envelope a sample, the gain a block),
 * threshold 0 .. -24 dBFS with the amount, half the reduction made up. Off (0): returns before anything */
static void glue_block(gb_sound *s, float *ml, float *mr, const float *xl, const float *xr, int x_any)
{
    float env = s->glue_env, pk = 0.0f;
    const float att = 0.0023f, rel = 0.00023f;                         /* (10 ms, 100 ms at 44.1 kHz) */
    for (int n = 0; n < GB_BLOCK; n++) {
        float a = gb_maxf(gb_absf(ml[n] + xl[n]), gb_absf(mr[n] + xr[n]));
        env += (a - env) * (a > env ? att : rel);
        if (env > pk) pk = env;
    }
    s->glue_env = gb_flush(env);
    float want = 1.0f;
    if (s->glue > 0.0f && pk > 1e-5f) {
        float thr_db = -24.0f * s->glue, lv_db = 6.0206f * fm_log2f(pk), over = lv_db - thr_db;
        float db = 6.0f * s->glue - (over > 0.0f ? 0.5f * over : 0.0f);          /* 2:1, then +6 dB at full made up */
        want = gb_exp2(db * (1.0f / 6.0206f));
    }
    float g0 = s->glue_gain, g1 = g0 + (want - g0) * 0.5f, dg = (g1 - g0) * (1.0f / GB_BLOCK);
    for (int n = 0; n < GB_BLOCK; n++) { g0 += dg; ml[n] *= g0; mr[n] *= g0; }
    s->glue_gain = g1;
    if (x_any) for (int n = 0; n < GB_BLOCK; n++) { ml[n] += xl[n]; mr[n] += xr[n]; }
}

/* a track's own parts, in place, before its level, pan and sends (snd_mix): runs[t] whether it goes on to them */
GB_HOT __attribute__((noinline)) static void strip_pre(gb_sound *s, gb_bus *b, const gb_bus *other, uint32_t live, int t, uint8_t *runs)
{
    gb_track *k = &s->trk[t];
    float *tl = b->l[t], *tr = b->r[t];
    if (other && ((other->live >> t) & 1u)) {                          /* the other core's voices into ours */
        const float *ol = other->l[t], *or_ = other->r[t];
        if ((b->live >> t) & 1u) {
            for (int n = 0; n < GB_BLOCK; n++) { tl[n] += ol[n]; tr[n] += or_[n]; }
        } else {
            for (int n = 0; n < GB_BLOCK; n++) { tl[n] = ol[n]; tr[n] = or_[n]; }
        }
    }
    float sf = sm_step(&k->filt), su = sm_step(&k->lcut);
    int run = (live >> t) & 1u;
    /* 3.1.8: voices that sound, but below anything heard (-180 dB: a sample ended and held, its filter settled): the
     * track gets silence, not their trace. A trace so small, kept up for as long as the key, took the track's
     * filter and its distortion into the denormals at every sample (tests/denorm_test.c, the twin's monkey). */
    if (run && b->pk[t] + (other ? other->pk[t] : 0.0f) < GB_TINY) for (int n = 0; n < GB_BLOCK; n++) tl[n] = tr[n] = 0.0f;
    if (run) k->fx_tail = gb_pv(k->patch.p, SP_ITYPE) ? 64 : 0;
    else if (k->fx_tail || tfx_busy(s, t)) {                           /* no voice: the SLICER's repeat, the INSERT's tail */
        if (k->fx_tail) k->fx_tail--;
        for (int n = 0; n < GB_BLOCK; n++) tl[n] = tr[n] = 0.0f;
        run = 1;
    } else tfx_slicer(s, t, 0, 0);                                     /* (the clock only) */
    if (run) {
        float dv = k->ks[KS_DIST];
        tfx_slicer(s, t, tl, tr);
        if (dv > 0.0f || k->dst_w > 0.0f) dist_block(k, tl, tr, dv);
        tfx_insert(s, t, tl, tr);
        if (gb_absf(k->filt.cur + sf * GB_BLOCK) > 1e-4f) gb_svf_dj(tl, tr, k->filt.cur + sf * GB_BLOCK, k->filt_st, s->flt_q);
        if (k->lcut.cur + su * GB_BLOCK > 1e-4f) gb_svf_dj(tl, tr, k->lcut.cur + su * GB_BLOCK, k->lcut_st, s->flt_q);
        if (s->lowcut && k->patch.engine == ENG_DRUM) drum_speaker(tl, tr, spk_st[t]);
    }
    runs[t] = (uint8_t)run;
}
typedef struct { gb_sound *s; gb_bus *b; const gb_bus *other; uint32_t live, mask; uint8_t *runs; } strip_job;
static void strip_job_run(void *a)
{
    strip_job *j = a;
    for (int t = 0; t < GB_NTRACK; t++) if ((j->mask >> t) & 1u) strip_pre(j->s, j->b, j->other, j->live, t, j->runs);
}
GB_HOT void snd_mix(gb_sound *s, gb_bus *b, const gb_bus *other, int32_t *out)
{
    uint32_t live = b->live | (other ? other->live : 0u);
    /* (LoVE) the tracks' own parts (the other core's voices added, SLICER DIST INSERT FILTER LO CUT), each in place:
     * some on the second core while this one does the others (snd_split's way, by their cost), never a track that
     * takes a shared buffer (tfx_pooled: those stay here, in their order). The same samples to the bit */
    uint8_t runs[GB_NTRACK];
    static strip_job sj;                                               /* (read by the other core: not on a stack) */
    sj.s = s; sj.b = b; sj.other = other; sj.live = live; sj.runs = runs; sj.mask = 0;
    if (other && gb_par_run) {
        uint32_t c0 = 0, c1 = 0;
        for (int t = 0; t < GB_NTRACK; t++) {
            const gb_track *k = &s->trk[t];
            if (!((live >> t) & 1u) && !k->fx_tail && !tfx_busy(s, t)) continue;
            uint32_t c = 1u + (k->ks[KS_DIST] > 0.0f ? 3u : 0u) + (gb_pv(k->patch.p, SP_ITYPE) ? 4u : 0u) + (k->filt.cur != 0.0f || k->filt.tgt != 0.0f ? 2u : 0u)
                       + (k->lcut.cur != 0.0f || k->lcut.tgt != 0.0f ? 2u : 0u) + (gb_pv(k->patch.p, SP_SLCR) ? 2u : 0u);
            if (c1 + c <= c0 && !tfx_pooled(s, t)) { sj.mask |= 1u << t; c1 += c; } else c0 += c;
        }
    }
    int spar = sj.mask && gb_par_run(strip_job_run, &sj);
    if (!spar) sj.mask = 0;
    for (int t = 0; t < GB_NTRACK; t++) if (!((sj.mask >> t) & 1u)) strip_pre(s, b, other, live, t, runs);
    if (spar && gb_par_wait && gb_par_wait() != 0) for (int t = 0; t < GB_NTRACK; t++) if ((sj.mask >> t) & 1u) strip_pre(s, b, other, live, t, runs);
    float (*trk_l)[GB_BLOCK] = b->l, (*trk_r)[GB_BLOCK] = b->r;
    /* the strips: level, pan, mute, sends; all smoothed (G3). The pan's sine at the block's two ends only, the
     * gains between them linear; a track with no voice this block is skipped (its smoothing still moves) */
    float ml[GB_BLOCK], mr[GB_BLOCK], dl[GB_BLOCK], dr[GB_BLOCK], rl[GB_BLOCK], rr[GB_BLOCK], cl[GB_BLOCK];
    float xl[GB_BLOCK], xr[GB_BLOCK];                                  /* (LoVE) the tracks GLUE leaves untouched, dry */
    int glue_on = s->glue > 0.0f || s->glue_gain < 0.9999f, x_any = 0;
    GB_UNROLL4
    for (int n = 0; n < GB_BLOCK; n++) { ml[n] = mr[n] = dl[n] = dr[n] = rl[n] = rr[n] = cl[n] = xl[n] = xr[n] = 0.0f; }
    int cho_any = 0;
    /* DUCK: the synth tracks' gain at the block's two ends (the kick's 1/8: down at once, back as a square) */
    float duck0 = duck_gain(s, s->duck_pos), duck1 = duck_gain(s, s->duck_pos + (float)GB_BLOCK);
    /* the throws: every send towards full while held */
    float std_ = sm_step(&s->throw_dly), str_ = sm_step(&s->throw_rev);
    float thd0 = s->throw_dly.cur, thd1 = thd0 + std_ * GB_BLOCK, thr0 = s->throw_rev.cur, thr1 = thr0 + str_ * GB_BLOCK;
    for (int t = 0; t < GB_NTRACK; t++) {
        gb_track *k = &s->trk[t];
        if (k->mute) sm_set(&k->level, 0.0f);
        float sl = sm_step(&k->level), sp = sm_step(&k->pan), sd = sm_step(&k->send_dly), sr = sm_step(&k->send_rev), sf = sm_step(&k->filt), sc = sm_step(&k->send_cho), su = sm_step(&k->lcut);
        int run = runs[t];                                             /* (strip_pre) */
        if (run) {
            float lv0 = k->level.cur, lv1 = lv0 + sl * GB_BLOCK, pn0 = k->pan.cur, pn1 = pn0 + sp * GB_BLOCK;
            if (k->patch.engine != ENG_DRUM && s->duck_trk[t]) {   /* (LoVE: each track its own depth) */
                float dd = (float)(s->duck_trk[t] > 100 ? 100 : s->duck_trk[t]) * 0.01f;
                lv0 *= 1.0f - (1.0f - duck0) * dd; lv1 *= 1.0f - (1.0f - duck1) * dd;
            }
            /* the sends (a throw takes them towards full; the track's own values stay as they are) */
            float ds = k->send_dly.cur, ds1 = ds + sd * GB_BLOCK, rs = k->send_rev.cur, rs1 = rs + sr * GB_BLOCK;
            if (thd0 > 0.0f || thd1 > 0.0f) { ds += (1.0f - ds) * thd0; ds1 += (1.0f - ds1) * thd1; }
            if (thr0 > 0.0f || thr1 > 0.0f) { rs += (1.0f - rs) * thr0; rs1 += (1.0f - rs1) * thr1; }
            float dsd = (ds1 - ds) * (1.0f / GB_BLOCK), dsr = (rs1 - rs) * (1.0f / GB_BLOCK);
            float gl = lv0 * gb_sin1(0.25f + pn0 * 0.25f), gr = lv0 * gb_sin1(pn0 * 0.25f);
            float dgl = (lv1 * gb_sin1(0.25f + pn1 * 0.25f) - gl) * (1.0f / GB_BLOCK);
            float dgr = (lv1 * gb_sin1(pn1 * 0.25f) - gr) * (1.0f / GB_BLOCK);
            float *tl = trk_l[t], *tr = trk_r[t];
            /* in three short loops rather than one long one: few pointers each, nothing spilled (16 registers) */
            float *sl_ = ml, *sr_ = mr;
            if (glue_on && ((s->glue_excl >> t) & 1u)) { sl_ = xl; sr_ = xr; x_any = 1; }
            float dg = 1.0f - 0.15f * k->send_cho.cur, ddg = -0.15f * sc;   /* (LoVE: CHO up, the dry 1.4 dB down: about as loud, the bass kept) */
            GB_UNROLL4
            for (int n = 0; n < GB_BLOCK; n++) { gl += dgl; gr += dgr; tl[n] *= gl; tr[n] *= gr; dg += ddg; sl_[n] += tl[n] * dg; sr_[n] += tr[n] * dg; }
            { float pk = gb_maxf(gb_absf(tl[0]), gb_absf(tr[0])); for (int n = 8; n < GB_BLOCK; n += 8) pk = gb_maxf(pk, gb_maxf(gb_absf(tl[n]), gb_absf(tr[n]))); if (pk > k->meter) k->meter = pk; }
            if (ds > 0.0f || dsd != 0.0f) {
                GB_UNROLL4
                for (int n = 0; n < GB_BLOCK; n++) { ds += dsd; dl[n] += tl[n] * ds; dr[n] += tr[n] * ds; }
            }
            if (rs > 0.0f || dsr != 0.0f) {
                GB_UNROLL4
                for (int n = 0; n < GB_BLOCK; n++) { rs += dsr; rl[n] += tl[n] * rs; rr[n] += tr[n] * rs; }
            }
            float cg = k->patch.engine == ENG_ACID ? 0.5f * ACID_CHO : 0.5f, cs = k->send_cho.cur * cg, dc = sc * cg;
            if (cs > 0.0f || dc != 0.0f) {
                cho_any = 1;
                GB_UNROLL4
                for (int n = 0; n < GB_BLOCK; n++) { cs += dc; cl[n] += (tl[n] + tr[n]) * cs; }
            }
        } else { for (int i = 0; i < 4; i++) k->filt_st[i] = k->lcut_st[i] = 0.0f; }
        k->meter = gb_flush(k->meter * 0.97f);
        sm_end(&k->level, sl); sm_end(&k->pan, sp); sm_end(&k->send_dly, sd); sm_end(&k->send_rev, sr); sm_end(&k->filt, sf); sm_end(&k->send_cho, sc); sm_end(&k->lcut, su);
    }
    sm_end(&s->throw_dly, std_); sm_end(&s->throw_rev, str_);
    if (glue_on) glue_block(s, ml, mr, xl, xr, x_any);
    if (cho_any) s->cho_run = 48; else if (s->cho_run) s->cho_run--;      /* (its line empties in 32 blocks: then it rests) */
    send_lowcut(rl, rr, cl, s->send_hp, s->cho_run);
    float dry_l[GB_BLOCK], dry_r[GB_BLOCK];
    texture_mix(s, ml, mr, duck0, duck1);                              /* (the bed, dry) */
    master_pre(s, ml, mr, dl, dr, rl, rr, dry_l, dry_r);
    /* the effects: the reverb on the second core if there is one (its sums into the bus's first track, read
     * already), the delay and the tracks' parts for the next block here meanwhile; then the reverb added, as before
     * after the delay (the same samples to the bit, tests: TWIN_HASH) */
    static rev_job rj;                                                 /* (read by the other core: not on a stack) */
    rj.s = s; rj.rl = rl; rj.rr = rr; rj.ev = b->l[0]; rj.od = b->r[0]; rj.on = 0;
    int par = gb_par_run && gb_par_run(rev_job_run, &rj);
    fx_delay(s, dl, dr, ml, mr);
    tracks_tick(s);                                                    /* the tracks' parts for the next block */
    if (!par || (gb_par_wait && gb_par_wait() != 0)) rev_job_run(&rj);
    if (rj.on) fx_rev_add(rj.ev, rj.od, ml, mr);
    if (s->cho_run) chorus_block(s, cl, ml, mr);
    master_post(s, ml, mr, dry_l, dry_r);
    mono_lows(ml, mr, &s->mono_lp);
    color_block(s, ml, mr);
    if (s->vis_ring) {                                                 /* (the visualiser: two frames averaged, 8 bits) */
        int8_t *v = s->vis_ring; unsigned w = s->vis_w;
        for (int n = 0; n < GB_BLOCK; n += 2) {
            float l = gb_clampf((ml[n] + ml[n + 1]) * 63.5f, -127.0f, 127.0f), r = gb_clampf((mr[n] + mr[n + 1]) * 63.5f, -127.0f, 127.0f);
            v[w] = (int8_t)l; v[GB_VIS_RING + w] = (int8_t)r; w = (w + 1u) & (GB_VIS_RING - 1u);
        }
        s->vis_w = (uint16_t)w;
    }
    s->duck_pos = s->duck_pos < 1e8f ? s->duck_pos + (float)GB_BLOCK : s->duck_pos;
    gb_blocks++;
    /* the master and the limiter: the whole block is known before it is played, so the gain is lowered before
     * the peak arrives (a block of look-ahead, no added latency) */
    if (s->usb_full)                                                   /* (USB AUDIO FULL: the mix, MASTER all the way up) */
        for (int n = 0; n < GB_BLOCK; n++) { s->usb_l[n] = gb_clampf(ml[n], -1.0f, 1.0f); s->usb_r[n] = gb_clampf(mr[n], -1.0f, 1.0f); }
    /* (3.4.2, issue #16: "3.4 is 6 to 9 dB quieter than 2.8.5", measured) the mix 6 dB up before the limiter: as loud
     * as before 3.4.0, its peaks still held at the ceiling (the DAC 6 dB under it since 4.0.9: fw/main.c), as 2.8.5's
     * limiter holds its own; a quiet mix is louder, a loud one is limited, never clipped */
    float sm = sm_step(&s->master), smg = sm * s->mix_gain, mg = s->master.cur * s->mix_gain, pk = 0.0f, e = 0.0f;
    GB_UNROLL4
    for (int n = 0; n < GB_BLOCK; n++) { mg += smg; ml[n] *= mg; mr[n] *= mg; float x = gb_absf(ml[n]), y = gb_absf(mr[n]), a = gb_maxf(x, y); e += x + y; if (a > pk) pk = a; }   /* (e: a NaN kept, as max would not) */
    sm_end(&s->master, sm);
    if (s->panic_quiet) s->panic_quiet--;
    if (!(e < 1e9f)) {          /* 3.3.2: a value gone wrong (NaN, infinite; no float trap: no restart) would stay in the
                                 * effects' lines and the filters for good: this block silent, the effects cleared */
        for (int n = 0; n < GB_BLOCK; n++) ml[n] = mr[n] = 0.0f;
        pk = 0.0f; snd_panic(s);
    }
    if (s->lowcut == 1) {                                              /* the small speaker: two one-pole high-passes */
        float a = s->lc[0], b2 = s->lc[1], c = s->lc[2], d = s->lc[3];
        for (int n = 0; n < GB_BLOCK; n++) {
            a += (ml[n] - a) * (1.0f / 64.0f); float x = ml[n] - a; b2 += (x - b2) * (1.0f / 64.0f); ml[n] = x - b2;
            c += (mr[n] - c) * (1.0f / 64.0f); x = mr[n] - c; d += (x - d) * (1.0f / 64.0f); mr[n] = x - d;
        }
        s->lc[0] = gb_flush(a); s->lc[1] = gb_flush(b2); s->lc[2] = gb_flush(c); s->lc[3] = gb_flush(d);
    }
    const float ceil_ = 0.891f;                                        /* -1 dBFS */
    float want = pk > ceil_ ? ceil_ / pk : 1.0f;
    /* down at once, up slowly: ~70 ms after a short peak; (LoVE) after a long hold (a kick and a 303 pressing
     * together for 0.2 s and more), up to ~290 ms, so the lows are not pumped by the release itself */
    s->lim_env = want < 0.98f ? gb_minf(s->lim_env + 1.0f, 400.0f) : gb_maxf(s->lim_env - 4.0f, 0.0f);
    float rel = s->lim_env > 138.0f ? 0.005f : s->lim_env > 69.0f ? 0.01f : 0.02f;
    float g0 = s->lim_gain, g1 = want < g0 ? want : g0 + (want - g0) * rel;
    float dg = (g1 - g0) * (1.0f / GB_BLOCK);
    /* the soft knee is needed only when something can still pass the ceiling (the first samples of a sudden
     * peak, as the gain comes down): known for the whole block, so the usual block has no test per sample */
    int knee = pk * (g0 > g1 ? g0 : g1) > ceil_;
    if (!knee) {
        GB_UNROLL2
        for (int n = 0; n < GB_BLOCK; n++) {
            float g = g0 + dg * (float)(n + 1);
            float l = ml[n] * g, r = mr[n] * g;
#ifndef __PI32V2__
            snd_last_l[n] = l; snd_last_r[n] = r;
#endif
            /* the one conversion (G1): to 24 bits, rounded to nearest */
            float fl = l * 8388607.0f, fr = r * 8388607.0f;
            out[2 * n] = (int32_t)(fl + (fl >= 0.0f ? 0.5f : -0.5f));
            out[2 * n + 1] = (int32_t)(fr + (fr >= 0.0f ? 0.5f : -0.5f));
        }
    } else {
        for (int n = 0; n < GB_BLOCK; n++) {
            float g = g0 + dg * (float)(n + 1);
            float l = ml[n] * g, r = mr[n] * g;
            if (gb_absf(l) > ceil_) l = (l > 0 ? 1.0f : -1.0f) * (ceil_ + (1.0f - ceil_) * gb_sat((gb_absf(l) - ceil_) / (1.0f - ceil_)));
            if (gb_absf(r) > ceil_) r = (r > 0 ? 1.0f : -1.0f) * (ceil_ + (1.0f - ceil_) * gb_sat((gb_absf(r) - ceil_) / (1.0f - ceil_)));
#ifndef __PI32V2__
            snd_last_l[n] = l; snd_last_r[n] = r;
#endif
            float fl = l * 8388607.0f, fr = r * 8388607.0f;
            out[2 * n] = (int32_t)(fl + (fl >= 0.0f ? 0.5f : -0.5f));
            out[2 * n + 1] = (int32_t)(fr + (fr >= 0.0f ? 0.5f : -0.5f));
        }
    }
    s->lim_gain = g1;
}
