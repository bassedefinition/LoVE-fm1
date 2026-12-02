#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE) engine/lxr/kits.c from engine/lxr/kits/*.snd (in their names' order): each kit's bytes after its 8-character
# name, one a parameter. 1-BUD, 2-BLOOM: Tack's demo kits (its kitgen.py, GPL-3.0); 3-BUD2, 4-BLOOM2: those two walked
# 24 steps by Tack's MUTATE (engine/lxr/tack/kit_mutate.c, seed 1), every voice kept audible.
#   tools/mklxrkits.py engine/lxr/kits engine/lxr/kits.c
import glob, os, sys
src, dst = sys.argv[1], sys.argv[2]
out = ['/* SPDX-License-Identifier: GPL-3.0-only', ' * The LXR kits LoVE carries after the init kit: written by tools/mklxrkits.py from engine/lxr/kits/*.snd. */',
       '#include <stdint.h>', '#include "love_lxr.h"', '']
fs = sorted(glob.glob(os.path.join(src, '*.snd')))
for i, f in enumerate(fs):
    v = open(f, 'rb').read()[8:]
    out.append('static const uint8_t K%d[%d] = {   /* %s */' % (i + 1, len(v), os.path.basename(f)))
    out += ['    ' + ', '.join(str(x) for x in v[j:j + 24]) + ',' for j in range(0, len(v), 24)]
    out.append('};')
out.append('const uint8_t *const llxr_kits[LLXR_NKITS - 1] = { %s };' % ', '.join('K%d' % (i + 1) for i in range(len(fs))))
out.append('const uint16_t llxr_kit_len[LLXR_NKITS - 1] = { %s };' % ', '.join('sizeof K%d' % (i + 1) for i in range(len(fs))))
open(dst, 'w').write('\n'.join(out) + '\n')
