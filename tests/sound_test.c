/* SPDX-License-Identifier: GPL-3.0-only
 * The guarantees of docs/ARCHITECTURE.md section 1, checked on the PC: each test fails if the guarantee breaks. */
#include "../engine/bass303.h"
#include "../engine/engine.h"
#include "../engine/fm6.h"
#include "../engine/lxr/love_lxr.h"
#include <stdio.h>
#include "../engine/sample.h"
#include "../engine/slice.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int16_t fxmem[GB_FX_MEM];
static gb_sound S;
static int32_t out[GB_BLOCK * 2];

static int16_t pmem[GB_PUNCH_MEM];
static gb_bus dbg_bus;
static void reset(void) { snd_init(&S, fxmem, pmem); }
/* (LoVE: ANALOG cut) a sound that holds its level while held: FM6's DRAWBARS (factory patch 6), an organ */
static void organ_patch(int t, int poly)
{
    gb_patch *p = &S.trk[t].patch;
    gb_patch_default(p, ENG_FM6); p->poly = (uint8_t)poly;
    gb_patch_set(p, SP_E7, 6); gb_patch_set(p, SP_SUS, 127);
}
#ifndef TSET
#define TSET 3   /* (LoVE) the sampled set these tests play (FLUTE: held, steady): PIANO (set 0) went for the LXR engine's room */
#endif
static void va_patch(int t, float cut, float att, float rel)
{
    gb_patch *p = &S.trk[t].patch;
    gb_patch_default(p, ENG_SAMPLE); p->poly = 8; gb_patch_set(p, SP_E0, TSET);
    gb_patch_set(p, SP_E4, (int)(cut * 127.0f)); gb_patch_set(p, SP_E5, 13); gb_patch_set(p, SP_E2, 0);
    gb_patch_set(p, SP_ATK, (int)(att * 127.0f)); gb_patch_set(p, SP_DEC, 64); gb_patch_set(p, SP_SUS, 127); gb_patch_set(p, SP_REL, (int)(rel * 127.0f));
}
/* render n blocks; returns the largest sample-to-sample step of the float master (left), and the peak */
static float last_x;
static void run(int blocks, float *maxstep, float *peak)
{
    float ms = 0, pk = 0;
    for (int b = 0; b < blocks; b++) {
        snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) {
            float x = snd_last_l[n];
            if (isnan(x)) { CHECK(0, "NaN in the output"); return; }
            float d = fabsf(x - last_x); if (d > ms) ms = d;
            if (fabsf(x) > pk) pk = fabsf(x);
            last_x = x;
        }
    }
    if (maxstep) *maxstep = ms;
    if (peak) *peak = pk;
}

/* G5: only a note's owner ends it; panic and owner_off leave nothing sounding */
static void owner_test(void)
{
    printf("G5 owners\n");
    reset(); va_patch(0, 0.6f, 0.0f, 0.1f);
    gb_owner key = GB_OWNER(OWN_KEY, 0), seq = GB_OWNER(OWN_SEQ, 0), midi = GB_OWNER(OWN_MIDI, 1);
    snd_note_on(&S, key, 0, 48, 1.0f);
    snd_note_off(&S, seq, 0, 48);                       /* the sequencer cannot end the key's note */
    run(2, 0, 0);
    CHECK(snd_voices(&S) == 1 && S.v[0].state == V_ON, "a key's note was ended by the sequencer");
    snd_note_off(&S, key, 0, 48);
    run(200, 0, 0);
    CHECK(snd_voices(&S) == 0, "the note did not end (%d voices)", snd_voices(&S));
    /* 10000 random events from four owners, then each owner lets go of everything */
    srand(1);
    gb_owner own[4] = { key, seq, midi, GB_OWNER(OWN_ARP, 0) };
    for (int i = 0; i < 10000; i++) {
        gb_owner o = own[rand() % 4]; int note = 36 + rand() % 24;
        if (rand() % 3) snd_note_on(&S, o, 0, note, 0.8f); else snd_note_off(&S, o, 0, note);
        if (i % 50 == 0) run(1, 0, 0);
    }
    for (int i = 0; i < 4; i++) snd_owner_off(&S, own[i]);
    run(400, 0, 0);
    CHECK(snd_voices(&S) == 0, "%d notes stuck after every owner let go", snd_voices(&S));
}

/* G2: a note played again on a sounding voice starts from silence, the old one fades: no click */
static void retrig_test(void)
{
    printf("G2 retrigger without a click\n");
    reset(); va_patch(0, 0.35f, 0.0f, 0.3f);              /* a dark, smooth tone */
    float steady, step, pk;
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 45, 1.0f);
    run(60, 0, 0); run(60, &steady, &pk);
    float worst = 0;
    for (int i = 0; i < 20; i++) {
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 45, 1.0f);  /* the same key again, the old note still sounding */
        run(8, &step, 0); if (step > worst) worst = step;
    }
    printf("  steady step %.4f, worst step at a retrigger %.4f (peak %.3f)\n", steady, worst, pk);
    CHECK(worst < steady * 1.6f + 1e-3f, "a retrigger made a step %.4f against %.4f", worst, steady);
    /* a stolen voice: 9 notes on a poly 8 track */
    reset(); va_patch(0, 0.35f, 0.0f, 0.5f); S.trk[0].patch.poly = 8;
    for (int i = 0; i < 8; i++) snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 40 + i * 3, 0.7f);
    run(60, 0, 0); run(30, &steady, 0);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 70, 0.7f);
    run(8, &step, 0);
    printf("  steal: steady %.4f, at the steal %.4f, tails cut %u\n", steady, step, S.tails_cut);
    CHECK(step < steady * 1.6f + 1e-3f, "a steal clicked: %.4f against %.4f", step, steady);
}

/* G3: a gain jump is smoothed */
static void zipper_test(void)
{
    printf("G3 smoothed gains\n");
    reset(); va_patch(0, 0.3f, 0.0f, 0.3f);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 52, 1.0f);
    float steady, step;
    run(60, 0, 0); run(30, &steady, 0);
    sm_set(&S.trk[0].level, 0.0f);                        /* a mute, at once */
    run(4, &step, 0);
    CHECK(step < steady * 1.3f + 1e-3f, "the mute clicked: %.4f against %.4f", step, steady);
    S.trk[0].mute = 0; sm_set(&S.trk[0].level, 1.0f); sm_set(&S.trk[0].pan, 0.0f);
    run(4, &step, 0);
    CHECK(step < steady * 1.6f + 1e-3f, "unmute and pan clicked: %.4f against %.4f", step, steady);
}

/* G4: a protected track (the kick) is never stolen, however dense the rest */
static void steal_test(void)
{
    printf("G4 the kick survives a dense passage\n");
    reset(); va_patch(1, 0.6f, 0.0f, 1.0f); S.trk[1].patch.poly = 32;
    gb_patch *d = &S.trk[0].patch; gb_patch_default(d, ENG_DRUM); d->poly = 8; d->protect = 1;
    int kicks_cut = 0;
    for (int beat = 0; beat < 16; beat++) {
        snd_note_on(&S, GB_OWNER(OWN_SEQ, 0), 0, 0, 1.0f);         /* the kick */
        int kslot = -1; for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state != V_FREE && S.v[i].track == 0 && S.v[i].note == 0) kslot = i;
        for (int k = 0; k < 6; k++) { snd_note_on(&S, GB_OWNER(OWN_SEQ, 1), 1, 40 + (beat * 7 + k * 5) % 40, 0.8f); run(2, 0, 0); }
        if (kslot < 0 || S.v[kslot].track != 0 || S.v[kslot].note != 0 || S.v[kslot].state == V_FREE) kicks_cut++;
        run(10, 0, 0);
    }
    printf("  steals %u, kicks cut %d\n", S.steals, kicks_cut);
    CHECK(kicks_cut == 0, "%d kicks cut", kicks_cut);
}

/* G14: the load guard keeps the voices within its budget, fades without a click, spares the protected track */
static void guard_test(void)
{
    printf("G14 the load guard\n");
    reset(); va_patch(1, 0.6f, 0.0f, 0.9f); S.trk[1].patch.poly = 32;
    gb_patch *d = &S.trk[0].patch; gb_patch_default(d, ENG_DRUM); d->poly = 8; d->protect = 1;
    S.voice_cap = 6;
    snd_note_on(&S, GB_OWNER(OWN_SEQ, 0), 0, 0, 1.0f);                /* the kick */
    for (int k = 0; k < 12; k++) { snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 48 + k, 0.8f); run(1, 0, 0); }
    CHECK(snd_voices(&S) <= 6, "%d voices over a budget of 6", snd_voices(&S));
    float steady, step;
    run(20, &steady, 0);
    int shed = 0; while (snd_voices(&S) > 2 && snd_shed(&S)) shed++;
    run(4, &step, 0);
    printf("  %d voices faded, step %.4f against %.4f\n", shed, step, steady);
    CHECK(step < steady * 1.6f + 1e-3f, "the guard clicked: %.4f against %.4f", step, steady);
    int kick = 0; for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state != V_FREE && S.v[i].track == 0) kick = 1;
    CHECK(kick, "the guard faded the protected kick before the others");
    S.voice_cap = 0;
}

/* G8: every note is higher than the one below, and in tune */
static void pitch_test(void)
{
    printf("G8 pitch 0..127\n");
    float prev = 0, worst = 0;
    for (int n = 0; n < 128; n++) {
        float f = gb_note_hz((float)n), ref = 440.0f * powf(2.0f, ((float)n - 69.0f) / 12.0f);
        float cents = 1200.0f * log2f(f / ref); if (fabsf(cents) > worst) worst = fabsf(cents);
        CHECK(f > prev, "note %d not above note %d", n, n - 1);
        prev = f;
    }
    printf("  worst error %.4f cents\n", worst);
    CHECK(worst < 0.05f, "pitch error %.3f cents", worst);
    float ws = 0;
    for (int i = 0; i < 1000; i++) { float t = (float)i / 1000.0f, e = fabsf(gb_sin_turn(t) - sinf(t * 6.2831853f)); if (e > ws) ws = e; }
    printf("  sine error %.2e\n", ws);
    CHECK(ws < 1e-5f, "sine error %.2e", ws);
}

/* UNISON: four voices at random phases about as loud as one */
static float rms_of(int uni)
{
    reset(); va_patch(0, 0.5f, 0.0f, 0.3f);
    if (uni > 1) { gb_patch_set(&S.trk[0].patch, SP_VOICE, VM_UNISON); S.trk[0].patch.poly = (uint8_t)uni; }
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 48, 1.0f);
    run(40, 0, 0);
    double acc = 0; int n = 0;
    for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int i = 0; i < GB_BLOCK; i++) { acc += 0.5 * (snd_last_l[i] * snd_last_l[i] + snd_last_r[i] * snd_last_r[i]); n++; } }
    return sqrtf((float)(acc / n));
}
static void unison_test(void)
{
    printf("UNISON level\n");
    float r1 = rms_of(1), r4 = rms_of(4), db = 20.0f * log10f(r4 / r1);
    printf("  one voice %.4f, four %.4f: %+.1f dB\n", r1, r4, db);
    CHECK(fabsf(db) < 3.0f, "unison is %+.1f dB from one voice", db);
    int n = 0; for (int i = 0; i < GB_NVOICE; i++) n += S.v[i].state == V_ON;
    CHECK(n == 4, "UNISON 4: %d voices", n);
}

static void output_test(void)
{
    printf("G1 output\n");
    reset(); va_patch(0, 0.4f, 0.0f, 0.9f);
    sm_jump(&S.trk[0].level, 0.0003f);                    /* about -75 dBFS */
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 60, 1.0f);
    double err = 0; int n = 0;
    for (int b = 0; b < 300; b++) {
        snd_render(&S, out);
        for (int i = 0; i < GB_BLOCK; i++) { double e = fabs((double)out[2 * i] - (double)snd_last_l[i] * 8388607.0); if (e > err) err = e; n++; }
    }
    CHECK(err <= 0.5001, "conversion error %.3f LSB", err);
    reset();
    for (int t = 0; t < GB_NTRACK; t++) { va_patch(t, 1.0f, 0.0f, 0.5f); S.trk[t].patch.p[14] = 1.0f; sm_jump(&S.trk[t].level, 1.0f); }
    sm_jump(&S.master, 1.0f);
    for (int t = 0; t < GB_NTRACK; t++) for (int k = 0; k < 4; k++) snd_note_on(&S, GB_OWNER(OWN_KEY, t), t, 30 + k * 7, 1.0f);
    int32_t mx = 0;
    for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int i = 0; i < 2 * GB_BLOCK; i++) { int32_t a = out[i] < 0 ? -out[i] : out[i]; if (a > mx) mx = a; } }
    printf("  loudest mix: peak %d of 8388607\n", mx);
    CHECK(mx <= 8388607, "the output wrapped (%d)", mx);
    /* silence after it all: no NaN, no denormal hiss, comes back to zero */
    snd_all_off(&S); float pk; run(200, 0, 0); run(4000, 0, &pk);
    printf("  after 6 s of silence: peak %.2e\n", pk);
    CHECK(pk < 1e-4f, "the silence is not silent (%.2e)", pk);
}

/* two cores: the voices split in two parts, each into its own bus, then mixed, give the one-core block (to float
 * rounding: the sums are in another order) */
static gb_sound S2;
static int16_t fxmem2[GB_FX_MEM];
static gb_bus B0, B1;
static int32_t split_run(int sends)
{
    snd_init(&S, fxmem, 0); snd_init(&S2, fxmem2, 0);
    gb_sound *ss[2] = { &S, &S2 };
    for (int k = 0; k < 2; k++) {
        gb_sound *x = ss[k];
        for (int t = 0; t < 3; t++) {
            gb_patch *q = &x->trk[t].patch; q->engine = t == 0 ? ENG_FM6 : ENG_SAMPLE;   /* (LoVE: not DRUM, whose LXR engine is one for both sounds here) */ q->poly = 8; q->unison = t == 2 ? 3 : 1;
            for (int i = 0; i < GB_NPARAM; i++) q->p[i] = 0.3f + 0.04f * (float)i;   /* (the LFO on too) */
            q->p[SP_ITYPE] = q->p[SP_SLCR] = 0.0f;   /* (the SLICER's and the INSERT's state is the program's: one sound) */
            if (sends) { sm_jump(&x->trk[t].send_rev, 0.3f); sm_jump(&x->trk[t].send_dly, 0.2f); }
        }
    }
    int32_t o1[GB_BLOCK * 2], o2[GB_BLOCK * 2];
    int32_t worst = 0; int moved = 0;
    for (int b = 0; b < 600; b++) {
        if (b % 25 == 0) for (int k = 0; k < 2; k++) {
            gb_owner o = GB_OWNER(OWN_SEQ, 0);
            snd_note_on(ss[k], o, 0, b / 25 % 16, 0.9f);
            snd_note_on(ss[k], o, 1, 36 + b / 25 % 12, 0.8f);
            snd_note_on(ss[k], o, 2, 60 + b / 50 % 7, 0.7f);
            if (b >= 100) { snd_note_off(ss[k], o, 1, 36 + (b / 25 - 4) % 12); snd_note_off(ss[k], o, 2, 60 + (b / 50 - 2) % 7); }
        }
        snd_render(&S, o1);
        snd_render_voices(&S2, &B0, 0, 2); snd_render_voices(&S2, &B1, 1, 2); snd_mix(&S2, &B0, &B1, o2);
        for (int i = 0; i < 2 * GB_BLOCK; i++) { int32_t d = o1[i] - o2[i]; d = d < 0 ? -d : d; if (d > worst) worst = d; if (o1[i]) moved = 1; }
    }
    CHECK(moved, "the test made no sound");
    return worst;
}
static void split_test(void)
{
    printf("two cores: the block in two halves\n");
    int32_t dry = split_run(0), wet = split_run(1);
    printf("  largest difference: %d (dry), %d (with the effects) of 8388607\n", dry, wet);
    CHECK(dry <= 16, "the two-core block differs by %d", dry);   /* (sums in another order: a few LSB of 24 bits, under -114 dB; LoVE: FM6 on track 1, 9) */
    /* with the effects, a sum in another order can round a 16-bit line value the other way, and the feedback
     * carries it on: still far below hearing (-66 dB at most) */
    CHECK(wet <= 4096, "the two-core block with effects differs by %d", wet);
}

/* the LFO: a tremolo at 4 Hz makes the level breathe 4 times a second; at depth 0 the sound is as without it */
static double block_rms(const int32_t *o) { double a = 0; for (int j = 0; j < GB_BLOCK * 2; j++) { double v = o[j] / 8388608.0; a += v * v; } return a; }
static int lfo_fm; static float lfo_wheel = 1.0f;   /* (LoVE) the tremolo on HALO's FM6 too; the mod wheel */
static int lfo_render(int rate, int wave, int pit, int amp, double *rms, int nblk)
{
    snd_init(&S, fxmem, 0); sm_jump(&S.master, 1.0f);
    /* (LoVE) the tremolo on SAMPLE (and on FM6 with lfo_fm); depth 0 and the
     * vibrato on FM6's held organ (SAMPLE's piano decays: its level is never steady) */
    gb_patch *p = &S.trk[1].patch;
    if (amp && !lfo_fm) { gb_patch_default(p, ENG_SAMPLE); p->poly = 2; gb_patch_set(p, SP_E0, TSET); gb_patch_set(p, SP_E4, 115); gb_patch_set(p, SP_SUS, 127); gb_patch_set(p, SP_E2, 0); }
    else organ_patch(1, 2);
    gb_patch_set(p, SP_ATK, 0);
    gb_patch_set(p, SP_LRATE, rate); gb_patch_set(p, SP_LWAVE, wave); gb_patch_set(p, SP_LPIT, pit); gb_patch_set(p, SP_LAMP, amp);
    S.trk[1].wheel = lfo_wheel;
    sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 81, 0.8f);   /* (high: a block holds periods whole enough)*/
    int32_t o[GB_BLOCK * 2];
    for (int b = 0; b < nblk; b++) { snd_render(&S, o); rms[b] = block_rms(o); }
    return 0;
}
static void lfo_test(void)
{
    printf("LFO: tremolo, vibrato, off at depth 0\n");
    enum { NB = 44100 / GB_BLOCK };                        /* a second */
    static double a[NB], b[NB];
    int r4 = 0; while (gb_lfo_hz((float)r4) < 4.0f) r4++;               /* RATE for 4 Hz */
    lfo_render(r4, 0, 0, 127, a, NB);
    /* (the level over 8 blocks, ~12 ms: a 64-frame block alone is shorter than the note's period) */
    for (int i = 0; i + 8 <= NB; i++) { double t = 0; for (int j = 0; j < 8; j++) t += a[i + j]; a[i] = t; }
    for (int i = NB - 7; i < NB; i++) a[i] = a[NB - 8];
    /* count the level's dips: local minima well under the mean, after the attack */
    double mean = 0; for (int i = 100; i < NB; i++) mean += a[i]; mean /= (NB - 100);
    int dips = 0, below = 0; for (int i = 100; i < NB; i++) { int lo = a[i] < 0.4 * mean; if (lo && !below) dips++; below = lo; }
    CHECK(dips >= 3 && dips <= 5, "%d dips in a second at 4 Hz (want ~4)", dips);
    lfo_render(r4, 0, 0, 0, b, NB);
    static double bw[NB];
    for (int i = 0; i + 8 <= NB; i++) { double t = 0; for (int j = 0; j < 8; j++) t += b[i + j]; bw[i] = t; }
    double mx = 0, mn = 1e9; for (int i = 100; i + 8 <= NB; i++) { if (bw[i] > mx) mx = bw[i]; if (bw[i] < mn) mn = bw[i]; }
    CHECK(mx < mn * 1.5, "depth 0: the level steady (%.3g .. %.3g)", mn, mx);
    /* vibrato: the same note sounds different with it, and returns (no drift): compare against no LFO */
    static double c[NB];
    lfo_render(r4, 0, 20, 0, c, NB);
    int differ = 0; for (int i = 0; i < NB; i++) if (c[i] != b[i]) differ = 1;
    CHECK(differ, "the vibrato changed nothing");
    /* (LoVE, Loup) HALO: LFO > AMP breathes its held organ too; the mod wheel down, none of the LFO */
    static double d[NB];
    for (int w = 1; w >= 0; w--) {
        lfo_fm = 1; lfo_wheel = (float)w; lfo_render(r4, 0, 0, 127, d, NB); lfo_fm = 0; lfo_wheel = 1.0f;
        for (int i = 0; i + 8 <= NB; i++) { double t = 0; for (int j = 0; j < 8; j++) t += d[i + j]; d[i] = t; }
        double dmx = 0, dmn = 1e9; for (int i = 100; i + 8 <= NB; i++) { if (d[i] > dmx) dmx = d[i]; if (d[i] < dmn) dmn = d[i]; }
        if (w) CHECK(dmx > dmn * 4.0, "HALO: LFO > AMP, the level breathes (%.3g .. %.3g)", dmn, dmx);
        else CHECK(dmx < dmn * 1.5, "HALO: the mod wheel down, the level steady (%.3g .. %.3g)", dmn, dmx);
    }
}


/* MONO, LEGATO, GLIDE and PRIO: one note at a time; legato keeps its voice; the glide slides; let go, back */
static int on_voices(int t, int *note, uint32_t *age)
{
    int n = 0;
    for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state == V_ON && S.v[i].track == t) { n++; if (note) *note = S.v[i].note; if (age) *age = S.v[i].age; }
    return n;
}
static void mono_test(void)
{
    printf("voices: MONO, LEGATO, GLIDE, PRIO\n");
    gb_owner k = GB_OWNER(OWN_KEY, 0);
    int note; uint32_t a1, a2;
    reset(); va_patch(1, 0.8f, 0.0f, 0.2f); gb_patch_set(&S.trk[1].patch, SP_VOICE, VM_MONO);
    snd_note_on(&S, k, 1, 60, 0.8f); run(2, 0, 0);
    snd_note_on(&S, k, 1, 64, 0.8f); run(2, 0, 0);
    CHECK(on_voices(1, &note, &a1) == 1 && note == 64, "MONO: one voice, the new note (%d voices)", on_voices(1, 0, 0));
    snd_note_off(&S, k, 1, 64); run(1, 0, 0);
    CHECK(on_voices(1, &note, &a2) == 1 && note == 60 && a2 == a1, "MONO: let go, back to the held note, legato (SLOOP)");
    snd_note_off(&S, k, 1, 60); run(1, 0, 0);
    CHECK(on_voices(1, 0, 0) == 0, "MONO: all let go, released");
    reset(); va_patch(1, 0.8f, 0.0f, 0.2f); gb_patch_set(&S.trk[1].patch, SP_VOICE, VM_LEGATO);
    snd_note_on(&S, k, 1, 60, 0.8f); run(4, 0, 0); on_voices(1, 0, &a1);
    snd_note_on(&S, k, 1, 67, 0.8f); run(1, 0, 0);
    CHECK(on_voices(1, &note, &a2) == 1 && note == 67 && a2 == a1, "LEGATO: the same voice moved to the new note");
    float maxstep; run(1, &maxstep, 0);
    CHECK(maxstep < 0.2f, "LEGATO: no jump (%.3f)", maxstep);
    reset(); va_patch(1, 0.8f, 0.0f, 0.2f); gb_patch_set(&S.trk[1].patch, SP_VOICE, VM_LEGATO); gb_patch_set(&S.trk[1].patch, SP_GLIDE, 64);
    snd_note_on(&S, k, 1, 48, 0.8f); run(2, 0, 0);
    snd_note_on(&S, k, 1, 60, 0.8f); run(4, 0, 0);
    float pm = 0; for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state == V_ON) pm = S.v[i].pitch;
    CHECK(pm > 48.5f && pm < 59.5f, "GLIDE: on its way after 6 ms (%.2f)", pm);
    run(400, 0, 0);
    for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state == V_ON) pm = S.v[i].pitch;
    CHECK(fabsf(pm - 60.0f) < 0.01f, "GLIDE: there in the end (%.3f)", pm);
    reset(); va_patch(1, 0.8f, 0.0f, 0.2f); gb_patch_set(&S.trk[1].patch, SP_VOICE, VM_MONO); gb_patch_set(&S.trk[1].patch, SP_PRIO, PR_LOW);
    snd_note_on(&S, k, 1, 60, 0.8f); snd_note_on(&S, k, 1, 67, 0.8f); run(1, 0, 0);
    CHECK(on_voices(1, &note, 0) == 1 && note == 60, "PRIO LOW: the lowest sounds (%d)", note);
    snd_note_on(&S, k, 1, 55, 0.8f); run(1, 0, 0);
    CHECK(on_voices(1, &note, 0) == 1 && note == 55, "PRIO LOW: a lower one takes over (%d)", note);
    snd_owner_off(&S, k); run(1, 0, 0);
    CHECK(on_voices(1, 0, 0) == 0 && S.trk[1].mono_n == 0, "MONO: panic leaves nothing held");
}

/* the master bus: at zero, nothing changes (to the bit); each does what it says; the punch-ins come and go */
static void play_some(void)                    /* a bright saw chord on track 1 and a beat on track 3 */
{
    va_patch(1, 1.0f, 0.0f, 0.3f); sm_jump(&S.trk[1].level, 0.6f);
    S.trk[3].patch.engine = ENG_DRUM; sm_jump(&S.trk[3].level, 0.7f);
    gb_owner k = GB_OWNER(OWN_KEY, 0);
    snd_note_on(&S, k, 1, 48, 0.8f); snd_note_on(&S, k, 1, 55, 0.8f); snd_note_on(&S, k, 1, 64, 0.8f);
}
static void play_organ(void)                   /* (LoVE) the same, a held organ chord: the 1/4 loop hears a change */
{
    organ_patch(1, 8); sm_jump(&S.trk[1].level, 0.6f);
    S.trk[3].patch.engine = ENG_DRUM; sm_jump(&S.trk[3].level, 0.7f);
    gb_owner k = GB_OWNER(OWN_KEY, 0);
    snd_note_on(&S, k, 1, 48, 0.8f); snd_note_on(&S, k, 1, 55, 0.8f); snd_note_on(&S, k, 1, 64, 0.8f);
}
static double hf_energy(int blocks)            /* the sum of squared differences: the highs */
{
    double e = 0; float prev = 0;
    for (int b = 0; b < blocks; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) { float d = snd_last_l[n] - prev; e += d * d; prev = snd_last_l[n]; } }
    return e;
}
static double blk_rms(int blocks)
{
    double e = 0;
    for (int b = 0; b < blocks; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) e += snd_last_l[n] * snd_last_l[n]; }
    return sqrt(e / (blocks * GB_BLOCK));
}
static void master_test(void)
{
    printf("master: DUST, DUCK, the filters, the throws\n");
    static int32_t ref[200][GB_BLOCK * 2];
    reset(); sm_jump(&S.master, 1.0f); play_some();
    for (int b = 0; b < 200; b++) snd_render(&S, ref[b]);
    reset(); sm_jump(&S.master, 1.0f); play_some(); S.dust = 0.0f; S.duck = 0.0f; sm_jump(&S.mfilt, 0.0f);
    int same = 1; for (int b = 0; b < 200; b++) { snd_render(&S, out); if (memcmp(out, ref[b], sizeof out)) same = 0; }
    CHECK(same, "everything at zero: not the same sound");
    reset(); sm_jump(&S.master, 1.0f); play_some(); run(20, 0, 0); double h0 = hf_energy(200);
    reset(); sm_jump(&S.master, 1.0f); play_some(); sm_jump(&S.mfilt, -0.7f); run(20, 0, 0); double h1 = hf_energy(200);
    reset(); sm_jump(&S.master, 1.0f); play_some(); sm_jump(&S.trk[1].filt, -0.7f); run(20, 0, 0); double h2 = hf_energy(200);
    reset(); sm_jump(&S.master, 1.0f); play_some(); sm_jump(&S.mfilt, 0.7f); run(20, 0, 0); double r3 = blk_rms(200);
    reset(); sm_jump(&S.master, 1.0f); play_some(); run(20, 0, 0); double r0 = blk_rms(200);
    printf("  highs: %.3g open, %.3g master LP, %.3g track LP; level %.3g open, %.3g master HP\n", h0, h1, h2, r0, r3);
    CHECK(h1 < h0 * 0.1 && h2 < h0 * 0.1, "the low-pass did not take the highs");
    CHECK(r3 < r0 * 0.5, "the high-pass did not take the body");
    /* the filter swept from end to end: no click */
    reset(); sm_jump(&S.master, 1.0f); play_some(); run(10, 0, 0);
    float worst = 0, ms;
    for (int i = 0; i <= 40; i++) { sm_set(&S.mfilt, -1.0f + 0.05f * (float)i); run(4, &ms, 0); if (ms > worst) worst = ms; }
    CHECK(worst < 0.25f, "the filter swept: a step of %.3f", worst);
    reset(); sm_jump(&S.master, 1.0f); play_some(); S.dust = 1.0f; S.playing = 1; run(20, 0, 0);
    float pk; run(200, &ms, &pk);
    CHECK(pk > 0.01f && pk < 1.0f, "DUST: the sound goes on (peak %.3f)", pk);
    /* DUCK: the synths dip after a kick, and come back */
    reset(); sm_jump(&S.master, 1.0f); va_patch(1, 0.5f, 0.0f, 0.3f); sm_jump(&S.trk[1].level, 0.6f); S.trk[3].patch.engine = ENG_DRUM;
    sm_jump(&S.trk[3].level, 0.0f); S.duck = 1.0f; S.beat = 22050.0f;
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 57, 0.8f); run(40, 0, 0);
    double before = blk_rms(20);
    snd_note_on(&S, GB_OWNER(OWN_SEQ, 3), 3, 0, 1.0f);
    double during = blk_rms(20); run(200, 0, 0); double after = blk_rms(20);
    printf("  DUCK: %.3g before, %.3g after the kick, %.3g later\n", before, during, after);
    CHECK(during < before * 0.5 && after > before * 0.8, "DUCK did not pump");
    /* the chorus: a send, so the dry centre gains a wide wet image (left and right differ) */
    reset(); sm_jump(&S.master, 1.0f); va_patch(1, 0.6f, 0.0f, 0.3f); sm_jump(&S.trk[1].level, 0.6f); sm_jump(&S.trk[1].send_cho, 1.0f);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 57, 0.8f); run(60, 0, 0);
    double side = 0; for (int i = 0; i < 100; i++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) side += fabsf(snd_last_l[n] - snd_last_r[n]); }
    CHECK(side > 1.0, "the chorus made no stereo (%.3g)", side);
    /* the echo throw: no send, and still an echo while held */
    reset(); sm_jump(&S.master, 1.0f); va_patch(1, 0.6f, 0.0f, 0.02f); sm_jump(&S.trk[1].level, 0.6f);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 57, 0.8f); run(20, 0, 0); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 57); run(100, 0, 0);
    double dry = blk_rms(300);
    reset(); sm_jump(&S.master, 1.0f); va_patch(1, 0.6f, 0.0f, 0.02f); sm_jump(&S.trk[1].level, 0.6f); sm_set(&S.throw_dly, 1.0f);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 57, 0.8f); run(20, 0, 0); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 57); run(100, 0, 0);
    double thrown = blk_rms(300);
    CHECK(thrown > dry * 5 + 1e-4, "the echo throw made no echo (%.3g vs %.3g)", thrown, dry);
}
/* (Loup 2026-12-23) the delay's memory, 12 bits a side: what is soft as in 16 bits, what is loud to half a step, and
 * the punch-ins that borrow it find what they wrote wherever in a block they begin */
void fx_delay(gb_sound *s, const float *dl, const float *dr, float *ol, float *or_);
static void dly_mem_test(void)
{
    printf("the delay's memory: soft as in 16 bits, loud to half a step, a tail to silence; the loops anywhere in a block\n");
    static float l[GB_BLOCK], r[GB_BLOCK]; reset();
    int soft = 0, loud = 0; float a, b;
    for (int k = 0; k < 400; k++) {
        float g = k < 100 ? 0.0624f : 0.063f * powf(1.0095f, (float)(k - 100)), pk = 0;                       /* (0.063 .. 1.07) */
        for (int n = 0; n < GB_BLOCK; n++) { l[n] = g * sinf((float)(n * (k + 3)) * 0.0371f); r[n] = -0.7f * l[GB_BLOCK - 1 - n] * (n & 1 ? 1.0f : 0.3f); }
        for (int n = 0; n < GB_BLOCK; n++) pk = fmaxf(pk, fmaxf(fabsf(l[n]), fabsf(r[n])));
        dl_write(fxmem, (uint32_t)(k * GB_BLOCK), l, r, GB_BLOCK);
        for (int n = 0; n < GB_BLOCK; n++) {
            dl_read(fxmem, (uint32_t)(k * GB_BLOCK + n), &a, &b);
            float x = gb_clampf(l[n], -1.0f, 1.0f), y = gb_clampf(r[n], -1.0f, 1.0f), e = fminf(pk, 1.0f) * (0.502f / 2047.0f) + (pk > 0.999f ? 0.0006f : 0.0f);
            if (pk <= 2047.0f / 32767.0f) soft += a != (float)(int)(x * 32767.0f) * (1.0f / 32767.0f) || b != (float)(int)(y * 32767.0f) * (1.0f / 32767.0f);
            else loud += fabsf(a - x) > e || fabsf(b - y) > e;
        }
    }
    CHECK(!soft && !loud, "the delay's memory: %d soft samples not as in 16 bits, %d loud ones too far", soft, loud);
    /* the longest echo, let die */
    reset(); S.dly_fb = 0.95f; S.dly_damp = 0.0f; sm_jump(&S.dly_time, 11025.0f);
    static float z[GB_BLOCK], ol[GB_BLOCK], or_[GB_BLOCK]; int q = 0;
    for (int n = 0; n < GB_BLOCK; n++) l[n] = r[n] = 0.9f * sinf((float)n * 0.1f);
    for (int k = 0; k < 40000 && S.dly_quiet < GB_DLY_FRAMES / GB_BLOCK; k++) { fx_delay(&S, k < 40 ? l : z, k < 40 ? r : z, ol, or_); q = k; }
    CHECK(S.dly_quiet >= GB_DLY_FRAMES / GB_BLOCK, "the delay's tail never falls silent");
    printf("  a tail at 95 %%: silent after %.0f s\n", q * GB_BLOCK / 44100.0);
    /* LOOP 1/16 and REVERSE begun at any frame: what is heard is what came in just before, then backwards */
    static float o[400 * GB_BLOCK]; double worst = 0;
    for (int fx = 0; fx < 2; fx++) for (int g = 0; g < 5; g++) {
        reset(); sm_jump(&S.master, 1.0f); S.beat = 22050.0f; S.pk_fade = 0; S.grid = (float)(g * 1111);
        va_patch(1, 0.7f, 0.0f, 0.02f); sm_jump(&S.trk[1].level, 0.6f); sm_jump(&S.trk[1].send_rev, 0.0f);
        int c0 = -1; gb_owner k = GB_OWNER(OWN_KEY, 0); int note = 40;
        snd_punch(&S, fx ? PK_REVERSE : PK_LOOP16);
        for (int b1 = 0; b1 < 400; b1++) {
            if (b1 % 7 == 0) { snd_note_off(&S, k, 1, note); note = 40 + (b1 * 5) % 24; snd_note_on(&S, k, 1, note, 0.8f); }
            snd_render(&S, out); S.grid += GB_BLOCK;
            if (c0 < 0 && S.pk.stage == 1) c0 = (b1 + 1) * GB_BLOCK - (int)S.pk.w;
            for (int n = 0; n < GB_BLOCK; n++) o[b1 * GB_BLOCK + n] = snd_last_l[n];
        }
        int L = (int)S.pk.len; double d = 0, en = 0;
        for (int i = 400; i < L - 40; i++) { d += fabs(o[c0 + L + i] - (fx ? o[c0 + L - 1 - i] : o[c0 + i])); en += fabs(o[c0 + L + i]); }
        if (d / en > worst) worst = d / en;
    }
    CHECK(worst < 0.01, "LOOP or REVERSE begun inside a block: not what came in (%.3g)", worst);
}
static void punch_test(void)
{
    printf("punch-ins: a loop repeats, all 27 come and go cleanly\n");
    /* LOOP 1/16 stopped: after its capture, the output repeats every 1/16 */
    reset(); sm_jump(&S.master, 1.0f); S.beat = 22050.0f; S.pk_fade = 0;
    va_patch(1, 0.7f, 0.0f, 0.02f); sm_jump(&S.trk[1].level, 0.6f); sm_jump(&S.trk[1].send_rev, 0.0f);
    gb_owner k = GB_OWNER(OWN_KEY, 0);
    static float o[400 * GB_BLOCK];
    int note = 40;
    snd_punch(&S, PK_LOOP16);
    for (int b = 0; b < 400; b++) {
        if (b % 7 == 0) { snd_note_off(&S, k, 1, note); note = 40 + (b * 5) % 24; snd_note_on(&S, k, 1, note, 0.8f); }
        snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) o[b * GB_BLOCK + n] = snd_last_l[n];
    }
    uint32_t L = S.pk.len;
    double diff = 0, en = 0;
    for (int i = 14000; i < 14000 + 4000; i++) { if ((i % L) < 40 || (i % L) > L - 40) continue; diff += fabs(o[i] - o[i + L]); en += fabs(o[i]); }
    CHECK(L == 5512 && S.pk.stage == 2 && diff < en * 0.01, "LOOP 1/16: the 1/16 again (len %u, %.3g of %.3g)", L, diff, en);
    snd_punch(&S, -1); run(10, 0, 0);
    CHECK(S.pk.fx < 0 && S.pk.lend == 0, "LOOP let go: the delay's memory back");
    /* every effect: held 0.3 s, let go: no NaN, no click, back to rest */
    float worst = 0; int bad = -1, idle = 0;
    static float ref[200 * GB_BLOCK];
    for (int fx = -1; fx < PK_N; fx++) {
        reset(); sm_jump(&S.master, 1.0f); S.beat = 11025.0f;     /* (240 BPM: the echo heard within the window) */ S.grid = 0.0f; play_organ(); sm_jump(&S.trk[1].send_rev, 0.3f); sm_jump(&S.trk[1].send_dly, 0.3f);
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 0, 1.0f);
        run(60, 0, 0);
        float ms, pk, m = 0; double d = 0;
        snd_punch(&S, fx);
        for (int b = 0; b < 200; b++) {
            S.grid += GB_BLOCK; run(1, &ms, &pk); if (ms > m) m = ms;
            for (int n = 0; n < GB_BLOCK; n++) { if (fx < 0) ref[b * GB_BLOCK + n] = snd_last_l[n]; else d += fabs(snd_last_l[n] - ref[b * GB_BLOCK + n]); }
        }
        if (fx < 0) continue;
        if (d < 1.0) { idle++; printf("  effect %d changed nothing (%.3g)\n", fx, d); }
        snd_punch(&S, -1);
        for (int b = 0; b < 40; b++) { S.grid += GB_BLOCK; run(1, &ms, &pk); if (ms > m) m = ms; }
        if (S.pk.fx >= 0 || S.freeze || S.hist_stop || S.pk.lend) { CHECK(0, "punch-in %d did not come back to rest", fx); }
        if (m > worst) { worst = m; bad = fx; }
    }
    printf("  the largest step: %.3f (effect %d)\n", worst, bad);
    CHECK(!idle, "%d punch-ins changed nothing", idle);
    CHECK(worst < 0.6f, "a punch-in clicked: a step of %.3f (effect %d)", worst, bad);
}

/* (LoVE) ACID, the 303: it sounds, an accent is louder, a note played while one is held slides (one voice) */
/* (LoVE) the 303's filter: ANALOG squeezes the resonance (lower peaks, bounded), 0 is Open303's line; the knobs glide */
static float acid303_peak(float an, int reso)
{
    static bass303_t b; bass303_init(&b); bass303_set_analog(&b, an);
    bass303_set(&b, BASS303_RESO, reso); bass303_set(&b, BASS303_ENVMOD, 100); bass303_set(&b, BASS303_CUTOFF, 40);
    float o[64], pk = 0.0f;
    for (int n = 0; n < 8; n++) {
        bass303_note_on(&b, 36 + n % 3 * 12, n % 2, 0);
        for (int k = 0; k < 120; k++) { bass303_render(&b, o, 64); for (int i = 0; i < 64; i++) { if (o[i] != o[i]) return 1e9f; if (fabsf(o[i]) > pk) pk = fabsf(o[i]); } }
        bass303_note_off(&b);
    }
    return pk;
}
static void acid303_filter_test(void)
{
    printf("(LoVE) the 303's filter: ANALOG, the knobs' glide\n");
    float clean = acid303_peak(0.0f, 127), half = acid303_peak(0.5f, 127), full = acid303_peak(1.0f, 127), low = acid303_peak(1.0f, 0);
    printf("  RESO 127 peaks: clean %.3f, analog .5 %.3f, analog 1 %.3f; RESO 0 analog 1 %.3f\n", clean, half, full, low);
    CHECK(full < half && half < clean, "303: ANALOG does not squeeze the resonance (%g %g %g)", clean, half, full);
    CHECK(full > 0.2f * clean && low < 2.0f, "303: ANALOG too strong or unbounded (%g, %g)", full, low);
    /* the switch on the track (FILTER TYPE on ACID): DIODE by default (0), PURE (1) the linear one, louder at RESO 127 */
    float tk[2];
    for (int a = 0; a < 2; a++) {
        reset(); sm_jump(&S.master, 1.0f);
        gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_ACID);
        gb_patch_set(p, SP_E1, 127); if (!a) gb_patch_set(p, SP_FTYPE, 1);
        sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 36, 0.8f);
        tk[a] = 0.0f;
        for (int b = 0; b < 60; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) if (fabsf(snd_last_l[n]) > tk[a]) tk[a] = fabsf(snd_last_l[n]); }
    }
    printf("  the track's switch, RESO 127 peaks: PURE %.3f, DIODE %.3f\n", tk[0], tk[1]);
    CHECK(tk[1] < 0.95f * tk[0] && tk[1] > 0.2f * tk[0], "303: the track's FILTER switch (%g, %g)", tk[0], tk[1]);
}
static void acid_test(void)
{
    printf("acid: the 303 sounds, accents, slides\n");
    {   /* (LoVE, Loup 2026-12-19: a saturation in the release) an accented note's release starts where the note was:
         * the envelope's push on the amp faded (6 ms), no more cut at once (-10 dB in 2 ms, a crackle) */
        static bass303_t b; float o[32], pre = 0.0f, post = 1e9f;
        bass303_init(&b); bass303_set_analog(&b, -1.0f);
        bass303_note_on(&b, 36, 1, 0);
        for (int s = 0; s < 2624; s += 32) { bass303_render(&b, o, 32); if (s >= 2624 - 1024) pre = fmaxf(pre, b.amp_y + (0.45f + 4.0f * b.accent_gain) * b.env_y); }
        bass303_note_off(&b);
        bass303_render(&b, o, 32); post = b.amp_y + b.boost * b.env_y;
        printf("  accented release: amp %.3f at note off, %.3f a block after\n", pre, post);
        CHECK(post > 0.8f * pre, "ACID: the accented release drops at once (%g -> %g)", pre, post);
    }
    float pk[4];   /* 0.8, the sequencer's ACCENT, velocity 127 (accented, Bassbot), velocity 126 (not) */
    static const float VA[4] = { 0.8f, 1.25f, 127.0f / 127.0f, 126.0f / 127.0f };
    for (int a = 0; a < 4; a++) {
        reset(); sm_jump(&S.master, 1.0f);
        gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_ACID);
        sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 36, VA[a]);
        pk[a] = 0.0f;
        for (int b = 0; b < 60; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) if (fabsf(snd_last_l[n]) > pk[a]) pk[a] = fabsf(snd_last_l[n]); }
        snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 36);
    }
    CHECK(pk[0] > 0.01f, "ACID silent (%g)", pk[0]);
    CHECK(pk[1] > pk[0] * 1.1f, "ACID: an accent not louder (%g, %g)", pk[0], pk[1]);
    printf("  peaks: 0.8 %.3f, ACCENT %.3f, vel 127 %.3f, vel 126 %.3f\n", pk[0], pk[1], pk[2], pk[3]);
    CHECK(pk[2] > pk[3] * 1.1f, "ACID: velocity 127 not accented (%g, %g)", pk[2], pk[3]);
    {   /* (LoVE) POLY: two notes, one 303, rendered once a block by the newest note's voice (twice was the release's artefacts) */
        float q[2];
        for (int a = 0; a < 2; a++) {
            reset(); sm_jump(&S.master, 1.0f);
            gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_ACID); if (a) gb_patch_set(p, SP_VOICE, VM_POLY);
            sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
            q[a] = 0.0f;   /* the steepest bend (2nd difference, across the blocks too): twice, each block a jump */
            float x1 = 0.0f, x2 = 0.0f;
            for (int r = 0; r < 12; r++) {   /* overlapping notes (an Ableton clip): the next on, then the last off */
                int nt = 36 + (r % 4) * 5;
                snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, nt, 0.8f);
                if (r) snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 36 + ((r + 3) % 4) * 5);
                for (int b = 0; b < 10; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) { float x = snd_last_l[n], d = fabsf(x - 2.0f * x1 + x2); if (r && d > q[a]) q[a] = d; x2 = x1; x1 = x; } }
            }
        }
        printf("  POLY: overlapping notes, steepest bend %.4f (LEGATO %.4f)\n", q[1], q[0]);
        CHECK(q[1] < 1.5f * q[0], "ACID POLY: the 303 rendered twice (%g, %g)", q[1], q[0]);
    }
    reset(); sm_jump(&S.master, 1.0f);
    gb_patch_default(&S.trk[1].patch, ENG_ACID);
    CHECK(gb_pv(S.trk[1].patch.p, SP_VOICE) == VM_LEGATO, "ACID: LEGATO by default");
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 36, 0.8f);
    for (int b = 0; b < 20; b++) snd_render(&S, out);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 43, 0.8f);
    for (int b = 0; b < 20; b++) snd_render(&S, out);
    CHECK(snd_voices(&S) == 1, "ACID: a slide, one voice (%d)", snd_voices(&S));
    snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 43); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 36);
    for (int b = 0; b < 3000; b++) snd_render(&S, out);
    CHECK(snd_voices(&S) == 0, "ACID: the voice ends");
}
/* (LoVE) the LXR kits (engine/lxr, via Tack) on the drum track: every sound of PULSE sounds and ends, bounded, as
 * loud as SLOOP's kits; a sound the engine computes only while it sounds; the accent louder; a hit on a busy engine
 * (the open hat, then the closed) ends the first voice; the kits change */
static float t_glue; static uint32_t t_glue_excl;     /* (the GLUE test's, set after the reset) */
static float lxr_hit(int kit, int lane, float vel, int blocks, int *left)
{
    reset(); S.glue = t_glue; S.glue_excl = t_glue_excl; sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
    sm_jump(&S.trk[3].send_rev, 0.0f); sm_jump(&S.trk[3].send_dly, 0.0f); sm_jump(&S.trk[3].send_cho, 0.0f);
    gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, kit);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, lane, vel); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, lane);
    float pk = 0.0f;
    for (int b = 0; b < blocks; b++) {
        snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) { float x = snd_last_l[n]; if (x != x) pk = 1e9f; if (fabsf(x) > pk) pk = fabsf(x); }
        if (b > 200 && !snd_voices(&S)) break;
    }
    if (left) *left = snd_voices(&S);
    return pk;
}
/* (LoVE) GLUE: off by default; a track left out of it sounds exactly as with GLUE off; on, it changes the level */
static void glue_test(void)
{
    printf("(LoVE) GLUE, the master's bus compressor\n");
    lxr_hit(GB_KIT_LXR, 0, 1.0f, 300, 0);                          /* (the engine's own state settled) */
    float off = lxr_hit(GB_KIT_LXR, 0, 1.0f, 300, 0);
    t_glue = 1.0f; t_glue_excl = 1u << 3;
    float ex = lxr_hit(GB_KIT_LXR, 0, 1.0f, 300, 0);
    t_glue_excl = 0;
    float on = lxr_hit(GB_KIT_LXR, 0, 1.0f, 300, 0);
    t_glue = 0.0f;
    printf("  kick peak: off %.3f, left out %.3f, on %.3f\n", off, ex, on);
    CHECK(fabsf(ex - off) < 0.01f * off, "glue: a track left out changed (%g, %g)", off, ex);
    CHECK(fabsf(on - off) > 0.02f * off, "glue: on did nothing (%g, %g)", off, on);
    CHECK(on == on && on < 1.5f, "glue: bounded (%g)", on);
}
/* (LoVE) the master's colour: a 303 held (RESO 0, open), its lows and highs measured after the master */
static double c_rms;
static void color_run(float tilt, float low, float drv, double *lo, double *hi, float *pk)
{
    reset(); sm_jump(&S.master, 1.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_ACID); gb_patch_set(p, SP_E1, 0); gb_patch_set(p, SP_E0, 100); gb_patch_set(p, SP_FTYPE, 1);   /* (PURE: the 303 unsqueezed) */
    sm_jump(&S.trk[1].level, 0.5f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
    S.tilt = tilt; S.lowsh = low; S.odrive = drv;
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 36, 0.8f);
    float a = 0, b = 0; *lo = *hi = 0; *pk = 0; c_rms = 0;
    for (int k = 0; k < 160; k++) {
        snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) {
            float x = snd_last_l[n];
            a += (x - a) * 0.02f; b += (x - b) * 0.35f;             /* (~140 Hz; above ~3 kHz: x - b) */
            if (k >= 40) { c_rms += x * x; *lo += a * a; *hi += (x - b) * (x - b); if (fabsf(x) > *pk) *pk = fabsf(x); }
        }
    }
}
static void color_test(void)
{
    printf("(LoVE) the master's colour: TILT, LOW, DRIVE\n");
    double l0, h0, l1, h1, l2, h2, l3, h3; float p0, p1, p2, p3;
    color_run(0, 0, 0, &l0, &h0, &p0); double r0 = c_rms;
    color_run(0, 1, 0, &l1, &h1, &p1); color_run(1, 0, 0, &l2, &h2, &p2); color_run(0, 0, 1, &l3, &h3, &p3); double r3 = c_rms;
    double dl = 10 * log10(l1 / l0), dt = 10 * log10((h2 / l2) / (h0 / l0));
    double dd = 20 * log10(p0 / sqrt(r0 / 120 / GB_BLOCK)) - 20 * log10(p3 / sqrt(r3 / 120 / GB_BLOCK)), dv = 10 * log10(r3 / r0);
    printf("  LOW +1: lows %+.1f dB; TILT +1: highs over lows %+.1f dB; DRIVE 1: crest %.1f dB lower, level %+.1f dB, peak %.3f (flat %.3f)\n", dl, dt, dd, dv, p3, p0);
    CHECK(dl > 3.0 && dl < 7.0, "colour: LOW +1 (%g dB)", dl);
    CHECK(dt > 3.0 && dt < 12.0, "colour: TILT +1 (%g dB)", dt);
    CHECK(dd > 1.0 && fabs(dv) < 6.0 && p3 <= 0.9f && p3 == p3, "colour: DRIVE squeezes the peaks, its level kept, bounded (%g dB, %g dB, %g)", dd, dv, p3);
}
static void lxr_test(void)
{
    printf("lxr: the LXR kits on the drum track\n");
    double e = 0; int stuck = 0, silent = 0; float worst = 0.0f;
    for (int l = 0; l < 16; l++) {
        int left; float pk = lxr_hit(GB_KIT_LXR, l, 1.0f, 7000, &left);   /* (the init kit's cymbal: ~8 s) */
        if (left) { stuck++; printf("  sound %d still sounds after 10 s\n", l); }
        if (pk < 1e-3f) { silent++; printf("  sound %d silent\n", l); }
        if (pk > worst) worst = pk;
        e += 20.0 * log10(pk + 1e-9) / 16.0;
    }
    printf("  PULSE %.1f dB, peak %.2f\n", e, worst);
    CHECK(!stuck && !silent && worst < 1.5f, "lxr: stuck %d, silent %d, peak %.2f", stuck, silent, worst);
    CHECK(e > -12.0 && e < -5.0, "lxr: PULSE at %.1f dB, -12 .. -5 (LoVE 2026-12-20: 4 dB under SLOOP's kits, level with the synths)", e);
    float soft = lxr_hit(GB_KIT_LXR, 2, 0.6f, 100, 0), acc = lxr_hit(GB_KIT_LXR, 2, 1.25f, 100, 0);
    CHECK(acc > soft * 1.2f, "lxr: the accent not louder (%g, %g)", soft, acc);
    for (int k = 1; k < 5; k++) { float pk = lxr_hit(GB_KIT_LXR + k, 0, 1.0f, 300, 0); CHECK(pk > 0.01f && pk < 1.5f, "lxr: %s's kick %g", gb_dkit_names[GB_KIT_LXR + k], pk); }
    /* the open hat, then the closed one on the same engine: one voice left */
    reset(); sm_jump(&S.master, 1.0f);
    gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 5, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, 5);
    for (int b = 0; b < 10; b++) snd_render(&S, out);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 4, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, 4);
    for (int b = 0; b < 3; b++) snd_render(&S, out);
    CHECK(snd_voices(&S) == 1, "lxr: the closed hat ends the open one (%d voices)", snd_voices(&S));
}
/* every engine: notes low to high, every choice of its first parameters: no NaN, bounded, silent once released;
 * and what a voice costs here against the VA (the FM-1 is ~ the same ratio) */
#include <time.h>
static void engines_test(void)
{
    printf("engines: every one sounds, stays bounded, ends\n");
    for (int e = 0; e < ENG_N; e++) {
        if (e == ENG_DRUM) continue;
        float worst = 0; int bad = 0, stuck = 0;
        for (int trial = 0; trial < 12; trial++) {
            reset(); sm_jump(&S.master, 1.0f);
            gb_patch *p = &S.trk[1].patch; gb_patch_default(p, e);
            uint32_t r = 77u + (uint32_t)trial * 911u;
            for (int i = 0; i < SP_N; i++) { r ^= r << 13; r ^= r >> 17; r ^= r << 5; p->p[i] = (float)(r >> 8) * (1.0f / 16777216.0f); }
            gb_patch_set(p, SP_ATK, 10); gb_patch_set(p, SP_DEC, 64); gb_patch_set(p, SP_SUS, 90); gb_patch_set(p, SP_REL, 40);
            gb_patch_set(p, SP_VOICE, trial % 4); gb_patch_set(p, SP_LSYNC, 0); gb_patch_set(p, SP_ESYNC, 0); gb_patch_set(p, SP_GLIDE, 20);
            sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
            int note = 24 + trial * 8;
            snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, note, 1.0f);
            for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) { float x = snd_last_l[n]; if (x != x) bad = 1; if (fabsf(x) > worst) worst = fabsf(x); } }
            snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, note);
            for (int b = 0; b < 3000; b++) snd_render(&S, out);
            if (snd_voices(&S)) stuck++;
        }
        CHECK(!bad && !stuck, "%s: NaN %d, voices left %d", gb_engines[e]->name, bad, stuck);
        /* the cost: 16 voices, 2000 blocks */
        reset(); gb_patch *p = &S.trk[1].patch; gb_patch_default(p, e); p->poly = 16;
        gb_patch_set(p, SP_SUS, 127);
        for (int k = 0; k < 16; k++) snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 40 + k * 2, 0.8f);
        clock_t t0 = clock(); for (int b = 0; b < 2000; b++) snd_render_voices(&S, &dbg_bus, 0, 1); double us = (double)(clock() - t0) / CLOCKS_PER_SEC * 1e6 / (2000.0 * 16.0);
        printf("  %-8s peak %.2f, a voice %.2f us a block\n", gb_engines[e]->name, worst, us);
    }
}


#include "../engine/sample.h"

/* (LoVE) the kits: the LXR kits in lxr_test; SLOOP's synthesised kits are gone */

/* the INSERT: every type changes the sound, bounded, and OFF / MIX 0 is the dry track bit for bit; the SLICER: GATE
 * closes the '.' steps on the transport's grid, STUT repeats the live step in them */
static float tfx_play(int ity, int mix, int slcr, int pat, float *step_rms, float *ref)
{
    reset(); sm_jump(&S.master, 1.0f); va_patch(1, 0.6f, 0.0f, 0.3f); sm_jump(&S.trk[1].level, 1.0f);
    sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f); sm_jump(&S.trk[1].send_cho, 0.0f);
    gb_patch *p = &S.trk[1].patch;
    gb_patch_set(p, SP_SUS, 127); gb_patch_set(p, SP_ITYPE, ity); gb_patch_set(p, SP_IMIX, mix);
    gb_patch_set(p, SP_SLCR, slcr); gb_patch_set(p, SP_SLPAT, pat); gb_patch_set(p, SP_SLRATE, 1);
    S.beat = 22050.0f; S.grid = 0.0f; S.bar = 0;                /* 120 BPM: a 1/16 step = 5512.5 frames */
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 48, 1.0f);
    float worst = 0.0f, d = 0.0f; double e[16] = { 0 };
    for (int b = 0; b < 1378; b++) {                           /* a bar */
        snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) {
            float x = snd_last_l[n]; int f = b * GB_BLOCK + n;
            if (x != x || fabsf(x) > worst) worst = x != x ? 99.0f : fabsf(x);
            if (ref) { if (step_rms == 0) ref[f] = x; else d = gb_maxf(d, fabsf(x - ref[f])); }
            e[(int)((float)f / 5512.5f) & 15] += (double)x * x;
        }
        S.grid += GB_BLOCK; if (S.grid >= 4.0f * S.beat) { S.grid -= 4.0f * S.beat; S.bar++; }
    }
    if (step_rms) for (int k = 0; k < 16; k++) step_rms[k] = (float)sqrt(e[k] / 5512.5);
    return ref && step_rms ? d : worst;
}
static float tfx_ref[1378 * GB_BLOCK];
/* (LoVE) the drives' aliases: a 1.5 kHz sine through SOFT HARD FOLD FUZZ at full DRIVE (TONE open, LEVEL 0 dB,
 * MIX full), the energy off its harmonics (the aliases, folded back), dB under the whole */
static double ins_alias(int ty)
{
    reset();
    gb_patch *p = &S.trk[1].patch;
    gb_patch_set(p, SP_ITYPE, ty); gb_patch_set(p, SP_IMIX, 127); gb_patch_set(p, SP_IA, 127); gb_patch_set(p, SP_IB, 127); gb_patch_set(p, SP_IC, 112);
    S.trk[1].ks[KS_IA] = 127.0f; S.trk[1].ks[KS_IB] = 127.0f; S.trk[1].ks[KS_IC] = 112.0f;
    enum { NA = 8192, SKIP = 4096 };
    static float y[NA + SKIP];
    float l[GB_BLOCK], r[GB_BLOCK]; const double f0 = 1503.0;
    for (int b = 0; b < (NA + SKIP) / GB_BLOCK; b++) {
        for (int n = 0; n < GB_BLOCK; n++) { int i = b * GB_BLOCK + n; l[n] = r[n] = 0.4f * (float)sin(6.283185307179586 * f0 * i / 44100.0); }
        tfx_insert(&S, 1, l, r);
        for (int n = 0; n < GB_BLOCK; n++) y[b * GB_BLOCK + n] = l[n];
    }
    double all = 0, off = 0;
    for (int k = 1; k < NA / 2; k++) {
        double re = 0, im = 0, w = 6.283185307179586 * k / NA;
        for (int i = 0; i < NA; i++) { double h = 0.5 - 0.5 * cos(6.283185307179586 * i / NA), x = y[SKIP + i] * h; re += x * cos(w * i); im -= x * sin(w * i); }
        double e = re * re + im * im, fk = k * 44100.0 / NA, hm = fk / f0;
        all += e;
        if (fabs(hm - floor(hm + 0.5)) * f0 > 30.0) off += e;
    }
    return 10.0 * log10(off / all);
}
/* (LoVE) SOFT PAD under a fast ARP (C E G, 80 ms notes, half gated): as loud as the chord held, near enough (the
 * twin's arpall: each ARP note from silence never rose, 30 times quieter) */
static float arp_pad(int arp)
{
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, 4); p->poly = 6;
    static const int ch[3] = { 60, 64, 67 };
    gb_owner o = GB_OWNER(arp ? OWN_ARP : OWN_KEY, 0);
    if (!arp) for (int k = 0; k < 3; k++) snd_note_on(&S, o, 1, ch[k], 0.8f);
    float pk = 0.0f;
    for (int b = 0; b < 2000; b++) {
        if (arp && b % 55 == 0) snd_note_on(&S, o, 1, ch[(b / 55) % 3], 0.8f);
        if (arp && b % 55 == 27) snd_note_off(&S, o, 1, ch[(b / 55) % 3]);
        snd_render(&S, out);
        if (b > 1400) for (int n = 0; n < GB_BLOCK; n++) pk = gb_maxf(pk, fabsf(snd_last_l[n]));
    }
    return pk;
}
static void tfx_test(void)
{
    {
        double a[4]; for (int t = 0; t < 4; t++) a[t] = ins_alias(1 + t);
        printf("  aliases at full DRIVE, 1.5 kHz: SOFT %.1f, HARD %.1f, FOLD %.1f, FUZZ %.1f dB\n", a[0], a[1], a[2], a[3]);
        /* (before the ADAA: -33.9, -25.9, -0.5, -27.0) */
        CHECK(a[0] < -38.0 && a[1] < -32.0 && a[2] < -4.0 && a[3] < -33.0, "INSERT: the drives alias (%g %g %g %g)", a[0], a[1], a[2], a[3]);
    }
    {
        float held = arp_pad(0), arp = arp_pad(1);
        printf("  SOFT PAD peaks: the chord held %.4f, under a fast ARP %.4f\n", held, arp);
        CHECK(arp > 0.3f * held, "SOFT PAD silent under the ARP (%g, held %g)", arp, held);
    }
    printf("insert and slicer\n");
    float st[16];
    tfx_play(0, 127, 0, 1, 0, tfx_ref);                         /* the dry track */
    float off = tfx_play(0, 127, 0, 1, st, tfx_ref), mix0 = tfx_play(1, 0, 0, 1, st, tfx_ref);
    CHECK(off == 0.0f && mix0 == 0.0f, "INSERT OFF / MIX 0 changed the track (%g %g)", off, mix0);
    int idle = 0; float worst = 0.0f;
    for (int ty = 1; ty <= 8; ty++) {
        float dd = tfx_play(ty, 127, 0, 1, st, tfx_ref), pk = tfx_play(ty, 127, 0, 1, 0, 0);
        if (dd < 0.01f) { idle++; printf("  insert %d changed nothing (%g)\n", ty, dd); }
        if (pk > worst) worst = pk;
    }
    CHECK(!idle && worst < 3.0f, "INSERT: %d types idle, peak %.2f", idle, worst);
    /* GATE, pattern 7 (x...x...x...x...) */
    tfx_play(0, 127, 1, 7, st, 0);
    float open = (st[0] + st[4] + st[8] + st[12]) * 0.25f, shut = (st[2] + st[6] + st[10] + st[14]) * 0.25f;
    printf("  GATE: open steps %.3f, closed %.4f\n", open, shut);
    CHECK(open > 0.05f && shut < open * 0.02f, "GATE: open %.3f closed %.4f", open, shut);
    /* STUT, pattern 6 (xxxx....xxxx....): the '.' steps hear the repeat, as loud as the live sound about */
    extern uint32_t tfx_decodes; tfx_decodes = 0;
    tfx_play(0, 127, 2, 6, st, 0);
    float live = (st[1] + st[2] + st[3]) / 3.0f, rep = (st[5] + st[6] + st[7]) / 3.0f;
    printf("  STUT: live %.3f, repeated %.3f; %u decodes in the bar (%u frames)\n", live, rep, tfx_decodes, 1378u * GB_BLOCK);
    CHECK(tfx_decodes < 1378u * GB_BLOCK, "STUT: the repeat decoded %u samples for a bar of %u frames (it must be about half)", tfx_decodes, 1378u * GB_BLOCK);
    CHECK(rep > live * 0.5f && rep < live * 1.5f, "STUT: live %.3f repeated %.3f", live, rep);
}

/* FM6's bank: a packed voice (the classic 128 bytes) read back as the patch it was packed from, and played */
static void fm6_bank_test(void)
{
    printf("fm6 bank: a packed voice\n");
    const fm6_patch *f = &fm6_factory[3]; uint8_t m[128]; memset(m, 0, sizeof m);
    for (int k = 0; k < 6; k++) {
        uint8_t *b = m + 17 * (5 - k); const fm6_op *o = &f->op[k];
        for (int j = 0; j < 4; j++) { b[j] = o->r[j]; b[4 + j] = o->l[j]; }
        b[8] = o->bp; b[9] = o->ld; b[10] = o->rd; b[11] = (uint8_t)(o->lc | o->rc << 2); b[12] = (uint8_t)(o->rs | o->det << 3);
        b[13] = (uint8_t)(o->ams | o->kvs << 2); b[14] = o->ol; b[15] = (uint8_t)(o->mode | o->fc << 1); b[16] = o->ff;
    }
    for (int j = 0; j < 4; j++) { m[102 + j] = f->pr[j]; m[106 + j] = f->pl[j]; }
    m[110] = (uint8_t)(f->alg - 1); m[111] = (uint8_t)(f->fb | f->oks << 3); m[112] = f->lfs; m[113] = f->lfd; m[114] = f->lpmd; m[115] = f->lamd;
    m[116] = (uint8_t)(f->lks | f->lfw << 1 | f->lpms << 4); m[117] = f->trnsp;
    fm6_user_set(1, 8 + 4, m);
    fm6_patch g = fm6_user[1]; g.name = f->name;
    CHECK(!memcmp(&g, f, sizeof g) && fm6_user_id[1] == 12, "FM6: the packed voice differs from its patch");
    reset(); gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, 12);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 1.0f);
    double a = 0; for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) a += fabs(snd_last_l[n]); }
    CHECK(a > 1.0, "FM6: the bank voice is silent");
}

/* the user slots (SLOOP's USR1..4): a slot made from the bank's piano and kit zones; SAMPLE, GRAIN and a user kit
 * play it */
static uint8_t uslot[0x14000];
static double play_rms(int eng, int e0, int t, int note, int blocks)
{
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[t].level, 1.0f);
    gb_patch *p = &S.trk[t].patch; gb_patch_default(p, eng); gb_patch_set(p, SP_E0, e0); gb_patch_set(p, SP_SUS, 127);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), t, note, 1.0f);
    double a = 0; for (int b = 0; b < blocks; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) a += (double)snd_last_l[n] * snd_last_l[n]; }
    return sqrt(a / (blocks * (double)GB_BLOCK));
}
/* (3.4.2, issue #25) a drum sound's own level: -6 dB is half as loud, the others not changed; its decay kept; an old
 * byte (decay alone) reads level 0 */
static double drum_rms(int lane, int lev)
{
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[0].level, 1.0f);
    gb_patch *p = &S.trk[0].patch; gb_patch_default(p, ENG_DRUM); p->poly = 8; p->ddec[lane] = gb_dpack(-1, lev);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, lane, 0.2f);   /* (soft: under the master's limiter) */
    double a = 0; for (int b = 0; b < 60; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) a += (double)snd_last_l[n] * snd_last_l[n]; }
    return sqrt(a / (60.0 * GB_BLOCK));
}
static void drum_level_test(void)
{
    printf("a drum sound's own level (#25)\n");
    int ok = 1;
    for (int d = -4; d <= 3; d++) for (int l = GB_DLEV_MIN; l <= GB_DLEV_MAX; l++) { int8_t b = gb_dpack(d, l); if (GB_DDEC(b) != d || gb_dlev(b) != l) ok = 0; }
    for (int d = -4; d <= 3; d++) if (gb_dlev((int8_t)d) != 0 || GB_DDEC((int8_t)d) != d) ok = 0;
    CHECK(ok, "the decay and level don't pack and unpack");
    double a = drum_rms(2, 0), b = drum_rms(2, -6), c = (drum_rms(0, 0), drum_rms(0, 0));   /* (LoVE: the kick's decay set once, before) */
    CHECK(a > 1e-4 && fabs(b / a - 0.501) < 0.03, "the snare at -6 dB: %.3f of its level", a > 0 ? b / a : 0.0);
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[0].level, 1.0f);
    gb_patch *q = &S.trk[0].patch; gb_patch_default(q, ENG_DRUM); q->poly = 8; q->ddec[0] = gb_dpack(-1, 0); q->ddec[2] = gb_dpack(-1, -12);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 0, 0.2f);
    double k = 0; for (int i = 0; i < 60; i++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) k += (double)snd_last_l[n] * snd_last_l[n]; }
    k = sqrt(k / (60.0 * GB_BLOCK));
    CHECK(c > 1e-4 && fabs(k / c - 1.0) < 0.01, "the kick changed with the snare's level (%.3f)", c > 0 ? k / c : 0.0);
}
/* (LoVE, project 24) PULSE: each drum sound's own MODEL and values (dv), PAN CHOKE VELO (dy) */
static float dm_buf[2][200 * GB_BLOCK];
typedef struct { int f, v; } dm_set;
static double dm_run2(int lane, const dm_set *set, int n, float vel)   /* the sound, its knobs set, hit once */
{
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
    sm_jump(&S.trk[3].send_rev, 0.0f); sm_jump(&S.trk[3].send_dly, 0.0f); sm_jump(&S.trk[3].send_cho, 0.0f);
    gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
    for (int i = 0; i < n; i++) {
        if (set[i].f == GB_DK_MODEL) drum_dv_model(p->dv[lane], lane, set[i].v);
        else { int g = drum_knob_get(p, lane, set[i].f); drum_knob_turn(p, lane, set[i].f, set[i].v - g); }
    }
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, lane, vel); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, lane);
    double a = 0;
    for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int k = 0; k < GB_BLOCK; k++) { dm_buf[0][b * GB_BLOCK + k] = snd_last_l[k]; dm_buf[1][b * GB_BLOCK + k] = snd_last_r[k]; a += (double)snd_last_l[k] * snd_last_l[k]; } }
    return sqrt(a / (200.0 * GB_BLOCK));
}
static double dm_run(int lane, int f, int val, float vel) { dm_set x = { f, val }; return dm_run2(lane, &x, f < 0 ? 0 : 1, vel); }
static void dm_feat(const float *a, double *f)    /* its envelope (6 spans' RMS, log) and its brightness */
{
    static const int E[7] = { 0, 1, 3, 8, 20, 60, 200 };
    double d = 0, e = 0;
    for (int k = 0; k < 6; k++) {
        double s = 0; for (int i = E[k] * GB_BLOCK; i < E[k + 1] * GB_BLOCK; i++) s += (double)a[i] * a[i];
        f[k] = log(sqrt(s / ((E[k + 1] - E[k]) * GB_BLOCK)) + 1e-3);   /* (under -60 dB: silence) */
    }
    for (int i = 1; i < 200 * GB_BLOCK; i++) { d += (double)(a[i] - a[i - 1]) * (a[i] - a[i - 1]); e += (double)a[i] * a[i]; }
    f[6] = log(e > 0 ? sqrt(d / e) + 1e-5 : 1e-5);
    d = e = 0; for (int i = 1; i < 4 * GB_BLOCK; i++) { d += (double)(a[i] - a[i - 1]) * (a[i] - a[i - 1]); e += (double)a[i] * a[i]; }
    f[7] = log(e > 0 ? sqrt(d / e) + 1e-5 : 1e-5);         /* (the hit's own brightness: its click, SNAP) */
}
static double dm_diff(const float *a, const float *b)   /* how unlike, as heard: the largest log ratio of the features */
{
    double fa[8], fb[8], m = 0; dm_feat(a, fa); dm_feat(b, fb);
    for (int k = 0; k < 8; k++) m = fmax(m, fabs(fa[k] - fb[k]));
    return m;
}
static void pulse_test(void)
{
    printf("(LoVE) PULSE: each drum sound's own model and values\n");
    static float ref[200 * GB_BLOCK];
    /* the defaults are the init kit's sounds (no engine needed for them) */
    static const int8_t TL[LLXR_TRIGS] = { 0, 1, 7, 2, 15, 13, 5 };   /* a key on each trigger (not CLAP: its own model; the hats and cymbals: WAVE BRONZE, below) */
    int bad = 0;
    for (int t = 0; t < LLXR_TRIGS; t++) { uint8_t d[GB_DV_N]; drum_dv_default(d, TL[t]);
        if (d[0] != llxr_model_of(t)) bad++;
        if (t == 6) { if (d[1 + LLXR_WAVE] != 7) bad++; continue; }
        for (int r = 0; r < LLXR_NROW; r++) if (d[1 + r] != llxr_row_init(t, r)) { bad++; printf("  trigger %d row %d: %d, the kit %d\n", t, r, d[1 + r], llxr_row_init(t, r)); } }
    CHECK(!bad, "PULSE's defaults are not the init kit's (%d)", bad);
    /* each knob a sound has changes what it plays (some only with another up: CLICK with SNAP, the ratio with GRIT,
     * RESO with TONE down, BEND with PUNCH) */
    static const int lanes[4] = { 0, 2, 11, 4 };            /* DRUM, SNARE, CYMBAL, HAT */
    gb_patch q; gb_patch_default(&q, ENG_DRUM); gb_patch_set(&q, SP_E0, GB_KIT_LXR);
    for (int l = 0; l < 16; l++) drum_dv_default(q.dv[l], l);
    int named = 0, weak = 0;
    for (int j = 0; j < 4; j++) {
        int l = lanes[j];
        for (int f = GB_DK_PITCH; f < GB_DK_N; f++) {
            if (f == GB_DK_PAN || f == GB_DK_CHOKE || f == GB_DK_VELO) continue;
            const char *nm = drum_knob_name(&q, l, f);
            if (!nm) continue;
            named++;
            dm_set st[2]; int n = 0;
            if (f == GB_DK_CLICK) st[n++] = (dm_set){ GB_DK_SNAP, 120 };
            if (f == GB_DK_RATIO) st[n++] = (dm_set){ GB_DK_GRIT, 110 };
            if (f == GB_DK_RESO || f == GB_DK_TYPE) st[n++] = (dm_set){ GB_DK_TONE, 80 };
            if (f == GB_DK_BEND) st[n++] = (dm_set){ GB_DK_PUNCH, 110 };
            dm_run2(l, st, n, 1.0f); dm_run2(l, st, n, 1.0f); memcpy(ref, dm_buf[0], sizeof ref);
            int g = drum_knob_get(&q, l, f), lo = drum_knob_min(f), hi = drum_knob_max(&q, l, f);
            st[n] = (dm_set){ f, f == GB_DK_TYPE && !g ? 1 : g - lo > hi - g ? lo : hi };   /* (TYPE: LP to HP, the farthest apart on noise) */
            dm_run2(l, st, n + 1, 1.0f); double dd = dm_diff(ref, dm_buf[0]);
            printf("  sound %2d %-7s %3d -> %3d: %.3f\n", l, nm, g, st[n].v, dd);
            if (dd < 0.05) weak++;
        }
    }
    CHECK(named > 50 && weak == 0, "PULSE: %d knobs, %d change too little", named, weak);
    CHECK(!drum_knob_name(&q, 4, GB_DK_PUNCH) && drum_knob_name(&q, 0, GB_DK_PUNCH) && !strcmp(drum_knob_name(&q, 2, GB_DK_GRIT), "NOISE")
          && !strcmp(drum_knob_name(&q, 0, GB_DK_GRIT), "FM") && !strcmp(drum_knob_name(&q, 4, GB_DK_GRIT), "WASH"), "PULSE's knob names");
    /* MODEL: the kick turned into a SNARE plays the snare's sound */
    dm_run(2, -1, 0, 1.0f); dm_run(2, -1, 0, 1.0f); memcpy(ref, dm_buf[0], sizeof ref);
    { gb_patch *p = &q; drum_knob_turn(p, 0, GB_DK_MODEL, 1); CHECK(p->dv[0][0] == LLXR_M_SNARE && p->dv[0][1 + LLXR_PITCH] == 45, "MODEL: a detent, the snare's values"); }
    dm_run(0, GB_DK_MODEL, LLXR_M_SNARE, 1.0f); double ms = dm_diff(ref, dm_buf[0]);
    CHECK(ms < 0.15, "the kick as a SNARE: not the snare (%.3f)", ms);   /* (two hits of noise: never alike) */
    dm_run(0, GB_DK_MODEL, LLXR_M_CLAP, 1.0f); double mc = dm_diff(ref, dm_buf[0]);
    CHECK(mc > 0.2, "the CLAP is the snare (%.3f)", mc);
    /* (Loup 2026-12-09) the factory kits 606 707 808 909 BREAK: every sound plays, stays bounded, ends (a crash: ~10 s); a kit unlike INIT */
    for (int k = 0; k < DRUM_NFKIT; k++) {
        reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
        gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
        drum_kit_factory(p->dv, k);
        int bad = 0, same = 1; uint8_t d[GB_DV_N];
        for (int l = 0; l < 16; l++) {
            drum_dv_default(d, l); if (memcmp(d, p->dv[l], GB_DV_N)) same = 0;
            for (int r = 0; r < LLXR_NROW; r++) if (p->dv[l][1 + r] > llxr_row_max(r)) bad++;
            snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, l, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, l);
            float pk = 0; int b = 0;
            for (; b < 8000 && snd_voices(&S); b++) { snd_render(&S, out); for (int i = 0; i < GB_BLOCK; i++) { float a = fabsf(snd_last_l[i]); if (a > pk) pk = a; } }
            if (b >= 8000 || pk < 0.01f || pk > 1.5f || pk != pk) { bad++; printf("  %s sound %d: peak %g, %d blocks\n", drum_fkit_names[k], l, pk, b); }
        }
        CHECK(!bad && !same, "factory kit %s: %d bad, same as INIT %d", drum_fkit_names[k], bad, same);
    }
    /* (Loup 2026-12-09) the CLAP on its own voice: with the SNARE, both ring */
    {
        reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
        gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
        CHECK(p->dv[3][0] == LLXR_M_CLAP && !strcmp(drum_knob_name(p, 3, GB_DK_PUNCH), "CLAPS") && !drum_knob_name(p, 3, GB_DK_WAVE), "the CLAP key: the CLAP, its knobs");
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 2, 1.0f); snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 3, 1.0f);
        for (int b = 0; b < 20; b++) snd_render(&S, out);
        int nv = snd_voices(&S), b = 0;
        for (; b < 3000 && snd_voices(&S); b++) snd_render(&S, out);
        CHECK(nv == 2 && b < 3000, "SNARE and CLAP together: %d voices, ended %d", nv, b < 3000);
    }
    /* a shaped sound leaves nothing on its engine for the next: the toms shaped, then the rim key (DECAY 40: its
     * oscillator's phase at the hit, free running, matters little) as it is alone */
    double c0 = dm_run(7, GB_DK_DECAY, 40, 1.0f); memcpy(ref, dm_buf[0], sizeof ref);
    {
        reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
        sm_jump(&S.trk[3].send_rev, 0.0f); sm_jump(&S.trk[3].send_dly, 0.0f); sm_jump(&S.trk[3].send_cho, 0.0f);
        gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
        drum_knob_turn(p, 7, GB_DK_DECAY, 40 - drum_knob_get(p, 7, GB_DK_DECAY));
        for (int e = 0; e < 3; e++) { int l = e == 1 ? 10 : e ? 14 : 9;
            drum_knob_turn(p, l, GB_DK_TONE, -90); drum_knob_turn(p, l, GB_DK_DRIVE, 60); drum_knob_turn(p, l, GB_DK_WAVE, 3); drum_knob_turn(p, l, GB_DK_GRIT, 90);
            snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, l, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, l); snd_render(&S, out); }
        for (int b = 0; b < 4000 && snd_voices(&S); b++) snd_render(&S, out);
        for (int b = 0; b < 3000; b++) snd_render(&S, out);       /* (the master's limiter back at rest) */
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 7, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, 7);
        double a = 0; for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int k = 0; k < GB_BLOCK; k++) { dm_buf[0][b * GB_BLOCK + k] = snd_last_l[k]; a += (double)snd_last_l[k] * snd_last_l[k]; } }
        double c1 = sqrt(a / (200.0 * GB_BLOCK)), dd = dm_diff(ref, dm_buf[0]);
        printf("  the rim after shaped toms: %.3f of its level, %.3f unlike\n", c1 / c0, dd);
        CHECK(fabs(c1 / c0 - 1.0) < 0.02 && dd < 0.05, "the rim after shaped toms: %.3f of its level, %.3f unlike", c1 / c0, dd);
    }
    /* the 3 DRUM engines shared: the two toms (one engine before) ring together, a 4th drum takes the oldest */
    {
        reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
        gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR); p->poly = 8;
        for (int l = 0; l < 16; l++) drum_knob_turn(p, l, GB_DK_DECAY, 60);
        static const int hit[3] = { 9, 10, 14 };
        for (int i = 0; i < 3; i++) { snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, hit[i], 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, hit[i]); snd_render(&S, out); }
        for (int b = 0; b < 4; b++) snd_render(&S, out);
        int n3 = snd_voices(&S);
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 7, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, 7);
        for (int b = 0; b < 4; b++) snd_render(&S, out);
        int tom = 0; for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state != V_FREE && S.v[i].note == 9) tom = 1;
        CHECK(n3 == 3 && snd_voices(&S) == 3 && !tom, "the DRUM engines: 3 ring (%d), a 4th takes the oldest (%d, the low tom %s)", n3, snd_voices(&S), tom ? "on" : "ended");
    }
    /* DECAY: shorter and longer */
    {
        double r0 = dm_run(2, -1, 0, 1.0f), rs = dm_run(2, GB_DK_DECAY, 2, 1.0f), rl = dm_run(2, GB_DK_DECAY, 60, 1.0f);
        CHECK(rs < r0 * 0.8 && rl > r0 * 1.2, "the snare's DECAY: shorter %.4f, as it is %.4f, longer %.4f", rs, r0, rl);
    }
    /* PAN */
    dm_run(2, GB_DK_PAN, -64, 1.0f);
    double L = 0, R = 0; for (int i = 0; i < 200 * GB_BLOCK; i++) { L += (double)dm_buf[0][i] * dm_buf[0][i]; R += (double)dm_buf[1][i] * dm_buf[1][i]; }
    dm_run(2, -1, 0, 1.0f);
    double L0 = 0, R0 = 0; for (int i = 0; i < 200 * GB_BLOCK; i++) { L0 += (double)dm_buf[0][i] * dm_buf[0][i]; R0 += (double)dm_buf[1][i] * dm_buf[1][i]; }
    CHECK(R < 0.25 * L && R0 > 0.5 * L0, "PAN left: L %.4f R %.4f", L, R);
    {   /* (5.51) PULSE is all synthesis: no SAMPLE model left; an older project's SAMPLE cell (6) read back as its key's sound */
        gb_patch q3; gb_patch_default(&q3, ENG_DRUM); drum_knob_turn(&q3, 1, GB_DK_MODEL, 20);
        CHECK(q3.dv[1][0] == DRUM_NMODEL - 1 && DRUM_NMODEL == 7 && drum_knob_max(&q3, 1, GB_DK_MODEL) == 6, "MODEL past BELL (%d)", q3.dv[1][0]);
    }
    /* VELO: -64 flat, +63 steeper */
    double h0 = dm_run(2, -1, 0, 1.0f), s0 = dm_run(2, -1, 0, 0.4f);
    double hf = dm_run(2, GB_DK_VELO, -64, 1.0f), sf = dm_run(2, GB_DK_VELO, -64, 0.4f);
    double hs = dm_run(2, GB_DK_VELO, 62, 1.0f), ss = dm_run(2, GB_DK_VELO, 62, 0.4f);
    printf("  VELO: soft / hard %.3f, flat %.3f, steep %.3f\n", s0 / h0, sf / hf, ss / hs);
    CHECK(fabs(sf / hf - 1.0) < 0.05 && ss / hs < 0.6 * (s0 / h0) && s0 / h0 < 0.9, "VELO: %.3f %.3f %.3f", s0 / h0, sf / hf, ss / hs);
    /* CHOKE: the kick and the snare in A: the snare ends the kick; in none, both ring */
    for (int g = 0; g < 2; g++) {
        reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
        gb_patch *p = &S.trk[3].patch; gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
        p->dy[0][GB_DY_CHOKE] = p->dy[2][GB_DY_CHOKE] = (int8_t)g;
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 0, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, 0);
        for (int b = 0; b < 4; b++) snd_render(&S, out);
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 2, 1.0f); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 3, 2);
        for (int b = 0; b < 10; b++) snd_render(&S, out);
        int kick = 0; for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state != V_FREE && S.v[i].note == 0) kick = 1;
        CHECK(kick == !g, "CHOKE %d: the kick %s", g, kick ? "rings on" : "ended");
    }
    /* the hats: a HAT sound ends an OPEN HAT one (the keys' own, or any key turned to those models) */
    {
        gb_patch *p = &S.trk[3].patch; reset(); gb_patch_default(p, ENG_DRUM); gb_patch_set(p, SP_E0, GB_KIT_LXR);
        CHECK(drum_cuts(p, 4, 5) && !drum_cuts(p, 5, 4) && !drum_cuts(p, 0, 2), "the hats' choke");
        drum_dv_model(p->dv[15], 15, LLXR_M_OHAT);
        CHECK(drum_cuts(p, 4, 15), "a key turned OPEN HAT: the closed hat ends it");
    }
}
/* (LoVE, Loup: "ça bug quand on touche aux paramètres de HALO") another sound while a pad holds: the note fades out in
 * a block, no burst; the next note plays the new sound */
static void fm6_switch_test(void)
{
    printf("(LoVE) HALO: another sound while a note holds\n");
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[1].level, 1.0f);
    sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f); sm_jump(&S.trk[1].send_cho, 0.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, 4);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 1.0f);
    float pk0 = 0.0f, pk1 = 0.0f, tail = 0.0f;
    for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) pk0 = gb_maxf(pk0, fabsf(snd_last_l[n])); }
    for (int e = 5; e < 12; e++) {                              /* (SOUND turned through 7 sounds, a block each) */
        gb_patch_set(p, SP_E7, e); snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) pk1 = gb_maxf(pk1, fabsf(snd_last_l[n]));
    }
    for (int b = 0; b < 8; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) tail = gb_maxf(tail, fabsf(snd_last_l[n])); }
    CHECK(pk1 <= pk0 * 1.05f && snd_voices(&S) == 0, "HALO: the held note on another sound: peak %.3f (held %.3f), voices %d", pk1, pk0, snd_voices(&S));
    CHECK(tail < 0.02f * pk0 + 1e-4f, "HALO: the held note goes on after another sound (%.4f)", tail);
    snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 60);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 1.0f);
    float pk2 = 0.0f; for (int b = 0; b < 100; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) pk2 = gb_maxf(pk2, fabsf(snd_last_l[n])); }
    CHECK(pk2 > 0.01f, "HALO: the next note on the new sound is silent (%.4f)", pk2);
}
/* (LoVE, Loup: "la release cut au lieu de fade out") HALO's release: longer all along REL's way, on every factory sound,
 * and always ending; a chord over the last one's tail, the same note again: nothing chopped */
static float rel_time(int snd, int rel)                       /* seconds to -20 dB after the key is let go (20: not yet) */
{
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f); sm_jump(&S.trk[1].send_cho, 0.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, snd); gb_patch_set(p, SP_REL, rel);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 1.0f); for (int b = 0; b < 700; b++) snd_render(&S, out);
    float a = S.v[0].level; snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 60);
    int last = -1;                                            /* (its layers beat: the last time it is over) */
    for (int w = 0; w < 600 && S.v[0].state != V_FREE; w++) {
        float l = 0.0f; for (int b = 0; b < 14; b++) { snd_render(&S, out); if (S.v[0].state != V_FREE) l = gb_maxf(l, S.v[0].level); }
        if (l >= 0.1f * a) last = w; else if (w > last + 100) break;
    }
    return (float)(last + 2) * 14.0f * GB_BLOCK / GB_SR;
}
static void fm6_release_test(void)
{
    printf("(LoVE) HALO: its release\n");
    static const uint8_t R[5] = { 1, 30, 61, 95, 127 }, F[5] = { 0, 1, 3, 4, 6 };   /* (sounds that hold or ring; 60, as 0: the sound's own) */
    for (int i = 0; i < 5; i++) {
        float t[5]; for (int k = 0; k < 5; k++) t[k] = rel_time(F[i], R[k]);
        CHECK(t[0] <= t[1] && t[1] < t[2] && t[2] < t[3] && t[3] < t[4], "HALO sound %d: REL not longer all along (%.2f %.2f %.2f %.2f %.2f s)", F[i], t[0], t[1], t[2], t[3], t[4]);
        CHECK(t[0] < 0.1f && t[4] > 3.0f && t[4] < 8.0f, "HALO sound %d: REL's ends %.2f and %.2f s", F[i], t[0], t[4]);
    }
    /* SOFT PAD, all its voices but 2 let go, 4 others: 2 tails give their place, in ~46 ms, not 2 */
    reset(); gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, 4);
    for (int k = 0; k < GB_FM6_POLY - 2; k++) snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 36 + 3 * k, 1.0f);
    for (int b = 0; b < 700; b++) snd_render(&S, out);
    for (int k = 0; k < GB_FM6_POLY - 2; k++) snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 36 + 3 * k);
    for (int k = 0; k < 4; k++) snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 61 + 3 * k, 1.0f);
    int kn = 0, on = 0; for (int b = 0; b < 16; b++) snd_render(&S, out);
    for (int i = 0; i < GB_NVOICE + GB_NTAIL; i++) { kn += S.v[i].state == V_KILL; on += S.v[i].state == V_ON; }
    CHECK(kn == 2 && on == 4 && snd_voices(&S) == GB_FM6_POLY, "HALO: a chord over a tail: %d fading, %d held, %d voices", kn, on, snd_voices(&S));
    for (int b = 0; b < 24; b++) snd_render(&S, out);
    kn = 0; for (int i = 0; i < GB_NVOICE + GB_NTAIL; i++) kn += S.v[i].state == V_KILL;
    CHECK(!kn, "HALO: a stolen tail still there after 58 ms");
    /* (Loup: "en omni des touches blanches sortent des accords") a chord held (GB_OWN_LOW) under a melody that never ends: all its
     * notes stay, the melody's oldest go; the load guard's sheds too take the melody first */
    reset(); p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, 4);
    for (int k = 0; k < 4; k++) snd_note_on(&S, GB_OWN_LOW, 1, 48 + 4 * k, 0.5f);
    for (int k = 0; k < 24; k++) { snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 72 + k, 1.0f); for (int b = 0; b < 30; b++) snd_render(&S, out); }
    int low = 0, mel = 0; for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state == V_ON) { if (S.v[i].owner == GB_OWN_LOW) low++; else { mel++; CHECK(S.v[i].note > 95 - (GB_FM6_POLY - 4), "HALO: the melody's old note %d kept", S.v[i].note); } }
    CHECK(low == 4 && mel == GB_FM6_POLY - 4, "HALO: a chord under a melody: %d of its 4 notes left, %d of the melody", low, mel);
    for (int k = 0; k < GB_FM6_POLY - 4; k++) snd_shed(&S);
    low = 0; for (int i = 0; i < GB_NVOICE; i++) low += S.v[i].state == V_ON && S.v[i].owner == GB_OWN_LOW;
    CHECK(low == 4 && snd_voices(&S) == 4, "HALO: the load guard took the chord first (%d of 4, %d voices)", low, snd_voices(&S));
    /* the same note again in its release: from its level, no hole */
    reset(); p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, 4);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 1.0f); for (int b = 0; b < 700; b++) snd_render(&S, out);
    snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 60); for (int b = 0; b < 40; b++) snd_render(&S, out);
    float l0 = S.v[0].level, lo = 1e9f; snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 1.0f);
    for (int w = 0; w < 10; w++) { float l = 0.0f; for (int b = 0; b < 14; b++) { snd_render(&S, out); l = gb_maxf(l, S.v[0].level); } lo = gb_minf(lo, l); }
    CHECK(lo > 0.6f * l0, "HALO: the same note again: a hole (%.4f, before %.4f)", lo, l0);
}
/* (LoVE, Loup 2026-12-24: "les règles de priorités qu'elles subissent et qui peuvent déformer") whose place a new note takes */
static int held_note(int t, int n) { for (int i = 0; i < GB_NVOICE; i++) if (S.v[i].state == V_ON && S.v[i].track == t && S.v[i].note == n) return 1; return 0; }
static void voices_test(void)
{
    printf("(LoVE) whose place a new note takes\n");
    gb_owner key = GB_OWNER(OWN_KEY, 0), arp = GB_OWNER(OWN_ARP, 0);
    /* every sound: the bass of a chord held stays under more notes than there are voices, the last ones too */
    for (int e7 = 0; e7 < 8; e7++) {
        if (e7 == 5 || e7 == 7) continue;                      /* (WOOD BARS, NYLON PICK: held, soon nothing is left of them) */
        reset(); gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, e7);
        snd_note_on(&S, key, 1, 36, 1.0f); run(200, 0, 0);
        for (int k = 0; k < GB_FM6_POLY + 2; k++) { snd_note_on(&S, key, 1, 60 + k, 0.8f); run(60, 0, 0); }
        CHECK(held_note(1, 36) && held_note(1, 60 + GB_FM6_POLY + 1) && held_note(1, 60 + GB_FM6_POLY), "HALO sound %d: the bass %d, the last notes %d %d", e7, held_note(1, 36), held_note(1, 60 + GB_FM6_POLY), held_note(1, 60 + GB_FM6_POLY + 1));
    }
    /* a slow pad within the guard's budget: a chord just struck, still silent, does not lose its notes to one another */
    reset(); gb_patch_default(&S.trk[1].patch, ENG_FM6); gb_patch_set(&S.trk[1].patch, SP_E7, 4); S.voice_cap = 8;
    for (int k = 0; k < 8; k++) { snd_note_on(&S, key, 1, 48 + 3 * k, 0.8f); run(6, 0, 0); }
    for (int k = 0; k < 3; k++) { snd_note_on(&S, key, 1, 75 + 3 * k, 0.8f); run(6, 0, 0); }
    CHECK(held_note(1, 48) && held_note(1, 75) && held_note(1, 78) && held_note(1, 81), "HALO: a chord struck under the guard: %d, %d %d %d", held_note(1, 48), held_note(1, 75), held_note(1, 78), held_note(1, 81));
    /* the ARP: the note before rings on, as the keys' do */
    reset(); gb_patch_default(&S.trk[1].patch, ENG_FM6); gb_patch_set(&S.trk[1].patch, SP_E7, 1);
    for (int k = 0; k < 4; k++) { snd_note_on(&S, arp, 1, 60 + 4 * k, 0.8f); run(43, 0, 0); snd_note_off(&S, arp, 1, 60 + 4 * k); run(43, 0, 0); }
    int rel = 0; for (int i = 0; i < GB_NVOICE; i++) rel += S.v[i].state == V_REL;
    CHECK(rel == 4, "HALO: %d of the ARP's 4 notes ring on", rel);
    /* all the tails busy: the one that gives way is the least heard, not the one just begun */
    reset(); organ_patch(1, 8); snd_note_on(&S, key, 1, 60, 1.0f); run(100, 0, 0);
    for (int k = 0; k < GB_NTAIL; k++) { gb_voice *v = &S.v[GB_NVOICE + k]; *v = S.v[0]; v->state = V_KILL; v->kfade = k ? GB_KILL_SOFT : GB_KILL_FRAMES; v->kill = k ? 200 + k : GB_KILL_FRAMES; }
    snd_note_on(&S, key, 1, 60, 1.0f);                         /* (struck again: a copy fades) */
    CHECK(S.v[GB_NVOICE].kfade == GB_KILL_FRAMES && S.v[GB_NVOICE + 1].kfade == GB_KILL_FRAMES && S.v[GB_NVOICE + 1].kill == GB_KILL_FRAMES, "a fade just begun dropped (%d %d)", S.v[GB_NVOICE].kfade, S.v[GB_NVOICE + 1].kfade);
    /* the guard: slow fades cut short before a voice is taken; its budget grows back at 60 % */
    reset(); organ_patch(1, 8);
    for (int k = 0; k < GB_FM6_POLY + 2; k++) { snd_note_on(&S, key, 1, 48 + k, 0.8f); run(2, 0, 0); }
    int n = snd_voices(&S); snd_guard(&S, 90, 8);
    CHECK(snd_voices(&S) == n && !S.voice_cap, "the guard took a note, slow fades there (%d of %d)", snd_voices(&S), n);
    run(5, 0, 0); for (int i = GB_NVOICE; i < GB_NVOICE + GB_NTAIL; i++) CHECK(S.v[i].state == V_FREE, "the guard: a slow fade goes on");
    snd_guard(&S, 90, 8); CHECK(snd_voices(&S) == n - 1 && S.voice_cap == n - 1, "the guard: %d voices, budget %d", snd_voices(&S), S.voice_cap);
    for (int i = 0; i < 64 * GB_NVOICE; i++) snd_guard(&S, 60, 8);
    CHECK(!S.voice_cap, "the guard's budget still %d after a long time at 60 %%", S.voice_cap);
    /* PULSE, the 808: a fill of three toms takes the first tom's engine, not the long kick's */
    reset(); gb_patch *d = &S.trk[3].patch; gb_patch_default(d, ENG_DRUM); d->poly = 8; drum_kit_factory(d->dv, 2);
    static const uint8_t FILL[4] = { 0, 9, 10, 14 };
    for (int k = 0; k < 4; k++) { snd_note_on(&S, GB_OWNER(OWN_SEQ, 3), 3, FILL[k], 1.0f); run(k ? 80 : 20, 0, 0); if (k == 2) { int kick = 0; for (int i = 0; i < GB_NVOICE; i++) kick |= S.v[i].state != V_FREE && S.v[i].note == 0; CHECK(kick, "PULSE: the kick over before the third tom"); } }
    int kick = 0; for (int i = 0; i < GB_NVOICE; i++) kick |= S.v[i].state != V_FREE && S.v[i].track == 3 && S.v[i].note == 0;
    CHECK(kick, "PULSE: a fill cut the kick");
}
/* (LoVE, Loup 2026-12-24) HALO's ADSR: the times shown are the times heard, longer all along the way; a note held and a tail
 * take a knob at once, without a step; while a save has the flash off it waits, then is there */
static gb_patch *adsr_note(int snd, int k, int x, fm6_pic *o)      /* sound snd, its ADSR's value k at x (0: its own), a note held; o: its picture */
{
    static const uint8_t K[4] = { SP_X0, SP_X1, SP_X2, SP_REL };
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[1].level, 1.0f); sm_jump(&S.trk[1].send_rev, 0.0f); sm_jump(&S.trk[1].send_dly, 0.0f); sm_jump(&S.trk[1].send_cho, 0.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_FM6); gb_patch_set(p, SP_E7, snd); if (x) gb_patch_set(p, K[k], x);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, 60, 100.0f / 127.0f); snd_render(&S, out);
    uint8_t v[4]; for (int j = 0; j < 4; j++) v[j] = (uint8_t)fm6_adsr_v(p->p, j);
    o->t = 255; CHECK(fm6_adsr_pic(1, v, o), "HALO sound %d: no picture", snd);
    return p;
}
static float adsr_level(int blocks) { float l = 0.0f; for (int b = 0; b < blocks; b++) { run(1, 0, 0); l = gb_maxf(l, S.v[0].state != V_FREE ? S.v[0].level : 0.0f); } return l; }
static void fm6_adsr_test(void)
{
    printf("(LoVE) HALO: its ADSR\n");
    fm6_pic o; const float MS = 1000.0f * GB_BLOCK / GB_SR;
    for (int s = 0; s < 8; s++) {                             /* the picture: whole, its parts in order; its own values: not moved */
        adsr_note(s, 0, 0, &o); int mx = 0, d = 0; for (int k = 0; k < FM6_PIC; k++) { mx = o.y[k] > mx ? o.y[k] : mx; d |= o.y[k] ^ o.y0[k]; }
        CHECK(mx == 92 && !d && !o.moved && o.part[0] > 0 && o.part[0] < o.part[1] && o.part[1] < o.part[2] && o.part[2] < FM6_PIC, "HALO sound %d: its picture (top %d, parts %d %d %d)", s, mx, o.part[0], o.part[1], o.part[2]);
        for (int k = 0; k < 4; k++) {
            float t = 0.0f; int up = 1; for (int x = 1; x < 128; x++) { float v = fm6_adsr_at(&o, k, x); up &= v >= t * 0.999f; t = v; }
            CHECK(up && o.own[k] >= 1 && o.own[k] <= 127 && fabsf(fm6_adsr_at(&o, k, 0) - fm6_adsr_at(&o, k, o.own[k])) < 0.001f * t + 0.01f, "HALO sound %d: knob %d, its scale (own %d)", s, k + 1, o.own[k]);
        }
        for (int i = 0; i < 4; i++) {                         /* REL: 40 dB in the time shown */
            static const uint8_t R[4] = { 20, 45, 80, 120 }; adsr_note(s, 3, R[i], &o);
            float want = 0.5f * fm6_adsr_at(&o, 3, R[i]) * 0.001f, got = rel_time(s, R[i]);
            if (s != 5 && (s || i < 3)) CHECK(got > 0.6f * want - 0.03f && got < 1.7f * want + 0.05f, "HALO sound %d: REL %d: 20 dB in %.3f s, %.3f shown", s, R[i], got, want);   /* (5: over before the key; 0: its layers beat, 3 s a turn) */
        }
    }
    static const uint8_t H[5] = { 1, 2, 5, 6, 7 };            /* (not 0 3 4: their layers beat, 3 s a turn) */
    for (int i = 0; i < 5; i++) for (int j = 0; j < 4; j++) {   /* ATK: within 2 dB of its top in the time shown; heard from its start */
        static const uint8_t A[4] = { 45, 75, 105, 127 }; static float l[1500]; adsr_note(H[i], 0, A[j], &o); if (A[j] < o.own[0]) continue;
        const float W = 4.0f * MS; float want = fm6_adsr_at(&o, 0, A[j]), top = 0.0f; int n = (int)gb_minf(1.6f * want / W + 25.0f, 1500.0f), up = 0, on = 0;   /* (4 blocks: a turn and a half of C4) */
        for (int b = 0; b < n; b++) { l[b] = adsr_level(4); top = gb_maxf(top, l[b]); }
        while (up < n && l[up] < 0.75f * top) up++;
        while (on < n && l[on] < 0.03f * top) on++;
        CHECK((float)up * W > 0.6f * want - 8.0f && (float)up * W < 1.4f * want + 16.0f && (float)on * W < 0.15f * want + 16.0f, "HALO sound %d: ATK %d: up in %.0f ms, %.0f shown, heard from %.0f", H[i], A[j], (float)up * W, want, (float)on * W);
    }
    /* a note held on the organ: SUS down, up: there in 0.3 s, no step; DEC and SUS at 0: silent; the tail takes REL at once */
    gb_patch *p = adsr_note(6, 0, 0, &o); float ms0, ms1, pk; run(400, 0, 0); run(100, &ms0, &pk); float l0 = adsr_level(20);
    gb_patch_set(p, SP_X2, 40); run(200, &ms1, &pk); float l1 = adsr_level(20);
    CHECK(l1 > 0.2f * l0 && l1 < 0.45f * l0 && ms1 <= 1.05f * ms0, "HALO: SUS 40 on a note held: %.3f of its level (a step %.4f, %.4f before)", l1 / l0, ms1, ms0);
    gb_patch_set(p, SP_X2, 0); run(200, &ms1, &pk); float l2 = adsr_level(20);
    CHECK(l2 > 0.95f * l0 && l2 < 1.05f * l0 && ms1 <= 1.05f * ms0, "HALO: SUS back to the sound's own on a note held: %.3f (a step %.4f, %.4f before)", l2 / l0, ms1, ms0);
    gb_patch_set(p, SP_REL, 127); run(2, 0, 0); snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, 60); run(300, 0, 0); float l3 = adsr_level(4);
    gb_patch_set(p, SP_REL, 30); run(200, 0, 0); float l4 = adsr_level(4);
    CHECK(l3 > 0.5f * l0 && l4 < 0.02f * l0, "HALO: REL on a tail: %.3f, then %.4f of the note", l3 / l0, l4 / l0);
    /* a save: the flash is off, the value waits, the note goes on */
    p = adsr_note(6, 0, 0, &o); run(400, 0, 0); l0 = adsr_level(20);
    gb_flash_ok = 0; gb_patch_set(p, SP_X2, 1); run(200, 0, 0); l1 = adsr_level(20); gb_flash_ok = 1; run(300, 0, 0); l2 = adsr_level(20);
    CHECK(fabsf(l1 - l0) < 0.05f * l0 && l2 < 0.02f * l0, "HALO: SUS 1 during a save: %.3f, after it %.3f", l1 / l0, l2 / l0);
}
/* 3.3.6: a note's pitch, from the output's autocorrelation (the strongest lag past the first dip) */
static double pitch_of(int eng, int e0, int note)
{
    static float o[72 * GB_BLOCK];   /* (4.0.9, issue #10, davydegravy: 72 blocks: the autocorrelation reads up to 16 + 32 blocks + 1200 samples) */
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[1].level, 1.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, eng); gb_patch_set(p, SP_E0, e0); gb_patch_set(p, SP_SUS, 127);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, note, 1.0f);
    for (int b = 0; b < 72; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) o[b * GB_BLOCK + n] = snd_last_l[n]; }
    const float *x = o + 16 * GB_BLOCK; int N = 32 * GB_BLOCK, best = 0; double bv = -1e9, r0 = 0;
    for (int i = 0; i < N; i++) r0 += (double)x[i] * x[i];
    static double R[1200]; int dipped = 0, d0 = 0;
    for (int l = 20; l < 1200; l++) { double r = 0; for (int i = 0; i < N; i++) r += (double)x[i] * x[i + l]; R[l] = r; if (!dipped && r < 0.2 * r0) { dipped = 1; d0 = l; } if (dipped && r > bv) bv = r; }
    for (int l = d0 + 1; dipped && l < 1199; l++) if (R[l] > 0.85 * bv && R[l] >= R[l - 1] && R[l] >= R[l + 1]) { best = l; break; }   /* (the first strong peak: no octave below) */
    return best ? 44100.0 / best : 0;
}
static void usr_test(void)
{
    {   /* SAMPLE reads a zone at its rate: A3 is an A (220 Hz, octaves as the set has them) (LoVE: GRAIN cut) */
        double fs = pitch_of(ENG_SAMPLE, TSET, 57);
        printf("  A3: SAMPLE %.1f Hz\n", fs);
        double oc = fs > 0 ? log2(fs / 220.0) : 0.5;   /* (LoVE: FLUTE sounds an octave up, as SLOOP's set has it) */
        CHECK(fs > 0 && fabs(oc - round(oc)) < 0.043, "SAMPLE's pitch (%.1f Hz)", fs);
    }
    printf("user slots\n");
    memset(uslot, 0xFF, sizeof uslot);
    const smp_set *pn = smp_set_at(0);
    int zs[2] = { pn->z0, smp_set_at(1)->z0 };                 /* (LoVE: the bank has no GM kit; a sound of the second set on key 36) */
    uint32_t off = 0;
    memcpy(uslot, "FSMP", 4); uslot[4] = 1; uslot[5] = 0; uslot[6] = 2; memcpy(uslot + 8, "MYSET\0\0\0", 8);
    for (int i = 0; i < 2; i++) {
        smp_zone z = *smp_zone_at(zs[i]); uint32_t nb = (z.n + 1u) / 2u;
        if (nb > 30000u) { z.n = 60000u; nb = 30000u; if (z.le >= z.n) z.le = z.ls = z.n - 1u; }
        memcpy(uslot + 512 + off, smp_data() + z.off, nb); z.off = off; off += nb;
        if (i == 0) { z.lo = 48; z.hi = 100; } else { z.lo = 36; z.hi = 36; }
        memcpy(uslot + 32 + 28 * i, &z, 28);
    }
    uslot[16] = (uint8_t)off; uslot[17] = (uint8_t)(off >> 8); uslot[18] = (uint8_t)(off >> 16); uslot[19] = 0;
    smp_user_scan(1, uslot, sizeof uslot);
    char nm[9];
    CHECK(smp_user_nz(1) == 2 && !strcmp(smp_user_name(1, nm), "MYSET"), "the user slot was not taken (%d)", smp_user_nz(1));
    double a = play_rms(ENG_SAMPLE, smp_nsets() + 1, 1, 60, 200);
    printf("  SAMPLE %.4f\n", a);
    CHECK(a > 0.01, "the user slot: SAMPLE %.4f", a);
    smp_user_scan(1, 0, 0);
}

/* SLICE: BREAK's hits found; each slice sounds and ends at its length; ONE ignores the release, GATE does not; LOOP
 * repeats; a slice backwards is that slice forwards reversed (sample for sample, the decoder states found along it);
 * a user slot slices too */
static float slc_buf[96000];
static int slice_play(int e[8], int note, int hold_blocks, int blocks, float *keep)
{
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[1].level, 1.0f);
    gb_patch *p = &S.trk[1].patch; gb_patch_default(p, ENG_SLICE);
    for (int k = 0; k < 8; k++) gb_patch_set(p, SP_E0 + k, e[k]);
    gb_patch_set(p, SP_ATK, 0); gb_patch_set(p, SP_SUS, 127); gb_patch_set(p, SP_REL, 0);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 1, note, 1.0f);
    int last = -1;
    for (int b = 0; b < blocks; b++) {
        if (b == hold_blocks) snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 1, note);
        snd_render(&S, out);
        for (int n = 0; n < GB_BLOCK; n++) { float x = snd_last_l[n]; if (keep && b * GB_BLOCK + n < 96000) keep[b * GB_BLOCK + n] = x; if (fabsf(x) > 1e-4f) last = b; }
    }
    return last;                                               /* the last block that sounded */
}
/* 3.3.6: a break cut in the editor: a user slot of several zones in order, each encoded from its own start (as the
 * editor writes them; SLOOP 2.8 and the kit play them as pads). SLICE plays zone j as slice j, whatever DIV. */
static int16_t brk_pcm[40000];
static int ima_enc(const int16_t *x, int n, uint8_t *o)             /* (web/src/files.js's ima: from 0, 0) */
{
    int pred = 0, idx = 0;
    for (int i = 0; i < n; i++) {
        int step = smp_ima_step[idx], d = x[i] - pred, code = 0, vd = step >> 3;
        if (d < 0) { code = 8; d = -d; }
        if (d >= step) { code |= 4; d -= step; vd += step; }
        if (d >= step >> 1) { code |= 2; d -= step >> 1; vd += step >> 1; }
        if (d >= step >> 2) { code |= 1; vd += step >> 2; }
        pred += code & 8 ? -vd : vd; pred = pred < -32768 ? -32768 : pred > 32767 ? 32767 : pred;
        idx += smp_ima_idx[code & 7]; idx = idx < 0 ? 0 : idx > 88 ? 88 : idx;
        if (i & 1) o[i >> 1] |= (uint8_t)(code << 4); else o[i >> 1] = (uint8_t)code;
    }
    return (n + 1) / 2;
}
static double corr(const float *a, const int16_t *b, int n)
{
    double sa = 0, sb = 0, sab = 0, saa = 0, sbb = 0;
    for (int i = 0; i < n; i++) { sa += a[i]; sb += b[i]; sab += (double)a[i] * b[i]; saa += (double)a[i] * a[i]; sbb += (double)b[i] * b[i]; }
    double c = sab - sa * sb / n, va = saa - sa * sa / n, vb = sbb - sb * sb / n;
    return va > 0 && vb > 0 ? c / sqrt(va * vb) : 0;
}
static int slice_play(int e[8], int note, int hold_blocks, int blocks, float *keep);
static void break_slots_test(void)
{
    /* the BREAK decoded (its material), cut at 8 points, each slice encoded from 0, 0 into USR1 at 44.1 kHz */
    int bz = smp_break_zone(); const smp_zone *b0 = smp_zone_at(bz); const uint8_t *d = smp_data() + b0->off;
    int n = b0->n < 32000u ? (int)b0->n : 32000, pred = 0, idx = 0;
    for (int i = 0; i < n; i++) {
        uint32_t c = (i & 1) ? d[i >> 1] >> 4 : d[i >> 1] & 15u; int step = smp_ima_step[idx], vd = step >> 3;
        if (c & 4u) vd += step;
        if (c & 2u) vd += step >> 1;
        if (c & 1u) vd += step >> 2;
        pred += (c & 8u) ? -vd : vd; pred = pred < -32768 ? -32768 : pred > 32767 ? 32767 : pred;
        idx += smp_ima_idx[c & 7u]; idx = idx < 0 ? 0 : idx > 88 ? 88 : idx; brk_pcm[i] = (int16_t)pred;
    }
    static const int cut[] = { 0, 2100, 4300, 6500, 9100, 11000, 13700, 16600, 19500 };   /* (5.39: inside the LOOP's 22050) */
    static const uint8_t GMK[16] = { 36, 35, 38, 39, 42, 46, 44, 37, 40, 43, 48, 49, 51, 70, 63, 56 };
    const int nz = 8;
    memset(uslot, 0xFF, sizeof uslot);
    memcpy(uslot, "FSMP", 4); uslot[4] = 1; uslot[5] = 0; uslot[6] = (uint8_t)nz; memcpy(uslot + 8, "AMEN\0\0\0\0", 8);
    uint32_t off = 0;
    for (int j = 0; j < nz; j++) {
        int m = cut[j + 1] - cut[j];
        smp_zone z; memset(&z, 0, sizeof z);
        z.off = off; z.n = (uint32_t)m; z.ls = z.le = (uint32_t)m - 1u; z.rate = 65536u; z.root16 = (int16_t)(GMK[j] * 16); z.lo = z.hi = GMK[j];   /* (the pads' GM notes, as the editor writes them) */
        off += (uint32_t)ima_enc(brk_pcm + cut[j], m, uslot + 512 + off); if (off & 1u) uslot[512 + off++] = 0;
        memcpy(uslot + 32 + 28 * j, &z, 28);
    }
    uslot[16] = (uint8_t)off; uslot[17] = (uint8_t)(off >> 8); uslot[18] = (uint8_t)(off >> 16); uslot[19] = 0;
    smp_user_scan(0, uslot, sizeof uslot);
    const slc_tab *t = &slc_tabs[1];
    printf("  a break from the editor: %d slices (brk %d), %u samples\n", t->non, t->brk, t->len);
    CHECK(t->brk == nz && t->non == nz && t->len >= (uint32_t)cut[nz], "a slot of zones: its slices (brk %d, non %d)", t->brk, t->non);
    /* each slice is its zone: heard as the break's part there, ONE to its end; whatever DIV */
    static float o[96000]; int bad = 0, wrong = 0, len_bad = 0;
    for (int dv = 0; dv <= 4; dv += 2) for (int j = 0; j < nz; j++) {
        int e[8] = { 1, dv, 0, 0, 0, 0, 127, 127 }, m = cut[j + 1] - cut[j];
        int last = slice_play(e, 60 + j, 2, 120, o);
        double c = corr(o + 128, brk_pcm + cut[j] + 127, m - 400), c2 = j + 1 < nz ? corr(o + 128, brk_pcm + cut[j + 1] + 127, m - 400) : 0;
        if (c < 0.98) bad++;
        if (c2 > c) wrong++;
        if (abs((last + 1) * GB_BLOCK - m) > 2 * GB_BLOCK) len_bad++;
        if (dv == 0 && j == 3) printf("  slice 3: correlation %.4f with its part, %.4f with the next; ends at block %d (%d samples)\n", c, c2, last, m);
    }
    CHECK(!bad && !wrong, "a break's slices not their parts (%d unlike, %d the wrong one)", bad, wrong);
    CHECK(!len_bad, "a break's slices: %d not their length", len_bad);
    /* START shifts them; backwards is the slice reversed */
    int es[8] = { 1, 4, 2, 0, 0, 0, 127, 127 }, m3 = cut[3] - cut[2]; slice_play(es, 60, 2, 60, o);
    CHECK(corr(o + 128, brk_pcm + cut[2] + 127, m3 - 400) > 0.98, "START 2: the first key not slice 2");
    int er[8] = { 1, 4, 0, 0, 0, 1, 127, 127 }, m5 = cut[6] - cut[5]; slice_play(er, 65, 2, 60, o);
    static int16_t rv[20000]; for (int i = 0; i < m5; i++) rv[i] = brk_pcm[cut[6] - 1 - i];
    double cr = corr(o + 128, rv + 127, m5 - 400);
    printf("  slice 5 backwards: correlation %.4f with its part reversed\n", cr);
    CHECK(cr > 0.95, "REV: a break's slice not reversed (%.3f)", cr);
    /* a single zone: as before (cut by DIV, its hits) */
    uslot[6] = 1; smp_user_scan(0, uslot, sizeof uslot);
    CHECK(slc_tabs[1].brk == 0 && slc_tabs[1].len == (uint32_t)(cut[1] - cut[0]), "one zone taken as slices (brk %d)", slc_tabs[1].brk);
    smp_user_scan(0, 0, 0);
    CHECK(slc_tabs[1].len == 0 && slc_tabs[1].brk == 0, "USR1 dropped (a break)");
}
static void slice_test(void)
{
    printf("slice\n");
    const slc_tab *br = &slc_tabs[SLC_LOOP];   /* (5.39: the bank's LOOP; the KIT is its zones) */
    printf("  BREAK: %u samples, %d hits\n", br->len, br->non);
    {   /* (5.39) the bank's KIT: a sound a zone, played whole; a cell's PITCH an octave up: half as long; its DECAY its own */
        CHECK(slc_tabs[0].brk == 16, "KIT: %d zones as its cells", slc_tabs[0].brk);
        int k[8] = { 0, 2, 0, 0, 0, 0, 127, 127 }, l0 = slice_play(k, 64, 2, 400, 0);
        slc_cells[4].pitch = 12; int l1 = slice_play(k, 64, 2, 400, 0); slc_cells[4].pitch = 0;
        slc_cells[4].dec = 20; int l2 = slice_play(k, 64, 2, 400, 0); slc_cells[4].dec = 0;
        printf("  KIT cell 5: %d blocks, an octave up %d, DECAY 20 %d\n", l0, l1, l2);
        CHECK(l0 > 250 && abs(2 * l1 - l0) < 8 && l2 < l0, "KIT's cells: length %d, octave %d, decay %d", l0, l1, l2);
    }
    CHECK(br->len > 20000 && br->non >= 6 && br->non <= 16, "BREAK: len %u, hits %d (its kicks and snares at least)", br->len, br->non);
    /* DIV 16 of the LOOP (one bar at 120 BPM): a slice is 125 ms = 86 blocks; ONE plays it whole even when released at once */
    int e[8] = { SLC_LOOP, 2, 0, 0, 0, 0, 127, 127 };
    int one = slice_play(e, 60, 2, 200, 0);
    e[4] = 1; int gate = slice_play(e, 60, 10, 200, 0);
    e[4] = 2; int loop = slice_play(e, 60, 180, 220, 0);
    printf("  ONE ends at block %d, GATE (released at 10) %d, LOOP (held 180) %d\n", one, gate, loop);
    CHECK(one >= 80 && one <= 92, "ONE: the slice's length (block %d)", one);
    CHECK(gate >= 9 && gate < 20, "GATE: ends after its release (block %d)", gate);
    CHECK(loop >= 178, "LOOP: repeats while held (block %d)", loop);
    /* every slice of every division sounds */
    int silent = 0;
    for (int dv = 0; dv <= 4; dv++) for (int j = 0; j < 8; j++) { int f[8] = { SLC_LOOP, dv, 0, 0, 0, 0, 127, 127 }; double a = 0;
        slice_play(f, 60 + j, 4, 30, slc_buf); for (int i = 256; i < 30 * GB_BLOCK; i++) a += (double)slc_buf[i] * slc_buf[i]; if (a < 1e-6) silent++; }
    CHECK(!silent, "%d slices silent", silent);
    /* backwards = forwards reversed: slice 5 of 16 (TONE open, no DECAY), the whole slice at the material's rate x 2.756 */
    static float fw[96000], bw[96000];
    int f1[8] = { SLC_LOOP, 2, 0, 0, 0, 0, 127, 127 }, f2[8] = { SLC_LOOP, 2, 0, 0, 0, 1, 127, 127 };
    int lf = slice_play(f1, 65, 2, 120, fw), lb = slice_play(f2, 65, 2, 120, bw);
    float pf = 0, pb = 0; for (int i = 0; i < 120 * GB_BLOCK; i++) { pf = fmaxf(pf, fabsf(fw[i])); pb = fmaxf(pb, fabsf(bw[i])); }
    /* the hit is at the forward slice's start: backwards, its loudest part comes at the end */
    int af = 0, ab = 0; for (int i = 0; i < 120 * GB_BLOCK; i++) { if (fabsf(fw[i]) == pf) af = i; if (fabsf(bw[i]) == pb) ab = i; }
    printf("  forwards: peak %.3f at %d, ends %d; backwards: peak %.3f at %d, ends %d\n", pf, af, lf, pb, ab, lb);
    CHECK(pf > 0.03f && pb > 0.03f && fabsf(pf - pb) < 0.3f * pf && af < ab && abs(lf - lb) <= 3, "REV: not the slice reversed");   /* (3.3.1: the BREAK played with the right kit, slice 5 a hat: 0.05 -> 0.03) */
    /* AUTO: a slice per hit, each starting loud */
    int quiet = 0;
    for (int j = 0; j < br->non; j++) { int f[8] = { SLC_LOOP, 4, 0, 0, 0, 0, 127, 127 }; slice_play(f, 60 + j, 2, 20, slc_buf);
        float pk = 0; for (int i = 0; i < 12 * GB_BLOCK; i++) pk = fmaxf(pk, fabsf(slc_buf[i])); if (pk < 0.03f) quiet++; }
    CHECK(!quiet, "AUTO: %d slices do not start on a hit", quiet);
    /* a user slot: the bank's piano zone, sliced */
    memset(uslot, 0xFF, sizeof uslot);
    smp_zone z = *smp_zone_at(smp_set_at(0)->z0); uint32_t nb = (z.n + 1u) / 2u; if (nb > 60000u) { nb = 60000u; z.n = 120000u; z.ls = z.le = z.n - 1u; }
    memcpy(uslot, "FSMP", 4); uslot[4] = 1; uslot[5] = 0; uslot[6] = 1; memcpy(uslot + 8, "PNO\0\0\0\0\0", 8);
    memcpy(uslot + 512, smp_data() + z.off, nb); z.off = 0; z.lo = 0; z.hi = 127; memcpy(uslot + 32, &z, 28);
    uslot[16] = (uint8_t)nb; uslot[17] = (uint8_t)(nb >> 8); uslot[18] = (uint8_t)(nb >> 16); uslot[19] = 0;
    smp_user_scan(0, uslot, sizeof uslot);
    CHECK(slc_tabs[1].len == z.n, "USR1 not scanned (%u)", slc_tabs[1].len);
    int us[8] = { 1, 3, 0, 0, 0, 0, 127, 127 }, ur[8] = { 1, 3, 0, 0, 0, 1, 127, 127 }; double ua = 0, ub = 0;
    slice_play(us, 60 + 20, 2, 60, slc_buf); for (int i = 0; i < 60 * GB_BLOCK; i++) ua += fabs(slc_buf[i]);
    slice_play(ur, 60 + 20, 2, 60, slc_buf); for (int i = 0; i < 60 * GB_BLOCK; i++) ub += fabs(slc_buf[i]);
    printf("  USR1: %u samples, %d hits; slice 20 of 32: %.2f, backwards %.2f\n", slc_tabs[1].len, slc_tabs[1].non, ua, ub);
    CHECK(ua > 1 && ub > 1, "USR1's slices silent");
    smp_user_scan(0, 0, 0);
    CHECK(slc_tabs[1].len == 0, "USR1 dropped");
    break_slots_test();
}

/* TEXTURE: each bed about -18 dBFS rms at LEVEL 127 (-30 at 64), none at OFF; WHEN PLAY: silent while stopped */
static void texture_test(void)
{
    printf("texture\n");
    float lo = 0.0f, hi = -99.0f; int bad = 0;
    for (int src = 0; src <= 6; src++) for (int lv = 64; lv <= 127; lv += 63) {
        reset(); sm_jump(&S.master, 1.0f); S.tx[0] = (uint8_t)src; S.tx[1] = (uint8_t)lv; S.tx[5] = 1;
        double a = 0; for (int b = 0; b < 700; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) { float x = snd_last_l[n]; if (x != x) bad = 1; if (b >= 100) a += (double)x * x; } }
        float db = 10.0f * (float)log10(a / (600.0 * GB_BLOCK) + 1e-30);
        if (!src) { if (a > 1e-12) bad = 1; continue; }
        printf("  src %d level %d: %.1f dB\n", src, lv, db);
        if (lv == 127) { if (db < lo || lo == 0.0f) lo = db; if (db > hi) hi = db; }
        if (lv == 127 && (db < -26.0f || db > -12.0f)) bad = 1;
        if (lv == 64 && (db < -38.0f || db > -24.0f)) bad = 1;
    }
    reset(); S.tx[0] = 3; S.tx[1] = 127; S.tx[5] = 0;                  /* WHEN PLAY, stopped */
    double a = 0; for (int b = 0; b < 200; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) a += fabs(snd_last_l[n]); }
    CHECK(!bad && a < 1e-9, "TEXTURE: levels %.1f .. %.1f dB, stopped %.3g", lo, hi, a);
}

/* (LoVE, project 25) ACID's Devilfish extras: at their ACID values the 303 as before (gb_patch_default), each one heard,
 * each in the direction it says, all at their ends bounded */
#define AX_N (8 * 70 * GB_BLOCK)
static float ax_buf[AX_N];
static float acid_phrase(const int *set, int nset, float *pk)
{
    static int calls; int t = 1 + calls++ % 3;          /* (a third track takes the 303 not heard the longest: a fresh one) */
    reset(); sm_jump(&S.master, 1.0f);
    gb_patch *p = &S.trk[t].patch; gb_patch_default(p, ENG_ACID);
    sm_jump(&S.trk[t].level, 1.0f); sm_jump(&S.trk[t].send_rev, 0.0f); sm_jump(&S.trk[t].send_dly, 0.0f);
    for (int i = 0; i < nset; i++) gb_patch_set(p, set[2 * i], set[2 * i + 1]);
    float e = 0.0f; int n = 0; *pk = 0.0f;
    for (int st = 0; st < 8; st++) {
        int note = st & 1 ? 48 : 36;
        if (st == 3) snd_slide(&S, t, 1);
        snd_note_on(&S, GB_OWNER(OWN_KEY, 0), t, note, st % 4 == 0 ? 1.5f : 0.8f);
        for (int b = 0; b < 70; b++) {
            if (b == 40 && st != 2) snd_note_off(&S, GB_OWNER(OWN_KEY, 0), t, note);
            snd_render(&S, out);
            for (int k = 0; k < GB_BLOCK; k++) { float x = snd_last_l[k] + snd_last_r[k]; if (x != x) return -1.0f; ax_buf[n++] = x; e += x * x; if (fabsf(x) > *pk) *pk = fabsf(x); }
        }
        snd_slide(&S, t, 0);
        if (st == 2) snd_note_off(&S, GB_OWNER(OWN_KEY, 0), t, note);
    }
    return e;
}
static void acid_extras_test(void)
{
    printf("(LoVE, 25) ACID's Devilfish extras\n");
    static float ref[AX_N];
    float pk0, e0 = acid_phrase(0, 0, &pk0);
    memcpy(ref, ax_buf, sizeof ref);
    gb_patch d; gb_patch_default(&d, ENG_ACID);
    CHECK(gb_pv(d.p, SP_A_SOFT) == 0 && gb_pv(d.p, SP_A_ACCDEC) == 7 && gb_pv(d.p, SP_A_PW) == 64 && gb_pv(d.p, SP_A_SUB) == 0 && gb_pv(d.p, SP_A_WIDE) == 0,
          "ACID's extras: not as the 303 by default");
    static const struct { const char *n; int k, v; } X[] = {
        { "SUB", SP_A_SUB, 100 }, { "TRACK", SP_A_TRACK, 127 }, { "MUFFLER", SP_A_MUFFLE, 110 }, { "SOFT ATK", SP_A_SOFT, 110 },
        { "ACC DEC", SP_A_ACCDEC, 120 }, { "PW", SP_A_PW, 10 }, { "FM", SP_A_FM, 110 }, { "DEC WIDE", SP_A_WIDE, 1 },
    };
    for (int i = 0; i < 8; i++) {
        int set[4] = { X[i].k, X[i].v, SP_E5, X[i].k == SP_A_PW ? 1 : 0 }; float pk;
        float e = acid_phrase(set, 2, &pk), d2 = 0.0f;
        for (int n = 0; n < AX_N; n++) d2 += (ax_buf[n] - ref[n]) * (ax_buf[n] - ref[n]);
        float rel = sqrtf(d2 / e0);
        printf("  %-8s: %.3f of the sound changed, its energy x %.2f, peak %.3f (%.3f)\n", X[i].n, rel, e / e0, pk, pk0);
        CHECK(e > 0.0f && pk < 4.0f, "ACID %s: not bounded (peak %g)", X[i].n, pk);
        CHECK(rel > 0.05f, "ACID %s: not heard (%.3f)", X[i].n, rel);
    }
    /* their directions: SOFT ATK softens a plain note's first ms; WIDE at DEC 0 is shorter; MUFFLER lowers the peaks */
    { int set[2] = { SP_A_SOFT, 127 }; float pk; acid_phrase(set, 1, &pk);
      float a = 0.0f, b = 0.0f; int n1 = 70 * GB_BLOCK;   /* (note 2: not accented) */
      for (int n = 0; n < 88; n++) { a += fabsf(ax_buf[n1 + n]); b += fabsf(ref[n1 + n]); }
      CHECK(a < 0.5f * b, "SOFT ATK: a plain note's first 2 ms %g (%g before)", a, b); }
    { int s1[4] = { SP_E3, 0, SP_A_WIDE, 1 }, s0[2] = { SP_E3, 0 }; float pk, ew = acid_phrase(s1, 2, &pk), en = acid_phrase(s0, 1, &pk);
      CHECK(ew < en, "DEC WIDE at DEC 0: not shorter (%g, %g)", ew, en); }
    { int set[2] = { SP_A_MUFFLE, 127 }; float pk; acid_phrase(set, 1, &pk); CHECK(pk < pk0, "MUFFLER: the peaks %g (%g)", pk, pk0); }
    /* all at their ends, the filter wide open and screaming: bounded */
    { int set[] = { SP_A_SUB, 127, SP_A_TRACK, 127, SP_A_MUFFLE, 127, SP_A_SOFT, 127, SP_A_ACCDEC, 127, SP_A_PW, 0, SP_A_FM, 127, SP_A_WIDE, 1,
                    SP_E0, 127, SP_E1, 127, SP_E2, 127, SP_E4, 127, SP_E5, 1, SP_E6, 127 };
      float pk, e = acid_phrase(set, (int)(sizeof set / sizeof set[0]) / 2, &pk);
      printf("  all at their ends: peak %.3f\n", pk);
      CHECK(e > 0.0f && pk < 4.0f, "ACID, every extra at its end: not bounded (peak %g)", pk);
      set[11] = 127; e = acid_phrase(set, (int)(sizeof set / sizeof set[0]) / 2, &pk);
      CHECK(e > 0.0f && pk < 4.0f, "ACID, PW 127: not bounded (peak %g)", pk); }
}
/* (LoVE) the other tracks' ends: PULSE, a kick struck while it rings; DUST, a tail stolen, a sample cut while it sounds: no click */
static void ends_test(void)
{
    printf("(LoVE) PULSE, DUST: the ends\n");
    static float x[2][8 * GB_BLOCK + 1]; float worst = 0.0f;
    for (int gap = 30; gap <= 110; gap += 20) {             /* the 808's kick: again over itself, less the hit alone */
        for (int r = 0; r < 2; r++) {
            reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[3].level, 1.0f);
            sm_jump(&S.trk[3].send_rev, 0.0f); sm_jump(&S.trk[3].send_dly, 0.0f); sm_jump(&S.trk[3].send_cho, 0.0f);
            gb_patch_default(&S.trk[3].patch, ENG_DRUM); drum_kit_factory(S.trk[3].patch.dv, 2);
            for (int b = 0; b < 20; b++) snd_render(&S, out);
            if (r) snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 0, 1.0f);
            for (int b = 0; b < gap; b++) snd_render(&S, out);
            x[r][0] = snd_last_l[GB_BLOCK - 1];
            snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 3, 0, 1.0f);
            for (int b = 0; b < 8; b++) { snd_render(&S, out); memcpy(x[r] + 1 + b * GB_BLOCK, snd_last_l, GB_BLOCK * sizeof(float)); }
        }
        for (int i = 1; i <= 8 * GB_BLOCK; i++) worst = gb_maxf(worst, fabsf((x[1][i] - x[0][i]) - (x[1][i - 1] - x[0][i - 1])));
    }
    CHECK(worst < 0.03f, "PULSE: a kick over itself: a step of %.3f", worst);
    reset(); gb_patch *p = &S.trk[0].patch; gb_patch_default(p, ENG_SAMPLE); gb_patch_set(p, SP_E0, TSET); gb_patch_set(p, SP_REL, 127); p->poly = 2;
    for (int k = 0; k < 2; k++) { snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 60 + k, 1.0f); }
    for (int b = 0; b < 40; b++) snd_render(&S, out);
    snd_note_off(&S, GB_OWNER(OWN_KEY, 0), 0, 60); snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 64, 1.0f);
    for (int b = 0; b < 16; b++) snd_render(&S, out);
    int kn = 0; for (int i = 0; i < GB_NVOICE + GB_NTAIL; i++) kn += S.v[i].state == V_KILL;
    CHECK(kn == 1, "DUST: a stolen tail chopped (%d fading)", kn);
    /* a sample whose end is loud: a level that holds (IMA codes 7, then small ones) */
    memset(uslot, 0xFF, sizeof uslot); memset(uslot + 512, 0x08, 2048); memset(uslot + 512, 0x77, 6);
    memcpy(uslot, "FSMP", 4); uslot[4] = 1; uslot[5] = 0; uslot[6] = 1; memcpy(uslot + 8, "CUT\0\0\0\0\0", 8);
    uslot[16] = 0; uslot[17] = 8; uslot[18] = uslot[19] = 0;
    smp_zone z; memset(&z, 0, sizeof z); z.n = 4096; z.le = 4095; z.rate = 1u << 16; z.root16 = 960; z.hi = 127; memcpy(uslot + 32, &z, sizeof z);
    smp_user_scan(1, uslot, sizeof uslot);
    reset(); sm_jump(&S.master, 1.0f); sm_jump(&S.trk[0].level, 1.0f); p = &S.trk[0].patch; gb_patch_default(p, ENG_SAMPLE); gb_patch_set(p, SP_E0, smp_nsets() + 1); gb_patch_set(p, SP_SUS, 127);
    snd_note_on(&S, GB_OWNER(OWN_KEY, 0), 0, 60, 1.0f);
    float pk = 0.0f, st = 0.0f, was = 0.0f;
    for (int b = 0; b < 70; b++) { snd_render(&S, out); for (int n = 0; n < GB_BLOCK; n++) { float y = snd_last_l[n]; if (b > 20) { pk = gb_maxf(pk, fabsf(y)); st = gb_maxf(st, fabsf(y - was)); } was = y; } }
    CHECK(pk > 0.05f && st < 0.1f * pk, "DUST: a sample cut while it sounds: a step of %.3f (level %.3f)", st, pk);
    smp_user_scan(1, 0, 0);
}
int main(void)
{
    smp_bank_load("assets/samples.bin");
    owner_test(); retrig_test(); zipper_test(); steal_test(); guard_test(); pitch_test(); unison_test(); output_test(); split_test(); lfo_test(); mono_test(); master_test(); dly_mem_test(); punch_test(); tfx_test(); fm6_bank_test(); usr_test(); slice_test(); texture_test(); engines_test(); acid_test(); acid303_filter_test(); acid_extras_test(); lxr_test(); glue_test(); color_test(); drum_level_test(); pulse_test(); fm6_switch_test(); fm6_release_test(); voices_test(); fm6_adsr_test(); ends_test();
    printf("%d checks, %d failed\n", checks, fails);
    return fails != 0;
}
