#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE 5.36) The factory sample bank of DUST, all synthesised here (no recording): five instruments for SAMPLE (one
# sound played on every key, at its pitch) and KIT for SLICE (16 drum hits on the sixteenths of one bar at 120 BPM: cut
# in 16, each key its own drum). Replaces SLOOP's recorded sets. Same bank format as before (engine/sample.h, v4: IMA
# ADPCM, a seek point every 1024 samples); same set numbers (0..4 SAMPLE's, then KIT as SLICE's BREAK, kind 4).
#   tools/mklovebank.py assets/samples.bin [wav dir]
import math, os, struct, sys, wave, zlib
import numpy as np

OUT = sys.argv[1]
WAVS = sys.argv[2] if len(sys.argv) > 2 else None
rng = np.random.default_rng(1936)
FS = 16000

def env_exp(n, t60, fs=FS): return np.exp(-6.9 * np.arange(n) / (t60 * fs))
def fade(x, ms, fs=FS):
    k = int(ms * fs / 1000); x = x.copy()
    if k: x[-k:] *= np.linspace(1, 0, k)
    return x
def norm(x, pk=0.89): return x * (pk / (np.max(np.abs(x)) + 1e-12))
def additive(f0, n, fs, amp, phase0=0.0):   # band-limited: harmonics below 0.45 fs, amp(h) their levels
    t = np.arange(n) / fs; y = np.zeros(n); h = 1
    while h * f0 < 0.45 * fs:
        a = amp(h)
        if a: y += a * np.sin(2 * np.pi * h * f0 * t + phase0 * h)
        h += 1
    return y
def lp1(x, fc, fs=FS):                      # one-pole low-pass
    a = math.exp(-2 * math.pi * fc / fs); y = np.zeros_like(x); s = 0.0
    for i, v in enumerate(x): s = (1 - a) * v + a * s; y[i] = s
    return y
def hp1(x, fc, fs=FS): return x - lp1(x, fc, fs)
def bp(x, fc, q, fs=FS):                    # a two-pole band-pass (RBJ)
    w = 2 * math.pi * fc / fs; al = math.sin(w) / (2 * q)
    b0, b2, a0, a1, a2 = al, -al, 1 + al, -2 * math.cos(w), 1 - al
    y = np.zeros_like(x); x1 = x2 = y1 = y2 = 0.0
    for i, v in enumerate(x):
        o = (b0 * v + b2 * x2 - a1 * y1 - a2 * y2) / a0; x2, x1 = x1, v; y2, y1 = y1, o; y[i] = o
    return y
def hz(note): return 440.0 * 2 ** ((note - 69) / 12)

# ---- SAMPLE's five instruments: (name, kind (1 one-shot, 2 held: looped), rate, root, samples, loop start)
def sub():                                   # SUB: a round bass, a sine and its octave under a short saw pluck
    fs, n = 11025, 11025; f = hz(36); t = np.arange(n) / fs
    body = np.sin(2 * np.pi * f * t) + 0.35 * np.sin(2 * np.pi * 2 * f * t)
    pluck = additive(f, n, fs, lambda h: 1.0 / h) * env_exp(n, 0.25, fs)
    x = (body * env_exp(n, 1.6, fs) + 0.5 * pluck)
    x[:40] *= np.linspace(0, 1, 40)
    return fade(np.tanh(1.3 * x), 60, fs), fs, 36, None
def keys():                                  # KEYS: an FM electric piano, its tine fading first
    n = int(1.25 * FS); f = hz(60); t = np.arange(n) / FS
    idx = 1.8 * env_exp(n, 0.9) + 0.25
    x = np.sin(2 * np.pi * f * t + idx * np.sin(2 * np.pi * f * t)) * env_exp(n, 2.2)
    x += 0.22 * np.sin(2 * np.pi * 14 * f * t) * env_exp(n, 0.08)
    x[:24] *= np.linspace(0, 1, 24)
    return fade(x, 80), FS, 60, None
def chord():                                 # CHORD: a minor 9 stab (C Eb G Bb D), saws through a closing low-pass
    n = int(0.95 * FS); x = np.zeros(n)
    for k, st in enumerate((0, 3, 7, 10, 14)):
        x += additive(hz(60 + st) * (1 + 0.002 * (k - 2)), n, FS, lambda h: 1.0 / h ** 1.2, phase0=k)
    cut = 600 + 4200 * env_exp(n, 0.35)
    y = np.zeros(n); s = 0.0
    for i in range(n): a = math.exp(-2 * math.pi * cut[i] / FS); s = (1 - a) * x[i] + a * s; y[i] = s
    y = y * env_exp(n, 0.9); y[:20] *= np.linspace(0, 1, 20)
    return fade(y, 60), FS, 60, None
def pad():                                   # PAD: three detuned saws and an octave, a perfect 1 s loop (whole hertz)
    n = FS; x = np.zeros(n)
    for f, g, ph in ((130, 1.0, 0.0), (131, 1.0, 1.7), (132, 0.9, 3.1), (262, 0.35, 0.6)):
        x += g * additive(f, n, FS, lambda h: 1.0 / h ** 1.35, phase0=ph)
    return x, FS, 48, 0
def vox():                                   # VOX: a sung "aah" (formants 730 1090 2440 Hz), a perfect 0.5 s loop
    n = FS // 2; x = np.zeros(n)
    F = ((730, 90, 1.0), (1090, 110, 0.5), (2440, 160, 0.25), (3400, 250, 0.08))
    def form(fq): return sum(g / (1 + ((fq - c) / bw) ** 2) for c, bw, g in F) + 0.02
    for f, g in ((262, 1.0), (264, 0.6)):
        x += g * additive(f, n, FS, lambda h, f=f: form(h * f) / h ** 0.3, phase0=0.4)
    return x, FS, 60, 0
SETS = [("SUB", 1, sub), ("KEYS", 1, keys), ("CHORD", 1, chord), ("PAD", 2, pad), ("VOX", 2, vox)]

# ---- KIT: 16 drums, one a sixteenth (125 ms at 120 BPM), in the order of the keys
STEP_N = FS * 60 // 120 // 4                 # 2000 samples
def noise(n): return rng.uniform(-1, 1, n)
def tone(f0, f1, n, tau):                    # a sine falling from f0 to f1
    f = f1 + (f0 - f1) * np.exp(-np.arange(n) / (tau * FS)); return np.sin(2 * np.pi * np.cumsum(f) / FS)
N = STEP_N
def kick():  return tone(160, 48, N, 0.03) * env_exp(N, 0.35) + 0.3 * noise(N) * env_exp(N, 0.004)
def snare(): return 0.55 * tone(220, 180, N, 0.02) * env_exp(N, 0.12) + bp(noise(N), 3000, 0.7) * env_exp(N, 0.2)
def chat():  return hp1(hp1(noise(N), 6000), 6000) * env_exp(N, 0.05)
def clap():
    e = np.zeros(N)
    for k in (0, 160, 320): e[k:] += np.exp(-np.arange(N - k) / (0.008 * FS))
    e[480:] += 1.2 * np.exp(-np.arange(N - 480) / (0.06 * FS)); return bp(noise(N), 1400, 0.9) * e
def ohat():  return hp1(hp1(noise(N), 5500), 5500) * env_exp(N, 0.4)
def toml():  return tone(130, 85, N, 0.05) * env_exp(N, 0.5)
def tomh():  return tone(230, 165, N, 0.05) * env_exp(N, 0.45)
def rim():   return bp(noise(N), 1700, 4) * env_exp(N, 0.02) * 2 + 0.6 * np.sin(2 * np.pi * 1700 * np.arange(N) / FS) * env_exp(N, 0.03)
def cowb():
    t = np.arange(N) / FS; x = np.sign(np.sin(2 * np.pi * 540 * t)) + np.sign(np.sin(2 * np.pi * 800 * t))
    return bp(x, 800, 2) * env_exp(N, 0.25)
def shaker():
    e = np.minimum(np.arange(N) / (0.02 * FS), 1) * env_exp(N, 0.09); return hp1(noise(N), 4500) * e
def boom():  return np.tanh(2.0 * tone(110, 50, N, 0.04)) * env_exp(N, 1.5)
def snare2(): return 0.3 * tone(330, 250, N, 0.01) * env_exp(N, 0.08) + hp1(noise(N), 1500) * env_exp(N, 0.3)
def zap():   return tone(2400, 90, N, 0.012) * env_exp(N, 0.25)
def conga(): return tone(380, 300, N, 0.01) * env_exp(N, 0.3)
def crash(): return hp1(bp(noise(N), 7000, 0.5) + 0.5 * noise(N), 3000) * env_exp(N, 1.2)
def blip():  return np.sign(np.sin(2 * np.pi * 1046.5 * np.arange(N) / FS)) * env_exp(N, 0.08) * 0.6
DRUMS = [kick, snare, chat, clap, ohat, toml, tomh, rim, cowb, shaker, boom, snare2, zap, conga, crash, blip]
LEVEL = [1.0, 0.9, 0.55, 0.85, 0.55, 0.85, 0.85, 0.6, 0.6, 0.5, 1.0, 0.8, 0.7, 0.75, 0.55, 0.5]
def kit():
    bar = np.zeros(16 * N)
    for k, (d, g) in enumerate(zip(DRUMS, LEVEL)):
        x = norm(d(), 1.0) * g; x[:8] *= np.linspace(0, 1, 8); x = fade(x, 6)   # (each ends inside its sixteenth)
        bar[k * N:(k + 1) * N] = x
    bar = norm(np.tanh(1.2 * bar) / np.tanh(1.2), 0.89)
    return bar + 0.002 * lp1(noise(len(bar)), 5000)   # (a room under it, -54 dB: no slice is digital silence, AUTO and ONE keep their lengths)

# ---- the bank (engine/sample.h)
STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130,
        143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282,
        1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493,
        10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767]
IDX = [-1, -1, -1, -1, 2, 4, 6, 8]
def ima(x, ls):
    s = np.clip(np.round(x * 32767.0), -32768, 32767).astype(int)
    pred, idx, nib, st, seek = 0, 0, [], (0, 0), []
    for n, v in enumerate(s):
        if n == ls: st = (pred, idx)
        if n % 1024 == 0: seek.append((pred & 0xFFFF) | idx << 16)
        step = STEP[idx]; d = v - pred; code = 0
        if d < 0: code = 8; d = -d
        vd = step >> 3
        if d >= step: code |= 4; d -= step; vd += step
        if d >= step >> 1: code |= 2; d -= step >> 1; vd += step >> 1
        if d >= step >> 2: code |= 1; vd += step >> 2
        pred = max(-32768, min(32767, pred - vd if code & 8 else pred + vd))
        idx = max(0, min(88, idx + IDX[code & 7])); nib.append(code)
    if len(nib) & 1: nib.append(0)
    return bytes(nib[i] | nib[i + 1] << 4 for i in range(0, len(nib), 2)), st, seek

sets, zones, blob, seek_first, seek = [], [], bytearray(), [], []
def add(name, kind, x, fs, root, ls):
    n = len(x); data, st, sk = ima(x, ls if ls is not None else n - 1)
    off = len(blob); blob.extend(data)
    if len(blob) & 1: blob.append(0)
    sets.append((name, len(zones), 1, kind))
    lo, le = (ls, n - 1) if ls is not None else (n - 1, n - 1)
    zones.append(struct.pack('<IIIIIhhBBBB', off, n, lo, le, int(round(fs / 44100 * 65536)), root * 16, st[0], st[1], 0, 127,
                             1 if ls is not None else 0))
    seek_first.append(len(seek)); seek.extend(sk)
    if WAVS:
        w = wave.open(os.path.join(WAVS, name + '.wav'), 'wb'); w.setnchannels(1); w.setsampwidth(2); w.setframerate(fs)
        w.writeframes((np.clip(x, -1, 1) * 32767).astype('<i2').tobytes()); w.close()
for name, kind, f in SETS:
    x, fs, root, ls = f(); add(name, kind, norm(x), fs, root, ls)
add("BREAK", 4, kit(), FS, 60, None)          # (SLICE's source 0, shown as KIT; the engine finds it by its kind)
nz = len(zones)
head = 32 + 16 * len(sets) + 28 * nz + 4 * nz + 4 * len(seek)
head = (head + 255) & ~255
body = (b''.join(struct.pack('<8sHHB3x', n.encode()[:8], z, c, k) for n, z, c, k in sets) + b''.join(zones) +
        b''.join(struct.pack('<I', v) for v in seek_first) + b''.join(struct.pack('<I', v) for v in seek))
crc = zlib.crc32(bytes(blob)) & 0xFFFFFFFF
img = struct.pack('<IHHHHIIIII', 0x42533353, 4, len(sets), nz, 0, head, len(blob), crc, len(seek), 0) + body
img += b'\xFF' * (head - len(img)) + bytes(blob)
open(OUT, 'wb').write(img)
print('bank: %d sets, %d zones, %d bytes of ADPCM, %d bytes in all' % (len(sets), nz, len(blob), len(img)), file=sys.stderr)
