#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# LoVE's own sounds for the sample pool's slots U1..U24: 24 sounds made here from nothing (no recording, no third
# party's sample: synthesis only), six for each of the four genres of the generators (ÉCLATS IDM, VELOURS UK garage,
# ABYSSE deep techno / indus, NÉON French touch / outrun). Each genre: a PULSE kit (16 hits on the GM keys), two
# waveforms (looped, a zone per octave band so the top stays clean), and three sounds (stabs, basses, textures).
#   the waveforms and loops: made in the frequency domain, whole cycles in the loop (detuned voices too: each voice
#   its own whole number of cycles), so every loop is seamless by construction and band-limited at every rate.
#   out: the masters (WAV 44.1 kHz 24 bits), the slots in SLOOP's "FSMP" layout (app/pool.h) inside LoVE backups
#   (.s3b, web/src/projects.js: kind 2 a slot), one per genre (its six slots only, the others untouched) and one of all.
#   tools/mklovepack.py OUTDIR            (deterministic: the same files every time)
import math, os, struct, sys, wave, zlib
import numpy as np

SR = 44100
GM = [36, 35, 38, 39, 42, 46, 44, 37, 40, 43, 48, 49, 51, 70, 63, 56]   # web/src/files.js GM_IN: the PULSE pads' keys
KITN = ['KICK', 'KICK 2', 'SNARE', 'CLAP', 'CL HAT', 'OP HAT', 'PEDAL', 'RIM', 'SNARE 2', 'TOM LO', 'TOM HI', 'CRASH',
        'RIDE', 'SHAKER', 'CONGA', 'COWBELL']

# ------------------------------------------------------------------------------------------------ small DSP
def T(d): return np.arange(int(round(d * SR))) / SR
def rnd(seed): return np.random.default_rng(seed)
def noise(n, seed): return rnd(seed).standard_normal(n)
def ex(t, tau): return np.exp(-t / tau)
def nrm(x, p=0.97):
    m = np.max(np.abs(x)); return x * (p / m) if m > 0 else x
def sat(x, k): return np.tanh(x * k) / np.tanh(k)

def biquad(x, kind, f, q=0.707, gain_db=0.0):
    w = 2 * math.pi * min(f, SR * 0.45) / SR; c, s = math.cos(w), math.sin(w); a = s / (2 * q); A = 10 ** (gain_db / 40)
    if kind == 'lp': b = [(1 - c) / 2, 1 - c, (1 - c) / 2]; aa = [1 + a, -2 * c, 1 - a]
    elif kind == 'hp': b = [(1 + c) / 2, -(1 + c), (1 + c) / 2]; aa = [1 + a, -2 * c, 1 - a]
    elif kind == 'bp': b = [a, 0, -a]; aa = [1 + a, -2 * c, 1 - a]
    else: b = [1 + a * A, -2 * c, 1 - a * A]; aa = [1 + a / A, -2 * c, 1 - a / A]   # peak
    b = [v / aa[0] for v in b]; a1, a2 = aa[1] / aa[0], aa[2] / aa[0]
    y = np.empty_like(x); x1 = x2 = y1 = y2 = 0.0
    for i, v in enumerate(x.tolist()):
        o = b[0] * v + b[1] * x1 + b[2] * x2 - a1 * y1 - a2 * y2; x2, x1, y2, y1 = x1, v, y1, o; y[i] = o
    return y

def svf_lp(x, fc, res):
    """A resonant low-pass whose cutoff moves (fc: an array), Chamberlin's, 2x oversampled."""
    y = np.empty_like(x); lo = bp = 0.0; q = 1.0 - res
    for i, v in enumerate(x.tolist()):
        f = 2 * math.sin(math.pi * min(fc[i], 9000.0) / (2 * SR))
        for _ in range(2):
            hi = v - lo - q * bp; bp += f * hi; lo += f * bp
        y[i] = lo
    return y

def delay(x, sec, fb, mix, lp=3000.0, tail=0.0):
    n = len(x) + int(tail * SR); d = int(sec * SR); y = np.zeros(n); y[:len(x)] = x; w = np.zeros(n); w[:len(x)] = x
    tap = np.zeros(n); g = 1.0
    for k in range(1, 12):
        if k * d >= n: break
        g *= fb; seg = w[:n - k * d] * g; tap[k * d:] += seg
    return y + mix * biquad(tap, 'lp', lp)

def resample(x, rate, loop=False):
    """From 44.1 kHz to rate, through the spectrum (a loop: circular, so it stays seamless; a one-shot: padded)."""
    if rate == SR: return x.copy()
    pad = 0 if loop else 4096; xx = np.concatenate([x, np.zeros(pad)])
    n = len(xx); m = int(round(n * rate / SR)); X = np.fft.rfft(xx); k = m // 2 + 1
    Y = X[:k].copy(); edge = int(k * 0.06); Y[k - edge:] *= 0.5 + 0.5 * np.cos(np.linspace(0, math.pi, edge))
    y = np.fft.irfft(Y, m) * (m / n)
    return y if loop else y[:int(round(len(x) * rate / SR))]

def reverb(x, rt=1.2, size=1.0, damp=0.35, mix=0.25, pre=0.012, tail=None, hp=180.0):
    """A feedback delay network (8 lines, Householder matrix, damped), worked in blocks shorter than its shortest line."""
    d = [int(v * size) for v in (1031, 1153, 1277, 1361, 1499, 1613, 1741, 1867)]; B = min(d) - 2; N = 8
    tail = rt if tail is None else tail; n = len(x) + int(tail * SR); p = int(pre * SR)
    inp = np.zeros(n); inp[p:p + len(x)] = biquad(x, 'hp', hp)[:max(0, n - p)]
    g = [10 ** (-3 * di / (rt * SR)) for di in d]; y = np.zeros((N, n)); sgn = np.array([1, -1, 1, -1, 1, -1, 1, -1], float)
    for t0 in range(0, n, B):
        t1 = min(n, t0 + B); w = np.zeros((N, t1 - t0))
        for j in range(N):
            a, b = t0 - d[j], t1 - d[j]
            if b <= 0: continue
            src = np.zeros(t1 - t0); lo = max(a, 0); src[lo - a:] = y[j, lo:b]
            prev = np.zeros(t1 - t0); lo2 = max(a - 1, 0); prev[lo2 - (a - 1):] = y[j, lo2:b - 1]
            w[j] = g[j] * ((1 - damp) * src + damp * prev)
        w = w - (2.0 / N) * w.sum(0)                      # Householder: lossless mixing
        y[:, t0:t1] = w + inp[t0:t1] * 0.35
    wet = (sgn[:, None] * y).sum(0) / math.sqrt(N); dry = np.zeros(n); dry[:len(x)] = x
    return dry + mix * wet * (np.max(np.abs(x)) / max(1e-9, np.max(np.abs(wet))))

def limit(x, drive_db=3.0, knee=0.7):
    """Louder without a harsh edge: a soft knee above `knee`, peaks at 1."""
    x = nrm(x, 1.0) * 10 ** (drive_db / 20); a = np.abs(x)
    y = np.where(a <= knee, a, knee + (1 - knee) * np.tanh((a - knee) / (1 - knee)))
    return nrm(np.sign(x) * y, 1.0)

def midi(f): return 69 + 12 * math.log2(f / 440.0)
def hz(n): return 440.0 * 2 ** ((n - 69) / 12)

# ------------------------------------------------------------------------------------------------ loops (spectral)
def loop_spec(rate, note, dur, voices, partial, maxh=400):
    """A loop of `dur` s at `rate`: voices [(detune in cents, gain, seed)], partial(h, f) -> (amp, phase) of harmonic h at
    f Hz. Each voice's harmonic sits on the loop's nearest whole number of cycles: the loop is seamless, the low
    harmonics stay in tune (the voices meet there), the upper ones spread and shimmer as an ensemble does.
    Returns (loop, its true MIDI note)."""
    f = hz(note); L = int(round(dur * rate)); c0 = max(1, round(f * L / rate)); L = int(round(c0 * rate / f)); L += L & 1
    mag = np.zeros(L // 2 + 1); ph = rnd(note * 7 + 3).uniform(0, 2 * math.pi, L // 2 + 1); fixed = {}
    for cents, g, seed in voices:
        for h in range(1, maxh + 1):
            b = int(round(h * c0 * 2 ** (cents / 1200)))
            if b >= L // 2 * 0.94: break
            a, p0 = partial(h, b * rate / L)
            if a: mag[b] += g * a; fixed.setdefault(b, p0)
    spec = mag * L / 2 * np.exp(1j * (ph - math.pi / 2))
    if len(voices) == 1:                                  # one voice: the partials' own phases (a saw is a saw)
        spec = mag * L / 2 * np.exp(1j * (np.array([fixed.get(b, 0.0) for b in range(len(mag))]) - math.pi / 2))
    return np.fft.irfft(spec, L), midi(c0 * rate / L)

def det(n, cents, seed=7):
    """n voices spread over +-cents."""
    return [(float(c), 1.0 / math.sqrt(n), seed + i) for i, c in enumerate(np.linspace(-cents, cents, n) if n > 1 else [0.0])]

def lp_resp(f, fc, res=0.0, order=2):
    return 1.0 / math.sqrt(1 + (f / fc) ** (2 * order)) * (1 + res * math.exp(-((math.log2(f / fc)) ** 2) / 0.05))

# ------------------------------------------------------------------------------------------------ one-shots
def additive(notes, d, amp, harm, fc, res=0.0, detune=(0.0,), seed=1, maxf=19000.0):
    """Notes held d s; harm(h): the harmonic's level; fc(t): the filter's cutoff over time; amp(t): the envelope."""
    t = T(d); x = np.zeros(len(t)); r = rnd(seed); fct = fc(t)
    for n in notes:
        for dc in detune:
            f0 = hz(n) * 2 ** (dc / 1200)
            for h in range(1, 200):
                f = f0 * h
                if f > maxf: break
                a = harm(h)
                if not a: continue
                g = 1.0 / np.sqrt(1 + (f / fct) ** 4) * (1 + res * np.exp(-(np.log2(f / fct)) ** 2 / 0.04))
                x += a * g * np.sin(2 * math.pi * f * t + r.uniform(0, 6.283))
    return x * amp(t)

def fm(d, fc, ratio, idx, a_env, i_env, fb_noise=0.0, seed=1):
    t = T(d); mod = np.sin(2 * math.pi * fc * ratio * t) * idx * i_env(t)
    return np.sin(2 * math.pi * fc * t + mod) * a_env(t)

def adsr(a, dec, s=0.0, rel_at=None, rel=0.05):
    def f(t):
        e = np.where(t < a, t / max(a, 1e-4), s + (1 - s) * np.exp(-(t - a) / dec))
        if rel_at is not None: e = e * np.where(t < rel_at, 1.0, np.exp(-(t - rel_at) / rel))
        return e
    return f

# ------------------------------------------------------------------------------------------------ drums
def kick(d, f0, f1, pdec, adec, click=0.3, drive=1.5, seed=1, tail=0.0):
    t = T(d); f = f1 + (f0 - f1) * (0.65 * ex(t, pdec) + 0.35 * ex(t, pdec * 5))
    ph = 2 * math.pi * np.cumsum(f) / SR
    env = (1 - ex(t, 0.0005)) * (0.75 * ex(t, adec) + 0.25 * ex(t, adec * 2.2))
    body = sat(np.sin(ph) * env * drive, 1.0)
    if tail: body += tail * np.sin(ph * 0.5) * ex(t, adec * 2)
    tick = np.sin(2 * math.pi * 2600 * t) * ex(t, 0.0018) * 0.5 + biquad(noise(len(t), seed), 'bp', 4200, 0.8) * ex(t, 0.0012)
    x = body + tick * click
    return nrm(biquad(x, 'hp', 24, 0.6))

def metal(t, base, seed=1, k=None):
    fr = [205.3, 304.4, 369.6, 522.7, 540.0, 800.0] if k is None else k
    r = rnd(seed); return sum(np.sign(np.sin(2 * math.pi * base * f / 205.3 * t + r.uniform(0, 6.3))) for f in fr) / 6

def hat(d, dec, base=410.0, hp=7000.0, seed=1, bright=1.0):
    t = T(d); x = metal(t, base, seed) + 0.6 * metal(t, base * 1.37, seed + 9) * metal(t, base * 0.71, seed + 5) + 0.3 * noise(len(t), seed)
    x = biquad(biquad(x, 'bp', 9500 * bright, 0.9), 'hp', hp) * ex(t, dec) * (1 - ex(t, 0.0004))
    return nrm(x)

def cym(d, dec, base=330.0, seed=1, ride=False):
    t = T(d); x = metal(t, base, seed) + metal(t, base * 1.47, seed + 1) * 0.7 + 0.35 * noise(len(t), seed)
    x = biquad(x, 'hp', 3500 if ride else 4500)
    if ride: x = x + 0.5 * biquad(metal(t, base * 2.1, seed + 2), 'bp', 5200, 3) * ex(t, 0.12)
    return nrm(x * ex(t, dec) * (1 - ex(t, 0.001)))

def snare(d, ft=185.0, tdec=0.05, ndec=0.12, nbp=4200.0, mix=0.65, seed=1, drive=1.6, room=0.16):
    t = T(d); fb = ft * (1 + 0.35 * ex(t, 0.006))
    body = sum(a * np.sin(2 * math.pi * np.cumsum(fb * r) / SR) * ex(t, tdec * k) for r, a, k in ((1, 1, 1), (1.59, 0.55, 0.7), (2.14, 0.3, 0.5)))
    wn = noise(len(t), seed); wire = biquad(biquad(wn, 'bp', nbp, 0.6), 'hp', 1200) * (ex(t, ndec) * (1 - ex(t, 0.0015)))
    snap = biquad(wn, 'hp', 5000) * ex(t, 0.0025)
    x = sat((1 - mix) * body * 1.6 + mix * wire * 3.2 + snap * 0.8, drive)
    if room: x = reverb(x, 0.35, 0.45, 0.45, room, 0.004, 0)[:len(t)]
    return nrm(x)

def clap(d, tail=0.18, bp=1300.0, n=4, gap=0.011, seed=1, spread=0.0, room=0.22):
    t = T(d); e = np.zeros(len(t))
    for k in range(n):
        tk = k * gap * (1 + spread * (k % 2)); u = np.maximum(t - tk, 0); e += (t >= tk) * (u / 0.0004).clip(0, 1) * ex(u, 0.0055) * (0.8 + 0.2 * k / n)
    u = np.maximum(t - n * gap, 0); e += (t >= n * gap) * ex(u, tail) * 0.85
    wn = noise(len(t), seed); x = biquad(biquad(wn, 'bp', bp, 1.3), 'hp', 700) * e + 0.25 * biquad(wn, 'bp', bp * 2.3, 2) * e
    if room: x = reverb(x, 0.45, 0.55, 0.5, room, 0.006, 0)[:len(t)]
    return nrm(x)

def tom(d, f0, f1, dec, seed=1, noise_amt=0.15):
    t = T(d); f = f1 + (f0 - f1) * ex(t, 0.04); ph = 2 * math.pi * np.cumsum(f) / SR
    x = np.sin(ph) * ex(t, dec) + noise_amt * biquad(noise(len(t), seed), 'bp', f0 * 3, 1.2) * ex(t, 0.02)
    return nrm(reverb(sat(x, 1.3), 0.4, 0.5, 0.45, 0.12, 0.005, 0)[:len(t)])

def rim(d, f=1700.0, seed=1):
    t = T(d); x = (np.sin(2 * math.pi * f * t) + 0.6 * np.sin(2 * math.pi * f * 2.6 * t)) * ex(t, 0.012)
    x += biquad(noise(len(t), seed), 'hp', 3000) * ex(t, 0.003)
    return nrm(x)

def shaker(d, att=0.012, dec=0.05, seed=1, hp=6000.0):
    t = T(d); e = (t / att) ** 2 * (t < att) + (t >= att) * ex(np.maximum(t - att, 0), dec)
    return nrm(biquad(noise(len(t), seed), 'hp', hp) * e)

def conga(d, f=320.0, dec=0.18, seed=1):
    t = T(d); fr = f * (1 + 0.4 * ex(t, 0.008)); x = np.sin(2 * math.pi * np.cumsum(fr) / SR) * ex(t, dec)
    x += 0.3 * np.sin(2 * math.pi * f * 1.5 * t) * ex(t, dec * 0.4) + 0.2 * biquad(noise(len(t), seed), 'bp', 2000, 2) * ex(t, 0.005)
    return nrm(x)

def cowbell(d, dec=0.12, f=540.0):
    t = T(d); x = np.sign(np.sin(2 * math.pi * f * t)) + np.sign(np.sin(2 * math.pi * f * 1.4815 * t))
    x = biquad(biquad(x, 'bp', 2600, 1.4), 'hp', 500) * (0.4 * ex(t, 0.01) + 0.6 * ex(t, dec))
    return nrm(x)

def tamb(d, dec=0.14, seed=1):
    t = T(d); r = rnd(seed); x = np.zeros(len(t))
    for k in range(4):
        f = r.uniform(5500, 9000); x += np.sin(2 * math.pi * f * t + r.uniform(0, 6.3)) * (1 + 0.5 * np.sin(2 * math.pi * 31 * t))
    x = x * 0.3 + biquad(noise(len(t), seed), 'hp', 7000)
    e = (t / 0.004) * (t < 0.004) + (t >= 0.004) * ex(np.maximum(t - 0.004, 0), dec)
    return nrm(biquad(x, 'hp', 5000) * e)

def zap(d, f0, f1, dec, seed=1):
    t = T(d); f = f1 + (f0 - f1) * ex(t, dec * 0.3); return nrm(np.sin(2 * math.pi * np.cumsum(f) / SR) * ex(t, dec))

def crush(x, bits, hold):
    y = np.repeat(x[::hold], hold)[:len(x)]; q = 2 ** (bits - 1); return np.round(y * q) / q

def glitch(d, seed=1):
    t = T(d); r = rnd(seed); x = np.zeros(len(t)); n = len(t); p = 0
    while p < n:
        L = int(r.uniform(0.004, 0.02) * SR); f = r.choice([800, 1600, 2400, 3200, 5000])
        seg = np.sign(np.sin(2 * math.pi * f * np.arange(min(L, n - p)) / SR)) * r.uniform(0.3, 1.0)
        x[p:p + len(seg)] = seg; p += L + int(r.uniform(0, 0.015) * SR)
    return nrm(biquad(x, 'lp', 9000) * ex(t, d * 0.5))

# ------------------------------------------------------------------------------------------------ the 24 sounds
def fade(x, a=0.0, b=0.0):
    x = x.copy(); na, nb = int(a * SR), int(b * SR)
    if na: x[:na] *= np.linspace(0, 1, na)
    if nb: x[-nb:] *= np.cos(np.linspace(0, math.pi / 2, nb)) ** 2
    return x

def kit(hits, gains):
    """16 hits [(x, rate)], each faded at its end, levels set: [(x 44.1 kHz, rate)]."""
    return [(fade(limit(x, 2.0) * g, 0, min(0.02, len(x) / SR * 0.3)), r) for (x, r), g in zip(hits, gains)]

def sound_list():
    S = []
    # ---- ÉCLATS (IDM, 168 BPM, D dorian): brittle, glassy, FM, bit-crushed detail
    S.append(('ECL KIT', 'kit', kit([
        (kick(0.32, 220, 52, 0.018, 0.11, 0.5, 2.2, 11), 16000), (sat(crush(kick(0.22, 400, 70, 0.008, 0.06, 0.8, 1, 12), 6, 3), 1.5), 16000),
        (crush(snare(0.2, 240, 0.03, 0.07, 5200, 0.7, 13, 2.2), 8, 2), 22050), (clap(0.24, 0.09, 1700, 5, 0.006, 14, 0.6), 22050),
        (hat(0.05, 0.012, 520, 8000, 15, 1.1), 22050), (hat(0.2, 0.07, 520, 7500, 16, 1.05), 22050),
        (glitch(0.12, 17), 22050), (rim(0.06, 2300, 18), 22050),
        (crush(zap(0.16, 3800, 180, 0.05, 19), 6, 4), 22050), (fm(0.28, 95, 1.41, 3.5, adsr(0.001, 0.08), adsr(0.001, 0.03)), 16000),
        (fm(0.2, 190, 2.76, 2.5, adsr(0.001, 0.05), adsr(0.001, 0.02)), 22050), (cym(0.5, 0.18, 410, 20), 22050),
        (fm(0.4, 1630, 1.414, 1.8, adsr(0.001, 0.15), adsr(0.001, 0.08)), 22050), (shaker(0.08, 0.004, 0.02, 21, 8000), 22050),
        (fm(0.14, 660, 3.5, 4, adsr(0.0005, 0.03), adsr(0.0005, 0.01)), 22050), (crush(cowbell(0.14, 0.05, 820), 5, 2), 22050)],
        [1, 0.8, 0.85, 0.8, 0.55, 0.5, 0.55, 0.6, 0.6, 0.85, 0.75, 0.45, 0.45, 0.5, 0.6, 0.55]), 9))
    # GLASS: a waveform of a few odd and high partials (bells and glass), each octave band its own loop
    S.append(('ECL GLAS', 'wave', (22050, [36, 48, 60, 72, 84], 0.08, det(1, 0),
              lambda h, f: ((1.0 if h == 1 else 0.55 / h ** 0.5 if h in (3, 5, 9, 14, 21, 27) else 0.0), 0.0)), 1))
    # FM WAVE: a DX-ish 2-operator spectrum (ratio 1:2, index 2.4): Bessel levels of the sidebands
    def bes(n, x):
        s = 0.0
        for k in range(30): s += (-1) ** k / (math.factorial(k) * math.factorial(k + n)) * (x / 2) ** (2 * k + n)
        return s
    def fmwave(h, f):
        a = 0.0
        for n in range(-12, 13):
            if abs(1 + 2 * n) == h: a += (bes(abs(n), 2.4) * (-1 if n < 0 and n % 2 else 1)) * (1 if 1 + 2 * n > 0 else -1)
        return (abs(a), 0.0 if a >= 0 else math.pi)
    S.append(('ECL FMWV', 'wave', (22050, [36, 48, 60, 72, 84], 0.08, det(1, 0), fmwave), 1))
    S.append(('ECL BELL', 'one', (fade(nrm(fm(1.6, hz(74), 3.5, 2.2, adsr(0.001, 0.5), adsr(0.001, 0.25)) +
              0.45 * fm(1.6, hz(74) * 2.01, 1.0, 1.2, adsr(0.001, 0.25), adsr(0.001, 0.1))), 0, 0.3), 16000, 74), 2))
    S.append(('ECL BLIP', 'one', (fade(nrm(sat(fm(0.45, hz(38), 1.0, 5.0, adsr(0.001, 0.16), adsr(0.001, 0.035)) +
              0.6 * np.sin(2 * math.pi * hz(38) * T(0.45)) * ex(T(0.45), 0.2), 1.8)), 0, 0.05), 16000, 38), 1))
    def gran():
        r = rnd(31); d = 1.3; n = int(d * SR); x = np.zeros(n)
        src = fm(0.2, hz(62), 2.0, 3.0, lambda t: np.ones(len(t)), adsr(0.001, 0.08))
        for k in range(140):
            L = int(r.uniform(0.01, 0.05) * SR); p = int(r.uniform(0, n - L)); s0 = int(r.uniform(0, len(src) - L))
            g = np.hanning(L) * r.uniform(0.2, 1.0) * (1 - p / n) ** 0.6; ps = r.choice([1, 2, 0.5, 1.5])
            idx = (s0 + np.arange(L) * ps).astype(int) % len(src); x[p:p + L] += src[idx] * g
        return fade(nrm(biquad(x, 'hp', 120)), 0.002, 0.2)
    S.append(('ECL GRAN', 'one', (gran(), 16000, 62), 2))

    # ---- VELOURS (UK garage 2-step, 132 BPM, F minor): round, warm, swung organ and vocal colour
    S.append(('VEL KIT', 'kit', kit([
        (kick(0.38, 150, 50, 0.03, 0.16, 0.25, 1.4, 41), 16000), (kick(0.3, 120, 46, 0.04, 0.12, 0.1, 1.2, 42), 11025),
        (snare(0.24, 200, 0.05, 0.1, 4600, 0.6, 43, 1.5), 22050), (clap(0.28, 0.13, 1250, 4, 0.010, 44), 22050),
        (hat(0.06, 0.016, 400, 7000, 45), 22050), (hat(0.25, 0.09, 400, 6500, 46), 22050),
        (shaker(0.09, 0.015, 0.035, 47), 22050), (rim(0.07, 1650, 48), 22050),
        (snare(0.18, 330, 0.02, 0.05, 6500, 0.8, 49, 2.0), 22050), (tom(0.3, 140, 95, 0.14, 50), 11025),
        (tom(0.24, 230, 160, 0.1, 51), 16000), (cym(0.55, 0.2, 340, 52), 22050), (cym(0.4, 0.3, 300, 53, True), 22050),
        (shaker(0.1, 0.02, 0.04, 54, 5000), 22050), (conga(0.22, 300, 0.16, 55), 16000), (rim(0.05, 3200, 56), 22050)],
        [1, 0.9, 0.85, 0.85, 0.55, 0.5, 0.5, 0.6, 0.65, 0.8, 0.75, 0.45, 0.45, 0.5, 0.7, 0.5]), 9))
    # ORGAN: drawbars 8' 4' 2 2/3' 2' (a garage organ), a touch of the 1 3/5' third
    S.append(('VEL ORGN', 'wave', (22050, [36, 48, 60, 72, 84], 0.08, det(1, 0),
              lambda h, f: ({1: 1.0, 2: 0.75, 3: 0.5, 4: 0.55, 5: 0.15, 6: 0.25, 8: 0.2}.get(h, 0.0) * (1 if f < 9000 else 0), 0.0)), 1))
    # SUB: a round sine sub with a little 2nd and 3rd (heard on small speakers)
    S.append(('VEL SUB', 'wave', (11025, [24, 36, 48, 60], 0.15, det(1, 0),
              lambda h, f: ({1: 1.0, 2: 0.22, 3: 0.08}.get(h, 0.0), 0.0)), 1))
    S.append(('VEL CHRD', 'one', (fade(nrm(additive([53, 56, 60, 63, 67], 0.7, adsr(0.002, 0.22, 0.0),
              lambda h: 1.0 / h, lambda t: 600 + 5200 * ex(t, 0.07), 0.6, (-7, 0, 7), 61)), 0, 0.12), 22050, 53), 2))
    # VOX: an "ah" made of a pulse through vowel formants, three voices
    def vowel(h, f):
        g = 0.0
        for fo, bw, a in ((800, 80, 1.0), (1150, 90, 0.6), (2900, 120, 0.25), (3900, 130, 0.1)): g += a / (1 + ((f - fo) / bw) ** 2)
        return (g * 1.2 + 0.02 / h, 0.0)
    S.append(('VEL VOX', 'wave', (22050, [53, 65], 0.32, det(3, 12, 63), vowel), 2))
    S.append(('VEL BASS', 'one', (fade(nrm(sat(additive([29], 0.55, adsr(0.003, 0.3, 0.3),
              lambda h: 1.0 / h, lambda t: 180 + 1500 * ex(t, 0.05), 0.5, (-6, 6), 64) +
              0.8 * np.sin(2 * math.pi * hz(29) * T(0.55)) * adsr(0.003, 0.4, 0.4)(T(0.55)), 1.6)), 0, 0.06), 16000, 29), 1))

    # ---- ABYSSE (deep techno / hypnotic house / indus, 124 BPM, G phrygian): dark, heavy, metallic, spacious
    S.append(('ABY KIT', 'kit', kit([
        (kick(0.42, 140, 44, 0.035, 0.2, 0.2, 2.6, 71), 11025), (kick(0.5, 90, 38, 0.06, 0.28, 0.05, 3.5, 72), 11025),
        (snare(0.26, 170, 0.06, 0.14, 3200, 0.7, 73, 2.6), 16000), (clap(0.3, 0.16, 1050, 4, 0.012, 74, 0.3), 22050),
        (hat(0.05, 0.014, 360, 7500, 75, 0.9), 22050), (hat(0.3, 0.12, 360, 6500, 76, 0.9), 22050),
        (biquad(metal(T(0.14), 610, 77), 'bp', 3800, 4) * ex(T(0.14), 0.04), 22050), (rim(0.06, 1400, 78), 22050),
        (sat(snare(0.2, 140, 0.04, 0.09, 2500, 0.85, 79), 3.5), 16000), (tom(0.36, 95, 60, 0.2, 80, 0.3), 11025),
        (fm(0.3, 120, 1.73, 6, adsr(0.001, 0.09), adsr(0.001, 0.05)), 16000), (cym(0.6, 0.25, 280, 81), 22050),
        (cym(0.45, 0.35, 260, 82, True), 22050), (shaker(0.08, 0.01, 0.03, 83, 7000), 22050),
        (fm(0.26, 82, 2.41, 9, adsr(0.001, 0.12), adsr(0.001, 0.06)), 16000), (biquad(metal(T(0.22), 260, 84, [205.3, 331, 517, 690]), 'bp', 1900, 2.5) * ex(T(0.22), 0.06), 22050)],
        [1, 0.95, 0.8, 0.75, 0.55, 0.5, 0.6, 0.55, 0.7, 0.85, 0.7, 0.45, 0.45, 0.45, 0.7, 0.6]), 9))
    # DRONE: G1 with its fifth and octave, seven slow-beating voices, dark (11 kHz is enough)
    S.append(('ABY DRON', 'wave', (11025, [31], 0.75, det(7, 16, 85),
              lambda h, f: (0.9 / h ** 1.1 * lp_resp(f, 700, 0.8) * (1.6 if h in (3, 6) else 1.0), 0.0)), 2))
    # DUB: the dub-techno chord (G minor 7 with a ninth), filtered short, echoing
    def dub():
        x = additive([55, 58, 62, 65, 69], 0.32, adsr(0.002, 0.08, 0.0), lambda h: 1.0 / h, lambda t: 420 + 2400 * ex(t, 0.03), 0.7, (-5, 5), 86)
        y = delay(x, 60 / 124 * 0.75, 0.55, 0.65, 1800, 1.1)
        return fade(nrm(biquad(y, 'hp', 140)), 0, 0.25)
    S.append(('ABY DUB', 'one', (dub(), 16000, 55), 2))
    S.append(('ABY RMBL', 'one', (fade(nrm(biquad(delay(kick(0.3, 120, 43, 0.03, 0.2, 0.1, 4, 87), 0.12, 0.6, 1.0, 260, 0.6), 'lp', 300) +
              0.0), 0, 0.15), 11025, 31), 1))
    def metl():
        t = T(0.7); r = rnd(88); x = np.zeros(len(t))
        for k, f in enumerate([233, 371, 559, 811, 1187, 1663, 2273]): x += np.sin(2 * math.pi * f * t + r.uniform(0, 6)) * ex(t, 0.45 / (1 + k * 0.4)) * (1 / (1 + 0.2 * k))
        x += 0.4 * biquad(noise(len(t), 88), 'bp', 3000, 3) * ex(t, 0.01)
        return fade(nrm(sat(x, 2.0)), 0, 0.1)
    S.append(('ABY METL', 'one', (metl(), 22050, 58), 2))
    def rise():
        d = 1.6; t = T(d); fc = 200 * (40 ** (t / d)); x = svf_lp(noise(len(t), 89), fc, 0.85)
        x = biquad(x, 'hp', 150) * (t / d) ** 1.5; return fade(nrm(x), 0.01, 0.02)
    S.append(('ABY RISE', 'one', (rise(), 11025, 60), 2))

    # ---- NÉON (French touch / outrun, 118 BPM, E minor): wide saws, disco drums, filtered brass, shiny
    S.append(('NEO KIT', 'kit', kit([
        (kick(0.36, 170, 52, 0.022, 0.14, 0.35, 1.7, 101), 16000), (kick(0.32, 130, 48, 0.03, 0.13, 0.2, 2.2, 102), 11025),
        (snare(0.26, 210, 0.05, 0.13, 4800, 0.65, 103, 1.4), 22050), (delay(clap(0.3, 0.12, 1350, 4, 0.009, 104), 0.06, 0.35, 0.35, 5000)[:int(0.32 * SR)], 22050),
        (hat(0.06, 0.02, 430, 7200, 105, 1.05), 22050), (hat(0.32, 0.13, 430, 6800, 106, 1.05), 22050),
        (tamb(0.2, 0.08, 107), 22050), (rim(0.06, 1750, 108), 22050),
        (snare(0.3, 180, 0.06, 0.18, 3600, 0.75, 109, 1.2), 22050), (tom(0.4, 160, 80, 0.2, 110), 11025),
        (tom(0.3, 260, 150, 0.14, 111), 16000), (cym(0.65, 0.25, 360, 112), 22050), (cym(0.45, 0.35, 330, 113, True), 22050),
        (shaker(0.1, 0.018, 0.04, 114), 22050), (conga(0.24, 380, 0.15, 115), 16000), (cowbell(0.2, 0.1), 22050)],
        [1, 0.9, 0.85, 0.85, 0.55, 0.5, 0.55, 0.55, 0.7, 0.8, 0.75, 0.45, 0.45, 0.5, 0.7, 0.55]), 9))
    # SUPERSAW: seven saws over +-22 cents, a loop per band
    S.append(('NEO SAW', 'wave', (22050, [38, 53, 68], 0.4, det(7, 22, 116),
              lambda h, f: ((1.0 / h) * (1 if f < 10500 else 0), 0.0)), 2))
    # STRINGS: a string machine: saws and a softer pulse, ensemble-detuned, gently filtered
    S.append(('NEO STRG', 'wave', (22050, [50, 65], 0.4, det(5, 14, 117),
              lambda h, f: ((1.0 / h) * (1.0 if h % 2 else 0.55) * lp_resp(f, 3800), 0.0)), 2))
    S.append(('NEO BRAS', 'one', (fade(nrm(additive([64, 67, 71], 0.6, adsr(0.012, 0.35, 0.25),
              lambda h: 1.0 / h, lambda t: 500 + 4500 * (1 - ex(t, 0.02)) * ex(t, 0.14) + 300 * (t < 0.02), 0.35, (-9, 0, 9), 118)), 0, 0.1), 22050, 64), 2))
    S.append(('NEO PLUK', 'one', (fade(nrm(additive([64], 0.6, adsr(0.001, 0.18),
              lambda h: (1.0 / h) * (0.7 if h % 2 == 0 else 1), lambda t: 350 + 7000 * ex(t, 0.035), 0.5, (-8, 8), 119)), 0, 0.08), 22050, 64), 2))
    # BASS: a saw bass with its sub octave, filtered (the outrun bass), a loop per band
    S.append(('NEO BASS', 'wave', (16000, [28, 40, 52], 0.12, det(1, 0),
              lambda h, f: ((1.0 / h) * lp_resp(f, 900, 0.6) + (0.0), 0.0)), 1))
    return S

# ------------------------------------------------------------------------------------------------ FSMP + IMA ADPCM
STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130,
        143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282,
        1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493,
        10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767]
IDX = [-1, -1, -1, -1, 2, 4, 6, 8]
def _step(pred, idx, code):
    step = STEP[idx]; vd = step >> 3
    if code & 4: vd += step
    if code & 2: vd += step >> 1
    if code & 1: vd += step >> 2
    pred = pred - vd if code & 8 else pred + vd
    return (-32768 if pred < -32768 else 32767 if pred > 32767 else pred), max(0, min(88, idx + IDX[code & 7]))

_VD = np.zeros((89, 16), np.int64); _NI = np.zeros((89, 16), np.int64)
for _i in range(89):
    for _c in range(16):
        _st = STEP[_i]; _v = _st >> 3
        if _c & 4: _v += _st
        if _c & 2: _v += _st >> 1
        if _c & 1: _v += _st >> 2
        _VD[_i, _c] = -_v if _c & 8 else _v; _NI[_i, _c] = max(0, min(88, _i + IDX[_c & 7]))

def ima(x, ls, K=8):
    """IMA ADPCM for the standard decoder, the codes chosen by a beam search (K paths kept, the whole run's squared error
    the measure): the step size is steered ahead of attacks and bright passages, several dB cleaner than the plain
    encoder. Returns the bytes and the decoder's state before sample ls."""
    s = np.clip(np.round(x * 32767.0), -32768, 32767).astype(np.int64); n = len(s)
    pred = np.zeros(1, np.int64); idx = np.zeros(1, np.int64); cost = np.zeros(1)
    par = np.zeros((n, K), np.int32); cod = np.zeros((n, K), np.int8); PR = np.zeros((n, K), np.int64); IX = np.zeros((n, K), np.int64)
    for i in range(n):
        P = np.clip(pred[:, None] + _VD[idx], -32768, 32767); I = _NI[idx]; C = cost[:, None] + (s[i] - P) ** 2
        P, I, C = P.ravel(), I.ravel(), C.ravel()
        o = np.argsort(C, kind='stable'); key = P[o] * 128 + I[o]; _, first = np.unique(key, return_index=True)
        keep = o[np.sort(first)[:K]] if len(first) > K else o[np.sort(first)]
        keep = keep[np.argsort(C[keep], kind='stable')][:K]; m = len(keep)
        par[i, :m] = keep // 16; cod[i, :m] = keep % 16; PR[i, :m] = P[keep]; IX[i, :m] = I[keep]
        pred, idx, cost = P[keep], I[keep], C[keep]
    codes = np.zeros(n, np.int64); k = 0; st = (0, 0)
    for i in range(n - 1, -1, -1):                        # back along the best path
        codes[i] = cod[i, k]
        if i == ls - 1: st = (int(PR[i, k]), int(IX[i, k]))
        k = par[i, k]
    nib = codes.tolist()
    if len(nib) & 1: nib.append(0)
    return bytes(nib[j] | nib[j + 1] << 4 for j in range(0, len(nib), 2)), st

def ima_dec(b, n, pred=0, idx=0):
    out = np.empty(n)
    for i in range(n):
        code = (b[i >> 1] >> (4 * (i & 1))) & 15; step = STEP[idx]; vd = step >> 3
        if code & 4: vd += step
        if code & 2: vd += step >> 1
        if code & 1: vd += step >> 2
        pred = max(-32768, min(32767, pred - vd if code & 8 else pred + vd)); idx = max(0, min(88, idx + IDX[code & 7])); out[i] = pred / 32768
    return out

PRE = 128
def slot(name, zones):
    """zones [(x at its rate, rate, root (MIDI, may be fractional), lo, hi, looped)] -> (the slot's bytes (512 + data),
    the samples as encoded). A loop goes in after a short run-in (its own end, faded in): the decoder starts a note from
    rest and settles there, and at the loop's start the header keeps the encoder's state, so every pass is the same."""
    blob, hz_, enc = bytearray(), [], []
    for x, rate, root, lo, hi, looped in zones:
        x = x * min(1.0, 0.86 / max(1e-9, np.max(np.abs(x))))   # headroom: the decoder overshoots a little on steep edges
        if looped:
            p = min(PRE, len(x)); r = x[-p:].copy(); r[:32] *= np.linspace(0, 1, 32); x = np.concatenate([r, x]); ls = p
        else: ls = len(x) - 1
        n = len(x); data, st = ima(x, ls); off = len(blob); blob += data; enc.append(x)
        if len(blob) & 1: blob += b'\0'
        hz_.append(struct.pack('<IIIIIhhBBBB', off, n, ls, n - 1, int(round(rate / 44100 * 65536)), int(round(root * 16)), st[0], st[1],
                               lo, hi, 1 if looped else 0))
    h = bytearray(512); h[0:4] = b'FSMP'; struct.pack_into('<H', h, 4, 1); h[6] = len(zones)
    nm = name.upper()[:8].encode('ascii'); h[8:8 + len(nm)] = nm
    struct.pack_into('<II', h, 16, len(blob), zlib.crc32(bytes(blob)) & 0xFFFFFFFF)
    for i, z in enumerate(hz_): h[32 + 28 * i:60 + 28 * i] = z
    return bytes(h) + bytes(blob), enc

def head_ok(s):                                      # engine/sample.c smp_user_head_ok, for the place it will take
    size = (len(s) + 4095) // 4096 * 4096; ln = struct.unpack_from('<I', s, 16)[0]; nz = s[6]
    assert s[:4] == b'FSMP' and struct.unpack_from('<H', s, 4)[0] == 1 and 0 < nz <= 16 and ln <= size - 512 and size <= 0x48000
    for i in range(nz):
        off, n, ls, le, rate, root, pred, idx, lo, hi, lp = struct.unpack_from('<IIIIIhhBBBB', s, 32 + 28 * i)
        assert off <= ln and off + (n + 1) // 2 <= ln and idx <= 88 and 0 < rate <= 4 << 16 and ls <= le < n and lo <= hi
    return nz

# ------------------------------------------------------------------------------------------------ build
def wav_out(p, x, rate=SR):
    y = np.clip(x, -1, 1); i = np.round(y * 8388607).astype('<i4')
    b = bytearray(); [b.extend(int(v).to_bytes(3, 'little', signed=True)) for v in i.tolist()]
    with wave.open(p, 'wb') as w: w.setnchannels(1); w.setsampwidth(3); w.setframerate(rate); w.writeframes(bytes(b))

def fit(x, rate, room, fade_s=0.05):
    """A one-shot at its rate, cut (with a fade) to the bytes left."""
    n = min(len(x), room * 2 - 2); y = x[:n].copy()
    if n < len(x): f = max(8, min(int(fade_s * rate), n // 4)); y[-f:] *= np.cos(np.linspace(0, math.pi / 2, f)) ** 2
    return y

SPACE = {'ECL BELL': (2.4, 0.32, 1.3), 'ECL GRAN': (2.0, 0.35, 1.2), 'VEL CHRD': (1.3, 0.22, 1.0), 'ABY METL': (1.8, 0.3, 1.2),
         'NEO BRAS': (1.2, 0.2, 1.0), 'NEO PLUK': (1.5, 0.26, 1.1), 'ABY DUB': (2.2, 0.2, 1.3)}   # a one-shot's space: RT60, wet, size

def build(out):
    os.makedirs(out + '/wav', exist_ok=True); S = sound_list(); slots, report, previews = [], [], {}
    for k, (name, kind, spec, sectors) in enumerate(S):
        room = sectors * 4096 - 512; zones = []; masters = []
        if kind == 'kit':
            ys = []
            for x, rate in spec:                                # each hit to where it falls under -46 dB
                y = resample(x, rate); a = np.nonzero(np.abs(y) > 0.005)[0]; ys.append(y[:(a[-1] + 1) if len(a) else 1])
            need = [(len(y) + 1) // 2 + 1 for y in ys]; cap = max(need)
            while sum(min(b, cap) for b in need) > room: cap -= 8   # the room shared: the long tails shortened first
            for i, (x, rate) in enumerate(spec):
                y = fit(ys[i], rate, min(need[i], cap), 0.03); zones.append((y, rate, GM[i], GM[i], GM[i], False)); masters.append((KITN[i], x))
        elif kind == 'wave':
            rate, notes, dur, voices, partial = spec; per = room // len(notes) - PRE // 2 - 4
            for i, n in enumerate(notes):
                lo = 0 if i == 0 else n - 6; hi = 127 if i == len(notes) - 1 else notes[i + 1] - 7
                d = dur; zr = min(44100, rate * 2) if n >= 60 else rate   # the upper bands oversampled: ADPCM follows them far better
                while True:
                    x, r = loop_spec(zr, n, d, voices, partial)
                    if (len(x) + 2) // 2 <= per: break
                    d *= 0.92
                x = x / max(1e-9, np.max(np.abs(x))) * 0.92; zones.append((x, zr, r, lo, hi, True))
                if i == len(notes) // 2:
                    xm, _ = loop_spec(SR, n, d, voices, partial); xm = xm / np.max(np.abs(xm)) * 0.92
                    masters.append(('C' + str(n), np.tile(xm, int(math.ceil(2.0 * SR / len(xm))))[:2 * SR]))
        else:
            x, rate, root = spec
            if name in SPACE: rt, mix, sz = SPACE[name]; x = reverb(x, rt, sz, 0.4, mix, 0.015)
            x = limit(x, 1.5) * 0.97
            a = np.nonzero(np.abs(x) > 0.003)[0]; x = fade(x[:a[-1] + 1], 0, min(0.25, len(x) / SR * 0.2))
            y = fit(resample(x, rate), rate, room, 0.15); zones.append((y, rate, root, 0, 127, False)); masters.append(('', x))
        s, enc = slot(name, zones); nz = head_ok(s); slots.append(s)
        base = '%s/wav/U%02d-%s' % (out, k + 1, name.replace(' ', '-'))
        for sub, x in masters: wav_out(base + ('-' + sub.replace(' ', '') if sub else '') + '.wav', nrm(x, 0.95) if kind != 'wave' else x)
        dec, snr = [], 99.0                                     # what the FM-1 will play: the ADPCM decoded back
        for zi in range(nz):
            off, n, ls, le, rate, root, pred, idx, lo, hi, lp = struct.unpack_from('<IIIIIhhBBBB', s, 32 + 28 * zi)
            y = ima_dec(s[512 + off:], n); ref = enc[zi]; e = np.sum((y - ref) ** 2)
            if lp:                                              # a second pass from the loop's start, as the engine does
                y2 = ima_dec(s[512 + off + ls // 2:], n - ls, pred, idx) if ls % 2 == 0 else None
                if y2 is not None: e += np.sum((y2 - ref[ls:]) ** 2)
                r44 = rate / 65536 * 44100; y = np.concatenate([y] + [y[ls:]] * int(math.ceil(0.7 * r44 / max(1, n - ls))))[:int(0.7 * r44)]
            snr = min(snr, 10 * math.log10(np.sum(ref ** 2) / max(1e-12, e)))
            r44 = rate / 65536 * 44100; dec.append(np.interp(np.arange(int(len(y) * SR / r44)) * r44 / SR, np.arange(len(y)), y))
        previews[k] = dec
        report.append((k + 1, name, kind, nz, len(s) - 512, (len(s) + 4095) // 4096 * 4, max(z[1] for z in zones), snr))
    return S, slots, report, previews

def s3b(parts):
    b = bytearray(b'S3BK') + bytes([1, len(parts), 0, 0])
    for k, d in parts: b += bytes([2, k]) + struct.pack('<I', len(d)) + d
    return bytes(b)

GENRES = [('ECLATS', 'ÉCLATS'), ('VELOURS', 'VELOURS'), ('ABYSSE', 'ABYSSE'), ('NEON', 'NÉON')]
if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else 'build/lovepack'; os.makedirs(out, exist_ok=True)
    S, slots, report, prev = build(out)
    for g, (fn, _) in enumerate(GENRES):
        open('%s/LoVE-%s-U%d-U%d.s3b' % (out, fn, 6 * g + 1, 6 * g + 6), 'wb').write(s3b([(k, slots[k]) for k in range(6 * g, 6 * g + 6)]))
        gap = np.zeros(int(0.25 * SR)); y = np.concatenate([np.concatenate([p, gap]) for k in range(6 * g, 6 * g + 6) for p in prev[k]])
        wav_out('%s/ecoute-%s.wav' % (out, fn), nrm(y, 0.9))
    open(out + '/LoVE-TOUT-U1-U24.s3b', 'wb').write(s3b(list(enumerate(slots))))
    tot = 0
    for u, name, kind, nz, data, kb, rate, snr in report:
        tot += kb; print('U%-2d %-9s %-4s %2d zones %6d B  %3d KB  %5d Hz  SNR %4.1f dB' % (u, name, kind, nz, data, kb, rate, snr))
    print('total %d KB of the pool\'s 372' % tot)
