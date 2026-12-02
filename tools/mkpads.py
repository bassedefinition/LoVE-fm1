#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Writes app/love_pads.c from the four DX7 banks (3 of pads, 1 of keys) in data/pads-dx7/ (32-voice VMEM .syx, 4104 bytes each).
128 packed voices of 128 bytes (the classic VMEM, as fm6_user_set takes): 16 KB of flash. Provenance: docs/PADS-DX7.md."""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANKS = ['LoVE-PADS-1-HISTORIQUES', 'LoVE-PADS-2-LIBRES', 'LoVE-PADS-3-HOMMAGES', 'LoVE-PADS-4-KEYS']

def voices(path):
    b = open(path, 'rb').read()
    assert len(b) == 4104 and b[:6] == bytes([0xF0, 0x43, 0, 9, 0x20, 0]) and b[-1] == 0xF7, path
    d = b[6:4102]
    assert b[4102] == (-sum(d)) & 0x7F, 'checksum ' + path
    return [d[k * 128:(k + 1) * 128] for k in range(32)]

def main():
    out = ['/* SPDX-License-Identifier: GPL-3.0-only',
           ' * LoVE\'s DX7 pads: 4 banks x 32 packed voices (VMEM, 128 bytes), written by tools/mkpads.py from',
           ' * data/pads-dx7/ (the .syx). Provenance and licences of each voice: docs/PADS-DX7.md. */',
           '#include "love_pads.h"', '',
           'const char *const love_pads_bank_name[LOVE_PADS_NBANK] = { "HISTO", "LIBRES", "HOMMAGES", "KEYS" };', '',
           'const uint8_t love_pads[LOVE_PADS_NBANK * 32][128] = {']
    for bi, bn in enumerate(BANKS):
        for k, v in enumerate(voices(os.path.join(ROOT, 'data', 'pads-dx7', bn + '.syx'))):
            nm = v[118:128].decode('ascii', 'replace').rstrip()
            out.append('    /* %d.%02d %-10s */ { %s },' % (bi + 1, k + 1, nm.replace('*/', '* /').replace(chr(92), '/'), ', '.join(str(x) for x in v)))
    out.append('};')
    trims = [0] * (32 * len(BANKS))
    tp = os.path.join(ROOT, 'data', 'pads-dx7', 'trims.txt')
    if os.path.exists(tp):
        for line in open(tp):
            if line.strip():
                k, t = line.split(); trims[int(k) - 1] = int(t)
    out += ['', '/* each pad\'s trim (1/2 dB, the track\'s TRIM): all as loud as FM6\'s SOFT PAD (tests/pad_levels.c) */',
            'const int8_t love_pads_trim[LOVE_PADS_NBANK * 32] = {']
    out += ['    ' + ', '.join(str(t) for t in trims[i:i + 16]) + ',' for i in range(0, len(trims), 16)]
    out.append('};')
    open(os.path.join(ROOT, 'app', 'love_pads.c'), 'w').write('\n'.join(out) + '\n')

if __name__ == '__main__':
    main()
