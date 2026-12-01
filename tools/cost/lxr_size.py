#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# The LXR engine built as Tack builds it for the FM-1 (its firmware/fm1/fm1.toml: o2 files, o2_cflags) with the
# pi32v2 clang, and what each file takes: code and constants (flash), data and bss (RAM).
#   lxr_size.py TACK_DIR LLVM_BIN
import os, subprocess, sys, tomllib
tack, tc = sys.argv[1], sys.argv[2]
cfg = tomllib.load(open(os.path.join(tack, "firmware/fm1/fm1.toml"), "rb"))
os.makedirs("lxr_o", exist_ok=True)
size = next(os.path.join(tc, s) for s in ("llvm-size", "size") if os.path.exists(os.path.join(tc, s)))
rows, tot = [], [0, 0, 0]
for f in cfg["o2"]:
    src = os.path.normpath(os.path.join("firmware/fm1", f))
    o = os.path.abspath(os.path.join("lxr_o", os.path.basename(src) + ".o"))
    r = subprocess.run([os.path.join(tc, "clang"), "-mcpu=ac791n", "-O2", "-ffreestanding", "-fno-builtin",
                        "-ffunction-sections", "-fdata-sections", *cfg["o2_cflags"], "-c", src, "-o", o],
                       cwd=tack, capture_output=True, text=True)
    if r.returncode:
        rows.append(f"| {src} | build failed: {r.stderr.strip().splitlines()[-1] if r.stderr.strip() else '?'} | | |")
        continue
    out = subprocess.run([size, "-A", o], capture_output=True, text=True).stdout
    t = d = b = 0
    for line in out.splitlines():
        p = line.split()
        if len(p) < 2 or not p[1].isdigit(): continue
        n, v = p[0], int(p[1])
        if n.startswith((".text", ".rodata")): t += v
        elif n.startswith((".data", ".sdata")): d += v
        elif n.startswith((".bss", ".sbss")) or n == "COMMON": b += v
    tot[0] += t; tot[1] += d; tot[2] += b
    rows.append(f"| {src} | {t} | {d} | {b} |")
print("| File | Code + constants | Data | Bss |\n|---|---|---|---|")
print("\n".join(rows))
print(f"| **Total** | **{tot[0]}** | **{tot[1]}** | **{tot[2]}** |")
