#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# A whole-flash image for M-Flasher's "Restore a backup" (USB download mode), made from the unit's own backup:
# the unit's 1 MiB backup with LoVE's application area written in, as the installer page and m-bootloader's
# MIDI MODE would leave it: build/fw/fw.area at flash 0x4000, encrypted line by line (32 bytes) with the unit's chip
# key (key ^ (offset >> 2), offset in the area, tests/install_sim.js), then 0xFF up to 0x78000. Everything else
# (the boot area with m-bootloader, the FM6 bank and kits, the projects, the factory data) stays as backed up.
# The chip key: given, or found from the backup, the area's first record decrypting to a valid CRC16.
#   tools/mkimage.py BACKUP.bin build/fw/fw.area OUT.bin [--key 0x980F]
import sys

AREA_AT, AREA_END = 0x4000, 0x70000

def crc16(data, crc=0):
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc

def enc(b, o, n, k):                               # its own inverse (XOR with the key's LFSR)
    k &= 0xFFFF
    for i in range(n):
        b[o + i] ^= k & 255
        k = ((k << 1) ^ 0x1021) & 0xFFFF if k & 0x8000 else (k << 1) & 0xFFFF

def keys_of(backup):
    """The chip keys under which the area's first record (32 bytes at 0x4000) has a valid CRC."""
    head = backup[AREA_AT:AREA_AT + 32]
    out = []
    for k in range(0x10000):
        r = bytearray(head); enc(r, 0, 32, k)
        if r[2:32] != b'\xff' * 30 and crc16(r[2:32]) == (r[0] | r[1] << 8) and r[12] in (0x82, 0x83): out.append(k)
    return out

def build(backup, area, key):
    assert len(backup) == 0x100000, 'a whole 1 MiB backup'
    assert AREA_AT + len(area) <= AREA_END, 'the area runs into your data (0x70000)'
    img = bytearray(backup)
    a = bytearray(area)
    for q in range(0, len(a), 32): enc(a, q, min(32, len(a) - q), key ^ ((q >> 2) & 0xFFFF))
    img[AREA_AT:AREA_AT + len(a)] = a
    img[AREA_AT + len(a):AREA_END] = b'\xff' * (AREA_END - AREA_AT - len(a))
    return img

if __name__ == '__main__':
    args = sys.argv[1:]
    key = None
    if '--key' in args: i = args.index('--key'); key = int(args[i + 1], 0); del args[i:i + 2]
    bfile, afile, ofile = args
    backup, area = open(bfile, 'rb').read(), open(afile, 'rb').read()
    if key is None:
        ks = keys_of(backup)
        if len(ks) != 1: sys.exit('the chip key not found in the backup (%d candidates): give it with --key (the installer page shows it)' % len(ks))
        key = ks[0]
    img = build(backup, area, key)
    chk = bytearray(img[AREA_AT:AREA_AT + 32]); enc(chk, 0, 32, key)
    assert crc16(chk[2:32]) == (chk[0] | chk[1] << 8), 'the new area does not decrypt'
    open(ofile, 'wb').write(img)
    changed = sum(1 for i in range(0, len(img), 4096) if img[i:i + 4096] != backup[i:i + 4096])
    print('%s: key 0x%04X, area %d bytes at 0x%X, %d sectors of 4 KiB changed, nothing outside 0x%X..0x%X'
          % (ofile, key, len(area), AREA_AT, changed, AREA_AT, AREA_END))
