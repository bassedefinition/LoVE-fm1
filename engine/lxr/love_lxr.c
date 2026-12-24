/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE's bridge to the LXR engine (love_lxr.h). Built with the engine's own flags (fm1_prefix.h, shim/). Instead of
 * mixer_calcNextSampleBlock, which computes the six sound engines every block and sends them through the FX bus, LoVE
 * runs the shared part once a block (llxr_block) and each sound engine only while it sounds (llxr_render), through
 * LoVE's own voices, pans and effects. No FX bus: LoVE has its own (fxstub.c). */
#include "Soundengine/DSPAudio/DrumVoice.h"
#include "Soundengine/DSPAudio/Snare.h"
#include "Soundengine/DSPAudio/HiHat.h"
#include "Soundengine/DSPAudio/CymbalVoice.h"
#include "Soundengine/DSPAudio/lfo.h"
#include "Soundengine/DSPAudio/ResonantFilter.h"
#include "Soundengine/DSPAudio/modulationNode.h"
#include "Soundengine/DSPAudio/SlopeEg2.h"
#include "Soundengine/DSPAudio/mixer.h"
#include "lxr_core.h"
#include "love_lxr.h"
#include "Soundengine/DSPAudio/transientTables.h"
void mixer_decimateBlock(const uint8_t voiceNr, int16_t* buffer);

#define TAIL_BLOCKS 8                     /* after the envelope stops: the filter's and the drive's ring (~12 ms) */
static uint8_t tail[LLXR_ENGINES];

static int ready;
static uint8_t base[END_OF_SOUND_PARAMETERS];   /* the init kit as loaded (what no row of a sound sets) */
void llxr_init(void) { lxr_host_init(); lxr_host_initKit(base); lxr_host_kitAsLoaded(base, base); for (int e = 0; e < LLXR_ENGINES; e++) tail[e] = 0; ready = 1; }
__attribute__((noinline)) void llxr_ready(void) { if (!ready) llxr_init(); }   /* (noinline: tools/xipcheck.py allows it, its first call builds the tables) */
/* (LoVE, project 24) each row's parameter on each engine (drum 1..3, snare, cymbal, hat), NOPAR where it has none */
#define NOPAR 0xFFFFu
static const uint16_t ROW[LLXR_NROW][LLXR_ENGINES] = {
    { PAR_COARSE1, PAR_COARSE2, PAR_COARSE3, PAR_COARSE4, PAR_COARSE5, PAR_COARSE6 },                       /* PITCH */
    { PAR_OSC_WAVE_DRUM1, PAR_OSC_WAVE_DRUM2, PAR_OSC_WAVE_DRUM3, PAR_OSC_WAVE_SNARE, PAR_WAVE1_CYM, PAR_WAVE1_HH },   /* WAVE */
    { PAR_FM_FREQ1, PAR_FM_FREQ2, PAR_FM_FREQ3, PAR_NOISE_FREQ1, PAR_MOD_OSC_F1_CYM, PAR_MOD_OSC_F1 },       /* RATIO: FM's, the noise's colour, the metal's */
    { PAR_FILTER_FREQ_1, PAR_FILTER_FREQ_2, PAR_FILTER_FREQ_3, PAR_FILTER_FREQ_4, PAR_FILTER_FREQ_5, PAR_FILTER_FREQ_6 },   /* TONE */
    { PAR_RESO_1, PAR_RESO_2, PAR_RESO_3, PAR_RESO_4, PAR_RESO_5, PAR_RESO_6 },
    { PAR_FILTER_TYPE_1, PAR_FILTER_TYPE_2, PAR_FILTER_TYPE_3, PAR_FILTER_TYPE_4, PAR_FILTER_TYPE_5, PAR_FILTER_TYPE_6 },   /* TYPE */
    { PAR_DRIVE1, PAR_DRIVE2, PAR_DRIVE3, PAR_SNARE_DISTORTION, PAR_CYMBAL_DISTORTION, PAR_HAT_DISTORTION },
    { PAR_MODAMNT1, PAR_MODAMNT2, PAR_MODAMNT3, PAR_MODAMNT4, NOPAR, NOPAR },                                /* PUNCH: the pitch envelope's depth */
    { PAR_MOD_EG1, PAR_MOD_EG2, PAR_MOD_EG3, PAR_MOD_EG4, NOPAR, NOPAR },                                    /* SWEEP: its time */
    { PAR_TRANS1_VOL, PAR_TRANS2_VOL, PAR_TRANS3_VOL, PAR_TRANS4_VOL, PAR_TRANS5_VOL, PAR_TRANS6_VOL },       /* SNAP */
    { PAR_TRANS1_WAVE, PAR_TRANS2_WAVE, PAR_TRANS3_WAVE, PAR_TRANS4_WAVE, PAR_TRANS5_WAVE, PAR_TRANS6_WAVE },  /* CLICK: the transient's kind */
    { PAR_VELOA1, PAR_VELOA2, PAR_VELOA3, PAR_VELOA4, PAR_VELOA5, PAR_VELOA6 },                               /* ATTACK */
    { PAR_VOL_SLOPE1, PAR_VOL_SLOPE2, PAR_VOL_SLOPE3, PAR_VOL_SLOPE4, PAR_VOL_SLOPE5, PAR_VOL_SLOPE6 },       /* CURVE */
    { PAR_FMAMNT1, PAR_FMAMNT2, PAR_FMAMNT3, PAR_MIX1, PAR_MOD_OSC_GAIN1_CYM, PAR_MOD_OSC_GAIN1 },           /* GRIT: FM, noise, metal */
    { PAR_VOICE_DECIMATION1, PAR_VOICE_DECIMATION2, PAR_VOICE_DECIMATION3, PAR_VOICE_DECIMATION4, PAR_VOICE_DECIMATION5, PAR_VOICE_DECIMATION6 },   /* LOFI (127 - the rate) */
    { PAR_PITCH_SLOPE1, PAR_PITCH_SLOPE2, PAR_PITCH_SLOPE3, PAR_PITCH_SLOPE4, NOPAR, NOPAR },                /* BEND: the pitch envelope's slope */
    { PAR_VELOD1, PAR_VELOD2, PAR_VELOD3, PAR_VELOD4, PAR_VELOD5, PAR_VELOD6_CLOSED } };                     /* DECAY (the open hat: PAR_VELOD6_OPEN) */
static const uint8_t M_ENG[LLXR_NMODEL] = { 0, 3, 3, 5, 5, 4, 4 };   /* each model's engine (DRUM: one of 0..2) */
static int row_par(int row, int eng, int trig) { return row == LLXR_DEC && trig == 6 ? PAR_VELOD6_OPEN : ROW[row][eng]; }
int llxr_row_has(int model, int row) { return model >= 0 && model < LLXR_NMODEL && row >= 0 && row < LLXR_NROW && ROW[row][M_ENG[model]] != NOPAR; }
int llxr_row_min(int row) { (void)row; return 0; }
/* (WAVE 6 and up: cymbal.c's) */
int llxr_row_max(int row) { return row == LLXR_WAVE ? 8 : row == LLXR_TYPE ? 6 : row == LLXR_CLICK ? 13 : row == LLXR_DEC ? LLXR_DEC_MAX : 127; }
int llxr_model_of(int trig) { static const uint8_t M[LLXR_TRIGS] = { 0, 0, 0, LLXR_M_SNARE, LLXR_M_CYM, LLXR_M_HAT, LLXR_M_OHAT }; return trig >= 0 && trig < LLXR_TRIGS ? M[trig] : 0; }
int llxr_row_init(int trig, int row)
{
    llxr_ready();
    if (trig < 0 || trig >= LLXR_TRIGS || row < 0 || row >= LLXR_NROW) return 0;
    int e = trig > 5 ? 5 : trig, p = row_par(row, e, trig);
    if (p == NOPAR) return 0;
    int v = base[p];
    return row == LLXR_LOFI ? 127 - v : v;
}
int llxr_decay(int b, int dsteps, int fine)
{
    int d = dsteps < -4 ? -4 : dsteps > 3 ? 3 : dsteps, top = b > LLXR_DEC_MAX ? b : LLXR_DEC_MAX;
    int v = d < 0 ? b + b * d / 5 : b > LLXR_DEC_MAX ? b : b + (LLXR_DEC_MAX - b) * d / 4;
    if (fine) {                                   /* the time x 2^(fine / 8), back to the value on the curve */
        static const float OCT8[8] = { 1.0f, 1.0905077f, 1.1892071f, 1.2968396f, 1.4142136f, 1.5422108f, 1.6817928f, 1.8340081f };
        fine = fine < -32 ? -32 : fine > 31 ? 31 : fine;
        int sh = (fine + 64) >> 3;                /* (+8: a whole number of octaves, the rest an eighth's) */
        float m = OCT8[(fine + 64) & 7] * (float)(1u << sh) * (1.0f / 256.0f);
        float x = (float)(v < 126 ? v : 126) * (1.0f / 127.0f), t = (1.0f + 1998.0f * x) / (1.0f - x) * m;
        int w = (int)(127.0f * (t - 1.0f) / (1998.0f + t) + 0.5f);
        v = w < 0 ? 0 : w > top ? top : w;
    }
    return v;
}
static void put(uint16_t p, int v)
{
    if (p == NOPAR) return;
    v = v < 0 ? 0 : v > 127 ? 127 : v;
    if (lxr_host_getParam(p) != (uint8_t)v) lxr_host_setParam(p, (uint8_t)v);
}
/* (LoVE) an engine's smoothed values (its volume, its fader, its drive) at their targets at once: a sound's hit starts
 * as itself, not gliding from the last sound the engine played (nor from 0 on its very first hit) */
static void settle(int e)
{
    switch (e) {
    case 3: snareVoice.FaderVolumeFilter.b = 1.0; snareVoice.distortion.DriveParamFilter.b = snareVoice.distortion.shape; break;
    case 4: cymbalVoice.FaderVolumeFilter.b = 1.0; cymbalVoice.distortion.DriveParamFilter.b = cymbalVoice.distortion.shape; break;
    case 5: hatVoice.FaderVolumeFilter.b = 1.0; hatVoice.distortion.DriveParamFilter.b = hatVoice.distortion.shape; break;
    default:
        voiceArray[e].FaderVolumeFilter.b = 1.0; voiceArray[e].MixerPageFilter[0].b = voiceArray[e].vol;
        voiceArray[e].distortion.DriveParamFilter.b = voiceArray[e].distortion.shape; break;
    }
}
float llxr_click(int click, uint32_t *ph, float vol, float *env, float k, const float *x, float *out)
{
    if (click < 2) {
        float e = *env;
        for (int i = 0; i < OUTPUT_DMA_SIZE; i++) { out[i] += x[i] * e; e *= k; }
        *env = e;
        return e > 1e-4f ? vol : 0.0f;
    }
    const int8_t *d = transientData[(click < 14 ? click : 13) - 2];
    uint32_t p = *ph;
    for (int i = 0; i < OUTPUT_DMA_SIZE && p < TRANSIENT_SAMPLE_LENGTH; i++) out[i] += (float)d[p++] * vol * (1.0f / 128.0f);
    *ph = p;
    return p < TRANSIENT_SAMPLE_LENGTH ? vol : 0.0f;
}
static int8_t drum_key[3] = { -1, -1, -1 };
static SlopeEg2 *amp(int eng);
static float ringing(int i)                       /* how loud the drum engine i is now (a hit not begun: whole); a kick (keys 0, 1) four times */
{
    const SlopeEg2 *g = amp(i);
    return (g->state == EG_A ? 1.0f : (float)g->value) * voiceArray[i].vol * (drum_key[i] < 2 ? 4.0f : 1.0f);
}
int llxr_play(int model, const uint8_t *rows, int dsteps, int note, int vel, int key)
{
    llxr_ready();
    model = model < 0 || model >= LLXR_NMODEL ? 0 : model;
    int e = M_ENG[model], trig;
    if (model == LLXR_M_DRUM) {                   /* its own engine again, else a silent one, else (LoVE, Loup 2026-12-24) the one least heard, a kick last
                                                   * (the oldest: a long kick cut by the third tom of a fill) */
        int pick = -1;
        for (int i = 0; i < 3 && pick < 0; i++) if (drum_key[i] == key) pick = i;
        for (int i = 0; i < 3; i++) if (pick < 0 && !llxr_sounding(i)) pick = i;
        if (pick < 0) { pick = 0; for (int i = 1; i < 3; i++) if (ringing(i) < ringing(pick)) pick = i; }
        e = pick; drum_key[e] = (int8_t)key;
    }
    trig = model == LLXR_M_OHAT ? 6 : e;
    for (int r = 0; r < LLXR_NROW; r++) {
        int p = row_par(r, e, trig), v = rows[r];
        if (p == NOPAR) continue;
        if (r == LLXR_DEC) v = llxr_decay(v, dsteps, 0);
        else if (r == LLXR_LOFI) v = 127 - v;
        else if (r == LLXR_PITCH) v = v < 0 ? 0 : v > 127 ? 127 : v;
        else if (r == LLXR_WAVE && v > 5) v = 0;
        put((uint16_t)p, v);
    }
    if (e == 3) put(PAR_REPEAT4, model == LLXR_M_CLAP ? 3 : 0);   /* CLAP: the snare's envelope again, 3 times */
    settle(e);
    lxr_host_noteOn((uint8_t)trig, (uint8_t)(note < 0 ? 0 : note > 127 ? 127 : note), (uint8_t)(vel < 1 ? 1 : vel > 127 ? 127 : vel));
    tail[e] = TAIL_BLOCKS;
    return e;
}
void llxr_set_param(int param, int value) { if (param >= 0) lxr_host_setParam((uint16_t)param, (uint8_t)value); }
int llxr_get_param(int param) { return param >= 0 ? lxr_host_getParam((uint16_t)param) : 0; }

static SlopeEg2 *amp(int eng)
{
    switch (eng) {
    case 3: return &snareVoice.oscVolEg;
    case 4: return &cymbalVoice.oscVolEg;
    case 5: return &hatVoice.oscVolEg;
    default: return &voiceArray[eng].oscVolEg;
    }
}
void llxr_block(void)
{
    modNode_resetTargets();
    modNode_reassignVeloMod();
    lfo_dispatchNextValue(&voiceArray[0].lfo);
    lfo_dispatchNextValue(&voiceArray[1].lfo);
    lfo_dispatchNextValue(&voiceArray[2].lfo);
    lfo_dispatchNextValue(&snareVoice.lfo);
    lfo_dispatchNextValue(&cymbalVoice.lfo);
    lfo_dispatchNextValue(&hatVoice.lfo);
    SVF_recalcFreq(&voiceArray[0].filter);
    SVF_recalcFreq(&voiceArray[1].filter);
    SVF_recalcFreq(&voiceArray[2].filter);
    SVF_recalcFreq(&snareVoice.filter);
    SVF_recalcFreq(&cymbalVoice.filter);
    SVF_recalcFreq(&hatVoice.filter);
    /* (each sound engine's envelopes and modulations: in llxr_render, just before its samples, so a hit triggered
     * between blocks starts in the block that follows, and a silent engine costs nothing) */
}
int llxr_sounding(int eng) { return eng >= 0 && eng < LLXR_ENGINES && tail[eng] > 0; }
int llxr_render(int eng, float *out)
{
    int16_t buf[OUTPUT_DMA_SIZE];
    if (!llxr_sounding(eng)) { for (int i = 0; i < OUTPUT_DMA_SIZE; i++) out[i] = 0.0f; return 0; }
    switch (eng) {
    case 3: Snare_calcAsync(); break;
    case 4: Cymbal_calcAsync(); break;
    case 5: HiHat_calcAsync(); break;
    default: calcDrumVoiceAsync((uint8_t)eng); break;
    }
    switch (eng) {
    case 3: Snare_calcSyncBlock(buf, OUTPUT_DMA_SIZE); break;
    case 4: Cymbal_calcSyncBlock(buf, OUTPUT_DMA_SIZE); break;
    case 5: HiHat_calcSyncBlock(buf, OUTPUT_DMA_SIZE); break;
    default: calcDrumVoiceSyncBlock((uint8_t)eng, buf, OUTPUT_DMA_SIZE); break;
    }
    mixer_decimateBlock((uint8_t)eng, buf);
    for (int i = 0; i < OUTPUT_DMA_SIZE; i++) out[i] = (float)buf[i] * (1.0f / 32768.0f);
    const SlopeEg2 *g = amp(eng);                                     /* (the decay rests at 0 in EG_D: never STOPPED) */
    if (g->state == EG_A || g->state == EG_REPEAT || (g->state == EG_D && g->value > 0)) tail[eng] = TAIL_BLOCKS;
    else tail[eng]--;
    return tail[eng] > 0;
}
int llxr_pan(int eng)
{
    switch (eng) {
    case 3: return snareVoice.pan;
    case 4: return cymbalVoice.pan;
    case 5: return hatVoice.pan;
    default: return eng >= 0 && eng < 3 ? voiceArray[eng].pan : 64;
    }
}
int llxr_vel_vol(int eng)
{
    switch (eng) {
    case 3: return snareVoice.volumeMod;
    case 4: return cymbalVoice.volumeMod;
    case 5: return hatVoice.volumeMod;
    default: return eng >= 0 && eng < 3 ? voiceArray[eng].volumeMod : 0;
    }
}
