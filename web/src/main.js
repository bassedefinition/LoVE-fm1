/* main: the tabs, the connection, the state polled, the top bar, the language, the views, the lock. */
const TABS = [['live', '◉', drawLive], ['sound', '♫', drawSound], ['seq', '▦', drawSeq], ['gen', '✦', drawGen], ['mixer', '☰', drawMixer], ['song', '≡', drawSong], ['library', '★', drawLibrary],
  ['samples', '∿', drawSamples], ['mkkit', '▣', drawMkKit], ['kits', '◎', drawKits], ['fm6', '⌁', drawFm6], ['projects', '▤', drawProjects], ['settings', '⚙', drawSettings]];
const NEEDS2 = ['live', 'seq', 'gen', 'mixer', 'song', 'library', 'kits', 'settings'];
let tab = 'live';
try { tab = localStorage.getItem('love.tab') || 'live'; } catch (e) {}
function showTab(t) {
  tab = t; try { localStorage.setItem('love.tab', t); } catch (e) {}
  for (const [k] of TABS) { $('tab_' + k).classList.toggle('on', k === t); }
  for (const b of $('tabs').children) b.classList.toggle('on', b.dataset.t === t);
  draw(t);
}
function draw(t) {
  const T2 = TABS.find(x => x[0] === t); if (!T2) return;
  if (info && !P2() && NEEDS2.includes(t)) { const P = $('tab_' + t); P.innerHTML = ''; card(P, L('tab_' + t), L('oldfw')); return; }
  T2[2]();
  if (!info) return;
  if (t === 'sound') soundLoad(); else if (t === 'seq') rollLoad(); else if (t === 'song') songRead(); else if (t === 'library' && !LIB.f) libRead();
}
function drawTabs() {
  const n = $('tabs'); n.innerHTML = '';
  for (const [k, ic] of TABS) { const b = el('button'); b.dataset.t = k; b.append(el('i', '', ic), el('span', '', L('tab_' + k))); b.onclick = () => showTab(k); if (k === tab) b.classList.add('on'); n.appendChild(b); }
}
function words2() {
  document.documentElement.lang = lang;
  for (const e of document.querySelectorAll('[data-t]')) e.textContent = L(e.dataset.t);
  $('b_lang').textContent = lang === 'fr' ? 'EN' : 'FR';
  $('b_view').textContent = document.body.classList.contains('simple') ? L('viewAll') : L('viewSimple');
  $('b_full').textContent = document.body.classList.contains('full') ? L('fullOff') : L('full');
  $('b_unlock').textContent = L('unlock');
  if (out) $('con').textContent = L('connected');
  drawTabs(); draw(tab);
}
/* (LoVE, Loup: "les boutons play stop et les trucs essentiels en haut, comme les DAW") the transport on every page */
const TB = { bpm: 120, taps: [] };
function tbBpm(b) { b = Math.max(30, Math.min(300, Math.round(b * 10) / 10)); TB.bpm = b; $('s_bpm').textContent = b.toFixed(1); const v = Math.round(b * 10); soon('tbpm', () => act(13, v & 255, v >> 8, 255)); }
$('t_play').onclick = () => act(5, 2);
$('t_rec').onclick = () => press(BTN.REC).catch(fail);
$('t_bm').onclick = () => tbBpm(TB.bpm - 1); $('t_bp').onclick = () => tbBpm(TB.bpm + 1);
$('t_bpm').onwheel = e => { e.preventDefault(); tbBpm(TB.bpm + (e.deltaY < 0 ? 1 : -1) * (e.shiftKey ? 0.1 : 1)); };
$('t_bpm').ondblclick = () => tbBpm(120);
$('t_bpm').onpointerdown = e => { const y0 = e.clientY, b0 = TB.bpm; const mv = m => tbBpm(b0 + (y0 - m.clientY) / 2); const up = () => { removeEventListener('pointermove', mv); for (const k of ['pointerup', 'pointercancel']) removeEventListener(k, up); }; addEventListener('pointermove', mv); for (const k of ['pointerup', 'pointercancel']) addEventListener(k, up); };
$('t_tap').onclick = () => { const now = performance.now(); TB.taps = TB.taps.filter(x => now - x < 2500); TB.taps.push(now);
  if (TB.taps.length >= 3) { const d = (TB.taps[TB.taps.length - 1] - TB.taps[0]) / (TB.taps.length - 1); tbBpm(60000 / d); } };
$('t_trk').onclick = () => { if (LV) act(9, (LV.trk + 1) % 4); };
/* the top bar from the state */
let lastMsg = -1, msgT = 0;
liveHooks.push(st => {
  $('t_play').textContent = st.playing ? '■' : '▶'; $('t_play').classList.toggle('on', st.playing);
  $('t_rec').classList.toggle('on', !!(st.rec || st.armed || st.countin));
  if (!document.activeElement || document.activeElement.id !== 't_bpm') TB.bpm = st.bpm;
  { const N = ['DUST', 'HALO', 'ACID', 'PULSE'], C = ['#33A0FF', '#9152FF', '#F05CFF', '#FFA24A']; const b = $('t_trk'); b.textContent = N[st.trk] || '-'; b.style.color = C[st.trk] || ''; }
  $('s_play').textContent = st.rec ? '●' : st.playing ? '▶' : '■'; $('s_play').style.color = st.rec ? 'var(--bad)' : st.playing ? 'var(--ok)' : '';
  $('s_pos').textContent = (st.bar + 1) + '.' + (st.beat + 1); $('s_bpm').textContent = st.bpm.toFixed(1); $('s_cpu').textContent = st.cpu + '% · ' + st.voices + 'v';
  $('s_cpu').style.color = st.peak > 95 ? 'var(--bad)' : st.cpu > 80 ? 'var(--warn)' : '';
  if (info && st.proj !== info.proj) { info.proj = st.proj; $('s_proj').textContent = st.proj + 1; }
  if (st.msgGen !== lastMsg) { const first = lastMsg < 0; lastMsg = st.msgGen; if (!first && st.msgKind) { const m = $('devmsg'); m.textContent = st.msg; m.className = st.msgKind === 2 ? 'badm' : ''; clearTimeout(msgT); msgT = setTimeout(() => m.textContent = '', 2500); } }
});
/* polled: ~6 times a second while the page is seen and nothing is being sent */
let pollRun = 0;                                       /* (one loop: Connect again starts another, the one before ends) */
async function poll(run = ++pollRun) {
  if (run !== pollRun) return;
  if (out && P2() && !liveBusy && !(typeof document !== 'undefined' && document.hidden)) { try { const c = typeof KIT !== 'undefined' && KIT.cellPoll ? KIT.cellPoll() : -1; await (c >= 0 ? cellRead(c) : live(0)); } catch (e) { /* again next time */ } }
  setTimeout(() => poll(run), 160);
}
/* what the page knows of the FM-1, read when it is found and when its cable comes back */
async function hello() {
  if (!P2()) return;
  await readNames(); await homeRead(); await readPool(); await live(0);
  if (HOME.r[32] === 0) log(L('midiInOff'), 'bad');
}
async function connect() {
  try {
    if (!navigator.requestMIDIAccess) { log(L('nomidi'), 'bad'); return; }
    const midi = await navigator.requestMIDIAccess({ sysex: true });
    /* (3.3.7, issue #2) the FM-1's port: "SLOOP 3", or under a name the computer kept from before (macOS: "Felucca");
     * each possible one asked who it is: the one that answers as SLOOP 3 is kept, by its name */
    let want = null;
    const pair = n => [[...midi.outputs.values()].find(p => p.name === n && p.state !== 'disconnected') || null, [...midi.inputs.values()].find(p => p.name === n && p.state !== 'disconnected') || null];
    const find = () => { [out, inp] = want ? pair(want) : [null, null]; };
    const names = [...new Set([...midi.outputs.values()].map(p => p.name))];
    const cand = names.filter(n => /LoVE|SLOOP 3/i.test(n)).concat(names.filter(n => !/LoVE|SLOOP 3/i.test(n) && /SLOOP|Felucca|FM-1|H[üu]gelton/i.test(n) && !/Update|ota-/i.test(n)));   /* (LoVE: "LoVE FM-1"; a computer may keep the old name) */
    for (const n of cand) {
      [out, inp] = pair(n); if (!out || !inp) continue;
      inp.onmidimessage = onMsg;
      try { await refreshInfo(); want = n; break; } catch (e) { inp.onmidimessage = null; out = inp = null; }
    }
    if (!out || !inp) { log(L('noport') + names.join(', '), 'bad'); return; }
    inp.onmidimessage = onMsg;
    for (const p of midi.inputs.values()) if (p !== inp) p.onmidimessage = ctlIn;          /* the other controllers: MIDI learn */
    midi.onstatechange = () => { const was = out && inp; find();
      for (const p of midi.inputs.values()) if (p !== inp && !p.onmidimessage) p.onmidimessage = ctlIn; if (inp) inp.onmidimessage = onMsg;
      if (was && !(out && inp)) { log(L('timeout'), 'bad'); $('con').textContent = L('connect'); $('con').classList.add('pri'); }
      else if (!was && out && inp) refreshInfo().then(hello).then(() => { $('con').textContent = L('connected'); $('con').classList.remove('pri'); log(L('found') + info.ver + L('proto') + info.proto, 'ok'); draw(tab); }).catch(fail); };   /* (the cable back: on again, by itself) */
    log(L('found') + info.ver + L('proto') + info.proto, 'ok');
    if (!P2()) log(L('oldfw'), 'bad');
    $('con').textContent = L('connected'); $('con').classList.remove('pri');
    await hello(); poll();
    draw(tab);
  } catch (err) { fail(err); }
}
if (typeof window !== 'undefined' && typeof document !== 'undefined' && document.body && document.body.classList) {
  try { if (localStorage.getItem('love.view') === 'simple') document.body.classList.add('simple'); const l = localStorage.getItem('love.lang'); if (l) lang = l; } catch (e) {}
  $('con').onclick = connect;
  $('b_lang').onclick = () => { lang = lang === 'fr' ? 'en' : 'fr'; try { localStorage.setItem('love.lang', lang); } catch (e) {} words2(); };
  $('b_view').onclick = () => { document.body.classList.toggle('simple'); try { localStorage.setItem('love.view', document.body.classList.contains('simple') ? 'simple' : 'all'); } catch (e) {} words2(); };
  $('b_full').onclick = () => { const on = !document.body.classList.contains('full'); document.body.classList.toggle('full', on);
    try { if (on && document.documentElement.requestFullscreen) document.documentElement.requestFullscreen(); else if (!on && document.fullscreenElement) document.exitFullscreen(); } catch (e) {} words2(); };
  document.addEventListener('fullscreenchange', () => { if (!document.fullscreenElement && document.body.classList.contains('full')) { document.body.classList.remove('full'); words2(); } });
  let ut = 0; const ub = $('b_unlock');
  ub.addEventListener('pointerdown', () => { ub.classList.add('on'); ut = setTimeout(() => { $('locked').classList.remove('on'); ub.classList.remove('on'); }, 900); });
  for (const e of ['pointerup', 'pointerleave', 'pointercancel']) ub.addEventListener(e, () => { clearTimeout(ut); ub.classList.remove('on'); });
  /* a file dropped anywhere on the page: a project or a backup to the library, a sound to the Samples page while it is
   * open; never the browser leaving the page for it (the places with their own drop have taken theirs before) */
  window.addEventListener('dragover', e => e.preventDefault());
  window.addEventListener('drop', e => { const f = e.dataTransfer ? [...e.dataTransfer.files] : []; if (e.defaultPrevented || !f.length) { e.preventDefault(); return; } e.preventDefault();
    const pj = f.filter(x => /\.(s3p|s3b|zip)$/i.test(x.name)); if (pj.length) { showTab('projects'); pjAddFiles(pj); } else if (tab === 'samples') loadFiles(f); });
  window.addEventListener('resize', () => soon('rs', () => { if (tab === 'seq') drawRoll(); if (tab === 'samples') drawWave(); }, 150));
  words2();
  showTab(TABS.some(x => x[0] === tab) ? tab : 'live');
}
