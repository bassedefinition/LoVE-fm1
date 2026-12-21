/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's generators (seq/gen.c): deterministic, in the scale, the links of the bus kept, MUTATE's anchors kept, the
 * locks, and the patterns they write undoable. */
#include "../seq/gen.h"
#include "../app/harmony.h"
#include <stdio.h>
#include <string.h>

static int checks, fails;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("  FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

static seq_pat A, B, C;
static seq_patbuf Ab, Bb, Cb;   /* (their arrays) */
static seq_t S;
static seq_hist H;

static int sorted(const seq_pat *p) { for (int i = 1; i < p->n; i++) if (p->ev[i].tick < p->ev[i - 1].tick) return 0; return 1; }
static int count_note(const seq_pat *p, int note) { int c = 0; for (int i = 0; i < p->n; i++) c += (p->ev[i].note & 15) == note; return c; }
static int has_step(const seq_pat *p, int step, int note)   /* note < 0: any */
{
    for (int i = 0; i < p->n; i++) if (p->ev[i].tick == step * SEQ_TPS && (note < 0 || p->ev[i].note == note)) return 1;
    return 0;
}
static int in_scale(int note, int root, int scale)
{
    for (int d = -40; d < 60; d++) if (harm_degree(scale, root, d) == note) return 1;
    return 0;
}
static int same(const seq_pat *a, const seq_pat *b) { return a->n == b->n && !memcmp(a->ev, b->ev, sizeof(seq_ev) * (size_t)a->n); }

int main(void)
{
    seq_buf_init(&Ab); seq_buf_init(&Bb); seq_buf_init(&Cb); A = Ab.h; B = Bb.h; C = Cb.h;
    gen_cfg g; gen_bus bus;
    printf("gen: the generators and their bus\n");

    /* deterministic: the same seed and settings, the same pattern; another seed, another */
    gen_defaults(&g, 1234);
    for (int r = 0; r < GEN_NROLE; r++) {
        gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &A); gen_render(&g, GEN_PAD, &bus, 16, &A);
        gen_render(&g, r, &bus, 32, &A);
        gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &B); gen_render(&g, GEN_PAD, &bus, 16, &B);
        gen_render(&g, r, &bus, 32, &B);
        CHECK(same(&A, &B) && A.n > 0, "role %d: twice the same (%d / %d events)", r, A.n, B.n);
        CHECK(sorted(&A), "role %d: in tick order", r);
    }
    g.part[GEN_DRUMS].p[GD_CHAOS] = 60;
    gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 32, &A);
    gen_dice(&g, GEN_DRUMS, 99);
    gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 32, &B);
    CHECK(!same(&A, &B), "the dice: another drum pattern");
    g.part[GEN_DRUMS].p[GD_CHAOS] = 0; gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 32, &A);
    gen_dice(&g, GEN_DRUMS, 7); gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 32, &B);
    CHECK(!same(&A, &B), "the dice without CHAOS: elsewhere on the map");
    g.part[GEN_DRUMS].p[GD_CHAOS] = 0;

    /* DRUMS: GRIDS's densities; the drum notes 0..15; EUCLID's pulses exact */
    g.part[GEN_DRUMS].p[GD_KICK] = 0; g.part[GEN_DRUMS].p[GD_SNARE] = 0; g.part[GEN_DRUMS].p[GD_HAT] = 0; g.density = 0;
    gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &A);
    CHECK(A.n == 0, "densities 0: silence (%d)", A.n);
    g.density = 64;
    g.part[GEN_DRUMS].p[GD_KICK] = 255; g.part[GEN_DRUMS].p[GD_HAT] = 255;
    gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &A);
    CHECK(count_note(&A, 0) >= 4, "kick 255: kicks %d", count_note(&A, 0));
    { int bad = 0; for (int i = 0; i < A.n; i++) bad |= A.ev[i].note > 15; CHECK(!bad, "drum notes 0..15"); }
    { int k = 0; for (int s = 0; s < 16; s++) k += has_step(&A, s, 0) == (int)((bus.kick[0] >> s) & 1); CHECK(k == 16, "the bus has the kicks"); }
    g.part[GEN_DRUMS].p[GD_MODE] = GEN_EUCLID; g.part[GEN_DRUMS].p[GD_KICK] = 64; g.part[GEN_DRUMS].p[GD_SNARE] = 32;
    gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 32, &A);
    CHECK(count_note(&A, 0) == 8, "euclid: 4 kicks a bar, %d in 2 bars", count_note(&A, 0));
    CHECK(has_step(&A, 0, 0) && has_step(&A, 4, 0) && has_step(&A, 8, 0) && has_step(&A, 12, 0), "four on the floor");
    CHECK(count_note(&A, 2) == 4 && has_step(&A, 4, 2) && has_step(&A, 12, 2), "euclid: the snare on 2 and 4");
    { int lo, hi; g.density = 20; gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &A); lo = A.n;
      g.density = 110; gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &A); hi = A.n; g.density = 64;
      CHECK(hi > lo, "the global DENSITY: %d < %d", lo, hi); }

    /* BASS: in the key (A minor), 24..60; the kick avoided, or followed */
    gen_defaults(&g, 77);
    g.part[GEN_DRUMS].p[GD_MODE] = GEN_EUCLID; g.part[GEN_DRUMS].p[GD_KICK] = 64;
    g.part[GEN_BASS].p[GB_FOLLOW] = 0;
    for (int seed = 1; seed < 40; seed++) {
        g.part[GEN_BASS].seed = (uint32_t)seed * 2654435761u;
        gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 16, &A);
        g.part[GEN_BASS].p[GB_KICK] = 0;
        gen_render(&g, GEN_BASS, &bus, 32, &B);
        int bad = 0, on_kick = 0;
        for (int i = 0; i < B.n; i++) {
            bad |= !in_scale(B.ev[i].note, 36 + 9, 2) || B.ev[i].note < 24 || B.ev[i].note > 60;
            on_kick += (B.ev[i].tick / SEQ_TPS) % 4 == 0;
        }
        CHECK(!bad, "seed %d: the bass in A minor, 24..60", seed);
        CHECK(!on_kick, "seed %d: KICK 0 avoids the kick (%d on it)", seed, on_kick);
        g.part[GEN_BASS].p[GB_KICK] = 200;
        gen_render(&g, GEN_BASS, &bus, 16, &B);
        int k = 0; for (int s = 0; s < 16; s += 4) k += has_step(&B, s, -1);
        CHECK(k >= 3, "seed %d: KICK 200 on the kick (%d of 4)", seed, k);
        int sl = 0; for (int i = 0; i + 1 < B.n; i++) if (B.ev[i].ratchet & SEQ_SLIDE) sl += B.ev[i + 1].tick == B.ev[i].tick + SEQ_TPS;
        int ns = 0; for (int i = 0; i < B.n; i++) ns += !!(B.ev[i].ratchet & SEQ_SLIDE);
        CHECK(sl == ns, "seed %d: a slide only into the next step's note", seed);
    }

    /* PAD: chords in the scale, the roots on the bus; the bass follows them on the beat */
    gen_defaults(&g, 5);
    g.part[GEN_PAD].p[GP_LEN] = 4; g.part[GEN_PAD].p[GP_COLOR] = 0;
    gen_bus_clear(&bus); gen_render(&g, GEN_PAD, &bus, 32, &A);
    { int bad = 0; for (int i = 0; i < A.n; i++) bad |= !in_scale(A.ev[i].note, 9, 2); CHECK(!bad, "the chords in A minor"); }
    CHECK(A.n == 4 * 3, "4 held triads: %d notes", A.n);
    CHECK(bus.has_pad && bus.root[0] == 45, "the first chord is I (A2 on the bus: %d)", bus.root[0]);
    { int bad = 0; for (int s = 0; s < 32; s++) bad |= bus.root[s] == 0xFF; CHECK(!bad, "a root at every step"); }
    g.part[GEN_BASS].p[GB_FOLLOW] = 1; g.part[GEN_BASS].p[GB_KICK] = 100; g.part[GEN_BASS].p[GB_OCT] = 0;
    gen_render(&g, GEN_BASS, &bus, 32, &B);
    { int bad = 0, n = 0; for (int i = 0; i < B.n; i++) { int s = B.ev[i].tick / SEQ_TPS; if (s % 4 == 0) { n++; bad |= B.ev[i].note != bus.root[s]; } }
      CHECK(n && !bad, "the bass on the chord's root on the beat (%d beats)", n); }
    g.part[GEN_PAD].p[GP_COLOR] = 1; g.part[GEN_PAD].p[GP_RHYTHM] = 1;
    gen_bus_clear(&bus); gen_render(&g, GEN_PAD, &bus, 32, &A);
    CHECK(A.n == 4 * 2 * 4, "7ths in halves: %d notes", A.n);

    /* the bus from a pattern played by hand */
    C.n = 0; C.nlock = 0; C.steps = 16;
    C.ev[C.n++] = (seq_ev){ 0, 48, 0, 100, 0, 1 }; C.ev[C.n++] = (seq_ev){ 8 * SEQ_TPS, 48, 0, 100, 0, 1 };
    gen_bus_clear(&bus); gen_bus_from(&bus, GEN_DRUMS, &C);
    CHECK(bus.has_drums && bus.kick[0] == ((1u << 0) | (1u << 8)), "hand-played kicks on the bus: %x", bus.kick[0]);

    /* SAMPLE: slices 60.., ratchets 1..4, the hats' energy */
    gen_defaults(&g, 9);
    g.part[GEN_SAMPLE].p[GS_SLICES] = 8; g.part[GEN_SAMPLE].p[GS_STUTTER] = 50;
    gen_bus_clear(&bus); gen_render(&g, GEN_SAMPLE, &bus, 32, &A);
    { int bad = 0, rat = 0; for (int i = 0; i < A.n; i++) { bad |= A.ev[i].note < 60 || A.ev[i].note > 67 || SEQ_RAT(A.ev[i].ratchet) > 4; rat += SEQ_RAT(A.ev[i].ratchet) > 1; }
      CHECK(A.n && !bad, "slices 60..67, ratchets 1..4"); CHECK(rat > 0, "STUTTER 50: some ratchets"); }

    /* MUTATE: 0 % nothing; the anchors kept; 100 % something else */
    gen_defaults(&g, 3);
    gen_bus_clear(&bus); gen_render(&g, GEN_DRUMS, &bus, 32, &A); A.steps = 32;
    uint32_t sd = 11;
    gen_mutate(&g, GEN_DRUMS, &bus, &sd, 0, &A, &B);
    CHECK(same(&A, &B), "MUTATE 0 %%: unchanged");
    for (int k = 0; k < 10; k++) {
        gen_mutate(&g, GEN_DRUMS, &bus, &sd, 100, &A, &B);
        int bad = 0;
        for (int s = 0; s < 32; s += 4) for (int n = 0; n < 16; n++) bad |= has_step(&A, s, n) != has_step(&B, s, n);
        CHECK(!bad, "MUTATE %d: the beats kept", k);
        CHECK(sorted(&B), "MUTATE %d: in order", k);
    }
    { int diff = 0; for (int k = 0; k < 5 && !diff; k++) { gen_mutate(&g, GEN_DRUMS, &bus, &sd, 100, &A, &B); diff = !same(&A, &B); }
      CHECK(diff, "MUTATE 100 %%: something changed"); }

    /* the locks: the dice and CHAOS pass a locked part by */
    gen_defaults(&g, 8);
    g.part[GEN_BASS].lock = 1;
    uint32_t b0 = g.part[GEN_BASS].seed, d0 = g.part[GEN_DRUMS].seed;
    gen_chaos(&g, 4242);
    CHECK(g.part[GEN_BASS].seed == b0 && g.part[GEN_DRUMS].seed != d0, "CHAOS: the locked bass kept, the drums diced");

    /* into the sequencer: one undo, the locks kept */
    seq_init(&S, 44100.0f, 120.0f, &H);
    seq_set_len(&S, 2, 16);
    seq_step_toggle(&S, 2, 3, 40, 100);
    seq_lock_set(&S, 2, 5, 1, 200);
    gen_defaults(&g, 21);
    gen_bus_clear(&bus); gen_render(&g, GEN_BASS, &bus, 16, &A);
    seq_events_put(&S, 2, A.ev, A.n);
    CHECK(seq_count(&S, 2) == A.n, "the bass line written: %d", seq_count(&S, 2));
    CHECK(seq_lock_get(&S, 2, 5, 1) == 200, "the lock kept");
    seq_undo(&S);
    CHECK(seq_count(&S, 2) == 1 && seq_step_has(&S, 2, 3, 40), "one undo: the hand-played step back");

    printf("gen: %d checks, %d failed\n", checks, fails);
    return fails != 0;
}
