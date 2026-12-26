/* SPDX-License-Identifier: GPL-3.0-only
 * The web editor (web/editor.html) in Chromium, talking to the PC twin (build/twin serve: LoVE's firmware on a
 * simulated FM-1) through a Web MIDI stand-in: every page opened, its main actions done, the FM-1's state checked
 * after them, no error in the page. Screenshots in OUT.   node tests/editor_e2e.js web/editor.html OUT */
const { chromium } = require('playwright');
const { spawn } = require('child_process');
const path = require('path'), fs = require('fs');
const page_ = path.resolve(process.argv[2] || 'web/editor.html'), OUT = path.resolve(process.argv[3] || 'build/e2e');
fs.mkdirSync(OUT, { recursive: true });
let fails = 0; const check = (c, w) => { console.log((c ? 'ok   ' : 'FAIL ') + w); if (!c) fails++; };
(async () => {
  const tw = spawn('./build/twin', ['serve', OUT + '/twin', '-', '1'], { env: { ...process.env, ASAN_OPTIONS: 'detect_leaks=0:handle_segv=0:allow_user_segv_handler=1' } });
  fs.mkdirSync(OUT + '/twin', { recursive: true });
  let buf = '', ready, readyP = new Promise(r => ready = r), deliver = null, said = [];
  tw.stdout.on('data', d => { buf += d; let i; while ((i = buf.indexOf('\n')) >= 0) { const l = buf.slice(0, i); buf = buf.slice(i + 1);
    if (l === 'READY') ready(); else if (l.startsWith('M ')) { if (deliver) deliver(l.slice(2).split(' ').map(h => parseInt(h, 16))); } else if (/^\[ *[0-9.]+\]/.test(l)) said.push(l.replace(/^\[ *[0-9.]+\] */, '')); } });
  tw.stderr.on('data', d => process.stderr.write(d));
  await readyP;
  const br = await chromium.launch(); const pg = await br.newPage({ viewport: { width: 1400, height: 950 }, deviceScaleFactor: 1 });
  const errors = []; pg.on('pageerror', e => errors.push(String(e))); pg.on('console', m => { if (m.type() === 'error') errors.push(m.text()); });
  await pg.exposeFunction('twinSend', a => tw.stdin.write('M ' + a.map(x => x.toString(16)).join(' ') + '\n'));
  /* the twin's packets, joined into messages for the page */
  let sx = null;
  deliver = bytes => { for (const b of bytes) { if (b === 0xF0) sx = []; if (sx) { sx.push(b); if (b === 0xF7) { const m = sx; sx = null; pg.evaluate(m => window.__twinIn(m), m).catch(() => {}); } } } };
  await pg.addInitScript(() => {
    const inp = { name: 'Felucca', onmidimessage: null }, out = { name: 'Felucca', send: d => window.twinSend(Array.from(d)) };   /* (issue #2: the name a Mac kept from SLOOP 2.8) */
    window.__twinIn = m => { if (inp.onmidimessage) inp.onmidimessage({ data: Uint8Array.from(m) }); };
    navigator.requestMIDIAccess = async () => ({ inputs: new Map([['i', inp]]), outputs: new Map([['o', out]]), onstatechange: null });
    try { localStorage.clear(); } catch (e) {}
  });
  await pg.goto('file://' + page_);
  const shot = n => pg.screenshot({ path: OUT + '/' + n + '.png' });
  const tab = async t => { await pg.click('#tabs button[data-t="' + t + '"]'); await pg.waitForTimeout(700); };
  const LVs = () => pg.evaluate(() => LV && { playing: LV.playing, bpm: LV.bpm, trk: LV.trk, cur: LV.t.map(t => t.cur), level: LV.t.map(t => t.level), mute: LV.t.map(t => t.mute), punch: LV.punch, pads: LV.pads });
  await pg.click('#con'); await pg.waitForTimeout(1500);
  check(await pg.evaluate(() => !!info && info.proto === 2), 'connected, protocol 2');
  check(await pg.evaluate(() => NAMES.presets.length > 20 && NAMES.kits.length === 5 && NAMES.user.length === 32 && NAMES.kinds.length >= 9), 'the lists read (NAMES)');
  /* LIVE */
  await tab('live'); await shot('live-0');
  await pg.click('#tab_live .btn.big.grn'); await pg.waitForTimeout(900);
  let s = await LVs(); check(s && s.playing, 'LIVE: PLAY plays');
  await pg.evaluate(() => act(13, 1333 & 255, 1333 >> 8, 255)); await pg.waitForTimeout(400); s = await LVs(); check(Math.abs(s.bpm - 133.3) < 0.05, 'LIVE: the tempo set (' + s.bpm + ')');
  await (await pg.$('#tab_live .pgrid .pad[data-tp="0.2"]')).click(); await pg.waitForTimeout(300);   /* track 1, pattern 3 queued */
  s = await LVs(); check(s.cur[0] === 2 || (await pg.evaluate(() => LV.t[0].next)) === 2, 'LIVE: a pattern queued');
  await pg.evaluate(() => act(6, 0, 0)); await pg.waitForTimeout(200);
  { await pg.click('#tab_live .scn >> nth=1', { button: 'right' }); await pg.waitForTimeout(200);   /* (LoVE) a scene's name and colour */
    await pg.fill('#clipmenu input', 'drop!x'); await pg.click('#clipmenu .row > div >> nth=3'); await pg.click('#clipmenu .btn'); await pg.waitForTimeout(500);
    await pg.evaluate(async () => { SCN.length = 0; await scnRead(); scnPaint(); }); await pg.waitForTimeout(100);
    const t = await pg.evaluate(() => document.querySelectorAll('#tab_live .scn')[1].textContent), c = await pg.evaluate(() => SCN[1] && SCN[1].col);
    check(t.includes('DROP!X') && c === 3, 'LIVE: a scene named and coloured on the FM-1 (' + t + ', ' + c + ')'); }
  { await pg.evaluate(() => clipSel(2, 0)); await pg.click('#tab_live .pad[data-tp="2.0"]', { button: 'right' }); await pg.waitForTimeout(200);   /* (LoVE) a clip's name */
    await pg.click('#clipmenu .mi >> nth=6'); await pg.waitForTimeout(200); await pg.fill('#clipmenu input', 'bass a'); await pg.click('#clipmenu .btn'); await pg.waitForTimeout(500);
    await pg.evaluate(async () => { CLN.length = 0; await clnRead(); clnPaint(); }); await pg.waitForTimeout(100);
    const t = await pg.evaluate(() => document.querySelector('#tab_live .pad[data-tp="2.0"] .cn').textContent);
    check(t === 'BASS A', 'LIVE: a clip named on the FM-1 (' + t + ')'); }
  { let asked = 0; const no = d => { asked++; d.dismiss(); }; pg.on('dialog', no);     /* (Delete on a clip with notes asks first) */
    const k = await pg.evaluate(async () => { const had = (await patRead(0, 6)).notes.length; if (!had) await patWrite(0, 6, 16, [{ at: 0, len: 48, note: 60, vel: 100, cond: 0, rat: 1 }]); await act(0); clipSel(0, 6); return had; });
    await pg.waitForTimeout(700); await pg.keyboard.press('Delete'); await pg.waitForTimeout(500); pg.off('dialog', no);
    const n = await pg.evaluate(async had => { const n = (await patRead(0, 6)).notes.length; if (!had) await patWrite(0, 6, 16, []); return n; }, k);
    check(asked === 1 && n > 0, 'LIVE: Delete on a clip with notes asks first (' + asked + ', ' + n + ' notes)'); }
  { const r = await pg.evaluate(async () => {        /* (LoVE) the clips: copy, paste, duplicate, delete */
      await patWrite(0, 6, 16, [{ at: 0, len: 96, note: 60, vel: 100, cond: 0, rat: 1 }, { at: 384, len: 96, note: 64, vel: 90, cond: 0, rat: 1 }]);
      clipSel(0, 6); await clipCopy(); clipSel(0, 5); await clipPaste();
      const a = (await patRead(0, 5)).notes.length; await clipDel(); const b = (await patRead(0, 5)).notes.length;
      clipSel(0, 6); await clipDel();
      const k = NAMES.presets.find(p => !p.hidden && trkOfEng(p.eng) === 0 && p.i !== LV.t[0].preset);
      await act(18, 0 << 4 | 6, k.i & 255, k.i >> 8); await clipSounds(); const c6 = CS[0][6].k;
      await act(17, 0 << 4 | 6, 0 << 4 | 5); await clipSounds(); return [a, b, c6 === k.i ? 1 : 0, CS[0][5].k === k.i ? 1 : 0]; });
    check(r[0] === 2 && r[1] === 0, 'LIVE: a clip copied, pasted, deleted (' + r + ')'); check(r[2] === 1 && r[3] === 1, 'LIVE: a clip\'s sound set, copied to another (' + r + ')'); }
  const fx = await pg.$$('#tab_live .fxpads .pad'); await fx[4].scrollIntoViewIfNeeded(); const b = await fx[4].boundingBox(); await pg.mouse.move(b.x + 10, b.y + 10); await pg.mouse.down(); await pg.waitForTimeout(400);
  s = await LVs(); check(s.punch !== 255, 'LIVE: a punch-in held (STUT)'); await pg.mouse.up(); await pg.waitForTimeout(400); s = await LVs(); check(s.punch === 255, 'LIVE: the punch-in let go');
  /* a strip's fader dragged */
  const fd = await pg.$('#tab_live .strip .fader'); await fd.scrollIntoViewIfNeeded(); const fb = await fd.boundingBox(); await pg.mouse.move(fb.x + 17, fb.y + 40); await pg.mouse.down(); await pg.mouse.move(fb.x + 17, fb.y + 120, { steps: 6 }); await pg.mouse.up(); await pg.waitForTimeout(500);
  s = await LVs(); check(s.level[0] < 70, 'LIVE: track 1\'s fader down (' + s.level[0] + ')');
  await pg.click('#tab_live .strip .btn.red'); await pg.waitForTimeout(400); s = await LVs(); check(s.mute[0] === 1, 'LIVE: M mutes'); await pg.click('#tab_live .strip .btn.red'); await pg.waitForTimeout(400);
  /* scenes: stored, changed, recalled */
  await pg.click('#tab_live .scene >> nth=0', { modifiers: ['Shift'] }); await pg.evaluate(() => act(4, 1, 0, 20)); await pg.waitForTimeout(300);
  await pg.click('#tab_live .scene >> nth=0'); await pg.waitForTimeout(800); s = await LVs(); check(s.level[1] !== 20, 'LIVE: a scene recalled (' + s.level[1] + ')');
  /* keys: the computer's keyboard on the FM-1's keys, the track chosen */
  await pg.evaluate(() => act(9, 0)); await pg.keyboard.down('KeyQ'); await pg.waitForTimeout(200); await pg.keyboard.up('KeyQ'); await pg.waitForTimeout(200);
  await pg.keyboard.press('ArrowRight'); await pg.waitForTimeout(400); s = await LVs(); check(s.trk === 1, 'LIVE: → chooses the next track (' + s.trk + ')');
  await pg.evaluate(() => { learnMode = true; learnSel = 'master.djf'; ctlIn({ data: [0xB0, 21, 127] }); learnMode = false; learnSel = null; ctlIn({ data: [0xB0, 21, 0] }); }); await pg.waitForTimeout(600);
  check(await pg.evaluate(() => LV.mfilt === 0 && learnMap['cc0:21'] === 'master.djf'), 'LIVE: MIDI learn (a CC on the DJ filter)');
  await pg.evaluate(() => ctlIn({ data: [0xB0, 21, 64] })); await pg.waitForTimeout(300);
  await shot('live-1');
  /* SOUND */
  await tab('sound'); await pg.waitForTimeout(800); await shot('sound');
  check(await pg.evaluate(() => SND.s && SND.knobs.filter(Boolean).length > 10), 'SOUND: the values as knobs');
  const before = await pg.evaluate(() => SND.s.v.slice());
  await pg.evaluate(() => randomize()); await pg.waitForTimeout(1200);
  const after = await pg.evaluate(async () => (await getSound(SND.t)).v);
  check(after.some((v, i) => v !== before[i]), 'SOUND: RANDOM heard on the FM-1');
  await pg.evaluate(() => { SND.t = 1; drawSound(); return soundLoad(); }); await pg.waitForTimeout(500);
  const nItems = await pg.$$eval('#tab_sound .list div:not(.hd) .cat', d => d.map(e => e.textContent)); check(nItems.length > 5 && nItems.every(c => c === 'FM6'), 'SOUND: the browser lists the sounds HALO plays, none of the others\' (' + nItems.length + ')');
  await pg.click('#tab_sound .list div:not(.hd) >> nth=3'); await pg.waitForTimeout(900);
  /* (LoVE) HALO's ATK DEC SUS REL: under Envelope, in ms and % from the sound's own places; back on them, the sound's own again */
  { const r = await pg.evaluate(async () => {
      const wait = ms => new Promise(f => setTimeout(f, ms)), K = [45, 46, 47, 11], s = SND.s, g = [...document.querySelectorAll('#tab_sound .pgroup')][1];
      const names = [...g.querySelectorAll('.l')].slice(0, 4).map(e => e.textContent).join(' '), txt = () => K.map(k => SND.knobs[k].querySelector('.v').textContent);
      const turn = (k, up) => SND.knobs[k].dispatchEvent(new WheelEvent('wheel', { deltaY: up ? -1 : 1 })), own = txt(), out = [];
      for (let i = 0; i < 4; i++) { const k = K[i], up = s.own[i].x < 100; turn(k, up); await wait(150); const far = (await getSound(1)).v[k], t = txt()[i]; turn(k, !up); await wait(150); out.push([far === SND.s.own[i].x + (up ? 2 : -2), t !== own[i], (await getSound(1)).v[k] === (i === 3 ? 60 : 0), txt()[i] === own[i]]); }
      return { names, own, out, marks: K.every(k => SND.knobs[k].querySelectorAll('line').length === 2) }; });
    check(r.names === 'ATK DEC SUS REL' && r.marks && r.own.every((t, i) => i === 2 ? /^\d+$/.test(t) : /^\d+ ms$|^\d+\.\d s$/.test(t)), 'SOUND: HALO\'s ADSR from the sound\'s own (' + r.own + ')');
    check(r.out.every(o => o.every(Boolean)), 'SOUND: HALO\'s ADSR turned, then back to the sound\'s own (' + JSON.stringify(r.out) + ')'); await shot('sound-halo'); }
  { const r = await pg.evaluate(async () => {   /* its switch: ON OFF, kept values, a value turned puts it back on */
      const wait = ms => new Promise(f => setTimeout(f, ms)), turn = (k, up) => SND.knobs[k].dispatchEvent(new WheelEvent('wheel', { deltaY: up ? -1 : 1 })), v = () => SND.knobs[32].querySelector('.v').textContent, out = [v()];
      turn(32, true); await wait(150); out.push(v(), (await getSound(1)).v[32]); turn(47, SND.s.own[2].x < 100); await wait(200); out.push(v(), (await getSound(1)).v[32]); return out.join(' '); });
    check(r === 'ON OFF 1 ON 0', 'SOUND: HALO\'s ADSR switched off, on again by a value turned (' + r + ')'); }
  /* (LoVE) ACID: WAVE by its names, PW named DETUNE on REESE; the TRANCE GATE's patterns, one chosen by a click */
  await pg.evaluate(() => { SND.t = 2; drawSound(); return soundLoad(); }); await pg.waitForTimeout(900);
  const aw = await pg.evaluate(() => { const k = SND.knobs[5]; return SND.s.d.name === 'ACID' && k ? k.querySelector('.l').textContent + '=' + k.querySelector('.v').textContent : ''; });
  check(/^WAVE=(SAW|REESE|808|SQR)$/.test(aw), 'SOUND: ACID WAVE by its name (' + aw + ')');
  await pg.evaluate(() => { SND.s.v[5] = 1; setParam(5, 1); drawSoundParams(); }); await pg.waitForTimeout(500);
  check(await pg.evaluate(() => SND.knobs[10].querySelector('.l').textContent === 'DETUNE'), 'SOUND: REESE: PW shown as DETUNE');
  const gc = await pg.$('#tab_sound canvas'); await gc.scrollIntoViewIfNeeded(); const gb = await gc.boundingBox(); await pg.mouse.click(gb.x + 20, gb.y + 5 * 6 + 2); await pg.waitForTimeout(700);
  check((await pg.evaluate(async () => (await getSound(2)).v[42])) === 7, 'SOUND: TRANCE GATE pattern 7 chosen on its picture');
  await shot('sound-acid'); await pg.evaluate(() => { document.scrollingElement.scrollTop = 0; for (const e of document.querySelectorAll('*')) if (e.scrollTop) e.scrollTop = 0; });
  /* keep among yours, then the lists know it */
  await pg.evaluate(() => keepSound(5, 'E2E SOUND', 3)); await pg.waitForTimeout(3500);
  check(await pg.evaluate(() => NAMES.user[5] && NAMES.user[5].used && NAMES.user[5].name === 'E2E SOUND'), 'SOUND: kept among your sounds (place 6)');
  /* SEQUENCER */
  await pg.evaluate(() => act(9, 0)); await tab('seq'); await pg.waitForTimeout(800);
  check(await pg.evaluate(() => !!R.P), 'SEQ: the pattern read');
  await pg.evaluate(async () => { R.pt = 5; await rollLoad(); });
  const cv = await pg.$('#tab_seq canvas.roll'); const cb = await cv.boundingBox();
  await pg.click('#tab_seq .seg .btn >> nth=1'); check(await pg.evaluate(() => R.mode === 'draw'), 'SEQ: the DRAW mode by its button');
  await pg.mouse.click(cb.x + 58 + 30, cb.y + 100); await pg.waitForTimeout(200); await pg.mouse.click(cb.x + 58 + 200, cb.y + 60); await pg.waitForTimeout(800);
  let P = await pg.evaluate(async () => (await patRead(R.t, 5)).notes.length); check(P === 2, 'SEQ: two notes drawn, on the FM-1 (' + P + ')');
  await pg.evaluate(() => { R.sel = new Set([R.P.notes[0]]); drawInspector(); });
  /* (3.4.2, issue #31: the condition and ratchet lists closed at once) while it plays the roll is drawn again at each
   * news from the FM-1: the inspector's lists stay the same elements (an open one stays open) */
  { const same = await pg.evaluate(async () => { const s0 = R.insp.querySelector('select'); await live(5, 2); await new Promise(r => setTimeout(r, 1500));
      const s1 = R.insp.querySelector('select'), playing = LV && LV.playing; await live(5, 2); return !!s0 && s0 === s1 && s0.isConnected; });
    check(same, 'SEQ: the inspector\'s lists stay while it plays (#31)'); }
  await pg.evaluate(() => { const n = R.P.notes[0]; snapshot(); n.cond = 0x45; n.rat = 3 | SEQ_ACCENT; R.P.locks = [{ step: 1, param: 48, value: 99 }]; rollSend(true); }); await pg.waitForTimeout(900);
  P = await pg.evaluate(async () => await patRead(R.t, 5)); check(P.notes.some(n => n.cond === 0x45 && n.rat === (3 | 0x20)) && P.locks.length === 1 && P.locks[0].value === 99, 'SEQ: condition, ratchet, accent and a lock on the FM-1');
  await pg.evaluate(() => { R.lockP = 50; rollLoad(); }); await pg.waitForTimeout(700);
  check(await pg.evaluate(() => R.lockP === 48 && [...document.querySelectorAll('#tab_seq select option')].some(o => o.textContent === '● LEVEL · 1')), 'SEQ: the locked value shown and marked in the list (MOTION REC)');
  /* (LoVE, Loup: "the box to choose a note's probability was broken") the inspector's own lists, as a hand uses them,
   * while it plays: 30 %, then x2, on the FM-1; the list shows what was chosen */
  { await pg.evaluate(async () => { await live(5, 2); R.sel = new Set([R.P.notes[0]]); R.inspKey = null; drawInspector(); });
    const sels = await pg.$$('#tab_seq select.sel'); let cs = null, rs = null;
    for (const h of sels) { const o = await h.evaluate(e => [...e.options].map(x => x.textContent).join('|')); if (/30%/.test(o)) cs = h; if (/\u00d72/.test(o)) rs = h; }
    if (cs) await cs.selectOption(String(0x43)); await pg.waitForTimeout(600);
    for (const h of await pg.$$('#tab_seq select.sel')) { const o = await h.evaluate(e => [...e.options].map(x => x.textContent).join('|')); if (/×2/.test(o)) rs = h; }   /* (drawn again: the list found again) */
    if (rs) await rs.selectOption('2'); await pg.waitForTimeout(900);
    const got = await pg.evaluate(async () => { const P = await patRead(R.t, 5); const sel = [...R.insp.querySelectorAll('select')].map(s => s.options[s.selectedIndex] && s.options[s.selectedIndex].textContent); await live(5, 2); return { n: P.notes.map(n => [n.cond, n.rat]), sel, playing: LV && LV.playing }; });
    console.log('  probability by hand:', JSON.stringify(got));
    check(!!cs && !!rs && got.n.some(([c, r]) => c === 0x43 && (r & 7) === 2) && got.sel[0] === '30%' && got.sel[1] === '\u00d72', 'SEQ: the probability and ratchet lists by hand, on the FM-1 (' + JSON.stringify(got.n) + ', ' + got.sel + ')'); }
  await pg.evaluate(() => { snapshot(); R.P.notes = []; R.P.locks = []; rollSend(true); }); await pg.waitForTimeout(700);
  await pg.evaluate(() => { const o = JSON.parse(R.hist.pop()); R.P.notes = o.n; R.P.locks = o.l; rollSend(true); }); await pg.waitForTimeout(700);
  P = await pg.evaluate(async () => (await patRead(R.t, 5)).notes.length); check(P === 2, 'SEQ: undo sends the notes back');
  /* (LoVE, Loup: "a select mode and a draw mode, at least as good as Ableton's") on pattern 4 */
  { await pg.evaluate(async () => { R.pt = 3; await rollLoad(); snapshot(); R.P.notes = []; R.P.steps = 16; R.grid = 96; R.len = 96; R.lo = 48; drawRoll(); rollSend(true); });
    await pg.waitForTimeout(400);
    const at = (tick, note) => pg.evaluate(([t, n]) => { const G = rollGeom(), rc = R.cv.getBoundingClientRect(); return [rc.left + X0 + (t + 48) / 96 * G.sw, rc.top + (R.lo + R.rows - 1 - n) * G.rh + G.rh / 2]; }, [tick, note]);
    const notes = () => pg.evaluate(() => R.P.notes.map(n => [n.at, n.note, n.len]).sort((a, b) => a[0] - b[0] || a[1] - b[1]));
    const fm1 = async () => { await pg.waitForTimeout(600); return pg.evaluate(async () => (await patRead(R.t, 3)).notes.map(n => [n.at, n.note, n.len]).sort((a, b) => a[0] - b[0] || a[1] - b[1])); };
    const drag = async (a, b, mods = []) => { for (const m of mods) await pg.keyboard.down(m); await pg.mouse.move(...a); await pg.mouse.down(); await pg.mouse.move(...b, { steps: 8 }); await pg.mouse.up(); for (const m of mods) await pg.keyboard.up(m); await pg.waitForTimeout(100); };
    await pg.evaluate(() => setMode('draw'));
    /* DRAW: a drag paints four notes along the grid */
    await drag(await at(0, 60), await at(3 * 96, 60));
    let N = await fm1(); check(JSON.stringify(N) === JSON.stringify([[0, 60, 96], [96, 60, 96], [192, 60, 96], [288, 60, 96]]), 'SEQ DRAW: a drag paints 4 notes on the grid, on the FM-1 (' + JSON.stringify(N) + ')');
    /* DRAW: a click on a note takes it away */
    { const p = await at(96, 60); await pg.mouse.click(...p); }
    N = await notes(); check(N.length === 3 && !N.some(n => n[0] === 96), 'SEQ DRAW: a click on a note takes it away');
    /* B: back to SELECT */
    await pg.mouse.move(5, 5); await pg.keyboard.press('b'); check(await pg.evaluate(() => R.mode === 'sel' && localStorage.getItem('love.rollMode') === 'sel'), 'SEQ: B switches to SELECT (remembered)');
    /* SELECT: a click on empty ground draws nothing; a box selects two notes */
    { const p = await at(8 * 96, 70); await pg.mouse.click(...p); }
    check((await notes()).length === 3 && await pg.evaluate(() => R.ins === 768), 'SEQ SELECT: a click on empty ground: no note, the insert marker there');
    { const a = await at(-40, 62), b = await at(2 * 96, 58); await drag(a, b); }
    check(await pg.evaluate(() => R.sel.size === 2 && [...R.sel].every(n => n.at === 0 || n.at === 192)), 'SEQ SELECT: a box selects the notes it touches');
    /* arrows: up a semitone, then Shift+→ a step longer */
    await pg.keyboard.press('ArrowUp'); await pg.keyboard.press('Shift+ArrowRight');
    N = await fm1(); check(N.filter(n => n[1] === 61 && n[2] === 192).length === 2 && N.some(n => n[0] === 288 && n[1] === 60), 'SEQ SELECT: ↑ and Shift+→ on the selection, on the FM-1 (' + JSON.stringify(N) + ')');
    /* Ctrl+D: the selection again after itself */
    await pg.keyboard.press('Control+d');
    N = await notes(); check(N.length === 5 && N.filter(n => n[1] === 61).map(n => n[0]).join() === '0,192,384,576', 'SEQ SELECT: Ctrl+D duplicates after the selection (' + JSON.stringify(N) + ')');
    /* the selection dragged by one of its notes: the whole group moves, on the grid */
    { const p = await at(384, 61), q = await at(480, 63); await drag(p, q); }
    N = await notes(); check(N.filter(n => n[1] === 63).map(n => n[0]).join() === '480,672' && !N.some(n => n[1] === 61 && n[0] >= 384), 'SEQ SELECT: the selection dragged together (' + JSON.stringify(N) + ')');
    /* drag a note's right edge: the selection's lengths */
    await pg.keyboard.press('Escape'); check(await pg.evaluate(() => R.sel.size === 0), 'SEQ SELECT: Esc: nothing selected');
    { const p = await pg.evaluate(() => { const G = rollGeom(), rc = R.cv.getBoundingClientRect(), n = R.P.notes.find(n => n.at === 288); const B = noteBox(n, G); return [rc.left + B.x + B.w - 2, rc.top + B.y + B.h / 2, rc.left + B.x + B.w - 2 + G.sw * 2]; });
      await drag([p[0], p[1]], [p[2], p[1]]); }
    N = await notes(); check(N.some(n => n[0] === 288 && n[1] === 60 && n[2] === 288), 'SEQ SELECT: its right edge dragged: 2 steps longer (' + JSON.stringify(N) + ')');
    /* Alt-drag: a copy moved, the note left */
    { const a = await at(288, 60), b = await at(10 * 96, 64); await drag(a, b, ['Alt']); }
    N = await fm1(); check(N.length === 6 && N.some(n => n[0] === 288 && n[1] === 60) && N.some(n => n[0] === 960 && n[1] === 64 && n[2] === 288), 'SEQ SELECT: Alt-drag copies, on the FM-1 (' + JSON.stringify(N) + ')');
    /* a plain drag moves; Ctrl+X then Ctrl+V at the marker */
    { const a = await at(960, 64), b = await at(12 * 96, 64); await drag(a, b); }
    N = await notes(); check(N.some(n => n[0] === 1152 && n[1] === 64) && !N.some(n => n[0] === 960), 'SEQ SELECT: a drag moves the note');
    { const a = await at(1152, 64), q = await at(1152 + 40, 64); await drag(a, q, ['Control']); }
    N = await notes(); check(N.some(n => n[1] === 64 && n[0] > 1152 && n[0] % 96 !== 0), 'SEQ SELECT: Ctrl held: moved off the grid (' + JSON.stringify(N) + ')');
    await pg.keyboard.press('Control+x'); check((await notes()).length === 5, 'SEQ SELECT: Ctrl+X cuts');
    { const p = await at(4 * 96, 50); await pg.mouse.click(...p); } await pg.keyboard.press('Control+v');
    N = await fm1(); check(N.length === 6 && N.some(n => n[0] === 384 && n[1] === 64), 'SEQ SELECT: Ctrl+V pastes at the insert marker, on the FM-1 (' + JSON.stringify(N) + ')');
    /* double-click on empty ground: a note; on it again: away */
    { const p = await at(14 * 96, 55); await pg.mouse.dblclick(...p); }
    check((await notes()).some(n => n[0] === 1344 && n[1] === 55), 'SEQ SELECT: double-click on empty ground: a note');
    { const p = await at(14 * 96, 55); await pg.mouse.dblclick(...p); }
    check(!(await notes()).some(n => n[0] === 1344), 'SEQ SELECT: double-click on a note: away');
    /* undo all the way back, redo once */
    await pg.keyboard.press('Control+z'); check((await notes()).some(n => n[0] === 1344), 'SEQ: Ctrl+Z');
    await pg.keyboard.press('Control+y'); check(!(await notes()).some(n => n[0] === 1344), 'SEQ: Ctrl+Y');
    await shot('seq-modes');
    await pg.evaluate(async () => { R.pt = 5; await rollLoad(); }); }
  await shot('seq');
  /* (2026-12-23) what is changed goes to the clip it was changed in and nothing is lost on the way: another track chosen
   * at once; a lock, then a note within 0.2 s; ↶ once another clip is shown; what the FM-1 wrote since, read as the
   * pointer comes over the roll */
  { const r = await pg.evaluate(async () => {
      const N = (at, note) => ({ at, len: 96, note, vel: 100, cond: 0, rat: 1 }), see = async (t, p) => { R.t = t; R.pt = p; drawSeq(); await rollLoad(); }, o = {};
      const trk = t => [...document.querySelectorAll('#tab_seq button')].find(b => b.textContent === trkName(t)).click(), got = async (t, p) => (await patRead(t, p)).notes.map(n => n.note).join();
      await patWrite(1, 6, 16, []); await patWrite(1, 7, 16, [N(0, 70)]); await patWrite(2, 6, 16, [N(0, 40)]);
      await see(1, 6); snapshot(); R.P.notes = [N(0, 60), N(96, 62)]; rollSend(); await sleep(60); trk(2); await sleep(900); o.track = [await got(1, 6), await got(2, 6)];
      await see(1, 6); snapshot(); R.P.locks = [{ step: 0, param: 48, value: 77 }]; rollSend(true); await sleep(50); R.P.notes.push(N(192, 64)); rollSend(); await sleep(700);
      const P = await patRead(1, 6); o.both = [P.notes.length, P.locks.length];
      R.pt = 7; await rollLoad(); window.dispatchEvent(new KeyboardEvent('keydown', { key: 'z', ctrlKey: true })); await sleep(600); o.undo = await got(1, 7);
      await patWrite(1, 7, 16, [N(0, 70), N(480, 72)]); await sleep(1600); return o; });
    check(r.track.join('/') === '60,62/40', 'SEQ: notes drawn, another track chosen at once: each clip keeps its own (' + r.track.join('/') + ')');
    check(r.both.join() === '3,1', 'SEQ: a lock and a note within 0.2 s: both on the FM-1 (' + r.both + ')');
    check(r.undo === '70', 'SEQ: ↶ once another clip is shown leaves it alone (' + r.undo + ')');
    const c1 = await (await pg.$('#tab_seq canvas.roll')).boundingBox(); await pg.mouse.move(c1.x + 300, c1.y + 40); await pg.mouse.move(c1.x + 320, c1.y + 60, { steps: 4 }); await pg.waitForTimeout(500);
    check(await pg.evaluate(() => R.P.notes.map(n => n.note).join() === '70,72'), 'SEQ: what the FM-1 wrote since is read as the pointer comes over the roll');
    await pg.evaluate(async () => { R.t = 0; R.pt = 5; drawSeq(); await rollLoad(); }); }
  /* the drums grid */
  await pg.evaluate(async () => { R.t = DRUM_T; R.pt = 6; drawSeq(); await rollLoad(); }); await pg.waitForTimeout(400);
  await pg.evaluate(() => setMode('draw')); const cv2 = await pg.$('#tab_seq canvas.roll'); const c2 = await cv2.boundingBox(); await pg.mouse.click(c2.x + 70, c2.y + 10); await pg.waitForTimeout(700);
  P = await pg.evaluate(async () => (await patRead(DRUM_T, 6)).notes); check(P.length === 1 && P[0].note === 15, 'SEQ: a drum hit on the grid (' + JSON.stringify(P) + ')'); await shot('seq-drums');
  /* a MIDI file out, then in */
  const mid = await pg.evaluate(() => { let got = null; const keep = save; save = (b, n) => { got = Array.from(b); }; return midiFile(5).then(() => { save = keep; return got; }); });
  check(mid && mid[0] === 0x4D && mid.length > 60, 'SEQ: a MIDI file made');
  await pg.evaluate(async m => { R.t = 1; R.pt = 4; await rollLoad(); await midiImport(Uint8Array.from(m), 'e2e.mid'); }, mid);   /* (its first track: tempo only; then track 1's) */
  await pg.waitForTimeout(800);
  P = await pg.evaluate(async () => (await patRead(1, 4)).notes.length); check(P >= 1, 'SEQ: a MIDI file read into a pattern (' + P + ')');
  /* (3.4.0, Sam: imported notes all SOFT) a file at velocity 64 and 48: the loudest brought to NORM (100), the other with it */
  await pg.evaluate(async () => { const tk = [0, 0x90, 60, 64, 0x81, 0x40, 0x80, 60, 0, 0, 0x90, 64, 48, 0x81, 0x40, 0x80, 64, 0, 0, 0xFF, 0x2F, 0];
    const f = [0x4D, 0x54, 0x68, 0x64, 0, 0, 0, 6, 0, 0, 0, 1, 0, 96, 0x4D, 0x54, 0x72, 0x6B, 0, 0, 0, tk.length, ...tk];
    R.t = 1; R.pt = 5; await rollLoad(); await midiImport(Uint8Array.from(f), 'soft.mid'); });
  await pg.waitForTimeout(800);
  P = await pg.evaluate(async () => (await patRead(1, 5)).notes.map(n => n.vel)); check(P.length === 2 && P[0] === 100 && P[1] === 75, 'SEQ: a soft MIDI file brought to NORM (' + JSON.stringify(P) + ')');
  check(await pg.evaluate(() => { const t = performance.now(), r = midiParse(Uint8Array.from([0x4D, 0x54, 0x68, 0x64, 0, 0, 0, 6, 0, 0, 0, 1, 0, 96, 0x4D, 0x54, 0x72, 0x6B, 255, 0, 0, 0, 0, 0x90, 60, 100, 96, 0x80, 60, 0]));
    return r.trs[0].length === 1 && performance.now() - t < 1000; }), 'SEQ: a damaged MIDI file read to its end, no further');
  /* SONG */
  await tab('song'); await pg.evaluate(async () => { SONG.e = [{ bar: 0, mute: 0, pat: [0, 1, 0, 0, 0] }, { bar: 4, mute: 2, pat: [1, 1, 0, 0, 0] }]; SONG.len = 8; await songSend(); }); await pg.waitForTimeout(800);
  check(await pg.evaluate(() => SONG.e.length === 2 && SONG.len === 8 && SONG.e[1].mute === 2), 'SONG: sent and read back'); await shot('song');
  /* MIXER, SETTINGS */
  await tab('mixer'); await shot('mixer');
  await pg.evaluate(() => homeSet(43, 77)); await pg.waitForTimeout(400); check(await pg.evaluate(() => HOME.r[32 + 10 + 1] === 77), 'MIXER: DLY MIX set');
  await pg.evaluate(async () => { await homeSet(50, 2); await homeSet(53 + 3 * 3, 3); }); await pg.waitForTimeout(300);
  check(await pg.evaluate(() => MIX.cho[0].get() === 2 && MIX.dst.find(d => d.id === 62).k.get() === 3), 'MIXER: CHORUS STRING, PULSE DIST FUZZ set and read back');
  await tab('settings'); await shot('settings');
  /* 3.3.6: REC when the track changes: STOP by default, KEEP from the editor, read back */
  const rk = await pg.evaluate(async () => { await homeRead(); const c = SET.ctl.find(x => x.id === 49); const v0 = c.s.value; await homeSet(49, 1); const v1 = c.s.value; await homeSet(49, 0); return [v0, v1, c.s.value].join(','); });
  check(rk === '0,1,0', 'SETTINGS: REC when the track changes: STOP, then KEEP, then STOP (' + rk + ')');
  const sel = await pg.$$('#tab_settings select'); check(sel.length >= 18, 'SETTINGS: the settings listed (' + sel.length + ')');
  await pg.evaluate(() => homeSet(4, 1)); await pg.waitForTimeout(300); check(await pg.evaluate(() => HOME.r[4] === 1), 'SETTINGS: SPEAKER on'); await pg.evaluate(() => homeSet(4, 0));
  /* LIBRARY, KITS */
  await tab('library'); await pg.waitForTimeout(1500); await shot('library');
  check(await pg.evaluate(() => LIB.f && recName(LIB.recs[5]) === 'E2E SOUND'), 'LIBRARY: your sounds read');
  await pg.evaluate(async () => { LIB.fav = [3, 1005]; const r = LIB.recs[5]; r.set([0x52, 0x45, 0x4E, 0x41, 0x4D, 0x45, 0x44], 4); for (let i = 11; i < 16; i++) r[i] = 0; await fileWrite(1, 0, usBytes()); await retryBusy(() => readNames()); }); await pg.waitForTimeout(500);
  check(await pg.evaluate(() => NAMES.user[5].name === 'RENAMED'), 'LIBRARY: a sound renamed on the FM-1');
  await tab('kits'); await shot('kits');
  await pg.evaluate(() => act(11, 4, 5, (-3) & 255)); await pg.waitForTimeout(400); s = await LVs(); check(s.pads[4].tune === 5 && s.pads[4].dec === -3, 'KITS: a pad\'s TUNE and DECAY');
  /* SAMPLES, PROJECTS, banks */
  await tab('samples'); await pg.waitForTimeout(500); check(await pg.evaluate(() => SM.slots && SM.slots.length === 24 && POOL.total === 420), 'SAMPLES: the pool\'s 24 slots read'); await shot('samples');
  check(await pg.evaluate(() => /KB free of 420 KB \(about \d+ s at 22 kHz\).*KB \(\d+ s\)/.test(document.querySelector('.poolmap').textContent)), 'SAMPLES: the room left told in seconds too');
  await tab('projects'); await shot('projects');
  const pj = await pg.evaluate(() => fileRead(2, 0).then(d => d.length)); check(pj > 100, 'PROJECTS: the project now read (' + pj + ' B)');
  /* 3.3.5: the one project: the project now written to the FM-1 (through its flash as it comes), read back the same */
  const rt = await pg.evaluate(async () => { const d = await fileRead(2, 0); await fileWrite(0, 0, d); await retryBusy(() => refreshInfo(), 80);
    const b = await retryBusy(() => fileRead(0, 0), 80); return d.length === b.length && d.every((x, i) => x === b[i]) ? d.length : -1; });
  check(rt > 100, 'PROJECTS: written to the FM-1 and read back the same (' + rt + ' B)');
  /* an old backup (8 places, 3.0 to 3.3.4): the one asked for goes on the FM-1; the backup of 3.3.5 holds the one project */
  const ob = await pg.evaluate(async () => {
    const d = await fileRead(2, 0), parts = [[0, 1, d], [0, 4, d.slice()]];
    let n = 8; for (const p of parts) n += 6 + p[2].length;
    const f = new Uint8Array(n); f.set([0x53, 0x33, 0x42, 0x4B, 1, parts.length, 0, 0]); let o = 8;
    for (const [k, s, x] of parts) { f.set([k, s, ...w32(x.length)], o); f.set(x, o + 6); o += 6 + x.length; }
    const asked = []; window.prompt = (q, def) => { asked.push(def); return '5'; }; window.confirm = () => true;
    await restoreAll(f); await retryBusy(() => refreshInfo(), 80);
    const b = await retryBusy(() => fileRead(0, 0), 80);
    let got = null; const keep = window.save; window.save = (x) => { got = x; }; await backupAll(); window.save = keep;
    const ok = asked[0] === '5' && b.length === d.length && got && got[5] >= 1 && got[8] === 0 && got[9] === 0;
    return ok ? 1 : JSON.stringify({ asked, b: b.length, d: d.length, got: got && Array.from(got.slice(0, 10)), log: $('log') ? $('log').textContent.slice(-300) : '' }); });
  if (ob !== 1) console.log(ob);
  check(ob === 1, 'PROJECTS: an old backup of 8 places: the one chosen written; BACKUP ALL holds the one project');
  /* 3.3.6: a BREAK: 2 bars at 100 BPM, a hit on each 8th (kick, hat, snare...) as a WAV; AUTO finds the 16 hits; sent to
   * U2: 16 zones; SLICE on track 2 (SRC U2), the tempo 100, the pattern: slice k on its 8th */
  await tab('samples'); await pg.waitForTimeout(300);
  const bk = await pg.evaluate(async () => {
    const R = 22050, dur = 2 * 4 * 60 / 100, n = Math.round(dur * R), x = new Float32Array(n), hits = [];
    let seed = 7; const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647 - 0.5;
    for (let h = 0; h < 16; h++) { const at = Math.round(h * n / 16); hits.push(at); const kind = h % 4;
      for (let i = 0; i < 4000 && at + i < n; i++) { const e = Math.exp(-i / (kind === 0 ? 1500 : 500)); x[at + i] += e * (kind === 0 ? Math.sin(i * 2 * Math.PI * 60 / R) * 0.9 : rnd() * (kind === 2 ? 0.8 : 0.4)); } }
    const f = new Uint8Array(44 + 2 * n), dv = new DataView(f.buffer), w = (o, t) => { for (let i = 0; i < 4; i++) f[o + i] = t.charCodeAt(i); };
    w(0, 'RIFF'); dv.setUint32(4, 36 + 2 * n, true); w(8, 'WAVE'); w(12, 'fmt '); dv.setUint32(16, 16, true); dv.setUint16(20, 1, true); dv.setUint16(22, 1, true);
    dv.setUint32(24, R, true); dv.setUint32(28, 2 * R, true); dv.setUint16(32, 2, true); dv.setUint16(34, 16, true); w(36, 'data'); dv.setUint32(40, 2 * n, true);
    for (let i = 0; i < n; i++) dv.setInt16(44 + 2 * i, Math.max(-32768, Math.min(32767, Math.round(x[i] * 32767))), true);
    SM.mode = 2; SM.slot = 1;
    SM.auto = 16; SM.name = 'SAMPLE';
    await loadFiles([new File([f], 'AMEN TEST.wav', { type: 'audio/wav' })]);
    const cuts = SM.cuts.slice(), near = cuts.filter((c, k) => Math.abs(c - hits[k + 1]) < 300).length;
    window.confirm = () => true;
    await uploadSamples(); await sleep(1500); await readSlots();
    const s = await getSound(0), P = await patRead(0, 255); await live(0);
    return { cuts: cuts.length, near, bars: SM.bars, bpm: +bpmOf().toFixed(1), nz: SM.slots[1].nz, name: SM.slots[1].name, eng: ENGINES[s.e], src: s.v[0],
      notes: P.notes.length, steps: P.steps, at5: P.notes[5] && P.notes[5].at, n5: P.notes[5] && P.notes[5].note, tempo: LV && LV.bpm };
  });
  console.log('  break:', JSON.stringify(bk));
  check(bk.cuts === 15 && bk.near === 15, 'BREAK: AUTO finds the 16 hits (' + bk.near + ' of ' + bk.cuts + ' cuts on them)');
  check(bk.bars === 2 && Math.abs(bk.bpm - 100) < 0.2, 'BREAK: 2 bars, 100 BPM (' + bk.bars + ', ' + bk.bpm + ')');
  check(bk.nz === 16 && bk.name === 'AMEN TES', 'BREAK: sent as 16 zones (' + bk.nz + ', ' + bk.name + ')');
  check(bk.eng === 'SLICE' && bk.src === 2, 'BREAK: SLICE on track 1, SRC U2 (' + bk.eng + ', ' + bk.src + ')');
  check(bk.notes === 16 && bk.steps === 32 && Math.abs(bk.at5 - 5 * 2 * 96) <= 6 && bk.n5 === 65, 'BREAK: its pattern, slice k on its 8th (' + bk.notes + ' notes, ' + bk.steps + ' steps, ' + bk.at5 + ', ' + bk.n5 + ')');
  await shot('samples-break');
  /* (5.42, Loup) a KIT: 3 cells, each named and set (PLAY VOLUME PITCH DECAY), sent to U6 with its sheet; DUST plays it */
  const kt = await pg.evaluate(async () => {
    const wav = (hz, nm) => { const R = 22050, n = 4000, f = new Uint8Array(44 + 2 * n), dv = new DataView(f.buffer), w = (o, t) => { for (let i = 0; i < 4; i++) f[o + i] = t.charCodeAt(i); };
      w(0, 'RIFF'); dv.setUint32(4, 36 + 2 * n, true); w(8, 'WAVE'); w(12, 'fmt '); dv.setUint32(16, 16, true); dv.setUint16(20, 1, true); dv.setUint16(22, 1, true);
      dv.setUint32(24, R, true); dv.setUint32(28, 2 * R, true); dv.setUint16(32, 2, true); dv.setUint16(34, 16, true); w(36, 'data'); dv.setUint32(40, 2 * n, true);
      for (let i = 0; i < n; i++) dv.setInt16(44 + 2 * i, Math.round(Math.sin(i * 2 * Math.PI * hz / R) * Math.exp(-i / 1500) * 20000), true);
      return new File([f], nm, { type: 'audio/wav' }); };
    window.__was = { mode: SM.mode, slot: SM.slot, name: SM.name, files: SM.files, x: SM.x };
    SM.mode = 1; SM.slot = 5; SM.kit = Array(16).fill(null); SM.name = 'MYKIT'; SM.doKit = true; drawSamples();
    await loadFiles([wav(60, 'kick gabber.wav'), wav(200, 'Snare-01.wav'), wav(900, 'hé hat!.wav')]);
    const names = SM.kit.slice(0, 3).map(c => c && c.name), rows = SM.padsEl.querySelectorAll('input[type=range]').length;
    Object.assign(SM.kit[1], { name: 'CLAP', vol: 70, pit: -5, dec: 40, ply: 2 }); Object.assign(SM.kit[2], { ply: 4 });
    window.confirm = () => true; await uploadSamples(); await sleep(1500); await readSlots();
    drawSamples();
    const b = await smpRead(5), len = u32(b, 16), sh = b.slice(512 + len - 160, 512 + len), s = await getSound(0);
    return { names, rows, nz: SM.slots[5].nz, magic: String.fromCharCode(...b.slice(24, 28)), c1: String.fromCharCode(...sh.slice(10, 14)), c1s: Array.from(sh.slice(16, 20)), c2p: sh[29], eng: ENGINES[s.e], src: s.v[0], back: await retryBusy(() => ask(ED.SET, [0, 0, ...w16(2)]), 80) };   /* (DUST back on the break, U2, for what follows) */
  });
  console.log('  kit:', JSON.stringify(kt));
  check(kt.names.join() === 'KICK G,SNARE-,HE HAT' && kt.rows === 9, 'KIT: the cells named by their files, 6 capitals; a line each with its settings (' + kt.names + ', ' + kt.rows + ')');
  check(kt.nz === 3 && kt.magic === 'KCEL' && kt.c1 === 'CLAP' && kt.c1s.join() === '70,251,40,2' && kt.c2p === 4, 'KIT: sent with its sheet: names, VOLUME PITCH DECAY PLAY (' + JSON.stringify(kt) + ')');
  check(kt.eng === 'SLICE' && kt.src === 6, 'KIT: DUST plays it (' + kt.eng + ', SRC ' + kt.src + ')');
  await shot('samples-kit'); await pg.evaluate(() => { Object.assign(SM, window.__was); drawSamples(); });
  /* DUST alone plays samples (2026-12-23): a break has no other track to go to */
  const bd2 = await pg.evaluate(async () => { SM.mode = 2; drawSamples();
    const o = [...document.querySelectorAll('#tab_samples select')].some(x => [...x.options].some(o => /HALO|ACID|PULSE/.test(o.textContent))); Object.assign(SM, window.__was); drawSamples(); return o; });
  check(!bd2, 'BREAK: DUST only, no other track offered');
  /* (2026-12-23) a sound of the FM-1 opened by EDIT has no file: cut in half, SEND puts it back; one taken by a file's name */
  const es = await pg.evaluate(async () => {
    const R = 22050, n = R, f = new Uint8Array(44 + 2 * n), dv = new DataView(f.buffer), w = (o, t) => { for (let i = 0; i < 4; i++) f[o + i] = t.charCodeAt(i); };
    w(0, 'RIFF'); dv.setUint32(4, 36 + 2 * n, true); w(8, 'WAVE'); w(12, 'fmt '); dv.setUint32(16, 16, true); dv.setUint16(20, 1, true); dv.setUint16(22, 1, true);
    dv.setUint32(24, R, true); dv.setUint32(28, 2 * R, true); dv.setUint16(32, 2, true); dv.setUint16(34, 16, true); w(36, 'data'); dv.setUint32(40, 2 * n, true);
    for (let i = 0; i < n; i++) dv.setInt16(44 + 2 * i, Math.round(Math.sin(i * 0.08) * 20000), true);
    SM.mode = 0; SM.slot = 8; SM.name = 'SAMPLE'; drawSamples(); await loadFiles([new File([f], 'long tone.wav', { type: 'audio/wav' })]); const name = SM.name;
    await uploadSamples(); await sleep(700); const a = u32(await smpRead(8), 16);
    await readSlots(); await openSlot(8); SM.b = Math.floor(SM.x.length / 2); await uploadSamples(); await sleep(700); const b = u32(await smpRead(8), 16);
    await ask(ED.SAMPLE, [4, 8]); await sleep(500); await readSlots(); Object.assign(SM, window.__was); drawSamples(); return { name, a, b }; });
  check(es.name === 'LONG TON' && es.b > 1000 && es.b < es.a * 0.6, 'SAMPLES: a slot opened by EDIT, cut in half, sent back (' + JSON.stringify(es) + ')');
  /* (2026-12-23) SOUND on DUST lists what the FM-1's SOUNDS does, your slots: a kit chosen there, then the break again */
  { await tab('sound'); await pg.evaluate(() => { SND.t = 0; drawSound(); return soundLoad(); }); await pg.waitForTimeout(400);
    const pickS = async n => { await pg.click('#tab_sound .list div:not(.hd) >> text=' + n); await pg.waitForTimeout(1500); return pg.evaluate(async () => { const s = await getSound(0); return ENGINES[s.e] + ' U' + s.v[0]; }); };
    const k1 = await pickS('MYKIT'), k2 = await pickS('AMEN TES');
    check(k1 === 'SLICE U6' && k2 === 'SLICE U2', 'SOUND: DUST\'s list is your slots: a kit, then a break (' + k1 + ', ' + k2 + ')'); await shot('sound-dust'); }
  /* (5.51, Loup) DRUM KIT lists no YOUR KITS */
  await pg.evaluate(() => ask(ED.LIVE, [23, 0, 2, 73, 78, 84, 82, 79, 0]));   /* scene 1 named INTRO: still there once cell 1 was read (below) */
  await tab('kits'); await pg.waitForTimeout(800);
  check(await pg.evaluate(() => !document.querySelector('#tab_kits').textContent.includes('AMEN TES') && [...document.querySelectorAll('#tab_kits button')].some(b => b.textContent === 'INIT')), 'DRUM KIT: no YOUR KITS, PULSE\'s INIT / KIT 1..4 here');
  await shot('kits-yours');
  /* (LoVE, Loup) a PULSE cell in depth: MODEL and every knob of its engine, set on the FM-1 (op 19), read back (op 23) */
  { await pg.evaluate(() => live(20, 0, 0).then(drawKits)); await pg.waitForTimeout(900);
    const a = await pg.evaluate(() => ({ g: [...document.querySelectorAll('#tab_kits .cellpages .pgroup h4')].map(h => h.textContent).join(),
      lab: [...document.querySelectorAll('#tab_kits .cellpages .knob .l')].map(l => l.textContent), want: LV.cell && DK_PAGES.flatMap(([, fs]) => fs).map(f => LV.cell.k[f].name).filter(Boolean),
      model: KIT.model.value, btn: KIT.cellBtns[0].textContent, n: KIT.cellBtns.length }));
    check(a.g === 'SOURCE,FILTER,HIT,AMP,MIX' && a.n === 16 && a.model === '0' && a.btn === 'KICK' && a.want && a.lab.join() === a.want.join(), 'CELL: KICK, its pages and knobs as the FM-1 names them (' + JSON.stringify(a) + ')');
    let r = await pg.evaluate(() => live(19, 0, 4, 90).then(s => ({ v: s.cell.k[4].v, kit: s.pkit })));
    check(r.v === 90 && r.kit === 1, 'CELL: TONE set on INIT, the first KIT its copy (' + JSON.stringify(r) + ')');
    r = await pg.evaluate(async () => { const k = [...document.querySelectorAll('#tab_kits .knob')].find(k => k.dataset.f === '5'), b = k.getBoundingClientRect(); return { x: b.x + b.width / 2, y: b.y + 15, v: LV.cell.k[5].v }; });
    await pg.mouse.move(r.x, r.y); await pg.mouse.down(); await pg.mouse.move(r.x, r.y - 40, { steps: 5 }); await pg.mouse.up(); await pg.waitForTimeout(700);
    const r2 = await pg.evaluate(() => LV.cell.k[5].v); check(r2 > r.v, 'CELL: RESO dragged up, the FM-1 follows (' + r.v + ' -> ' + r2 + ')');
    r = await pg.evaluate(() => Promise.all([live(19, 0, 16, -20 & 255), live(19, 0, 17, 2), live(19, 0, 18, -10 & 255), live(19, 0, 6, 1)]).then(() => LV.cell.k));
    check(r[16].v === -20 && r[17].v === 2 && r[18].v === -10 && r[6].v === 1, 'CELL: PAN L20, CHOKE B, VELO -10, TYPE HP (' + [16, 17, 18, 6].map(f => r[f].v) + ')');
    await pg.waitForTimeout(500);
    const t = await pg.evaluate(() => [...document.querySelectorAll('#tab_kits .knob')].filter(k => ['16', '17', '6'].includes(k.dataset.f)).map(k => k.querySelector('.v').textContent).join());
    check(t === 'HP,L20,B', 'CELL: values in words as on the FM-1 (' + t + ')');
    await pg.selectOption('#tab_kits .tools select', '1'); await pg.waitForTimeout(800);
    r = await pg.evaluate(() => ({ m: LV.cell.models[0], grit: LV.cell.k[14].name, btn: KIT.cellBtns[0].textContent, lab: [...document.querySelectorAll('#tab_kits .cellpages .knob .l')].map(l => l.textContent).join() }));
    check(r.m === 1 && r.grit === 'NOISE' && r.btn === 'SNARE' && r.lab.includes('NOISE'), 'CELL: MODEL SNARE, its own knobs (' + JSON.stringify(r) + ')');
    await pg.evaluate(() => KIT.cellBtns[3].click()); await pg.waitForTimeout(800);
    r = await pg.evaluate(() => ({ sel: KIT.sel, m: KIT.model.value, lab: [...document.querySelectorAll('#tab_kits .cellpages .knob .l')].map(l => l.textContent).join(), pages: [...document.querySelectorAll('#tab_kits .cellpages h4')].map(h => h.textContent).join() }));
    check(r.sel === 3 && r.m === '2' && r.lab.includes('CLAPS') && r.lab.includes('SPREAD') && !r.lab.includes('PITCH') && r.pages === 'FILTER,HIT,AMP,MIX', 'CELL: CLAP chosen, its knobs only (no SOURCE) (' + JSON.stringify(r) + ')');
    await shot('kits-cell');
    r = await pg.evaluate(async () => { SCN.length = 0; await scnRead(); return SCN[0].name + ' ' + SCN[0].col + ' ' + SCN[1].name; });
    check(r === 'INTRO 2 DROP!X', 'CELL: the scenes keep their names and colours (' + r + ')');
    await pg.evaluate(() => live(20, 1, 1).then(() => live(20, 0, 0)).then(drawKits)); await pg.waitForTimeout(500); }
  /* 4.0.3: A KIT FROM SAMPLES (the Make a kit page): files onto the pads by their names, PITCH, MATCH LEVELS,
   * (LoVE) the kit into one slot of the pool as long as it needs (U4), the drum track on it, FIT THE SLOT, a ZIP out and back */
  await tab('mkkit'); await pg.waitForTimeout(400);
  const mk = await pg.evaluate(async () => {
    const R = 22050, wav = (sec, f, amp, noise) => { const n = Math.round(sec * R), x = new Float32Array(n); let sd = 3;
      for (let i = 0; i < n; i++) { const e = Math.exp(-i / (R * Math.min(sec, 0.3) / 3)); x[i] = amp * e * (noise ? ((sd = (sd * 16807) % 2147483647) / 2147483647 - 0.5) * 2 : Math.sin(2 * Math.PI * f * i / R)); }
      const b = new Uint8Array(44 + 2 * n), dv = new DataView(b.buffer), w = (o, t) => { for (let i = 0; i < 4; i++) b[o + i] = t.charCodeAt(i); };
      w(0, 'RIFF'); dv.setUint32(4, 36 + 2 * n, true); w(8, 'WAVE'); w(12, 'fmt '); dv.setUint32(16, 16, true); dv.setUint16(20, 1, true); dv.setUint16(22, 1, true);
      dv.setUint32(24, R, true); dv.setUint32(28, 2 * R, true); dv.setUint16(32, 2, true); dv.setUint16(34, 16, true); w(36, 'data'); dv.setUint32(40, 2 * n, true);
      for (let i = 0; i < n; i++) dv.setInt16(44 + 2 * i, Math.round(x[i] * 32000), true); return b; };
    const fs = [['BD 808.wav', 0.6, 55, 1, 0], ['Snare_01.wav', 0.3, 200, 0.5, 1], ['hh closed.wav', 0.1, 0, 0.3, 1], ['OH open.wav', 0.5, 0, 0.3, 1], ['clap.wav', 0.3, 0, 0.8, 1],
      ['pad one.wav', 5, 220, 0.6, 0], ['pad two.wav', 5, 330, 0.6, 0]].map(([n, s, f, a, z]) => new File([wav(s, f, a, z)], n, { type: 'audio/wav' }));
    KD.pads = Array(16).fill(null); await kAdd(fs);
    const at = KD.pads.map(p => p && p.fname);
    const l0 = kLen(KD.pads[2]); KD.pads[2].tune = 12; const l1 = kLen(KD.pads[2]);
    await kMatch(); const gains = KD.pads.filter(Boolean).map(p => p.gain);
    const over1 = kBytes(KD.pads) > 40000; kFit(KD.pads, 40000); const over1b = kBytes(KD.pads) > 40000;
    for (const p of KD.pads) if (p) p.len = 0;                      /* (back to whole: 125 KB) */
    KD.dest = 3; KD.name = 'E2E KIT'; const split = !kOver() && kBytes(KD.pads) > 0x14000;
    window.confirm = () => true; await kSend(); await sleep(800); await kReadSlots();
    await kUse(); await sleep(300); await live(0); const s = await getSound(0);
    const z = await zipIn(zipOut([{ name: 'K/01 KICK.wav', data: kWav(await kRender(KD.pads[0])) }, { name: 'K/03 SNARE.wav', data: kWav(await kRender(KD.pads[2])) }]));
    /* (2026-12-23) FIT THE SLOT, then SEND: what is written goes in, the empty pads and the sheet too */
    const s3 = POOL.slots[3], m3 = s3.most, keepS = sendSlot, all_ = KD.pads; let wrote = 0; s3.most = 60; sendSlot = async (k, h, d) => { wrote = 512 + d.length; };
    KD.pads = Array(16).fill(null); await kAdd([new File([wav(3, 70, 1, 0)], 'kick.wav', { type: 'audio/wav' }), new File([wav(3, 500, 1, 0)], 'bell.wav', { type: 'audio/wav' })]);
    const wasOver = kOver(); kFit(KD.pads); await kSend(); s3.most = m3; sendSlot = keepS; KD.pads = all_; await kReadSlots();
    const back = Array(16).fill(null), save_ = KD.pads; KD.pads = back; await kAdd(z.map(x => new File([x.data], x.name.split('/').pop()))); const zback = KD.pads.map(p => p && p.fname); KD.pads = save_; drawMkKit();
    return { at, l0, l1, gains, over1, over1b, split, n3: KD.slots[3].nz, last: KD.pads.reduce((m, p, l) => p ? l : m, -1), name3: KD.slots[3].name, eng: ENGINES[s.e], src: s.v[0], zn: z.length, zback, wasOver, wrote };
  });
  console.log('  kit from samples:', JSON.stringify(mk));
  check(mk.at[0] === 'BD 808.wav' && mk.at[2] === 'Snare_01.wav' && mk.at[4] === 'hh closed.wav' && mk.at[5] === 'OH open.wav' && mk.at[3] === 'clap.wav' && mk.at[1] === 'pad one.wav', 'KIT FROM SAMPLES: the files on the pads by their names');
  check(Math.abs(mk.l1 - mk.l0 / 2) < 3, 'KIT FROM SAMPLES: PITCH +12, the sound half as long (' + mk.l0 + ' -> ' + mk.l1 + ')');
  check(mk.gains.every(g => g <= 0 && g >= -24) && mk.gains.some(g => g === 0) && mk.gains.some(g => g < 0), 'KIT FROM SAMPLES: MATCH LEVELS (' + mk.gains.join(' ') + ')');
  check(mk.over1 && !mk.over1b, 'KIT FROM SAMPLES: FIT THE SLOT to a small room');
  check(mk.wasOver && mk.wrote > 40000 && mk.wrote <= 60 * 1024, 'KIT FROM SAMPLES: once fitted, SEND writes what the slot takes (' + mk.wrote + ' of ' + 60 * 1024 + ')');
  check(mk.split && mk.n3 === mk.last + 1 && mk.name3 === 'E2E KIT', 'KIT FROM SAMPLES: the pads in U4, a cell each up to the last (' + mk.n3 + ')');
  check(mk.eng === 'SLICE' && mk.src === 4, 'KIT FROM SAMPLES: INTO DUST, DUST plays U4 as its KIT (' + mk.eng + ', SRC ' + mk.src + ')');   /* (5.51: PULSE all synthesis) */
  check(mk.zn === 2 && mk.zback[0] === '01 KICK.wav' && mk.zback[2] === '03 SNARE.wav', 'KIT FROM SAMPLES: a ZIP out and back on its pads');
  await shot('mkkit');
  /* (LoVE) PROJECTS: the library in the browser: the FM-1's project kept twice (two tempos), the first sent back (its
   * tempo on the FM-1 again), what each holds read from its bytes; a backup holds the samples, a sample erased comes back */
  await tab('projects'); await pg.waitForTimeout(1500);
  const lib = await pg.evaluate(async () => {
    window.confirm = () => true;
    for (const p of await pjAll()) await pjDelete(p.id);
    await live(13, 1200 & 255, 1200 >> 8, 255); await sleep(300); await pjKeep('E2E ONE');
    await live(13, 1400 & 255, 1400 >> 8, 255); await sleep(300); await pjKeep('E2E TWO');
    const l = await pjAll(), one = l.find(p => p.name === 'E2E ONE'), two = l.find(p => p.name === 'E2E TWO');
    await pjSend(one); await sleep(500); await live(0);
    const rows = document.querySelectorAll('#tab_projects .pgroup').length;
    let got = null; const keep = window.save; window.save = x => { got = x; }; await backupAll(); window.save = keep;
    const kinds = []; let o = 8; for (let i = 0; got && i < got[5]; i++) { kinds.push(got[o] + ':' + got[o + 1]); o += 6 + u32(got, o + 2); }
    await ask(ED.SAMPLE, [4, 3]); await readPool(); const gone = !POOL.slots[3].nz;
    await restoreAll(got); await readPool();
    return { n: l.length, b1: one && one.info.bpm, b2: two && two.info.bpm, trk: one && one.info.trk.length, bpm: LV && LV.bpm, rows, kinds, gone, back: POOL.slots[3].nz, name: POOL.slots[3].name, after: (await pjAll()).length };
  });
  console.log('  projects:', JSON.stringify(lib));
  check(lib.n === 2 && lib.b1 === 120 && lib.b2 === 140 && lib.trk === 4, 'PROJECTS: two kept in the library, their tempo read from their bytes (' + lib.b1 + ', ' + lib.b2 + ')');
  check(Math.abs(lib.bpm - 120) < 0.2, 'PROJECTS: → FM-1 puts the first back (' + lib.bpm + ' BPM)');
  check(lib.rows >= 3, 'PROJECTS: the FM-1 and the library drawn (' + lib.rows + ' rows)');
  check(lib.kinds.filter(k => k[0] === '2').length >= 3 && lib.kinds.includes('2:3'), 'PROJECTS: the backup holds the samples (' + lib.kinds.join(' ') + ')');
  check(lib.gone && lib.back === 7 && lib.name === 'E2E KIT', 'PROJECTS: a sample erased, back from the backup (' + lib.back + ', ' + lib.name + ')');
  await shot('projects-lib');
  /* (LoVE, Loup: "genres in the MIDI generators") GENERATORS: NÉON by hand (its card, SEND): the 4 patterns on the
   * FM-1 are the ones the genre writes for that take, its tempo set; ↶ puts the patterns back; VELOURS on the drums
   * alone: the 2-step kick (the 1, then the 3 skipped), the other tracks kept; the 8 genres drawn */
  await tab('gen'); await pg.waitForTimeout(500);
  const gnBefore = await pg.evaluate(async () => { const o = {}; for (const t of SHOWN) o[t] = (await patRead(t, 255)).notes.length; return o; });
  await pg.evaluate(() => { GEN.which = [0, 1, 2, 3]; GEN.seed = 4242; GEN.tseed = [0, 0, 0, 0]; GEN.dens = 50; GEN.pt = 255; GEN.tempo = true; drawGen(); });
  await pg.evaluate(async () => { const P = await patRead(1, 255); await locksWrite(1, P.pt, [{ step: 1, param: 48, value: 99 }]); });   /* (an automation in HALO's clip: gone with it, ↶ gives it back) */
  const gLk = () => pg.evaluate(async () => (await patRead(1, 255)).locks.length);
  await pg.click('#tab_gen .genre[data-g="neon"]'); await pg.click('#b_gen'); await pg.waitForTimeout(2500);
  check(await gLk() === 0, 'GENERATORS: SEND: the old clip\'s automation is gone');
  const gn = await pg.evaluate(async () => {
    const want = genRender(GENRES[3], { steps: GEN.steps, dens: 50, root: GEN.root, scale: GEN.scale, seed: 4242, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3] });
    const same = []; for (const t of SHOWN) { const P = await patRead(t, 255); same.push(P.steps === GEN.steps && JSON.stringify(P.notes.map(n => [n.at, n.note, n.vel, n.cond, n.rat])) === JSON.stringify(want[t].map(n => [n.at, n.note, n.vel, n.cond, n.rat]))); }
    await live(0); const bpm = LV && LV.bpm;
    const cards = document.querySelectorAll('#tab_gen .genre').length, names = [...document.querySelectorAll('#tab_gen .genre > div:first-child')].map(e => e.textContent);
    return { same, bpm, want: genBpm(GENRES[3], 4242), cards, names, g: GEN.g };
  });
  console.log('  generators:', JSON.stringify(gn));
  check(gn.g === 3 && gn.same.every(x => x) && Math.abs(gn.bpm - gn.want) < 0.2, 'GENERATORS: NÉON on the 4 tracks as written, its tempo (' + gn.same + ', ' + gn.bpm + ')');
  check(gn.cards === 23 && gn.names.slice(0, 8).join() === 'ÉCLATS,VELOURS,ABYSSE,NÉON,ACIDE,JUNGLE,BRUME,MARTEAU', 'GENERATORS: the 23 genres (' + gn.names + ')');
  check(await pg.evaluate(() => { const o = genRender(GENRES[4], { steps: 32, dens: 50, root: 9, scale: 0, seed: 7, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3], dmode: 1 }); return [0, 1, 2, 3].every(t => o[t].length > 0 && o[t].length <= 128) && o[2].some(n => n.rat & SEQ_SLIDE) && !!document.querySelector('#tab_gen canvas.genroll') && !!$('b_genplay'); }), 'GENERATORS: ACIDE writes its 4 tracks (a 303 line with slides), the take drawn, ▶ there');
  check(await pg.evaluate(() => { let ok = true; for (let seed = 1; seed <= 20; seed++) {   /* (Skynet's identity rules: what makes the genre) */
    const ab = genRender(GENRES[2], { steps: 32, dens: 50, root: 7, scale: 2, seed, tseed: [0, 0, 0, 0], which: [2, 3] }), k = new Set(ab[3].filter(n => n.note === 0).map(n => n.at));
    const ve = genRender(GENRES[1], { steps: 32, dens: 50, root: 5, scale: 0, seed, tseed: [0, 0, 0, 0], which: [3] })[3];
    const ns = ab[2]; ok = ok && !ns.some(n => k.has(n.at)) && !ve.some(n => n.note === 0 && n.at === 16 * 96) && ns.every((n, i) => !ns[i + 1] || n.at + n.len <= ns[i + 1].at + 10); }
    return ok; }), 'GENERATORS: identity: ABYSSE bass never on the kick and one voice, VELOURS 2-step without the kick on the 1 of bar 2');
  const gh = await pg.evaluate(() => { const bad = []; for (const g of GENRES) for (const steps of [16, 32, 64, 128]) for (let seed = 1; seed <= 5; seed++) {   /* (hygiene on every genre) */
    const o = genRender(g, { steps, dens: 50, root: seed, scale: 0, seed, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3], dmode: seed % 2 }), b = o[2];
    if ([0, 1, 2, 3].some(t => o[t].length > 128 || o[t].some(n => n.at >= steps * 96 || n.vel < 1 || n.vel > 127))) bad.push(g.name + ' notes');
    if ([0, 1, 2, 3].some(t => new Set(o[t].map(n => [n.at, n.note, n.cond].join())).size !== o[t].length)) bad.push(g.name + ' twice');
    if (b.some((n, i) => n.note < 28 || n.note > 62 || (b[i + 1] && n.at + n.len > b[i + 1].at + 10))) bad.push(g.name + ' bass');
    if (o[1].some(n => n.note < 48 || n.note > 84)) bad.push(g.name + ' pad'); } return [...new Set(bad)]; });
  const gk = await pg.evaluate(() => { const bad = [];   /* (what makes the genre stays from take to take: the kick on the beats, the backbeat) */
    for (const id of ['neon', 'aurore', 'soie', 'marteau']) for (let seed = 1; seed <= 10; seed++) { const g = GENRES.find(x => x.id === id), d = genRender(g, { steps: 64, dens: 50, root: 0, scale: 0, seed, tseed: [0, 0, 0, 0], which: [3] })[3];
      for (let b = 0; b < 4; b++) for (const q of [0, 4, 8, 12]) if (!d.some(n => n.note === 0 && n.at === (b * 16 + q) * 96)) bad.push(id + ' kick ' + (b * 16 + q));
      for (let b = 0; b < 3; b++) for (const q of [4, 12]) if (!d.some(n => (n.note === 2 || n.note === 3) && Math.abs(n.at - (b * 16 + q) * 96) <= 8)) bad.push(id + ' backbeat ' + (b * 16 + q)); }
    return [...new Set(bad)]; });
  check(!gk.length, 'GENERATORS: 10 takes of NÉON, AURORE, SOIE, MARTEAU keep the four on the floor and the backbeat (' + gk + ')');
  check(!gh.length, 'GENERATORS: every genre, 16/32/64/128 steps: at most 128 notes, the bass in 28..62 and one voice, the chords in 48..84 (' + gh + ')');
  check(await pg.evaluate(() => {   /* (Loup: "un sélecteur intro, break, drop, main, outro"): the same take shaped as a part */
    const o = sec => genRender(GENRES[3], { steps: 64, dens: 50, root: 9, scale: 0, sec, seed: 42, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3] }), T = 64 * 96;
    const M = o('main'), I = o('intro'), U = o('build'), B = o('break'), Dr = o('drop'), O = o('outro');
    return JSON.stringify(M) === JSON.stringify(genRender(GENRES[3], { steps: 64, dens: 50, root: 9, scale: 0, seed: 42, tseed: [0, 0, 0, 0], which: [0, 1, 2, 3] }))
      && I[2].every(n => n.at >= T / 2) && !I[3].some(n => n.note === 2 && n.at < T * 0.75)
      && !U[3].some(n => n.note <= 1 && n.at >= T - 1536) && U[3].filter(n => n.note === 2 || n.note === 3 || n.note === 8).length > 30
      && !B[3].some(n => n.note <= 1) && JSON.stringify(B[1]) !== '[]' && B[1].map(n => n.note).join() === M[1].map(n => n.note).join()
      && Dr[3].some(n => n.note === 11 && n.at === 0 && !n.cond) && O[2].every(n => n.at < T / 2)
      && document.querySelectorAll('#tab_gen [data-sec]').length === 6;
  }), 'GENERATORS: sections: MAIN = the take, INTRO bass from halfway, BUILD roll and no kick at the end, BREAK no kick and the same chords, DROP crash on the 1, OUTRO bass leaves halfway');
  check(await pg.evaluate(() => {   /* (2026-12-23) ABYSSE's bass over 4 bars, the drums kept and 1 bar long: off that kick in every bar */
    const have = { 3: { steps: 16, notes: [0, 4, 8, 12].map(s => ({ at: s * 96, len: 72, note: 0, vel: 110, cond: 0, rat: 1 })) } };
    return [1, 2, 3, 4, 5].every(seed => { const b = genRender(GENRES[2], { steps: 64, dens: 50, root: 7, scale: 2, seed, tseed: [0, 0, 0, 0], which: [2], have })[2]; return b.length > 4 && !b.some(n => n.at % 384 === 0); }); }), 'GENERATORS: a bass written over drums that are kept follows their kick to the end');
  await shot('generators');
  await pg.click('#tab_gen .tools .btn >> text=↶'); await pg.waitForTimeout(1500);
  const gu = await pg.evaluate(async () => { const o = {}; for (const t of SHOWN) o[t] = (await patRead(t, 255)).notes.length; return o; });
  check(await gLk() === 1, 'GENERATORS: ↶ gives the automation back');
  check(JSON.stringify(gu) === JSON.stringify(gnBefore), 'GENERATORS: ↶ puts the 4 patterns back (' + JSON.stringify(gu) + ')');
  const gv = await pg.evaluate(async () => {
    const keep = (await patRead(2, 255)).notes.length;
    GEN.g = 1; GEN.root = 5; GEN.scale = 0; GEN.steps = 32; GEN.which = [3]; GEN.tempo = false; drawGen(); await genGo();
    const d = await patRead(3, 255), k = d.notes.filter(n => n.note === 0).map(n => n.at / 96 % 16);
    const r = { kick: [...new Set(k)].sort((a, b) => a - b), bass: (await patRead(2, 255)).notes.length === keep, claps: d.notes.filter(n => n.note === 3).length };
    await genUndo(); GEN.which = [0, 1, 2, 3]; GEN.tempo = true; return r;
  });
  /* (Loup: "the die generates, the GENERATE button sends") each button named after what it does: 🎲 GENERATE draws, the
   * FM-1 untouched; SEND writes what is drawn, the drums not ticked kept and leading the bass */
  await pg.evaluate(async () => { await patWrite(3, 255, 16, [0, 4, 8, 12].map(s => ({ at: s * 96, len: 72, note: 0, vel: 110, cond: 0, rat: 1 }))); GEN.g = 2; GEN.steps = 64; GEN.which = [0, 1, 2]; GEN.tempo = false; GEN.have = null; drawGen(); }); await pg.waitForTimeout(900);
  const gs = () => pg.evaluate(async () => { const f = {}, d = genTake(); for (const t of SHOWN) f[t] = (await patRead(t, 255)).notes; const k = a => JSON.stringify(a.map(n => [n.at, n.note, n.vel, n.cond, n.rat])); return { there: k(f[0]) + k(f[1]) + k(f[2]), drawn: k(d[0]) + k(d[1]) + k(d[2]), kick: k(f[3]), have: !!GEN.have, seed: GEN.seed }; });
  const s0 = await gs(); await pg.click('#b_gennew'); await pg.waitForTimeout(600); const s1 = await gs(); await pg.click('#b_gen'); await pg.waitForTimeout(2500); const s2 = await gs();
  check(s0.have && s1.seed !== s0.seed && s1.drawn !== s0.drawn && s1.there === s0.there, 'GENERATORS: 🎲 GENERATE draws a new take, nothing written on the FM-1');
  check(s2.there === s1.drawn && s2.drawn === s1.drawn && s2.kick === s0.kick, 'GENERATORS: SEND writes the take as drawn, the track not ticked kept');
  await pg.evaluate(async () => { await genUndo(); GEN.which = []; drawGen(); }); check(await pg.evaluate(() => $('b_gen').disabled), 'GENERATORS: no track ticked, nothing to send');
  await pg.evaluate(() => { GEN.which = [0, 1, 2, 3]; GEN.steps = 32; GEN.tempo = true; drawGen(); });
  console.log('  velours:', JSON.stringify(gv));
  check(gv.kick.includes(0) && !gv.kick.includes(8) && (gv.kick.includes(10) || gv.kick.includes(11)) && gv.bass && gv.claps === 4, 'GENERATORS: VELOURS on the drums alone: 2-step, the bass kept (' + JSON.stringify(gv) + ')');
  await tab('fm6'); await pg.click('#tab_fm6 .tools .btn >> nth=0'); await pg.waitForTimeout(1500); check(await pg.evaluate(() => !!F.img), 'FM6: the bank read'); await shot('fm6');
  /* 3.2: a .syx loaded with the bank not read yet: read first, the file's voices put in B1.. at once; saved; then on
   * the FM-1 a voice is a sound (2000 + k) that a track takes, and the editor names it */
  {
    const syx = Buffer.alloc(4104); syx.set([0xF0, 0x43, 0, 9, 0x20, 0]);
    for (let k = 0; k < 32; k++) { const b = 6 + 128 * k;
      for (let o = 0; o < 6; o++) syx.set([99, 60, 40, 60, 99, 90, 80, 0, 0, 0, 0, 0, 56, 0, o < 2 ? 99 : 70, (1 + o) << 1, 0], b + 17 * o);
      syx.set([99, 99, 99, 99, 50, 50, 50, 50, 31, 8, 0, 0, 0, 0, 0, 24], b + 102); syx.write(('E2E VC ' + (k + 1)).padEnd(10), b + 118, 'latin1'); }
    let cs = 0; for (let i = 6; i < 4102; i++) cs += syx[i]; syx[4102] = (128 - (cs & 127)) & 127; syx[4103] = 0xF7;
    require('fs').writeFileSync(OUT + '/e2e.syx', syx);
    await pg.evaluate(() => { F.img = null; F.used = 0; F.file = []; drawFm6(); });
    await pg.click('#tab_fm6 .tools .btn >> nth=1'); await pg.setInputFiles('#file', OUT + '/e2e.syx'); await pg.waitForTimeout(2500);
    check(await pg.evaluate(() => !!F.img && F.used === 0xFFFFFFFF && F.dirty && fName(4) === 'E2E VC 5'), 'FM6: a .syx placed in the empty bank at once'); await shot('fm6-syx');
    await pg.click('#tab_fm6 .tools .btn >> nth=2'); await pg.waitForTimeout(3000);
    check(await pg.evaluate(() => !F.dirty && F.src === 2), 'FM6: the bank saved');
    /* (2026-12-23) the backup holds your DX7 banks: that part alone given back after the bank was changed */
    const bb = await pg.evaluate(async () => { let got = null; const keep = window.save; window.save = x => { got = x; }; await backupAll(); window.save = keep; window.confirm = () => true;
      let o = 8, part = null; for (let i = 0; got && i < got[5]; i++) { const n = 6 + u32(got, o + 2); if (got[o] === 3 && got[o + 1] === 0) part = got.slice(o, o + n); o += n; } if (!part) return 'no bank in it';
      const was = await bankRead(0), other = was.slice(); other.set([88, 88, 88], 16 + 128 * 4 + 118); await bankWrite(0, other); const changed = (await bankRead(0))[16 + 128 * 4 + 118] === 88;
      await restoreAll(Uint8Array.from([0x53, 0x33, 0x42, 0x4B, 1, 1, 0, 0, ...part])); const now = await bankRead(0); return JSON.stringify([part.length - 6, was.length, changed && now.every((x, i) => x === was[i])]); });
    check(/^\[(\d+),\1,true\]$/.test(bb), 'PROJECTS: the backup holds the DX7 bank, given back the same (' + bb + ')');
    await pg.evaluate(() => live(10, 1, 2004 & 255, 2004 >> 8)); await pg.waitForTimeout(700);   /* (LoVE: the PAD track, FM6's) */
    check(await pg.evaluate(() => LV && (LV.t[1].preset & 0x7FFF) === 2004 && soundName(LV.t[1]) === 'E2E VC 5'), 'FM6: voice 5 on the PAD track, named (' + await pg.evaluate(() => LV && LV.t[1].preset + ' ' + soundName(LV.t[1])) + ')');
    pg.once('dialog', d => d.accept()); await pg.click('#tab_fm6 .tools .btn >> nth=4'); await pg.waitForTimeout(500);   /* (LoVE) HALO's factory bank, 32 voices */
    check(await pg.evaluate(() => F.used === 0xFFFFFFFF && F.dirty && fBankName() === 'HALO' && fName(0) === 'BASS    1'.trimEnd() && fName(31) === 'ACCORDEON'), 'FM6: HALO\'s factory bank in the bank (' + await pg.evaluate(() => fName(0) + '/' + fName(31)) + ')');
  }
  /* the language, the views */
  await pg.click('#b_lang'); await pg.waitForTimeout(300); check(await pg.$eval('#tabs button[data-t="sound"] span', e => e.textContent) === (await pg.evaluate(() => lang === 'fr' ? 'Son' : 'Sound')), 'FR / EN');
  await pg.click('#b_view'); await tab('live'); await shot('live-simple');
  await pg.evaluate(() => act(5, 0));
  check(!errors.length, 'no error in the page' + (errors.length ? ': ' + errors.slice(0, 5).join(' | ') : ''));
  tw.stdin.write('S lcd-end\nQ\n'); await new Promise(r => setTimeout(r, 500));
  await br.close(); tw.kill();
  console.log('editor e2e: ' + fails + ' failed'); process.exit(fails ? 1 : 0);
})().catch(e => { console.error(e); process.exit(2); });
