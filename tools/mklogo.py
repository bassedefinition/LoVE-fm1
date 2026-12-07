#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE, Loup 2026-12-07) the start's title "LoVE", drawn once here as pixel art (a 90s console title: slanted, a chrome
# gradient with its horizon, a bevel, a dark outline, an extrusion, the V in the charte's rose), written for this project
# from Barlow Condensed Bold (OFL). Out: app/logo_px.h, 16 colours, run-length coded, drawn 2 x 2 by app/vis.c.
#   python3 tools/mklogo.py [preview.png]
import sys
from PIL import Image, ImageDraw, ImageFont
S = 8                                     # drawn 8 x finer, then each pixel decided
W, H = 112, 56
font = ImageFont.truetype("assets/fonts/BarlowCondensed-Bold.ttf", 50 * S)
def mask_of(txt):
    m = Image.new("L", (W * S * 2, H * S * 2), 0); d = ImageDraw.Draw(m)
    d.text((8 * S, -2 * S), txt, font=font, fill=255)
    m = m.transform(m.size, Image.AFFINE, (1, 0.22, -6 * S, 0, 1, 0), Image.BILINEAR)   # slanted forward
    return m
full = mask_of("LoVE"); v_only = Image.new("L", full.size, 0)
lo = ImageDraw.Draw(Image.new("L", (1, 1))).textlength("Lo", font=font)
vm = mask_of("LoV"); vm2 = mask_of("Lo")
bb = full.getbbox()
def lowres(m):
    m = m.crop(bb); m = m.resize((m.width // S, m.height // S), Image.BOX)
    return m
F = lowres(full); V = lowres(vm); L2 = lowres(vm2)
fw, fh = F.size
OX, OY = 3, 3                              # room for the outline and the extrusion
g = [[0] * W for _ in range(H)]; isv = [[0] * W for _ in range(H)]
for y in range(fh):
    for x in range(fw):
        if F.getpixel((x, y)) > 118 and 0 <= x + OX < W and 0 <= y + OY < H:
            g[y + OY][x + OX] = 1
            isv[y + OY][x + OX] = V.getpixel((x, y)) > 118 and L2.getpixel((x, y)) <= 118
def on(x, y): return 0 <= x < W and 0 <= y < H and g[y][x]
top = min(y for y in range(H) for x in range(W) if g[y][x]); bot = max(y for y in range(H) for x in range(W) if g[y][x])
# the palette: 0 none; 1 outline; 2 extrusion; 3..8 chrome (light to dark, the horizon); 9..13 rose; 14 shine; 15 rose dark edge
PAL = [(0, 0, 0), (12, 6, 26), (92, 18, 70),
       (255, 255, 255), (214, 222, 255), (150, 170, 235), (64, 60, 130), (120, 104, 190), (226, 200, 255),
       (255, 214, 240), (255, 140, 205), (255, 79, 176), (176, 30, 120), (255, 170, 220), (255, 255, 255), (110, 10, 80)]
img = [[0] * W for _ in range(H)]
for y in range(H):
    for x in range(W):
        if g[y][x]:
            f = (y - top) / max(1, bot - top)          # 0 at the top, 1 at the bottom
            if isv[y][x]: c = 9 if f < 0.2 else 10 if f < 0.45 else 11 if f < 0.53 else 12 if f < 0.7 else 11 if f < 0.86 else 13
            else: c = 3 if f < 0.16 else 4 if f < 0.32 else 5 if f < 0.48 else 6 if f < 0.56 else 7 if f < 0.78 else 8
            if not on(x - 1, y) or not on(x, y - 1): c = 14 if not isv[y][x] else 9          # the bevel: lit top-left
            elif not on(x + 1, y) or not on(x, y + 1): c = 6 if not isv[y][x] else 15         # shade bottom-right
            img[y][x] = c
for y in range(H - 1, -1, -1):                     # the extrusion, down and right, then the outline around all
    for x in range(W - 1, -1, -1):
        if not img[y][x]:
            for k in (1, 2, 3):
                if on(x - k, y - k): img[y][x] = 2; break
ext = [[img[y][x] != 0 for x in range(W)] for y in range(H)]
for y in range(H):
    for x in range(W):
        if not ext[y][x] and any(0 <= x + dx < W and 0 <= y + dy < H and ext[y + dy][x + dx] for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
            img[y][x] = 1
# trim the empty rows/columns
xs = [x for x in range(W) if any(img[y][x] for y in range(H))]; ys = [y for y in range(H) if any(img[y][x] for x in range(W))]
x0, x1, y0, y1 = min(xs), max(xs) + 1, min(ys), max(ys) + 1
img = [row[x0:x1] for row in img[y0:y1]]; W, H = x1 - x0, y1 - y0
rle = []
flat = [c for row in img for c in row]; i = 0
while i < len(flat):
    c = flat[i]; n = 1
    while i + n < len(flat) and flat[i + n] == c and n < 16: n += 1
    rle.append(c << 4 | (n - 1)); i += n
def rgb565(r, g_, b): return (r & 0xF8) << 8 | (g_ & 0xFC) << 3 | b >> 3
with open("app/logo_px.h", "w") as o:
    o.write("/* SPDX-License-Identifier: GPL-3.0-only\n * (made by tools/mklogo.py: do not edit) the start's title, %d x %d, 16 colours, runs of 1..16: colour << 4 | run - 1 */\n" % (W, H))
    o.write("#define LOGO_W %d\n#define LOGO_H %d\n" % (W, H))
    o.write("static const uint16_t LOGO_PAL[16] = { %s };\n" % ", ".join("0x%04X" % rgb565(*p) for p in PAL))
    o.write("static const uint8_t LOGO_RLE[%d] = {\n" % len(rle))
    for k in range(0, len(rle), 24): o.write("    " + ", ".join(str(b) for b in rle[k:k + 24]) + ",\n")
    o.write("};\n")
print(f"logo {W} x {H}, {len(rle)} bytes")
if len(sys.argv) > 1:
    im = Image.new("RGB", (W, H))
    for y in range(H):
        for x in range(W): im.putpixel((x, y), PAL[img[y][x]])
    im.resize((W * 4, H * 4), Image.NEAREST).save(sys.argv[1])
