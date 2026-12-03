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
void mixer_decimateBlock(const uint8_t voiceNr, int16_t* buffer);

#define TAIL_BLOCKS 8                     /* after the envelope stops: the filter's and the drive's ring (~12 ms) */
static uint8_t tail[LLXR_ENGINES];

static int ready, kit_now = -1;
static uint8_t base[END_OF_SOUND_PARAMETERS];   /* the kit's own values, as loaded (what a sound's shape is relative to) */
void llxr_init(void) { lxr_host_init(); lxr_host_initKit(base); for (int e = 0; e < LLXR_ENGINES; e++) tail[e] = 0; ready = 1; kit_now = 0; }
void llxr_select_kit(int k)
{
    if (!ready) llxr_init();
    if (k < 0 || k >= LLXR_NKITS || k == kit_now) return;
    static uint8_t v[END_OF_SOUND_PARAMETERS];
    if (k == 0) lxr_host_initKit(v);
    else {
        int n = llxr_kit_len[k - 1] < END_OF_SOUND_PARAMETERS ? llxr_kit_len[k - 1] : END_OF_SOUND_PARAMETERS;
        for (int i = 0; i < END_OF_SOUND_PARAMETERS; i++) v[i] = i < n ? llxr_kits[k - 1][i] : 0;
    }
    lxr_host_loadKit(v);
    for (int i = 0; i < END_OF_SOUND_PARAMETERS; i++) base[i] = v[i];
    kit_now = k;
}
int llxr_kit_size(void) { return LXR_HOST_NUM_PARAMS; }
void llxr_load_kit(const uint8_t *kit) { lxr_host_loadKit(kit); }
void llxr_init_kit(uint8_t *kit) { lxr_host_initKit(kit); }
/* (LoVE) one sound's shape, set on its engine just before its hit (the engine plays one hit at a time, so each of the
 * 16 sounds is its own, as an Elektron track): the decay in steps from the kit's, and TONE RESO DRIVE PUNCH added to
 * the kit's values (PUNCH: the pitch envelope's depth, the 3 drums and the snare only) */
#define NOPAR 0xFFFFu
static const uint16_t P_DEC[LLXR_TRIGS] = { PAR_VELOD1, PAR_VELOD2, PAR_VELOD3, PAR_VELOD4, PAR_VELOD5, PAR_VELOD6_CLOSED, PAR_VELOD6_OPEN };
static const uint16_t P_SHAPE[LLXR_NSHAPE][LLXR_ENGINES] = {
    { PAR_FILTER_FREQ_1, PAR_FILTER_FREQ_2, PAR_FILTER_FREQ_3, PAR_FILTER_FREQ_4, PAR_FILTER_FREQ_5, PAR_FILTER_FREQ_6 },
    { PAR_RESO_1, PAR_RESO_2, PAR_RESO_3, PAR_RESO_4, PAR_RESO_5, PAR_RESO_6 },
    { PAR_DRIVE1, PAR_DRIVE2, PAR_DRIVE3, PAR_SNARE_DISTORTION, PAR_CYMBAL_DISTORTION, PAR_HAT_DISTORTION },
    { PAR_MODAMNT1, PAR_MODAMNT2, PAR_MODAMNT3, PAR_MODAMNT4, NOPAR, NOPAR },
    /* (LoVE) SWP T: the pitch envelope's decay (the sweep's time, Rytm's), the 3 drums and the snare */
    { PAR_MOD_EG1, PAR_MOD_EG2, PAR_MOD_EG3, PAR_MOD_EG4, NOPAR, NOPAR },
    /* SNAP: the transient's level (a 909's click, an 808's snappy) */
    { PAR_TRANS1_VOL, PAR_TRANS2_VOL, PAR_TRANS3_VOL, PAR_TRANS4_VOL, PAR_TRANS5_VOL, PAR_TRANS6_VOL },
    /* ATTACK: the amp envelope's */
    { PAR_VELOA1, PAR_VELOA2, PAR_VELOA3, PAR_VELOA4, PAR_VELOA5, PAR_VELOA6 },
    /* CURVE: the amp decay's slope, linear .. exponential (Rytm's contour) */
    { PAR_VOL_SLOPE1, PAR_VOL_SLOPE2, PAR_VOL_SLOPE3, PAR_VOL_SLOPE4, PAR_VOL_SLOPE5, PAR_VOL_SLOPE6 },
    /* GRIT: the drums' FM, the snare's noise, the cymbal's and the hat's metal (their FM) */
    { PAR_FMAMNT1, PAR_FMAMNT2, PAR_FMAMNT3, PAR_MIX1, PAR_MOD_OSC_GAIN1_CYM, PAR_MOD_OSC_GAIN1 } };
static void put(uint16_t p, int v)
{
    if (p == NOPAR) return;
    v = v < 0 ? 0 : v > 127 ? 127 : v;
    if (lxr_host_getParam(p) != (uint8_t)v) lxr_host_setParam(p, (uint8_t)v);
}
void llxr_shape(int trig, int dsteps, const int8_t *off, int fine)
{
    if (!ready || trig < 0 || trig >= LLXR_TRIGS) return;
    int e = llxr_engine_of(trig);
    {   /* the decay: shorter, a fifth of the kit's value a step down; longer, a quarter of the room up to LLXR_DEC_MAX */
        int b = base[P_DEC[trig]], d = dsteps < -4 ? -4 : dsteps > 3 ? 3 : dsteps, top = b > LLXR_DEC_MAX ? b : LLXR_DEC_MAX;
        int v = d < 0 ? b + b * d / 5 : b > LLXR_DEC_MAX ? b : b + (LLXR_DEC_MAX - b) * d / 4;
        if (fine) {                                   /* (LoVE) the time x 2^(fine / 8), back to the value on the curve */
            static const float OCT8[8] = { 1.0f, 1.0905077f, 1.1892071f, 1.2968396f, 1.4142136f, 1.5422108f, 1.6817928f, 1.8340081f };
            fine = fine < -32 ? -32 : fine > 31 ? 31 : fine;
            int sh = (fine + 64) >> 3;                /* (+8: a whole number of octaves, the rest an eighth's) */
            float m = OCT8[(fine + 64) & 7] * (float)(1u << sh) * (1.0f / 256.0f);
            float x = (float)(v < 126 ? v : 126) * (1.0f / 127.0f), t = (1.0f + 1998.0f * x) / (1.0f - x) * m;
            int w = (int)(127.0f * (t - 1.0f) / (1998.0f + t) + 0.5f);
            v = w < 0 ? 0 : w > top ? top : w;
        }
        put(P_DEC[trig], v);
    }
    for (int k = 0; k < LLXR_NSHAPE; k++) if (P_SHAPE[k][e] != NOPAR) put(P_SHAPE[k][e], base[P_SHAPE[k][e]] + (off ? off[k] : 0));
}
int llxr_has_shape(int trig, int k) { return trig >= 0 && trig < LLXR_TRIGS && k >= 0 && k < LLXR_NSHAPE && P_SHAPE[k][llxr_engine_of(trig)] != NOPAR; }
void llxr_set_param(int param, int value) { if (param >= 0) lxr_host_setParam((uint16_t)param, (uint8_t)value); }
int llxr_get_param(int param) { return param >= 0 ? lxr_host_getParam((uint16_t)param) : 0; }
int llxr_engine_of(int trig) { return trig < 0 ? 0 : trig >= LLXR_ENGINES ? LLXR_ENGINES - 1 : trig; }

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
void llxr_trigger(int trig, int note, int vel)
{
    if (trig < 0 || trig >= LLXR_TRIGS) return;
    lxr_host_noteOn((uint8_t)trig, (uint8_t)(note < 0 ? 0 : note > 127 ? 127 : note), (uint8_t)(vel < 1 ? 1 : vel > 127 ? 127 : vel));
    tail[llxr_engine_of(trig)] = TAIL_BLOCKS;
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
