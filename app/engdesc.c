/* SPDX-License-Identifier: GPL-3.0-only
 * The engines as the player sees them (engdesc.h), written by tools/mkengdesc.py from SLOOP 2.8.5's facts
 * (docs/sloop/facts.json): its labels and choices. */
#include "engdesc.h"

static const char *const L0[33] = { "PAT", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32" };
static const char *const L1[35] = { "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "B1", "B2", "B3", "B4", "B5", "B6", "B7", "B8", "B9", "B10", "B11", "B12", "B13", "B14", "B15", "B16", "B17", "B18", "B19", "B20", "B21", "B22", "B23", "B24", "B25", "B26", "B27" };
static const char *const L2[46] = { "ACOUSTIC", "DEEP", "TIGHT", "BRIGHT", "DUST", "808", "909", "606", "80S", "VINTAGE", "TRAP", "DRILL", "BOOMBAP", "LO-FI", "PHONK", "HOUSE", "D.HOUSE", "TECHNO", "MINIMAL", "ELECTRO", "DISCO", "GARAGE", "JUNGLE", "DUBSTEP", "DEMBOW", "AMAPIANO", "AFRO", "LATIN", "TRIBAL", "SYNTHWV", "CHIP", "ARCADE", "GLITCH", "INDUSTR", "HYPER", "AMBIENT", "JAZZ", "USR1", "USR2", "USR3", "USR4", "USR3+4", "SYN1", "SYN2", "SYN3", "SYN4" };
static const char *const L3[12] = { "PIANO", "BASS", "VIBES", "HORNS", "STRGS", "FLUTE", "SCRCH", "PERC", "USR1", "USR2", "USR3", "USR4" };
static const char *const L4[2] = { "OFF", "ON" };
static const char *const L5[5] = { "BREAK", "USR1", "USR2", "USR3", "USR4" };
static const char *const L6[5] = { "4", "8", "16", "32", "AUTO" };
static const char *const L7[3] = { "ONE", "GATE", "LOOP" };
static const char *const L8[2] = { "SAW", "SQR" };
const edesc gb_edesc[ENG_N] = {
    [ENG_FM6] = { "FM6", { "OPS", "PATCH" }, { { "ALG", PF_LIST, 33, L0 }, { "FB", PF_NUM, 0, 0 }, { "MLVL", PF_BI, 0, 0 }, { "MRAT", PF_NUM, 0, 0 }, { "MEG", PF_BI, 0, 0 }, { "VMOD", PF_NUM, 0, 0 }, { "DTUN", PF_PCT, 0, 0 }, { "PTCH", PF_LIST, 35, L1 } }, -1, -1 },
    [ENG_DRUM] = { "DRUMS", { "KIT", "SOUNDS" }, { { "KIT", PF_LIST, 46, L2 }, { "TUNE", PF_SEMI, 0, 0 }, { "DEC", PF_NUM, 0, 0 }, { "DRIVE", PF_PCT, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 } }, -1, -1 },
    [ENG_SAMPLE] = { "SAMPLE", { "SET", "TONE" }, { { "SET", PF_LIST, 12, L3 }, { "TUNE", PF_SEMI, 0, 0 }, { "BITS", PF_NUM, 0, 0 }, { "LOOP", PF_LIST, 2, L4 }, { "CUT", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "DRV", PF_PCT, 0, 0 }, { "", PF_NUM, 0, 0 } }, 4, -1 },
    [ENG_SLICE] = { "SLICE", { "CUT", "PLAY" }, { { "SRC", PF_LIST, 5, L5 }, { "DIV", PF_LIST, 5, L6 }, { "STRT", PF_NUM, 0, 0 }, { "PTCH", PF_SEMI, 0, 0 }, { "MODE", PF_LIST, 3, L7 }, { "REV", PF_LIST, 2, L4 }, { "DCAY", PF_NUM, 0, 0 }, { "TONE", PF_NUM, 0, 0 } }, 7, -1 },
    [ENG_ACID] = { "ACID", { "303", "MORE" }, { { "CUT", PF_NUM, 0, 0 }, { "RES", PF_NUM, 0, 0 }, { "ENV", PF_NUM, 0, 0 }, { "DEC", PF_NUM, 0, 0 }, { "ACC", PF_NUM, 0, 0 }, { "WAVE", PF_LIST, 2, L8 }, { "DRIV", PF_NUM, 0, 0 }, { "SLID", PF_NUM, 0, 0 } }, 0, 1 },
};
