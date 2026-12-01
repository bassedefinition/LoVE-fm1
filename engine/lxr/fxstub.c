/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE leaves out the LXR's FX bus (its delay, reverb, distortion and compressor, and their 64 KB buffer): LoVE's own
 * effects are on every track. What the engine calls of it does nothing; a voice routed to the bus plays dry. */
#include <stdint.h>
void FxBus_init(void) {}
void FxBus_process(int16_t *fxBuffer, int16_t *outL, int16_t *outR, int16_t *outL2, int16_t *outR2, uint32_t size) {}
void FxBus_setParameter(uint8_t idx, float value) {}
void FxBus_updateParameter(void) {}
void FxBus_prepareFxChange(uint8_t type) {}
void Compressor_setRatio() {}
void Delay_setMode() {}
void Delay_tempoChanged() {}
void Reverb_setLowCut() {}
void Ringmod_setWave() {}
