/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE, Loup: "les générateurs MIDI sont très mid, on peut faire beaucoup mieux") GENERATORS: genres (rules from Loup's Skynet Composer research) that write
 * the 4 tracks' patterns at once, in the key chosen, played as a band plays:
 *  - phrases, not dice: each track rolls ONE bar (its motif), the next bars repeat it with variations (A A' A B), the
 *    fill comes at the end of the phrase, every 4 bars whatever the length (a condition A:B on 16 or 32 steps);
 *  - the drums from weighted grids per genre (a digit a step: how likely AND how loud, so the ghosts are soft), the
 *    groove of the genre (late snares in boom bap, swing as the genre swings, the velocity model of its machines),
 *    never random timing (quantised beats better than jittered ones: Skynet's research);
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
  tab_gen: 'Generators', genTitle: 'Generators: a genre on the 4 tracks', genHelp: 'Choose a genre, a key, the tracks. 🎲 GENERATE draws a new take, here only (the 🎲 of a track: that track alone); ▶ LISTEN plays it here; SEND TO THE FM-1 writes its patterns there (into the one playing, or the one chosen). The tracks not ticked are kept, and still lead the others (the bass follows your chords and your kick).\nVARIATION: how much the bars differ from the first one. GROOVE: the genre\'s feel (the late snare, the strum, the accents, the velocities), never random timing. ↶ puts back the patterns as they were. Everything stays editable in Sequencer.',
  genKey: 'Key', genTracks: 'Tracks', genSteps: 'steps', genDens: 'density', genVar: 'variation', genHum: 'groove', genTempo: 'its tempo and swing', genNew: 'GENERATE', genNewTip: 'A new take, drawn here: nothing is sent yet', genGo: 'SEND TO THE FM-1', genGoTip: 'The tracks ticked, written on the FM-1 (↶ puts back what was there)',
  genUndo: '↶ as before', genSeed: 'take', genDone: 'Sent to the FM-1: {g}, take {s}', genBack: 'Patterns put back', genTo: 'into',
  genPlay: '▶ LISTEN', genStop: '■ STOP', genDust: 'DUST', genDustM: ['slices', 'melody'],
  genSec: 'section', genSecs: ['MAIN', 'INTRO', 'BUILD', 'DROP', 'BREAK', 'OUTRO'],
  genSecTip: ['The take as it is.', 'Kick and hats first, the bass halfway, the snares at the end.', 'The snare roll that speeds up and rises, the kick and the bass out in the last bar.',
    'Denser, the crash on the 1, harder kick and bass.', 'No kick, one held bass note a chord, the chords in front, the snares back at the end.', 'The intro backwards: the bass and the snares leave halfway.'],
  scales: ['minor', 'dorian', 'phrygian', 'major', 'harmonic minor', 'lydian'],
  genAbout: ['IDM, drill\'n\'bass: broken breaks that mutate, ratchets, a bass that jumps octaves, quartal and 9th chords.',
    'UK garage, 2-step: the kick skips the 3, swung hats, rimshots, minor 7th organ stabs, a rolling bass.',
    'Deep techno, dub: four on the floor, dub chords with their echoes, a bass between the kicks, metal that comes and goes.',
    'French touch, outrun: i-VI-III-VII, an octave bass that pumps, big claps, fills at the end of the line.',
    'Acid house and techno: a 303 line that mutates (slides, accents, octaves), open hats on the off-beat, rare stabs.',
    'Jungle, drum\'n\'bass: two-step and amen breaks with ghosts, a long sub that glides, dark 9th pads, a chopped break.',
    'Lo-fi hip-hop, boom bap: lazy snare, swung hats, strummed jazz chords (ii-V-I), a walking bass.',
    'Hardcore, gabber: a kick on every beat, rumble bass after the kicks, hoover stabs, kick rolls in the fills.',
    'Deep house: soft four on the floor, rootless m9 chords sliding in a block, a bass that goes around the kick, swing.',
    'French touch, filter house: the pressed clap, a lot of shuffle, disco vamps in 7ths and 9ths, a disco octave bass.',
    'Hypnotic techno: straight, one chord, a one-note bass, percussion loops of 3, 5, 7 steps that drift against the bar.',
    'Minimal, microhouse: a rim on 2 and 4, little of everything, a bass of 2 or 3 notes, small loops that drift.',
    'Trance: i-VI-VII, a gated chord, the rolling bass (the three 16ths after each kick), the open hats on the off-beat.',
    'Dubstep: half-time (the snare on 3), a long sub, fifths, space.',
    'Neurofunk, dark drum\'n\'bass: the kick on 1 and the 8th step, bare fifths, a sub under the kicks.',
    'Liquid drum\'n\'bass: two-step, a ride, ghosts before the snares, jazz m9 chords in a block, a gliding sub.',
    'Dreamwave: kick on 1 and 3, rim on 2 and 4, major 1-4-5, an octave bass, a melody that sings.',
    'Darksynth: four on the floor at 132, iv-i, a galloping bass, tom fills.',
    'Boards of Canada: slow boom bap, bare fifths and sus2, a bass on the kick, a nostalgic melody.',
    'Amapiano: shakers on all 16 steps, a soft kick, the log drum around the beat, jazz 9th chords, swing.',
    'Free party, hardtek, tribe: four on the floor at 176, tribal toms, a bass on the kick or a 303.',
    'Electro, electroclash: the broken 808 kick, a clap on 2 and 4, a galloping bass, a single chord.',
    'Ambient: no beat, long strummed lydian chords, a pedal, a slow melody.']
}, {
  tab_gen: 'Générateurs', genTitle: 'Générateurs : un genre sur les 4 pistes', genHelp: 'Choisis un genre, une tonalité, les pistes. 🎲 GÉNÉRER tire une nouvelle prise, ici seulement (le 🎲 d\'une piste : elle seule) ; ▶ ÉCOUTER la joue ici ; ENVOYER À LA FM-1 y écrit ses patterns (dans celui qui joue, ou celui choisi). Les pistes non cochées sont gardées, et guident quand même les autres (la basse suit tes accords et ton kick).\nVARIATION : combien les mesures s\'écartent de la première. GROOVE : le jeu du genre (caisse claire en retard, accords grattés, accents, vélocités), jamais de placement au hasard. ↶ remet les patterns comme avant. Tout reste modifiable dans Séquenceur.',
  genKey: 'Tonalité', genTracks: 'Pistes', genSteps: 'pas', genDens: 'densité', genVar: 'variation', genHum: 'groove', genTempo: 'son tempo et son swing', genNew: 'GÉNÉRER', genNewTip: 'Une nouvelle prise, dessinée ici : rien n\'est encore envoyé', genGo: 'ENVOYER À LA FM-1', genGoTip: 'Les pistes cochées, écrites sur la FM-1 (↶ remet ce qui y était)',
  genUndo: '↶ comme avant', genSeed: 'prise', genDone: 'Envoyé à la FM-1 : {g}, prise {s}', genBack: 'Patterns remis', genTo: 'dans',
  genPlay: '▶ ÉCOUTER', genStop: '■ STOP', genDust: 'DUST', genDustM: ['tranches', 'mélodie'],
  genSec: 'section', genSecs: ['MAIN', 'INTRO', 'MONTÉE', 'DROP', 'BREAK', 'OUTRO'],
  genSecTip: ['La prise telle quelle.', 'Kick et charleys d\'abord, la basse à mi-chemin, les caisses claires à la fin.', 'Le roulement de caisse claire qui accélère et monte, kick et basse coupés sur la dernière mesure.',
    'Plus dense, la crash sur le 1, kick et basse plus durs.', 'Sans kick, une note de basse tenue par accord, les accords devant, les caisses claires reviennent à la fin.', 'L\'intro à l\'envers : la basse et les caisses claires partent à mi-chemin.'],
  scales: ['mineur', 'dorien', 'phrygien', 'majeur', 'mineur harmonique', 'lydien'],
  genAbout: ['IDM, drill\'n\'bass : breaks cassés qui mutent, ratchets, une basse qui saute d\'octave, accords en quartes et 9e.',
    'UK garage, 2-step : le kick saute le 3, charleys swingués, rimshots, stabs d\'orgue en 7e mineure, une basse qui roule.',
    'Deep techno, dub : quatre temps au kick, accords dub et leurs échos, une basse entre les kicks, du métal qui va et vient.',
    'French touch, outrun : i-VI-III-VII, une basse en octaves qui pompe, gros claps, des fills en fin de ligne.',
    'Acid house et techno : une ligne 303 qui mute (slides, accents, octaves), open hats à contretemps, stabs rares.',
    'Jungle, drum\'n\'bass : breaks two-step et amen avec ghosts, une sub longue qui glisse, pads sombres en 9e, un break découpé.',
    'Lo-fi hip-hop, boom bap : caisse claire paresseuse, charleys swingués, accords jazz grattés (ii-V-I), une basse qui marche.',
    'Hardcore, gabber : un kick sur chaque temps, basse rumble après les kicks, stabs hoover, roulements de kick dans les fills.',
    'Deep house : quatre temps doux, accords m9 sans fondamentale qui glissent en bloc, une basse autour du kick, du swing.',
    'French touch, filter house : le clap pressé, beaucoup de shuffle, vamps disco en 7e et 9e, une basse disco en octaves.',
    'Techno hypnotique : droite, un seul accord, une basse d\'une note, des boucles de percus de 3, 5, 7 pas qui dérivent.',
    'Minimal, microhouse : un rim sur 2 et 4, peu de tout, une basse de 2 ou 3 notes, des petites boucles qui dérivent.',
    'Trance : i-VI-VII, un accord gaté, la basse roulante (les trois doubles après chaque kick), les open hats à contretemps.',
    'Dubstep : half-time (la caisse claire sur le 3), une sub longue, des quintes, de l\'espace.',
    'Neurofunk, drum\'n\'bass sombre : kick sur le 1 et le 8e pas, quintes à vide, une sub sous les kicks.',
    'Liquid drum\'n\'bass : two-step, une ride, ghosts avant les caisses, accords jazz m9 en bloc, une sub qui glisse.',
    'Dreamwave : kick sur 1 et 3, rim sur 2 et 4, majeur 1-4-5, une basse en octaves, une mélodie qui chante.',
    'Darksynth : quatre temps à 132, iv-i, une basse au galop, des fills de toms.',
    'Boards of Canada : boom bap lent, quintes à vide et sus2, une basse sur le kick, une mélodie nostalgique.',
    'Amapiano : shakers sur les 16 pas, kick doux, le log drum autour du temps, accords jazz en 9e, du swing.',
    'Free party, hardtek, tribe : quatre temps à 176, toms tribaux, une basse sur le kick ou une 303.',
    'Electro, electroclash : le kick 808 cassé, clap sur 2 et 4, une basse au galop, un seul accord.',
    'Ambient : sans rythme, longs accords lydiens grattés, une pédale, une mélodie lente.']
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
      /* (over 128, the least important go, the same places in every bar: weak 16ths before 8ths before beats, so the
       * bars still repeat) */
      const w = n => { const q = Math.floor(n.at / 96) % 16; return (q % 4 === 0 ? 0 : q % 2 === 0 ? 16 : 32) + q; };
      notes.sort((a, b) => b.prio - a.prio || w(a) - w(b) || a.at - b.at);
      /* (the same note twice on a tick, by two rules that agree: once, or it plays twice as loud) */
      const had = new Set(), one = notes.filter(n => { const k = n.at + ':' + n.note + ':' + n.cond; return !had.has(k) && had.add(k); });
      const keep = one.slice(0, 128).map(({ prio, ...n }) => n);
      return keep.sort((a, b) => a.at - b.at || a.note - b.note);
    }
  };
}
/* the phrase: what bar b of n is (A the motif, V a variation of it, B the bar with the fill), and the condition that
 * puts the fill (and the crash) once every 4 bars: 16 steps 4:4, 32 steps 2:2, 64 steps always (its last bar) */
const gForm = n => n >= 4 ? ['A', 'V', 'A', 'B', 'A', 'V', 'A', 'B'].slice(0, n) : n === 2 ? ['A', 'B'] : ['B'];
const gFillCond = n => n >= 4 ? 0 : n === 2 ? cAB(2, 2) : cAB(4, 4);
const gCrashCond = n => n >= 4 ? 0 : n === 2 ? cAB(1, 2) : cAB(1, 4);

/* ---- the genres (rules from Loup's Skynet Composer research, "SKYNET règles de génération par genre v2") ----
 * drums: kits to pick from, each lanes [pad, 16 digits (0 never, 9 always: the step's priority, Grids-like, so more
 *   density only ADDS notes; the digit also sets how loud), vel low, vel high, {rat: chance of a ratchet, nud: ticks
 *   late (systematic, the genre's feel: no random timing), cnd: chance of a % condition}]; poly: a percussion looping
 *   on its own odd length (3, 5, 7 steps: drifts against the bar, techno); vel: the velocity model (machine: 2 values +
 *   an accent line on the step for every pad, as a TR-909; trois: backbeat strong, hats on 3 levels, ghosts at 1/4;
 *   jouee: around the step's mean); mut: how much the bars vary (0.2 measured right: Jaccard ~0.86).
 * swing: the FM-1's (0 straight .. 100 = 75/25; MPC % = 50 + swing / 4); the kick on even steps never moves.
 * pad: progs (scale degrees), stacks (the colour), span (steps a chord), rhythm, strum (ticks), par (the same shape
 *   moved in a block, "chord memory"), root (keep the root in the chord: off where the bass has it).
 * bass: how it sits with the kick (bk: acid303 contretemps roulante octaves syncopee sur_kick half jump). */
const GENRES = [
  { id: 'eclats', name: 'ÉCLATS', bpm: 168, swing: 0, root: 2, scale: 1, steps: 32, mut: 0.4, vel: 'trois',
    drums: [[[D.K, '9000002090000300', 100, 124], [D.SN, '0000902000009010', 40, 124, { rat: 0.15 }], [D.HH, '7575757575757575', 42, 92, { rat: 0.3, cnd: 0.2 }],
      [D.RIM, '0010000300100003', 60, 100, { rat: 0.4 }], [D.K2, '0000000000000040', 70, 100]],
    [[D.K, '9000000900200000', 100, 124], [D.SN, '0000900000009000', 100, 124], [D.SN, '0201002001020100', 28, 40, { rat: 0.3 }],
      [D.HH, '9393939393939393', 42, 92, { rat: 0.35 }], [D.TL, '0000000000000300', 70, 100], [D.BL, '0003000000030000', 60, 90, { cnd: 0.5 }]]],
    fills: ['stutter', 'roll', 'toms'], pad: { progs: [[0, 5], [0, 3], [5, 3, 0, 4], [0, 6, 5, 3]], stacks: [[0, 4], [0, 3, 6], [0, 2, 4, 6, 8]], span: 8, rhythm: 'swell', vel: 70 },
    bass: 'jump', dust: 'glitch' },
  { id: 'velours', name: 'VELOURS', bpm: 132, swing: 32, root: 5, scale: 0, steps: 32, mut: 0.22, vel: 'jouee',   /* (2-step: kicks 1 and 11, none on the 1 of bar 2) */
    drums: [[[D.K, '9000000000900000', 104, 124], [D.K, '0000000300000003', 70, 90], [D.CP, '0000900000009000', 112, 120], [D.RIM, '0003000000030000', 64, 88],
      [D.OH, '0090009000000090', 88, 100], [D.HH, '3030303030303030', 38, 60], [D.SH, '1111111111111111', 30, 45]],
    [[D.K, '9000000000900000', 104, 124], [D.CP, '0000900000009000', 112, 120], [D.OH, '0090009000000090', 88, 100],
      [D.HH, '4040404040404040', 38, 60, { rat: 0.08 }], [D.RIM, '0004000400400004', 64, 90], [D.CG, '0000000030000003', 60, 85]]],
    skip1: true, fills: ['roll', 'toms'], pad: { progs: [[0, 3], [0, 5], [3, 4], [0, 3, 5, 4], [5, 3]], stacks: [[0, 2, 4, 6], [0, 2, 4, 6, 8]], span: 8, rhythm: 'stab', vel: 92 },
    bass: 'syncopee', dust: 'stab' },
  { id: 'abysse', name: 'ABYSSE', bpm: 124, swing: 20, root: 7, scale: 2, steps: 32, mut: 0.2, vel: 'machine', acc: [0, 8],
    drums: [[[D.K, '9000900090009000', 112, 124], [D.OH, '0090009000900090', 84, 96], [D.HH, '3535353535353535', 50, 70, { cnd: 0.3 }], [D.CP, '0000700000007000', 92, 104], [D.SH, '2222222222222222', 34, 48]],
    [[D.K, '9000900090009000', 112, 124], [D.K2, '0000000000000030', 60, 75], [D.OH, '0090009000900090', 84, 96], [D.SN2, '0000000400040000', 70, 95, { rat: 0.2 }], [D.HH, '5050505050505050', 50, 70]]],
    poly: [[D.RIM, 5, 2, 82], [D.CG, 7, 3, 74], [D.TL, 3, 1, 78], [D.BL, 7, 2, 64]],
    fills: ['hat', 'roll'], pad: { progs: [[0], [0, 5], [0, 6], [0, 3]], stacks: [[0, 2, 4, 6], [0, 4, 6, 9]], span: 32, rhythm: 'dub', vel: 76, par: true, root: false },
    bass: ['contretemps', 'roulante'], dust: 'stab' },
  { id: 'neon', name: 'NÉON', bpm: 118, swing: 16, root: 4, scale: 0, steps: 32, mut: 0.18, crash: true, vel: 'machine', acc: [0, 4, 8, 12],
    drums: [[[D.K, '9000900090009000', 116, 124], [D.SN, '0000900000009000', 114, 122], [D.CP, '0000800000008000', 100, 108, { nud: -4 }], [D.HH, '6090609060906000', 70, 96],
      [D.HH, '0101010101010101', 44, 52], [D.OH, '0000000000000090', 90, 100]]],
    fills: ['roll', 'toms'], pad: { progs: [[0, 5, 2, 6], [0, 5, 3, 4], [0, 3, 5, 6]], stacks: [[0, 2, 4]], span: 8, rhythm: 'pump', vel: 94 },
    bass: 'octaves', dust: 'stab' },
  { id: 'acide', name: 'ACIDE', bpm: 126, swing: 8, root: 9, scale: 0, steps: 32, mut: 0.2, crash: true, vel: 'machine', acc: [0, 8],
    drums: [[[D.K, '9000900090009000', 116, 124], [D.OH, '0090009000900090', 86, 98], [D.HH, '7474747474747474', 56, 86], [D.CP, '0000900000009000', 104, 114], [D.SH, '2222222222222222', 32, 44]],
    [[D.K, '9000900090009000', 116, 124], [D.OH, '0090009000900090', 86, 98], [D.HH, '5050505050505050', 56, 80], [D.CP, '0000900000009000', 104, 114]]],
    poly: [[D.RIM, 3, 1, 78], [D.CG, 5, 2, 72], [D.TL, 7, 2, 80]],
    fills: ['roll', 'hat'], pad: { progs: [[0], [0, 6], [0, 5]], stacks: [[0, 4, 7], [0, 2, 4]], span: 32, rhythm: 'rare', vel: 76, par: true },
    bass: 'acid303', dust: 'stab' },
  { id: 'jungle', name: 'JUNGLE', bpm: 170, swing: 4, root: 0, scale: 0, steps: 32, mut: 0.4, vel: 'jouee',
    drums: [[[D.K, '9000000000900000', 110, 124], [D.K, '0000000000030000', 80, 100], [D.SN, '0000900000009000', 116, 124], [D.SN, '0002001020000201', 26, 40, { rat: 0.25, nud: -4 }],
      [D.HH, '6363636363636363', 45, 88, { rat: 0.1, nud: -2 }]],
    [[D.K, '9090000000990000', 100, 124], [D.SN, '0000900606009006', 60, 124, { rat: 0.15 }], [D.HH, '7777777777777777', 42, 84, { rat: 0.12, nud: -2 }], [D.RD, '0000000500000005', 60, 80]]],
    fills: ['stutter', 'roll'], pad: { progs: [[0, 5], [0, 3], [0, 6, 5], [0, 2]], stacks: [[0, 2, 4, 6, 8]], span: 32, rhythm: 'pad', vel: 66, strum: 3, par: true, root: false },
    bass: 'half', dust: 'break' },
  { id: 'brume', name: 'BRUME', bpm: 88, swing: 18, root: 2, scale: 1, steps: 32, mut: 0.2, vel: 'trois',
    drums: [[[D.K, '9000000900900000', 104, 120], [D.K, '0000000000000300', 70, 90], [D.SN, '0000900000009000', 116, 124, { nud: 6 }], [D.SN, '0000000200000002', 26, 36, { nud: 4 }],
      [D.HH, '9050905090509050', 42, 92, { nud: 3 }], [D.RIM, '0000000000000300', 60, 80, { nud: 5 }], [D.SH, '0303030303030303', 30, 45, { nud: 6 }]]],
    fills: ['toms'], pad: { progs: [[1, 4, 0], [0, 5, 1, 4], [3, 2, 1, 0], [0, 3]], stacks: [[0, 2, 4, 6, 8], [0, 2, 4, 6]], span: 16, rhythm: 'comp', vel: 78, strum: 6, root: false },
    bass: 'sur_kick', dust: 'break' },
  { id: 'marteau', name: 'MARTEAU', bpm: 180, swing: 0, root: 1, scale: 4, steps: 32, mut: 0.15, crash: true, vel: 'machine', acc: [0, 8],
    drums: [[[D.K, '9000900090009000', 124, 127], [D.OH, '0090009000900090', 80, 95], [D.CP, '0000900000009000', 100, 110], [D.HH, '0303030303030303', 40, 56]]],
    fills: ['kicks', 'stutter'], pad: { progs: [[0, 5], [0, 6, 5, 4], [0, 3]], stacks: [[0, 4, 7], [0, 2, 4]], span: 16, rhythm: 'hoover', vel: 88, par: true },
    bass: 'sur_kick', dust: 'stab' },
  { id: 'soie', name: 'SOIE', bpm: 122, swing: 28, root: 0, scale: 1, steps: 32, mut: 0.2, vel: 'machine', acc: [0, 8],   /* (deep house) */
    drums: [[[D.K, '9000900090009000', 108, 118], [D.CP, '0000900000009000', 96, 106], [D.OH, '0090009000900090', 80, 92], [D.HH, '3333333333333333', 40, 56], [D.SH, '2222222222222222', 30, 42], [D.RIM, '0000000300000030', 60, 76]]],
    fills: ['hat'], pad: { progs: [[0, 3], [0, 3, 6, 2], [1, 4], [0, 6, 5, 3]], stacks: [[0, 2, 4, 6, 8], [0, 2, 4, 6]], span: 16, rhythm: 'stab', vel: 84, par: true, root: false },
    bass: 'autour', dust: 'stab' },
  { id: 'paillettes', name: 'PAILLETTES', bpm: 124, swing: 40, root: 9, scale: 1, steps: 32, mut: 0.2, vel: 'machine', acc: [0, 4, 8, 12],   /* (french touch, filter house) */
    drums: [[[D.K, '9000900090009000', 116, 124], [D.CP, '0000900000009000', 106, 116, { nud: -4 }], [D.OH, '0090009000900090', 86, 98], [D.HH, '5353535353535353', 48, 70], [D.SH, '0303030303030303', 34, 46]]],
    fills: ['roll', 'hat'], pad: { progs: [[0, 3], [0, 5], [3, 4], [5, 6]], stacks: [[0, 2, 4, 6], [0, 2, 4, 6, 8]], span: 16, rhythm: 'pump', vel: 90 },
    bass: 'octaves', dust: 'stab' },
  { id: 'spirale', name: 'SPIRALE', bpm: 128, swing: 0, root: 4, scale: 2, steps: 32, mut: 0.12, vel: 'machine', acc: [0, 8],   /* (hypnotic techno) */
    drums: [[[D.K, '9000900090009000', 116, 124], [D.HH, '7777777777777777', 50, 66], [D.OH, '0090009000900090', 82, 94], [D.RD, '9000900090009000', 56, 64]]],
    poly: [[D.RIM, 5, 2, 80], [D.CG, 7, 3, 72], [D.BL, 3, 1, 60], [D.TL, 7, 2, 76]],
    fills: ['hat'], pad: { progs: [[0]], stacks: [[0, 2, 4], [0, 4, 7]], span: 32, rhythm: 'dub', vel: 70, par: true },
    bass: 'pedale', dust: 'glitch' },
  { id: 'epure', name: 'ÉPURE', bpm: 124, swing: 16, root: 2, scale: 0, steps: 32, mut: 0.15, vel: 'machine', acc: [0],   /* (minimal, microhouse) */
    drums: [[[D.K, '9000900090009000', 110, 118], [D.RIM, '0000900000009000', 84, 94], [D.HH, '0030003000300030', 50, 64], [D.SH, '1010101010101010', 30, 40]]],
    poly: [[D.CG, 5, 2, 70], [D.BL, 7, 2, 58], [D.RIM, 3, 1, 64]],
    fills: ['hat'], pad: { progs: [[0], [0, 5]], stacks: [[0, 2, 4, 6]], span: 32, rhythm: 'rare', vel: 70 },
    bass: 'pedale', dust: 'glitch' },
  { id: 'aurore', name: 'AURORE', bpm: 138, swing: 0, root: 11, scale: 0, steps: 32, mut: 0.15, crash: true, vel: 'machine', acc: [2, 6, 10, 14],   /* (trance) */
    drums: [[[D.K, '9000900090009000', 118, 124], [D.OH, '0090009000900090', 90, 100], [D.CP, '0000900000009000', 104, 112], [D.HH, '5555555555555555', 44, 60], [D.RD, '0090009000900090', 50, 60]]],
    fills: ['roll'], pad: { progs: [[0, 5, 6], [0, 5, 2, 6], [5, 6, 0], [0, 6, 5, 6]], stacks: [[0, 2, 4], [0, 2, 4, 7]], span: 8, rhythm: 'gate', vel: 88 },
    bass: 'roulante', dust: 'stab' },
  { id: 'gouffre', name: 'GOUFFRE', bpm: 140, swing: 0, root: 5, scale: 2, steps: 32, mut: 0.25, vel: 'trois',   /* (dubstep, half-time) */
    drums: [[[D.K, '9000000000300000', 110, 124], [D.SN, '0000000090000000', 118, 124], [D.HH, '6060606060606060', 42, 88], [D.OH, '0000000300000000', 80, 92], [D.SN, '0000000000000200', 26, 36]],
    [[D.K, '9000000000000300', 110, 124], [D.SN, '0000000090000000', 118, 124], [D.HH, '5555555555555555', 42, 88, { rat: 0.15 }], [D.RIM, '0003000000000030', 60, 80]]],
    fills: ['stutter', 'roll'], pad: { progs: [[0], [0, 1], [0, 5]], stacks: [[0, 4], [0, 2, 4]], span: 32, rhythm: 'pad', vel: 60 },
    bass: 'half', dust: 'glitch' },
  { id: 'acier', name: 'ACIER', bpm: 174, swing: 0, root: 4, scale: 0, steps: 32, mut: 0.3, vel: 'trois',   /* (neurofunk, dark dnb: two-step neuro, fifths) */
    drums: [[[D.K, '9000000900000000', 110, 124], [D.SN, '0000900000009000', 118, 124], [D.SN, '0003000000030000', 26, 36, { nud: -4 }], [D.HH, '7070707070707070', 42, 88], [D.SN2, '0000000000000030', 70, 90, { rat: 0.3 }]]],
    fills: ['stutter', 'roll'], pad: { progs: [[0], [0, 5], [0, 1]], stacks: [[0, 4]], span: 32, rhythm: 'pad', vel: 58 },
    bass: 'half', dust: 'glitch' },
  { id: 'ondee', name: 'ONDÉE', bpm: 174, swing: 0, root: 6, scale: 1, steps: 32, mut: 0.25, vel: 'trois',   /* (liquid dnb) */
    drums: [[[D.K, '9000000000900000', 104, 120], [D.SN, '0000900000009000', 116, 124], [D.SN, '0003000000030000', 26, 36, { nud: -4 }], [D.RD, '9090909090909090', 50, 72], [D.SH, '0303030303030303', 30, 42]]],
    fills: ['roll'], pad: { progs: [[0, 3], [0, 5, 3, 4], [1, 4, 0]], stacks: [[0, 2, 4, 6, 8]], span: 16, rhythm: 'pad', vel: 66, par: true, root: false, strum: 3 },
    bass: 'half', dust: 'stab' },
  { id: 'mirage', name: 'MIRAGE', bpm: 92, swing: 0, root: 7, scale: 3, steps: 32, mut: 0.15, vel: 'machine', acc: [0, 8],   /* (dreamwave: kick 1 and 3, major 1-4-5) */
    drums: [[[D.K, '9000000090000000', 112, 120], [D.RIM, '0000900000009000', 96, 106], [D.SN, '0000900000009000', 100, 108], [D.HH, '3030303030303030', 40, 56]]],
    fills: ['toms'], pad: { progs: [[0, 3, 4], [0, 3, 4, 3], [0, 5, 3, 4]], stacks: [[0, 2, 4], [0, 2, 4, 6]], span: 16, rhythm: 'pad', vel: 76 },
    bass: 'octaves', dust: 'melo' },
  { id: 'spectre', name: 'SPECTRE', bpm: 132, swing: 0, root: 4, scale: 0, steps: 32, mut: 0.15, crash: true, vel: 'machine', acc: [0, 4, 8, 12],   /* (darksynth: iv-i, a galloping bass) */
    drums: [[[D.K, '9000900090009000', 118, 124], [D.SN, '0000900000009000', 116, 124], [D.HH, '0090009000900090', 70, 86], [D.HH, '0000000000000303', 44, 52]]],
    fills: ['toms', 'roll'], pad: { progs: [[0, 3], [3, 0], [0, 5, 3, 6], [0, 3, 5, 4]], stacks: [[0, 2, 4]], span: 16, rhythm: 'pad', vel: 80 },
    bass: 'galop', dust: 'stab' },
  { id: 'pellicule', name: 'PELLICULE', bpm: 92, swing: 18, root: 5, scale: 3, steps: 32, mut: 0.2, vel: 'jouee',   /* (Boards of Canada: boom bap, fifths, nostalgia) */
    drums: [[[D.K, '9000000900900000', 100, 116], [D.SN, '0000900000009000', 100, 116, { nud: 4 }], [D.HH, '6060606060606060', 44, 70], [D.SH, '0002000200020002', 28, 40]]],
    fills: ['toms'], pad: { progs: [[0, 5], [0, 3], [5, 3, 0, 4], [0, 1]], stacks: [[0, 4], [0, 1, 4], [0, 4, 8]], span: 8, rhythm: 'swell', vel: 66 },
    bass: 'sur_kick', dust: 'melo' },
  { id: 'braise', name: 'BRAISE', bpm: 112, swing: 32, root: 1, scale: 1, steps: 32, mut: 0.2, vel: 'jouee',   /* (amapiano: shakers, soft kick, log drum) */
    drums: [[[D.K, '9000900090009000', 84, 96], [D.SH, '7575757575757575', 34, 64], [D.RIM, '0003003000300030', 72, 92], [D.CP, '0000900000009000', 88, 100], [D.OH, '0030003000300030', 50, 64], [D.CG, '0000000300000030', 60, 80]]],
    fills: ['toms'], pad: { progs: [[1, 4, 0], [0, 3], [1, 4], [0, 5, 1, 4]], stacks: [[0, 2, 4, 6, 8]], span: 8, rhythm: 'stab', vel: 82, par: true, root: false },
    bass: 'log', dust: 'stab' },
  { id: 'bitume', name: 'BITUME', bpm: 176, swing: 0, root: 4, scale: 2, steps: 32, mut: 0.15, crash: true, vel: 'machine', acc: [0, 8],   /* (free party, hardtek, tribe) */
    drums: [[[D.K, '9000900090009000', 122, 127], [D.OH, '0090009000900090', 80, 94], [D.HH, '3333333333333333', 40, 54]],
    [[D.K, '9000900090009000', 122, 127], [D.OH, '0090009000900090', 80, 94], [D.TL, '0000000300300000', 76, 92], [D.TH, '0030000000000300', 76, 92]]],
    poly: [[D.TL, 5, 2, 84], [D.CG, 3, 1, 76]],
    fills: ['kicks', 'roll'], pad: { progs: [[0], [0, 1]], stacks: [[0, 4, 7]], span: 32, rhythm: 'rare', vel: 80 },
    bass: ['sur_kick', 'acid303'], dust: 'stab' },
  { id: 'chrome', name: 'CHROME', bpm: 128, swing: 0, root: 9, scale: 0, steps: 32, mut: 0.2, vel: 'machine', acc: [0, 6],   /* (electro, electroclash: the 808 kick broken) */
    drums: [[[D.K, '9000009000909000', 116, 124], [D.CP, '0000900000009000', 108, 116], [D.HH, '9090909090909090', 56, 76], [D.RIM, '0000000300000300', 64, 80]]],
    fills: ['roll'], pad: { progs: [[0], [0, 6], [0, 5]], stacks: [[0, 2, 4]], span: 16, rhythm: 'rare', vel: 80 },
    bass: 'galop', dust: 'glitch' },
  { id: 'ether', name: 'ÉTHER', bpm: 80, swing: 0, root: 2, scale: 5, steps: 64, mut: 0.1, vel: 'jouee',   /* (ambient: no beat, long chords, a pedal) */
    drums: [[[D.SH, '0000000200000002', 22, 30], [D.BL, '0000000000000100', 30, 40]]],
    fills: [], pad: { progs: [[0, 4], [0, 1], [0, 5, 3]], stacks: [[0, 2, 4, 8], [0, 4, 8]], span: 32, rhythm: 'pad', vel: 58, strum: 8 },
    bass: 'pedale', dust: 'melo' }
];
/* the bus: what one track leaves the next (kick, snare, hats, accents: steps; root: the chord's root a step (MIDI
 * 36..47 + its octave) or -1; next: the next chord's root) */
const genBus = steps => ({ kick: new Set(), snare: new Set(), hat: new Set(), acc: new Set(), root: Array(steps).fill(-1), next: Array(steps).fill(-1), drums: false, pad: false });

/* ---- drums ---- */
/* (the FM-1 swings only the notes on the grid: a note pushed off it on an odd step takes its swing with it) */
const gSwNud = (g, st, nud) => nud && st % 2 === 1 && g.swing ? nud + Math.round(g.swing * 48 / 100) : nud;
const gProb = (d, dn) => d >= 9 ? 1 : d <= 0 ? 0 : Math.pow(d / 9, 1.6 - dn * 1.2);
const gEuclid = (k, n, rot) => [...Array(n)].map((_, i) => ((i + rot) * k) % n < k);
/* the fills: a kind (the genre's, or one of the common ones), then drawn with its own parameters each take: which
 * snare (SN, SN 2, CLAP), which toms order, the rhythm cell (16ths, 8ths, ratchets as 32nds or triplets), rising or
 * falling, where it starts. A take keeps a small fill (bar 4) and a big one (bar 8) of different kinds, so the
 * fills are not always the same and still come back where they belong */
const G_FILLS_ALL = ['roll', 'toms', 'call', 'flam', 'triplet', 'build', 'cut'];
function genFill(kind, R, from) {
  const f = [], len = 16 - from, sn = R.pickOf([D.SN, D.SN, D.SN2, D.CP]), up = R.chance(0.75);
  const vel = (st, lo = 60, hi = 118) => { const x = (st - from) / Math.max(1, len - 1); return lo + (hi - lo) * (up ? x : 1 - x * 0.6); };
  const cell = R.pickOf(['1111', '1011', '1101', '1010', '1110']);
  if (kind === 'roll') { const r32 = R.chance(0.4); for (let st = from; st < 16; st++) if (cell[(st - from) % 4] === '1' || st >= 14) f.push([st, sn, vel(st), st === 15 ? 2 + R.ri(3) : r32 ? 2 : 1]); }
  else if (kind === 'toms') { const ord = R.pickOf(['HHLL', 'HLHL', 'SHHL', 'HLLL', 'SHLL', 'LHLH']);
    for (let st = from; st < 16; st++) { if (cell[(st - from) % 4] !== '1' && st < 15) continue; const c = ord[Math.floor((st - from) * 4 / len)]; f.push([st, c === 'H' ? D.TH : c === 'L' ? D.TL : sn, vel(st, 84, 120), st === 15 && R.chance(0.4) ? 2 : 1]); } }
  else if (kind === 'stutter') for (let st = from; st < 16; st++) f.push([st, (st - from) % 2 ? sn : D.K, 95 + (st - from) * 6, 2 + R.ri(3)]);
  else if (kind === 'kicks') for (let st = from; st < 16; st++) f.push([st, D.K, 110 + (st - from) * 4, 1 + Math.min(3, (st - from) >> 1)]);   /* (a kick roll that speeds up) */
  else if (kind === 'hat') f.push([12, D.HH, 90, 3], [13, D.HH, 80, 2], [14, D.OH, 104, 1], [15, sn, 100, R.pickOf([2, 3, 4])]);
  else if (kind === 'call') { const at = R.pickOf([[13, 15], [12, 14, 15], [13, 14], [11, 13, 15]]); for (const st of at) f.push([st, sn, 104 + R.ri(16), 1]); f.push([R.pickOf([14, 12]), D.K, 112, 1]); }   /* (a syncopated answer) */
  else if (kind === 'flam') for (const st of R.pickOf([[12, 14, 15], [14, 15], [10, 12, 14, 15]])) f.push([st, R.chance(0.5) ? D.CP : sn, 100 + R.ri(20), 2]);
  else if (kind === 'triplet') for (let st = from; st < 16; st += 2) f.push([st, R.chance(0.5) ? sn : R.pickOf([D.TH, D.TL]), vel(st, 80, 120), 3]);   /* (3 in an 8th: a triplet feel) */
  else if (kind === 'build') { for (let st = from; st < 16; st++) { const q = (st - from) / len; if (q < 0.5 && (st - from) % 2) continue; f.push([st, sn, vel(st, 50, 122), q >= 0.75 ? 2 : 1]); } }   /* (8ths, then 16ths, then 32nds) */
  else if (kind === 'cut') for (let st = from; st < 16; st++) { if (!R.chance(0.7)) continue; f.push([st, R.pickOf([D.K, sn, sn, D.SN2]), 90 + R.ri(30), R.pickOf([1, 1, 2, 3, 4])]); }   /* (the break cut up) */
  return f;
}
/* a hit's velocity by the genre's model: d the digit, lo..hi the lane's range, acc the step accented (machine) */
function gVel(model, pad, d, lo, hi, q, acc, R, hum) {
  const mean = lo + (hi - lo) * (d - 1) / 8;
  if (model === 'machine') return (d >= 6 ? hi : lo) - 10 + (acc ? Math.round(10 * hum * 2) : 0);
  if (model === 'trois' && (pad === D.HH || pad === D.OH || pad === D.RD || pad === D.SH)) return (q % 4 === 0 ? 88 : q % 2 === 0 ? 65 : 42) + (R.r() - 0.5) * 8 * hum * 2;
  if (model === 'trois' && (pad === D.SN || pad === D.CP) && d >= 9) return 124 - R.ri(4);
  return mean + (R.r() + R.r() - 1) * 7 * hum * 2;                          /* (jouee: around the mean, sd ~7 at groove 50) */
}
/* what may move, pad by pad (the research for Loup, 2026-12-21): the kick and the backbeat make the genre and stay (guides:
 * "keep kick and snare stable"; Skynet: kick written, not euclidean); the closed hats move most (velocity, ghosts,
 * rolls), the percussions nearly as much (looser, polymetric), the ghost snares half, the open hats a little (they
 * mark the off-beat). A bar varies by its place in an 8-bar phrase (drummers vary most at bars 4 and 8: GMD
 * 0.60 / 0.62, least right after the 1) */
const gMob = (pad, d) => pad <= 1 ? 0.15 : (pad === D.SN || pad === D.CP) ? (d >= 9 ? 0 : 0.6) : pad === D.HH ? 1 : pad === D.OH ? 0.35 : pad === D.CR ? 0 : 0.9;
const G_PHRASE = [0, 0.6, 0.3, 1.4, 0.15, 0.8, 0.4, 1.6];
function genDrums(g, R, s, dn, vr, hum) {
  const P = genPat(s), n = s / 16, form = gForm(n), fc = gFillCond(n);
  /* (a take of its own: the kit's soft steps weighed again (x0.5..1.5), the core ones (9) and the empty ones (0) kept,
   * and sometimes a spice: a percussion on a euclid of 3, 5 or 7 over 16, its own rotation) */
  const kit = R.pickOf(g.drums).map(([pad, w, ...rest]) => [pad, w.split('').map(c => +c === 0 || +c >= 9 ? c : String(clamp(Math.round(+c * (1 + (R.r() * 2 - 1) * 0.6 * gMob(pad, +c))), 1, 8))).join(''), ...rest]);
  if (g.drums[0].length > 2 && R.chance(0.55)) { const k = R.pickOf([3, 5, 7]), rot = R.ri(16), e = gEuclid(k, 16, rot);
    kit.push([R.pickOf([D.SH, D.CG, D.RIM, D.BL, D.TH]), e.map((x, i) => x && i % 4 ? '4' : '0').join(''), 52, 76]); }
  /* the motif: one bar; each lane-step gets its threshold once, so the density only adds or removes, the motif stays */
  const thr = () => kit.map(() => [...Array(16)].map(() => R.r()));
  const play = (lane, st, u) => { const d = +lane[1][st]; return d && u < gProb(d, dn) ? d : 0; };
  const U = thr(), A = kit.map((l, li) => [...Array(16)].map((_, st) => play(l, st, U[li][st])));
  const accs = new Set(g.acc || []); if (g.vel === 'machine' && R.chance(0.5)) accs.add(R.pickOf([2, 6, 10, 14]));
  const pool = g.fills.length ? [...g.fills, ...g.fills, ...G_FILLS_ALL.filter(k => !g.fills.includes(k) && (k !== 'cut' || g.mut >= 0.3))] : [];
  const fillS = pool.length ? R.pickOf(pool) : null, fillB = pool.length ? R.pickOf(pool.filter(k => k !== fillS)) || fillS : null;   /* (the small fill, the big one) */
  const fromS = R.pickOf([12, 12, 14, 13]), fromB = R.pickOf([8, 12, 12, 10]);
  for (let b = 0; b < n; b++) {
    const o = b * 16, role = form[b], V = thr();
    const bar = A.map((row, li) => row.map((d, st) => {
      const raw = +kit[li][1][st];
      if (!b || raw >= 9 || raw === 0) return d;
      return R.chance(vr * 2 * g.mut * gMob(kit[li][0], raw) * G_PHRASE[b % 8]) ? play(kit[li], st, V[li][st]) : d;   /* (a variation: a few steps again, by the pad's mobility and the bar's place) */
    }));
    const big = n < 4 ? R.chance(0.5) : b % 8 === 7, fillFrom = big ? fromB : fromS;
    const fills = role === 'B' && fillS ? genFill(big ? fillB : fillS, R, fillFrom) : [];
    const open = new Set(); kit.forEach((l, li) => { if (l[0] === D.OH) bar[li].forEach((d, st) => { if (d) open.add(st); }); });
    kit.forEach((l, li) => {
      const [pad, , lo, hi, op = {}] = l;
      for (let st = 0; st < 16; st++) {
        const d = bar[li][st]; if (!d) continue;
        if (pad === D.HH && open.has(st)) continue;                                   /* (the open hat chokes the closed one) */
        if (g.skip1 && b % 2 === 1 && pad === D.K && st === 0) continue;              /* (2-step: no kick on the 1 of the 2nd bar) */
        if (fills.length && fc === 0 && st >= fillFrom && pad !== D.HH && pad !== D.OH && pad !== D.K) continue;   /* (the fill replaces the snares) */
        const kick = pad <= 1, v = gVel(g.vel, pad, d, lo, hi, st, accs.has(st), R, hum);
        const cond = d < 9 && op.cnd && R.chance(op.cnd) ? R.pickOf([cPct(50), cPct(70), cAB(1, 2), cAB(2, 2)]) : 0;
        P.put(o + st, pad === D.OH ? 1.5 : pad === D.HH ? 0.5 : 0.75, pad, v, cond, op.rat && d < 9 && R.chance(op.rat) ? 2 + R.ri(2) : 1, d >= 9 ? 9 : 2 + Math.round(d / 2), kick ? 0 : gSwNud(g, st, Math.round((op.nud || 0) * hum * 2)));
      }
    });
    for (const [st, pad, v, rat] of fills) P.put(o + st, 0.75, pad, v, fc, rat, 6);
    if (g.crash && b === 0) P.put(o, 2, D.CR, 100, gCrashCond(n), 1, 6);
  }
  if (g.poly && R.chance(0.35 + dn * 0.6)) {                                        /* (a loop of 3, 5 or 7 steps over the bars) */
    const [pad, len, k, v] = R.pickOf(g.poly), e = gEuclid(k, len, R.ri(len));
    for (let st = 0; st < s; st++) if (e[st % len] && st % 4) P.put(st, 0.5, pad, v - (st % 2 ? 8 : 0), 0, 1, 3);
  }
  return P;
}

/* ---- chords: the colour of the genre, spaced as the harmonic series wants (wide in the low end), between 50 and 76,
 * voice-led (the inversion that moves least) or moved in a block (parallel, chord memory) ---- */
function gSpaceBad(c) { let bad = 0; for (let i = 1; i < c.length; i++) { const gap = c[i] - c[i - 1], lo = c[i - 1]; if (lo < 60 && gap < 5 || lo < 67 && gap < 3 || gap < 1) bad++; } return bad; }
function gVoice(sc, root, deg, stack, prev, move) {
  const base = stack.map(k => gDeg(sc, 48 + root, deg + k)).sort((a, b) => a - b);
  let best = base, bc = 1e9;
  for (let inv = 0; inv < base.length; inv++) for (const sh of [-24, -12, 0, 12]) {
    const c = base.map((x, i) => x + (i < inv ? 12 : 0) + sh).sort((a, b) => a - b);
    if (c[0] < 50 || c[c.length - 1] > 79 || c.some((x, i) => i && x === c[i - 1])) continue;
    const mid = c.reduce((a, x) => a + x, 0) / c.length;
    let cost = (prev ? c.reduce((a, x, i) => a + Math.abs(x - prev[Math.min(i, prev.length - 1)]), 0) : 0) + Math.abs(mid - 64) * 0.8 + gSpaceBad(c) * 9;
    if (prev) {        /* (the top voice is heard as a melody: it should move, mostly by step: real pads 12 % static, 52 % by step) */
      const dt = Math.abs(c[c.length - 1] - prev[prev.length - 1]);
      cost += dt === 0 ? (move ? 40 : 3) : dt <= 2 ? 0 : dt <= 4 ? 1.2 : 2.5 + (dt - 4) * 0.5;
    }
    if (cost < bc) { bc = cost; best = c; }
  }
  return best;
}
/* the rhythm of the chords in a span: [step, length, velocity offset, condition] */
function gChordHits(kind, R, span, bars) {
  const h = [];
  if (kind === 'swell') { h.push([0, span, 0, 0]); if (span >= 16 && R.chance(0.5)) h.push([span - 4, 3, -14, cPct(50)]); }
  else if (kind === 'stab') { const rh = R.pickOf([[0, 3, 6], [3, 6], [2, 5], [0, 6], [3, 7]]); for (const x of rh) if (x < span) h.push([x, R.chance(0.6) ? 1 : 1.5, x ? -6 : 0, 0]); }
  else if (kind === 'dub') { const at = R.pickOf([[2, 10], [6, 14], [2, 6, 14]]); for (let b = 0; b * 16 < span; b++) for (const x of at) {        /* (stabs on the off-beats, their echoes softer, by chance) */
    const st = b * 16 + x; if (st >= span) continue; h.push([st, 1, 0, 0]); h.push([st + 3, 1, -22, cPct(70)]); if (R.chance(0.6)) h.push([st + 6, 1, -36, cPct(50)]); } }
  else if (kind === 'pump') { if (R.chance(0.5)) for (let x = 0; x < span; x += 2) h.push([x, 1.5, x % 4 ? -12 : 0, 0]); else { h.push([0, span, 0, 0]); for (let x = 4; x < span; x += 4) h.push([x - 1, 0.5, -24, cPct(60)]); } }
  else if (kind === 'rare') { h.push([0, 1, 0, cAB(1, 2)]); if (R.chance(0.6)) h.push([10, 1, -10, cPct(50)]); }
  else if (kind === 'pad') h.push([0, span, 0, 0]);
  else if (kind === 'gate') { const gt = R.pickOf(['1011011010110101', '1101101101101011', '1011101110111010']); for (let x = 0; x < span; x++) if (gt[x % 16] === '1') h.push([x, 0.5, x % 4 ? -14 : 0, 0]); }   /* (the trance gate) */
  else if (kind === 'comp') { h.push([0, span - 0.5, 0, 0]); if (R.chance(0.6) && span >= 16) h.push([R.pickOf([10, 11, 14]), 2, -16, cPct(70)]); }
  else if (kind === 'hoover') for (let x = 0; x < span; x += 4) h.push([x, 2, x % 8 ? -10 : 0, 0]);   /* (the hoover on the beats) */
  return h.filter(([x]) => x < span);
}
/* how the chords move (from the research for Loup, 2026-12-21): the top voice moves by step; the notes two chords
 * share are held, not struck again (sustained pads); a chord change can be pushed an 8th or a 16th early, the bass
 * with it (house, garage, trance: "pushed chords"); the phrase's last chord can be another one, a turnaround ("a
 * different chord in the 8th bar"); a sustained chord can come in suspended (4th) and resolve to its 3rd; a chord that
 * stays (techno) is revoiced so its top voice moves; the rhythm changes where the phrase ends (bars 4 and 8) */
const G_SUSTAIN = { pad: 1, swell: 1, comp: 1 };
function genPad(g, R, s, sc, root, bus, vr, hum) {
  const P = genPat(s), c = g.pad, stack0 = R.pickOf(c.stacks), sus = G_SUSTAIN[c.rhythm];
  /* (a take of its own: the progression started on another of its chords, or one chord swapped for its relative a third away) */
  let prog = [...R.pickOf(c.progs)];
  if (prog.length > 1 && R.chance(0.3)) { const r = R.ri(prog.length); prog = [...prog.slice(r), ...prog.slice(0, r)]; }
  if (prog.length > 2 && R.chance(0.35)) { const i = 1 + R.ri(prog.length - 1); prog[i] += R.chance(0.5) ? 2 : -2; }
  const stack = c.root === false && stack0.length >= 4 ? stack0.slice(1) : stack0;          /* (rootless: the bass has it) */
  let span = 32; while (span > 4 && span > Math.min(c.span, s / prog.length)) span >>= 1;                               /* (a chord: 4 steps, half a bar, 1 bar or 2: its changes on the bars, 3 chords too) */
  const nch = Math.max(1, Math.round(s / span));
  const degs = [...Array(nch)].map((_, k) => prog[k % prog.length]);
  if (nch >= 4 && R.chance(prog.length > 1 ? 0.4 : 0.2) || nch >= 2 && prog.length === 1 && s >= 32 && R.chance(0.3)) {                                   /* (the turnaround: the last chord another) */
    const alt = [4, 6, 2, 5, 3].filter(d => d !== degs[nch - 1] && d !== degs[0]); degs[nch - 1] = R.pickOf(alt);
  }
  /* pushed changes: how early (steps) this take pushes, and which changes */
  const pushable = { stab: 0.55, pump: 0.45, comp: 0.5, gate: 0.4, pad: 0.35, swell: 0.3 }[c.rhythm] || 0;
  const pa = R.chance(pushable) ? R.pickOf([2, 2, 1]) : 0;
  const starts = degs.map((_, k) => k * span - (k && pa && R.chance(0.7) ? pa : 0)); starts.push(s);
  let prev = null, shape = null, held = new Map(); const hitsA = gChordHits(c.rhythm, R, span, s / 16);
  for (let k = 0; k < nch; k++) {
    const deg = degs[k], nx = degs[(k + 1) % nch], rt = gDeg(sc, 36 + root, deg), nrt = gDeg(sc, 36 + root, nx);
    let ch;
    if (c.par && shape && k && deg === degs[k - 1] && R.chance(0.5)) {          /* (the same chord again: the same shape turned over, its top voice moves) */
      ch = R.chance(0.5) ? [...prev.slice(1), prev[0] + 12] : [prev[prev.length - 1] - 12, ...prev.slice(0, -1)]; while (ch[0] < 50) ch = ch.map(x => x + 12); while (ch[ch.length - 1] > 79) ch = ch.map(x => x - 12); }
    else if (c.par && shape) { ch = shape.map(x => x + (rt - shape.rt)); while (ch[0] < 50) ch = ch.map(x => x + 12); while (ch[ch.length - 1] > 79) ch = ch.map(x => x - 12); }
    else { ch = gVoice(sc, root, deg, stack, prev, k > 0 && deg === degs[k - 1] && R.chance(0.6)); if (c.par) { shape = [...ch]; shape.rt = rt; } }
    prev = ch;
    const first = k * span, a = starts[k], z = starts[k + 1];
    for (let st = a; st < z; st++) { bus.root[st] = fold(rt, 36, 47); bus.next[st] = fold(nrt, 36, 47); }
    const endBar = Math.floor((first + span) / 16), atEnd = endBar % 4 === 0;
    const hits = k && R.chance(vr * (atEnd ? 1 : 0.25)) ? gChordHits(c.rhythm, R, span, s / 16) : hitsA;   /* (the rhythm changes where the phrase ends) */
    /* a suspension: the 3rd comes in as the 4th and falls to it at half the chord (sustained, not parallel, a 3rd in the stack) */
    const third = gDeg(sc, 0, deg + 2) % 12, s4 = gDeg(sc, 0, deg + 3) % 12;
    const susp = sus && !c.par && k && stack.includes(2) && !stack.includes(3) && R.chance(0.3) ? ch.findIndex(n => n % 12 === third) : -1;
    const nheld = new Map(), turn = span >= 32 && R.chance(0.5) ? [ch[ch.length - 1] - 12, ...ch.slice(0, -1)].map(x => x < 50 ? x + 12 : x).sort((p, q) => p - q) : null;   /* (a long chord: its 2nd bar turned over) */
    for (const [h, len, dv, cond] of hits) {
      const at = h ? first + h : a; if (at < a || at >= z) continue;
      (turn && h >= 16 ? turn : ch).forEach((n, i) => {
        const L = Math.max(0.5, Math.min(len + (h ? 0 : first - a), z - at) - 0.1), v = c.vel + dv - i * 2, pr = 8 - (h ? 1 : 0) - (i > 3 ? 2 : 0);
        const strum = gSwNud(g, at, Math.round((c.strum || 0) * i * hum * 2));
        if (sus && !h && held.has(n) && i !== susp) { const o = held.get(n); o.len = Math.round((at + L) * 96) - o.at; nheld.set(n, o); return; }   /* (a common note held over) */
        if (i === susp && !h) {
          const up = n + ((s4 - third + 12) % 12), half = Math.max(1, Math.floor(L / 2));
          P.put(at, half - 0.05, up, v, cond, 1, pr, strum); P.put(at + half, L - half, n, v - 6, cond, 1, pr);
          return;
        }
        P.put(at, L, n, v, cond, 1, pr, strum);
        if (sus && !h && L >= (z - at) - 0.2) nheld.set(n, P.notes[P.notes.length - 1]);
      });
    }
    held = nheld;
    if (c.rhythm === 'swell' && R.chance(0.4)) P.put(first + 2 + R.ri(Math.max(1, span - 3)), 1, fold(gDeg(sc, 72 + root, R.pickOf([0, 2, 4, 6])), 72, 84), 62, cPct(50), 1, 2);
  }
  bus.pad = true;
  return P;
}

/* ---- bass: how it sits with the kick (the genre's), tones of the chord under it, a motif repeated on the chords,
 * the root on the chord changes, one approach note before them (-1, +1, +2, +5 semitones, as in real bass lines),
 * one voice (a note ends where the next starts), 28..50 ---- */
function gTone(sc, root, bus, st, k) {
  const rt = bus.root[st] >= 0 ? bus.root[st] : fold(36 + root, 36, 47);
  return { r: rt, o: rt + 12, oo: rt + 24, 5: gStep(sc, root, rt, 4), 3: gStep(sc, root, rt, 2), 7: gStep(sc, root, rt, 6), b: gStep(sc, root, rt, -1), a: gStep(sc, root, rt, 1), c: rt - 1 }[k];
}
/* the motif of each style: 16 steps (acid303: its own length) of { k: tone, len, ac: accent, sl: slide, rat, v } or null */
const G_BASS = {
  acid303(R, dn) { const L = R.pickOf([16, 16, 16, 12, 14, 15]);              /* (a 303 line: 16 steps, or an odd length that drifts) */
    const m = [...Array(L)].map((_, st) => (!st || R.chance(0.45 + dn * 0.35)) ? { k: R.wpick({ r: 6, o: 4, 5: 1, 3: 1, 7: 1, b: 1 }), ac: R.chance(st % 4 ? 0.3 : 0.15), sl: R.chance(0.25), len: 0.55 } : null);
    m.forEach((x, i) => { if (x && x.sl && m[(i + 1) % L] && R.chance(0.4)) m[(i + 1) % L].k = m[(i + 1) % L].k === 'o' ? 'r' : 'o'; });   /* (slide + octave jump) */
    return m; },
  jump(R, dn) { return [...Array(16)].map((_, st) => (!st || R.chance(0.35 + dn * 0.35)) ? { k: R.wpick({ r: 4, o: 3, oo: 1, 5: 1, 7: 1, c: 1 }), ac: R.chance(0.3), sl: R.chance(0.2), len: R.pickOf([0.4, 0.75]), rat: R.chance(0.12) ? 2 + R.ri(2) : 1 } : null); },
  syncopee(R, dn) { const rh = R.pickOf([[0, 3, 6, 10, 11], [0, 3, 7, 10, 14], [0, 6, 8, 11, 14], [0, 2, 6, 10, 13]]), m = Array(16).fill(null);
    rh.forEach((x, i) => { if (!i || R.chance(0.55 + dn * 0.35)) m[x] = { k: i ? R.wpick({ r: 4, o: 2, 5: 1, 7: 1 }) : 'r', len: R.pickOf([1, 1.5, 2]), sl: R.chance(0.2), ac: !i }; }); return m; },
  contretemps(R, dn) { const m = Array(16).fill(null), dbl = R.chance(0.2 + dn * 0.4); for (let st = 2; st < 16; st += 4) { m[st] = { k: 'r', len: 0.5, ac: true }; if (dbl) m[st + 1] = { k: R.chance(0.3) ? '5' : 'r', len: 0.4, v: -16 }; } return m; },
  roulante(R, dn) { const m = Array(16).fill(null); for (let b = 0; b < 16; b += 4) { m[b + 1] = { k: 'r', len: 0.8, v: -20 }; m[b + 2] = { k: 'r', len: 0.8, ac: true }; m[b + 3] = { k: R.chance(0.15) ? '5' : 'r', len: 0.8 }; } return m; },   /* (KBBB: the 3 after each kick, the 1st softer, never on the kick) */
  octaves(R, dn) { const m = Array(16).fill(null), disco = R.chance(0.4); for (let st = 0; st < 16; st += 2) { m[st] = { k: (st / 2) % 2 ? 'o' : 'r', len: disco ? 0.8 : 1.5, ac: st % 4 === 0 }; if (disco && (st / 2) % 2) m[st + 1] = { k: 'o', len: 0.6, v: -14 }; }
    if (R.chance(0.6)) m[14] = { k: R.pickOf(['5', '7', 'b']), len: 1.5 }; return m; },
  pedale(R, dn) { const m = Array(16).fill(null), at = R.pickOf([[0, 7], [3, 11], [0, 10, 13], [6, 14], [0, 3, 10]]);   /* (one note, a few attacks: minimal, hypnotic) */
    at.forEach((x, i) => { if (!i || R.chance(0.5 + dn * 0.4)) m[x] = { k: 'r', len: R.pickOf([1, 1.5, 2.5]), ac: !i }; }); return m; },
  autour(R, dn) { const m = Array(16).fill(null), at = R.pickOf([[3, 6, 11, 14], [2, 7, 10, 15], [3, 7, 11], [1, 6, 10, 14]]);   /* (around the kick and the stabs: deep house) */
    at.forEach((x, i) => { if (!i || R.chance(0.55 + dn * 0.4)) m[x] = { k: i ? R.wpick({ r: 4, 5: 1, 7: 1, o: 1 }) : 'r', len: R.pickOf([1, 1.5, 2]), ac: !i }; }); return m; },
  log(R, dn) { const m = Array(16).fill(null);                                    /* (the amapiano log drum: x..x...x..x..x.., sliding) */
    /* (a phrase: the root early, a gap, then the answer, syncopated; the next bar moves it) */
    const ans = R.pickOf([[7, 10, 13], [10, 13], [11, 14], [6, 10, 13]]); m[0] = { k: 'r', len: 1.5, ac: true }; if (R.chance(0.4)) m[3] = { k: 'r', len: 0.8 };
    ans.forEach((x, i) => { if (!i || R.chance(0.6 + dn * 0.35)) m[x] = { k: R.wpick({ r: 3, o: 2, 5: 2, 3: 1, 7: 1 }), len: 0.8, sl: R.chance(0.35), ac: x === 10 }; }); return m; },
  galop(R, dn) { const m = Array(16).fill(null), w = R.pickOf([['r', 'r', 'r'], ['r', 'o', 'r'], ['r', 'r', 'o']]);   /* (darksynth, electro: an 8th and two 16ths a beat) */
    for (let b = 0; b < 16; b += 4) [0, 2, 3].forEach((x, i) => { if (!i || R.chance(0.6 + dn * 0.4)) m[b + x] = { k: b === 12 && i === 2 && R.chance(0.5) ? R.pickOf(['5', 'b']) : w[i], len: i ? 0.5 : 0.9, ac: !i }; }); return m; },
  half(R, dn) { return null; },
  sur_kick(R, dn) { return null; }
};
function gMono(P, s) {                                   /* (one voice: a note never rings past the next one's start, but a slide's overlap) */
  const ns = P.notes.sort((a, b) => a.at - b.at);
  for (let i = 0; i < ns.length; i++) { const nx = ns.find((x, j) => j > i && x.at > ns[i].at); if (!nx) { ns[i].len = Math.min(ns[i].len, s * 96 - ns[i].at); continue; }
    ns[i].len = Math.max(12, Math.min(ns[i].len, nx.at - ns[i].at + (ns[i].rat & SEQ_SLIDE ? 10 : -4))); }
  for (let i = ns.length - 1; i > 0; i--) if (ns[i].at === ns[i - 1].at) ns.splice(ns[i].prio > ns[i - 1].prio ? i - 1 : i, 1);
  return P;
}
function genBass(g, R, s, sc, root, bus, dn, vr, hum) {
  const P = genPat(s), n = s / 16, form = gForm(n), bk = Array.isArray(g.bass) ? R.pickOf(g.bass) : g.bass, lo = 28, hi = bk === 'jump' ? 58 : 50;
  const tt = bk === 'acid303', vOf = m => tt ? (m.ac ? 127 : 80) : (m.ac ? 112 : 96) + (m.v || 0);
  const kicks = bus.drums && bus.kick.size ? [...bus.kick].sort((a, b) => a - b) : [...Array(s / 4)].map((_, i) => i * 4).filter(x => bk !== 'half' || x % 16 === 0 || x % 16 === 10);
  const change = st => st > 0 && bus.root[st] >= 0 && bus.root[st] !== bus.root[st - 1];
  const approach = (st, to) => { const iv = +R.wpick({ '-1': 27, 1: 21, 2: 12, 5: 10, '-2': 8 }); return fold(to + iv, lo, hi); };
  if (bk === 'sur_kick' || bk === 'half') {                /* (the bass with the kick: a note on each kick, held to the next: the sub of dnb, boom bap, the gabber kick that IS the bass) */
    const gab = g.id === 'marteau';
    kicks.forEach((st, i) => {
      if (bk === 'half' && i && !R.chance(0.5 + dn * 0.4) && !change(st)) return;
      const nx = kicks[i + 1] !== undefined ? kicks[i + 1] : s, k = change(st) || !i ? 'r' : R.wpick({ r: 6, 5: 1, o: gab ? 0.01 : 1, 3: 1 });
      P.put(st, gab ? 0.9 : Math.max(0.5, nx - st - 0.2), fold(gTone(sc, root, bus, st, k), lo, hi), st % 16 === 0 ? 112 : 100, 0, 1 | (bk === 'half' && i && R.chance(0.25) ? SEQ_SLIDE : 0), 8);
    });
    for (let st = 2; st < s; st++) if (change(st) && R.chance(0.5) && !bus.kick.has(st - 1) && !bus.kick.has(st - 2) && !gab)   /* (an approach, never a 16th next to a kick) */
      P.put(st - 1, 0.9, approach(st - 1, bus.root[st]), 90, 0, 1, 6);
    return gMono(P, s);
  }
  const A = G_BASS[bk](R, dn), Lm = A.length;
  for (let b = 0; b < n; b++) {
    const role = form[b], bar = role === 'A' || tt ? A : A.map((x, q) => q && R.chance(vr * 2 * g.mut * (role === 'V' ? 0.5 : 0.8)) ? G_BASS[bk](R, dn)[R.ri(16)] || null : x);
    for (let q = 0; q < 16; q++) {
      const st = b * 16 + q, m = bar[tt ? st % Lm : q];
      if (change(st + 1) && st + 1 < s && R.chance(0.5) && bk !== 'roulante' && bk !== 'contretemps' && bk !== 'pedale' && !(bk === 'acid303' && !m)) {
        P.put(st, 1.05, approach(st, bus.root[st + 1]), tt ? 80 : 94, 0, 1 | SEQ_SLIDE, 6); continue;
      }
      if (!m) continue;
      if ((bk === 'contretemps' || bk === 'roulante' || bk === 'autour' || bk === 'log') && bus.kick.has(st)) continue;    /* (never on the kick) */
      const k = change(st) && R.chance(0.68) ? 'r' : m.k;                                // (the root where the chord changes)
      const next = bar[tt ? (st + 1) % Lm : (q + 1) % 16], sl = m.sl && next;
      P.put(st, sl ? 1.05 : m.len, fold(gTone(sc, root, bus, st, k), lo, k === 'oo' || k === 'o' ? Math.min(62, hi + 12) : hi), vOf(m), 0, (m.rat || 1) | (sl ? SEQ_SLIDE : 0) | (m.ac ? SEQ_ACCENT : 0), q % 4 === 0 ? 8 : 6);
    }
  }
  return gMono(P, s);
}

/* ---- DUST: slices (60.. = slice 1..) as a break rearranged or chops, or a melody in the key ---- */
function genDustSlices(g, R, s, bus, dn, vr, hum) {
  const P = genPat(s), n = s / 16, form = gForm(n), st0 = g.dust;
  let A;
  if (st0 === 'break') {                     /* (a break in 16 slices, played in order where it is strong, then cut up) */
    A = [...Array(16)].map((_, q) => { const strong = q % 4 === 0 || q === 10;
      if (!strong && !R.chance(0.25 + dn * 0.4)) return null;
      const r = R.r(); return { sl: r < 0.55 ? q : r < 0.8 ? R.pickOf([0, 2, 4, 8, 10, 12]) : -1, len: R.pickOf([1, 1, 2]), rat: R.chance(0.12) ? 2 + R.ri(2) : 1 }; });
    A.forEach((x, q) => { if (x && x.sl < 0) x.sl = q ? (A[q - 1] ? A[q - 1].sl : q) : 0; });   /* (-1: the last slice again, a stutter) */
  } else if (st0 === 'glitch') {
    A = [...Array(16)].map(() => R.chance(0.2 + dn * 0.35) ? { sl: R.ri(16), len: R.pickOf([0.5, 1]), rat: R.chance(0.35) ? 2 + R.ri(3) : 1, cnd: R.chance(0.25) ? cPct(50) : 0 } : null);
  } else {                                   /* (chops: 2 to 4 slices, a rhythm away from the kick, answered at the end) */
    const set = [...Array(2 + R.ri(3))].map(() => R.ri(8)), at = R.pickOf([[2, 5, 7, 11, 14], [3, 6, 9, 14], [1, 5, 8, 13], [2, 6, 10, 14], [3, 7, 10]]);
    A = Array(16).fill(null); at.forEach((x, i) => { if (!i || R.chance(0.55 + dn * 0.4)) A[x] = { sl: set[i % set.length], len: R.pickOf([1, 2]), rat: R.chance(0.1) ? 2 : 1 }; });
  }
  for (let b = 0; b < n; b++) {
    const role = form[b];
    for (let q = 0; q < 16; q++) {
      let m = A[q];
      if (role !== 'A' && q >= 8 && R.chance(vr * 0.25)) m = m ? { ...m, sl: (m.sl + 1 + R.ri(7)) % 16 } : R.chance(0.3) ? { sl: R.ri(16), len: 1, rat: role === 'B' ? 3 : 1 } : null;
      if (!m) continue;
      P.put(b * 16 + q, m.len, 60 + m.sl, (q % 4 ? 92 : 108) + (R.r() - 0.5) * hum * 16, m.cnd || 0, m.rat || 1, q % 4 ? 5 : 6, 0);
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
      P.put(st, len, fold(note, 60, 86), (q % 4 ? 90 : 106) + (R.r() - 0.5) * hum * 16, 0, 1, q % 4 ? 5 : 6, 0);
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
/* ---- sections (Loup: "un sélecteur pour choisir entre intro, break, drop, main, outro"): the same take (same motifs,
 * same chords, same tempo) shaped as a part of the track, so the parts of one song go in different patterns. MAIN is the
 * take as it is; the others thin it or add to it by the place in the pattern (x 0..1), as producers arrange: an intro
 * starts on the kick and the hats and lets the bass come in halfway, the backbeat at the end; a build drops the
 * backbeat for a snare roll that speeds up (4ths, 8ths, 16ths, ratchets), rising, the kick and the bass out at the end;
 * a drop is denser, the crash on the 1, harder; a break has no kick, the bass one held root a chord, the chords in
 * front, the snares back only at the end; an outro is the intro backwards. The tracks not ticked stay as they are. */
const G_SECS = ['main', 'intro', 'build', 'drop', 'break', 'outro'];
const G_SEC_DN = { intro: -0.15, build: 0, drop: 0.25, break: -0.25, outro: -0.1 };
const G_BACK = new Set([D.SN, D.CP, D.SN2, D.RIM, D.TL, D.TH, D.CR]);   /* (the backbeat, its fills, the crash) */
function gSection(sec, t, P, s, R, g, bus, sc, root) {
  if (!sec || sec === 'main') return;
  const T = s * 96, x = n => n.at / T, keep = f => { const k = P.notes.filter(f); P.notes.length = 0; P.notes.push(...k); };
  const vel = (n, f) => { n.vel = clamp(Math.round(f), 1, 127); };
  const lastBar = s >= 32 ? T - 1536 : T - 384;                          /* (the bar before the next part: its last 4 steps on 16) */
  if (t === GT.D) {
    if (sec === 'intro') { keep(n => !(G_BACK.has(n.note) && x(n) < 0.75) && !(n.note === D.OH && x(n) < 0.5) && n.note !== D.CR); P.notes.forEach(n => vel(n, n.vel * (0.75 + 0.25 * x(n)))); }
    if (sec === 'outro') { keep(n => !(G_BACK.has(n.note) && n.note !== D.CR && x(n) >= 0.5) && !(n.note === D.OH && x(n) >= 0.75)); P.notes.forEach(n => vel(n, n.vel * (1 - 0.3 * x(n)))); }
    if (sec === 'break') { keep(n => n.note > 1 && !(G_BACK.has(n.note) && x(n) < 0.75) && n.note !== D.CR); P.notes.forEach(n => { if (!G_BACK.has(n.note)) vel(n, n.vel * 0.75); }); }
    if (sec === 'build') {
      keep(n => !G_BACK.has(n.note) && !(n.note <= 1 && n.at >= lastBar) && !(n.note === D.OH && x(n) < 0.5)); P.notes.forEach(n => vel(n, n.vel * (0.7 + 0.3 * x(n))));
      if (g.fills.length) { const sn = R.pickOf([D.SN, D.SN, D.CP, D.SN2]);
        for (let st = 0; st < s; st++) { const q = st / s, every = q < 0.25 ? 4 : q < 0.5 ? 2 : 1; if (st % every) continue;
          P.put(st, 0.5, sn, 50 + 72 * q, 0, q >= 0.875 ? 2 + (st % 2) : 1, 7); } }
    }
    if (sec === 'drop') { keep(n => n.note !== D.CR || n.at); P.notes.forEach(n => { if (n.note <= 1) vel(n, n.vel + 8); }); if (g.fills.length || g.crash) P.put(0, 2, D.CR, 112, 0, 1, 9); }
    return;
  }
  if (t === GT.B) {
    if (sec === 'intro') keep(n => x(n) >= 0.5);
    if (sec === 'outro') keep(n => x(n) < 0.5);
    if (sec === 'build') { keep(n => n.at < lastBar); P.notes.forEach(n => vel(n, n.vel * (0.8 + 0.2 * x(n)))); }
    if (sec === 'drop') P.notes.forEach(n => vel(n, n.vel + 6));
    if (sec === 'break') {                                                /* (one held root a chord: the sub under the break) */
      P.notes.length = 0; const rt = st => fold(bus.root[st] >= 0 ? bus.root[st] : 36 + root, 28, 50);
      const at = []; for (let st = 0; st < s; st++) if (st % 16 === 0 || bus.root[st] !== bus.root[st - 1]) at.push(st);
      at.forEach((st, i) => P.put(st, (at[i + 1] !== undefined ? at[i + 1] : s) - st - 0.1, rt(st), 92, 0, 1, 8));
    }
    return;
  }
  if (t === GT.P) {
    if (sec === 'intro') P.notes.forEach(n => vel(n, n.vel - 14 + 10 * x(n)));
    if (sec === 'outro') P.notes.forEach(n => vel(n, n.vel - 16 * x(n)));
    if (sec === 'build') P.notes.forEach(n => vel(n, n.vel * (0.75 + 0.3 * x(n))));
    if (sec === 'break') P.notes.forEach(n => vel(n, n.vel + 8));
    return;
  }
  /* DUST */
  if (sec === 'intro') keep(n => x(n) >= 0.5);
  if (sec === 'outro') keep(n => x(n) < 0.5);
  if (sec === 'build') keep(n => n.at < T - 192);
  if (sec === 'break') keep(n => Math.floor(n.at / 96) % 4 === 0 || R.chance(0.4));
}
/* a pattern of the FM-1 as it is heard over s steps: again and again */
function genLoop(h, s) { const len = Math.max(1, h.steps) * 96, out = []; for (let o = 0; o < s * 96; o += len) for (const n of h.notes) if (n.at < len && o + n.at < s * 96) out.push({ ...n, at: o + n.at }); return out; }
/* the four patterns of genre g: { [track]: notes }, for the tracks in `which` (the others read from `have`) */
function genRender(g, o) {
  const s = o.steps, dn = clamp(o.dens / 100 + (G_SEC_DN[o.sec] || 0), 0, 1), vr = (o.vari !== undefined ? o.vari : 50) / 100, hum = (o.hum !== undefined ? o.hum : 50) / 100, bus = genBus(s), out = {};
  const seedOf = t => (o.seed * 7919 + (o.tseed[t] || 0) * 104729 + t * 31 + g.name.length * 13) >>> 0;
  for (const t of [GT.D, GT.P, GT.B, GT.S]) {
    if (!o.which.includes(t)) { if (o.have && o.have[t]) genBusFrom(bus, t, { notes: genLoop(o.have[t], s) }, s); continue; }
    const R = genRng(seedOf(t));
    let P;
    if (t === GT.D) { P = genDrums(g, R, s, dn, vr, hum); gSection(o.sec, t, P, s, genRng(seedOf(t) + 77), g, bus, o.scale, o.root); genBusFrom(bus, t, P, s); }
    else if (t === GT.P) P = genPad(g, R, s, o.scale, o.root, bus, vr, hum);
    else if (t === GT.B) P = genBass(g, R, s, o.scale, o.root, bus, dn, vr, hum);
    else P = o.dmode ? genDustMelody(g, R, s, o.scale, o.root, bus, dn, vr, hum) : genDustSlices(g, R, s, bus, dn, vr, hum);
    if (t !== GT.D) gSection(o.sec, t, P, s, genRng(seedOf(t) + 77), g, bus, o.scale, o.root);
    out[t] = P.done();
  }
  return out;
}

/* ---- ▶: the take played in the browser (simple voices: it is the patterns that are heard, not the FM-1's sounds) ---- */
const GPV = { ac: null, on: false, wait: false, timer: 0, out: null, steps: 32, bpm: 120, swing: 0, t0: 0, next: 0, noise: null, lastB: 0 };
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
    for (const tr of [GT.D, GT.P, GT.B, GT.S]) { const luck = s => { const x = Math.sin((k * 128 + s) * 12.9898 + tr * 78.233 + GPV.t0) * 43758.5453; return (x - Math.floor(x)) * 10; };   /* (a chord's PROB: one draw a step, as on the FM-1) */
     for (const n of (GPV.out[tr] || [])) {
      const stp = n.at / 96, sw = stp % 2 === 1 ? GPV.swing / 100 * st / 2 : 0;
      let t = base + stp * st + sw; if (t < from) t += loop; if (t < from || t >= to) continue;
      if (n.cond & 0x80) { const B = (n.cond >> 3) & 15, A = (n.cond & 7) + 1; if (k % B !== A - 1) continue; }
      else if ((n.cond & 0xF0) === 0x40 && (tr === GT.D ? Math.random() * 10 : luck(Math.round(stp))) >= (n.cond & 15)) continue;
      else if (n.cond === C_FILL) continue;
      const v = Math.pow(n.vel / 127, 1.4), reps = Math.max(1, n.rat & 15), dur = n.len / 96 * st;
      for (let r = 0; r < reps; r++) gpvNote(ac, GPV.bus[tr], t + r * dur / reps, n, v * (1 - r * 0.12), Math.max(0.03, dur / reps * 0.9), tr, !!(n.rat & SEQ_SLIDE) && !r);
    } }
    GPV.next = to;
  }
}
function genPreviewStop() { GPV.on = false; clearInterval(GPV.timer); if (GEN.playB) GEN.playB.textContent = L('genPlay'); }
async function genPreview() {
  if (GPV.on) return genPreviewStop();
  if (GPV.wait) return;                                   /* (▶ again while the FM-1 is read: one player) */
  if (GEN.which.length < SHOWN.length) { GPV.wait = true; try { await genReadHave(); } catch (e) { GEN.have = null; } GPV.wait = false; }
  if (!GPV.ac) { GPV.ac = new AudioContext(); GPV.noise = gpvNoise(GPV.ac); const c = GPV.ac.createDynamicsCompressor(), m = GPV.ac.createGain(); m.gain.value = 0.8; c.connect(m); m.connect(GPV.ac.destination);
    GPV.bus = [0.8, 0.9, 1, 1].map(x => { const g = GPV.ac.createGain(); g.gain.value = x; g.connect(c); return g; }); }
  GPV.ac.resume(); const g = GENRES[GEN.g];
  GPV.out = genTake(); GPV.steps = GEN.steps; GPV.bpm = genBpm(g, GEN.seed); GPV.swing = g.swing; GPV.lastB = 0;
  GPV.t0 = GPV.next = GPV.ac.currentTime + 0.08; GPV.on = true; GPV.timer = setInterval(gpvTick, 25); gpvTick();
  if (GEN.playB) GEN.playB.textContent = L('genStop');
}
/* the take's tempo: the genre's, moved by the take (±4 BPM, ±2 under 100) */
const genBpm = (g, seed) => g.bpm + genRng(seed * 31 + 7).ri(g.bpm < 100 ? 5 : 9) - (g.bpm < 100 ? 2 : 4);
/* the take with the page's settings (drawn, played, sent) */
const genOpts = (which, have) => ({ steps: GEN.steps, dens: GEN.dens, vari: GEN.vari, hum: GEN.hum, dmode: GEN.dmode, sec: GEN.sec, root: GEN.root, scale: GEN.scale, seed: GEN.seed, tseed: GEN.tseed, which, have });
const genTake = () => { const out = genRender(GENRES[GEN.g], genOpts(GEN.which, GEN.have));
  for (const t of SHOWN) if (!GEN.which.includes(t) && GEN.have && GEN.have[t]) out[t] = genLoop(GEN.have[t], GEN.steps);      /* (a track kept: heard and drawn as it is on the FM-1, looped to the length) */
  return out; };
/* the patterns on the FM-1 (for the tracks not ticked): read when a track is unticked, when ▶ starts, and by a send */
async function genReadHave() { const have = {}; for (const t of SHOWN) have[t] = await patRead(t, GEN.pt); GEN.have = have; return have; }
const genKept = () => { if (info && !GEN.have && GEN.which.length < SHOWN.length) genReadHave().then(drawGenRolls).catch(() => {}); };   /* (drawn around them, as it will be sent) */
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
const GEN = { g: 0, root: GENRES[0].root, scale: GENRES[0].scale, steps: 32, dens: 50, vari: 50, hum: 50, dmode: 0, sec: 'main', seed: 1, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3], pt: 255, tempo: true, undo: null, el: null };
try { const k = JSON.parse(localStorage.getItem('love.gen') || 'null'); if (k) Object.assign(GEN, k, { undo: null, el: null, cv: null, playB: null, undoB: null, bpmS: null, have: null }); if (GEN.g >= GENRES.length) GEN.g = 0; if (!G_SECS.includes(GEN.sec)) GEN.sec = 'main'; } catch (e) {}
const genKeep = () => { try { const { undo, el: e, cv, playB, undoB, bpmS, have, ...k } = GEN; localStorage.setItem('love.gen', JSON.stringify(k)); } catch (e) {} drawGenRolls(); if (GEN.bpmS) GEN.bpmS.textContent = genBpm(GENRES[GEN.g], GEN.seed) + ' BPM'; if (GPV.on) { GPV.out = genTake(); const b = genBpm(GENRES[GEN.g], GEN.seed); if (b !== GPV.bpm) { GPV.bpm = b; GPV.t0 = GPV.next; } } };
async function genGo(only) {
  const g = GENRES[GEN.g], which = only !== undefined ? [only] : GEN.which;
  if (!which.length) return;
  const have = {}, pts = {};
  for (const t of SHOWN) { have[t] = await patRead(t, GEN.pt); pts[t] = have[t].pt; }
  GEN.undo = which.map(t => ({ t, pt: pts[t], steps: have[t].steps, notes: have[t].notes, locks: have[t].locks }));
  const out = genRender(g, genOpts(which, have));
  for (const t of which) { await patWrite(t, pts[t], GEN.steps, out[t]); if (P2()) await locksWrite(t, pts[t], []);   /* (a new clip: the old one's automation gone, ↶ puts it back) */
    have[t] = { ...have[t], steps: GEN.steps, notes: out[t] }; }
  GEN.have = have; drawGenRolls();                        /* (what is there now: shown so) */
  if (GEN.tempo && only === undefined) { const v = genBpm(g, GEN.seed) * 10; await live(13, v & 255, v >> 8, 255); await live(13, 0, 0, g.swing); }
  log(L('genDone').replace('{g}', g.name + (GEN.sec !== 'main' ? ' ' + L('genSecs')[G_SECS.indexOf(GEN.sec)] : '')).replace('{s}', GEN.seed + (only !== undefined ? '.' + GEN.tseed[only] : '')), 'ok');
  drawGenUndo();
  return out;
}
async function genUndo() {
  if (!GEN.undo) return;
  for (const u of GEN.undo) { await patWrite(u.t, u.pt, u.steps, u.notes); if (P2()) await locksWrite(u.t, u.pt, u.locks); }
  GEN.undo = null; GEN.have = null; genKept(); log(L('genBack'), 'ok'); drawGenUndo();
}
function drawGenUndo() { if (GEN.undoB) GEN.undoB.disabled = !GEN.undo; }
let genBusy = false;                                    /* (a second click while it writes: what ↶ puts back would be the half-written) */
const genRun = f => async () => { if (genBusy) return; genBusy = true; try { await f(); } catch (e) { fail(e); } finally { genBusy = false; } };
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
    b.onclick = () => { GEN.g = i; GEN.root = g.root; GEN.scale = g.scale; GEN.steps = g.steps; GEN.dmode = g.dust === 'melo' ? 1 : 0; if (GPV.on) { GPV.bpm = genBpm(g, GEN.seed); GPV.swing = g.swing; } genKeep(); drawGen(); };
    gl.appendChild(b);
  });
  c.appendChild(gl);
  const slider = (v, set) => { const r = el('input'); r.type = 'range'; r.min = 0; r.max = 100; r.value = v; r.style.width = '90px'; r.oninput = () => { set(+r.value); genKeep(); }; return r; };
  const row = el('div', 'tools');
  const rs = select(NOTE_NAMES.map((n, i) => [i, n]), GEN.root, v => { GEN.root = +v; genKeep(); });
  const ss = select(L('scales').map((n, i) => [i, n]), GEN.scale, v => { GEN.scale = +v; genKeep(); });
  const st = select([[16, '16'], [32, '32'], [64, '64'], [128, '128']], GEN.steps, v => { GEN.steps = +v; if (GPV.on) GPV.steps = GEN.steps; genKeep(); });
  const pt = select([[255, L('playing')], ...[...Array(CLIP_N)].map((_, i) => [i, L('pat') + (i + 1)])], GEN.pt, v => { GEN.pt = +v; GEN.have = null; genKeep(); genKept(); });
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
    tr.append(b, button('🎲', () => { GEN.tseed[t] = (GEN.tseed[t] || 0) + 1; genKeep(); }, 'sm', L('genNew') + ' · ' + trkName(t)));
  }
  c.appendChild(tr);
  const sr = el('div', 'tools'); sr.append(el('span', 'dim', L('genSec')));
  G_SECS.forEach((k, i) => { const b = button(L('genSecs')[i], () => { GEN.sec = k; genKeep(); drawGen(); }, k === GEN.sec ? 'on' : '', L('genSecTip')[i]); b.dataset.sec = k; sr.append(b); });
  c.appendChild(sr);
  const cv = el('canvas', 'genroll'); cv.style.cssText = 'width:100%;display:block;border-radius:6px;margin:6px 0'; c.appendChild(cv); GEN.cv = cv;
  const go = el('div', 'tools');
  const sd = el('input', 'num'); sd.type = 'number'; sd.min = 1; sd.max = 99999; sd.value = GEN.seed; sd.onchange = () => { GEN.seed = clamp(+sd.value || 1, 1, 99999); genKeep(); };
  GEN.undoB = button(L('genUndo'), genRun(genUndo), 'sm');
  GEN.playB = button(GPV.on ? L('genStop') : L('genPlay'), genPreview, '', '', 'gen.play'); GEN.playB.id = 'b_genplay';
  const nb = button('🎲 ' + L('genNew'), () => { GEN.seed = 1 + Math.floor(Math.random() * 99999); GEN.tseed = [0, 0, 0, 0]; sd.value = GEN.seed; genKeep(); }, '', L('genNewTip'), 'gen.new'); nb.id = 'b_gennew';
  const gb = button(L('genGo'), genRun(() => genGo()), 'pri', L('genGoTip'), 'gen.go'); gb.id = 'b_gen'; gb.disabled = !GEN.which.length;
  go.append(nb, GEN.playB, gb, el('span', 'dim', L('genSeed')), sd, GEN.bpmS = el('span', 'dim', genBpm(GENRES[GEN.g], GEN.seed) + ' BPM'), GEN.undoB);
  c.appendChild(go); drawGenUndo(); requestAnimationFrame(drawGenRolls); genKept();
}
