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
void llxr_init(void) { lxr_host_init(); for (int e = 0; e < LLXR_ENGINES; e++) tail[e] = 0; ready = 1; kit_now = 0; }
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
    kit_now = k;
}
int llxr_kit_size(void) { return LXR_HOST_NUM_PARAMS; }
void llxr_load_kit(const uint8_t *kit) { lxr_host_loadKit(kit); }
void llxr_init_kit(uint8_t *kit) { lxr_host_initKit(kit); }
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
