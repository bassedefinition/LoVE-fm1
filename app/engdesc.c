/* SPDX-License-Identifier: GPL-3.0-only
 * The engines as the player sees them (engdesc.h), written by tools/mkengdesc.py from SLOOP 2.8.5's facts
 * (docs/origin/facts.json): its labels and choices. */
#include "engdesc.h"

static const char *const L0[33] = { "PAT", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32" };
static const char *const L1[163] = { "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "B1", "B2", "B3", "B4", "B5", "B6", "B7", "B8", "B9", "B10", "B11", "B12", "B13", "B14", "B15", "B16", "B17", "B18", "B19", "B20", "B21", "B22", "B23", "B24", "B25", "B26", "B27", "P1", "P2", "P3", "P4", "P5", "P6", "P7", "P8", "P9", "P10", "P11", "P12", "P13", "P14", "P15", "P16", "P17", "P18", "P19", "P20", "P21", "P22", "P23", "P24", "P25", "P26", "P27", "P28", "P29", "P30", "P31", "P32", "P33", "P34", "P35", "P36", "P37", "P38", "P39", "P40", "P41", "P42", "P43", "P44", "P45", "P46", "P47", "P48", "P49", "P50", "P51", "P52", "P53", "P54", "P55", "P56", "P57", "P58", "P59", "P60", "P61", "P62", "P63", "P64", "P65", "P66", "P67", "P68", "P69", "P70", "P71", "P72", "P73", "P74", "P75", "P76", "P77", "P78", "P79", "P80", "P81", "P82", "P83", "P84", "P85", "P86", "P87", "P88", "P89", "P90", "P91", "P92", "P93", "P94", "P95", "P96", "P97", "P98", "P99", "P100", "P101", "P102", "P103", "P104", "P105", "P106", "P107", "P108", "P109", "P110", "P111", "P112", "P113", "P114", "P115", "P116", "P117", "P118", "P119", "P120", "P121", "P122", "P123", "P124", "P125", "P126", "P127", "P128" };
static const char *const L2[29] = { "PULSE", "PULSE", "PULSE", "PULSE", "PULSE", "U1", "U2", "U3", "U4", "U5", "U6", "U7", "U8", "U9", "U10", "U11", "U12", "U13", "U14", "U15", "U16", "U17", "U18", "U19", "U20", "U21", "U22", "U23", "U24" };
static const char *const L3[29] = { "NONE", "NONE", "NONE", "NONE", "NONE", "U1", "U2", "U3", "U4", "U5", "U6", "U7", "U8", "U9", "U10", "U11", "U12", "U13", "U14", "U15", "U16", "U17", "U18", "U19", "U20", "U21", "U22", "U23", "U24" };
static const char *const L4[2] = { "OFF", "ON" };
static const char *const L5[26] = { "NONE", "U1", "U2", "U3", "U4", "U5", "U6", "U7", "U8", "U9", "U10", "U11", "U12", "U13", "U14", "U15", "U16", "U17", "U18", "U19", "U20", "U21", "U22", "U23", "U24", "NONE" };
static const char *const L6[5] = { "4", "8", "16", "32", "AUTO" };
static const char *const L7[3] = { "ONE", "GATE", "LOOP" };
static const char *const L8[4] = { "SAW", "REESE", "808", "SQR" };
const edesc gb_edesc[ENG_N] = {
    [ENG_FM6] = { "FM6", { "PAD", "TONE" }, { { "ALG", PF_LIST, 33, L0 }, { "GRIT", PF_NUM, 0, 0 }, { "BRIGHT", PF_BI, 0, 0 }, { "RATIO", PF_NUM, 0, 0 }, { "MOTION", PF_BI, 0, 0 }, { "VELO", PF_NUM, 0, 0 }, { "WIDTH", PF_PCT, 0, 0 }, { "SOUND", PF_LIST, 163, L1 } }, -1, -1 },
    [ENG_DRUM] = { "DRUMS", { "KIT", "SOUNDS" }, { { "KIT", PF_LIST, 29, L2 }, { "TUNE", PF_SEMI, 0, 0 }, { "DEC", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 } }, -1, -1 },
    [ENG_SAMPLE] = { "SAMPLE", { "SAMPLE", "TONE" }, { { "SAMPLE", PF_LIST, 29, L3 }, { "TUNE", PF_SEMI, 0, 0 }, { "BITS", PF_NUM, 0, 0 }, { "LOOP", PF_LIST, 2, L4 }, { "CUT", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "DRIVE", PF_PCT, 0, 0 }, { "", PF_NUM, 0, 0 } }, 4, -1 },
    [ENG_SLICE] = { "SLICE", { "KIT", "PLAY" }, { { "SOURCE", PF_LIST, 26, L5 }, { "SLICES", PF_LIST, 5, L6 }, { "START", PF_NUM, 0, 0 }, { "PITCH", PF_SEMI, 0, 0 }, { "TRIG", PF_LIST, 3, L7 }, { "BACK", PF_LIST, 2, L4 }, { "DECAY", PF_NUM, 0, 0 }, { "TONE", PF_NUM, 0, 0 } }, 7, -1 },
    [ENG_ACID] = { "ACID", { "303", "MORE" }, { { "CUT", PF_NUM, 0, 0 }, { "RES", PF_NUM, 0, 0 }, { "ENV", PF_NUM, 0, 0 }, { "DEC", PF_NUM, 0, 0 }, { "ACCENT", PF_NUM, 0, 0 }, { "WAVE", PF_LIST, 4, L8 }, { "DRIVE", PF_NUM, 0, 0 }, { "SLIDE", PF_NUM, 0, 0 } }, 0, 1 },
};
