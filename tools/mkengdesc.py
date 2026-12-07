#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Writes app/engdesc.c: each engine's eight values as SLOOP 2.8.5 shows them (docs/sloop/facts.json: labels, ranges,
# choices; facts, not code), for the engines SLOOP 3 has (ENG below), the drums' own.   tools/mkengdesc.py app/engdesc.c
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
facts = json.load(open(os.path.join(HERE, '..', 'docs', 'sloop', 'facts.json'), encoding='utf-8'))
# SLOOP 3's engines (engine.h ENG_* order) -> SLOOP's engine index (None: the drums, our own)
# (LoVE: FM6, the drums and SAMPLE only; SLICE below)
ENG = [('ENG_FM6', 9), ('ENG_DRUM', None), ('ENG_SAMPLE', 4)]
FMT = {'F_INT': 'PF_NUM', 'F_PCT': 'PF_PCT', 'F_BIPCT': 'PF_BI', 'F_TIME': 'PF_TIME', 'F_LFOHZ': 'PF_HZ', 'F_CUTOFF': 'PF_CUT',
       'F_SEMI': 'PF_SEMI', 'F_ENUM': 'PF_LIST', 'F_DB': 'PF_DB'}
CUT = ('CUT', 'FREQ', 'TONE', 'BRIT')
RES = ('RES', 'Q')
lists, rows = {}, []
USR = ['U%d' % (k + 1) for k in range(24)]   # (LoVE) the sample pool's 24 slots (app/pool.h; engine/sample.h SMP_NUSR)
def lst(names):
    key = tuple(names)
    if key not in lists: lists[key] = 'L%d' % len(lists)
    return lists[key]
for ours, si in ENG:
    if si is None:
        kits = ['PULSE'] * 5 + USR   # (LoVE) the LXR kits (engine/lxr), then your slots (engine/drum.h)
        rows.append('    [%s] = { "DRUMS", { "KIT", "SOUNDS" }, { { "KIT", PF_LIST, %d, %s }, { "TUNE", PF_SEMI, 0, 0 }, { "DEC", PF_NUM, 0, 0 }, '
                    '{ "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 }, { "", PF_NUM, 0, 0 } }, -1, -1 },' % (ours, len(kits), lst(kits)))
        continue
    e = facts['engines'][si]
    ps, cut, res = [], -1, -1
    for k, d in enumerate(e['edit']):
        lab = d['label'] if d['label'] != '-' else ''
        fmt = 'PF_CENT' if d.get('unit') == 'ct' else FMT.get(d['fmt'], 'PF_NUM')
        n, ch = 0, '0'
        if (d['names'] or lab in ('SET', 'SRC')) and fmt in ('PF_LIST', 'PF_NUM'):
            fmt = 'PF_LIST'
            names = d['names'][:d['max'] - d['min'] + 1] if d['max'] is not None else d['names']
            if lab == 'PTCH': names = names[:35] + ['P%d' % (k + 1) for k in range(128)]   # (FM6: the 8 factory patches, the bank's 27; LoVE: the 96 DX7 pads, app/love_pads.c)
            if lab in ('SET', 'SRC'): names = [x for x in facts['sample_sets'] if x not in ('PIANO', 'HORNS', 'PERC')] + USR   # (the bank's sets; LoVE: tools/bankdrop.py)
            n, ch = len(names), lst(names)
        ps.append('{ "%s", %s, %d, %s }' % (lab, fmt, n, ch))
        if lab in CUT and cut < 0: cut = k
        if lab in RES and res < 0: res = k
    pages = e['pages']
    if ours == 'ENG_FM6':                            # (LoVE, Loup: HALO's essentials, not the DX7's words) its macros named for what they do
        for a, b in (('"FB"', '"GRIT"'), ('"MLVL"', '"BRIGHT"'), ('"MRAT"', '"RATIO"'), ('"MEG"', '"MOTION"'), ('"VMOD"', '"VELO"'), ('"DTUN"', '"WIDTH"'), ('"PTCH"', '"SOUND"')):
            ps = [x.replace(a, b, 1) if x.startswith('{ ' + a) else x for x in ps]
        pages = ['PAD', 'TONE']
    if ours == 'ENG_SAMPLE':                         # (LoVE, Loup: the sampler less obscure) whole words
        pages = ['SAMPLE', pages[1]]; ps[0] = ps[0].replace('"SET"', '"SAMPLE"'); ps = [x.replace('"DRV"', '"DRIVE"', 1) for x in ps]
    rows.append('    [%s] = { "%s", { "%s", "%s" }, { %s }, %d, %d },' % (ours, e['name'], pages[0], pages[1], ', '.join(ps), cut, res))
# SLICE: not in SLOOP 2.8.5's release (no facts there): ours, as engine/slice.c describes it
rows.append('    [ENG_SLICE] = { "SLICE", { "SLICES", "PLAY" }, { { "SOURCE", PF_LIST, 25, %s }, { "SLICES", PF_LIST, 5, %s }, { "START", PF_NUM, 0, 0 }, '
            '{ "PITCH", PF_SEMI, 0, 0 }, { "MODE", PF_LIST, 3, %s }, { "BACK", PF_LIST, 2, %s }, { "DECAY", PF_NUM, 0, 0 }, { "TONE", PF_NUM, 0, 0 } }, 7, -1 },'
            % (lst(['BREAK'] + USR), lst(['4', '8', '16', '32', 'AUTO']), lst(['ONE', 'GATE', 'LOOP']), lst(['OFF', 'ON'])))
# ACID (LoVE): the 303 (engine/acid.c)
rows.append('    [ENG_ACID] = { "ACID", { "303", "MORE" }, { { "CUT", PF_NUM, 0, 0 }, { "RES", PF_NUM, 0, 0 }, { "ENV", PF_NUM, 0, 0 }, '
            '{ "DEC", PF_NUM, 0, 0 }, { "ACCENT", PF_NUM, 0, 0 }, { "WAVE", PF_LIST, 4, %s }, { "DRIVE", PF_NUM, 0, 0 }, { "SLIDE", PF_NUM, 0, 0 } }, 0, 1 },'
            % lst(['SAW', 'REESE', '808', 'SQR']))
out = ['/* SPDX-License-Identifier: GPL-3.0-only', ' * The engines as the player sees them (engdesc.h), written by tools/mkengdesc.py from SLOOP 2.8.5\'s facts', ' * (docs/sloop/facts.json): its labels and choices. */', '#include "engdesc.h"', '']
for names, nm in lists.items():
    out.append('static const char *const %s[%d] = { %s };' % (nm, len(names), ', '.join('"%s"' % x for x in names)))
out.append('const edesc gb_edesc[ENG_N] = {')
out += rows
out.append('};')
open(sys.argv[1], 'w', encoding='utf-8').write('\n'.join(out) + '\n')
