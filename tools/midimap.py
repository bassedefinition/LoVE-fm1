#!/usr/bin/env python3
"""The MIDI map held against the manual's: what each CC moves on the PC twin (scenario midimap) and docs/manual/midi.py.
    ./build/twin midimap DIR - 1 > map.txt; python3 tools/midimap.py map.txt
A CC of a track's channel moves that track's value and no other, one with a name on the screen, the one the manual says."""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "docs", "manual"))
import midi as M

T = ["DUST", "HALO", "ACID", "PULSE"]
LVL = {20: "LEVEL", 24: "LOCUT", 28: "HICUT"}
MIX = {b + t: (T[t], {26: "RES", 30: "CUT"}.get(b + t, w)) for b, w in LVL.items() for t in range(4)}
COMMON = {7: "LEVEL", 11: "LEVEL", 10: "PAN", 14: "LOCUT", 19: "HICUT", 91: "REVERB", 93: "CHORUS", 94: "DELAY"}
PLACE = {M.cc(k): k for k in range(48)}
bad, seen = [], 0


def doc(t, cc, mode):
    """the manual's name of that CC on that track ("" none, None: not in its tables)"""
    if cc in COMMON:
        return COMMON[cc]
    if cc == 1:
        return "" if t == "PULSE" else "WHEEL"
    if t == "PULSE":
        g = {15: "LEVEL", 33: "DECAY", 116: "TONE"}
        for a, w in g.items():
            if a <= cc < a + 4:
                return f"group{cc - a}:{w}"
        if cc in PLACE:
            return f"sound{PLACE[cc] % 16}:" + ("LEVEL", "DECAY", "TONE")[PLACE[cc] // 16]
        return "HICUT" if cc == 74 else ""
    if t == "DUST" and 15 <= cc < 19:
        return (("ATK", "DEC", "SUS", "REL"), ("PITCH", "DECAY", "TONE", "START"), ("VOLUME", "PITCH", "DECAY", "TONE"))[mode][cc - 15]
    if cc in PLACE:
        k = PLACE[cc]
        if k >= 8:
            r = M.REST[k - 8]
            return r[T.index(t)] if k - 8 < len(M.REST) else ""
        s = (M.E[t][k] or "").split(" · ")
        s = s if len(s) > 1 else ["", re.sub(r" \(SLICE\)", "", s[0])] if "(SLICE)" in s[0] else [s[0], s[0] if t != "DUST" else ""]
        return re.sub(r" \(.*\)", "", s[1 if mode else 0])
    return None


for line in open(sys.argv[1]):
    if not line.startswith("MAP "):
        continue
    seen += 1
    f = line.split()
    mode, src, ch, trk, cc = int(f[1]), f[2], int(f[3]), T[int(f[4])], int(f[5])
    mv = [x.split("/", 1) for x in f[6:] if "/" in x]
    go = [x[1:] for x in f[6:] if x[0] == ">"]
    say = lambda why: bad.append(f"{src} channel {ch}, CC {cc} ({trk} shown, DUST mode {mode}): {why}: {' '.join(f[6:]) or 'nothing'}")
    if any(n.endswith(":") or n.endswith("?") for _, n in mv):
        say("a value no page has")
    if go and not mv:
        say("the track changes for nothing")
    for knob, n in ("SELECT", 114), ("PRESETS", 112):   # (the MiniLab's big knob, turned, with Shift)
        if (knob in f[6:]) != (src == "trs" and ch == 1 and cc == n):
            say(f"the {knob} knob")
    if cc in MIX:
        if [(t, n.split(":")[-1]) for t, n in mv] != [MIX[cc]] or go:
            say(f"the mixer's {MIX[cc]}")
        continue
    if ch == 15:
        if mv or go:
            say("the pads' channel")
        continue
    own = trk if ch == 1 and src == "trs" else "PULSE" if ch in (4, 10, 14) else T[(ch - 1) % 10]
    if len({t for t, _ in mv}) > 1:
        say("two tracks")
    if ch == 1 and src == "trs":                        # (the track chosen, or the one whose program has that CC)
        if mv and not go and mv[0][0] != own:
            say("another track, not shown")
        continue
    if any(t != own for t, _ in mv):
        say("another track")
    n = [x.split(":")[-1] if "sound" not in x and "group" not in x else x for _, x in mv]
    n = [x for x in n if x != "TYPE" or len(n) == 1] if 89 <= cc <= 103 else n        # (DUST's INSERT, set to CRUSH)
    n = n[:1] if own == "HALO" and cc in (55, 76) else n                              # (LFO RATE: heard at once, as a tremolo)
    if len(n) > 1:
        say("two values")
    d = doc(own, cc, mode)
    if d is None or "INSERT" in d or "TRANCE" in d and n:
        continue
    if bool(d) != bool(n) or (n and n[0] not in re.split(r" > | ", d) and n[0] != d):
        say(f"the manual says {d or 'nothing'}")
print("\n".join(bad))
print(f"{seen} CCs tried, {len(bad)} wrong")
sys.exit(bool(bad) or not seen)
