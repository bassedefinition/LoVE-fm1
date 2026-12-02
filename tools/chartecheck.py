#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE) one charte for the FM-1 and the web editor: the colours of app/charte.h (their hex comments, checked
# against their RGB() values) must be the ones web/src/editor.css, core.js and banks.js use.
import re, sys
h = open('app/charte.h').read()
C = {}
for name, r, g, b, hx in re.findall(r'#define (LV_\w+)\s+RGB\(0x(\w\w), 0x(\w\w), 0x(\w\w)\)\s+/\* #(\w{6}) \*/', h):
    if (r + g + b).upper() != hx.upper(): sys.exit('chartecheck: %s: RGB and comment differ' % name)
    C[name] = '#' + hx.upper()
need = {'--bg': 'LV_N0', '--panel': 'LV_N1', '--panel3': 'LV_N2', '--dim2': 'LV_N3', '--ok': 'LV_N4', '--ink': 'LV_WHITE',
        '--acc': 'LV_ROSE', '--bad': 'LV_REC', '--t1': 'LV_SAMPLE', '--t2': 'LV_PAD', '--t3': 'LV_BASS', '--t4': 'LV_DRUMS'}
css = open('web/src/editor.css').read()
bad = 0
for var, lv in need.items():
    m = re.search(re.escape(var) + r':(#\w{6})[;}]', css)
    if not m or m.group(1).upper() != C[lv]: print('chartecheck: editor.css %s is %s, the charte says %s' % (var, m and m.group(1), C[lv])); bad = 1
trk = [C[k] for k in ('LV_SAMPLE', 'LV_PAD', 'LV_BASS', 'LV_DRUMS')]
banks = open('web/src/banks.js').read()
for what in ('trk: ', 'const KNOBC = '):
    m = re.search(re.escape(what) + r"\[([^\]]*)\]", banks)
    got = [x.upper() for x in re.findall(r"'(#\w{6})'", m.group(1))] if m else None
    if got != trk: print('chartecheck: banks.js %s%s, the charte says %s' % (what, got, trk)); bad = 1
if bad: sys.exit(1)
print('chartecheck: the web editor is on the charte (%d colours)' % len(C))
