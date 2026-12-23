#!/usr/bin/env python3
"""What each knob and fader of a controller's programs does to the sound, from the twin's wavs (scenario surfhear):
   for t in 0 1 2 3; do TWIN_T=$t ./build/twin surfhear DIR - 1 & done; wait; python3 tools/surfhear.py DIR
At 0 and 127 against 64: the level (dB), and how far the timbre moves once the levels are matched (dB, 150 Hz - 10 kHz)."""
import sys, wave, numpy as np
NAMES = ["BITS RATE LPF MIX DST CHO DLY REV ATK DEC SUS REL".split(),
         "BRIGHT MOTION WIDTH LFO HI-CUT CHO DLY REV ATK DEC SUS REL".split(),
         "CUT RES ENV ACC DRIVE CHO DLY REV DEC ACCDEC SLIDE SUB".split(),
         "DEC-K DEC-S DEC-C DEC-O TONE-K TONE-S TONE-C TONE-O LVL-K LVL-S LVL-C LVL-O".split()]
def rd(f):
    with wave.open(f) as w: a = np.frombuffer(w.readframes(w.getnframes()), "<i2").reshape(-1, 2) / 32768.0; return a, w.getframerate()
def bands(a, fs):
    """per frame, energy in third octaves, left and right"""
    n = 2048; f = np.fft.rfftfreq(n, 1 / fs); e = 150 * 2 ** (np.arange(19) / 3); h = np.hanning(n)
    return np.array([[[(p := np.abs(np.fft.rfft(a[i:i + n, c] * h)) ** 2)[(f >= e[b]) & (f < e[b + 1])].sum() for b in range(18)] for c in (0, 1)]
                     for i in range(0, len(a) - n, n)])
db = lambda x: 10 * np.log10(x + 1e-9)
for t in range(4):
    for i in range(12):
        try: B = [rd(f"{sys.argv[1]}/h-{t}-{i:02d}-{j}.wav") for j in range(3)]
        except FileNotFoundError: continue
        E = [bands(a, fs) for a, fs in B]; m = min(map(len, E)); out = []
        for j in (0, 2):
            x, r = E[j][:m], E[1][:m]; g = db((B[j][0] ** 2).mean()) - db((B[1][0] ** 2).mean())
            wt = r + x; d = np.abs(db(x) - db(r) - (db(x.sum()) - db(r.sum()))); out.append(f"{g:+6.1f} dB, timbre {(d * wt).sum() / wt.sum():4.1f}")
        print(f"{'DUST HALO ACID PULSE'.split()[t]:5} {NAMES[t][i]:7}  0: {out[0]}   127: {out[1]}")
