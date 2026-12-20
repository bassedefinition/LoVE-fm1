/* SPDX-License-Identifier: GPL-3.0-only */
/* X0X TB-303 bass engine - see bass303.h for what is ported and what is not.
 *
 * Reference: schwung-303 src/dsp/open303/rosic_Open303.{h,cpp} (getSample, triggerNote,
 * slideToNote, calculateEnvModScalerAndOffset), rosic_TeeBeeFilter.h (TB_303 mode),
 * rosic_AnalogEnvelope / DecayEnvelope / LeakyIntegrator / OnePoleFilter / BiquadFilter,
 * rosic_MipMappedWaveTable.cpp (fillWithSaw303 / fillWithSquare303), src/dsp/plugin.cpp
 * (pot ranges) and src/dsp/drive.h (Soft / RAT). */
#include "bass303.h"
#include "fastmath.h"
#if defined(__clang__)
#define B303_SMALL __attribute__((minsize))   /* (a knob moved: once a block at most; small rather than fast, LoVE's flash) */
#else
#define B303_SMALL
#endif

#define FSO (BASS303_SR * (float)BASS303_OS)    /* oversampled rate */
#ifndef BASS303_MORPH_OSC
#define BASS303_MORPH_OSC 0                     /* (LoVE) the morph oscillator (WAVE 2): ACID plays SAW and SQR only (its WAVE
                                                 * 0..1); out, its code's room in the RAM goes to the Devilfish extras */
#endif

/* ---- experimental morph oscillator ----------------------------------------------------- */
/* Cubic four-box BLEP/BLAMP and precise gains from tests/host/waveform_prototype.c.
 * This intentionally differs from the design document's triangular kernel:
 * support is +/-2 increments and Sharkfin DC compensation is -shark*d*d.
 * Keep all event overlaps, including adjacent periodic images at d > .25. */
typedef struct {
    float shark, trap, notch, dc, jump, slope[5];
} bass303_morph_mix_t;

/* Signed event distance avoids rounding frac(phase+.5) near one and
 * amplifying that rounding by 1/d. Equivalent to the documented residuals
 * for d<.5, including coincident supports from different events. */
static inline float distance(float p, float event)
{
    float t = p - event;
    if (t < -0.5f) t += 1.0f;
    if (t > 0.5f) t -= 1.0f;
    return t;
}
/* Four equal boxes of phase width d convolve to a cubic B-spline kernel.
 * tail(r) is its integral from r*d to infinity, r >= 0. The BLEP residual
 * for a 2-high step is +/-2*tail. The BLAMP is d*integral_r^infinity tail.
 * Use the far piece's small powers near support boundaries, avoiding the
 * cancellation in a generic truncated-power implementation. */
static inline void cubic_residual(float t, float d, int need_step, float *step, float *slope)
{
    float r = fm_fabsf(t), tail, ramp;
    *step = *slope = 0.0f;
    if (r >= 2.0f * d) return;
    r /= d;
    if (r >= 1.0f) {
        float x = 2.0f - r, x2 = x * x, x4 = x2 * x2;
        tail = need_step ? x4 * (1.0f / 24.0f) : 0.0f;
        ramp = x4 * x * (1.0f / 120.0f);
    } else {
        float r2 = r * r;
        tail = need_step ? 0.5f + r * (-2.0f / 3.0f
               + r2 * (1.0f / 3.0f - r * 0.125f)) : 0.0f;
        ramp = 7.0f / 30.0f + r * (-0.5f + r * (1.0f / 3.0f
               + r2 * (-1.0f / 12.0f + r * (1.0f / 40.0f))));
    }
    *step = t < 0.0f ? 2.0f * tail : -2.0f * tail;
    *slope = d * ramp;
}
static float cubic_active_correction(float t, float d, float jump, float slope)
{
    float b, r, y;
    cubic_residual(t, d, jump != 0.0f, &b, &r);
    y = jump * b + slope * r;
    /* For d>.25 the support exceeds a half-cycle. Periodic images of the
     * SAME event can overlap, in addition to overlaps between different events.
     * For 0<d<.5 only this adjacent image can contribute. */
    if (d > 0.25f) {
        cubic_residual(t < 0.0f ? t + 1.0f : t - 1.0f, d, jump != 0.0f, &b, &r);
        y += jump * b + slope * r;
    }
    return y;
}
static inline float cubic_correction(float t, float d, float jump, float slope)
{
    /* Keep the very common unsupported event cheap even if the compiler
     * chooses not to inline the larger polynomial/image helper. A nearest
     * image outside support implies every other image is outside as well. */
    if (fm_fabsf(t) >= 2.0f * d) return 0.0f;
    return cubic_active_correction(t, d, jump, slope);
}
static float precise_compensation(float variance)
{
    float c;
    if (variance == 1.0f) return 1.0f;
    c = fm_rsqrtf(variance);
    /* One additional Newton step, outside the sample loop. The exact unity
     * branch makes converging endpoint weights use exact endpoint gain. */
    return c * (1.5f - 0.5f * variance * c * c);
}
static void morph_prepare(bass303_morph_mix_t *v, float m)
{
    const float gs = 0.6454972243679028f, gt = 0.7071067811865475f;
    const float gn = 0.8295613557843402f;
    float x, w, c;
    int endpoint;
    m = fm_clampf(m, 0.0f, 127.0f);
    endpoint = m == 0.0f ? 0 : m == 64.0f ? 1 : m == 127.0f ? 2 : -1;
    v->shark = v->trap = v->notch = 0.0f;
    if (endpoint >= 0) {
        if (endpoint == 0) v->shark = gs;
        else if (endpoint == 1) v->trap = gt;
        else { v->trap = gn; v->notch = gn; }
    } else if (m < 64.0f) {
        x = m / 64.0f;
        w = x * x * (3.0f - 2.0f * x);
        c = precise_compensation((1.0f - w) * (1.0f - w) + w * w
                     + 2.0f * 0.3423265984407288f * w * (1.0f - w));
        v->shark = c * (1.0f - w) * gs;
        v->trap = c * w * gt;
    } else {
        x = (m - 64.0f) / 63.0f;
        w = x * x * (3.0f - 2.0f * x);
        c = precise_compensation((1.0f - w) * (1.0f - w) + w * w
                     + 2.0f * 0.9532062476387964f * w * (1.0f - w));
        v->trap = c * ((1.0f - w) * gt + w * gn);
        v->notch = c * w * gn;
    }
    v->dc = v->notch * 0.125f;
    v->jump = 1.5f * v->shark;
    v->slope[0] = 6.0f * v->shark - 8.0f * v->trap - 8.0f * v->notch;
    v->slope[1] = 16.0f * v->notch;
    v->slope[2] = -8.0f * v->trap - 8.0f * v->notch;
    v->slope[3] = v->slope[4] = 8.0f * v->trap;
}
static float morph_eval(const bass303_morph_mix_t *v, float phase, float d)
{
    float u = phase < 0.5f ? phase + 0.5f : phase - 0.5f;
    float y = v->dc;
    if (v->shark != 0.0f) y += v->shark * (1.0f - 3.0f * u * u);
    if (v->trap != 0.0f) {
        float t = u < 0.25f ? 1.0f : u < 0.5f ? 3.0f - 8.0f * u
                  : u < 0.75f ? -1.0f : 8.0f * u - 7.0f;
        y += v->trap * t;
    }
    if (v->notch != 0.0f && u < 0.25f)
        y -= v->notch * (u < 0.125f ? 8.0f * u : 2.0f - 8.0f * u);
    {
        float t = distance(phase, 0.5f);
        if (v->jump != 0.0f) y -= v->shark * d * d;
        y += cubic_correction(t, d, v->jump, v->slope[0]);
        if (v->slope[1] != 0.0f)
            y += cubic_correction(distance(phase, 0.625f), d, 0.0f, v->slope[1]);
        if (v->slope[2] != 0.0f)
            y += cubic_correction(distance(phase, 0.75f), d, 0.0f, v->slope[2]);
        if (v->slope[3] != 0.0f) {
            y += cubic_correction(distance(phase, 0.0f), d, 0.0f, v->slope[3]);
            y += cubic_correction(distance(phase, 0.25f), d, 0.0f, v->slope[4]);
        }
    }
    return y;
}
/* Low-level oscillator controls; engine.c enforces application Wave exclusion.
 * bass303_set handles the normal parameter/pot path, including Morph at index 12. */
void bass303_set_waveform(bass303_t *b, int mode)
{
    if (mode >= BASS303_WAVE_SAW && mode <= BASS303_WAVE_REESE)
        b->wave = mode;
}

void bass303_set_morph(bass303_t *b, int value)
{
    if (value < 0) value = 0;
    if (value > 127) value = 127;
    b->morph_target = (uint8_t)value;
    if (b->idle) b->morph = (float)value;
}

/* Finite 5 ms slew at base rate, independent of oversampling and Lite.
 * Coefficients are held for a control chunk; settled preparation is once per block. */
static void morph_advance(bass303_t *b, int samples)
{
    float delta = (float)b->morph_target - b->morph;
    float step = (127.0f / 221.0f) * (float)samples;
    if (delta > step) b->morph += step;
    else if (delta < -step) b->morph -= step;
    else b->morph = (float)b->morph_target;
}

/* ---- parameters ------------------------------------------------------------------------ */

static const char *const wave_names[] = { "Saw", "Square", "Morph", "Sine", "Reese" };
static const char *const drv_names[] = { "Off", "Soft", "RAT" };

/* defaults are schwung-303's (every knob at 0.5, Devilfish values stock), except Volume,
 * lowered from 0.8 so the nominal peak is ~0.5 */
static const x0x_param_t params[BASS303_NPARAMS] = {
    { "Cutoff", 127, 64, 0 },        /* (LoVE) 150 .. 5000 Hz, exponential (Open303: 314 .. 2394; same middle) */
    { "Reso", 127, 64, 0 },          /* (LoVE) 0 .. 130 %: past ~80 the 303 squeals, at the top it sings */
    { "EnvMod", 127, 64, 0 },        /* 0 .. 100 % */
    { "Decay", 127, 64, 0 },         /* 200 .. 2000 ms, exponential (stock 303 range) */
    { "Accent", 127, 64, 0 },        /* 0 .. 100 % */
    { "Wave", 4, 0, wave_names },
    { "Tune", 127, 64, 0 },          /* A4 = 440 + (pot - 64) * 0.625 Hz: 400 .. 479.4 */
    { "Volume", 127, 96, 0 },        /* -60 .. 0 dB; 96 = -14.6 dB: peaks ~0.5 (schwung-303: 102) */
    { "Drive", 127, 0, 0 },          /* 0 = bypass */
    { "DrvTyp", 2, 1, drv_names },
    { "Slide", 127, 21, 0 },         /* 2 .. 360 ms (Devilfish); 21 = 61 ms, stock is 60 */
    { "AccDec", 127, 7, 0 },         /* 30 .. 3000 ms (Devilfish); 7 = 194 ms, stock is 200 */
    { "Morph", 127, 64, 0 },        /* Sharkfin / Trapezoid / Notch-Trapezoid */
    { "DecWid", 1, 0, 0 },           /* (LoVE) DECAY's range: 0 the 303's (200 .. 2000 ms), 1 Devilfish's (30 .. 3000 ms) */
    { "SoftAt", 127, 0, 0 },         /* (LoVE) the notes not accented: an attack of 0.3 .. 30 ms (Devilfish); 0 = the 303's */
    { "Sub", 127, 0, 0 },            /* (LoVE) a square an octave down, into the filter */
    { "Track", 127, 0, 0 },          /* (LoVE) the cutoff follows the note, 0 .. 100 % (around C3) */
    { "PW", 127, 64, 0 },            /* (LoVE) the square's width; 64 = the 303's */
    { "Muffle", 127, 0, 0 },         /* (LoVE) the VCA's soft clip (Devilfish MUFFLER) */
    { "FM", 127, 0, 0 },             /* (LoVE) the oscillator into the cutoff (Devilfish filter FM) */
};

int bass303_nparams(void) { return BASS303_NPARAMS; }

const x0x_param_t *bass303_param(int i)
{
    return (i >= 0 && i < BASS303_NPARAMS) ? &params[i] : 0;
}

int bass303_get(const bass303_t *b, int i)
{
    return (i >= 0 && i < BASS303_NPARAMS) ? b->pot[i] : 0;
}

/* exp(-1/(tau_ms * fs / 1000)): one-pole / RC coefficient */
static float rc_coeff(float tau_ms, float fs)
{
    return tau_ms > 0.0f ? fm_expf(-1000.0f / (tau_ms * fs)) : 0.0f;
}

/* pw[m] = c^m, m = 0..BASS303_CTRL */
static void powers(float *pw, float c)
{
    int m;
    pw[0] = 1.0f;
    for (m = 1; m <= BASS303_CTRL; m++)
        pw[m] = pw[m - 1] * c;
}

/* the main envelope's multiplier changed: its powers, and the closed-form gains of the two RC
 * followers it drives, g[m] = (1-a) sum_{n=1..m} a^(m-n) c^n (so r_m = a^m r_0 + g[m] e_0) */
static void env_tables(bass303_t *b)
{
    int m;
    powers(b->env_pw, b->env_c);
    powers(b->a8_pw, b->a8_c);
    b->g1[0] = 0.0f;
    for (m = 1; m <= BASS303_CTRL; m++) {
        b->g1[m] = b->rc1_c * b->g1[m - 1] + (1.0f - b->rc1_c) * b->env_pw[m];
    }
}

/* (LoVE) SLIDE as the 303's: its RC on the pitch's CV (volts per octave), so the glide is even in semitones, not
 * in Hz (Open303 slews the frequency: up, it lingered low and rushed at the end) */
__attribute__((noinline)) static float slew_log(float y, float to, float c)
{
    y = to * fm_exp2f(c * fm_log2f(y / to));
    return fm_fabsf(y - to) < 1e-4f * to ? to : y;
}
#ifndef BASS_KEEP
#define BASS_KEEP 0.35f   /* (LoVE) the lows given back as RESO goes up: about half what the feedback takes (a 303 thins, not melts) */
#endif
#ifndef ACC_WOW
#define ACC_WOW 2.0f   /* (LoVE) the accent sweep's depth: one accent alone as Open303's, a run of them climbs higher */
#endif
/* Open303::calculateEnvModScalerAndOffset, the measured mapping */
B303_SMALL static void calc_envmod(bass303_t *b)
{
    float e = b->envmod_n;
    float c = fm_log2f(b->cutoff * (1.0f / 313.8152786f)) * (1.0f / 2.931683907f); /* log2(c1/c0) */
    c = fm_clampf(c, 0.0f, 1.0f);                  /* (LoVE: the wider CUTOFF, the measured curve kept at its ends) */
    float slo = 3.773996325f * e + 0.736965594f;
    float shi = 4.194548788f * e + 0.864344901f;
    b->env_scaler = (1.0f - c) * slo + c * shi;
    b->env_offset = 0.048292931f * c + 0.294391201f;
}

/* drive.h set_lowpass / set_low_shelf (TDF-II coefficients, a0-normalised) */
static void bq_lowpass(bass303_bq_t *q, float fc, float fs)
{
    float w = FM_TWO_PI * fc / fs, cs = fm_cosf(w), sn = fm_sinf(w);
    float alpha = sn * 0.707106781f, a0 = 1.0f + alpha;     /* sn / (2 q), q = 1/sqrt2 */
    q->b0 = 0.5f * (1.0f - cs) / a0;
    q->b1 = (1.0f - cs) / a0;
    q->b2 = q->b0;
    q->a1 = -2.0f * cs / a0;
    q->a2 = (1.0f - alpha) / a0;
}

static void bq_low_shelf(bass303_bq_t *q, float fc, float gain_db, float fs)
{
    float A = fm_db2lin(0.5f * gain_db);                       /* 10^(g/40) */
    float w = FM_TWO_PI * fc / fs, cs = fm_cosf(w), sn = fm_sinf(w);
    float alpha = sn * 0.707106781f;                           /* S = 1: sn/2 * sqrt(2) */
    float s2 = 2.0f * fm_sqrtf(A) * alpha;
    float a0 = (A + 1.0f) + (A - 1.0f) * cs + s2;
    q->b0 = A * ((A + 1.0f) - (A - 1.0f) * cs + s2) / a0;
    q->b1 = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * cs) / a0;
    q->b2 = A * ((A + 1.0f) - (A - 1.0f) * cs - s2) / a0;
    q->a1 = -2.0f * ((A - 1.0f) + (A + 1.0f) * cs) / a0;
    q->a2 = ((A + 1.0f) + (A - 1.0f) * cs - s2) / a0;
}

static inline float bq_run(bass303_bq_t *q, float x)
{
    float y = q->b0 * x + q->z1;
    q->z1 = q->b1 * x - q->a1 * y + q->z2;
    q->z2 = q->b2 * x - q->a2 * y;
    return y;
}

/* RAT op-amp: drive.h rat::State::update_op_amp_coeffs + the correction one-pole cutoff */
B303_SMALL static void rat_coeffs(bass303_t *b)
{
    const float R1 = 100000.0f, C1 = 1e-10f, Z1_B0 = 2.72149e-7f, Z1_B1 = 0.0027354f;
    const float Z1_A0 = 6.27638e-9f, Z1_A1 = 0.0000069f;
    const float t = 1.0f / BASS303_SR, s0 = t * 0.5f, s1 = t * t * 0.25f, s2 = t * t * t * 0.125f;
    float dist = fm_maxf(b->drv_amt, 0.001f);
    float z2_b0 = fm_maxf(dist * R1, 1.0f), z2_a0 = z2_b0 * C1;
    float a0 = Z1_B0 * z2_a0, a1 = Z1_B0 + Z1_B1 * z2_a0, a2 = Z1_B1 + z2_a0;
    float num[4], den[4], nz[4], dz[4], inv;
    int i;
    num[0] = a0; num[1] = a1 + Z1_A0 * z2_b0; num[2] = Z1_A1 * z2_b0 + Z1_B1 + z2_a0; num[3] = 1.0f;
    den[0] = a0; den[1] = a1; den[2] = a2; den[3] = 1.0f;
    for (i = 0; i < 2; i++) {                                  /* bilinear transform */
        const float *x = i ? den : num;
        float *o = i ? dz : nz;
        float x0 = x[0], x1 = x[1] * s0, x2 = x[2] * s1, x3 = x[3] * s2;
        o[0] = x0 + x1 + x2 + x3;
        o[1] = -3.0f * x0 - x1 + x2 + 3.0f * x3;
        o[2] = 3.0f * x0 - x1 - x2 + 3.0f * x3;
        o[3] = -x0 + x1 - x2 + x3;
    }
    inv = 1.0f / dz[0];
    for (i = 0; i < 4; i++) {
        b->r_b[i] = nz[i] * inv;
        b->r_a[i] = dz[i] * inv;
    }
    /* correction cutoff = MAX_GAIN_AT_1HZ / (dist * (MAX_DIST_GAIN - 1) + 1) */
    b->r_corr_b1 = fm_expf(-FM_TWO_PI / BASS303_SR * 1119360.558f / (dist * 2306.231003f + 1.0f));
}

/* 303 square = -tanh(F * (2p - 1) + O), F = dB2amp(36.9), O = 4.37 (fillWithSquare303,
 * after its 180 degree circular shift; LoVE: O moved by PW). Mean over a cycle, for the DC the mip-map drops:
 * -(ln cosh(F + O) - ln cosh(F - O)) / 2F; ln cosh(y) = y - ln 2 + ln(1 + e^-2y), y > 0, where e^-2y is below a
 * float's step (F - O >= 11 over PW's range): -((F + O) - (F - O)) / 2F, as Open303's own to the last bit. The hard
 * edge's height tanh(F + O) + tanh(F - O): 2. */
B303_SMALL static void sq_shape(bass303_t *b)
{
    const float F = 69.98419960f, O = b->sq_o;
    b->sq_dc = O == 4.37f ? b->sq_dc0 : -((F + O) - (F - O)) / (2.0f * F);   /* (the 303's: bass303_init's, exactly) */
    b->sq_h = O == 4.37f ? b->sq_h0 : 2.0f;
}
void bass303_set(bass303_t *b, int i, int v) { bass303_setf(b, i, (float)v); }
B303_SMALL void bass303_setf(bass303_t *b, int i, float x)
{
    float n;
    int v;
    if (i < 0 || i >= BASS303_NPARAMS)
        return;
    if (x < 0.0f)
        x = 0.0f;
    if (x > (float)params[i].max)
        x = (float)params[i].max;
    v = (int)(x + 0.5f);
    b->pot[i] = (uint8_t)v;
    if (i != BASS303_CUTOFF && i != BASS303_ENVMOD && i != BASS303_RESO && i != BASS303_ACCENT && i != BASS303_DRIVE)
        x = (float)v;                                          /* (the others: steps) */
    n = x * (1.0f / 127.0f);
    switch (i) {
    case BASS303_CUTOFF:
        b->cutoff = 150.0f * fm_exp2f(n * 5.058893689f);       /* (LoVE, Loup 2026-12-19: closes darker, opens brighter) log2(5000/150) */
        calc_envmod(b);
        break;
    case BASS303_ENVMOD:
        b->envmod_n = n;
        calc_envmod(b);
        break;
    case BASS303_RESO:                                         /* TeeBeeFilter::setResonance */
        b->reso = (1.0f - fm_expf(-3.0f * n)) * (1.0f / 0.950212932f) * (1.0f + 0.3f * n * n);   /* (LoVE) up to 1.3 */
        break;
    case BASS303_DECAY:                                        /* applied at the next note */
    {
        float ms = b->dec_wide ? 30.0f * fm_exp2f(n * 6.643856190f)   /* (LoVE, WIDE: 30 .. 3000 ms) */
                               : 200.0f * fm_exp2f(n * 3.321928095f);
        b->decay_c = rc_coeff(ms, BASS303_SR);
        b->a8_c = rc_coeff(0.2f * ms, BASS303_SR);             /* (LoVE) 808's amp: -60 dB in ~1.4 x DECAY (2 s: 2.8 s) */
    }
        break;
    case BASS303_DECWIDE:
        if (v != b->dec_wide) { b->dec_wide = v; bass303_setf(b, BASS303_DECAY, (float)b->pot[BASS303_DECAY]); }
        break;
    case BASS303_SOFTATK:                                      /* 0.3 * 100^n ms: 0.3 .. 30 */
        b->atk_on = v > 0;
        powers(b->atk_pw, rc_coeff(0.3f * fm_exp2f(n * 6.643856190f), BASS303_SR));
        break;
    case BASS303_SUB:
        b->sub_g = n;
        break;
    case BASS303_TRACK:
        b->trk = n;
        break;
    case BASS303_PW:
        b->sq_o = 4.37f + (float)(v - 64) * (55.0f / 64.0f);   /* (the falling edge from 8 % to 86 % of the cycle) */
        sq_shape(b);
        b->rdet = 0.0116f * n;                                 /* (REESE: +-20 cents at 127; 64 = +-10) */
        break;
    case BASS303_MUFFLE:                                       /* tanh(g x) / g^0.8, g 1 .. 8 (18 dB): the peaks squashed, the rest a little up */
        b->muf_g = v ? fm_db2lin(18.0f * n) : 0.0f;
        b->muf_i = v ? fm_db2lin(-14.4f * n) : 0.0f;          /* (g^-0.8) */
        break;
    case BASS303_FM:
        b->fm = 0.9f * n;
        break;
    case BASS303_ACCDEC:
        b->accdec_c = rc_coeff(30.0f + 2970.0f * n, BASS303_SR);
        break;
    case BASS303_ACCENT:
        b->accent = n;
        break;
    case BASS303_WAVE:
        b->wave = BASS303_MORPH_OSC || v != BASS303_WAVE_MORPH ? v : BASS303_WAVE_SQUARE;
        break;
    case BASS303_MORPH:
        bass303_set_morph(b, v);
        break;
    case BASS303_TUNE:
        b->tuning = 440.0f + (float)(v - 64) * 0.625f;
        break;
    case BASS303_VOLUME:
        b->amp_scaler = fm_db2lin(-60.0f + 60.0f * n);
        break;
    case BASS303_SLIDE:                                        /* slew tau = 0.2 * slide time */
        b->slew_c = rc_coeff(0.2f * (2.0f + 358.0f * n), BASS303_SR);
        powers(b->slew_pw, b->slew_c);
        break;
    case BASS303_DRIVE:
        b->drv_amt = n;
        b->s_gain = fm_db2lin(24.0f * n);
        b->s_inv = 1.0f / b->s_gain;
        rat_coeffs(b);
        break;
    case BASS303_DRVTYPE:
        if (v != b->drv_type) {                                /* drive.h set_model: fresh state */
            b->s_pre.z1 = b->s_pre.z2 = b->s_post.z1 = b->s_post.z2 = 0.0f;
            b->up_lp.z1 = b->up_lp.z2 = b->down_lp.z1 = b->down_lp.z2 = 0.0f;
            b->r_z[0] = b->r_z[1] = b->r_z[2] = b->r_corr_z = b->r_tone_z = 0.0f;
            b->dcb_x1 = b->dcb_y1 = 0.0f;
        }
        b->drv_type = v;
        break;
    }
}

/* clear everything that only matters while sound is running (Open303::triggerNote after idle) */
static void clear_audio_state(bass303_t *b)
{
    int i;
    b->dc.x1 = b->dc.x2 = b->dc.y1 = b->dc.y2 = 0.0f;
    b->hp1_x1 = b->hp1_y1 = 0.0f;
    b->f_y1 = b->f_y2 = b->f_y3 = b->f_y4 = b->fb_x1 = b->fb_y1 = b->lpb = 0.0f;
#if BASS303_OS >= 2
    for (i = 0; i < 6; i++)
        b->hb1[i].x1 = b->hb1[i].y1 = 0.0f;
#endif
#if BASS303_OS == 4
    for (i = 0; i < 3; i++)
        b->hb2[i].x1 = b->hb2[i].y1 = 0.0f;
#endif
    b->ap_x1 = b->ap_y1 = b->hp2_x1 = b->hp2_y1 = 0.0f;
    b->nt.x1 = b->nt.x2 = b->nt.y1 = b->nt.y2 = 0.0f;
    b->s_pre.z1 = b->s_pre.z2 = b->s_post.z1 = b->s_post.z2 = 0.0f;
    b->up_lp.z1 = b->up_lp.z2 = b->down_lp.z1 = b->down_lp.z2 = 0.0f;
    for (i = 0; i < 3; i++)
        b->r_z[i] = 0.0f;
    b->r_corr_z = b->r_tone_z = 0.0f;
    b->dcb_x1 = b->dcb_y1 = 0.0f;
    b->amp_y = 0.0f;
}

void bass303_init(bass303_t *b)
{
    uint8_t *p = (uint8_t *)b;
    unsigned k;
    int i;
    float w, sn, cs, alpha, scale, x, F, O, ln_cosh_p, ln_cosh_m;

    for (k = 0; k < sizeof(*b); k++)
        p[k] = 0;

    /* fixed (Open303 constructor + setSampleRate) */
    b->rc1_c = rc_coeff(3.0f, BASS303_SR);           /* normalAttack */
    b->sat = 1.0f;                                   /* (LoVE) SAT: the filter's squeeze, full */
    /* (LoVE) the accent sweep (C13 on the 303): charged from the envelope slowly, emptied slower, so that accents
     * close together climb on what the last one left (the "wow"); Open303 follows the envelope in 15 ms instead */
    b->rc2_c = rc_coeff(300.0f, BASS303_SR);
    powers(b->rc2u_pw, rc_coeff(45.0f, BASS303_SR));
    powers(b->rc1_pw, b->rc1_c);
    powers(b->rc2_pw, b->rc2_c);
    powers(b->ampd_pw, rc_coeff(1230.0f, BASS303_SR));         /* amp: y += (1 - c)(0 - y) */
    powers(b->ampn_pw, rc_coeff(3.0f, BASS303_SR));            /* release, normal: 3 ms (Open303 1 ms: a click on a ringing RESO) */
    powers(b->ampa_pw, rc_coeff(50.0f, BASS303_SR));           /* release, accented: 50 ms */
    powers(b->sm_pw, rc_coeff(6.0f, BASS303_SR));              /* (LoVE) the knobs' glide: 6 ms */

    w = FM_TWO_PI * 200.0f / BASS303_SR;             /* de-clicker: LOWPASS12, q = sqrt(.5) */
    sn = fm_sinf(w);
    cs = fm_cosf(w);
    alpha = sn * 0.707106781f;
    scale = 1.0f / (1.0f + alpha);
    b->dc_a1 = 2.0f * cs * scale;
    b->dc_a2 = (alpha - 1.0f) * scale;
    b->dc_b1 = (1.0f - cs) * scale;
    b->dc_b0 = 0.5f * b->dc_b1;

    x = fm_expf(-FM_TWO_PI * 44.486f / FSO);         /* OnePoleFilter HIGHPASS (dspguide) */
    b->hp1_b0 = 0.5f * (1.0f + x);
    b->hp1_a1 = x;
    x = fm_expf(-FM_TWO_PI * 100.0f / FSO);          /* feedback highpass (stock 150 Hz; LoVE 100: RESO bites lower) */
    b->fbhp_b0 = 0.5f * (1.0f + x);
    b->fbhp_a1 = x;
    x = fm_expf(-FM_TWO_PI * 44.486f / BASS303_SR);  /* the same two at the base rate (lite) */
    b->hp1l_b0 = 0.5f * (1.0f + x);
    b->hp1l_a1 = x;
    x = fm_expf(-FM_TWO_PI * 100.0f / BASS303_SR);
    b->fbhpl_b0 = 0.5f * (1.0f + x);
    b->fbhpl_a1 = x;
    x = fm_expf(-FM_TWO_PI * 24.167f / BASS303_SR);
    b->hp2_b0 = 0.5f * (1.0f + x);
    b->hp2_a1 = x;
    x = fm_tanf(FM_PI * 14.008f / BASS303_SR);       /* OnePoleFilter ALLPASS (DAFX) */
    b->ap_b0 = (x - 1.0f) / (x + 1.0f);
    b->ap_a1 = -b->ap_b0;

    w = FM_TWO_PI * 7.5164f / BASS303_SR;            /* BANDREJECT, 4.7 octaves */
    sn = fm_sinf(w);
    x = fm_sinf(0.5f * w);
    cs = 1.0f - 2.0f * x * x;                        /* cos w without the cancellation */
    x = 0.5f * FM_LN2 * 4.7f * w / sn;               /* alpha = sn * sinh(x) */
    alpha = sn * 0.5f * (fm_expf(x) - fm_expf(-x));
    scale = 1.0f / (1.0f + alpha);
    b->nt_a1 = 2.0f * cs * scale;
    b->nt_a2 = (alpha - 1.0f) * scale;
    b->nt_b0 = scale;
    b->nt_b1 = -2.0f * cs * scale;

    /* 303 square = -tanh(F * (2p - 1) + O), F = dB2amp(36.9), O = 4.37 (fillWithSquare303,
     * after its 180 degree circular shift). Mean over a cycle, for the DC the mip-map drops:
     * -(ln cosh(F + O) - ln cosh(F - O)) / 2F; ln cosh(y) = y - ln 2 + ln(1 + e^-2y), y > 0. (LoVE: PW at 64; sq_shape) */
    F = fm_db2lin(36.9f);
    O = 4.37f;
    ln_cosh_p = (F + O) + fm_logf(1.0f + fm_expf(-2.0f * (F + O)));
    ln_cosh_m = (F - O) + fm_logf(1.0f + fm_expf(-2.0f * (F - O)));
    b->sq_dc0 = -(ln_cosh_p - ln_cosh_m) / (2.0f * F);
    b->sq_h0 = fm_tanhf(F + O) + fm_tanhf(F - O);  /* height of the hard edge at p = 0 */
    b->sub_s = 1.0f;
    b->atk_y = 1.0f;

    /* drive.h prepare() */
    bq_low_shelf(&b->s_pre, 400.0f, 6.0f, BASS303_SR);
    bq_low_shelf(&b->s_post, 400.0f, -6.0f, BASS303_SR);
    bq_lowpass(&b->up_lp, 19000.0f, 2.0f * BASS303_SR);
    bq_lowpass(&b->down_lp, 19000.0f, 2.0f * BASS303_SR);
    /* tone fixed at 0.5: 1 / (2 pi (0.5 * 100k + 1.5k) 3.3n) */
    b->r_tone_b1 = fm_expf(-FM_TWO_PI / BASS303_SR / (FM_TWO_PI * 51500.0f * 3.3e-9f));

    b->drv_type = -1;
    for (i = 0; i < BASS303_NPARAMS; i++)
        bass303_set(b, i, params[i].def);

    b->morph_target = 64;
    b->morph = 64.0f;
    b->osc_freq = b->slew_y = 440.0f;
    b->env_c = b->decay_c;
    env_tables(b);
    b->env_y = 0.0f;
    b->idle = 1;
    b->snap = 1;
}

/* ---- notes ----------------------------------------------------------------------------- */

static void set_accent_state(bass303_t *b, int accent)
{
    if (accent) {
        b->accent_gain = b->accent;
        b->env_c = b->wave == BASS303_WAVE_SINE ? b->decay_c : b->accdec_c;   /* setMainEnvDecay(accentDecay); (808: DECAY, accented too) */
    } else {
        b->accent_gain = 0.0f;
        b->env_c = b->decay_c;
    }
    b->amp_acc = accent != 0;            /* release: accentAmpRelease 50 ms, normal 1 ms */
    env_tables(b);
}

void bass303_note_on(bass303_t *b, int note, int accent, int slide)
{
    float f;
    if (note < 0)
        note = 0;
    if (note > 127)
        note = 127;
    f = b->tuning * fm_exp2f((float)(note - 69) * (1.0f / 12.0f));
    set_accent_state(b, accent);
    b->boost = 0.45f + 4.0f * b->accent_gain;   /* (LoVE) the main envelope's push on the amp (faded at note off: run) */
    b->osc_freq = f;
    if (!(slide && b->gate)) {           /* triggerNote; else slideToNote (no retrigger) */
        b->slew_y = f;                   /* pitchSlewLimiter.setState */
        b->env_y = 1.0f / b->env_c;      /* mainEnv.trigger: the next sample is 1 */
        b->amp_trig = 1;                 /* ampEnv.noteOn: attack time 0 */
        b->trig = 1;
    }
    if (b->idle)
        b->snap = 1;                     /* no interpolation from the stale control values */
    b->gate = 1;
    b->idle = 0;
    b->quiet = 0;
    b->started = 1;
}

void bass303_note_off(bass303_t *b) { b->gate = 0; }
void bass303_set_lite(bass303_t *b, int on) { b->lite = on != 0; }
void bass303_set_analog(bass303_t *b, float amount) { b->analog = amount < 0.0f ? -1.0f : fm_clampf(amount, 0.0f, 1.0f); }   /* (-1: DIODE) */
void bass303_all_off(bass303_t *b) { b->gate = 0; }

/* ---- render ---------------------------------------------------------------------------- */

/* polyBLEP residual for a unit (2-high) step at phase 0, t in [0, 1), dt = increment. The
 * divides happen only on the two samples per period next to the step. */
static inline float blep(float t, float dt)
{
    float x;
    if (t < dt) {
        x = t / dt;
        return x + x - x * x - 1.0f;
    }
    if (t > 1.0f - dt) {
        x = (t - 1.0f) / dt;
        return x * x + x + x + 1.0f;
    }
    return 0.0f;
}

#if BASS303_OS >= 2
static inline float hb(bass303_ap_t *s, float a, float x)
{
    float y = a * (x - s->y1) + s->x1;
    s->x1 = x;
    s->y1 = y;
    return y;
}
#endif

/* Halfband decimators: polyphase allpass pairs (de Soras' hiir structure; coefficients from
 * its closed-form elliptic design, response checked numerically). 2x -> 1x: 6 coefficients,
 * transition 0.04 (passband flat to 18.5 kHz, -74.5 dB from 25.6 kHz at the 2x rate). 4x -> 2x:
 * 3 coefficients, transition 0.137 (flat to 19.9 kHz, -62 dB over the band that folds below
 * 20 kHz). 8 / 4 coefficients (-99 / -81 dB) measured the same alias floor in
 * tests/host/run_bass303.sh: what reaches the decimator is already low-passed by the ladder.
 * Paths: even coefficients take the newer sample, odd ones the older. */
#if BASS303_OS >= 2
static inline float decim_hb1(bass303_ap_t *s, float x_old, float x_new)
{
    float a = x_new, c = x_old;
    a = hb(&s[0], 0.068204076f, a);
    c = hb(&s[1], 0.240270358f, c);
    a = hb(&s[2], 0.448676236f, a);
    c = hb(&s[3], 0.641122367f, c);
    a = hb(&s[4], 0.799997564f, a);
    c = hb(&s[5], 0.934482236f, c);
    return 0.5f * (a + c);
}
#endif
#if BASS303_OS == 4
static inline float decim_hb2(bass303_ap_t *s, float x_old, float x_new)
{
    float a = x_new, c = x_old;
    a = hb(&s[0], 0.104996100f, a);
    c = hb(&s[1], 0.375357314f, c);
    a = hb(&s[2], 0.754467339f, a);
    return 0.5f * (a + c);
}
#endif

/* While idle, advance what Open303 keeps running so the next note starts where the
 * reference would: oscillator phase, slew, the main envelope and its RC followers
 * (closed forms of N steps of each recursion). */
static void idle_advance(bass303_t *b, int n)
{
    float N = (float)n, cn, an, ph;
    if (!b->started)
        return;                                       /* Open303 does not run before note 1 */
    ph = b->phase + N * b->slew_y * (1.0f / BASS303_SR);    /* N base samples */
    b->phase = ph - fm_floorf(ph);
    if (b->slew_y != b->osc_freq) b->slew_y = slew_log(b->slew_y, b->osc_freq, fm_powf(b->slew_c, N));
    cn = fm_powf(b->env_c, N);
    an = fm_powf(b->rc1_c, N);
    /* r[n] = a r[n-1] + (1-a) u[n], u[n] = E c^n:  r_N = a^N r0 + (1-a) E c (c^N - a^N)/(c - a) */
    b->rc1_y = an * b->rc1_y + (1.0f - b->rc1_c) * b->env_y * b->env_c * (cn - an) / (b->env_c - b->rc1_c);
    b->rc2_y *= fm_powf(b->rc2_c, N);                 /* (LoVE: idle, the envelope below it: the accent's cap empties) */
    b->env_y = fm_flush(b->env_y * cn);
    b->rc1_y = fm_flush(b->rc1_y);
    b->rc2_y = fm_flush(b->rc2_y);
}

static void drive_block(bass303_t *b, float *out, int n)
{
    int i;
    float y, v, u0, u1, yh;
    if (b->drv_type == BASS303_DRV_SOFT) {
        const float g = b->s_gain, ig = b->s_inv;
        for (i = 0; i < n; i++) {
            v = bq_run(&b->s_pre, out[i]) * g;
            u0 = 2.0f * bq_run(&b->up_lp, v);
            u1 = 2.0f * bq_run(&b->up_lp, 0.0f);
            bq_run(&b->down_lp, fm_tanhf(u0 + 0.15f) - 0.14888503f);
            y = bq_run(&b->down_lp, fm_tanhf(u1 + 0.15f) - 0.14888503f);
            y = bq_run(&b->s_post, y * ig);
            yh = y - b->dcb_x1 + 0.9996f * b->dcb_y1;
            b->dcb_x1 = y;
            b->dcb_y1 = yh;
            out[i] = yh;
        }
    } else {                                           /* RAT */
        const float *rb = b->r_b, *ra = b->r_a;
        const float cb1 = b->r_corr_b1, tb1 = b->r_tone_b1;
        float x, x2;
        for (i = 0; i < n; i++) {
            x = out[i];
            y = x * rb[0] + b->r_z[0];                 /* op-amp, 3rd-order TDF-II */
            b->r_z[0] = x * rb[1] - y * ra[1] + b->r_z[1];
            b->r_z[1] = x * rb[2] - y * ra[2] + b->r_z[2];
            b->r_z[2] = x * rb[3] - y * ra[3];
            b->r_corr_z = y * (1.0f - cb1) + b->r_corr_z * cb1;
            v = b->r_corr_z * 1.877f;
            u0 = 2.0f * bq_run(&b->up_lp, v);
            u1 = 2.0f * bq_run(&b->up_lp, 0.0f);
            {   /* x / (1 + x^4)^(1/4) = x s t, s = y^(-1/2), t = s^(-1/2) = y^(1/4): no divide */
                float s0, s1;
                x2 = u0 * u0;
                s0 = fm_rsqrtf(1.0f + x2 * x2);
                u0 *= s0 * fm_rsqrtf(s0);
                x2 = u1 * u1;
                s1 = fm_rsqrtf(1.0f + x2 * x2);
                u1 *= s1 * fm_rsqrtf(s1);
            }
            bq_run(&b->down_lp, u0);
            y = bq_run(&b->down_lp, u1) * 0.3204805f;
            b->r_tone_z = y * (1.0f - tb1) + b->r_tone_z * tb1;
            y = b->r_tone_z;
            yh = y - b->dcb_x1 + 0.9996f * b->dcb_y1;
            b->dcb_x1 = y;
            b->dcb_y1 = yh;
            out[i] = yh;
        }
    }
}

static const float recip[5] = { 0.0f, 1.0f, 0.5f, 0.333333343f, 0.25f };

/* (LoVE) the extras' sums, apart (noinline): each costs a call only while its knob is up, and the RAM keeps run small */
#define B303_APART __attribute__((noinline))
B303_APART static float muffle(float x, float g, float gi) { return fm_tanhf(x * g) * gi; }
B303_APART static float track(float trk, float hz) { return fm_exp2f(trk * fm_log2f(hz * (1.0f / 130.8128f))); }   /* (around C3) */
/* the TB_303 coefficients for x = fc / fso * sqrt(.5) (as the control step's), *k times RESO */
B303_APART static float fm_coeffs(float x, float reso, float *k)
{
    *k = (x * (x * (x * (x * (x * (x + 7198.6997f) - 5837.7917f) - 476.47308f) + 614.95611f) + 213.87126f) + 16.998792f) * reso;
    return (0.00045522346f + 6.1922189f * x) / (1.0f + 12.358354f * x + 4.4156345f * (x * x));
}

static void run(bass303_t *b, float *out, int n)
{
    int i, j, m;
    /* hot state in locals: out[] may alias the struct's floats, which would force reloads */
    float phase = b->phase, inc = b->c_inc, f_b0 = b->c_b0, k = b->c_k, g2 = b->c_g2, a = b->c_a;
    float hp1x = b->hp1_x1, hp1y = b->hp1_y1;
    float y1 = b->f_y1, y2 = b->f_y2, y3 = b->f_y3, y4 = b->f_y4, fbx = b->fb_x1, fby = b->fb_y1, lpb = b->lpb;
    const float osc_freq = b->osc_freq, acc = b->accent_gain;
    const float scaler = b->env_scaler, offset = b->env_offset, cutoff = b->cutoff, r = b->reso;
    /* (LoVE) 808: the amp decays on DECAY (a8_pw), held or released: a long tail, no cut at note off */
    const int s808 = b->wave == BASS303_WAVE_SINE, reese = b->wave == BASS303_WAVE_REESE;
    const float *amp_pw = s808 ? b->a8_pw : b->gate ? b->ampd_pw : b->amp_acc ? b->ampa_pw : b->ampn_pw;
    const float rdet = b->rdet;
    float phase2 = b->phase2;
    /* the overload guard's lite mode: no oversampling; a change of rate jumps to the new rate's
     * coefficients (snap) rather than gliding between the two rates' values */
    const int lite = b->lite;
    const int nos = lite ? 1 : BASS303_OS;
    const float fso = lite ? BASS303_SR : FSO;
    const float hp1_b0 = lite ? b->hp1l_b0 : b->hp1_b0, hp1_a1 = lite ? b->hp1l_a1 : b->hp1_a1;
    const float fb_b0 = lite ? b->fbhpl_b0 : b->fbhp_b0, fb_a1 = lite ? b->fbhpl_a1 : b->fbhp_a1;
    const float sq_dc = b->sq_dc, sq_h2 = 0.5f * b->sq_h;
    const float out_gain = b->amp_scaler;
    const int square = b->wave;
    /* (LoVE) the extras: SUB's level, the square's offset (PW), FM, MUFFLER, SOFT ATK, TRACK */
    const float sub_g = b->sub_g, sq_o = b->sq_o, fmd = b->fm, muf_g = b->muf_g, muf_i = b->muf_i;
    const int soft = b->atk_on && acc <= 0.0f;
    const float fx_lo = 200.0f * (0.707106781f / fso), fx_hi = 20000.0f * (0.707106781f / fso);   /* (FM: the cutoff's range) */
    float sub_s = b->sub_s;
    const float lpc = lite ? 0.01415f : 0.00710f;          /* (LoVE) 100 Hz, one pole */
    /* (LoVE) ANALOG: tanh(t d) / d, d = 0.25 .. 3 with the amount times RESO; below ~0.3 the curve is the line (Open303) */
    const int lim = r > 1.0f || b->reso_s > 1.0f;
    /* (LoVE, Loup 2026-12-20: "un signal vraiment clean") SAT scales the squeeze (DIODE's, ANALOG's): 0 = the ladder clean,
     * as PURE; past RESO 1 (~RES 85) a soft ceiling stays (0.1 at SAT 0: the self-oscillation needs one; +6 dB at RES 127) */
    const float an = b->analog;
    float an_d = an == 0.0f ? 0.0f : (an < 0.0f ? 1.0f : 0.25f + 2.75f * an * r) * b->sat;
    if (lim && an_d < 0.1f + 0.2f * b->sat) an_d = 0.1f + 0.2f * b->sat;   /* (PURE at SAT 1: 0.3, as it was) */
    const float an_i = an_d > 0.0f ? 1.0f / an_d : 0.0f;   /* (DIODE, an -1: a fixed squeeze, RESO kept: the loud parts squashed, the peak rings on) */   /* (the squeeze grows with RESO: at 0 it is nearly the line, Loup 2026-12-02) */
    float os[BASS303_OS];
    bass303_morph_mix_t mix;
    const int morph = BASS303_MORPH_OSC && square == BASS303_WAVE_MORPH;
    if (morph) morph_prepare(&mix, b->morph);

    for (i = 0; i < n; i += m) {
        float bkr, fxc, e0, fc, fx, n_b0, n_k, n_g2, n_inc, n_a, rm, d_inc, d_b0, d_k, d_g2, d_a;
        m = n - i < BASS303_CTRL ? n - i : BASS303_CTRL;
        if (morph && b->morph != (float)b->morph_target) {
            morph_advance(b, m);
            morph_prepare(&mix, b->morph);
        }

        /* ---- control step: Open303's per-sample recursions advanced m samples in closed
         * form (exact), then the cutoff and amp they produce at the chunk's last sample */
        e0 = b->env_y;                                         /* main envelope: y *= c */
        b->env_y = e0 * b->env_pw[m];
        b->rc1_y = b->rc1_pw[m] * b->rc1_y + b->g1[m] * e0;    /* RC followers of it */
        {   /* (LoVE) the accent's cap: towards the envelope, charging slowly (accented notes only), emptying slower */
            float e1 = acc > 0.0f ? b->env_y : 0.0f;
            b->rc2_y = e1 + (e1 > b->rc2_y ? b->rc2u_pw[m] : b->rc2_pw[m]) * (b->rc2_y - e1);
        }
        if (b->slew_y != osc_freq) b->slew_y = slew_log(b->slew_y, osc_freq, b->slew_pw[m]);
        if (b->amp_trig) {                                     /* attack 0: 1, then decay */
            b->amp_y = amp_pw[m - 1];
            b->amp_trig = 0;
        } else {
            b->amp_y *= amp_pw[m];
        }
        if (lite != b->lite_cur) {
            b->lite_cur = lite;
            b->snap = 1;
        }
        n_inc = b->slew_y * (1.0f / fso);
        /* (LoVE, Loup 2026-12-19: "une saturation étrange dans la release") the main envelope's push on the amp
         * (0.45 + 4 x accent) went off with the gate at once: an accented note fell -10 dB in 2 ms (a crackle on the
         * bass, as a clip) before its 50 ms release. Now faded out in 6 ms (sm_pw): the fall is smooth, the tail as long */
        if (!b->gate && !s808) b->boost = fm_flush(b->boost * b->sm_pw[m]);
        n_a = b->amp_y + b->boost * b->env_y;
        if (soft) {                                            /* (LoVE) SOFT ATK: y -> 1, from 0 at a trigger */
            if (b->trig) b->atk_y = 0.0f;
            b->atk_y = 1.0f - (1.0f - b->atk_y) * b->atk_pw[m];
            n_a *= b->atk_y;
        } else b->atk_y = 1.0f;
        if (b->snap) { b->cut_s = cutoff; b->sc_s = scaler; b->off_s = offset; b->reso_s = r; }
        else {                                                 /* (LoVE) the knobs glide (the cutoff in octaves) */
            float c = b->sm_pw[m];
            b->cut_s = cutoff * fm_exp2f(c * fm_log2f(b->cut_s / cutoff));
            b->sc_s = scaler + c * (b->sc_s - scaler);
            b->off_s = offset + c * (b->off_s - offset);
            b->reso_s = r + c * (b->reso_s - r);
            /* (there: exactly, so a glide towards 0 does not run on into the denormals) */
            if (fm_fabsf(b->reso_s - r) < 1e-6f) b->reso_s = r;
            if (fm_fabsf(b->sc_s - scaler) < 1e-6f) b->sc_s = scaler;
            if (fm_fabsf(b->off_s - offset) < 1e-6f) b->off_s = offset;
            if (fm_fabsf(b->cut_s - cutoff) < 1e-3f) b->cut_s = cutoff;
        }
        fc = b->cut_s * fm_exp2f(b->sc_s * (b->rc1_y - b->off_s) + acc * ACC_WOW * b->rc2_y);   /* n1 = n2 = 1 */
        if (b->trk > 0.0f) fc *= track(b->trk, b->slew_y);   /* (LoVE) TRACK */
        fc = fm_clampf(fc, 40.0f, 20000.0f);
        /* TeeBeeFilter::calculateCoefficientsApprox4, TB_303 branch only (the a1 polynomial
         * it computes first is overwritten there, so it is skipped) */
        fx = fc * (0.707106781f / fso);
        n_b0 = (0.00045522346f + 6.1922189f * fx) / (1.0f + 12.358354f * fx + 4.4156345f * (fx * fx));
        n_k = fx * (fx * (fx * (fx * (fx * (fx + 7198.6997f) - 5837.7917f) - 476.47308f) + 614.95611f) + 213.87126f) + 16.998792f;
        {   /* (LoVE) the level's make-up stops at RESO 1 (Open303's top): past it the peak itself grows */
            float rg = b->reso_s < 1.0f ? b->reso_s : 1.0f;
            n_g2 = 2.0f * ((n_k * (1.0f / 17.0f) - 1.0f) * rg + 1.0f) * (1.0f + rg);
        }
        n_k *= b->reso_s;
        if (b->snap) {                                         /* first chunk after init / idle */
            inc = n_inc; f_b0 = n_b0; k = n_k; g2 = n_g2; a = n_a;
            d_inc = d_b0 = d_k = d_g2 = d_a = 0.0f;
            b->snap = 0;
        } else {                                               /* per-sample linear interpolation */
            rm = recip[m];
            d_inc = (n_inc - inc) * rm;
            d_b0 = (n_b0 - f_b0) * rm;
            d_k = (n_k - k) * rm;
            d_g2 = (n_g2 - g2) * rm;
            d_a = (n_a - a) * rm;
            if (b->trig) {               /* a trigger jumps pitch and amp in Open303: no ramp */
                inc = n_inc;
                a = n_a;
                d_inc = d_a = 0.0f;
                if (soft) { a = 0.0f; d_a = n_a * rm; }   /* (LoVE) SOFT ATK: from silence */
            }
        }
        b->trig = 0;
        fxc = fx;
        bkr = BASS_KEEP * b->reso_s;                                              /* (LoVE, FM: the cutoff it moves) */

        for (j = 0; j < m; j++) {
            float s, t, ym, amp;
            inc += d_inc;
            f_b0 += d_b0;
            k += d_k;
            g2 += d_g2;
            a += d_a;

            /* amp: de-clicked (200 Hz Butterworth), per sample */
            ym = b->dc_b0 * (a + b->dc.x2) + b->dc_b1 * b->dc.x1 + b->dc_a1 * b->dc.y1 + b->dc_a2 * b->dc.y2;
            b->dc.x2 = b->dc.x1;
            b->dc.x1 = a;
            b->dc.y2 = b->dc.y1;
            b->dc.y1 = ym;
            amp = ym * out_gain;

            /* oversampled: oscillator -> highpass -> TeeBeeFilter */
            {
                int q;
                for (q = 0; q < nos; q++) {
                    float pinc = inc;
                    if (morph) {
                        s = morph_eval(&mix, phase, inc);
                    } else if (s808) {                          /* (LoVE) 808: a sine */
                        s = fm_sin_pi(FM_TWO_PI * phase - FM_PI);
                    } else if (reese) {                         /* (LoVE) REESE: two saws, one a little flat, one sharp */
                        float i2 = inc * (1.0f + rdet);
                        pinc = inc * (1.0f - rdet);
                        t = phase + 0.5f;
                        if (t >= 1.0f)
                            t -= 1.0f;
                        s = t + t - 1.0f - blep(t, pinc);
                        t = phase2 + 0.5f;
                        if (t >= 1.0f)
                            t -= 1.0f;
                        s = -0.7f * (s + t + t - 1.0f - blep(t, i2));
                        phase2 += i2;
                        if (phase2 >= 1.0f)
                            phase2 -= 1.0f;
                    } else if (!square) {
                        t = phase + 0.5f;                       /* Saw303: rises -1..1, jump at p = .5 */
                        if (t >= 1.0f)
                            t -= 1.0f;
                        s = -(t + t - 1.0f - blep(t, inc));     /* Open303 inverts the osc */
                    } else {
                        /* Square303 (shaped saw, minus its mean, polyBLEP on the hard rising edge
                         * at p = 0), times 0.5 as BlendOscillator scales it, inverted */
                        s = 0.5f * (fm_tanhf(69.98419960f * (phase + phase - 1.0f) + sq_o)
                                    + sq_dc - sq_h2 * blep(phase, inc));
                    }
                    if (sub_g > 0.0f)            /* (LoVE) SUB: its step where the oscillator wraps, polyBLEP'd */
                        s += sub_g * (sub_s + (phase < 0.5f ? sub_s : -sub_s) * blep(phase, pinc));
                    phase += pinc;
                    if (phase >= 1.0f) {
                        phase -= 1.0f;
                        sub_s = -sub_s;
                    }

                    if (s808) ym = s;                   /* (LoVE) 808: its sub under 44 Hz kept */
                    else {
                        ym = hp1_b0 * (s - hp1x) + hp1_a1 * hp1y;
                        hp1x = s;
                        hp1y = ym;
                    }

                    float fb0 = f_b0, kk = k;
                    if (fmd > 0.0f) {            /* (LoVE) FM: the cutoff moved by the oscillator, the filter's coefficients
                                                  * computed for it (as the control step does: a mismatched feedback
                                                  * would ring up at a high RESO) */
                        float x = 1.0f + fmd * s;        /* (s with SUB: -2 .. 2) */
                        x = fm_clampf(fxc * (x > 0.05f ? x : 0.05f), fx_lo, fx_hi);
                        fb0 = fm_coeffs(x, b->reso_s, &kk);
                    }
                    t = kk * y4;                                /* feedback through the highpass */
                    fby = fb_b0 * (t - fbx) + fb_a1 * fby;
                    fbx = t;
                    t = ym - fby;
                    if (an_d > 0.0f && (t > 1e-4f || t < -1e-4f)) t = muffle(t, an_d, an_i);   /* (LoVE) DIODE / ANALOG: the ladder's input squeezed (below 1e-4 the curve is the line); PURE past RESO 1: a soft ceiling */
                    y1 += 2.0f * fb0 * (t - y1 + y2);
                    y2 += fb0 * (y1 - 2.0f * y2 + y3);
                    y3 += fb0 * (y2 - 2.0f * y3 + y4);
                    y4 += fb0 * (y3 - 2.0f * y4);
                    lpb += lpc * (ym - lpb);             /* (LoVE) the lows the feedback takes, given back in part */
                    os[q] = g2 * y4 + bkr * lpb;
                }
            }
#if BASS303_OS == 1
            s = os[0];
#elif BASS303_OS == 2
            s = lite ? os[0] : decim_hb1(b->hb1, os[0], os[1]);
#else
            s = lite ? os[0] : decim_hb1(b->hb1, decim_hb2(b->hb2, os[0], os[1]), decim_hb2(b->hb2, os[2], os[3]));
#endif

            /* allpass 14 Hz, highpass 24 Hz, notch 7.5 Hz at the base rate */
            t = b->ap_b0 * (s - b->ap_y1) + b->ap_x1;
            b->ap_x1 = s;
            b->ap_y1 = t;
            s = b->hp2_b0 * (t - b->hp2_x1) + b->hp2_a1 * b->hp2_y1;
            b->hp2_x1 = t;
            b->hp2_y1 = s;
            t = b->nt_b0 * (s + b->nt.x2) + b->nt_b1 * b->nt.x1 + b->nt_a1 * b->nt.y1 + b->nt_a2 * b->nt.y2;
            b->nt.x2 = b->nt.x1;
            b->nt.x1 = s;
            b->nt.y2 = b->nt.y1;
            b->nt.y1 = t;
            t *= amp;
            if (muf_g > 0.0f)                    /* (LoVE) MUFFLER: the VCA's soft clip */
                t = muffle(t, muf_g, muf_i);
            out[i + j] = t;
        }
    }

    b->phase = phase;
    b->phase2 = phase2;
    b->sub_s = sub_s;
    b->c_inc = inc;
    b->c_b0 = f_b0;
    b->c_k = k;
    b->c_g2 = g2;
    b->c_a = a;
    b->env_y = fm_flush(b->env_y);
    b->rc1_y = fm_flush(b->rc1_y);
    b->rc2_y = fm_flush(b->rc2_y);
    b->amp_y = fm_flush(b->amp_y);
    /* (LoVE) the filter's and the highpasses' states flushed too: with RESO at 0 the feedback highpass gets no
     * input and decays for ever, into the denormals (tests/denorm_test.c: 3063 blocks, the 303 at RESO 0) */
    b->hp1_x1 = fm_flush(hp1x);
    b->hp1_y1 = fm_flush(hp1y);
    b->f_y1 = fm_flush(y1);
    b->f_y2 = fm_flush(y2);
    b->f_y3 = fm_flush(y3);
    b->f_y4 = fm_flush(y4);
    b->lpb = fm_flush(lpb);
    b->fb_x1 = fm_flush(fbx);
    b->fb_y1 = fm_flush(fby);
    b->ap_x1 = fm_flush(b->ap_x1); b->ap_y1 = fm_flush(b->ap_y1);
    b->hp2_x1 = fm_flush(b->hp2_x1); b->hp2_y1 = fm_flush(b->hp2_y1);
    b->nt.x1 = fm_flush(b->nt.x1); b->nt.x2 = fm_flush(b->nt.x2); b->nt.y1 = fm_flush(b->nt.y1); b->nt.y2 = fm_flush(b->nt.y2);
}

void bass303_render(bass303_t *b, float *out, int n)
{
    int i;
    if (b->idle) {
        for (i = 0; i < n; i++)
            out[i] = 0.0f;
        idle_advance(b, n);
        b->morph = (float)b->morph_target;
        return;
    }
    run(b, out, n);

    if (b->drv_type != BASS303_DRV_OFF && b->drv_amt > 0.0f)
        drive_block(b, out, n);

    /* states that decay toward zero while the engine still runs (the idle hold-off, where the
     * amp is exactly 0): flushed once per block, before they can reach denormals */
    b->dc.x1 = fm_flush(b->dc.x1);
    b->dc.x2 = fm_flush(b->dc.x2);
    b->dc.y1 = fm_flush(b->dc.y1);
    b->dc.y2 = fm_flush(b->dc.y2);
    b->s_pre.z1 = fm_flush(b->s_pre.z1);
    b->s_pre.z2 = fm_flush(b->s_pre.z2);
    b->s_post.z1 = fm_flush(b->s_post.z1);
    b->s_post.z2 = fm_flush(b->s_post.z2);
    b->up_lp.z1 = fm_flush(b->up_lp.z1);
    b->up_lp.z2 = fm_flush(b->up_lp.z2);
    b->down_lp.z1 = fm_flush(b->down_lp.z1);
    b->down_lp.z2 = fm_flush(b->down_lp.z2);
    b->r_z[0] = fm_flush(b->r_z[0]);
    b->r_z[1] = fm_flush(b->r_z[1]);
    b->r_z[2] = fm_flush(b->r_z[2]);
    b->r_corr_z = fm_flush(b->r_corr_z);
    b->r_tone_z = fm_flush(b->r_tone_z);
    b->dcb_x1 = fm_flush(b->dcb_x1);
    b->dcb_y1 = fm_flush(b->dcb_y1);

    /* idle: gate off, amp envelope and de-clicker below -120 dB and the drive's DC blocker
     * settled, for BASS303_IDLE_HOLD samples in a row (see bass303.h) */
    if (!b->gate && b->amp_y < 1e-6f && fm_fabsf(b->dc.y1) < 1e-6f && fm_fabsf(b->dc.y2) < 1e-6f
        && fm_fabsf(b->dcb_y1) < 1e-6f) {
        b->quiet += n;
        if (b->quiet >= BASS303_IDLE_HOLD) {
            clear_audio_state(b);
            b->idle = 1;
        }
    } else {
        b->quiet = 0;
    }
}
