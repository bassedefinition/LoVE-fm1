/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup: "les générateurs MIDI sont très mid, on peut faire beaucoup mieux") GENERATORS: eight genres that write
 * the 4 tracks' patterns at once, in the key chosen, played as a band plays:
 *  - phrases, not dice: each track rolls ONE bar (its motif), the next bars repeat it with variations (A A' A B), the
 *    fill comes at the end of the phrase, every 4 bars whatever the length (a condition A:B on 16 or 32 steps);
 *  - the drums from weighted grids per genre (a digit a step: how likely AND how loud, so the ghosts are soft), the
 *    groove of the genre (late snares in boom bap, laid back hats), humanised (a few ticks, a few velocity points);
 *  - real chords: a progression of the genre, its colour (7ths, 9ths, sus, quartal, dub), voice-led (the inversion
 *    that moves least), strummed where the genre does, in the genre's rhythm (stabs, pumps, dub echoes, pads);
 *  - the bass on the chord under it (root, octave, fifth, 7th), around the kick, with slides, accents and an
 *    approach note into the next chord; in ACIDE a real 303 line (a motif that mutates);
 *  - DUST: slices (a break rearranged, chops) or a melody in the key (call and response over the chords).
 * Written here as ordinary notes: they stay editable in the sequencer, ↶ puts back what was there, ▶ plays the take
 * in the browser before it goes to the FM-1. The same take number gives the same patterns.
 * A note: { at (ticks, 96 a step), len, note, vel, cond (0 always, 1 FILL, 0x4n n*10 %, 0x80|B<<3|A-1 A:B), rat (the
 * repeats, |SEQ_SLIDE |SEQ_ACCENT) }; drums: the pad (0 KICK .. 15 BELL, core.js PADS). At most 128 a pattern. */
words({
  tab_gen: 'Generators', genTitle: 'Generators: a genre on the 4 tracks', genHelp: 'Choose a genre, a key, the tracks: ▶ listens to the take here, GENERATE writes its patterns on the FM-1 (the one playing, or the one chosen). The tracks not ticked are kept, and still lead the others (the bass follows your chords and your kick).\nVARIATION: how much the bars differ from the first one. GROOVE: the human feel (timing, velocity). 🎲 a new take of the same genre (or only one track\'s): drawn at once, heard with ▶, written with GENERATE. ↶ puts back the patterns as they were. Everything stays editable in Sequencer.',
  genGenre: 'Genre', genKey: 'Key', genTracks: 'Tracks', genSteps: 'steps', genDens: 'density', genVar: 'variation', genHum: 'groove', genTempo: 'its tempo and swing', genGo: 'GENERATE',
  genUndo: '↶ as before', genSeed: 'take', genDone: 'Generated: {g}, take {s}', genBack: 'Patterns put back', genTo: 'into',
  genPlay: '▶ LISTEN', genStop: '■ STOP', genDust: 'DUST', genDustM: ['slices', 'melody'],
  scales: ['minor', 'dorian', 'phrygian', 'major', 'harmonic minor', 'lydian'],
  genAbout: ['IDM, drill\'n\'bass: broken breaks that mutate, ratchets, a bass that jumps octaves, quartal and 9th chords.',
    'UK garage, 2-step: the kick skips the 3, swung hats, rimshots, minor 7th organ stabs, a rolling bass.',
    'Deep techno, dub: four on the floor, dub chords with their echoes, a bass between the kicks, metal that comes and goes.',
    'French touch, outrun: i-VI-III-VII, an octave bass that pumps, big claps, fills at the end of the line.',
    'Acid house and techno: a 303 line that mutates (slides, accents, octaves), open hats on the off-beat, rare stabs.',
    'Jungle, drum\'n\'bass: two-step and amen breaks with ghosts, a long sub that glides, dark 9th pads, a chopped break.',
    'Lo-fi hip-hop, boom bap: lazy snare, swung hats, strummed jazz chords (ii-V-I), a walking bass.',
    'Hardcore, gabber: a kick on every beat, rumble bass after the kicks, hoover stabs, kick rolls in the fills.']
}, {
  tab_gen: 'Générateurs', genTitle: 'Générateurs : un genre sur les 4 pistes', genHelp: 'Choisis un genre, une tonalité, les pistes : ▶ écoute la prise ici, GÉNÉRER écrit ses patterns sur le FM-1 (celui qui joue, ou celui choisi). Les pistes non cochées sont gardées, et guident quand même les autres (la basse suit tes accords et ton kick).\nVARIATION : combien les mesures s\'écartent de la première. GROOVE : le jeu humain (placement, vélocité). 🎲 une autre prise du même genre (ou d\'une seule piste) : dessinée tout de suite, écoutée avec ▶, écrite avec GÉNÉRER. ↶ remet les patterns comme avant. Tout reste modifiable dans Séquenceur.',
  genGenre: 'Genre', genKey: 'Tonalité', genTracks: 'Pistes', genSteps: 'pas', genDens: 'densité', genVar: 'variation', genHum: 'groove', genTempo: 'son tempo et son swing', genGo: 'GÉNÉRER',
  genUndo: '↶ comme avant', genSeed: 'prise', genDone: 'Généré : {g}, prise {s}', genBack: 'Patterns remis', genTo: 'dans',
  genPlay: '▶ ÉCOUTER', genStop: '■ STOP', genDust: 'DUST', genDustM: ['tranches', 'mélodie'],
  scales: ['mineur', 'dorien', 'phrygien', 'majeur', 'mineur harmonique', 'lydien'],
  genAbout: ['IDM, drill\'n\'bass : breaks cassés qui mutent, ratchets, une basse qui saute d\'octave, accords en quartes et 9e.',
    'UK garage, 2-step : le kick saute le 3, charleys swingués, rimshots, stabs d\'orgue en 7e mineure, une basse qui roule.',
    'Deep techno, dub : quatre temps au kick, accords dub et leurs échos, une basse entre les kicks, du métal qui va et vient.',
    'French touch, outrun : i-VI-III-VII, une basse en octaves qui pompe, gros claps, des fills en fin de ligne.',
    'Acid house et techno : une ligne 303 qui mute (slides, accents, octaves), open hats à contretemps, stabs rares.',
    'Jungle, drum\'n\'bass : breaks two-step et amen avec ghosts, une sub longue qui glisse, pads sombres en 9e, un break découpé.',
    'Lo-fi hip-hop, boom bap : caisse claire paresseuse, charleys swingués, accords jazz grattés (ii-V-I), une basse qui marche.',
    'Hardcore, gabber : un kick sur chaque temps, basse rumble après les kicks, stabs hoover, roulements de kick dans les fills.']
});
const GEN_SCALES = [[0, 2, 3, 5, 7, 8, 10], [0, 2, 3, 5, 7, 9, 10], [0, 1, 3, 5, 7, 8, 10], [0, 2, 4, 5, 7, 9, 11], [0, 2, 3, 5, 7, 8, 11], [0, 2, 4, 6, 7, 9, 11]];
const NOTE_NAMES = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'];
const GT = { S: 0, P: 1, B: 2, D: 3 };                    /* the tracks inside (core.js): SAMPLE PAD BASS DRUMS */
const D = { K: 0, K2: 1, SN: 2, CP: 3, HH: 4, OH: 5, PH: 6, RIM: 7, SN2: 8, TL: 9, TH: 10, CR: 11, RD: 12, SH: 13, CG: 14, BL: 15 };
const C_FILL = 1, cPct = p => 0x40 | clamp(Math.round(p / 10), 1, 9), cAB = (a, b) => 0x80 | b << 3 | (a - 1);

/* a seeded random (mulberry32): r() 0..1, ri(n) 0..n-1, chance(p) p in 0..1, pickOf(list), wpick({item: weight}) */
function genRng(seed) {
  let a = seed >>> 0;
  const r = () => { a = (a + 0x6D2B79F5) >>> 0; let t = a; t = Math.imul(t ^ t >>> 15, t | 1); t ^= t + Math.imul(t ^ t >>> 7, t | 61); return ((t ^ t >>> 14) >>> 0) / 4294967296; };
  return { r, ri: n => Math.floor(r() * n), chance: p => r() < p, pickOf: l => l[Math.floor(r() * l.length)],
    wpick: w => { const k = Object.keys(w); let x = r() * k.reduce((s, i) => s + w[i], 0); for (const i of k) if ((x -= w[i]) < 0) return i; return k[0]; } };
}
/* the scale's degree d (any integer) from base: a MIDI note */
const gDeg = (sc, base, d) => { const s = GEN_SCALES[sc], o = Math.floor(d / s.length); return base + 12 * o + s[((d % s.length) + s.length) % s.length]; };
/* n moved k steps along the key's scale (n not in it: the nearest degree) */
const gStep = (sc, root, n, k) => { let best = 0, bd = 99; for (let d = -14; d < 70; d++) { const x = Math.abs(gDeg(sc, root, d) - n); if (x < bd) { bd = x; best = d; } } return gDeg(sc, root, best + k); };
const fold = (n, lo, hi) => { while (n > hi) n -= 12; while (n < lo) n += 12; return n; };

/* a pattern being written: notes with a priority (what goes first when there are more than 128); nud: ticks early/late */
function genPat(steps) {
  const notes = [];
  return {
    notes, steps,
    put(step, len, note, vel, cond = 0, rat = 1, prio = 5, nud = 0) {
      if (step < 0 || step >= steps) return;
      notes.push({ at: clamp(Math.round(step * 96 + nud), 0, steps * 96 - 1), len: Math.max(12, Math.round(len * 96)), note: note & 127, vel: clamp(Math.round(vel), 1, 127), cond, rat, prio });
    },
    done() {
      notes.sort((a, b) => b.prio - a.prio || a.at - b.at);
      const keep = notes.slice(0, 128).map(({ prio, ...n }) => n);
      return keep.sort((a, b) => a.at - b.at || a.note - b.note);
    }
  };
}
/* the phrase: what bar b of n is (A the motif, V a variation of it, B the bar with the fill), and the condition that
 * puts the fill (and the crash) once every 4 bars: 16 steps 4:4, 32 steps 2:2, 64 steps always (its last bar) */
const gForm = n => n >= 4 ? ['A', 'V', 'A', 'B', 'A', 'V', 'A', 'B'].slice(0, n) : n === 2 ? ['A', 'B'] : ['B'];
const gFillCond = n => n >= 4 ? 0 : n === 2 ? cAB(2, 2) : cAB(4, 4);
const gCrashCond = n => n >= 4 ? 0 : n === 2 ? cAB(1, 2) : cAB(1, 4);

/* ---- the genres ----
 * drums: kits to pick from, each lanes [pad, 16 digits (0 never, 9 always; the digit is also the loudness), vel low,
 *   vel high, {rat: chance of a ratchet, nud: ticks late, mut: how much it varies, cnd: chance of a % condition}];
 *   fills: the kinds of fill; crash: a crash on the phrase's first beat.
 * pad: progs (scale degrees), stacks (the chord's colour, degrees above), span (steps a chord), rhythm, strum (ticks).
 * bass / dust: the style of line. */
const GENRES = [
  { id: 'eclats', name: 'ÉCLATS', bpm: 168, swing: 0, root: 2, scale: 1, steps: 32, mut: 0.55,
    drums: [[[D.K, '9000002090000300', 100, 124], [D.SN, '0000902000009010', 40, 118, { rat: 0.15 }], [D.HH, '7575757575757575', 45, 100, { rat: 0.3, cnd: 0.2 }],
      [D.RIM, '0010000300100003', 60, 100, { rat: 0.4 }], [D.K2, '0000000000000040', 70, 100]],
    [[D.K, '9000000900200000', 100, 124], [D.SN, '0000900000009000', 100, 120], [D.SN, '0201002001020100', 35, 70, { rat: 0.3 }],
      [D.HH, '9393939393939393', 45, 100, { rat: 0.35 }], [D.TL, '0000000000000300', 70, 100], [D.BL, '0003000000030000', 60, 90, { cnd: 0.5 }]]],
    fills: ['stutter', 'roll', 'toms'], pad: { progs: [[0, 5], [0, 3], [5, 3, 0, 4], [0, 6, 5, 3]], stacks: [[0, 2, 4, 6, 8], [0, 3, 6, 9], [0, 1, 4, 6]], span: 16, rhythm: 'swell', vel: 70 },
    bass: 'jump', dust: 'glitch' },
  { id: 'velours', name: 'VELOURS', bpm: 132, swing: 55, root: 5, scale: 0, steps: 32, mut: 0.3,
    drums: [[[D.K, '9000000000900000', 110, 124], [D.K, '0000000400000003', 70, 90], [D.CP, '0000900000009000', 112, 120], [D.SN, '0000000000005000', 70, 85],
      [D.HH, '0090009000900090', 90, 104], [D.HH, '3030303030303030', 40, 62], [D.OH, '0000000000000040', 80, 95], [D.RIM, '0005000500050005', 70, 92, { cnd: 0.3 }], [D.SH, '1111111111111111', 30, 45]],
    [[D.K, '9000000000090000', 110, 124], [D.K, '0000000300000400', 70, 90], [D.CP, '0000900000009000', 112, 120], [D.HH, '0090009000900090', 90, 104],
      [D.HH, '4040404040404040', 40, 62, { rat: 0.08 }], [D.RIM, '0004000400400004', 70, 92], [D.CG, '0000000030000003', 60, 85]]],
    fills: ['roll', 'toms'], pad: { progs: [[0, 3], [0, 5], [3, 4], [0, 3, 5, 4], [5, 3]], stacks: [[0, 2, 4, 6], [0, 2, 4, 6, 8]], span: 8, rhythm: 'stab', vel: 92 },
    bass: 'roll', dust: 'stab' },
  { id: 'abysse', name: 'ABYSSE', bpm: 124, swing: 8, root: 7, scale: 2, steps: 32, mut: 0.25,
    drums: [[[D.K, '9000900090009000', 118, 124], [D.OH, '0090009000900090', 85, 96], [D.HH, '3535353535353535', 45, 70, { cnd: 0.3 }], [D.CP, '0000700000007000', 90, 104],
      [D.RIM, '0003000200030020', 70, 95, { cnd: 0.4 }], [D.SH, '2222222222222222', 30, 50]],
    [[D.K, '9000900090009000', 118, 124], [D.K2, '0000000000000030', 60, 75], [D.OH, '0090009000900090', 85, 96], [D.SN2, '0000000400040000', 70, 95, { rat: 0.2 }],
      [D.TL, '0010000000100100', 70, 95, { cnd: 0.3 }], [D.HH, '5050505050505050', 45, 70]]],
    fills: ['hat', 'roll'], pad: { progs: [[0], [0, 5], [0, 6], [0, 3]], stacks: [[0, 2, 4, 8], [0, 4, 6, 9]], span: 32, rhythm: 'dub', vel: 76 },
    bass: 'offbeat', dust: 'stab' },
  { id: 'neon', name: 'NÉON', bpm: 118, swing: 0, root: 4, scale: 0, steps: 32, mut: 0.2, crash: true,
    drums: [[[D.K, '9000900090009000', 120, 126], [D.SN, '0000900000009000', 116, 122], [D.CP, '0000800000008000', 100, 112], [D.HH, '6090609060906000', 60, 100],
      [D.HH, '0101010101010101', 40, 50], [D.OH, '0000000000000090', 90, 100]]],
    fills: ['roll', 'toms'], pad: { progs: [[0, 5, 2, 6], [0, 5, 3, 4], [0, 3, 5, 6]], stacks: [[0, 2, 4, 7]], span: 8, rhythm: 'pump', vel: 94 },
    bass: 'octave', dust: 'stab' },
  { id: 'acide', name: 'ACIDE', bpm: 130, swing: 10, root: 9, scale: 0, steps: 32, mut: 0.3, crash: true,
    drums: [[[D.K, '9000900090009000', 120, 126], [D.OH, '0090009000900090', 88, 100], [D.HH, '7474747474747474', 50, 92], [D.CP, '0000900000009000', 104, 116],
      [D.RIM, '0000000300000030', 70, 92], [D.SH, '2222222222222222', 30, 45]],
    [[D.K, '9000900090009000', 120, 126], [D.OH, '0090009000900090', 88, 100], [D.HH, '5050505050505050', 50, 80], [D.CP, '0000900000009000', 104, 116],
      [D.TL, '0000003000000300', 70, 95], [D.CG, '0300000003000000', 60, 85, { cnd: 0.3 }]]],
    fills: ['roll', 'hat'], pad: { progs: [[0], [0, 6], [0, 5]], stacks: [[0, 4, 7], [0, 2, 4]], span: 32, rhythm: 'rare', vel: 76 },
    bass: 'acid', dust: 'stab' },
  { id: 'jungle', name: 'JUNGLE', bpm: 172, swing: 5, root: 0, scale: 0, steps: 32, mut: 0.4,
    drums: [[[D.K, '9000000000900000', 110, 124], [D.K, '0000000000030000', 80, 100], [D.SN, '0000900000009000', 112, 122], [D.SN, '0002001020000201', 35, 60, { rat: 0.25, nud: -3 }],
      [D.HH, '6363636363636363', 45, 90, { rat: 0.1 }]],
    [[D.K, '9090000000990000', 100, 124], [D.SN, '0000900606009006', 60, 120, { rat: 0.15 }], [D.HH, '7777777777777777', 45, 85, { rat: 0.12 }], [D.RD, '0000000500000005', 60, 80]]],
    fills: ['stutter', 'roll'], pad: { progs: [[0, 5], [0, 3], [0, 6, 5], [0, 2]], stacks: [[0, 2, 4, 6, 8]], span: 32, rhythm: 'pad', vel: 66, strum: 3 },
    bass: 'sub', dust: 'break' },
  { id: 'brume', name: 'BRUME', bpm: 86, swing: 58, root: 2, scale: 1, steps: 32, mut: 0.25,
    drums: [[[D.K, '9000000300900000', 104, 120], [D.K, '0000000000000300', 70, 90], [D.SN, '0000900000009000', 104, 118, { nud: 7 }], [D.SN, '0000000200000002', 30, 50, { nud: 4 }],
      [D.HH, '7050705070507050', 55, 88, { nud: 3 }], [D.RIM, '0000000000000300', 60, 80, { nud: 5 }], [D.SH, '0303030303030303', 30, 45, { nud: 6 }]]],
    fills: ['toms'], pad: { progs: [[1, 4, 0], [0, 5, 1, 4], [3, 2, 1, 0], [0, 3]], stacks: [[0, 2, 4, 6, 8], [0, 2, 4, 6]], span: 16, rhythm: 'comp', vel: 78, strum: 6 },
    bass: 'walk', dust: 'break' },
  { id: 'marteau', name: 'MARTEAU', bpm: 180, swing: 0, root: 1, scale: 4, steps: 32, mut: 0.2, crash: true,
    drums: [[[D.K, '9000900090009000', 124, 127], [D.OH, '0090009000900090', 80, 95], [D.CP, '0000600000006000', 95, 110], [D.HH, '0303030303030303', 40, 60]]],
    fills: ['stutter', 'kicks'], pad: { progs: [[0, 5], [0, 6, 5, 4], [0, 3]], stacks: [[0, 4, 7], [0, 2, 4]], span: 16, rhythm: 'hoover', vel: 88 },
    bass: 'rumble', dust: 'stab' }
];
/* the bus: what one track leaves the next (kick, snare, hats, accents: steps; root: the chord's root a step (MIDI
 * 36..47 + its octave) or -1; next: the next chord's root) */
const genBus = steps => ({ kick: new Set(), snare: new Set(), hat: new Set(), acc: new Set(), root: Array(steps).fill(-1), next: Array(steps).fill(-1), drums: false, pad: false });

/* ---- drums ---- */
const gProb = (d, dn) => d >= 9 ? 1 : d <= 0 ? 0 : Math.pow(d / 9, 1.6 - dn * 1.2);
function genFill(kind, R, from) {
  const f = [];
  if (kind === 'roll') for (let st = from; st < 16; st++) f.push([st, D.SN, 55 + (st - from) * 60 / (16 - from), st === 15 ? 3 : R.chance(0.35) ? 2 : 1]);
  else if (kind === 'toms') { f.push([from, D.SN, 100, 1]); for (let st = from + 1; st < 16; st++) f.push([st, st < from + 3 ? D.TH : D.TL, 90 + (st - from) * 6, st === 15 && R.chance(0.5) ? 2 : 1]); }
  else if (kind === 'stutter') for (let st = from; st < 16; st++) f.push([st, (st - from) % 2 ? D.SN : D.K, 95 + (st - from) * 6, 2 + R.ri(3)]);
  else if (kind === 'kicks') for (let st = from; st < 16; st++) f.push([st, D.K, 110 + (st - from) * 4, st >= 14 ? 4 : 2]);
  else if (kind === 'hat') f.push([12, D.HH, 90, 3], [13, D.HH, 80, 2], [14, D.OH, 104, 1], [15, D.SN, 100, 4]);
  return f;
}
function genDrums(g, R, s, dn, vr, hum) {
  const P = genPat(s), kit = R.pickOf(g.drums), n = s / 16, form = gForm(n), fc = gFillCond(n);
  /* the motif: one bar rolled, each lane's hits */
  const roll = (lane, st) => { const d = +lane[1][st]; return d && R.chance(gProb(d, dn)) ? d : 0; };
  const A = kit.map(l => [...Array(16)].map((_, st) => roll(l, st)));
  const fillKind = R.pickOf(g.fills), fillFrom = n >= 4 && R.chance(0.35) ? 8 : R.chance(0.3) ? 14 : 12;
  for (let b = 0; b < n; b++) {
    const o = b * 16, role = form[b];
    const bar = A.map((row, li) => row.map((d, st) => {
      const raw = +kit[li][1][st], m = (kit[li][4] && kit[li][4].mut) || g.mut;
      if (role === 'A' || raw >= 9 || raw === 0) return d;
      return R.chance(vr * m * (role === 'V' ? 1 : 0.6)) ? roll(kit[li], st) : d;   /* (a variation: some steps rolled again) */
    }));
    const fills = role === 'B' ? genFill(fillKind, R, fillFrom) : [];
    const open = new Set(); kit.forEach((l, li) => { if (l[0] === D.OH) bar[li].forEach((d, st) => { if (d) open.add(st); }); });
    kit.forEach((l, li) => {
      const [pad, , lo, hi, op = {}] = l;
      for (let st = 0; st < 16; st++) {
        const d = bar[li][st]; if (!d) continue;
        if (pad === D.HH && open.has(st)) continue;                                   /* (the open hat chokes the closed one) */
        if (fills.length && fc === 0 && st >= fillFrom && pad !== D.HH && pad !== D.OH && pad !== D.K) continue;   /* (the fill replaces the snares) */
        const kick = pad <= 1, v = lo + (hi - lo) * (d - 1) / 8 + (kick ? 0 : (R.r() - 0.5) * hum * 18);
        const nud = kick ? 0 : (op.nud || 0) + (R.r() - 0.5) * hum * 10;
        const cond = d < 9 && op.cnd && R.chance(op.cnd) ? R.pickOf([cPct(50), cPct(70), cAB(1, 2), cAB(2, 2)]) : 0;
        P.put(o + st, pad === D.OH ? 1.5 : pad === D.HH ? 0.5 : 0.75, pad, v, cond, op.rat && d < 9 && R.chance(op.rat) ? 2 + R.ri(2) : 1, d >= 9 ? 9 : 2 + Math.round(d / 2), st || kick ? nud : 0);
      }
    });
    for (const [st, pad, v, rat] of fills) P.put(o + st, 0.75, pad, v, fc, rat, 6);
    if (g.crash && b === 0) P.put(o, 2, D.CR, 100, gCrashCond(n), 1, 6);
  }
  return P;
}

/* ---- chords: voice-led (of the inversions and octaves, the one that moves least from the last, near the middle) ---- */
function gVoice(sc, root, deg, stack, prev) {
  const base = stack.map(k => gDeg(sc, 48 + root, deg + k)).sort((a, b) => a - b);
  let best = base, bc = 1e9;
  for (let inv = 0; inv < base.length; inv++) for (const sh of [-12, 0, 12]) {
    const c = base.map((x, i) => x + (i < inv ? 12 : 0) + sh).sort((a, b) => a - b);
    if (c[0] < 45 || c[c.length - 1] > 84) continue;
    const mid = c.reduce((a, x) => a + x, 0) / c.length;
    const cost = (prev ? c.reduce((a, x, i) => a + Math.abs(x - prev[Math.min(i, prev.length - 1)]), 0) : 0) + Math.abs(mid - 63) * 0.8;
    if (cost < bc) { bc = cost; best = c; }
  }
  return best;
}
/* the rhythm of the chords in a span: [step, length, velocity offset, condition] */
function gChordHits(kind, R, span, bars) {
  const h = [];
  if (kind === 'swell') { h.push([0, span, 0, 0]); if (span >= 16 && R.chance(0.5)) h.push([span - 4, 3, -14, cPct(50)]); }
  else if (kind === 'stab') { const rh = R.pickOf([[0, 3, 6], [3, 6], [2, 5], [0, 6], [3, 7]]); for (const x of rh) if (x < span) h.push([x, R.chance(0.6) ? 1 : 1.5, x ? -6 : 0, 0]); }
  else if (kind === 'dub') { const at = R.pickOf([[3, 11], [2, 10], [3, 6, 11]]); for (let b = 0; b * 16 < span; b++) for (const x of at) {
    const st = b * 16 + x; if (st >= span) continue; h.push([st, 1, 0, 0]); h.push([st + 3, 1, -22, cPct(70)]); if (R.chance(0.6)) h.push([st + 6, 1, -36, cPct(50)]); } }   /* (the stab and its echoes, softer, by chance) */
  else if (kind === 'pump') { if (R.chance(0.5)) for (let x = 0; x < span; x += 2) h.push([x, 1.5, x % 4 ? -12 : 0, 0]); else { h.push([0, span, 0, 0]); for (let x = 4; x < span; x += 4) h.push([x - 1, 0.5, -24, cPct(60)]); } }
  else if (kind === 'rare') { h.push([0, 1, 0, cAB(1, 2)]); if (R.chance(0.6)) h.push([10, 1, -10, cPct(50)]); }
  else if (kind === 'pad') h.push([0, span, 0, 0]);
  else if (kind === 'comp') { h.push([0, span - 0.5, 0, 0]); if (R.chance(0.6) && span >= 16) h.push([R.pickOf([10, 11, 14]), 2, -16, cPct(70)]); }
  else if (kind === 'hoover') for (let x = 2; x < span; x += 4) h.push([x, 1, x % 8 === 2 ? 0 : -10, 0]);
  return h.filter(([x]) => x < span);
}
function genPad(g, R, s, sc, root, bus, vr, hum) {
  const P = genPat(s), c = g.pad, prog = R.pickOf(c.progs), stack = R.pickOf(c.stacks);
  const span = Math.min(s, Math.max(4, Math.floor(Math.min(c.span, s / prog.length) / 4) * 4)), nch = Math.max(1, Math.round(s / span));
  let prev = null; const hitsA = gChordHits(c.rhythm, R, span, s / 16);
  for (let k = 0; k < nch; k++) {
    const deg = prog[k % prog.length], nx = prog[(k + 1) % prog.length], ch = gVoice(sc, root, deg, stack, prev); prev = ch;
    const first = k * span, last = Math.min(s, first + span), rt = gDeg(sc, 36 + root, deg), nrt = gDeg(sc, 36 + root, nx);
    for (let st = first; st < last; st++) { bus.root[st] = fold(rt, 36, 47); bus.next[st] = fold(nrt, 36, 47); }
    const hits = k && R.chance(vr * 0.5) ? gChordHits(c.rhythm, R, span, s / 16) : hitsA;   /* (the motif, sometimes another) */
    for (const [h, len, dv, cond] of hits) ch.forEach((n, i) => {
      const strum = (c.strum || 0) * i + (R.r() - 0.5) * hum * 6;
      P.put(first + h, Math.max(0.5, Math.min(len, last - first - h) - 0.1), n, c.vel + dv - i * 2 + (R.r() - 0.5) * hum * 10, cond, 1, 8 - (h ? 1 : 0) - (i > 3 ? 2 : 0), h || strum > 0 ? Math.max(0, strum) : 0);
    });
    if (c.rhythm === 'swell' && R.chance(0.4)) P.put(first + 2 + R.ri(Math.max(1, last - first - 3)), 1, gDeg(sc, 72 + root, R.pickOf([0, 2, 4, 6])), 62, cPct(50), 1, 2);
  }
  bus.pad = true;
  return P;
}

/* ---- bass: tones of the chord under the step, a motif of a bar repeated on the chords, the approach notes ---- */
function gTone(sc, root, bus, st, k) {
  const rt = bus.root[st] >= 0 ? bus.root[st] : fold(36 + root, 36, 47);
  return { r: rt, o: rt + 12, oo: rt + 24, 5: gStep(sc, root, rt, 4), 3: gStep(sc, root, rt, 2), 7: gStep(sc, root, rt, 6), b: gStep(sc, root, rt, -1), a: gStep(sc, root, rt, 1), c: rt - 1 }[k];
}
/* the motif of each style: 16 steps of { k: tone, len, ac: accent, sl: slide, rat } or null */
const G_BASS = {
  acid(R, dn) { return [...Array(16)].map((_, st) => (!st || R.chance(0.5 + dn * 0.35)) ? { k: R.wpick({ r: 6, o: 4, 5: 1, 3: 1, 7: 1, b: 1 }), ac: R.chance(st % 4 ? 0.3 : 0.15), sl: R.chance(0.25), len: 0.55 } : null); },
  jump(R, dn) { return [...Array(16)].map((_, st) => (!st || R.chance(0.4 + dn * 0.4)) ? { k: R.wpick({ r: 4, o: 3, oo: 1, 5: 1, 7: 1, c: 1 }), ac: R.chance(0.3), sl: R.chance(0.2), len: R.pickOf([0.4, 0.75]), rat: R.chance(0.12) ? 2 + R.ri(2) : 1 } : null); },
  roll(R, dn) { const rh = R.pickOf([[0, 3, 6, 10, 11], [0, 3, 7, 10, 14], [0, 6, 8, 11, 14], [0, 2, 6, 10, 13]]), m = Array(16).fill(null);
    rh.forEach((x, i) => { if (!i || R.chance(0.6 + dn * 0.35)) m[x] = { k: i ? R.wpick({ r: 4, o: 2, 5: 1, 7: 1 }) : 'r', len: R.pickOf([1, 1.5, 2]), sl: R.chance(0.2), ac: !i }; }); return m; },
  offbeat(R, dn) { const m = Array(16).fill(null), fifth = R.chance(0.35); for (let st = 0; st < 16; st++) { const q = st % 4;
    if (q === 2) m[st] = { k: 'r', len: 0.5, ac: true }; else if ((q === 3 || q === 1) && R.chance(0.15 + dn * 0.5)) m[st] = { k: fifth && q === 3 ? '5' : 'r', len: 0.4 }; } return m; },
  octave(R, dn) { const m = Array(16).fill(null), eighth = R.chance(0.7); for (let st = 0; st < 16; st += eighth ? 2 : 1) m[st] = { k: (eighth ? st / 2 : st) % 2 ? 'o' : 'r', len: eighth ? 1.5 : 0.75, ac: st % 4 === 0 };
    if (R.chance(0.6)) m[14] = { k: R.pickOf(['5', '7', 'b']), len: 1.5 }; return m; },
  sub(R, dn) { const rh = R.pickOf([[0, 10], [0, 6, 10], [0, 3, 10, 13], [0, 7, 10]]), m = Array(16).fill(null);
    rh.forEach((x, i) => { m[x] = { k: i ? R.wpick({ r: 4, o: 1, 5: 1, 3: 1 }) : 'r', len: (rh[i + 1] || 16) - x - 0.2, sl: i > 0 && R.chance(0.35) }; }); return m; },
  walk(R, dn) { const m = Array(16).fill(null); m[0] = { k: 'r', len: 3 }; m[7] = R.chance(0.6) ? { k: R.pickOf(['5', '3', 'o']), len: 1.5 } : null; m[10] = { k: R.pickOf(['r', '5', '3']), len: 2 };
    if (R.chance(0.3 + dn * 0.4)) m[13] = { k: R.pickOf(['a', '3', '5']), len: 1 }; return m; },
  rumble(R, dn) { const m = Array(16).fill(null); for (let b = 0; b < 16; b += 4) { m[b + 1] = { k: 'r', len: 0.9, ac: true }; m[b + 2] = { k: R.chance(0.2) ? 'o' : 'r', len: 0.9 }; if (R.chance(0.4 + dn * 0.4)) m[b + 3] = { k: 'r', len: 0.8, v: -30 }; } return m; }
};
function genBass(g, R, s, sc, root, bus, dn, vr, hum) {
  const P = genPat(s), n = s / 16, form = gForm(n), A = G_BASS[g.bass](R, dn), lo = g.bass === 'rumble' ? 30 : 28, hi = g.bass === 'jump' ? 64 : 58;
  for (let b = 0; b < n; b++) {
    const role = form[b], bar = role === 'A' ? A : A.map((x, q) => q && R.chance(vr * (role === 'V' ? 0.25 : 0.35)) ? G_BASS[g.bass](R, dn)[R.ri(16)] || null : x);
    for (let q = 0; q < 16; q++) {
      const st = b * 16 + q; let m = bar[q];
      const change = bus.next[st] >= 0 && st + 1 < s && bus.root[st + 1] !== bus.root[st];
      if (change && R.chance(0.55) && g.bass !== 'rumble' && g.bass !== 'offbeat') {          /* (into the next chord: a step or a half-step away, sliding) */
        const to = bus.next[st], ap = R.chance(0.5) ? to + (R.chance(0.5) ? 1 : -1) : gStep(sc, root, to, R.chance(0.5) ? 1 : -1);
        P.put(st, 1.05, fold(ap, lo, hi), 96, 0, 1 | SEQ_SLIDE, 6); continue;
      }
      if (!m) continue;
      if ((g.bass === 'offbeat' || g.bass === 'rumble') && bus.kick.has(st)) continue;    /* (around the kick) */
      let note = gTone(sc, root, bus, st, m.k);
      if (g.bass === 'acid' && R.chance(vr * 0.08)) note += 12;
      const next = bar[(q + 1) % 16], sl = m.sl && next;                                // (a slide only into a note)
      const v = (m.ac ? 120 : 92) + (m.v || 0) + (R.r() - 0.5) * hum * 12;
      P.put(st, sl ? 1.05 : m.len, fold(note, lo, m.k === 'oo' || m.k === 'o' ? hi + 12 : hi), v, 0, (m.rat || 1) | (sl ? SEQ_SLIDE : 0) | (m.ac ? SEQ_ACCENT : 0), q % 4 === 0 ? 8 : 6);
    }
  }
  return P;
}

/* ---- DUST: slices (60.. = slice 1..) as a break rearranged or chops, or a melody in the key ---- */
function genDustSlices(g, R, s, bus, dn, vr, hum) {
  const P = genPat(s), n = s / 16, form = gForm(n), st0 = g.dust;
  let A;
  if (st0 === 'break') {                     /* (a break in 16 slices, played in order where it is strong, then cut up) */
    A = [...Array(16)].map((_, q) => { const strong = q % 4 === 0 || q === 10;
      if (!strong && !R.chance(0.35 + dn * 0.5)) return null;
      const r = R.r(); return { sl: r < 0.55 ? q : r < 0.8 ? R.pickOf([0, 2, 4, 8, 10, 12]) : -1, len: R.pickOf([1, 1, 2]), rat: R.chance(0.12) ? 2 + R.ri(2) : 1 }; });
    A.forEach((x, q) => { if (x && x.sl < 0) x.sl = q ? (A[q - 1] ? A[q - 1].sl : q) : 0; });   /* (-1: the last slice again, a stutter) */
  } else if (st0 === 'glitch') {
    A = [...Array(16)].map(() => R.chance(0.3 + dn * 0.4) ? { sl: R.ri(16), len: R.pickOf([0.5, 1]), rat: R.chance(0.35) ? 2 + R.ri(3) : 1, cnd: R.chance(0.25) ? cPct(50) : 0 } : null);
  } else {                                   /* (chops: 2 to 4 slices, a rhythm away from the kick, answered at the end) */
    const set = [...Array(2 + R.ri(3))].map(() => R.ri(8)), at = R.pickOf([[2, 5, 7, 11, 14], [3, 6, 9, 14], [1, 5, 8, 13], [2, 6, 10, 14], [3, 7, 10]]);
    A = Array(16).fill(null); at.forEach((x, i) => { if (!i || R.chance(0.55 + dn * 0.4)) A[x] = { sl: set[i % set.length], len: R.pickOf([1, 2]), rat: R.chance(0.1) ? 2 : 1 }; });
  }
  for (let b = 0; b < n; b++) {
    const role = form[b];
    for (let q = 0; q < 16; q++) {
      let m = A[q];
      if (role !== 'A' && q >= 8 && R.chance(vr * 0.4)) m = m ? { ...m, sl: (m.sl + 1 + R.ri(7)) % 16 } : R.chance(0.3) ? { sl: R.ri(16), len: 1, rat: role === 'B' ? 3 : 1 } : null;
      if (!m) continue;
      P.put(b * 16 + q, m.len, 60 + m.sl, (q % 4 ? 92 : 108) + (R.r() - 0.5) * hum * 16, m.cnd || 0, m.rat || 1, q % 4 ? 5 : 6, q ? (R.r() - 0.5) * hum * 8 : 0);
    }
  }
  return P;
}
function genDustMelody(g, R, s, sc, root, bus, dn, vr, hum) {
  const P = genPat(s), n = s / 16, form = gForm(n);
  const cells = { stab: [[0, 3, 6, 10, 12], [2, 5, 8, 11, 14], [0, 3, 7, 10]], break: [[0, 3, 6, 8, 11, 14], [0, 2, 4, 7, 10, 12]], glitch: [[0, 1, 3, 6, 7, 9, 12, 13, 15], [0, 2, 3, 5, 8, 11, 12, 14]] };
  const cell = R.pickOf(cells[g.dust] || cells.stab).filter((x, i) => !i || R.chance(0.6 + dn * 0.4));
  const steps = cell.map(() => R.pickOf([1, 1, -1, -1, 2, -2, 0])), hiPhrase = R.chance(0.5);
  let deg = 0;
  for (let b = 0; b < n; b++) {
    const role = form[b];
    cell.forEach((q, i) => {
      const st = b * 16 + q, rt = bus.root[st] >= 0 ? bus.root[st] : 36 + root;
      let d = (i === 0 ? 0 : deg + steps[i]) + (role === 'V' && i >= cell.length - 2 ? R.pickOf([1, 2, -1]) : 0);
      if (role === 'B' && b === n - 1 && i === cell.length - 1) d = 0;                       // (the phrase ends home)
      let note = gStep(sc, root, rt + (hiPhrase ? 36 : 24), d);
      if (q % 4 === 0) { const tones = [0, 2, 4].map(k => gStep(sc, root, rt + (hiPhrase ? 36 : 24), k)); note = tones.reduce((a, x) => Math.abs(x - note) < Math.abs(a - note) ? x : a); }   // (strong steps on the chord)
      deg = d;
      const len = Math.max(0.5, Math.min(3, ((cell[i + 1] !== undefined ? cell[i + 1] : 16) - q) - 0.2));
      P.put(st, len, fold(note, 60, 86), (q % 4 ? 90 : 106) + (R.r() - 0.5) * hum * 16, 0, 1, q % 4 ? 5 : 6, q ? (R.r() - 0.5) * hum * 8 : 0);
    });
  }
  return P;
}
/* the bus as a pattern already on the FM-1 leaves it (a track not ticked still leads the others) */
function genBusFrom(bus, t, P, s) {
  if (t === GT.D) { for (const n of P.notes) { const st = Math.round(n.at / 96) % s; if (n.note <= 1) bus.kick.add(st); if (n.note === D.SN || n.note === D.CP) bus.snare.add(st); if (n.note === D.HH || n.note === D.OH) bus.hat.add(st); if (n.rat & SEQ_ACCENT) bus.acc.add(st); } bus.drums = P.notes.length > 0; }
  if (t === GT.P && P.notes.length) { let rt = -1; for (let st = 0; st < s; st++) { const here = P.notes.filter(n => Math.round(n.at / 96) === st); if (here.length) rt = 36 + Math.min(...here.map(n => n.note)) % 12; bus.root[st] = rt; }
    for (let st = 0; st < s; st++) { let k = st; while (k < s && bus.root[k] === bus.root[st]) k++; bus.next[st] = bus.root[k % s]; } bus.pad = true; }
}
/* the four patterns of genre g: { [track]: notes }, for the tracks in `which` (the others read from `have`) */
function genRender(g, o) {
  const s = o.steps, dn = o.dens / 100, vr = (o.vari !== undefined ? o.vari : 50) / 100, hum = (o.hum !== undefined ? o.hum : 40) / 100, bus = genBus(s), out = {};
  const seedOf = t => (o.seed * 7919 + (o.tseed[t] || 0) * 104729 + t * 31 + g.name.length * 13) >>> 0;
  for (const t of [GT.D, GT.P, GT.B, GT.S]) {
    if (!o.which.includes(t)) { if (o.have && o.have[t]) genBusFrom(bus, t, o.have[t], s); continue; }
    const R = genRng(seedOf(t));
    let P;
    if (t === GT.D) { P = genDrums(g, R, s, dn, vr, hum); genBusFrom(bus, t, P, s); }
    else if (t === GT.P) P = genPad(g, R, s, o.scale, o.root, bus, vr, hum);
    else if (t === GT.B) P = genBass(g, R, s, o.scale, o.root, bus, dn, vr, hum);
    else P = o.dmode ? genDustMelody(g, R, s, o.scale, o.root, bus, dn, vr, hum) : genDustSlices(g, R, s, bus, dn, vr, hum);
    out[t] = P.done();
  }
  return out;
}

/* ---- ▶: the take played in the browser (simple voices: it is the patterns that are heard, not the FM-1's sounds) ---- */
const GPV = { ac: null, on: false, timer: 0, out: null, steps: 32, bpm: 120, swing: 0, t0: 0, next: 0, noise: null, lastB: 0 };
function gpvNoise(ac) { const b = ac.createBuffer(1, ac.sampleRate, ac.sampleRate), d = b.getChannelData(0); for (let i = 0; i < d.length; i++) d[i] = Math.random() * 2 - 1; return b; }
function gpvEnv(ac, node, t, a, peak, dec) { const g = ac.createGain(); g.gain.setValueAtTime(0.0001, t); g.gain.exponentialRampToValueAtTime(Math.max(0.0002, peak), t + a); g.gain.exponentialRampToValueAtTime(0.0001, t + a + dec); node.connect(g); return g; }
function gpvDrum(ac, dst, pad, t, v) {
  const osc = (type, f0, f1, dec, peak) => { const o = ac.createOscillator(); o.type = type; o.frequency.setValueAtTime(f0, t); o.frequency.exponentialRampToValueAtTime(f1, t + dec * 0.6); gpvEnv(ac, o, t, 0.002, peak * v, dec).connect(dst); o.start(t); o.stop(t + dec + 0.05); };
  const nz = (type, f, q, dec, peak, at = 0) => { const s = ac.createBufferSource(); s.buffer = GPV.noise; const bq = ac.createBiquadFilter(); bq.type = type; bq.frequency.value = f; bq.Q.value = q; s.connect(bq); gpvEnv(ac, bq, t + at, 0.001, peak * v, dec).connect(dst); s.start(t + at); s.stop(t + at + dec + 0.05); };
  if (pad === D.K) osc('sine', 160, 42, 0.38, 1); else if (pad === D.K2) osc('sine', 120, 38, 0.25, 0.9);
  else if (pad === D.SN || pad === D.SN2) { osc('triangle', pad === D.SN ? 190 : 230, 140, 0.1, 0.5); nz('bandpass', 2200, 0.8, pad === D.SN ? 0.16 : 0.1, 0.7); }
  else if (pad === D.CP) { for (const k of [0, 0.011, 0.022]) nz('bandpass', 1300, 1.5, 0.03, 0.6, k); nz('bandpass', 1300, 1.2, 0.18, 0.5, 0.03); }
  else if (pad === D.HH || pad === D.PH) nz('highpass', 7500, 0.7, 0.045, 0.35); else if (pad === D.OH) nz('highpass', 7000, 0.7, 0.28, 0.3);
  else if (pad === D.RIM) osc('square', 1700, 1500, 0.03, 0.3); else if (pad === D.TL) osc('sine', 130, 80, 0.3, 0.7); else if (pad === D.TH) osc('sine', 200, 120, 0.25, 0.7);
  else if (pad === D.CR) nz('highpass', 4500, 0.5, 1.4, 0.25); else if (pad === D.RD) nz('bandpass', 6000, 2, 0.6, 0.2); else if (pad === D.SH) nz('highpass', 9000, 1, 0.06, 0.18);
  else if (pad === D.CG) osc('sine', 330, 240, 0.18, 0.5); else if (pad === D.BL) { osc('square', 810, 800, 0.25, 0.15); osc('square', 540, 538, 0.25, 0.15); }
}
const gHz = n => 440 * Math.pow(2, (n - 69) / 12);
function gpvNote(ac, dst, t, n, v, dur, tr, slide) {
  if (tr === GT.D) return gpvDrum(ac, dst, n.note, t, v);
  if (tr === GT.B) {
    const o = ac.createOscillator(), f = ac.createBiquadFilter(), hz = gHz(n.note); o.type = 'sawtooth';
    if (slide && GPV.lastB) { o.frequency.setValueAtTime(GPV.lastB, t); o.frequency.exponentialRampToValueAtTime(hz, t + 0.06); } else o.frequency.setValueAtTime(hz, t);
    GPV.lastB = hz; f.type = 'lowpass'; f.Q.value = 9; const acc = n.rat & SEQ_ACCENT;
    f.frequency.setValueAtTime(acc ? 2400 : 1300, t); f.frequency.exponentialRampToValueAtTime(220, t + (acc ? 0.25 : 0.18));
    o.connect(f); const g = ac.createGain(); g.gain.setValueAtTime(0.0001, t); g.gain.exponentialRampToValueAtTime(0.32 * v, t + 0.004); g.gain.setValueAtTime(0.32 * v, t + dur); g.gain.exponentialRampToValueAtTime(0.0001, t + dur + 0.04);
    f.connect(g); g.connect(dst); o.start(t); o.stop(t + dur + 0.08); return;
  }
  if (tr === GT.P) {
    const f = ac.createBiquadFilter(); f.type = 'lowpass'; f.frequency.value = 1500; const g = ac.createGain();
    g.gain.setValueAtTime(0.0001, t); g.gain.exponentialRampToValueAtTime(0.07 * v, t + 0.02); g.gain.setValueAtTime(0.07 * v, t + dur); g.gain.exponentialRampToValueAtTime(0.0001, t + dur + 0.35);
    for (const det of [-7, 7]) { const o = ac.createOscillator(); o.type = 'sawtooth'; o.frequency.value = gHz(n.note); o.detune.value = det; o.connect(f); o.start(t); o.stop(t + dur + 0.4); }
    f.connect(g); g.connect(dst); return;
  }
  const o = ac.createOscillator(), f = ac.createBiquadFilter(); o.type = 'square'; o.frequency.value = GEN.dmode ? gHz(n.note) : gHz(57 + (n.note - 60) * 2);
  f.type = 'lowpass'; f.frequency.setValueAtTime(3500, t); f.frequency.exponentialRampToValueAtTime(400, t + 0.2); o.connect(f);
  gpvEnv(ac, f, t, 0.003, 0.12 * v, Math.min(0.6, dur + 0.05)).connect(dst); o.start(t); o.stop(t + dur + 0.2);
}
function gpvTick() {
  const ac = GPV.ac, st = 60 / GPV.bpm / 4, loop = GPV.steps * st, ahead = ac.currentTime + 0.15;
  while (GPV.next < ahead) {
    const from = GPV.next, to = from + 0.05, k = Math.floor((from - GPV.t0) / loop), base = GPV.t0 + k * loop;
    for (const tr of [GT.D, GT.P, GT.B, GT.S]) for (const n of (GPV.out[tr] || [])) {
      const stp = n.at / 96, sw = Math.floor(stp) % 2 ? GPV.swing / 100 * st * 0.33 : 0;
      let t = base + stp * st + sw; if (t < from) t += loop; if (t < from || t >= to) continue;
      if (n.cond & 0x80) { const B = (n.cond >> 3) & 15, A = (n.cond & 7) + 1; if (k % B !== A - 1) continue; }
      else if ((n.cond & 0xF0) === 0x40 && Math.random() * 10 >= (n.cond & 15)) continue;
      else if (n.cond === C_FILL) continue;
      const v = Math.pow(n.vel / 127, 1.4), reps = Math.max(1, n.rat & 15), dur = n.len / 96 * st;
      for (let r = 0; r < reps; r++) gpvNote(ac, GPV.bus[tr], t + r * dur / reps, n, v * (1 - r * 0.12), Math.max(0.03, dur / reps * 0.9), tr, !!(n.rat & SEQ_SLIDE) && !r);
    }
    GPV.next = to;
  }
}
function genPreviewStop() { GPV.on = false; clearInterval(GPV.timer); if (GEN.playB) GEN.playB.textContent = L('genPlay'); }
function genPreview() {
  if (GPV.on) return genPreviewStop();
  if (!GPV.ac) { GPV.ac = new AudioContext(); GPV.noise = gpvNoise(GPV.ac); const c = GPV.ac.createDynamicsCompressor(), m = GPV.ac.createGain(); m.gain.value = 0.8; c.connect(m); m.connect(GPV.ac.destination);
    GPV.bus = [0.8, 0.9, 1, 1].map(x => { const g = GPV.ac.createGain(); g.gain.value = x; g.connect(c); return g; }); }
  GPV.ac.resume(); const g = GENRES[GEN.g];
  GPV.out = genTake(); GPV.steps = GEN.steps; GPV.bpm = g.bpm; GPV.swing = g.swing; GPV.lastB = 0;
  GPV.t0 = GPV.next = GPV.ac.currentTime + 0.08; GPV.on = true; GPV.timer = setInterval(gpvTick, 25); gpvTick();
  if (GEN.playB) GEN.playB.textContent = L('genStop');
}
/* the take with the page's settings (drawn, played, and what GENERATE writes when every track is ticked) */
const genOpts = (which, have) => ({ steps: GEN.steps, dens: GEN.dens, vari: GEN.vari, hum: GEN.hum, dmode: GEN.dmode, root: GEN.root, scale: GEN.scale, seed: GEN.seed, tseed: GEN.tseed, which, have });
const genTake = () => genRender(GENRES[GEN.g], genOpts(GEN.which, null));
function drawGenRolls() {
  const cv = GEN.cv; if (!cv) return;
  const out = genTake(), W = cv.clientWidth || 800, LH = 46, H = LH * 4 + 6, dpr = window.devicePixelRatio || 1;
  cv.width = W * dpr; cv.height = H * dpr; cv.style.height = H + 'px'; const c = cv.getContext('2d'); c.scale(dpr, dpr); c.clearRect(0, 0, W, H);
  const css = getComputedStyle(document.body), sx = W / GEN.steps;
  SHOWN.forEach((t, row) => {
    const y0 = row * (LH + 2), col = css.getPropertyValue(TCOL[t].slice(4, -1)).trim() || '#FF4FB0', ns = out[t] || [];
    c.fillStyle = '#111115'; c.fillRect(0, y0, W, LH);
    c.fillStyle = '#1B1B20'; for (let b = 0; b < GEN.steps; b += 4) c.fillRect(b * sx, y0, 1, LH);
    c.fillStyle = '#2C2C33'; for (let b = 0; b < GEN.steps; b += 16) c.fillRect(b * sx, y0, 1, LH);
    if (!ns.length) return;
    let lo = Math.min(...ns.map(n => n.note)), hi = Math.max(...ns.map(n => n.note)); if (hi - lo < 12) { const m = (hi + lo) / 2; lo = m - 6; hi = m + 6; }
    for (const n of ns) {
      const y = y0 + 3 + (LH - 9) * (1 - (n.note - lo) / (hi - lo)), x = n.at / 96 * sx, w = Math.max(2, n.len / 96 * sx - 1);
      c.globalAlpha = 0.35 + 0.65 * n.vel / 127; c.fillStyle = col; c.fillRect(x, y, t === GT.D ? Math.max(2, sx * 0.6) : w, 3);
      if (n.cond) { c.globalAlpha = 0.5; c.fillRect(x, y + 4, 2, 1); }
    }
    c.globalAlpha = 1;
  });
}

/* ---- the page ---- */
const GEN = { g: 0, root: GENRES[0].root, scale: GENRES[0].scale, steps: 32, dens: 50, vari: 50, hum: 40, dmode: 0, seed: 1, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3], pt: 255, tempo: true, undo: null, el: null };
try { const k = JSON.parse(localStorage.getItem('love.gen') || 'null'); if (k) Object.assign(GEN, k, { undo: null, el: null, cv: null, playB: null, undoB: null }); if (GEN.g >= GENRES.length) GEN.g = 0; } catch (e) {}
const genKeep = () => { try { const { undo, el: e, cv, playB, undoB, ...k } = GEN; localStorage.setItem('love.gen', JSON.stringify(k)); } catch (e) {} drawGenRolls(); if (GPV.on) GPV.out = genTake(); };
async function genGo(only) {
  const g = GENRES[GEN.g], which = only !== undefined ? [only] : GEN.which;
  if (!which.length) return;
  const have = {}, pts = {};
  for (const t of SHOWN) { have[t] = await patRead(t, GEN.pt); pts[t] = have[t].pt; }
  GEN.undo = which.map(t => ({ t, pt: pts[t], steps: have[t].steps, notes: have[t].notes }));
  const out = genRender(g, genOpts(which, have));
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
  const gl = el('div', 'genres'); gl.style.cssText = 'display:grid;grid-template-columns:repeat(auto-fill,minmax(200px,1fr));gap:8px;margin-bottom:12px';
  GENRES.forEach((g, i) => {
    const b = el('div', 'genre' + (i === GEN.g ? ' on' : '')); b.dataset.g = g.id;
    b.style.cssText = 'cursor:pointer;border:1px solid ' + (i === GEN.g ? 'var(--acc)' : 'var(--line)') + ';border-radius:8px;padding:10px;background:' + (i === GEN.g ? 'var(--panel2)' : 'var(--bg2)');
    const h = el('div', '', g.name); h.style.cssText = 'font-family:var(--head);font-weight:800;font-size:24px;letter-spacing:.03em;color:' + (i === GEN.g ? 'var(--acc)' : 'var(--ink)');
    b.append(h, el('div', 'dim', L('genAbout')[i]), el('div', 'dim', g.bpm + ' BPM · ' + NOTE_NAMES[g.root] + ' ' + L('scales')[g.scale]));
    b.children[1].style.fontSize = '12.5px'; b.children[2].style.cssText = 'font-size:11px;margin-top:6px';
    b.onclick = () => { GEN.g = i; GEN.root = g.root; GEN.scale = g.scale; GEN.steps = g.steps; if (GPV.on) { GPV.bpm = g.bpm; GPV.swing = g.swing; } genKeep(); drawGen(); };
    gl.appendChild(b);
  });
  c.appendChild(gl);
  const slider = (v, set) => { const r = el('input'); r.type = 'range'; r.min = 0; r.max = 100; r.value = v; r.style.width = '90px'; r.oninput = () => { set(+r.value); genKeep(); }; return r; };
  const row = el('div', 'tools');
  const rs = select(NOTE_NAMES.map((n, i) => [i, n]), GEN.root, v => { GEN.root = +v; genKeep(); });
  const ss = select(L('scales').map((n, i) => [i, n]), GEN.scale, v => { GEN.scale = +v; genKeep(); });
  const st = select([[16, '16'], [32, '32'], [64, '64']], GEN.steps, v => { GEN.steps = +v; if (GPV.on) GPV.steps = GEN.steps; genKeep(); });
  const pt = select([[255, L('playing')], ...[...Array(8)].map((_, i) => [i, L('pat') + (i + 1)])], GEN.pt, v => { GEN.pt = +v; genKeep(); });
  const tl = el('label', 'dim'), tc = el('input'); tc.type = 'checkbox'; tc.checked = GEN.tempo; tc.onchange = () => { GEN.tempo = tc.checked; genKeep(); }; tl.append(tc, ' ' + L('genTempo'));
  row.append(el('span', 'dim', L('genKey')), rs, ss, el('span', 'dim', L('genSteps')), st, el('span', 'dim', L('genTo')), pt, tl);
  c.appendChild(row);
  const row2 = el('div', 'tools');
  const dm = select(L('genDustM').map((n, i) => [i, n]), GEN.dmode, v => { GEN.dmode = +v; genKeep(); });
  row2.append(el('span', 'dim', L('genDens')), slider(GEN.dens, v => GEN.dens = v), el('span', 'dim', L('genVar')), slider(GEN.vari, v => GEN.vari = v),
    el('span', 'dim', L('genHum')), slider(GEN.hum, v => GEN.hum = v), el('span', 'dim', L('genDust')), dm);
  c.appendChild(row2);
  const tr = el('div', 'tools'); tr.append(el('span', 'dim', L('genTracks')));
  for (const t of SHOWN) {
    const on = GEN.which.includes(t), b = button(trkName(t), () => { GEN.which = on ? GEN.which.filter(x => x !== t) : [...GEN.which, t].sort(); genKeep(); drawGen(); }, on ? 'on' : '');
    b.style.borderColor = TCOL[t]; if (on) { b.style.background = TCOL[t]; b.style.color = '#0A0A0C'; }
    tr.append(b, button('🎲', () => { GEN.tseed[t] = (GEN.tseed[t] || 0) + 1; genKeep(); }, 'sm', L('genSeed') + ' · ' + trkName(t)));
  }
  c.appendChild(tr);
  const cv = el('canvas', 'genroll'); cv.style.cssText = 'width:100%;display:block;border-radius:6px;margin:6px 0'; c.appendChild(cv); GEN.cv = cv;
  const go = el('div', 'tools');
  const sd = el('input', 'num'); sd.type = 'number'; sd.min = 1; sd.max = 99999; sd.value = GEN.seed; sd.onchange = () => { GEN.seed = clamp(+sd.value || 1, 1, 99999); genKeep(); };
  GEN.undoB = button(L('genUndo'), genRun(genUndo), 'sm');
  GEN.playB = button(GPV.on ? L('genStop') : L('genPlay'), genPreview, '', '', 'gen.play'); GEN.playB.id = 'b_genplay';
  const gb = button(L('genGo'), genRun(() => genGo()), 'pri', '', 'gen.go'); gb.id = 'b_gen';
  go.append(GEN.playB, gb, button('🎲', () => { GEN.seed = 1 + Math.floor(Math.random() * 99999); GEN.tseed = [0, 0, 0, 0]; sd.value = GEN.seed; genKeep(); }, '', L('genSeed')),
    el('span', 'dim', L('genSeed')), sd, GEN.undoB);
  c.appendChild(go); drawGenUndo(); requestAnimationFrame(drawGenRolls);
}
