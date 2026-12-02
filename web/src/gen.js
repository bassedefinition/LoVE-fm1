/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup: "in the MIDI generators, genres to choose from") GENERATORS: four genres, each with its own name,
 * that write the 4 tracks' patterns at once, in the key chosen, linked as a band plays (the bass on the chords'
 * roots and around the kick, the chops on the hats). Written here, in the web editor, as ordinary notes: they stay
 * editable in the sequencer, and ↶ puts back what was there. The same seed gives the same patterns.
 *   ÉCLATS   IDM, drill'n'bass (as Squarepusher, Aphex Twin): broken breaks, drilled hats, a bass that jumps
 *   VELOURS  UK garage, 2-step and housy: the kick that skips the 3, swung hats, organ stabs, a rolling bass
 *   ABYSSE   deep techno, deep house, hypnotic and industrial: four on the floor, dub stabs, a bass between the kicks
 *   NÉON     French touch and outrun (as Kavinsky, Justice): i-VI-III-VII, octave bass, the claps, the fills
 * A note: { at (ticks, 96 a step), len, note, vel, cond (0 always, 1 FILL, 0x4n n*10 %, 0x80|B<<3|A-1 A:B), rat (the
 * repeats, |SEQ_SLIDE |SEQ_ACCENT) }; drums: the pad (0 KICK .. 15 BELL, core.js PADS). At most 128 a pattern. */
words({
  tab_gen: 'Generators', genTitle: 'Generators: a genre on the 4 tracks', genHelp: 'Choose a genre, a key, the tracks: GENERATE writes their patterns on the FM-1 (the one playing, or the one chosen). The tracks not ticked are kept, and still lead the others (the bass follows your chords and your kick).\n🎲 a new take of the same genre (or only one track\'s). ↶ puts back the patterns as they were. Everything stays editable in Sequencer.',
  genGenre: 'Genre', genKey: 'Key', genTracks: 'Tracks', genSteps: 'steps', genDens: 'density', genTempo: 'its tempo and swing', genGo: 'GENERATE',
  genUndo: '↶ as before', genSeed: 'take', genDone: 'Generated: {g}, take {s}', genBack: 'Patterns put back', genTo: 'into',
  scales: ['minor', 'dorian', 'phrygian', 'major', 'harmonic minor', 'lydian'],
  genAbout: ['IDM, drill\'n\'bass: broken breaks, drilled hats and ratchets, a bass that jumps octaves, open chords.',
    'UK garage, 2-step and housy: the kick skips the 3, swung hats, rimshots, minor 7th organ stabs, a rolling bass.',
    'Deep techno, deep house, hypnotic and industrial: four on the floor, dub chords, a bass between the kicks, metal that comes and goes.',
    'French touch, outrun: i-VI-III-VII, an octave bass that pumps, big claps, fills at the end of the line.']
}, {
  tab_gen: 'Générateurs', genTitle: 'Générateurs : un genre sur les 4 pistes', genHelp: 'Choisis un genre, une tonalité, les pistes : GÉNÉRER écrit leurs patterns sur le FM-1 (celui qui joue, ou celui choisi). Les pistes non cochées sont gardées, et guident quand même les autres (la basse suit tes accords et ton kick).\n🎲 une autre prise du même genre (ou d\'une seule piste). ↶ remet les patterns comme avant. Tout reste modifiable dans Séquenceur.',
  genGenre: 'Genre', genKey: 'Tonalité', genTracks: 'Pistes', genSteps: 'pas', genDens: 'densité', genTempo: 'son tempo et son swing', genGo: 'GÉNÉRER',
  genUndo: '↶ comme avant', genSeed: 'prise', genDone: 'Généré : {g}, prise {s}', genBack: 'Patterns remis', genTo: 'dans',
  scales: ['mineur', 'dorien', 'phrygien', 'majeur', 'mineur harmonique', 'lydien'],
  genAbout: ['IDM, drill\'n\'bass : breaks cassés, charleys en rafales et ratchets, une basse qui saute d\'octave, des accords ouverts.',
    'UK garage, 2-step et house : le kick saute le 3, charleys swingués, rimshots, stabs d\'orgue en 7e mineure, une basse qui roule.',
    'Deep techno, deep house, hypnotique et indus : quatre temps au kick, accords dub, une basse entre les kicks, du métal qui va et vient.',
    'French touch, outrun : i-VI-III-VII, une basse en octaves qui pompe, gros claps, des fills en fin de ligne.']
});
const GEN_SCALES = [[0, 2, 3, 5, 7, 8, 10], [0, 2, 3, 5, 7, 9, 10], [0, 1, 3, 5, 7, 8, 10], [0, 2, 4, 5, 7, 9, 11], [0, 2, 3, 5, 7, 8, 11], [0, 2, 4, 6, 7, 9, 11]];
const NOTE_NAMES = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'];
const GT = { S: 0, P: 1, B: 2, D: 3 };                    /* the tracks inside (core.js): SAMPLE PAD BASS DRUMS */
const D = { K: 0, K2: 1, SN: 2, CP: 3, HH: 4, OH: 5, RIM: 7, SN2: 8, TL: 9, TH: 10, CR: 11, RD: 12, SH: 13, CG: 14, BL: 15 };
const C_FILL = 1, cPct = p => 0x40 | clamp(Math.round(p / 10), 1, 9), cAB = (a, b) => 0x80 | b << 3 | (a - 1);

/* a seeded random (mulberry32): r() 0..1, ri(n) 0..n-1, chance(p) p in 0..1, pickOf(list) */
function genRng(seed) {
  let a = seed >>> 0;
  const r = () => { a = (a + 0x6D2B79F5) >>> 0; let t = a; t = Math.imul(t ^ t >>> 15, t | 1); t ^= t + Math.imul(t ^ t >>> 7, t | 61); return ((t ^ t >>> 14) >>> 0) / 4294967296; };
  return { r, ri: n => Math.floor(r() * n), chance: p => r() < p, pickOf: l => l[Math.floor(r() * l.length)] };
}
/* the scale's degree d (any integer) from base: a MIDI note */
const gDeg = (sc, base, d) => { const s = GEN_SCALES[sc], o = Math.floor(d / s.length); return base + 12 * o + s[((d % s.length) + s.length) % s.length]; };
const inScale = (sc, root, n) => GEN_SCALES[sc].includes(((n - root) % 12 + 12) % 12);
/* n moved k steps along the key's scale (n not in it: as it is) */
const gStep = (sc, root, n, k) => { for (let d = -10; d < 80; d++) if (gDeg(sc, root, d) === n) return gDeg(sc, root, d + k); return n; };
const fold = (n, lo, hi) => { while (n > hi) n -= 12; while (n < lo) n += 12; return n; };

/* a pattern being written: notes with a priority (what goes first when there are more than 128) */
function genPat(steps) {
  const notes = [];
  return {
    notes, steps,
    put(step, len, note, vel, cond = 0, rat = 1, prio = 5) {
      if (step < 0 || step >= steps) return;
      notes.push({ at: Math.round(step * 96), len: Math.max(12, Math.round(len * 96)), note: note & 127, vel: clamp(Math.round(vel), 1, 127), cond, rat, prio });
    },
    done() {
      notes.sort((a, b) => b.prio - a.prio || a.at - b.at);
      const keep = notes.slice(0, 128).map(({ prio, ...n }) => n);
      return keep.sort((a, b) => a.at - b.at || a.note - b.note);
    }
  };
}
/* chords: deg's stack (degrees above it) voice-led near prev; returns the notes and the new centre */
function gChord(sc, root, deg, stack, prev) {
  const notes = stack.map(k => { let n = gDeg(sc, 48 + root, deg + k); while (n < prev - 7) n += 12; while (n > prev + 7) n -= 12; return n; });
  const c = notes.reduce((a, b) => a + b, 0) / notes.length;
  return { notes: [...new Set(notes)], centre: Math.round((c + 64) / 2) };
}

/* ---- the genres: each gives its drums, chords (and the roots under them), bass, chops ---- */
const GENRES = [
  { id: 'eclats', name: 'ÉCLATS', bpm: 168, swing: 0, root: 2, scale: 1, steps: 32 },
  { id: 'velours', name: 'VELOURS', bpm: 132, swing: 55, root: 5, scale: 0, steps: 32 },
  { id: 'abysse', name: 'ABYSSE', bpm: 124, swing: 8, root: 7, scale: 2, steps: 32 },
  { id: 'neon', name: 'NÉON', bpm: 118, swing: 0, root: 4, scale: 0, steps: 32 }
];
/* the bus: what one track leaves the next (kick, hats, accents: steps; roots: a MIDI note a step, or -1) */
const genBus = steps => ({ kick: new Set(), hat: new Set(), acc: new Set(), root: Array(steps).fill(-1), drums: false, pad: false });

const G_DRUMS = {
  eclats(R, s, dn) {
    const P = genPat(s), T = [[[0, 10], [4, 12], [7, 9, 14]], [[0, 3, 8, 11], [4, 12, 14], [6, 15]], [[0, 6, 10], [4, 13], [2, 9, 11]], [[0, 2, 7, 10], [4, 12], [5, 13, 15]]];
    for (let b = 0; b < s / 16; b++) {
      const [ks, ns, gs] = R.pickOf(T), o = b * 16, last = b === s / 16 - 1;
      for (let k of ks) { if (k && R.chance(0.25)) k += R.chance(0.5) ? 1 : -1; P.put(o + k, 0.75, R.chance(0.2) ? D.K2 : D.K, k ? 105 : 122, 0, R.chance(0.12) ? 2 : 1, 9); }
      for (const n of ns) P.put(o + n, 0.75, D.SN, 118, 0, 1 | SEQ_ACCENT, 9);
      for (const g of gs) P.put(o + g, 0.75, D.SN, 45 + R.ri(20), R.pickOf([0, cPct(50), cPct(70), cAB(1, 2)]), 1, 4);
      for (let st = 0; st < 16; st++) {
        if (last && st >= 12) { P.put(o + st, 0.75, D.SN2, 70 + st * 3, C_FILL, 2 + R.ri(3), 6); continue; }
        if (R.chance(0.35 + dn * 0.5)) P.put(o + st, 0.5, st % 4 === 2 && R.chance(0.3) ? D.OH : D.HH, st % 2 ? 50 + R.ri(25) : 75 + R.ri(25), R.chance(0.2) ? cPct(60) : 0, R.chance(0.3) ? 2 + R.ri(3) : 1, 3);
        if (R.chance(0.1)) P.put(o + st, 0.5, R.pickOf([D.RIM, D.TL, D.TH, D.BL, D.CG]), 60 + R.ri(40), cPct(50), R.chance(0.4) ? 3 : 1, 2);
      }
    }
    return P;
  },
  velours(R, s, dn) {
    const P = genPat(s);
    for (let b = 0; b < s / 16; b++) {
      const o = b * 16;
      P.put(o, 0.75, D.K, 122, 0, 1, 9); P.put(o + (R.chance(0.7) ? 10 : 11), 0.75, D.K, 112, 0, 1, 9);
      if (R.chance(0.4)) P.put(o + R.pickOf([7, 15]), 0.75, D.K, 78, cPct(60), 1, 5);
      P.put(o + 4, 0.75, D.CP, 115, 0, 1 | SEQ_ACCENT, 9); P.put(o + 12, 0.75, D.CP, 118, 0, 1 | SEQ_ACCENT, 9);
      P.put(o + 12, 0.75, D.SN, 80, 0, 1, 6);
      for (const h of [2, 6, 10, 14]) P.put(o + h, 0.5, h === 14 && R.chance(0.5) ? D.OH : D.HH, 98, 0, 1, 7);
      for (let st = 1; st < 16; st += 2) if (R.chance(0.2 + dn * 0.4)) P.put(o + st, 0.5, D.HH, 45 + R.ri(15), 0, R.chance(0.1) ? 2 : 1, 3);
      for (const r of [3, 7, 9, 13]) if (R.chance(0.45)) P.put(o + r, 0.5, D.RIM, 80, R.chance(0.3) ? cAB(2, 2) : 0, 1, 4);
      for (let st = 0; st < 16; st++) if (R.chance(0.15 * dn + 0.05)) P.put(o + st, 0.5, D.SH, 40, 0, 1, 1);
    }
    return P;
  },
  abysse(R, s, dn) {
    const P = genPat(s), hyp = R.pickOf([[5, 16, 3], [7, 16, 1], [3, 8, 2]]), metal = R.pickOf([D.SN2, D.TL, D.CG, D.RIM]), deep = R.chance(0.5);
    for (let st = 0; st < s; st++) {
      const q = st % 16;
      if (q % 4 === 0) P.put(st, 0.75, D.K, 122, 0, 1, 9);
      if (q % 4 === 2) P.put(st, 0.75, D.OH, 92, 0, 1, 8);
      else if (R.chance(0.3 + dn * 0.6)) P.put(st, 0.5, D.HH, q % 2 ? 55 : 70, cPct(80), 1, 3);
      if (deep && (q === 4 || q === 12)) P.put(st, 0.75, D.CP, 100, 0, 1, 7);
      const e = ((q + hyp[2]) * hyp[0]) % hyp[1] < hyp[0];   /* (an euclid: hyp[0] hits over hyp[1]) */
      if (e && q % 4) P.put(st, 0.5, metal, 72 + R.ri(20), R.pickOf([0, cAB(1, 2), cAB(2, 4), cPct(70)]), R.chance(0.1) ? 2 : 1, 5);
      if (!deep && (q === 4 || q === 12) && st >= 16) P.put(st, 0.75, D.RIM, 95, cAB(2, 2), 1, 6);
      if (q === 15 && R.chance(0.5)) P.put(st, 0.75, D.K2, 70, cAB(1, 2), 1, 4);
    }
    return P;
  },
  neon(R, s, dn) {
    const P = genPat(s);
    for (let b = 0; b < s / 16; b++) {
      const o = b * 16, last = b === s / 16 - 1;
      if (b === 0) P.put(o, 1, D.CR, 100, cAB(1, 4), 1, 6);
      for (let st = 0; st < 16; st++) {
        if (st % 4 === 0) P.put(o + st, 0.75, D.K, 124, 0, 1, 9);
        if (st === 4 || st === 12) { P.put(o + st, 0.75, D.SN, 120, 0, 1 | SEQ_ACCENT, 9); P.put(o + st, 0.75, D.CP, 110, 0, 1, 8); }
        if (st % 4 === 2) P.put(o + st, 0.5, st === 14 ? D.OH : D.HH, 100, 0, 1, 7);
        else if (st % 2 === 0) P.put(o + st, 0.5, D.HH, 70, 0, 1, 5);
        else if (R.chance(dn * 0.5)) P.put(o + st, 0.5, D.HH, 45, 0, 1, 2);
        if (last && st >= 12) P.put(o + st, 0.75, st >= 14 ? D.TL : D.SN, 80 + (st - 12) * 12, C_FILL, st === 15 ? 2 : 1, 6);
      }
    }
    return P;
  }
};
/* the chords: a progression (degrees), the stack, the rhythm (hits as [step, length] in the chord's span) */
const G_PAD = {
  eclats(R, s, sc, root) { return { prog: R.pickOf([[0, 5], [0, 3], [5, 3, 0, 4]]), stack: R.pickOf([[0, 2, 4, 6], [0, 4, 6, 8], [0, 2, 6, 8]]), hits: span => [[0, span]], vel: 72, extra: 0.3 }; },
  velours(R, s) { const rh = R.pickOf([[0, 3, 6], [3, 6, 11], [0, 6, 10, 13], [2, 5, 10]]); return { prog: R.pickOf([[0, 3], [0, 5], [3, 4], [0, 3, 5, 4]]), stack: [0, 2, 4, 6], hits: span => rh.filter(h => h < span).map(h => [h, R.chance(0.6) ? 1 : 2]), vel: 92, per: 8, rh16: rh }; },
  abysse(R, s) { const stab = R.chance(0.6); return { prog: R.pickOf([[0], [0, 5], [0, 6]]), stack: [0, 2, 4, 8], hits: span => stab ? [...Array(Math.ceil(span / 16))].flatMap((_, b) => [3, 11, ...(R.chance(0.4) ? [6] : [])].map(h => [b * 16 + h, 1])).filter(([h]) => h < span) : [[0, span]], vel: stab ? 74 : 60, cond: stab ? () => R.pickOf([0, 0, cAB(1, 2), cPct(70)]) : null }; },
  neon(R, s) { const pump = R.chance(0.5); return { prog: [0, 5, 2, 6], stack: [0, 2, 4], hits: span => pump ? [...Array(Math.ceil(span / 2))].map((_, i) => [i * 2, 1.5]) : [[0, span]], vel: 94 }; }
};
function genPad(g, R, s, sc, root, bus) {
  const P = genPat(s), c = G_PAD[g.id](R, s, sc, root);
  const nch = c.per ? Math.max(1, Math.round(s / c.per)) : Math.min(c.prog.length, Math.max(1, s / 8)), span = Math.floor(s / nch);
  let prev = 64;
  for (let k = 0; k < nch; k++) {
    const deg = c.prog[k % c.prog.length], ch = gChord(sc, root, deg, c.stack, prev); prev = ch.centre;
    const first = k * span, last = k === nch - 1 ? s : first + span, rt = gDeg(sc, 36 + root, deg);
    for (let st = first; st < last; st++) bus.root[st] = rt;
    for (const [h, len] of c.hits(last - first)) for (const n of ch.notes) P.put(first + h, Math.min(len, last - first - h) - 0.1, n, h ? c.vel - 8 : c.vel, c.cond ? c.cond() : 0, 1, 8 - (h ? 1 : 0));
    if (c.extra && R.chance(c.extra)) P.put(first + 2 + R.ri(Math.max(1, last - first - 3)), 1, gDeg(sc, 72 + root, R.pickOf([0, 2, 4, 6])), 64, cPct(50), 1, 2);
  }
  bus.pad = true;
  return P;
}
const G_BASS = {
  eclats(R, s, sc, root, bus, dn) {
    const P = genPat(s), mot = [...Array(8)].map(() => ({ on: R.chance(0.45 + dn * 0.35), d: R.ri(10) - 3, up: R.chance(0.25), sl: R.chance(0.25), ac: R.chance(0.3), half: R.chance(0.25) }));
    for (let st = 0; st < s; st++) {
      let m = mot[st % 8]; if (st >= 8 && R.chance(0.2)) m = { ...m, d: R.ri(10) - 3, on: !m.on || R.chance(0.6) };
      if (!m.on && st % 8) continue;
      let n = bus.root[st] >= 0 && st % 8 === 0 ? bus.root[st] : gDeg(sc, 36 + root, m.d);
      if (m.up) n += 12; if (R.chance(0.08)) n += R.chance(0.5) ? 1 : -1;     /* (a chromatic passing note) */
      P.put(st, m.half ? 0.5 : m.sl ? 1 : 0.75, fold(n, 28, 62), m.ac ? 120 : 92, 0, 1 | (m.sl ? SEQ_SLIDE : 0) | (m.ac ? SEQ_ACCENT : 0), st % 8 ? 5 : 8);
    }
    return P;
  },
  velours(R, s, sc, root, bus, dn) {
    const P = genPat(s), rh = R.pickOf([[0, 3, 6, 10, 11], [0, 3, 7, 10, 14], [0, 6, 8, 11, 14], [0, 2, 6, 10, 13]]);
    for (let b = 0; b < s / 16; b++) for (const h of rh) {
      const st = b * 16 + h, rt = bus.root[st] >= 0 ? bus.root[st] : 36 + root;
      if (h && !R.chance(0.6 + dn * 0.35)) continue;
      const w = R.r(), n = w < 0.6 ? rt : w < 0.8 ? rt + 12 : gStep(sc, root, rt, R.pickOf([2, 4, -1]));
      const sl = R.chance(0.2); P.put(st, sl ? 2 : R.pickOf([1, 1.5, 2]), fold(n, 28, 60), h ? 96 : 110, 0, 1 | (sl ? SEQ_SLIDE : 0), h ? 6 : 8);
    }
    return P;
  },
  abysse(R, s, sc, root, bus, dn) {
    const P = genPat(s), beat = R.pickOf([[1, 2, 3], [2, 3], [2], [1, 3], [2, 3]]), fifth = R.chance(0.3);
    for (let st = 0; st < s; st++) {
      const q = st % 4; if (!beat.includes(q) || bus.kick.has(st)) continue;
      const rt = bus.root[st] >= 0 ? bus.root[st] : 36 + root, turn = st % 16 >= 12 && st >= s - 16 && R.chance(0.5);
      const n = turn ? gStep(sc, root, rt, R.pickOf([4, 6, -2])) : fifth && q === 3 ? gStep(sc, root, rt, 4) : rt;
      P.put(st, 0.5, fold(n, 28, 55), q === 2 ? 112 : 88, 0, 1 | (q === 2 ? SEQ_ACCENT : 0) | (R.chance(0.04) ? SEQ_SLIDE : 0), 7);
    }
    return P;
  },
  neon(R, s, sc, root, bus, dn) {
    const P = genPat(s), oct = R.chance(0.6);
    for (let st = 0; st < s; st += oct ? 2 : 1) {
      const rt = bus.root[st] >= 0 ? bus.root[st] : 36 + root, hi = oct && (st / 2) % 2 === 1;
      if (!oct && st % 4 === 3 && !R.chance(0.5 + dn * 0.4)) continue;
      P.put(st, oct ? 1.5 : 0.75, fold(rt, 28, 52) + (hi ? 12 : 0), st % 4 === 0 ? 122 : 98, 0, 1 | (st % 4 === 0 ? SEQ_ACCENT : 0), 7);
    }
    return P;
  }
};
const G_CHOP = {
  eclats(R, s, bus, dn) { const P = genPat(s); for (let st = 0; st < s; st++) if (R.chance(0.25 + dn * 0.35)) P.put(st, 1, 60 + R.ri(16), 90 + R.ri(30), R.chance(0.25) ? cPct(50) : 0, R.chance(0.35 + (bus.hat.has(st) ? 0.15 : 0)) ? 2 + R.ri(3) : 1, 5); return P; },
  velours(R, s, bus, dn) { const P = genPat(s), at = R.pickOf([[2, 5, 7, 11, 14], [3, 6, 9, 14], [1, 5, 8, 13]]); let k = 0;
    for (let b = 0; b < s / 16; b++) for (const h of at) if (R.chance(0.55 + dn * 0.4)) P.put(b * 16 + h, R.pickOf([1, 2]), 60 + (k++ % 8), 100, 0, R.chance(0.15) ? 2 : 1, 5); return P; },
  abysse(R, s, bus, dn) { const P = genPat(s), [hits, len, rot] = R.pickOf([[3, 16, 2], [5, 16, 0], [3, 8, 1]]);
    for (let st = 0; st < s; st++) if (((st + rot) * hits) % len < hits) P.put(st, 2, 60 + R.ri(4), 85, R.pickOf([0, cAB(1, 2), cAB(2, 2), cPct(60)]), 1, 5); return P; },
  neon(R, s, bus, dn) { const P = genPat(s);
    for (let st = 0; st < s; st += 2) { const end = st % 32 >= 28; if (!end && !R.chance(0.4 + dn * 0.5)) continue; P.put(st, 2, 60 + (st / 2) % 8, end ? 115 : 95, end ? cAB(2, 2) : 0, end ? 4 : 1, end ? 7 : 5); } return P; }
};
/* the bus as a pattern already on the FM-1 leaves it (a track not ticked still leads the others) */
function genBusFrom(bus, t, P, s) {
  if (t === GT.D) { for (const n of P.notes) { const st = Math.round(n.at / 96) % s; if (n.note <= 1) bus.kick.add(st); if (n.note === 4 || n.note === 5) bus.hat.add(st); if (n.rat & SEQ_ACCENT) bus.acc.add(st); } bus.drums = P.notes.length > 0; }
  if (t === GT.P && P.notes.length) { let rt = -1; for (let st = 0; st < s; st++) { const here = P.notes.filter(n => Math.round(n.at / 96) === st); if (here.length) rt = 36 + Math.min(...here.map(n => n.note)) % 12; bus.root[st] = rt; } bus.pad = true; }
}
/* the four patterns of genre g: { [track]: notes }, for the tracks in `which` (the others read from `have`) */
function genRender(g, o) {
  const s = o.steps, dn = o.dens / 100, bus = genBus(s), out = {}, seedOf = t => (o.seed * 7919 + (o.tseed[t] || 0) * 104729 + t * 31) >>> 0;
  const order = [GT.D, GT.P, GT.B, GT.S];
  for (const t of order) {
    if (!o.which.includes(t)) { if (o.have && o.have[t]) genBusFrom(bus, t, o.have[t], s); continue; }
    const R = genRng(seedOf(t));
    let P;
    if (t === GT.D) { P = G_DRUMS[g.id](R, s, dn); for (const n of P.notes) { const st = n.at / 96; if (n.note <= 1) bus.kick.add(st); if (n.note === D.HH || n.note === D.OH) bus.hat.add(st); if (n.rat & SEQ_ACCENT) bus.acc.add(st); } bus.drums = true; }
    else if (t === GT.P) P = genPad(g, R, s, o.scale, o.root, bus);
    else if (t === GT.B) P = G_BASS[g.id](R, s, o.scale, o.root, bus, dn);
    else P = G_CHOP[g.id](R, s, bus, dn);
    out[t] = P.done();
  }
  return out;
}

/* ---- the page ---- */
const GEN = { g: 0, root: GENRES[0].root, scale: GENRES[0].scale, steps: 32, dens: 50, seed: 1, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3], pt: 255, tempo: true, undo: null, el: null };
try { const k = JSON.parse(localStorage.getItem('love.gen') || 'null'); if (k) Object.assign(GEN, k, { undo: null, el: null }); } catch (e) {}
const genKeep = () => { try { const { undo, el: e, ...k } = GEN; localStorage.setItem('love.gen', JSON.stringify(k)); } catch (e) {} };
async function genGo(only) {
  const g = GENRES[GEN.g], which = only !== undefined ? [only] : GEN.which;
  if (!which.length) return;
  const have = {}, pts = {};
  for (const t of SHOWN) { have[t] = await patRead(t, GEN.pt); pts[t] = have[t].pt; }
  GEN.undo = which.map(t => ({ t, pt: pts[t], steps: have[t].steps, notes: have[t].notes }));
  const out = genRender(g, { steps: GEN.steps, dens: GEN.dens, root: GEN.root, scale: GEN.scale, seed: GEN.seed, tseed: GEN.tseed, which, have });
  for (const t of which) await patWrite(t, pts[t], GEN.steps, out[t]);
  if (GEN.tempo && only === undefined) { const v = g.bpm * 10; await live(13, v & 255, v >> 8, 255); await live(13, 0, 0, g.swing); }
  log(L('genDone').replace('{g}', g.name).replace('{s}', GEN.seed + (only !== undefined ? '.' + GEN.tseed[only] : '')), 'ok');
  drawGenUndo();
  return out;
}
async function genUndo() {
  if (!GEN.undo) return;
  for (const u of GEN.undo) await patWrite(u.t, u.pt, u.steps, u.notes);
  GEN.undo = null; log(L('genBack'), 'ok'); drawGenUndo();
}
function drawGenUndo() { if (GEN.undoB) GEN.undoB.disabled = !GEN.undo; }
const genRun = f => async () => { try { await f(); } catch (e) { fail(e); } };
function drawGen() {
  const P = $('tab_gen'); P.innerHTML = '';
  const c = card(P, L('genTitle'), '', L('genHelp'), 'wide');
  const gl = el('div', 'genres'); gl.style.cssText = 'display:grid;grid-template-columns:repeat(auto-fill,minmax(210px,1fr));gap:8px;margin-bottom:12px';
  GENRES.forEach((g, i) => {
    const b = el('div', 'genre' + (i === GEN.g ? ' on' : '')); b.dataset.g = g.id;
    b.style.cssText = 'cursor:pointer;border:1px solid ' + (i === GEN.g ? 'var(--acc)' : 'var(--line)') + ';border-radius:8px;padding:10px;background:' + (i === GEN.g ? 'var(--panel2)' : 'var(--bg2)');
    const h = el('div', '', g.name); h.style.cssText = 'font-family:var(--head);font-weight:800;font-size:24px;letter-spacing:.03em;color:' + (i === GEN.g ? 'var(--acc)' : 'var(--ink)');
    b.append(h, el('div', 'dim', L('genAbout')[i]), el('div', 'dim', g.bpm + ' BPM · ' + NOTE_NAMES[g.root] + ' ' + L('scales')[g.scale]));
    b.children[1].style.fontSize = '12.5px'; b.children[2].style.cssText = 'font-size:11px;margin-top:6px';
    b.onclick = () => { GEN.g = i; GEN.root = g.root; GEN.scale = g.scale; GEN.steps = g.steps; genKeep(); drawGen(); };
    gl.appendChild(b);
  });
  c.appendChild(gl);
  const row = el('div', 'tools');
  const rs = select(NOTE_NAMES.map((n, i) => [i, n]), GEN.root, v => { GEN.root = +v; genKeep(); });
  const ss = select(L('scales').map((n, i) => [i, n]), GEN.scale, v => { GEN.scale = +v; genKeep(); });
  const st = select([[16, '16'], [32, '32'], [64, '64']], GEN.steps, v => { GEN.steps = +v; genKeep(); });
  const dn = el('input'); dn.type = 'range'; dn.min = 0; dn.max = 100; dn.value = GEN.dens; dn.oninput = () => { GEN.dens = +dn.value; genKeep(); };
  const pt = select([[255, L('playing')], ...[...Array(8)].map((_, i) => [i, L('pat') + (i + 1)])], GEN.pt, v => { GEN.pt = +v; genKeep(); });
  const tl = el('label', 'dim'), tc = el('input'); tc.type = 'checkbox'; tc.checked = GEN.tempo; tc.onchange = () => { GEN.tempo = tc.checked; genKeep(); }; tl.append(tc, ' ' + L('genTempo'));
  row.append(el('span', 'dim', L('genKey')), rs, ss, el('span', 'dim', L('genSteps')), st, el('span', 'dim', L('genDens')), dn, el('span', 'dim', L('genTo')), pt, tl);
  c.appendChild(row);
  const tr = el('div', 'tools'); tr.append(el('span', 'dim', L('genTracks')));
  for (const t of SHOWN) {
    const on = GEN.which.includes(t), b = button(trkName(t), () => { GEN.which = on ? GEN.which.filter(x => x !== t) : [...GEN.which, t].sort(); genKeep(); drawGen(); }, on ? 'on' : '');
    b.style.borderColor = TCOL[t]; if (on) { b.style.background = TCOL[t]; b.style.color = '#0A0A0C'; }
    tr.append(b, button('🎲', genRun(async () => { GEN.tseed[t] = (GEN.tseed[t] || 0) + 1; genKeep(); await genGo(t); }), 'sm', L('genSeed') + ' · ' + trkName(t)));
  }
  c.appendChild(tr);
  const go = el('div', 'tools');
  const sd = el('input', 'num'); sd.type = 'number'; sd.min = 1; sd.max = 99999; sd.value = GEN.seed; sd.onchange = () => { GEN.seed = clamp(+sd.value || 1, 1, 99999); genKeep(); };
  GEN.undoB = button(L('genUndo'), genRun(genUndo), 'sm');
  const gb = button(L('genGo'), genRun(() => genGo()), 'pri', '', 'gen.go'); gb.id = 'b_gen';
  go.append(gb, button('🎲', genRun(async () => { GEN.seed = 1 + Math.floor(Math.random() * 99999); GEN.tseed = [0, 0, 0, 0]; sd.value = GEN.seed; genKeep(); await genGo(); }), '', L('genSeed')),
    el('span', 'dim', L('genSeed')), sd, GEN.undoB);
  c.appendChild(go); drawGenUndo();
}
