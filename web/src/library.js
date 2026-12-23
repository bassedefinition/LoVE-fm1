/* Library: the FM-1's sounds and kits listed, your 32 sounds (renamed, moved, erased, their kind, saved to a file
 * and back) and your 16 favourites (first in PRESETS). Drum kit: the kits on the PULSE track, each pad's TUNE and
 * DECAY (ED_LIVE op 11), heard. */
words({
  libTitle: 'Your sounds', libHelp: 'Your 32 places (on the FM-1: SAVE, then SELECT to USER; to play them: SOUNDS, category YOURS). Rename, choose the kind, move (↑), erase, put on the track chosen (▶). Nothing changes on the FM-1 until SEND.\nTO A FILE / FROM A FILE: all 32 (with your favourites), as the FM-1 keeps them.',
  read: 'READ', send: 'SEND TO THE FM-1', toFile: 'TO A FILE', fromFile: 'FROM A FILE', uErase: 'erase', onTrack: '▶ track', empty: '(empty)',
  sent: 'Your sounds sent: the FM-1 saves them.', notUs: 'Not a file of your sounds (.s3u).',
  favs: 'Your favourites', favHelp: 'The 16 sounds PRESETS shows first (on the FM-1: SOUNDS, category FAVS; KNOB 4 adds one or takes it out, KNOB 3 moves it). Add one from the lists; ↑ moves it, × takes it out. Sent with your sounds (SEND).', favFull: '16 favourites already.',
  lists: 'The FM-1\'s lists', listsHelp: 'Its factory sounds (by kind, with their engine) and its drum kits. ▶: on the track chosen. ★: into your favourites.',
  kitsTitle: 'Drum kit', kitsHelp: 'PULSE is all synthesis (a kit of samples goes to DUST, as a KIT: Samples tab). PULSE PLAYS: INIT, the factory kits 606 707 808 909 BREAK, or one of your 4 kits. The pads: TUNE (−8..+7) and DECAY (−4..+3) of each sound, heard at once; ▶ plays it. They are kept with the project (and the pattern) as on the FM-1.',
  tune: 'TUNE', dec: 'DECAY', resetPads: 'all to 0',
  cellTitle: 'Kit sounds, in depth', cellHelp: 'Each cell of PULSE with all of its engine, as the FM-1\'s SOUND pages (PULSE EDIT): SOURCE FILTER HIT AMP MIX. Choose a cell, then its MODEL (DRUM SNARE CLAP HAT OPEN HAT CYMBAL BELL: a new model starts from its own values) and every knob it has (only the model\'s own are shown). Heard after each change. On INIT or a factory kit, the first change makes the first empty KIT a copy of it, as on the FM-1. PAN VELO CHOKE belong to the sound\'s place, not to the kit.', cellPlay: '▶ PLAY'
}, {
  libTitle: 'Tes sons', libHelp: 'Tes 32 places (sur la FM-1 : SAVE, puis SELECT jusqu\'à USER ; pour les jouer : SOUNDS, catégorie YOURS). Renommer, choisir la catégorie, déplacer (↑), effacer, mettre sur la piste choisie (▶). Rien ne change sur la FM-1 avant ENVOYER.\nVERS UN FICHIER / D\'UN FICHIER : les 32 (avec tes favoris), comme la FM-1 les garde.',
  read: 'LIRE', send: 'ENVOYER À LA FM-1', toFile: 'VERS UN FICHIER', fromFile: 'D\'UN FICHIER', uErase: 'effacer', onTrack: '▶ piste', empty: '(vide)',
  sent: 'Tes sons envoyés : la FM-1 les enregistre.', notUs: 'Pas un fichier de tes sons (.s3u).',
  favs: 'Tes favoris', favHelp: 'Les 16 sons que PRESETS montre d\'abord (sur la FM-1 : SOUNDS, catégorie FAVS ; KNOB 4 en ajoute un ou le retire, KNOB 3 le déplace). Ajoutes-en depuis les listes ; ↑ le déplace, × le retire. Envoyés avec tes sons (ENVOYER).', favFull: 'Déjà 16 favoris.',
  lists: 'Les listes de la FM-1', listsHelp: 'Ses sons d\'usine (par catégorie, avec leur moteur) et ses kits de batterie. ▶ : sur la piste choisie. ★ : dans tes favoris.',
  kitsTitle: 'Kit batterie', kitsHelp: 'PULSE est tout en synthèse (un kit d\'échantillons va sur DUST, en KIT : onglet Échantillons). PULSE JOUE : INIT, les kits d\'usine 606 707 808 909 BREAK, ou un de tes 4 kits. Les pads : TUNE (−8..+7) et DECAY (−4..+3) de chaque son, entendus tout de suite ; ▶ le joue. Ils sont gardés avec le projet (et le pattern) comme sur la FM-1.',
  tune: 'TUNE', dec: 'DECAY', resetPads: 'tout à 0',
  cellTitle: 'Sons du kit, en profondeur', cellHelp: 'Chaque case de PULSE avec tout son moteur, comme les pages SOUND de la FM-1 (PULSE EDIT) : SOURCE FILTER HIT AMP MIX. Choisis une case, puis son MODEL (DRUM SNARE CLAP HAT OPEN HAT CYMBAL BELL : un nouveau modèle part de ses propres valeurs) et chaque bouton qu\'il a (seuls ceux du modèle sont montrés). Entendu après chaque réglage. Sur INIT ou un kit d\'usine, le premier réglage fait du premier KIT vide sa copie, comme sur la FM-1. PAN VELO CHOKE sont à la place du son, pas au kit.', cellPlay: '▶ JOUER'
});
const US_N = 32, US_REC = 80, US_LEN = 8 + US_N * US_REC, US_FV = US_LEN + 2 + 32, US_FILE = US_FV + 40;
/* your sounds' bank as the FM-1 keeps it; (LoVE) none yet (a new FM-1: "nothing there"): an empty one, all places free */
async function usFile() {
  try { return await fileRead(1, 0); }
  catch (e) {
    if (e.message !== L('err')[3]) throw e;
    const f = new Uint8Array(US_FV); f.set([0x53, 0x33, 0x55, 0x53, 1, US_N, 0, 0]); f[US_LEN] = 0x46; f[US_LEN + 1] = 0x56; f.fill(0xFF, US_LEN + 2, US_FV); return f;
  }
}
const LIB = { f: null, recs: [], fav: [] };
function usParse(f) {
  if (!f || f.length < US_LEN || f[0] !== 0x53 || f[1] !== 0x33 || f[2] !== 0x55 || f[3] !== 0x53) return false;
  const full = new Uint8Array(US_FILE); full.set(f.slice(0, Math.min(f.length, US_FILE)));
  if (f.length < US_FV || f[US_LEN] !== 0x46 || f[US_LEN + 1] !== 0x56) { full[US_LEN] = 0x46; full[US_LEN + 1] = 0x56; for (let i = 0; i < 16; i++) { full[US_LEN + 2 + 2 * i] = 0xFF; full[US_LEN + 3 + 2 * i] = 0xFF; } }
  LIB.f = full; LIB.recs = []; for (let k = 0; k < US_N; k++) LIB.recs.push(full.slice(8 + k * US_REC, 8 + (k + 1) * US_REC));
  LIB.fav = []; for (let i = 0; i < 16; i++) { const v = u16(full, US_LEN + 2 + 2 * i); if (v !== 0xFFFF) LIB.fav.push(v); }
  return true;
}
function usBytes() {
  const f = LIB.f.slice(); f.set([0x53, 0x33, 0x55, 0x53, 1, US_N, 0, 0]);
  LIB.recs.forEach((r, k) => f.set(r, 8 + k * US_REC));
  f[US_LEN] = 0x46; f[US_LEN + 1] = 0x56; for (let i = 0; i < 16; i++) { const v = i < LIB.fav.length ? LIB.fav[i] : 0xFFFF; f[US_LEN + 2 + 2 * i] = v & 255; f[US_LEN + 3 + 2 * i] = v >> 8; }
  return f;
}
const recName = r => r[0] === 0xA5 ? str(r, 4, 12) : '';
function favName(v) { if (v >= 2000) return dxName(v - 2000); if (v >= 1000) { const r = LIB.recs[v - 1000]; return (r && recName(r)) || 'USER ' + (v - 999); } const p = NAMES.presets[v]; return p ? p.name : '#' + v; }
async function libRead() { try { if (!usParse(await usFile())) throw new Error(L('notUs')); drawLibrary(); } catch (e) { fail(e); } }
function drawLibrary() {
  const P = $('tab_library'); P.innerHTML = '';
  const cards = el('div', 'cards'); cards.style.gridTemplateColumns = 'minmax(0,3fr) minmax(280px,2fr)'; P.appendChild(cards);
  const left = el('div'), right = el('div'); left.style.cssText = right.style.cssText = 'display:flex;flex-direction:column;gap:12px;min-width:0'; cards.append(left, right);
  const c = card(left, L('libTitle'), '', L('libHelp'));
  const r = el('div', 'tools');
  r.append(button(L('read'), libRead), button(L('send'), async () => { if (!LIB.f) return; try { await fileWrite(1, 0, usBytes()); log(L('sent'), 'ok'); await retryBusy(() => readNames()); } catch (e) { fail(e); } }, 'pri'),
    button(L('toFile'), () => { if (LIB.f) save(usBytes(), 'love-your-sounds.s3u'); }),
    button(L('fromFile'), () => pick(d => { if (!usParse(d)) { log(L('notUs'), 'bad'); return; } drawLibrary(); }, '.s3u')));
  c.appendChild(r);
  if (LIB.f) {
    const tb = el('table', 'tb');
    LIB.recs.forEach((rec, k) => {
      const tr = el('tr'), used = rec[0] === 0xA5; tr.appendChild(el('td', 'dim', String(k + 1)));
      const nm = el('input', 'txt'); nm.maxLength = 12; nm.value = recName(rec); nm.placeholder = L('empty'); nm.disabled = !used; nm.style.width = '130px';
      nm.oninput = () => { const s = nm.value.toUpperCase().slice(0, 12); for (let i = 0; i < 12; i++) rec[4 + i] = i < s.length ? s.charCodeAt(i) & 127 : 0; };
      const kd = select(NAMES.kinds.filter(x => x.name !== 'KIT').map(x => [x.i, x.name]), rec[2], v => rec[2] = +v); kd.disabled = !used;
      const tds = [nm, kd, el('span', 'dim', used ? ENGINES[rec[1]] || '?' : ''),
        button('↑', () => { if (k) { [LIB.recs[k - 1], LIB.recs[k]] = [LIB.recs[k], LIB.recs[k - 1]]; LIB.fav = LIB.fav.map(v => v === 1000 + k ? 999 + k : v === 999 + k ? 1000 + k : v); drawLibrary(); } }, 'sm'),
        button(L('uErase'), () => { rec.fill(0); LIB.fav = LIB.fav.filter(v => v !== 1000 + k); drawLibrary(); }, 'sm red'),
        button(L('onTrack'), () => act(10, trkOfEng(rec[1]), (1000 + k) & 255, (1000 + k) >> 8), 'sm'),
        button('★', () => addFav(1000 + k), 'sm')];
      if (!used) kd.style.visibility = 'hidden';
      for (const x of tds) { const td = el('td'); td.appendChild(x); tr.appendChild(td); }
      if (!used) for (const b of tr.querySelectorAll('button')) b.disabled = true;
      tb.appendChild(tr);
    });
    c.appendChild(tb);
  }
  /* the favourites */
  const fc = card(right, L('favs'), '', L('favHelp'));
  const fl = el('div', 'list'); fc.appendChild(fl);
  LIB.fav.forEach((v, i) => { const d = el('div'); const n = el('span', '', (i + 1) + '. ' + favName(v)); n.style.flex = '1';
    d.append(n, button('↑', () => { if (i) { [LIB.fav[i - 1], LIB.fav[i]] = [LIB.fav[i], LIB.fav[i - 1]]; drawLibrary(); } }, 'sm'), button('×', () => { LIB.fav.splice(i, 1); drawLibrary(); }, 'sm')); fl.appendChild(d); });
  if (!LIB.f) fl.appendChild(el('div', 'dim', L('read') + '…'));
  /* the FM-1's lists */
  const lc = card(right, L('lists'), '', L('listsHelp'));
  const q = el('input', 'txt'); q.placeholder = L('search'); q.style.width = '100%'; const ll = el('div', 'list'); ll.style.marginTop = '6px'; lc.append(q, ll);
  const draw = () => {
    ll.innerHTML = ''; const f = q.value.trim().toUpperCase(); let last = -1;
    for (const p of NAMES.presets.filter(p => !p.hidden).sort((a, b) => a.kind - b.kind || a.i - b.i)) {
      const kn = (NAMES.kinds[p.kind] || {}).name || ''; if (f && !p.name.includes(f) && !kn.includes(f)) continue;
      if (p.kind !== last) { last = p.kind; ll.appendChild(el('div', 'hd', kn)); }
      const d = el('div'); const n = el('span', '', p.name); n.style.flex = '1';
      d.append(n, el('span', 'cat', ENGINES[p.eng] || ''), button('▶', () => act(10, trkOfEng(p.eng), p.i & 255, p.i >> 8), 'sm'), button('★', () => addFav(p.i), 'sm')); ll.appendChild(d);
    }
  };
  q.oninput = draw; draw();
}
function addFav(v) { if (!LIB.f) { log(L('read') + '…', 'bad'); return; } if (LIB.fav.length >= 16) { log(L('favFull'), 'bad'); return; } if (!LIB.fav.includes(v)) LIB.fav.push(v); drawLibrary(); }
/* the drum kit */
const KIT = { knobs: [] };
function drawKits() {
  const P = $('tab_kits'); P.innerHTML = '';
  const cards = el('div', 'cards'); P.appendChild(cards);
  const c = card(cards, L('kitsTitle'), '', L('kitsHelp'), 'wide');
  const kl = el('div', 'row'); c.appendChild(kl); KIT.btns = [];
  for (const p of NAMES.presets.filter(p => !p.hidden && (NAMES.kinds[p.kind] || {}).name === 'KIT')) { const b = button(p.name, () => act(10, DRUM_T, p.i & 255, p.i >> 8), 'sm'); b.dataset.i = p.i; kl.appendChild(b); KIT.btns.push(b); }
  if (LV && LV.pkit >= 0) {                            /* (LoVE, project 28) PULSE's kit: INIT, or one of your 4 (5.51: moved here from the samples' kit page) */
    const FK = ['606', '707', '808', '909', 'BREAK'], kn = k => k > 4 ? FK[k - 5] : k ? L('mkKitN').replace('{n}', k) : 'INIT';   /* (LoVE) 5..9: the factory kits */
    const rk = el('div', 'tools');
    rk.appendChild(el('span', 'dim', L('mkKits')));
    for (const k of [0, 5, 6, 7, 8, 9, 1, 2, 3, 4]) rk.appendChild(button(kn(k), () => live(20, k, 0).then(drawKits).catch(fail), 'sm' + (LV.pkit === k ? ' pri' : '')));
    if (LV.pkit > 0 && LV.pkit <= 4) rk.appendChild(button(L('mkKitClr'), () => { if (confirm(L('mkKitSure').replace('{x}', kn(LV.pkit)))) live(20, LV.pkit, 1).then(drawKits).catch(fail); }, 'sm red'));
    c.append(rk, el('div', 'dim', L('mkKitHelp')));
  }
  const g = el('div', 'drumpads'); g.style.marginTop = '12px'; c.appendChild(g); KIT.knobs = [];
  PADS.forEach((n, p) => {
    const w = el('div', 'pgroup'); w.style.textAlign = 'center';
    const pl = button('▶ ' + n, () => { noteOut(DRUM_T, p, 110, 1); setTimeout(() => noteOut(DRUM_T, p, 0, 0), 200); }, 'sm'); pl.style.width = '100%';
    const send = () => soon('pad' + p, () => act(11, p, KIT.knobs[p][0].get() & 255, KIT.knobs[p][1].get() & 255).then(() => { noteOut(DRUM_T, p, 110, 1); setTimeout(() => noteOut(DRUM_T, p, 0, 0), 150); }));
    const t = knob({ label: L('tune'), min: -8, max: 7, value: 0, def: 0, bip: true, color: TCOL[DRUM_T], id: 'kit.' + n + '.tune', onChange: send });
    const d = knob({ label: L('dec'), min: -4, max: 3, value: 0, def: 0, bip: true, color: TCOL[DRUM_T], id: 'kit.' + n + '.dec', onChange: send });
    KIT.knobs.push([t, d]); const ks = el('div', 'knobs'); ks.style.justifyContent = 'center'; ks.append(t, d); w.append(pl, ks); g.appendChild(w);
  });
  c.appendChild(button(L('resetPads'), async () => { for (let p = 0; p < 16; p++) await live(11, p, 0, 0); }, 'sm'));
  if (LV && LV.pkit >= 0) drawCell(cards);
  if (LV) KIT.upd(LV);
}
/* (LoVE) a PULSE cell in depth: its MODEL and every knob of its engine (ED_LIVE op 19 sets one, and reads; fw/main.c
 * ed_cell), laid out as the FM-1's pages (fw/main.c DKP; DECAY, the SOUND page's, with AMP) */
const DK_MODELS = ['DRUM', 'SNARE', 'CLAP', 'HAT', 'OPEN HAT', 'CYMBAL', 'BELL'];
const DK_PAGES = [['SOURCE', [1, 2, 3]], ['FILTER', [4, 5, 6, 7]], ['HIT', [8, 9, 10, 11]], ['AMP', [12, 13, 19, 15, 20]], ['MIX', [16, 18, 17, 14]]];
const PAD_MODEL = [0, 0, 1, 2, 3, 4, 3, 0, 1, 0, 0, 5, 5, 3, 0, 5];
const DK_MOD7 = ['DRUM', 'SNARE', 'CLAP', 'HAT', 'OPEN', 'CYMBAL', 'BELL'];
const cellName = (i, m) => m !== undefined && m !== PAD_MODEL[i] && m < 7 ? DK_MOD7[m] : PADS[i];   /* (as the FM-1's fill_view) */
function dkFmt(f, v, clap, max) {                           /* a value as the FM-1 writes it (engine/drum.c drum_knob_text) */
  if (f === 2) return ['SINE', 'TRI', 'SAW', 'SQUARE', 'NOISE', 'PWM', 'METAL', max > 7 ? 'CRASH' : 'BRONZE', 'RIDE'][v] || v;   /* (METAL and up: the hats and cymbals; a CYMBAL has CRASH and RIDE) */
  if (f === 6) return ['LP', 'HP', 'BP', 'BP2', 'NOTCH', 'PEAK', 'LP2'][v] || v;
  if (f === 17) return ['KIT', 'A', 'B', 'C'][v] || v;
  if (f === 11) return v < 2 ? (v ? 'OFFSET' : 'SNAP') : 'T' + (v - 1);
  if (f === 16) return v ? (v < 0 ? 'L' : 'R') + Math.abs(v) : 'C';
  if (f === 8 && clap) return String(1 + Math.floor((v * 5 + 63) / 127));
  return String(v);
}
KIT.sel = 0; KIT.sig = '';
/* a cell read: op 19 with a knob there is not (255). Never op 23: it is a scene's name and colour too, and wiped them */
const cellRead = i => live(19, i, 255);
KIT.cellPoll = () => $('tab_kits') && $('tab_kits').classList.contains('on') && KIT.cellBox ? KIT.sel : -1;
function drawCell(cards) {
  const c = card(cards, L('cellTitle'), '', L('cellHelp'), 'wide'); KIT.sig = '';
  const row = el('div', 'drumpads'); c.appendChild(row); KIT.cellBtns = [];
  for (let i = 0; i < 16; i++) { const b = button(PADS[i], () => { KIT.sel = i; KIT.sig = ''; cellRead(i).then(() => hit(i)).catch(fail); }, 'sm'); row.appendChild(b); KIT.cellBtns.push(b); }
  const top = el('div', 'tools'); top.style.marginTop = '10px'; c.appendChild(top);
  KIT.model = select(DK_MODELS.map((n, i) => [i, n]), 0, v => live(19, KIT.sel, 0, +v).then(() => hit(KIT.sel)).catch(fail));
  top.append(el('span', 'dim', 'MODEL'), KIT.model, button(L('cellPlay'), () => hit(KIT.sel), 'sm'));
  KIT.cellBox = el('div', 'cells'); c.appendChild(KIT.cellBox);
  cellRead(KIT.sel).catch(fail);
}
const hit = p => { noteOut(DRUM_T, p, 110, 1); setTimeout(() => noteOut(DRUM_T, p, 0, 0), 200); };
KIT.cell = st => {
  const x = st.cell; if (!x || !KIT.cellBox || !document.body.contains(KIT.cellBox) || x.lane !== KIT.sel) return;
  KIT.cellBtns.forEach((b, i) => { b.textContent = cellName(i, x.models[i]); b.classList.toggle('cellon', i === KIT.sel); });
  if (document.activeElement !== KIT.model) KIT.model.value = x.models[KIT.sel];
  const clap = x.models[KIT.sel] === 2, sig = KIT.sel + ':' + x.models[KIT.sel] + ':' + x.k.map(k => k.name + k.max).join();
  if (sig !== KIT.sig) {                                 /* (another cell or model: its knobs, their names and ranges) */
    KIT.sig = sig; KIT.cellBox.innerHTML = ''; KIT.cellKnobs = [];
    const w = el('div', 'cellpages'); KIT.cellBox.appendChild(w);
    for (const [title, fs] of DK_PAGES) {
      if (!fs.some(f => x.k[f].name)) continue;          /* (a page this model has nothing on: not shown) */
      const g = el('div', 'pgroup'), h = el('h4', '', title), ks = el('div', 'knobs'); g.append(h, ks); w.appendChild(g);
      for (const f of fs) {
        const k = x.k[f], bip = f === 16 || f === 18, lo = bip ? -64 : 0;
        if (!k.name) continue;                           /* (a knob the model has not: left out) */
        const kn = knob({ label: k.name, min: lo, max: k.max, value: k.v, def: bip ? 0 : undefined, bip, color: TCOL[DRUM_T], id: 'cell.' + f,
          fmt: v => dkFmt(f, v, clap, k.max), onChange: v => { const cell = KIT.sel; soon('cell' + f, () => live(19, cell, f, v & 255).then(() => soon('cellhit', () => hit(KIT.sel), 220)).catch(fail)); } });
        kn.dataset.f = f; ks.appendChild(kn); KIT.cellKnobs.push([f, kn]);
      }
    }
  }
  for (const [f, kn] of KIT.cellKnobs) kn.set(x.k[f].v);
};
liveHooks.push(st => KIT.cell(st));
KIT.upd = st => {
  if (!$('tab_kits').classList.contains('on') || !KIT.knobs.length) return;
  st.pads.forEach((x, p) => { KIT.knobs[p][0].set(x.tune); KIT.knobs[p][1].set(x.dec); });
  const cur = st.t[DRUM_T].preset & 0x7FFF; for (const b of KIT.btns) b.classList.toggle('on', +b.dataset.i === cur);
};
liveHooks.push(st => KIT.upd(st));
