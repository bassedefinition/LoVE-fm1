#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE) the sample bank without some of its sets (their zones and bytes): the seek points and the CRC as
# tools/mksamples.py writes them. LoVE drops PERC (SLOOP's General MIDI drum kit: the LXR kits replace it), PIANO and
# HORNS (the PAD's FM and the sampler stand in): 107 KB, the room for the LXR engine's tables (fw/ram.ld).
#   tools/bankdrop.py <SLOOP's bank> assets/samples.bin PERC PIANO HORNS
#   tools/bankdrop.py IN OUT SET...
import struct, sys, zlib
src, dst, drop = sys.argv[1], sys.argv[2], set(sys.argv[3:])
b = open(src, 'rb').read()
magic, ver, ns, nz, r0, doff, dlen, crc, nseek, r1 = struct.unpack_from('<IHHHHIIIII', b, 0)
assert magic == 0x42533353 and ver == 4
sets = [list(struct.unpack_from('<8sHHB3s', b, 32 + 16 * i)) for i in range(ns)]
zo = 32 + 16 * ns
zones = [list(struct.unpack_from('<IIIIIhhBBBB', b, zo + 28 * i)) for i in range(nz)]
data = b[doff:doff + dlen]
IDX = [-1, -1, -1, -1, 2, 4, 6, 8]
STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118,
        130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166,
        1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845,
        8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767]
def step(st, c):
    pr, ix = st; s = STEP[ix]; vd = s >> 3
    if c & 4: vd += s
    if c & 2: vd += s >> 1
    if c & 1: vd += s >> 2
    pr = max(-32768, min(32767, pr - vd if c & 8 else pr + vd)); return pr, max(0, min(88, ix + IDX[c & 7]))
def walk(d, off, n):
    st = (0, 0)
    for k in range(n):
        x = d[off + (k >> 1)]; yield k, st; st = step(st, x >> 4 if k & 1 else x & 15)
keep_sets, keep_zones, new, moved = [], [], bytearray(), {}
for s in sets:
    name = s[0].rstrip(b'\0').decode()
    if name in drop: continue
    z0 = len(keep_zones)
    for z in zones[s[1]:s[1] + s[2]]:
        z = list(z)
        if z[0] not in moved:
            moved[z[0]] = len(new); new += data[z[0]:z[0] + (z[1] + 1) // 2]
            if len(new) & 1: new += b'\0'
        z[0] = moved[z[0]]; keep_zones.append(z)
    s[1] = z0; keep_sets.append(s)
assert len(keep_sets) == ns - len(drop), "a set to drop is not in the bank"
seek_first, seek = [], []
for z in keep_zones:
    seek_first.append(len(seek))
    for k, st in walk(new, z[0], z[1]):
        if k % 1024 == 0: seek.append((st[0] & 0xFFFF) | st[1] << 16)
ns, nz = len(keep_sets), len(keep_zones)
head = (32 + 16 * ns + 28 * nz + 4 * nz + 4 * len(seek) + 255) & ~255
body = b''.join(struct.pack('<8sHHB3s', *s) for s in keep_sets) + b''.join(struct.pack('<IIIIIhhBBBB', *z) for z in keep_zones) + \
       b''.join(struct.pack('<I', x) for x in seek_first) + b''.join(struct.pack('<I', x) for x in seek)
hdr = struct.pack('<IHHHHIIIII', magic, ver, ns, nz, r0, head, len(new), zlib.crc32(bytes(new)) & 0xFFFFFFFF, len(seek), r1)
open(dst, 'wb').write(hdr + body + b"\xff" * (head - 32 - len(body)) + bytes(new))
print('%s: %d sets, %d zones, %d bytes' % (dst, ns, nz, len(hdr + body) + head - 32 - len(body) + len(new)))
