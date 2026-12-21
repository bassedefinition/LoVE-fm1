/* Samples: audio files into the pool's 24 slots (LoVE: pool.js; SLOOP's "FSMP" layout, IMA ADPCM at 22.05 kHz),
 * heard, trimmed, looped first. Projects: the one project of the FM-1 (3.3.5), file out and in; it and your sounds in one backup. */
words({
  onTitle: 'On your FM-1', onMine: 'Your samples (in the sample memory: they take room, you can delete them)', onNone: 'none', onKit: 'KIT', onKitOld: 'KIT or SLICE', onInst: 'SAMPLE', onSounds: ' sounds', onKB: ' KB', rootBig: 'ROOT NOTE (the note this sound plays: any note is fine, the FM-1 tunes it on every key)', detect: 'DETECT', detected: 'Root note found: {n} ({c} cents)', noPitch: 'No clear note in this sound: set it by ear.', onTabs: ['SAMPLE · instruments', 'KIT · a sound a key', 'SLICE · a break in slices'], onEdit: 'EDIT', onOpened: '{n} opened: change it, then SEND puts it back in U{k}.', onOld: ' (old kit: KIT or SLICE)', onFree: '{f} KB free', onNew: '+ NEW', onNoneHere: 'none of this kind on the FM-1',
  onPlay: 'PLAY ON DUST', onRen: 'RENAME', onRenAsk: 'New name for U{k} (8 letters at most, shown on the FM-1):', onRenDone: 'U{k} renamed {n}.', onDel: 'DELETE', onSureDel: 'Delete {n} from the FM-1? It is gone for good (keep a backup first if you want it).', onPlayed: 'DUST now plays {n}.', kitWhere: 'On the FM-1: DUST, EDIT, MODE (KNOB 1) on KIT: DUST plays your kit (SOURCE, KNOB 2, goes from one kit of yours to the next); the white keys = cells 1 to 16. Or here: KIT tab, PLAY ON DUST.', kitPlayed: 'DUST plays {n} as its KIT: white keys = cells 1 to 16 (on the FM-1: EDIT, MODE KIT, SOURCE {n}).',
  onFactory: 'No factory sounds: DUST plays only your samples, all in this list.',
  smpTitle: 'Your samples (24 slots)', smpHelp: 'An instrument (one sound on every key, its root note), a kit (up to 16 files, one per pad, in the pads\' order) or a BREAK cut into slices for SLICE. The FM-1 keeps 24 samples in 372 KB, each as long as it needs: one may take up to 288 KB, about 26 s at 22 kHz, 36 s at 16 kHz, 52 s at 11 kHz (QUALITY AUTO: the best that fits the room left).\nInstrument: drag START and END (and LOOP) on the sound; ▶ hears the part kept.\nBREAK: START and END around the bars, then AUTO (a slice per hit), GRID (equal slices) or by hand: double-click adds a cut or takes one out, drag one to move it, click a slice (or its number) to hear it; SNAP puts the cuts on the 16ths of the bars. Up to 16 slices. Once sent, on the track you choose: a synth track plays it with SLICE (its SRC this slot; slice 1 on the lowest key), the break as the pattern playing, the tempo of the break. (PULSE is all synthesis: a kit of samples goes to DUST, as a KIT.)\n● RECORD takes the computer\'s audio input.',
  smpChoose: 'Choose audio files…', smpSend: 'Send to the FM-1', smpErase: 'Empty the slot', slot: 'slot', mode: 'as', modes: ['SAMPLE (an instrument)', 'KIT (a sound a key)', 'SLICE (a break in slices)'], kitHelp: 'KIT: a sound in each of the 16 cells (cell 1 = the lowest white key on DUST). Click an empty cell (or drop a file on it) to fill it; ▶ hears it, ✕ empties it. Each cell keeps its NAME (shown on the FM-1, 6 letters) and how it plays, as on the FM-1\'s KIT pages: PLAY ONE the whole sound, GATE while the key is held, LOOP looped while held, TOGGLE a tap starts the loop, the next stops it; VOLUME; PITCH in semitones; DECAY shortens the sound (OFF: all of it).', kitCols: ['NAME', 'PLAY', 'VOLUME', 'PITCH', 'DECAY'], kitAdd: '+ a file', kitOn: 'Once sent, DUST plays it as its KIT', loop: 'loop', loops: ['no loop', 'loop'],
  quality: 'quality', quals: ['AUTO', '22 kHz', '16 kHz', '11 kHz'], smpRec: '● RECORD', smpRecStop: '■ STOP', noMic: 'No audio input: ', rev: 'REVERSE', wav: '⇩ WAV',
  brkAuto: 'AUTO', brkUpTo: 'up to', brkGrid: 'GRID', brkSnap: 'SNAP 1/16', brkClear: 'CLEAR', bars: 'bars', slicesN: ' slices', max16: '16 slices at most.',
  after: 'Once sent:', onTrk: 'put it on', slcTag: ' · SLICE', patOn: 'the break as its pattern', tempoOn: 'its tempo', surePat: 'And replace the notes of the pattern playing on {t}?', brkDone: 'Ready: {t} plays the break ({how}, U{k}): press PLAY.',
  root: 'root note', sname: 'name', norm: 'normalize', smpSure: 'Replace slot U{k} on the FM-1?', smpDone: 'Sample sent: U', tooLong: 'Too long: cut at ', sec: ' s', emptySlot: 'empty',
  zones: ' zone(s)', start: 'START', end: 'END', lstart: 'LOOP', hearIt: '▶ hear', stopIt: '■', files: ' file(s)', noAudio: 'This file could not be read as audio: ',
  projTitle: 'Your project', projHelp: 'The FM-1 keeps one project, at its fullest (16 clips of up to 128 steps on every track, 4096 notes in all, each clip its own sound). Keep the others here, as files.\n⇩ FILE: the project saved on the FM-1. ⇧ FILE: a file in its place (what was there is replaced), then opened. OPEN: the saved one again (what is not saved is lost).\nTHE PROJECT NOW: as it is, even unsaved. BACKUP: the project and your sounds in one file; RESTORE writes them back.',
  cur: 'saved', used: 'saved', emptyP: 'nothing saved yet', dl: '⇩ file', up: '⇧ file', openP: 'OPEN', now: '⇩ THE PROJECT NOW', backup: 'BACKUP ALL', restore: 'RESTORE…',
  sureP: 'Replace the project on the FM-1 by this file? Keep it first as a file (⇩) if you want it again.', got: 'Saved: ', wrote: 'Sent: the FM-1 saved it and opened it.', opened: 'Opened: the saved project', bkDone: 'Backup: ', bkBad: 'Not a LoVE backup (.s3b).',
  sureBk: 'Write this backup on the FM-1: its project and your sounds? What is there now is replaced.', restored: 'Restored: ',
  oldBk: 'A backup of before 3.3.5, with {n} projects: {list}. The FM-1 keeps one now. Which one goes on it? (the others stay in the file)', oneP: 'PROJECT'
}, {
  onTitle: 'Sur ta FM-1', onMine: 'Tes échantillons (dans la mémoire des échantillons : ils prennent de la place, tu peux les supprimer)', onNone: 'aucun', onKit: 'KIT', onKitOld: 'KIT ou SLICE', onInst: 'SAMPLE', onSounds: ' sons', onKB: ' Ko', rootBig: 'NOTE DE BASE (la note que joue ce son : pas besoin d\'être en do, la FM-1 l\'accorde sur chaque touche)', detect: 'DÉTECTER', detected: 'Note de base trouvée : {n} ({c} cents)', noPitch: 'Pas de note nette dans ce son : règle-la à l\'oreille.', onTabs: ['SAMPLE · instruments', 'KIT · un son par touche', 'SLICE · un break en tranches'], onEdit: 'MODIFIER', onOpened: '{n} ouvert : modifie-le, puis ENVOYER le remet dans U{k}.', onOld: ' (ancien kit : KIT ou SLICE)', onFree: '{f} Ko libres', onNew: '+ NOUVEAU', onNoneHere: 'aucun de ce genre sur la FM-1',
  onPlay: 'JOUER SUR DUST', onRen: 'RENOMMER', onRenAsk: 'Nouveau nom de U{k} (8 lettres au plus, affiché sur la FM-1) :', onRenDone: 'U{k} renommée {n}.', onDel: 'SUPPRIMER', onSureDel: 'Supprimer {n} de la FM-1 ? C\'est définitif (fais d\'abord une sauvegarde si tu veux le garder).', onPlayed: 'DUST joue maintenant {n}.', kitWhere: 'Sur la FM-1 : DUST, EDIT, MODE (KNOB 1) sur KIT : DUST joue ton kit (SOURCE, KNOB 2, passe d\'un de tes kits à l\'autre) ; les touches blanches = les cases 1 à 16. Ou ici : onglet KIT, JOUER SUR DUST.', kitPlayed: 'DUST joue {n} en KIT : touches blanches = cases 1 à 16 (sur la FM-1 : EDIT, MODE KIT, SOURCE {n}).',
  onFactory: 'Pas de sons d\'usine : DUST joue seulement tes échantillons, tous dans cette liste.',
  smpTitle: 'Tes échantillons (24 cases)', smpHelp: 'Un instrument (un son sur toutes les touches, sa note de base), un kit (jusqu\'à 16 fichiers, un par pad, dans l\'ordre des pads) ou un BREAK coupé en tranches pour SLICE. La FM-1 garde 24 échantillons dans 372 Ko, chacun aussi long qu\'il faut : un seul peut prendre jusqu\'à 288 Ko, environ 26 s à 22 kHz, 36 s à 16 kHz, 52 s à 11 kHz (QUALITÉ AUTO : la meilleure qui tient dans la place libre).\nInstrument : glisse START et END (et LOOP) sur le son ; ▶ fait entendre la partie gardée.\nBREAK : START et END autour des mesures, puis AUTO (une tranche par coup), GRILLE (des tranches égales) ou à la main : double-clic ajoute une coupe ou l\'enlève, glisse-la pour la déplacer, clique une tranche (ou son numéro) pour l\'entendre ; CALER met les coupes sur les doubles-croches des mesures. Jusqu\'à 16 tranches. Une fois envoyé, sur la piste que tu choisis : une piste de synthé le joue avec SLICE (son SRC cette case ; la tranche 1 sur la touche la plus grave), le break comme pattern en cours, le tempo du break. (PULSE est tout en synthèse : un kit d\'échantillons va sur DUST, en KIT.)\n● ENREGISTRER prend l\'entrée audio de l\'ordinateur.',
  smpChoose: 'Choisir des fichiers audio…', smpSend: 'Envoyer au FM-1', smpErase: 'Vider la case', slot: 'case', mode: 'en', modes: ['SAMPLE (un instrument)', 'KIT (un son par touche)', 'SLICE (un break en tranches)'], kitHelp: 'KIT : un son dans chacune des 16 cases (case 1 = la touche blanche la plus grave sur DUST). Clique une case vide (ou dépose-y un fichier) pour la remplir ; ▶ l\'écoute, ✕ la vide. Chaque case garde son NOM (affiché sur la FM-1, 6 lettres) et sa façon de jouer, comme sur les pages KIT de la FM-1 : PLAY ONE le son en entier, GATE tant que la touche est tenue, LOOP en boucle tant qu\'elle est tenue, TOGGLE un appui lance la boucle, le suivant l\'arrête ; VOLUME ; PITCH en demi-tons ; DECAY raccourcit le son (OFF : en entier).', kitCols: ['NOM', 'PLAY', 'VOLUME', 'PITCH', 'DECAY'], kitAdd: '+ un fichier', kitOn: 'Une fois envoyé, DUST le joue en KIT', loop: 'boucle', loops: ['sans boucle', 'en boucle'],
  quality: 'qualité', quals: ['AUTO', '22 kHz', '16 kHz', '11 kHz'], smpRec: '● ENREGISTRER', smpRecStop: '■ STOP', noMic: 'Pas d\'entrée audio : ', rev: 'INVERSER', wav: '⇩ WAV',
  brkAuto: 'AUTO', brkUpTo: 'jusqu\'à', brkGrid: 'GRILLE', brkSnap: 'CALER 1/16', brkClear: 'EFFACER', bars: 'mesures', slicesN: ' tranches', max16: '16 tranches au plus.',
  after: 'Une fois envoyé :', onTrk: 'le mettre sur', slcTag: ' · SLICE', patOn: 'le break comme pattern', tempoOn: 'son tempo', surePat: 'Et remplacer les notes du pattern en cours sur {t} ?', brkDone: 'Prêt : {t} joue le break ({how}, U{k}) : appuie sur PLAY.',
  root: 'note de base', sname: 'nom', norm: 'normaliser', smpSure: 'Remplacer la case U{k} de la FM-1 ?', smpDone: 'Échantillon envoyé : U', tooLong: 'Trop long : coupé à ', sec: ' s', emptySlot: 'vide',
  zones: ' zone(s)', start: 'START', end: 'END', lstart: 'LOOP', hearIt: '▶ écouter', stopIt: '■', files: ' fichier(s)', noAudio: 'Ce fichier n\'a pas pu être lu comme de l\'audio : ',
  projTitle: 'Ton projet', projHelp: 'Le FM-1 garde un projet, au plus plein (16 clips jusqu\'à 128 pas sur chaque piste, 4096 notes en tout, chacun avec son son). Garde les autres ici, en fichiers.\n⇩ FICHIER : le projet sauvé sur le FM-1. ⇧ FICHIER : un fichier à sa place (ce qui y était est remplacé), puis ouvert. OUVRIR : le projet sauvé à nouveau (ce qui n\'est pas sauvé est perdu).\nLE PROJET MAINTENANT : tel qu\'il est, même non sauvé. SAUVEGARDE : le projet et tes sons dans un fichier ; RESTAURER les réécrit.',
  cur: 'sauvé', used: 'sauvé', emptyP: 'rien de sauvé encore', dl: '⇩ fichier', up: '⇧ fichier', openP: 'OUVRIR', now: '⇩ LE PROJET MAINTENANT', backup: 'TOUT SAUVEGARDER', restore: 'RESTAURER…',
  sureP: 'Remplacer le projet du FM-1 par ce fichier ? Garde-le d\'abord en fichier (⇩) si tu le veux encore.', got: 'Enregistré : ', wrote: 'Envoyé : le FM-1 l\'a sauvé et ouvert.', opened: 'Ouvert : le projet sauvé', bkDone: 'Sauvegarde : ', bkBad: 'Pas une sauvegarde LoVE (.s3b).',
  sureBk: 'Écrire cette sauvegarde sur le FM-1 : son projet et tes sons ? Ce qui y est maintenant est remplacé.', restored: 'Restauré : ',
  oldBk: 'Une sauvegarde d\'avant 3.3.5, avec {n} projets : {list}. Le FM-1 n\'en garde plus qu\'un. Lequel y va ? (les autres restent dans le fichier)', oneP: 'PROJET'
});
/* ---------------------------------------------------------------- samples */
const SM = { kit: Array(16).fill(null), doKit: true, slots: null, slot: 0, mode: 0, loop: 0, root: 60, name: 'SAMPLE', norm: true, files: [], x: null, a: 0, b: 0, ls: 0, src: null,
  cuts: [], bars: 1, auto: 16, grid: 16, quality: 0, tgt: 0, doTrack: true, doPat: true, doTempo: true, playing: -1, ctx: null, rec: null };
async function readSlots(first) { await readPool(); if (!POOL.ok) return; SM.slots = POOL.slots; if (first) SM.slot = firstEmpty(SM.slot); drawSlots(); showInfo(); }
function drawSlots() {                                     /* (LoVE) the pool's map, then its 24 slots */
  const E = SM.slotsEl; if (!E) return; E.innerHTML = '';
  const pick = k => { SM.slot = k; if (DEF_NM.test(SM.name)) { SM.name = defName(SM.mode, k); if (SM.nmEl) SM.nmEl.value = SM.name; } drawSlots(); showInfo(); };
  E.append(onFm1(), poolMap(SM.slot, pick), slotGrid(SM.slot, pick));
}
/* (LoVE, Loup) the three modes as three tabs (SAMPLE, KIT, SLICE), each listing what of its kind is on the FM-1: edit
 * it (read back into this page), play it on DUST, delete it; then the factory sounds, which live in the firmware */
const ON_KIND = {};                                         /* slot key -> 'kit' | 'inst' | 'old' (a sheet "KCEL"; zones over key ranges; neither. 1 zone: SAMPLE) */
const onKey = (k, s) => k + ':' + s.name + ':' + s.nz + ':' + s.kb;
const kindOf = (k, s) => s.nz === 1 || ON_KIND[onKey(k, s)] === 'inst' ? 0 : ON_KIND[onKey(k, s)] === 'kit' ? 1 : ON_KIND[onKey(k, s)] === 'old' ? 3 : 1;   /* 0 SAMPLE 1 KIT 3 either */
const DEF_NM = /^(SAMPLE|KIT|BREAK|KIT U\d+)?$/;                 /* (2026-12-20) a name not chosen: the mode's own (a kit was sent as "SAMPLE") */
const defName = (m, k) => m === 1 ? 'KIT U' + (k + 1) : m === 2 ? 'BREAK' : 'SAMPLE';
const inTab = (kd, m) => kd === 3 ? m !== 0 : kd === m || (kd === 0 && m === 0);
function modeTabs() {
  const t = el('div', 'tools'); t.style.cssText = 'gap:4px;margin:2px 0 8px';
  [0, 1, 2].forEach(m => t.appendChild(button(L('onTabs')[m], () => { if (SM.mode === m) return; SM.mode = m; if (DEF_NM.test(SM.name)) SM.name = defName(m, SM.slot); if (m === 2 && SM.x && !SM.cuts.length) { SM.bars = SM.bars || barsFor(partDur()); autoCuts(SM.auto); } drawSamples(); }, SM.mode === m ? 'pri' : '')));
  return t;
}
function onFm1() {
  const w = el('div', 'onfm1'); w.style.cssText = 'margin:4px 0 10px';
  w.append(el('b', '', L('onTitle') + ' · ' + L('onTabs')[SM.mode]), el('span', 'dim', '  ' + (POOL.ok ? L('onFree').replace('{f}', POOL.free) : '')));
  const all = POOL.slots.map((s, k) => [s, k]).filter(([s]) => s.nz);
  const mine = all.filter(([s, k]) => inTab(kindOf(k, s), SM.mode));
  if (!mine.length) w.append(el('div', 'dim', '— ' + L('onNoneHere')));
  for (const [s, k] of mine) {
    const kd = kindOf(k, s), r = el('div', 'row'); r.style.cssText = 'display:flex;gap:8px;align-items:center;margin:3px 0;flex-wrap:wrap';
    r.append(el('b', '', slotLabel(k)), el('span', 'dim', 'U' + (k + 1) + (s.nz > 1 ? ' · ' + s.nz + L('onSounds') : '') + ' · ' + s.kb + L('onKB') + (kd === 3 ? L('onOld') : '')),
      button(L('onEdit'), () => openSlot(k), 'sm'),
      button(L('onPlay'), async () => { try { if (SM.mode === 0) await instOnDust(k); else if (SM.mode === 1) await kitOnDust(k); else await sliceOnDust(k); log(L(SM.mode === 1 ? 'kitPlayed' : 'onPlayed').replace(/\{n\}/g, slotLabel(k)), 'ok'); } catch (e) { fail(e); } }, 'sm'),
      button(L('onRen'), () => renameSlot(k), 'sm'),
      button(L('onDel'), async () => { if (!confirm(L('onSureDel').replace('{n}', slotLabel(k)))) return; try { await retryBusy(() => ask(ED.SAMPLE, [4, k]), 80); readSlots(); } catch (e) { fail(e); } }, 'sm red'));
    w.appendChild(r);
  }
  for (const [s, k] of all) if (s.nz > 1 && !ON_KIND[onKey(k, s)]) { ON_KIND[onKey(k, s)] = 'old';   /* "KCEL": a DUST KIT's sheet (5.42) */
    retryBusy(() => ask(ED.SAMPLE, [5, k, ...w32(0), ...w16(60)]), 80).then(b => {
      if (b[34] === 0x4B && b[35] === 0x43 && b[36] === 0x45 && b[37] === 0x4C) { ON_KIND[onKey(k, s)] = 'kit'; drawSlots(); }
      else if (b.length >= 70 && b[69] > b[68]) { ON_KIND[onKey(k, s)] = 'inst'; drawSlots(); }   /* (2026-12-20) zones over key ranges: an instrument, as the FM-1 takes it */
    }).catch(() => {}); }
  w.appendChild(button(L('onNew'), () => { SM.slot = firstEmpty(SM.slot); SM.x = null; SM.files = []; SM.cuts = []; SM.kit = Array(16).fill(null); SM.name = defName(SM.mode, SM.slot); drawSamples(); }, 'sm'));
  const f = el('div', 'dim', L('onFactory')); f.style.cssText = 'font-size:12px;margin-top:8px'; w.appendChild(f);
  return w;
}
/* (LoVE 2026-12-20, Loup) a slot renamed: only its header rewritten on the FM-1 (ED_SAMPLE 6), the sound kept */
async function renameSlot(k) {
  const v = prompt(L('onRenAsk').replace('{k}', k + 1), slotLabel(k)); if (v === null) return;
  const nm = v.toUpperCase().replace(/[^A-Z0-9 .#+-]/g, '').trim().slice(0, 8); if (!nm) return;
  try { await retryBusy(() => ask(ED.SAMPLE, [6, k, ...Array.from({ length: 8 }, (_, i) => i < nm.length ? nm.charCodeAt(i) : 0)]), 80);
    if (SM.slot === k) { SM.name = nm; if (SM.nmEl) SM.nmEl.value = nm; } log(L('onRenDone').replace('{k}', k + 1).replace('{n}', nm), 'ok'); readSlots(); }
  catch (e) { fail(e); }
}
/* a slot read back into the page, as it was sent: SAMPLE its sound, SLICE its slices end to end, KIT its cells and sheet */
async function openSlot(k) {
  try {
    const d = await smpRead(k), dv = new DataView(d.buffer, d.byteOffset, d.byteLength), nz = d[6], len = dv.getUint32(16, true), kcel = d[24] === 0x4B && d[25] === 0x43 && d[26] === 0x45 && d[27] === 0x4C;
    const parts = [];
    for (let i = 0; i < nz; i++) {
      const b = 32 + 28 * i, off = dv.getUint32(b, true), n = dv.getUint32(b + 4, true), R = dv.getUint32(b + 16, true) * 44100 / 65536;
      const y = new Float32Array(n); let pred = 0, idx = 0;
      for (let j = 0; j < n; j++) {
        const byte = d[512 + off + (j >> 1)] || 0, code = j & 1 ? byte >> 4 : byte & 15, step = STEP[idx];
        let vd = step >> 3; if (code & 4) vd += step; if (code & 2) vd += step >> 1; if (code & 1) vd += step >> 2;
        pred = clamp(code & 8 ? pred - vd : pred + vd, -32768, 32767); idx = clamp(idx + IDX[code & 7], 0, 88); y[j] = pred / 32768;
      }
      const m = Math.max(1, Math.round(n * 22050 / R)), x = new Float32Array(m);   /* back at 22.05 kHz */
      for (let j = 0; j < m; j++) { const t = j * R / 22050, a = Math.floor(t), f = t - a; x[j] = (y[a] || 0) * (1 - f) + (y[a + 1] || 0) * f; }
      parts.push({ x, ls: Math.round(dv.getUint32(b + 8, true) * 22050 / R), root: dv.getInt16(b + 20, true) >> 4, looped: d[b + 27] });
    }
    if (!parts.length) return;
    SM.slot = k; SM.files = []; SM.name = slotLabel(k).slice(0, 8);
    if (nz === 1) { SM.mode = 0; const p = parts[0]; SM.x = p.x; SM.a = 0; SM.b = p.x.length; SM.loop = p.looped ? 1 : 0; SM.ls = p.looped ? p.ls : Math.floor(p.x.length * 0.1); SM.root = p.root; SM.cuts = []; }
    else if (SM.mode === 1 || (SM.mode !== 2 && kcel)) {
      SM.mode = 1; SM.kit = Array(16).fill(null); const sh = kcel ? d.slice(512 + len - 160, 512 + len) : null;
      parts.forEach((p, i) => { if (i >= 16) return; const q = 10 * i, nm = sh ? String.fromCharCode(...sh.slice(q, q + 6)).replace(/\0.*$/, '').trim() : '';
        if (p.x.length <= 600 && !p.x.some(v => Math.abs(v) > 1e-3)) return;   /* (an empty cell: sent silent) */
        SM.kit[i] = { x: p.x, name: nm || 'SON' + (i + 1), vol: sh ? sh[q + 6] : 100, pit: sh ? (sh[q + 7] << 24 >> 24) : 0, dec: sh ? sh[q + 8] || 127 : 127, ply: sh ? sh[q + 9] || 1 : 1 }; });
      SM.x = (SM.kit.find(c => c) || parts[0]).x;
    } else {
      SM.mode = 2; let tot = 0; for (const p of parts) tot += p.x.length; const x = new Float32Array(tot); SM.cuts = []; let o = 0;
      parts.forEach((p, i) => { x.set(p.x, o); o += p.x.length; if (i + 1 < parts.length) SM.cuts.push(o); });
      SM.x = x; SM.a = 0; SM.b = tot; SM.bars = barsFor(partDur());
    }
    drawSamples(); log(L('onOpened').replace('{n}', slotLabel(k)).replace('{k}', k + 1), 'ok');
  } catch (e) { fail(e); }
}
const noteName = m => ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'][m % 12] + (Math.floor(m / 12) - 1) + (m % 12 === 0 ? ' (do)' : '');
/* the sound's pitch (Hz, 0: none clear): YIN on 4096 samples after its attack, 40..1500 Hz */
function detectPitch(x) {
  const W = 2048, at = Math.min(Math.floor(x.length * 0.15), Math.max(0, x.length - 2 * W)); if (x.length < at + 2 * W) return 0;
  const lo = Math.floor(22050 / 1500), hi = Math.ceil(22050 / 40), d = new Float32Array(hi + 2); let run = 0, best = 0;
  for (let t = 1; t <= hi + 1; t++) { let s = 0; for (let i = 0; i < W; i++) { const v = x[at + i] - x[at + i + t]; s += v * v; } run += s; d[t] = run ? s * t / run : 1; }
  for (let t = lo; t <= hi; t++) if (d[t] < 0.15 && d[t] <= d[t + 1]) { best = t; break; }
  if (!best) return 0;
  const a = d[best - 1], b = d[best], c = d[best + 1], sh = (a - c) / (2 * (a - 2 * b + c) || 1);
  return 22050 / (best + (Math.abs(sh) < 1 ? sh : 0));
}
async function sliceOnDust(k) {                         /* a break: DUST in SLICE (USR SLICE), its SOURCE this slot */
  if (!NAMES.presets.length) await retryBusy(() => readNames(), 80);
  const p = NAMES.presets.find(p => p.name === 'USR SLICE');
  if (p) await retryBusy(() => live(10, 0, p.i & 255, p.i >> 8), 80);
  await retryBusy(() => ask(ED.SET, [0, 0, ...w16(k + 1)]), 80);
}
async function instOnDust(k) {                          /* an instrument: DUST in SAMPLE, its SOURCE this slot (U1 = 5) */
  if (!NAMES.presets.length) await retryBusy(() => readNames(), 80);
  const p = NAMES.presets.find(p => p.name === 'SOFT KEYS');
  if (p) await retryBusy(() => live(10, 0, p.i & 255, p.i >> 8), 80);
  await retryBusy(() => ask(ED.SET, [0, 0, ...w16(5 + k)]), 80);
}
const STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767];
const IDX = [-1, -1, -1, -1, 2, 4, 6, 8];
function ima(x, ls) {                                          /* as tools/mklovebank.py: the state kept at the loop start */
  let pred = 0, idx = 0, st = [0, 0]; const nib = [];
  for (let n = 0; n < x.length; n++) {
    if (n === ls) st = [pred, idx];
    const v = clamp(Math.round(x[n] * 32767), -32768, 32767), step = STEP[idx]; let d = v - pred, code = 0;
    if (d < 0) { code = 8; d = -d; }
    let vd = step >> 3;
    if (d >= step) { code |= 4; d -= step; vd += step; }
    if (d >= step >> 1) { code |= 2; d -= step >> 1; vd += step >> 1; }
    if (d >= step >> 2) { code |= 1; vd += step >> 2; }
    pred = clamp(code & 8 ? pred - vd : pred + vd, -32768, 32767); idx = clamp(idx + IDX[code & 7], 0, 88); nib.push(code);
  }
  if (nib.length & 1) nib.push(0);
  const o = new Uint8Array(nib.length / 2); for (let i = 0; i < o.length; i++) o[i] = nib[2 * i] | nib[2 * i + 1] << 4;
  return { data: o, st };
}
async function decodeTo(file, rate, norm) {
  const ab = await file.arrayBuffer(), ac = new (window.OfflineAudioContext || window.webkitOfflineAudioContext)(1, 1, rate);
  const buf = await ac.decodeAudioData(ab), n = Math.ceil(buf.duration * rate), oc = new OfflineAudioContext(1, Math.max(1, n), rate);
  const src = oc.createBufferSource(); src.buffer = buf; src.connect(oc.destination); src.start();
  const r = await oc.startRendering(); const x = r.getChannelData(0); let pk = 0; for (const v of x) pk = Math.max(pk, Math.abs(v));
  return pk > 1 || (norm && pk > 0.001) ? x.map(v => v / pk * (norm ? 0.98 : 1)) : x;
}
const GM_IN = [36, 35, 38, 39, 42, 46, 44, 37, 40, 43, 48, 49, 51, 70, 63, 56];
/* 3.3.6: the samples, more complete: a break cut into slices for SLICE (AUTO on its hits, a GRID, or by hand), its bars
 * and tempo, a quality that fits long sounds (22, 16 or 11 kHz), the audio input recorded, REVERSE, a WAV out; once
 * sent, SLICE on a track, the break as its pattern, the tempo. A break is sent as a kit: a zone a slice, each its own
 * sound (SLOOP 2.8 and the PULSE track play them on the pads; SLICE plays zone k as slice k). */
const RATES = [22050, 16000, 11025], CUTMIN = 256;
/* the most samples (4 bits each) the chosen slot takes: its room in the pool (SLOOP: 80 KB) */
const smax = () => ((POOL.ok ? slotRoom(SM.slot) : 0x14000) - 512) * 2 - 64;
const bounds = () => [SM.a, ...SM.cuts, SM.b];
const partDur = () => (SM.b - SM.a) / 22050;
const bpmOf = () => SM.bars * 240 / partDur();
function barsFor(dur) { let best = 1, bd = 1e9; for (const n of [1, 2, 4, 8]) { const bpm = n * 240 / dur; if (bpm < 60 || bpm > 200) continue; const d = Math.abs(Math.log(bpm / 112)); if (d < bd) { bd = d; best = n; } } return best; }
function normCuts() {
  const c = SM.cuts.map(v => Math.round(v)).filter(v => v >= SM.a + CUTMIN && v <= SM.b - CUTMIN).sort((p, q) => p - q), o = [];
  for (const v of c) if (!o.length || v - o[o.length - 1] >= CUTMIN) o.push(v);
  SM.cuts = o.slice(0, 15);
}
/* AUTO: the hits (a rise of the bright part, or of the whole), the strongest first, 70 ms apart at least */
function autoCuts(max) {
  const x = SM.x, a = SM.a, b = SM.b, hop = 128, W = 512, nf = Math.floor((b - a - W) / hop);
  SM.cuts = []; if (nf < 8) return;
  const hf = new Float32Array(nf), lo = new Float32Array(nf), odf = new Float32Array(nf);
  for (let f = 0; f < nf; f++) { let eh = 0, el2 = 0; const s = a + f * hop; for (let i = s + 1; i < s + W; i++) { const d = x[i] - x[i - 1]; eh += d * d; el2 += x[i] * x[i]; } hf[f] = Math.log(eh + 1e-7); lo[f] = Math.log(el2 + 1e-7); }
  let mx = 0;
  for (let f = 3; f < nf; f++) { odf[f] = Math.max(0, hf[f] - (hf[f - 1] + hf[f - 2] + hf[f - 3]) / 3) + 0.5 * Math.max(0, lo[f] - (lo[f - 1] + lo[f - 2] + lo[f - 3]) / 3); mx = Math.max(mx, odf[f]); }
  const gap = Math.round(0.07 * 22050 / hop), cand = [];
  for (let f = 3; f < nf; f++) { const v = odf[f]; if (v < mx * 0.15) continue; let pk = true; for (let k = -3; k <= 3; k++) if (k && f + k >= 0 && f + k < nf && odf[f + k] > v) pk = false; if (pk) cand.push([f, v]); }
  cand.sort((p, q) => q[1] - p[1]); const keep = [];
  for (const [f] of cand) { if (keep.length >= max - 1) break; if (keep.some(g => Math.abs(g - f) < gap)) continue; keep.push(f); }
  SM.cuts = keep.map(f => onsetIn(a + f * hop, a + f * hop + W)); normCuts();
}
function onsetIn(s, e) {                                   /* the hit in a window: its first sharp step, a little before, at a zero */
  const x = SM.x; let pk = 0; for (let i = s + 1; i < e; i++) pk = Math.max(pk, Math.abs(x[i] - x[i - 1]));
  let i = s + 1; while (i < e && Math.abs(x[i] - x[i - 1]) < pk * 0.5) i++;
  i = Math.max(SM.a, i - 44); for (let k = 0; k < 66 && i > SM.a + 1; k++, i--) if (x[i] * x[i - 1] <= 0) break;
  return i;
}
function gridCuts(n) { SM.cuts = []; for (let i = 1; i < n; i++) SM.cuts.push(SM.a + (SM.b - SM.a) * i / n); normCuts(); }
function snapCuts() { const st = (SM.b - SM.a) / (SM.bars * 16); SM.cuts = SM.cuts.map(c => SM.a + Math.round((c - SM.a) / st) * st); normCuts(); }
function rateFor(n) { if (SM.quality) return RATES[SM.quality - 1]; for (const r of RATES) if (n * r / 22050 <= smax()) return r; return RATES[2]; }
function showInfo() {
  if (!SM.info) return; if (!SM.x) { SM.info.textContent = ''; return; }
  const n = SM.mode === 1 ? SM.kit.reduce((t, c) => t + (c ? c.x.length : 512), 0) : SM.b - SM.a, r = rateFor(n), kb = Math.ceil(n * r / 22050 / 2 / 1024);
  let t = (SM.files[0] ? SM.files[0].name + ' · ' : '') + (n / 22050).toFixed(2) + L('sec') + ' · ' + (r / 1000).toFixed(r % 1000 ? 2 : 0) + ' kHz · ' + kb + ' / ' + Math.floor((smax() + 64) / 2048) + ' KB';
  if (n * r / 22050 > smax()) t += ' · ' + L('tooLong') + (smax() / r).toFixed(1) + L('sec');
  if (SM.mode === 2) t += ' · ' + (SM.cuts.length + 1) + L('slicesN') + ' · ' + bpmOf().toFixed(1) + ' BPM';
  SM.info.textContent = t; if (SM.bpmEl) SM.bpmEl.textContent = '≈ ' + bpmOf().toFixed(1) + ' BPM';
}
function redraw() { drawWave(); drawPads(); showInfo(); }
function drawSamples() {
  const P = $('tab_samples'); P.innerHTML = '';
  const c = card(P, L('smpTitle'), '', L('smpHelp'), 'wide');
  c.appendChild(modeTabs());
  SM.slotsEl = el('div', ''); c.appendChild(SM.slotsEl); drawSlots();
  const r = el('div', 'tools');
  const lp = select(L('loops').map((t, i) => [i, t]), SM.loop, v => { SM.loop = +v; drawWave(); });
  const nm = el('input', 'txt'); SM.nmEl = nm; nm.maxLength = 8; nm.value = SM.name; nm.style.width = '100px'; nm.oninput = () => SM.name = nm.value;
  const nl = el('label', 'dim'); const nc = el('input'); nc.type = 'checkbox'; nc.checked = SM.norm; nc.onchange = () => { SM.norm = nc.checked; if (SM.files.length) loadFiles(SM.files); }; nl.append(nc, ' ' + L('norm'));
  const q = select(L('quals').map((t, i) => [i, t]), SM.quality, v => { SM.quality = +v; showInfo(); });
  const rb = button(SM.rec ? L('smpRecStop') : L('smpRec'), () => recSample(rb), SM.rec ? 'red on' : 'red');
  r.append(button(L('smpChoose'), () => { const f = $('files'); f.value = ''; f.onchange = () => loadFiles([...f.files]); f.click(); }, 'pri'), rb);   /* (the mode: the tabs above) */
  if (SM.mode === 0) r.append(lp);
  r.append(el('span', 'dim', L('sname')), nm, nl, el('span', 'dim', L('quality')), q);
  c.appendChild(r);
  if (SM.mode === 0) {                                    /* (Loup) the root note, plain: a note name, found by ear or by DETECT */
    const rr = el('div', 'tools'); rr.style.marginTop = '6px';
    const ns = select(Array.from({ length: 97 }, (_, i) => [i + 12, noteName(i + 12)]), Math.round(SM.root), v => { SM.root = +v; });
    rr.append(el('b', '', L('rootBig')), ns, button(L('detect'), () => { const f = SM.x && detectPitch(SM.x.subarray(SM.a, SM.b)); if (!f) { log(L('noPitch'), 'bad'); return; }
      const m = 69 + 12 * Math.log2(f / 440); SM.root = Math.round(m * 16) / 16; ns.value = Math.round(SM.root);
      log(L('detected').replace('{n}', noteName(Math.round(m))).replace('{c}', Math.round((m - Math.round(m)) * 100)), 'ok'); }, 'sm'));
    c.appendChild(rr);
  }
  SM.info = el('div', 'dim'); c.appendChild(SM.info);
  if (SM.mode === 2) {                                    /* the break's tools */
    const bt = el('div', 'tools'); bt.style.marginTop = '6px';
    const au = select([8, 12, 16].map(n => [n, L('brkUpTo') + ' ' + n]), SM.auto, v => SM.auto = +v);
    const gr = select([4, 8, 16].map(n => [n, String(n)]), SM.grid, v => SM.grid = +v);
    const ba = select([1, 2, 4, 8].map(n => [n, n + ' ' + L('bars')]), SM.bars || 1, v => { SM.bars = +v; showInfo(); });
    SM.bpmEl = el('span', 'dim');
    bt.append(button(L('brkAuto'), () => { if (SM.x) { autoCuts(SM.auto); redraw(); } }, 'sm'), au, button(L('brkGrid'), () => { if (SM.x) { gridCuts(SM.grid); redraw(); } }, 'sm'), gr,
      button(L('brkSnap'), () => { if (SM.x) { snapCuts(); redraw(); } }, 'sm'), button(L('brkClear'), () => { SM.cuts = []; redraw(); }, 'sm'), el('span', 'dim', '·'), ba, SM.bpmEl);
    c.appendChild(bt);
  }
  const cv = el('canvas', 'roll'); cv.style.height = '150px'; cv.style.marginTop = '8px'; c.appendChild(cv); SM.cv = cv; waveEvents(cv);
  SM.padsEl = el('div', 'row'); SM.padsEl.style.cssText = 'flex-wrap:wrap;gap:4px;margin-top:6px'; c.appendChild(SM.padsEl);
  const r2 = el('div', 'tools'); SM.prog = el('span', 'dim');
  r2.append(button(L('hearIt'), hearPart, 'sm'), button(L('stopIt'), stopSample, 'sm'), button(L('rev'), reversePart, 'sm'), button(L('wav'), saveWav, 'sm'),
    button(L('smpSend'), uploadSamples, 'pri'), button(L('smpErase'), eraseSlot, 'red'), SM.prog);
  c.appendChild(r2);
  if (SM.mode === 1) {                                    /* (5.37) the KIT: its cells, then DUST plays it */
    const kh = el('div', 'dim', L('kitHelp')); kh.style.marginTop = '6px'; c.insertBefore(kh, SM.padsEl);
    const kw = el('div', '', L('kitWhere')); kw.style.cssText = 'margin-top:6px;font-weight:600'; c.insertBefore(kw, SM.padsEl);
    const r3 = el('div', 'tools'), l = el('label', 'dim'), i = el('input'); i.type = 'checkbox'; i.checked = SM.doKit; i.onchange = () => SM.doKit = i.checked; l.append(i, ' ' + L('kitOn')); r3.append(l); c.appendChild(r3);
  }
  if (SM.mode === 2) {                                    /* once sent */
    const r3 = el('div', 'tools'); const ck = (k, t) => { const l = el('label', 'dim'), i = el('input'); i.type = 'checkbox'; i.checked = SM[k]; i.onchange = () => SM[k] = i.checked; l.append(i, ' ' + t); return l; };
    if (SM.tgt === DRUM_T) SM.tgt = 0;
    const ts = select(SHOWN.filter(t => t !== DRUM_T).map(t => [t, trkName(t) + L('slcTag')]), SM.tgt, v => SM.tgt = +v);   /* (a synth track: SLICE; 5.51: no longer the drums, PULSE is all synthesis) */
    r3.append(el('span', 'dim', L('after')), ck('doTrack', L('onTrk')), ts, ck('doPat', L('patOn')), ck('doTempo', L('tempoOn')));
    c.appendChild(r3);
  }
  if (info) readSlots(!SM.slots); redraw();
}
async function kitFill(k, f) {                            /* (5.37) a cell of the KIT: its file, its sound, its name */
  try { const x = await decodeTo(f, 22050, SM.norm); const o = SM.kit[k]; SM.kit[k] = { x, name: kitNm((f.name || '').replace(/\.[^.]*$/, '')), vol: o ? o.vol : 100, pit: o ? o.pit : 0, dec: o ? o.dec : 127, ply: o ? o.ply : 1 }; SM.files = [f]; SM.x = SM.x || x; }
  catch (e) { log(L('noAudio') + (f.name || ''), 'bad'); }
}
async function loadFiles(files) {
  if (SM.mode === 1) { let k = 0; for (const f of files) { while (k < 16 && SM.kit[k]) k++; if (k >= 16) break; await kitFill(k++, f); } drawSamples(); return; }
  SM.files = files; SM.x = null; SM.cuts = []; if (!files.length) return;
  try { SM.x = await decodeTo(files[0], 22050, SM.norm); SM.a = 0; SM.b = SM.x.length; SM.ls = Math.floor(SM.x.length * 0.1);
    if (SM.name === 'SAMPLE' || !SM.name) SM.name = (files[0].name || 'SAMPLE').replace(/\.[^.]*$/, '').toUpperCase().replace(/[^A-Z0-9 ]/g, '').slice(0, 8) || 'SAMPLE';
    SM.bars = barsFor(partDur()); if (SM.mode === 2) autoCuts(SM.auto);
    drawSamples();
  } catch (e) { log(L('noAudio') + (files[0].name || ''), 'bad'); }
}
function drawWave() {
  const cv = SM.cv; if (!cv) return; const W = cv.clientWidth || 800, H = 150, dpr = (typeof devicePixelRatio !== 'undefined' && devicePixelRatio) || 1;
  cv.width = W * dpr; cv.height = H * dpr; const g = cv.getContext('2d'); g.setTransform(dpr, 0, 0, dpr, 0, 0);
  g.fillStyle = '#0A0A0C'; g.fillRect(0, 0, W, H); const x = SM.x; if (!x) return;
  const n = x.length, px = i => i / n * W;
  if (SM.mode === 2) { const bd = bounds(); for (let k = 0; k + 1 < bd.length; k++) { g.fillStyle = k === SM.playing ? '#FF4FB030' : k & 1 ? '#ffffff08' : '#ffffff14'; g.fillRect(px(bd[k]), 0, px(bd[k + 1]) - px(bd[k]), H); } }
  else if (!SM.mode) { g.fillStyle = '#ffffff10'; g.fillRect(px(SM.a), 0, px(SM.b) - px(SM.a), H); }
  g.strokeStyle = '#3D8CFF'; g.beginPath();
  for (let i = 0; i < W; i++) { let mn = 1, mx = -1; const s0 = Math.floor(i / W * n), s1 = Math.max(s0 + 1, Math.floor((i + 1) / W * n)); for (let j = s0; j < s1; j++) { if (x[j] < mn) mn = x[j]; if (x[j] > mx) mx = x[j]; } g.moveTo(i + 0.5, H / 2 - mx * H / 2); g.lineTo(i + 0.5, H / 2 - mn * H / 2); }
  g.stroke();
  const mark = (i, c, t) => { g.fillStyle = c; g.fillRect(px(i) - 1, 0, 2, H); g.font = '11px system-ui'; g.fillText(t, px(i) + 4, 12); };
  if (SM.mode !== 1) { mark(SM.a, '#FFFFFF', L('start')); mark(SM.b, '#FF2A3D', L('end')); }
  if (!SM.mode && SM.loop) mark(SM.ls, '#FF4FB0', L('lstart'));
  if (SM.mode === 2) { SM.cuts.forEach(c => { g.fillStyle = '#FF4FB0'; g.fillRect(px(c) - 1, 0, 2, H); }); g.font = 'bold 11px system-ui'; g.fillStyle = '#FF4FB0';
    const bd = bounds(); for (let k = 0; k + 1 < bd.length; k++) g.fillText(String(k + 1), px(bd[k]) + 4, H - 6); }
}
function sliceAt(i) { const bd = bounds(); for (let k = 0; k + 1 < bd.length; k++) if (i >= bd[k] && i < bd[k + 1]) return k; return -1; }
function waveEvents(cv) {
  let which = null;
  const at = ev => { const rc = cv.getBoundingClientRect(); return { i: clamp(Math.round((ev.clientX - rc.left) / rc.width * SM.x.length), 0, SM.x.length), pxOf: v => v / SM.x.length * rc.width, x: ev.clientX - rc.left }; };
  cv.addEventListener('pointerdown', ev => { if (!SM.x || SM.mode === 1) return; const p = at(ev);
    const hs = [['a', SM.a], ['b', SM.b]]; if (!SM.mode && SM.loop) hs.push(['ls', SM.ls]); if (SM.mode === 2) SM.cuts.forEach((c, k) => hs.push([k, c]));
    const d = hs.map(([k, v]) => [k, Math.abs(p.pxOf(v) - p.x)]).sort((u, w) => u[1] - w[1]);
    if (SM.mode === 2 && d[0][1] > 8) { const k = sliceAt(p.i); if (k >= 0) playSlice(k); return; }   /* (between the marks: hear that slice) */
    which = d[0][0]; cv.setPointerCapture(ev.pointerId); move(ev); });
  const move = ev => { if (which === null) return; const i = at(ev).i;
    if (which === 'a') SM.a = Math.min(i, SM.b - 64); else if (which === 'b') SM.b = Math.max(i, SM.a + 64); else if (which === 'ls') SM.ls = i;
    else { const lo = which ? SM.cuts[which - 1] : SM.a, hi = which + 1 < SM.cuts.length ? SM.cuts[which + 1] : SM.b; SM.cuts[which] = clamp(i, lo + CUTMIN, hi - CUTMIN); }
    SM.ls = clamp(SM.ls, SM.a, SM.b - 32); drawWave(); showInfo(); };
  cv.addEventListener('pointermove', move);
  cv.addEventListener('pointerup', () => { if (which === 'a' || which === 'b') { normCuts(); redraw(); } which = null; });
  cv.addEventListener('dblclick', ev => { if (!SM.x || SM.mode !== 2) return; const p = at(ev);   /* double-click: a cut added there, or the one there taken out */
    const k = SM.cuts.findIndex(c => Math.abs(p.pxOf(c) - p.x) <= 8);
    if (k >= 0) SM.cuts.splice(k, 1); else if (SM.cuts.length < 15) { SM.cuts.push(p.i); normCuts(); } else log(L('max16'), 'bad');
    redraw(); });
}
/* (5.42, Loup) a cell's name as the FM-1 shows it: 6 capitals, letters and digits */
function kitNm(t) { return String(t || '').normalize('NFD').replace(/[̀-ͯ]/g, '').toUpperCase().replace(/[^A-Z0-9 -]/g, ' ').replace(/\s+/g, ' ').trim().slice(0, 6).trim(); }
function hearCell(c) {                                    /* a cell as the FM-1 plays it: its PITCH, its VOLUME, its DECAY */
  const s = playBuf(c.x), g = SM.ctx.createGain(), t = SM.ctx.currentTime; s.disconnect(); s.connect(g); g.connect(SM.ctx.destination);
  s.playbackRate.value = Math.pow(2, c.pit / 12); g.gain.setValueAtTime(c.vol / 100, t);
  if (c.dec < 127) g.gain.setTargetAtTime(0, t, 0.004 * Math.pow(1.05, c.dec));
}
const PLY = ['ONE', 'GATE', 'LOOP', 'TOGGLE'];
function drawKit(E) {                                     /* (5.37) the 16 cells, a line each: the sound, its name, how it plays (5.42) */
  E.style.cssText = 'display:grid;grid-template-columns:auto minmax(90px,1fr) auto auto minmax(80px,1fr) minmax(80px,1fr) minmax(80px,1fr) auto;gap:4px 8px;align-items:center;margin-top:6px;max-width:900px';
  const H = L('kitCols'); E.append(...['', H[0], '', H[1], H[2], H[3], H[4], ''].map(t => el('span', 'dim', t)));
  const pick = k => { const f = $('files'); f.value = ''; f.onchange = async () => { if (f.files[0]) { await kitFill(k, f.files[0]); drawSamples(); } }; f.click(); };
  const drop = (n, k) => { n.ondragover = ev => ev.preventDefault(); n.ondrop = async ev => { ev.preventDefault(); const f = ev.dataTransfer.files[0]; if (f) { await kitFill(k, f); drawSamples(); } }; };
  const knob = (c, key, lo, hi, show) => { const w = el('span', ''), r = el('input'), v = el('span', 'dim'); w.style.cssText = 'display:flex;gap:6px;align-items:center';
    r.type = 'range'; r.min = lo; r.max = hi; r.value = c[key]; r.style.cssText = 'flex:1;min-width:50px'; v.style.cssText = 'min-width:30px;text-align:right'; v.textContent = show(c[key]);
    r.oninput = () => { c[key] = +r.value; v.textContent = show(c[key]); }; w.append(r, v); return w; };
  for (let k = 0; k < 16; k++) {
    const c = SM.kit[k], n = el('b', '', String(k + 1)); n.style.cssText = 'text-align:right;min-width:18px'; drop(n, k); E.appendChild(n);
    if (!c) { const b = button(L('kitAdd'), () => pick(k), 'sm'); b.style.gridColumn = 'span 7'; b.style.justifySelf = 'start'; drop(b, k); E.appendChild(b); continue; }
    const nm = el('input', 'txt'); nm.value = c.name; nm.maxLength = 6; nm.style.cssText = 'width:100%;box-sizing:border-box;text-transform:uppercase;font-weight:bold';
    nm.oninput = () => { const t = kitNm(nm.value); if (t !== nm.value.toUpperCase().trim()) nm.value = t; c.name = t; }; nm.onblur = () => { c.name = kitNm(nm.value) || String(k + 1); nm.value = c.name; }; drop(nm, k);
    const sel = select(PLY.map((t, i) => [i + 1, t]), c.ply, v => c.ply = +v);
    E.append(nm, button('▶', () => hearCell(c), 'sm'), sel, knob(c, 'vol', 0, 100, x => String(x)), knob(c, 'pit', -24, 24, x => (x > 0 ? '+' : '') + x), knob(c, 'dec', 1, 127, x => x >= 127 ? 'OFF' : String(x)),
      button('✕', () => { SM.kit[k] = null; drawSamples(); }, 'sm'));
  }
}
function drawPads() {
  const E = SM.padsEl; if (!E) return; E.innerHTML = ''; if (SM.mode === 1) { drawKit(E); return; } if (SM.mode !== 2 || !SM.x) return;
  const bd = bounds(); for (let k = 0; k + 1 < bd.length; k++) { const b = button(String(k + 1), () => playSlice(k), 'sm' + (k === SM.playing ? ' on' : '')); b.title = ((bd[k + 1] - bd[k]) / 22050 * 1000).toFixed(0) + ' ms'; E.appendChild(b); }
}
function playBuf(part, loop, ls) {
  stopSample(); if (!SM.ctx) SM.ctx = new AudioContext(); const ac = SM.ctx, b = ac.createBuffer(1, Math.max(1, part.length), 22050); b.copyToChannel(part, 0);
  const s = ac.createBufferSource(); s.buffer = b; if (loop) { s.loop = true; s.loopStart = ls / 22050; s.loopEnd = part.length / 22050; }
  s.connect(ac.destination); s.start(); SM.src = s; return s;
}
function stopSample() { if (SM.src) try { SM.src.stop(); } catch (e) {} SM.src = null; }
function playSlice(k) { const bd = bounds(); if (k < 0 || k + 1 >= bd.length) return; SM.playing = k; const s = playBuf(SM.x.slice(bd[k], bd[k + 1])); s.onended = () => { if (SM.playing === k) { SM.playing = -1; drawWave(); drawPads(); } }; drawWave(); drawPads(); }
function hearPart() {
  if (!SM.x) return;
  if (SM.mode === 1) { playBuf(SM.x); return; }
  playBuf(SM.x.slice(SM.a, SM.b), !SM.mode && SM.loop, SM.ls - SM.a);
}
function reversePart() {
  if (!SM.x) return; const a = SM.mode === 1 ? 0 : SM.a, b = SM.mode === 1 ? SM.x.length : SM.b; SM.x.subarray(a, b).reverse();
  SM.cuts = SM.cuts.map(c => a + b - c); normCuts(); redraw();
}
function saveWav() {
  if (!SM.x) return; const p = SM.mode === 1 ? SM.x : SM.x.slice(SM.a, SM.b), n = p.length, f = new Uint8Array(44 + 2 * n), dv = new DataView(f.buffer);
  const s = (o, t) => { for (let i = 0; i < t.length; i++) f[o + i] = t.charCodeAt(i); };
  s(0, 'RIFF'); dv.setUint32(4, 36 + 2 * n, true); s(8, 'WAVEfmt '); dv.setUint32(16, 16, true); dv.setUint16(20, 1, true); dv.setUint16(22, 1, true);
  dv.setUint32(24, 22050, true); dv.setUint32(28, 44100, true); dv.setUint16(32, 2, true); dv.setUint16(34, 16, true); s(36, 'data'); dv.setUint32(40, 2 * n, true);
  for (let i = 0; i < n; i++) dv.setInt16(44 + 2 * i, clamp(Math.round(p[i] * 32767), -32768, 32767), true);
  save(f, (SM.name || 'SAMPLE').toLowerCase().replace(/\s+/g, '-') + '.wav', 'audio/wav');
}
async function recSample(btn) {                           /* the computer's audio input (a microphone, a line in), then as a file */
  if (SM.rec) { SM.rec.stop(); return; }
  try {
    const st = await navigator.mediaDevices.getUserMedia({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } });
    const mr = new MediaRecorder(st), parts = [];
    mr.ondataavailable = e => { if (e.data && e.data.size) parts.push(e.data); };
    mr.onstop = () => { st.getTracks().forEach(t => t.stop()); SM.rec = null; SM.name = 'SAMPLE'; loadFiles([new File(parts, 'REC.webm', { type: mr.mimeType || 'audio/webm' })]); };
    mr.start(); SM.rec = mr; btn.textContent = L('smpRecStop'); btn.classList.add('on');
  } catch (e) { SM.rec = null; log(L('noMic') + (e.message || e), 'bad'); }
}
async function resample(x, r) {
  if (r === 22050 || !x.length) return x;
  const n = Math.max(1, Math.ceil(x.length * r / 22050)), oc = new OfflineAudioContext(1, n, r), b = oc.createBuffer(1, x.length, 22050); b.copyToChannel(x, 0);
  const s = oc.createBufferSource(); s.buffer = b; s.connect(oc.destination); s.start(); return (await oc.startRendering()).getChannelData(0);
}
async function uploadSamples() {
  const k = SM.slot, mode = SM.mode, lp = SM.loop, root = SM.root;
  if (mode === 1 ? !SM.kit.some(c => c) : !SM.files.length || !SM.x) return;
  if (!confirm(L('smpSure').replace('{k}', k + 1))) return;
  if (mode === 2 && SM.doPat && !confirm(L('surePat').replace('{t}', trkName(SM.tgt)))) return;
  const MAX = Math.floor((smax() + 64) / 2) - (mode === 1 ? 160 : 0), zones = [], blob = []; let used = 0; liveBusy++;
  try {
    /* what goes: each sound at 22.05 kHz first, then all at the rate that fits */
    let parts = [];
    if (mode === 1) { const last = SM.kit.reduce((m, c, i) => c ? i : m, -1); for (let i = 0; i <= last; i++) parts.push(SM.kit[i] ? SM.kit[i].x : new Float32Array(512)); }   /* (5.37: the cells in order, an empty one silent) */
    else if (mode === 0) parts = [SM.x.slice(SM.a, SM.b)];
    else { const bd = bounds(); for (let j = 0; j + 1 < bd.length; j++) parts.push(SM.x.slice(bd[j], bd[j + 1])); }
    const total = parts.reduce((s, p) => s + p.length, 0), R = rateFor(total), rate16 = Math.round(R / 44100 * 65536);
    for (let i = 0; i < parts.length; i++) {
      let x = await resample(parts[i], R);
      const room = (MAX - used) * 2 - 2; if (room < 64) { log(L('tooLong') + (used * 2 / R).toFixed(1) + L('sec'), 'bad'); break; }
      if (x.length > room) { x = x.slice(0, room); log(L('tooLong') + ((used * 2 + room) / R).toFixed(1) + L('sec'), 'bad'); }
      const n = x.length, looped = !mode && lp ? 1 : 0, ls = looped ? clamp(Math.round((SM.ls - SM.a) * R / 22050), 0, n - 2) : n - 1, le = n - 1;
      const { data, st } = ima(x, ls), off = used;
      blob.push(data); used += data.length; if (used & 1) { blob.push(new Uint8Array(1)); used++; }
      const nt = mode ? GM_IN[i] : root;
      zones.push({ off, n, ls, le, rate: rate16, root16: Math.round(nt * 16), pred: st[0], idx: st[1], lo: mode ? nt : 0, hi: mode ? nt : 127, looped });
    }
    if (mode === 1) {                                     /* (5.42) the cells' sheet, the data's last 160 bytes: NAME, VOLUME, PITCH, DECAY, PLAY */
      const sh = new Uint8Array(160);
      for (let i = 0; i < 16; i++) { const c = SM.kit[i] || { name: '', vol: 100, pit: 0, dec: 127, ply: 1 }, nm = kitNm(c.name), q = 10 * i;
        for (let j = 0; j < nm.length; j++) sh[q + j] = nm.charCodeAt(j); sh[q + 6] = clamp(c.vol, 0, 100); sh[q + 7] = clamp(c.pit, -24, 24) & 255; sh[q + 8] = clamp(c.dec, 1, 127); sh[q + 9] = clamp(c.ply, 1, 4); }
      blob.push(sh); used += 160;
    }
    const data = new Uint8Array(used); let o = 0; for (const b of blob) { data.set(b, o); o += b.length; }
    const h = new Uint8Array(480), dv = new DataView(h.buffer);
    h.set([0x46, 0x53, 0x4D, 0x50]); dv.setUint16(4, 1, true); h[6] = zones.length;
    if (DEF_NM.test(SM.name)) SM.name = defName(mode, k);
    const nm = SM.name.toUpperCase().slice(0, 8); for (let i = 0; i < nm.length; i++) h[8 + i] = nm.charCodeAt(i) & 127;
    dv.setUint32(16, data.length, true); dv.setUint32(20, crc32(data), true); if (mode === 1) h.set([0x4B, 0x43, 0x45, 0x4C], 24);   /* "KCEL" (5.42) */
    zones.forEach((z, i) => { const b = 32 + 28 * i; dv.setUint32(b, z.off, true); dv.setUint32(b + 4, z.n, true); dv.setUint32(b + 8, z.ls, true); dv.setUint32(b + 12, z.le, true);
      dv.setUint32(b + 16, z.rate, true); dv.setInt16(b + 20, z.root16, true); dv.setInt16(b + 22, z.pred, true); h[b + 24] = z.idx; h[b + 25] = z.lo; h[b + 26] = z.hi; h[b + 27] = z.looped; });
    await sendSlot(k, h, data, f => { SM.prog.textContent = Math.floor(f * 100) + ' %'; });
    SM.prog.textContent = ''; log(L('smpDone') + (k + 1) + ' (' + zones.length + L('zones') + ', ' + Math.ceil(data.length / 1024) + ' KB, ' + (R / 1000).toFixed(R % 1000 ? 2 : 0) + ' kHz)', 'ok'); readSlots();
    if (mode === 2) await breakOnTrack(k, zones.length);
    if (mode === 1 && SM.doKit) { await kitOnDust(k); log(L('kitPlayed').replace(/\{n\}/g, SM.name), 'ok'); }
  } catch (e) { SM.prog.textContent = ''; fail(e); } finally { liveBusy--; }
}
/* the break sent: on a synth track, SLICE (USR SLICE, its SRC this slot). Its tempo, its pattern (slice k where it was:
 * key k). (5.51: PULSE is all synthesis, no break on it) */
async function breakOnTrack(k, nz) {
  const t = SM.tgt === DRUM_T ? 0 : SM.tgt, bpm = bpmOf();
  if (SM.doTrack) {
    if (!NAMES.presets.length) await retryBusy(() => readNames(), 80);
    const p = NAMES.presets.find(p => p.name === 'USR SLICE') || NAMES.presets.find(p => p.eng === ENGINES.indexOf('SLICE'));
    if (p) await retryBusy(() => live(10, t, p.i & 255, p.i >> 8), 80);
    await retryBusy(() => ask(ED.SET, [t, 0, ...w16(k + 1)]), 80);
  }
  if (SM.doTempo) { const bp = Math.round(bpm * 10); if (bp >= 300 && bp <= 3000) await retryBusy(() => live(13, bp & 255, bp >> 8, 255), 80); }
  if (SM.doPat) {
    const bd = bounds().slice(0, nz + 1), steps = Math.min(128, SM.bars * 16), tps = steps * 96 / (SM.b - SM.a), notes = [];
    for (let j = 0; j < nz; j++) { const at = Math.round((bd[j] - SM.a) * tps), nx = j + 1 < nz ? Math.round((bd[j + 1] - SM.a) * tps) : steps * 96;
      if (at < steps * 96) notes.push({ at, len: Math.max(6, nx - at - 2), note: 60 + j, vel: 100, cond: 0, rat: 1 }); }
    const P = await retryBusy(() => patRead(t, 255), 80); await retryBusy(() => patWrite(t, P.pt, steps, notes), 80);
  }
  if (SM.doTrack || SM.doPat) log(L('brkDone').replace('{t}', trkName(t)).replace('{how}', 'SLICE').replace('{k}', k + 1), 'ok');
}
async function kitOnDust(k) {                           /* (5.37) DUST in KIT, its SOURCE this slot: a sound a key */
  if (!NAMES.presets.length) await retryBusy(() => readNames(), 80);
  const p = NAMES.presets.find(p => p.name === 'KIT 16') || NAMES.presets.find(p => p.eng === ENGINES.indexOf('SLICE'));
  if (p) await retryBusy(() => live(10, 0, p.i & 255, p.i >> 8), 80);
  await retryBusy(() => ask(ED.SET, [0, 0, ...w16(k + 1)]), 80);
}
async function eraseSlot() { const k = SM.slot; if (!confirm(L('smpSure').replace('{k}', k + 1))) return; try { await ask(ED.SAMPLE, [4, k]); readSlots(); } catch (e) { fail(e); } }
/* ---------------------------------------------------------------- projects */
async function refreshInfo() {
  const b = await ask(ED.INFO);
  info = { proto: b[0], ntrk: b[1], proj: b[3], used: u16(b, 4), us: u32(b, 6), ver: str(b, 10, 32) };
  $('s_ver').textContent = info.ver; $('s_proj').textContent = info.proj + 1;
  if ($('tab_projects').classList.contains('on')) drawProjects();
  return info;
}
async function dlFile(kind, slot, name) { try { log(name + '…'); const d = await fileRead(kind, slot); save(d, name); log(L('got') + name + ' (' + d.length + ' B)', 'ok'); } catch (e) { fail(e); } }
