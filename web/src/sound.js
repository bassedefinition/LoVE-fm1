/* Sound: a track's sound, its 48 values as knobs (heard at once), the sounds of the FM-1 to choose from, A/B,
 * copy / paste, random, and the sound kept among yours (32 places). ED_SOUND, ED_SET, ED_DESC,
 * ED_NAMES, ED_LIVE op 10; your sounds' file (READ / WRITE kind 1). */
words({
  snd: 'Sound', sndHelp: 'Each value is heard at once on the FM-1 (drag a knob; Shift: finer; double-click: back to where it was when read).\nA / B: two versions to compare (the one shown is the one heard). COPY / PASTE: between tracks of the same engine. RANDOM: each value moved at random by the amount, in the groups ticked.',
  browse: 'Sounds of the FM-1', browseHelp: 'Click: that sound on the track (the PULSE track takes kits only). Your sounds come after the factory ones.', search: 'search…', allKinds: 'every kind',
  factory: 'Factory', yours: 'Yours', reload: '↻', copy: 'COPY', paste: 'PASTE', random: 'RANDOM', amount: 'amount', A: 'A', B: 'B',
  keep: 'Keep among your sounds', keepHelp: 'The sound as it is now (its 48 values, its sends) into one of your 32 places, with a name and a kind. On the FM-1 it is then in SOUNDS (turn PRESETS), category YOURS. The other places stay as they are.',
  place: 'place ', name: 'name', kind: 'kind', keepBtn: 'Keep it', keepSure: 'Place {p} holds "{n}": replace it?', kept: 'Kept in your sounds: ', otherEng: 'Not the same engine: choose a sound of that engine first.', drumNo: 'The PULSE track\'s sound is its kit: see Drum kit.',
  g: ['Engine', 'Envelope', 'LFO', 'Voice', 'Insert', 'Trance gate', 'More'], hear: 'Hear', tgTip: 'The 16 gate patterns (PAT): click one to play it. A lit cell lets the sound through on that step (RATE: how long a step is).'
}, {
  snd: 'Son', sndHelp: 'Chaque valeur s\'entend tout de suite sur la FM-1 (glisse un knob ; Maj : plus fin ; double-clic : la valeur lue).\nA / B : deux versions à comparer (celle affichée est celle entendue). COPY / PASTE : entre pistes du même moteur. RANDOM : chaque valeur bougée au hasard de la quantité, dans les groupes cochés.',
  browse: 'Sons de la FM-1', browseHelp: 'Clic : ce son sur la piste (la piste PULSE ne prend que des kits). Tes sons viennent après ceux d\'usine.', search: 'chercher…', allKinds: 'toutes les catégories',
  factory: 'Usine', yours: 'Les tiens', reload: '↻', copy: 'COPY', paste: 'PASTE', random: 'RANDOM', amount: 'quantité', A: 'A', B: 'B',
  keep: 'Garder parmi tes sons', keepHelp: 'Le son tel qu\'il est (ses 48 valeurs, ses envois) dans une de tes 32 places, avec un nom et une catégorie. Sur la FM-1 il est ensuite dans SOUNDS (tourne PRESETS), catégorie YOURS. Les autres places ne changent pas.',
  place: 'place ', name: 'nom', kind: 'catégorie', keepBtn: 'Garder', keepSure: 'La place {p} contient « {n} » : la remplacer ?', kept: 'Gardé dans tes sons : ', otherEng: 'Pas le même moteur : choisis d\'abord un son de ce moteur.', drumNo: 'Le son de la piste PULSE est son kit : voir Kit batterie.',
  g: ['Moteur', 'Enveloppe', 'LFO', 'Voix', 'Insert', 'Trance gate', 'Plus'], hear: 'Écouter', tgTip: 'Les 16 motifs du gate (PAT) : clique-en un pour le jouer. Une case allumée laisse passer le son sur ce pas (RATE : la durée d\'un pas).'
});
const GROUPS = [[0, 8], [8, 16], [16, 27], [27, 36], [36, 41], [41, 45], [45, 48]];   /* (LoVE) 45..47: the 303's SUB TRACK MUFFLE */
const desc = {};
async function getDesc(e) {
  if (!desc[e]) { const b = await ask(ED.DESC, [e]); const ps = []; for (let k = 0; k < 48; k++) { const o = 13 + 12 * k; ps.push({ min: i16(b, o), max: i16(b, o + 2), name: str(b, o + 4, 8) }); } desc[e] = { name: str(b, 1, 12), p: ps }; }
  return desc[e];
}
const SND = { t: 0, s: null, ab: [null, null], abOn: 0, clip: null, rnd: 30, rg: [1, 1, 1, 0, 0, 0], knobs: [], loadedPreset: -2, filter: '', kind: -1 };
async function getSound(t = SND.t) {
  const b = await ask(ED.SOUND, [t]);
  const s = { t: b[0], e: b[1], preset: i16(b, 2), name: str(b, 4, 16), v: [] };
  for (let k = 0; k < 48; k++) s.v.push(i16(b, 20 + 2 * k));
  if (b.length >= 136) s.own = HALO_K.map((_, i) => ({ x: b[116 + 5 * i], v: u32(b, 117 + 5 * i) / 100 }));
  s.d = await getDesc(s.e); s.v0 = s.v.slice(); return s;
}
async function soundLoad() {
  if (!info) return;
  try { SND.s = await getSound(SND.t); SND.loadedPreset = LV ? LV.t[SND.t].preset : -2; SND.ab = [SND.s.v.slice(), null]; SND.abOn = 0; drawSoundParams(); } catch (e) { fail(e); }
}
/* (LoVE) HALO's ATK DEC SUS REL lie over the sound's own: shown from there in ms and %, as on the FM-1 (engine/fm6.c
 * fm6_adsr_at), a place of 1..127 each; at the sound's own place the value kept is 0 (REL: 60) */
const HALO_OFF = 32, HALO_K = [45, 46, 47, 11], HALO_END = [[2, 5000], [10, 10000], [0, 100], [10, 10000]];
const haloI = (s, k) => s.own ? HALO_K.indexOf(k) : -1;
function shownV(s, k) { const i = haloI(s, k), v = s.v[k]; return i >= 0 && (!v || (i === 3 && v === 60)) ? s.own[i].x : v; }
function keptV(s, k, x) { const i = haloI(s, k); if (i < 0) return x; x = Math.max(1, x); return x === s.own[i].x ? (i === 3 ? 60 : 0) : i === 3 && x === 60 ? 61 : x; }
function haloTxt(o, i, x) {
  const up = x > o.x, a = x === o.x ? 0 : up ? (x - o.x) / (127 - o.x) : (o.x - x) / (o.x - 1), end = HALO_END[i][up ? 1 : 0];
  if (i === 2) return Math.round(o.v + (end - o.v) * a);
  const ms = o.v * Math.pow((up ? Math.max(end, o.v) : Math.min(end, o.v)) / o.v, a);
  return ms < 999.5 ? Math.round(ms) + ' ms' : (Math.round(ms / 100) / 10).toFixed(1) + ' s';
}
const groupKeys = (s, gi) => { const [a, z] = GROUPS[gi], ks = gi === 1 && s.own ? [...HALO_K, HALO_OFF] : []; for (let k = a; k < z; k++) if (haloI(s, k) < 0 && !(s.own && k === HALO_OFF)) ks.push(k); return ks; };
/* another PTCH, another BRIGHT..: the sound's own ADSR is read again, the four knobs with it */
const ownAgain = s => soon('own', async () => { try { const o = (await getSound(SND.t)).own; if (SND.s !== s || !o) return; s.own = o; HALO_K.forEach((k, i) => { const kn = SND.knobs[k]; if (kn) { kn.set(shownV(s, k)); kn.mark(o[i].x); } }); } catch (e) {} }, 300);
const setParam = (k, v) => { const t = SND.t; soon('p' + t + '.' + k, () => ask(ED.SET, [t, k, ...w16(v)]).catch(fail)); };
async function sendAll(v) { const s = SND.s; for (let k = 0; k < 48; k++) if (s.v[k] !== v[k]) { s.v[k] = v[k]; await ask(ED.SET, [SND.t, k, ...w16(v[k])]); } drawSoundParams(); }
function drawSound() {
  const P = $('tab_sound'); P.innerHTML = '';
  const tr = el('div', 'row'); tr.style.marginBottom = '10px';
  for (const t of SHOWN) { const b = button(trkName(t), () => { SND.t = t; act(9, t); drawSound(); soundLoad(); }, t === SND.t ? 'on' : ''); b.style.borderColor = TCOL[t]; if (t === SND.t) { b.style.background = TCOL[t]; b.style.color = '#0A0A0C'; } tr.appendChild(b); }
  P.appendChild(tr);
  const cards = el('div', 'cards'); cards.style.gridTemplateColumns = 'minmax(0,2fr) minmax(280px,1fr)'; P.appendChild(cards);
  const left = el('div'), right = el('div'); left.style.cssText = right.style.cssText = 'display:flex;flex-direction:column;gap:12px;min-width:0'; cards.append(left, right);
  /* the values */
  const c = card(left, L('snd'), '', L('sndHelp')); SND.head = el('h2'); c.insertBefore(SND.head, c.children[1]);
  const tools = el('div', 'tools');
  const bA = button('A', () => abSwitch(0), 'sm'), bB = button('B', () => abSwitch(1), 'sm'); SND.abBtns = [bA, bB];
  const rs = el('input'); rs.type = 'range'; rs.min = 5; rs.max = 100; rs.value = SND.rnd; rs.style.width = '90px'; rs.oninput = () => SND.rnd = +rs.value;
  tools.append(button(L('reload'), soundLoad, 'sm'), bA, bB, button(L('copy'), () => { if (SND.s) { SND.clip = { e: SND.s.e, v: SND.s.v.slice() }; log(L('copy') + ' ✓'); } }, 'sm'),
    button(L('paste'), () => { if (!SND.s || !SND.clip) return; if (SND.clip.e !== SND.s.e) { log(L('otherEng'), 'bad'); return; } sendAll(SND.clip.v).catch(fail); }, 'sm'),
    button(L('random'), randomize, 'sm'), el('span', 'dim', L('amount')), rs);
  L('g').forEach((n, i) => { const lb = el('label', 'dim'); lb.style.fontSize = '12px'; const cb = el('input'); cb.type = 'checkbox'; cb.checked = !!SND.rg[i]; cb.onchange = () => SND.rg[i] = cb.checked ? 1 : 0; lb.append(cb, n); tools.appendChild(lb); });
  c.appendChild(tools);
  SND.box = el('div'); SND.box.style.cssText = 'display:grid;gap:8px'; c.appendChild(SND.box);
  const kn = k => SND.t !== DRUM_T ? KEYS[k].note : KEYS[k].white ? KEYS[k].wi : KEYS[k - 1].wi;   /* (PULSE: a sound a white key, a black one its neighbour below, as the FM-1's keys) */
  const kc = card(left, L('hear'), ''); kc.appendChild(mkKeys(k => noteOut(SND.t, kn(k), 100, 1), k => noteOut(SND.t, kn(k), 0, 0)));
  /* the browser */
  const bc = card(right, L('browse'), '', L('browseHelp'));
  const br = el('div', 'row'); const q = el('input', 'txt'); q.placeholder = L('search'); q.value = SND.filter; q.style.flex = '1'; q.oninput = () => { SND.filter = q.value; drawBrowser(); };
  const ks = select([[-1, L('allKinds')], ...NAMES.kinds.map(k => [k.i, k.name])], SND.kind, v => { SND.kind = +v; drawBrowser(); });
  br.append(q, ks); SND.list = el('div', 'list'); SND.list.style.marginTop = '8px'; bc.append(br, SND.list);
  /* keep among yours */
  const uc = card(right, L('keep'), '', L('keepHelp'));
  const pl = select(NAMES.user.map(u => [u.i, L('place') + (u.i + 1) + (u.used ? ' · ' + u.name : '')]), (NAMES.user.find(u => !u.used) || { i: 0 }).i);   /* (the first place free) */
  const nm = el('input', 'txt'); nm.maxLength = 12; nm.placeholder = L('name'); nm.style.width = '130px';
  const kd = select(NAMES.kinds.filter(k => k.name !== 'KIT').map(k => [k.i, k.name]), 8);
  const ur = el('div', 'row'); ur.append(pl, nm, kd, button(L('keepBtn'), () => keepSound(+pl.value, nm.value, +kd.value), 'pri')); uc.appendChild(ur);
  SND.keepName = nm;
  drawBrowser(); drawSoundParams();
}
function drawSoundParams() {
  const s = SND.s; if (!SND.box) return; SND.box.innerHTML = ''; SND.knobs = [];
  if (!s) return;
  SND.head.textContent = trkName(SND.t) + ' · ' + s.name + (s.preset < -1 ? ' *' : '') + ' · ' + s.d.name; SND.head.style.color = TCOL[SND.t];
  if (SND.keepName && (!SND.keepName.value || SND.keepName.value === SND.autoName)) SND.keepName.value = SND.autoName = s.name.slice(0, 12);   /* (the sound's own, until one is typed) */
  SND.abBtns.forEach((b, i) => b.classList.toggle('on', SND.abOn === i));
  const acid = s.d.name === 'ACID', pwName = () => s.v[5] === 1 ? 'DETUNE' : 'PW';   /* (LoVE) WAVE REESE: PW is its two saws' detune, as the screen */
  SND.tg = null;
  GROUPS.forEach((_, gi) => {
    const g = el('div', 'pgroup'), ks = el('div', 'knobs'); g.append(el('h4', '', L('g')[gi]), ks); let any = false;
    for (const k of groupKeys(s, gi)) {
      const d = s.d.p[k], hi = haloI(s, k); if (!d.name || d.max <= d.min) continue; any = true;
      const ch = spList(s.d.name, k);                  /* (LoVE) a choice by its name, as the screen: WAVE SAW REESE 808 SQR, FILTER PURE.. */
      const kn = knob({ label: acid && k === 10 ? pwName() : d.name, min: hi < 0 ? d.min : 1, max: d.max, value: shownV(s, k), def: shownV({ v: s.v0, own: s.own }, k), mark: hi < 0 ? undefined : s.own[hi].x,
        bip: d.min < 0, color: TCOL[SND.t], id: 'snd.' + d.name, fmt: hi >= 0 ? (x => haloTxt(s.own[hi], hi, x)) : ch ? (x => ch[Math.round(x)] || x) : s.d.name === 'SAMPLE' && d.name === 'BITS' ? (x => 16 - Math.floor(Math.round(x) / 10)) : undefined,   /* (LoVE: the bits left, as the screen) */
        onChange: x => { const v = keptV(s, k, x); s.v[k] = v; if (SND.ab[SND.abOn]) SND.ab[SND.abOn][k] = v; setParam(k, v); if (s.own && k < 8) ownAgain(s);
          if (hi >= 0 && s.v[HALO_OFF]) { s.v[HALO_OFF] = 0; if (SND.ab[SND.abOn]) SND.ab[SND.abOn][HALO_OFF] = 0; setParam(HALO_OFF, 0); if (SND.knobs[HALO_OFF]) SND.knobs[HALO_OFF].set(0); }   /* (as on the FM-1: its ADSR turned is on again) */
          if (acid && k === 5 && SND.knobs[10]) SND.knobs[10].querySelector('.l').textContent = pwName();
          if (k >= 41 && k <= 43 && SND.tg) SND.tg(); } });
      if (ch) kn.title = ch.join(' · ');
      SND.knobs[k] = kn; ks.appendChild(kn);
    }
    if (any && gi === 5) ks.appendChild(gatePicture(s));
    if (any) SND.box.appendChild(g);
  });
}
/* (LoVE) the TRANCE GATE shown: its 16 patterns, the one played lit in the track's colour (dim while MODE is OFF), a click chooses it */
function gatePicture(s) {
  const cw = 8, rh = 5, W = 16 * cw, H = 16 * rh, cv = el('canvas'); cv.width = W * 2; cv.height = H * 2;
  cv.style.cssText = `width:${W}px;height:${H}px;cursor:pointer;align-self:center;margin-left:6px`; cv.title = L('tgTip');
  const g = cv.getContext('2d'), col = getComputedStyle(document.documentElement).getPropertyValue(['--t1', '--t2', '--t3', '--t4'][SND.t]).trim() || '#FFA24A';
  const draw = () => {
    g.setTransform(2, 0, 0, 2, 0, 0); g.clearRect(0, 0, W, H);
    const cur = s.v[42] - 1, on = s.v[41] > 0;
    for (let p = 0; p < 16; p++) for (let i = 0; i < 16; i++) {
      const bit = SL_PAT[p] >> i & 1, me = p === cur;
      g.globalAlpha = me ? (on ? 1 : 0.6) : bit ? 0.2 : 0.06; g.fillStyle = bit ? col : '#34343C';
      g.fillRect(i * cw + 0.5, p * rh + 0.5, cw - 1, rh - 1);
    }
    g.globalAlpha = 1;
  };
  cv.onclick = ev => { const r = cv.getBoundingClientRect(), p = clamp(Math.floor((ev.clientY - r.top) / rh), 0, 15) + 1; if (p === s.v[42]) return;
    s.v[42] = p; if (SND.ab[SND.abOn]) SND.ab[SND.abOn][42] = p; setParam(42, p); if (SND.knobs[42]) SND.knobs[42].set(p); draw(); };
  SND.tg = draw; draw(); return cv;
}
function abSwitch(i) {
  if (!SND.s || i === SND.abOn) return;
  SND.ab[SND.abOn] = SND.s.v.slice(); if (!SND.ab[i]) SND.ab[i] = SND.s.v.slice();
  SND.abOn = i; sendAll(SND.ab[i]).catch(fail);
}
function randomize() {
  const s = SND.s; if (!s) return; const v = s.v.slice();
  GROUPS.forEach((_, gi) => { if (!SND.rg[gi]) return; for (const k of groupKeys(s, gi)) { const d = s.d.p[k]; if (!d.name || d.max <= d.min || (s.own && k === HALO_OFF)) continue; v[k] = keptV(s, k, clamp(Math.round(shownV(s, k) + (Math.random() - 0.5) * 2 * (d.max - d.min) * SND.rnd / 100), d.min, d.max)); } });
  sendAll(v).catch(fail);
}
function drawBrowser() {
  const L1 = SND.list; if (!L1) return; L1.innerHTML = ''; const f = SND.filter.trim().toUpperCase(), drum = SND.t === DRUM_T;
  const cur = LV ? LV.t[SND.t].preset & 0x7FFF : -1;
  const kindName = k => (NAMES.kinds[k] || {}).name || '';
  let last = -1;
  const ps = NAMES.presets.filter(p => !p.hidden && trkOfEng(p.eng) === SND.t && (SND.kind < 0 || p.kind === SND.kind) && (!f || p.name.includes(f) || kindName(p.kind).includes(f) || (ENGINES[p.eng] || '').includes(f)))
    .sort((a, b) => a.kind - b.kind || a.i - b.i);
  for (const p of ps) {
    if (p.kind !== last) { last = p.kind; L1.appendChild(el('div', 'hd', kindName(p.kind))); }
    const d = el('div', cur === p.i ? 'on' : ''); d.append(el('span', '', p.name), el('span', 'cat', ENGINES[p.eng] || ''));
    d.onclick = () => choose(p.i); L1.appendChild(d);
  }
  if (!SND.t && SND.kind < 0) {                        /* DUST: your samples, kits and breaks on the FM-1, as its SOUNDS lists them */
    const sl = POOL.slots.map((s, k) => k).filter(k => POOL.slots[k].nz && (!f || slotLabel(k).includes(f)));
    if (sl.length) L1.appendChild(el('div', 'hd', L('tab_samples')));
    for (const k of sl) { const d = el('div', cur === 2250 + k ? 'on' : ''); d.append(el('span', '', slotLabel(k)), el('span', 'cat', 'U' + (k + 1))); d.onclick = () => slotOnDust(k).then(soundLoad).then(drawBrowser).catch(fail); L1.appendChild(d); }
  }
  if (!drum) {
    const us = NAMES.user.filter(u => u.used && (u.eng === undefined || trkOfEng(u.eng) === SND.t) && (!f || u.name.includes(f)) && SND.kind < 0);
    if (us.length) L1.appendChild(el('div', 'hd', L('yours')));
    for (const u of us) { const d = el('div', cur === 1000 + u.i ? 'on' : ''); d.append(el('span', '', u.name), el('span', 'cat', 'USER ' + (u.i + 1))); d.onclick = () => choose(1000 + u.i); L1.appendChild(d); }
  }
}
async function choose(k) { try { await live(10, SND.t, k & 255, k >> 8); await soundLoad(); drawBrowser(); } catch (e) { fail(e); } }
/* the sound into one of your places: your sounds' file read, that place rewritten, the file written back */
async function keepSound(place, name, kind) {
  const s = SND.s; if (!s) return;
  if (SND.t === DRUM_T) { log(L('drumNo'), 'bad'); return; }
  const was = NAMES.user[place]; if (was && was.used && !confirm(L('keepSure').replace('{p}', place + 1).replace('{n}', was.name))) return;
  try {
    const f = await usFile(); if (f[0] !== 0x53 || f[1] !== 0x33 || f[2] !== 0x55 || f[3] !== 0x53) throw new Error(L('err')[5]);
    const r = new Uint8Array(80), tk = LV ? LV.t[SND.t] : { cho: 0, dly: 0, rev: 0 };
    r[0] = 0xA5; r[1] = s.e; r[2] = kind; r[3] = 0;
    const nm = (name || s.name || 'MINE').toUpperCase().slice(0, 12); for (let i = 0; i < nm.length; i++) r[4 + i] = nm.charCodeAt(i) & 127;
    r[16] = clamp(s.v[35] | 0, 0, 127); r[17] = tk.cho; r[18] = tk.dly; r[19] = tk.rev;
    r[24] = 1000 & 255; r[25] = 1000 >> 8; r[26] = 0; r[27] = 1;
    for (let k = 0; k < 48; k++) { const d = s.d.p[k]; r[28 + k] = d.max > d.min ? Math.round((s.v[k] - d.min) / (d.max - d.min) * 255) : 0; }
    f.set(r, 8 + place * 80);
    await fileWrite(1, 0, f);
    log(L('kept') + (place + 1) + ' · ' + nm, 'ok');
    await retryBusy(() => readNames()); drawSound(); soundLoad();
  } catch (e) { fail(e); }
}
liveHooks.push(st => {                                  /* the sound changed on the FM-1: read again */
  if (!$('tab_sound').classList.contains('on') || !SND.s) return;
  if (st.t[SND.t].preset !== SND.loadedPreset && (st.t[SND.t].preset & 0x7FFF) !== (SND.loadedPreset & 0x7FFF)) { SND.loadedPreset = st.t[SND.t].preset; soon('sndre', soundLoad, 300); }
});
