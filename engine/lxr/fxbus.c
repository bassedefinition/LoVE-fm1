/* SPDX-License-Identifier: GPL-3.0-only
 * The FX bus's settings, which the MIDI parser keeps (fxstub.c: no FX run in LoVE) */
#include "Soundengine/FxBus.h"
FxBus fxBus;
int llxr_fxbus_size(void) { return (int)sizeof fxBus; }
