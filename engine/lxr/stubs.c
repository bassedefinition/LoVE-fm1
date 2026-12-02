/* SPDX-License-Identifier: GPL-3.0-only
 * What the LXR engine's MIDI parser and LFOs reach of the device it came from (its sequencer, panel, faders, FX), as
 * Tack's host/src/stubs.c stands in for them: none of it is in LoVE. The FX types do nothing (fxstub.c). */
#include <stdint.h>
volatile uint32_t systick_ticks;
uint8_t menu_activePage;                 /* 0: never the sequencer's page, so the parser never writes a pattern */
uint8_t frontParser_activeTrack;
char seq_patternSet[4];                  /* (only on the sequencer's page: never reached) */
float adc_getFaderVolume(uint8_t idx) { (void)idx; return 1.0f; }
static uint16_t bpm = 120;
uint16_t seq_getBpm(void) { return bpm; }
void llxr_tempo(int b) { bpm = (uint16_t)(b < 20 ? 20 : b > 300 ? 300 : b); }
uint8_t seq_getExtSync(void) { return 0; }
uint8_t seq_isRunning(void) { return 0; }
uint8_t seq_isTrackMuted(uint8_t t) { (void)t; return 0; }
void seq_setRunning() {}
void seq_setMute() {}
void seq_midiNoteOff() {}
void seq_sendMidiNoteOn() {}
void seq_sync() {}
void seq_setNextPattern() {}
void seq_recordAutomation() {}
void seq_addNote() {}
void sync_midiStartStop() {}
void sync_midiResetPosition() {}
void menu_switchSubPage() {}
void menu_repaint(void) {}
uint8_t menu_getViewedPattern(void) { return 0; }
uint8_t menu_getSubPage(void) { return 0; }
uint8_t menu_getActiveVoice(void) { return 0; }
void uart_sendFrontpanelByte(uint8_t b) { (void)b; }
void uart_sendMidi() {}
void usb_sendMidi() {}
