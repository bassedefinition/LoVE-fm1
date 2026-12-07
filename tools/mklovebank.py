#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# (LoVE 5.36) The factory sample bank of DUST, all synthesised here (no recording): five instruments for SAMPLE (one
# sound played on every key, at its pitch) and KIT (5.37: 16 sounds, a voice, a meow, a shot, drums..., each in its 0.45 s
# place: cut in 16, each key its own sound). Replaces SLOOP's recorded sets. Same bank format as before (engine/sample.h, v4: IMA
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
    n = int(1.0 * FS); f = hz(60); t = np.arange(n) / FS
    idx = 1.8 * env_exp(n, 0.9) + 0.25
    x = np.sin(2 * np.pi * f * t + idx * np.sin(2 * np.pi * f * t)) * env_exp(n, 2.2)
    x += 0.22 * np.sin(2 * np.pi * 14 * f * t) * env_exp(n, 0.08)
    x[:24] *= np.linspace(0, 1, 24)
    return fade(x, 80), FS, 60, None
def chord():                                 # CHORD: a minor 9 stab (C Eb G Bb D), saws through a closing low-pass
    n = int(0.8 * FS); x = np.zeros(n)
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

# ---- KIT (5.37, Loup: "like Ableton's Drum Rack"): 16 sounds, each in its own 0.45 s place, one after the other: SLICE
# cut in 16 plays one sound a white key, whole (TRIG ONE). Voices are formant synthesis (no recording, no voice of anyone)
KFS, D = 11025, 0.45                         # (5.39: each sound its own length D)
NK = int(D * KFS)
KIT_NAMES = ["OPERA", "MEOW", "GUN", "HEY", "KICK", "SNARE", "CLAP", "HAT", "LASER", "RISE", "WOOF", "CHOIR", "DROP", "BOOM", "SCRTCH", "HORN"]
def noise(n): return rng.uniform(-1, 1, n)
def tk(): return np.arange(NK) / KFS
def ek(t60): return env_exp(NK, t60, KFS)
def ksweep(f0, f1, tau):                     # a sine falling from f0 to f1
    f = f1 + (f0 - f1) * np.exp(-np.arange(NK) / (tau * KFS)); return np.sin(2 * np.pi * np.cumsum(f) / KFS)
def reson(x, fc, bw):                        # a two-pole resonator, its centre moving (fc: an array)
    y = np.zeros_like(x); y1 = y2 = 0.0
    for i, v in enumerate(x):
        r = math.exp(-math.pi * bw / KFS); c = 2 * r * math.cos(2 * math.pi * fc[i] / KFS)
        o = (1 - r) * v + c * y1 - r * r * y2; y2, y1 = y1, o; y[i] = o
    return y
def glottal(f0):                             # a voice's buzz: a band-limited saw at f0 (an array), its top softened
    ph = np.cumsum(f0) / KFS; x = np.zeros(NK)
    for h in range(1, 24):
        m = h * f0 < 0.45 * KFS; x += m * np.sin(2 * np.pi * h * ph) / h ** 1.1
    return x
def voice(f0, forms, amp):                   # forms: [(f, bw, gain)] each f an array or a number
    src = glottal(f0); y = np.zeros(NK)
    for f, bw, g in forms: y += g * reson(src, np.broadcast_to(np.asarray(f, float), (NK,)).copy(), bw)
    return y * amp
def glide(*pts):                             # (time, value) points to an array
    ts, vs = zip(*pts); return np.interp(tk(), ts, vs)
def att(ms, t60): e = ek(t60); k = int(ms * KFS / 1000); e[:k] *= np.linspace(0, 1, k); return e
def opera():
    t = tk(); f0 = 440 * (1 + 0.035 * np.sin(2 * np.pi * 5.6 * t)) * glide((0, 0.97), (0.06, 1), (1, 1))
    return voice(f0, [(800, 80, 1), (1150, 90, 0.6), (2900, 140, 0.35), (3900, 200, 0.12)], np.minimum(t / 0.03, 1) * np.minimum((D - t) / 0.08, 1))
def meow():
    t = tk(); f0 = glide((0, 520), (0.12, 720), (0.38, 430))
    f1 = glide((0, 320), (0.14, 780), (0.38, 380)); f2 = glide((0, 2200), (0.14, 1250), (0.38, 850))
    a = np.minimum(t / 0.02, 1) * np.clip((0.42 - t) / 0.1, 0, 1)
    return voice(f0, [(f1, 90, 1), (f2, 120, 0.6), (3200, 200, 0.2)], a)
def gun():
    crack = noise(NK) * ek(0.012); body = lp1(noise(NK), 1800, KFS) * ek(0.35); thump = ksweep(140, 45, 0.02) * ek(0.25)
    return np.tanh(2.5 * (crack + 0.9 * body + 0.8 * thump))
def hey():
    t = tk(); f0 = glide((0, 230), (0.1, 250), (0.33, 170))
    v = voice(f0, [(glide((0, 550), (0.3, 330)), 80, 1), (glide((0, 1900), (0.3, 2300)), 110, 0.7), (2800, 160, 0.3)],
              np.clip((t - 0.035) / 0.02, 0, 1) * np.clip((0.36 - t) / 0.08, 0, 1))
    h = bp(noise(NK), 1800, 1.2, KFS) * np.clip(1 - t / 0.05, 0, 1) * 0.6
    return v + h
def kick():  return ksweep(160, 48, 0.03) * ek(0.4) + 0.3 * noise(NK) * ek(0.004)
def snare(): return 0.55 * ksweep(220, 180, 0.02) * ek(0.12) + bp(noise(NK), 3000, 0.7, KFS) * ek(0.22)
def clap():
    e = np.zeros(NK)
    for k in (0, 110, 220): e[k:] += np.exp(-np.arange(NK - k) / (0.008 * KFS))
    e[330:] += 1.2 * np.exp(-np.arange(NK - 330) / (0.07 * KFS)); return bp(noise(NK), 1400, 0.9, KFS) * e
def hat():   return hp1(hp1(noise(NK), 4500, KFS), 4500, KFS) * ek(0.08)
def laser():
    f = 200 + 2800 * np.exp(-np.arange(NK) / (0.05 * KFS)); return np.sign(np.sin(2 * np.pi * np.cumsum(f) / KFS)) * ek(0.35) * 0.6
def glass():
    t = tk(); return sum(g * np.sin(2 * np.pi * 1250 * r * t) * ek(d) for r, g, d in ((1, 1, 0.9), (2.76, 0.5, 0.5), (5.4, 0.3, 0.25), (8.9, 0.15, 0.12)))
def woof():
    t = tk(); f0 = glide((0, 170), (0.18, 120))
    v = voice(f0, [(glide((0, 400), (0.12, 650)), 120, 1), (glide((0, 800), (0.12, 1100)), 150, 0.5)], np.clip(t / 0.01, 0, 1) * np.clip((0.2 - t) / 0.12, 0, 1))
    return np.tanh(1.5 * v + 0.15 * lp1(noise(NK), 1500, KFS) * np.clip((0.2 - t) / 0.2, 0, 1))
def choir():
    t = tk(); y = np.zeros(NK)
    for f, ph in ((220, 0), (277.2, 1), (329.6, 2)):
        f0 = f * (1 + 0.006 * np.sin(2 * np.pi * 5 * t + ph))
        y += voice(f0, [(350, 70, 1), (800, 90, 0.35), (2600, 150, 0.08)], 1.0)
    return y * np.minimum(t / 0.06, 1) * np.clip((D - t) / 0.1, 0, 1)
def siren():
    t = tk(); f = 850 + 300 * np.sin(2 * np.pi * 7 * t); return np.sin(2 * np.pi * np.cumsum(f) / KFS) * np.minimum(t / 0.005, 1) * np.clip((D - t) / 0.05, 0, 1)
def boom():  return np.tanh(2.0 * ksweep(120, 48, 0.04)) * ek(1.5)
def scratch():
    t = tk(); pos = np.abs(((t * 9) % 2) - 1)   # back and forth
    return reson(noise(NK), 400 + 2600 * pos, 300) * 0.12 * ek(0.6)
def horn():
    t = tk(); f0 = 440 * glide((0, 0.94), (0.05, 1), (1, 1)); y = np.zeros(NK)
    ph = np.cumsum(f0) / KFS
    for d in (1, 1.007, 0.993):
        for h in range(1, 12): y += np.sin(2 * np.pi * h * d * ph) / h
    return bp(y, 1500, 0.6, KFS) * np.minimum(t / 0.01, 1) * np.clip((D - t) / 0.06, 0, 1)
def rise():                                  # a riser: noise and a saw climbing, swelling to the end
    t = tk(); f = 150 * 2 ** (4 * t / D); ph = np.cumsum(f) / KFS
    saw = sum(np.sin(2 * np.pi * h * ph) / h * (h * f < 0.45 * KFS) for h in range(1, 16))
    nz = reson(noise(NK), 300 + 4000 * (t / D) ** 2, 600) * 0.15
    return (0.6 * saw + nz) * (0.15 + 0.85 * (t / D) ** 1.5) * np.clip((D - t) / 0.01, 0, 1)
def drop():                                  # a downlifter: the riser backwards in pitch, fading
    t = tk(); f = 2400 * 2 ** (-4.5 * t / D); ph = np.cumsum(f) / KFS
    saw = sum(np.sin(2 * np.pi * h * ph) / h * (h * f < 0.45 * KFS) for h in range(1, 12))
    nz = reson(noise(NK), 4500 - 4100 * (t / D) ** 0.5, 600) * 0.15
    return (0.6 * saw + nz) * ek(0.6) * np.clip((D - t) / 0.02, 0, 1)
SOUNDS = [opera, meow, gun, hey, kick, snare, clap, hat, laser, rise, woof, choir, drop, boom, scratch, horn]
LEVEL = [0.8, 0.8, 1.0, 0.8, 1.0, 0.9, 0.85, 0.55, 0.6, 0.6, 0.8, 0.75, 0.55, 1.0, 0.7, 0.7]
LEN = [0.7, 0.5, 0.5, 0.4, 0.4, 0.3, 0.35, 0.15, 0.35, 0.8, 0.25, 0.6, 0.6, 0.5, 0.4, 0.45]   # (5.39) each sound's length
def kit():                                   # the 16 sounds, each its own zone (SLICE plays zone k on key k, whole)
    global D, NK
    out = []
    for d, g, ln in zip(SOUNDS, LEVEL, LEN):
        D, NK = ln, int(ln * KFS)
        x = norm(np.nan_to_num(d()), 1.0) * g; x[:6] *= np.linspace(0, 1, 6); x = fade(x, 12, KFS)
        out.append(norm(np.tanh(1.2 * x) / np.tanh(1.2), 0.89 * g / max(LEVEL)))
    return out
def loop():                                  # LOOP (5.39, SLICE's): one bar at 120 BPM of the KIT's drums, a groove to cut
    global D, NK
    step = KFS * 60 // 120 // 4; bar = np.zeros(16 * step + KFS)
    def snd(f, ln): global D, NK; D, NK = ln, int(ln * KFS); return norm(np.nan_to_num(f()), 1.0)
    K, S, H, C, B = snd(kick, 0.4), snd(snare, 0.3), snd(hat, 0.12), snd(clap, 0.3), snd(boom, 0.5)
    O = snd(hat, 0.3)
    for st, x, g in ((0, K, 1), (3, K, .5), (6, K, .8), (10, K, .9), (4, S, .9), (12, S, .9), (12, C, .5), (7, S, .2), (15, S, .25),
                     (0, B, .45), (10, B, .35), (14, O, .4)) + tuple((k, H, .5 if k % 4 == 2 else .3) for k in range(16) if k != 14):
        a = k0 = st * step; bar[a:a + len(x)] += g * x
    bar = bar[:16 * step]
    bar = norm(np.tanh(1.3 * bar) / np.tanh(1.3), 0.89)
    return bar + 0.002 * lp1(noise(len(bar)), 4000, KFS)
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
def add(name, kind, x, fs, root, ls, more=False):
    n = len(x); data, st, sk = ima(x, ls if ls is not None else n - 1)
    off = len(blob); blob.extend(data)
    if len(blob) & 1: blob.append(0)
    if more: sets[-1] = (sets[-1][0], sets[-1][1], sets[-1][2] + 1, kind)   # (another zone of the same set)
    else: sets.append((name, len(zones), 1, kind))
    lo, le = (ls, n - 1) if ls is not None else (n - 1, n - 1)
    zones.append(struct.pack('<IIIIIhhBBBB', off, n, lo, le, int(round(fs / 44100 * 65536)), root * 16, st[0], st[1], 0, 127,
                             1 if ls is not None else 0))
    seek_first.append(len(seek)); seek.extend(sk)
    if WAVS:
        w = wave.open(os.path.join(WAVS, name + '.wav'), 'wb'); w.setnchannels(1); w.setsampwidth(2); w.setframerate(fs)
        w.writeframes((np.clip(x, -1, 1) * 32767).astype('<i2').tobytes()); w.close()
for name, kind, f in SETS:
    x, fs, root, ls = f(); add(name, kind, norm(x), fs, root, ls)
for k, x in enumerate(kit()): add("KIT", 4, x, KFS, 60, None, more=k > 0)   # (SLICE's source 0: a sound a zone)
add("LOOP", 4, loop(), KFS, 60, None)          # (SLICE's source 25)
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
