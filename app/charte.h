/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) the charte: the colours of LoVE, one source for the FM-1's screen (here) and the web editor
 * (web/src/editor.css :root, checked against this file by tools/chartecheck.py). A colour serves one track only; on
 * the screen the text is white or black, never colour on colour. The style guide: "LoVE — charte visuelle".
 *   tracks   SAMPLE #33A0FF (blue)   PAD #9152FF (violet)   BASS #F05CFF (magenta)   DRUMS #FFA24A (amber)   (Loup 2026-12-23: tuned to his MiniLab's lit pads)
 *   signals  REC #FF2A3D (records, erases)   ROSE #FF4FB0 (LoVE's mark, MAIN, what is queued or chosen)   WHITE #FFFFFF
 *   neutrals N0 #0A0A0C (ground)  N1 #1B1B20 (tiles)  N2 #34343C (lines, empty)  N3 #7A7A86 (labels)  N4 #CFCFD8 (text)
 *            N5 #FFFFFF (values) */
#pragma once
#include "gfx.h"
#define LV_SAMPLE RGB(0x33, 0xA0, 0xFF)   /* #33A0FF */
#define LV_PAD    RGB(0x91, 0x52, 0xFF)   /* #9152FF */
#define LV_BASS   RGB(0xF0, 0x5C, 0xFF)   /* #F05CFF */
#define LV_DRUMS  RGB(0xFF, 0xA2, 0x4A)   /* #FFA24A */
#define LV_REC    RGB(0xFF, 0x2A, 0x3D)   /* #FF2A3D */
#define LV_ROSE   RGB(0xFF, 0x4F, 0xB0)   /* #FF4FB0 */
#define LV_WHITE  RGB(0xFF, 0xFF, 0xFF)   /* #FFFFFF */
#define LV_N0     RGB(0x0A, 0x0A, 0x0C)   /* #0A0A0C */
#define LV_N1     RGB(0x1B, 0x1B, 0x20)   /* #1B1B20 */
#define LV_N2     RGB(0x34, 0x34, 0x3C)   /* #34343C */
#define LV_N3     RGB(0x7A, 0x7A, 0x86)   /* #7A7A86 */
#define LV_N4     RGB(0xCF, 0xCF, 0xD8)   /* #CFCFD8 */
#define LV_N5     RGB(0xFF, 0xFF, 0xFF)   /* #FFFFFF */
#define LV_TRACKS { LV_SAMPLE, LV_PAD, LV_BASS, LV_DRUMS }
