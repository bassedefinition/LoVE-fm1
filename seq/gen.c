/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's generators (gen.h). Written for LoVE. The Grids map (grids_map.h, made by tools/gen_grids.py from Mutable
 * Instruments' resources.cc, Emilie Gillet, GPL-3.0-or-later) is read as Grids does: the 4 nodes around X / Y mixed.
 * The drum sounds are SLOOP's (engine/drum.c): 0 KICK, 2 SNARE, 3 CLAP, 4 HAT, 5 OPEN HAT, 7 RIM. */
#include "gen.h"
#include "grids_map.h"
#include "../app/harmony.h"
#include <string.h>

enum { D_KICK = 0, D_SNARE = 2, D_CLAP = 3, D_HAT = 4, D_OHAT = 5, D_RIM = 7 };
#define BASS_BASE 36                     /* C2: the bass's lowest octave */
#define PAD_CENTRE 64                    /* the chords gather around E4 */
#define SAMPLE_BASE 60                   /* SLICE: note 60 is slice 0 */

uint32_t gen_rand(uint32_t *r)
{
    uint32_t x = *r ? *r : 1u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return *r = x;
}
static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static int pct(uint32_t *r, int p) { return (int)(gen_rand(r) % 100u) < p; }
static void bit_set(uint32_t *m, int i) { m[i >> 5] |= 1u << (i & 31); }
static int bit_get(const uint32_t *m, int i) { return (int)(m[i >> 5] >> (i & 31)) & 1; }
/* a role's own stream: the seed, the role, so two parts with one seed still differ */
static uint32_t stream(const gen_part *p, int role) { uint32_t r = p->seed ^ (0x9E3779B9u * (uint32_t)(role + 1)); gen_rand(&r); return r; }
/* a density (0..255) moved by the global DENSITY (64 = as set) */
static int dens(const gen_cfg *g, int d) { return clampi(d + (g->density - 64) * 2, 0, 255); }

void gen_bus_clear(gen_bus *b) { memset(b, 0, sizeof *b); memset(b->root, 0xFF, sizeof b->root); }

void gen_defaults(gen_cfg *g, uint32_t seed)
{
    memset(g, 0, sizeof *g);
    g->root = 9; g->scale = 2;           /* A minor */
    g->density = 64;
    static const uint8_t P[GEN_NROLE][GEN_NP] = {
        { GEN_GRIDS, 128, 128, 160, 120, 150, 0 },
        { 140, 25, 30, 1, 60, 3 },       /* the bass: a little off the kick, the PAD's roots and the drums' accents */
        { 4, 1, 0, 128 },
        { 110, 16, 0, 30, 15, 40 } };
    for (int r = 0; r < GEN_NROLE; r++) {
        g->part[r].seed = seed + 0x1234567u * (uint32_t)r;
        memcpy(g->part[r].p, P[r], GEN_NP);
    }
}
void gen_dice(gen_cfg *g, int role, uint32_t entropy)
{
    if ((unsigned)role >= GEN_NROLE || g->part[role].lock) return;
    uint32_t r = g->part[role].seed ^ entropy ^ 0xA5A5A5A5u;
    gen_rand(&r); gen_rand(&r);
    g->part[role].seed = r;
    if (role == GEN_DRUMS && g->part[role].p[GD_MODE] == GEN_GRIDS) {   /* Grids's map has no randomness: go elsewhere on it */
        g->part[role].p[GD_X] = (uint8_t)(gen_rand(&r) >> 24);
        g->part[role].p[GD_Y] = (uint8_t)(gen_rand(&r) >> 24);
    }
}
void gen_chaos(gen_cfg *g, uint32_t entropy) { for (int r = 0; r < GEN_NROLE; r++) gen_dice(g, r, entropy + (uint32_t)r * 77u); }

/* ---- the events ---- */
static int put(seq_pat *o, int step, int len, int note, int vel, int cond, int rat)
{
    if (o->n >= SEQ_PATEV) return 0;
    seq_ev e = { (uint16_t)(step * SEQ_TPS), (uint16_t)clampi(len, SEQ_TPS / 8, 0xFFFF), (uint8_t)(note & 127),
                 (uint8_t)clampi(vel, 1, 127), (uint8_t)cond, (uint8_t)rat };
    o->ev[o->n++] = e;                    /* (written in step order: already sorted) */
    return 1;
}

/* ---- DRUMS ---- */
static unsigned u8mix(unsigned a, unsigned b, unsigned t) { return (a * (255u - t) + b * t) >> 8; }
static unsigned grids_level(int gx, int gy, int ch, int step)   /* gx, gy 0..255 */
{
    int x = gx >> 6, y = gy >> 6;
    unsigned xb = (unsigned)(gx << 2) & 255u, yb = (unsigned)(gy << 2) & 255u;
    if (x > 3) { x = 3; xb = 255; }
    if (y > 3) { y = 3; yb = 255; }
    return u8mix(u8mix(gen_grids_map[x][y][ch][step], gen_grids_map[x + 1][y][ch][step], xb),
                 u8mix(gen_grids_map[x][y + 1][ch][step], gen_grids_map[x + 1][y + 1][ch][step], xb), yb);
}
static int euclid(int step, int pulses, int len, int rot)      /* Bresenham's spread: pulses hits over len */
{
    if (pulses <= 0) return 0;
    int s = ((step - rot) % len + len) % len;
    return (s * pulses) % len < pulses;
}
static int drums(const gen_cfg *g, gen_bus *bus, int steps, seq_pat *o)
{
    const gen_part *pt = &g->part[GEN_DRUMS];
    uint32_t r = stream(pt, GEN_DRUMS);
    int chaos = pt->p[GD_CHAOS], ok = 1;
    int d[3] = { dens(g, pt->p[GD_KICK]), dens(g, pt->p[GD_SNARE]), dens(g, pt->p[GD_HAT]) };
    static const uint8_t note[3] = { D_KICK, D_SNARE, D_HAT };
    for (int s = 0; s < steps; s++) {
        int st = s & 15;
        for (int ch = 0; ch < 3; ch++) {
            int hit, acc, level;
            if (pt->p[GD_MODE] == GEN_EUCLID) {
                static const uint8_t ROT[3] = { 0, 4, 2 };
                int pulses = (d[ch] * 16 + 127) / 255;
                hit = euclid(st, pulses, 16, ROT[ch] + (pt->p[GD_X] >> 5) * (ch == 2));
                acc = hit && (st & 3) == ROT[ch] % 4;
                level = hit ? 200 : 0;
            } else {
                level = (int)grids_level(pt->p[GD_X], pt->p[GD_Y], ch, st);
                if (chaos) level = clampi(level + (int)(gen_rand(&r) % (unsigned)(chaos + 1)) - chaos / 2, 0, 255);
                hit = level > 255 - d[ch];
                acc = level > 192;
            }
            if (!hit) continue;
            int n = note[ch];
            if (ch == 2 && chaos && (st & 3) == 2 && pct(&r, chaos / 6)) n = D_OHAT;        /* an open hat on the off-beat */
            if (ch == 1 && chaos > 128 && pct(&r, 20)) n = D_CLAP;
            ok &= put(o, s, SEQ_TPS / 2, n, acc ? 120 : 70 + level / 6, SEQ_ALWAYS, 1 | (acc ? SEQ_ACCENT : 0));
            if (ch == 0) bit_set(bus->kick, s);
            if (ch == 2) bit_set(bus->hat, s);
            if (acc) bit_set(bus->accent, s);
        }
    }
    bus->has_drums = 1;
    return ok;
}

/* ---- PAD: chords ---- */
static int pad(const gen_cfg *g, gen_bus *bus, int steps, seq_pat *o)
{
    const gen_part *pt = &g->part[GEN_PAD];
    uint32_t r = stream(pt, GEN_PAD);
    int nch = clampi(pt->p[GP_LEN], 1, 8), color = clampi(pt->p[GP_COLOR], 0, 2), ok = 1;
    int span = steps / nch; if (span < 1) { span = 1; nch = steps; }
    int sz = harm_scale_size(g->scale), base = 48 + g->root, prev = PAD_CENTRE;
    static const uint8_t NEXT[] = { 3, 4, 5, 1, 3, 4, 5, 2, 0 };   /* IV V VI II IV V VI III I: the usual moves */
    int deg = 0;
    for (int c = 0; c < nch; c++) {
        if (c) { int d; do d = NEXT[gen_rand(&r) % sizeof NEXT] % sz; while (d == deg); deg = d; }
        int nn = 3 + color, notes[4];
        static const uint8_t STACK[3][4] = { { 0, 2, 4 }, { 0, 2, 4, 6 }, { 0, 2, 6, 8 } };   /* 9th: 1 3 7 9 */
        int sum = 0;
        for (int i = 0; i < nn; i++) {
            int n = harm_degree(g->scale, base, deg + STACK[color][i]);
            while (n < prev - 6) n += 12;                  /* voice leading: each note near the last chord */
            while (n > prev + 6) n -= 12;
            notes[i] = n; sum += n;
        }
        prev = (sum / nn + PAD_CENTRE) / 2;
        int first = c * span, last = c == nch - 1 ? steps : first + span;
        int root = harm_degree(g->scale, BASS_BASE + g->root, deg);
        for (int s = first; s < last; s++) bus->root[s] = (uint8_t)root;
        /* the rhythm: the chord's hits in its span, as (step, length) */
        int hits[8][2], nh = 0, len = last - first, rh = pt->p[GP_RHYTHM];
        if (rh == 1 && len >= 2) { hits[nh][0] = first; hits[nh++][1] = len / 2; hits[nh][0] = first + len / 2; hits[nh++][1] = len - len / 2; }
        else if (rh == 2 && len >= 4) { hits[nh][0] = first; hits[nh++][1] = 3; hits[nh][0] = first + 3; hits[nh++][1] = len - 3; }
        else if (rh == 3) {
            int pulses = clampi((dens(g, pt->p[GP_DENS]) * len + 254) / 255, 1, 8);
            for (int s = 0; s < len && nh < 8; s++) if (euclid(s, pulses, len, 0)) { hits[nh][0] = first + s; hits[nh++][1] = 1; }
            for (int h = 0; h < nh; h++) hits[h][1] = (h + 1 < nh ? hits[h + 1][0] : last) - hits[h][0];
        } else { hits[nh][0] = first; hits[nh++][1] = len; }
        for (int h = 0; h < nh; h++)
            for (int i = 0; i < nn; i++)
                ok &= put(o, hits[h][0], hits[h][1] * SEQ_TPS - SEQ_TPS / 8, notes[i], h ? 80 : 96, SEQ_ALWAYS, 1);
    }
    bus->has_pad = 1;
    return ok;
}

/* ---- BASS: acid ---- */
static int bass_note(const gen_cfg *g, const gen_part *pt, uint32_t *r, const gen_bus *bus, int s)
{
    int sz = harm_scale_size(g->scale), n;
    int follow = (pt->p[GB_FOLLOW] & 1) && bus->has_pad && bus->root[s] != 0xFF;
    if (follow && ((s & 3) == 0 || pct(r, 40))) n = bus->root[s];     /* the chord's root: always on the beat */
    else {
        uint32_t w = gen_rand(r) % 100u;                  /* root 40 %, fifth 20 %, octave 12 %, the rest */
        int deg = w < 40 ? 0 : w < 60 ? (sz >= 7 ? 4 : 3) : w < 72 ? sz : (int)(gen_rand(r) % (unsigned)sz);
        n = harm_degree(g->scale, BASS_BASE + g->root, deg);
    }
    if (pct(r, pt->p[GB_OCT] * 15)) n += 12;
    while (n > 60) n -= 12;                               /* folded by octaves: still in the scale */
    while (n < 24) n += 12;
    return n;
}
static int bass(const gen_cfg *g, gen_bus *bus, int steps, seq_pat *o)
{
    const gen_part *pt = &g->part[GEN_BASS];
    uint32_t r = stream(pt, GEN_BASS);
    int motif = steps < 16 ? steps : 16, ok = 1;
    uint8_t on[16], note[16], acc[16];
    int kick = pt->p[GB_KICK] - 100;                      /* -100 avoids .. +100 on it */
    for (int s = 0; s < motif; s++) {
        int p = 25 + dens(g, pt->p[GB_DENS]) * 60 / 255;
        if (bus->has_drums) {
            if (bit_get(bus->kick, s)) p += kick; else if (kick < 0) p += -kick / 3;
        }
        on[s] = s == 0 && kick >= -50 ? 1 : (uint8_t)pct(&r, clampi(p, 0, 100));
        note[s] = (uint8_t)bass_note(g, pt, &r, bus, s);
        acc[s] = (uint8_t)(pct(&r, pt->p[GB_ACCENT]) || ((pt->p[GB_FOLLOW] & 2) && bit_get(bus->accent, s)));
    }
    for (int s = 0; s < steps; s++) {
        int m = s % motif;
        if (!on[m]) continue;
        int n = note[m];
        if (steps > motif && (s / motif) & 1 && m >= motif - 4 && pct(&r, 50)) n = bass_note(g, pt, &r, bus, s);   /* a turnaround */
        else if ((pt->p[GB_FOLLOW] & 1) && bus->has_pad && bus->root[s] != 0xFF && (s & 3) == 0) n = bus->root[s];
        int next_on = on[(m + 1) % motif] && s + 1 < steps;
        int slide = next_on && pct(&r, pt->p[GB_SLIDE]);
        ok &= put(o, s, slide ? SEQ_TPS : SEQ_TPS / 2, n, acc[m] ? 120 : 90, SEQ_ALWAYS,
                  1 | (slide ? SEQ_SLIDE : 0) | (acc[m] ? SEQ_ACCENT : 0));
    }
    return ok;
}

/* ---- SAMPLE: chops ---- */
static int sample(const gen_cfg *g, gen_bus *bus, int steps, seq_pat *o)
{
    const gen_part *pt = &g->part[GEN_SAMPLE];
    uint32_t r = stream(pt, GEN_SAMPLE);
    int slices = clampi(pt->p[GS_SLICES], 1, 32), ok = 1;
    int pulses = clampi((dens(g, pt->p[GS_DENS]) * 16 + 127) / 255, 0, 16);
    for (int s = 0; s < steps; s++) {
        if (!euclid(s & 15, pulses, 16, pt->p[GS_ROT] & 15)) continue;
        int slice = s % slices;
        if (pct(&r, pt->p[GS_SHUFFLE])) slice = (int)(gen_rand(&r) % (unsigned)slices);
        int st = pt->p[GS_STUTTER] + (bus->has_drums && bit_get(bus->hat, s) ? pt->p[GS_ENERGY] / 2 : 0);
        int rat = pct(&r, st) ? 2 + (int)(gen_rand(&r) % 3u) : 1;
        ok &= put(o, s, SEQ_TPS, SAMPLE_BASE + slice, 100, SEQ_ALWAYS, rat);
    }
    return ok;
}

int gen_render(const gen_cfg *g, int role, gen_bus *bus, int steps, seq_pat *out)
{
    steps = clampi(steps, 1, SEQ_MAXSTEPS);
    out->n = 0;
    switch (role) {
    case GEN_DRUMS: memset(bus->kick, 0, sizeof bus->kick); memset(bus->accent, 0, sizeof bus->accent);
                    memset(bus->hat, 0, sizeof bus->hat); return drums(g, bus, steps, out);
    case GEN_PAD: memset(bus->root, 0xFF, sizeof bus->root); return pad(g, bus, steps, out);
    case GEN_BASS: return bass(g, bus, steps, out);
    case GEN_SAMPLE: return sample(g, bus, steps, out);
    default: return 0;
    }
}

void gen_bus_from(gen_bus *bus, int role, const seq_pat *p)
{
    int steps = clampi(p->steps, 1, SEQ_MAXSTEPS);
    if (role == GEN_DRUMS) {
        memset(bus->kick, 0, sizeof bus->kick); memset(bus->accent, 0, sizeof bus->accent); memset(bus->hat, 0, sizeof bus->hat);
        for (int i = 0; i < p->n; i++) {
            int s = (p->ev[i].tick + SEQ_TPS / 2) / SEQ_TPS % steps, n = p->ev[i].note & 15;
            if (n == D_KICK || n == 1) bit_set(bus->kick, s);
            if (n == D_HAT || n == D_OHAT || n == 6) bit_set(bus->hat, s);
            if (p->ev[i].ratchet & SEQ_ACCENT || p->ev[i].vel >= 110) bit_set(bus->accent, s);
        }
        bus->has_drums = 1;
    } else if (role == GEN_PAD) {
        memset(bus->root, 0xFF, sizeof bus->root);
        int root = 0xFF;
        for (int s = 0, i = 0; s < steps; s++) {
            int low = 128;
            for (; i < p->n && p->ev[i].tick < (s + 1) * SEQ_TPS - SEQ_TPS / 2; i++) if (p->ev[i].note < low) low = p->ev[i].note;
            if (low < 128) { root = low % 12 + BASS_BASE; }
            bus->root[s] = (uint8_t)root;
        }
        bus->has_pad = root != 0xFF;
    }
}

/* the steps MUTATE keeps whatever happens: the drums' beats, the bass's 1 and 3 */
static int anchor(int role, int s) { return role == GEN_DRUMS ? (s & 3) == 0 : role == GEN_BASS ? (s & 7) == 0 : 0; }

int gen_mutate(const gen_cfg *g, int role, gen_bus *bus, uint32_t *seed, int amount, const seq_pat *cur, seq_pat *out)
{
    static seq_patbuf fb;                 /* (static: 1 KB, off the stack) */
    seq_buf_init(&fb); seq_pat *const fp = &fb.h;
    gen_cfg h = *g;
    gen_rand(seed);
    h.part[role].seed = *seed;
    if (role == GEN_DRUMS && h.part[role].p[GD_CHAOS] < 80) h.part[role].p[GD_CHAOS] = 80;   /* (Grids alone would redo the same) */
    int steps = clampi(cur->steps, 1, SEQ_MAXSTEPS), ok = 1;
    gen_bus keep = *bus;                  /* a new line's own bus writes are not this one's */
    gen_render(&h, role, &keep, steps, fp);
    uint32_t r = *seed ^ 0x5bd1e995u, pick[4] = { 0 };
    for (int s = 0; s < steps; s++) if (!anchor(role, s) && pct(&r, amount)) bit_set(pick, s);
    out->n = 0;
    int a = 0, b = 0;
    for (int s = 0; s < steps; s++) {
        uint32_t end = (uint32_t)(s + 1) * SEQ_TPS;
        const seq_pat *src = bit_get(pick, s) ? fp : cur;
        int *i = bit_get(pick, s) ? &b : &a, *j = bit_get(pick, s) ? &a : &b;
        const seq_pat *other = src == fp ? cur : fp;
        while (*i < src->n && src->ev[*i].tick < end) {
            if (out->n < SEQ_PATEV) out->ev[out->n++] = src->ev[*i]; else ok = 0;
            (*i)++;
        }
        while (*j < other->n && other->ev[*j].tick < end) (*j)++;
    }
    for (; a < cur->n; a++) if (out->n < SEQ_PATEV) out->ev[out->n++] = cur->ev[a];   /* past the steps: as it was */
    out->steps = cur->steps; out->nlock = 0;
    gen_bus_from(bus, role, out);
    return ok;
}
