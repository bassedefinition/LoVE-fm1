#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE, Loup 2026-12-09) the start's logo on paper and on the web: the pixel heart of app/vis.c (HT, its tones) and
# the title of app/logo_px.h (tools/mklogo.py), drawn as the FM-1 draws them at the start, without the city.
# Out: web/love-logo.png (heart, title, the tracks' bars; transparent), web/love-heart.png (the heart alone,
# transparent), web/love-title.png (the title alone, 1 x), web/love-mark.png (the heart on N0, square: the installer's icon), docs/manual/love-logo.png.
# Written for this project.   python3 tools/mkmark.py
import os, re
from PIL import Image
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
def rd(p): return open(os.path.join(ROOT, p), encoding="utf-8").read()

def rgb(c): r, g, b = c >> 11 & 31, c >> 5 & 63, c & 31; return (r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2)
def c565(r, g, b): return (r & 0xF8) << 8 | (g & 0xFC) << 3 | b >> 3
def mix(bg, fg, a):                                    # app/gfx.c gfx_mix, to the bit
    b = (bg | bg << 16) & 0x07E0F81F; f = (fg | fg << 16) & 0x07E0F81F
    r = ((((f - b) * a) >> 5) + b) & 0x07E0F81F
    return (r | r >> 16) & 0xFFFF

ROSE, WH = c565(255, 79, 176), 0xFFFF
TRACKS = [(0x3D, 0x8C, 0xFF), (0x7E, 0x5C, 0xFF), (0xF0, 0x46, 0xF0), (0xFF, 0x9A, 0x8C)]
vis = rd("app/vis.c")
HT = re.findall(r'"([.1-5]{13})"', vis[vis.index("HT[12][14]"):])[:12]
lp = rd("app/logo_px.h")
LW, LH = int(re.search(r"LOGO_W (\d+)", lp).group(1)), int(re.search(r"LOGO_H (\d+)", lp).group(1))
PAL = [int(x, 16) for x in re.findall(r"0x([0-9A-F]{4})", re.search(r"LOGO_PAL\[16\] = \{([^}]*)\}", lp).group(1))]
RLE = [int(x) for x in re.findall(r"\d+", re.search(r"LOGO_RLE\[\d+\] = \{([^}]*)\}", lp, re.S).group(1))]

def heart(im, x0, y0, p, bg=0):
    body = mix(bg, ROSE, 32); T = [0, mix(bg, body, 11), mix(bg, body, 22), body, mix(body, WH, 10), mix(body, WH, 24)]
    for r, row in enumerate(HT):
        for k, ch in enumerate(row):
            if ch != ".":
                im.paste(rgb(T[int(ch)]) + (255,), (x0 + k * p, y0 + r * p, x0 + (k + 1) * p, y0 + (r + 1) * p))

def title(im, x0, y0, q):
    x = y = 0
    for v in RLE:
        c, n = v >> 4, (v & 15) + 1
        while n:
            m = min(LW - x, n)
            if c: im.paste(rgb(PAL[c]) + (255,), (x0 + x * q, y0 + y * q, x0 + (x + m) * q, y0 + (y + 1) * q))
            x += m; n -= m
            if x == LW: x = 0; y += 1

S = 2                                                  # the screen's 240 px, 2 x
im = Image.new("RGBA", (240 * S, 210 * S), (0, 0, 0, 0))   # as the start: heart at y 10 (8 px blocks), title at 146, bars at 194
heart(im, (120 - 52) * S, 10 * S, 8 * S)
title(im, (120 - LW) * S, (146 - LH) * S, 2 * S)
for k, c in enumerate(TRACKS): im.paste(c + (255,), ((64 + 29 * k) * S, 194 * S, (89 + 29 * k) * S, 197 * S))
im = im.crop(im.getbbox())
for p in ("web/love-logo.png", "docs/manual/love-logo.png"): im.save(os.path.join(ROOT, p), optimize=True)
t = Image.new("RGBA", (LW, LH), (0, 0, 0, 0)); title(t, 0, 0, 1); t.crop(t.getbbox()).save(os.path.join(ROOT, "web/love-title.png"), optimize=True)
h = Image.new("RGBA", (13 * 4, 12 * 4), (0, 0, 0, 0)); heart(h, 0, 0, 4); h.save(os.path.join(ROOT, "web/love-heart.png"), optimize=True)
m = Image.new("RGBA", (128, 128), (10, 10, 12, 255)); heart(m, (128 - 104) // 2, (128 - 96) // 2 + 2, 8, 0x0841)
m.save(os.path.join(ROOT, "web/love-mark.png"), optimize=True)
print("logo", im.size)
