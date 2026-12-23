/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) PROJECTS: the FM-1 keeps one project; the others live here, in this browser's library (IndexedDB), each
 * with its name, its date and what is in it (read from its bytes: app/project.c's format 18). From the FM-1 to the
 * library in one click, from the library to the FM-1 in one (the one there kept first, by itself, so nothing is lost),
 * files in and out (.s3p, several at once, dropped on the page), and a whole backup: the project, your sounds, your DX7
 * banks and your samples (.s3b; the samples: SAMPLE READ, protocol of fw/main.c). */
words({
  pjTitle: 'Projects', pjHelp: 'The FM-1 keeps one project. Keep as many as you like here, in this browser: ★ KEEP takes the one on the FM-1 (as it is now), → FM-1 puts one back on it (the one there is kept here first, so nothing is lost). Drop .s3p files anywhere on the page to add them. A backup (.s3b) holds everything: the project as it is now, your sounds, your DX7 banks and your samples; RESTORE writes back what it holds and leaves the rest.',
  pjOnFm1: 'On the FM-1', pjKeep: '★ Keep in my library', pjKeepName: 'its name', pjRead: 'Read', pjReading: 'reading the FM-1…', pjNothing: 'nothing saved on the FM-1 yet',
  pjLib: 'My library', pjSearch: 'search…', pjSort: ['newest first', 'by name', 'by tempo'], pjEmpty: 'Nothing here yet: ★ KEEP the FM-1\'s project, or drop .s3p files here.',
  pjSend: '→ FM-1', pjDup: 'duplicate', pjDel: 'delete', pjFile: '⇩ .s3p', pjImport: '⇧ Add files…', pjAll: '⇩ All as ZIP',
  pjSure: 'Put "{n}" on the FM-1? Its project now is kept first in your library ({a}).', pjSent: 'On the FM-1: {n}', pjKept: 'Kept: {n}', pjAuto: 'BEFORE {n}',
  pjDelSure: 'Delete "{n}" from this library? (the FM-1 is not touched)', pjDeleted: 'Deleted: {n}', pjUndo: 'undo', pjAdded: '{k} project(s) added', pjBad: 'Not a project: {f}',
  pjSame: 'on the FM-1', pjPats: 'patterns', pjNotes: 'notes', pjBars: 'bars of song', pjNoDb: 'This browser keeps nothing between visits here (private window?): save your projects as files.',
  pjBackup: 'Backup everything (.s3b)', pjRestore: 'Restore a backup…', pjBkWhat: '{p} · {s} sounds · {b} DX7 banks · {k} samples', pjSmp: 'sample ', pjBank: 'DX7 bank ',
  pjRename: 'click to rename', pjNoKeep: 'Nothing written: the project now on the FM-1 could not be read, so it could not be kept first. Try again.', pjMissing: 'NOT in this backup (could not be read): ', pjFull: 'This browser has no room left: save projects as files.'
}, {
  pjTitle: 'Projets', pjHelp: 'La FM-1 garde un projet. Garde-en autant que tu veux ici, dans ce navigateur : ★ GARDER prend celui de la FM-1 (tel qu\'il est maintenant), → FM-1 en remet un dessus (celui qui y était est d\'abord gardé ici, rien ne se perd). Dépose des fichiers .s3p n\'importe où sur la page pour les ajouter. Une sauvegarde (.s3b) garde tout : le projet tel qu\'il est maintenant, tes sons, tes banques DX7 et tes échantillons ; RESTAURER réécrit ce qu\'elle contient et laisse le reste.',
  pjOnFm1: 'Sur la FM-1', pjKeep: '★ Garder dans ma bibliothèque', pjKeepName: 'son nom', pjRead: 'Lire', pjReading: 'lecture de la FM-1…', pjNothing: 'rien de sauvé sur la FM-1 pour l\'instant',
  pjLib: 'Ma bibliothèque', pjSearch: 'chercher…', pjSort: ['les plus récents', 'par nom', 'par tempo'], pjEmpty: 'Rien encore : ★ GARDE le projet de la FM-1, ou dépose des fichiers .s3p ici.',
  pjSend: '→ FM-1', pjDup: 'dupliquer', pjDel: 'supprimer', pjFile: '⇩ .s3p', pjImport: '⇧ Ajouter des fichiers…', pjAll: '⇩ Tout en ZIP',
  pjSure: 'Mettre « {n} » sur la FM-1 ? Son projet actuel est d\'abord gardé dans ta bibliothèque ({a}).', pjSent: 'Sur la FM-1 : {n}', pjKept: 'Gardé : {n}', pjAuto: 'AVANT {n}',
  pjDelSure: 'Supprimer « {n} » de cette bibliothèque ? (la FM-1 n\'est pas touchée)', pjDeleted: 'Supprimé : {n}', pjUndo: 'annuler', pjAdded: '{k} projet(s) ajouté(s)', pjBad: 'Pas un projet : {f}',
  pjSame: 'sur la FM-1', pjPats: 'patterns', pjNotes: 'notes', pjBars: 'mesures de song', pjNoDb: 'Ce navigateur ne garde rien d\'une visite à l\'autre ici (fenêtre privée ?) : enregistre tes projets en fichiers.',
  pjBackup: 'Tout sauvegarder (.s3b)', pjRestore: 'Restaurer une sauvegarde…', pjBkWhat: '{p} · {s} sons · {b} banques DX7 · {k} échantillons', pjSmp: 'échantillon ', pjBank: 'banque DX7 ',
  pjRename: 'clique pour renommer', pjNoKeep: 'Rien d\'écrit : le projet actuel de la FM-1 n\'a pas pu être lu, donc pas gardé d\'abord. Réessaie.', pjMissing: 'PAS dans cette sauvegarde (illisible) : ', pjFull: 'Ce navigateur n\'a plus de place : enregistre tes projets en fichiers.'
});
/* ---------------------------------------------------------------- what a project holds (its bytes) */
const PJ_TRK = 4;                                         /* (seq.h SEQ_NTRK; the file has room for 8) */
function prjInfo(b) {
  if (!b || b.length < 9 || u32(b, 0) !== 0x4A504247) return null;   /* "GBPJ" */
  const dv = new DataView(b.buffer, b.byteOffset, b.byteLength), m = { ver: b[4], bpm: Math.round(dv.getFloat32(5, true) * 10) / 10, trk: [], pats: 0, notes: 0, bars: 0 };
  if (m.ver < 18) return m;                                /* (the details: format 18 and later: 19 adds DUCK, 20 GLUE, 21 COLOUR, at the end) */
  try {
    let o = 9;
    for (let t = 0; t < 8; t++) { const eng = b[o]; o += 4 + 48 * 4 + 16; if (t < PJ_TRK) m.trk.push({ eng, mute: b[o], pats: 0, notes: 0, steps: 0 }); o += 3; }
    const cnt = u16(b, o); o += 2;
    for (let i = 0; i < cnt; i++) {
      const t = b[o], steps = u16(b, o + 2), n = u16(b, o + 4), nl = b[o + 6], len = u16(b, o + 8); o += 10 + len + 3 * nl;
      if (o > b.length) return m;
      if (t < PJ_TRK && (n || nl)) { m.trk[t].pats++; m.trk[t].notes += n; m.trk[t].steps = Math.max(m.trk[t].steps, steps); m.pats++; m.notes += n; }
    }
    m.bars = u16(b, o + 2);
  } catch (e) {}
  return m;
}
const prjTrkName = t => (t === DRUM_T ? L('drums') : L('tnames')[t] || 'T' + (t + 1));
/* ---------------------------------------------------------------- the library (IndexedDB, else this visit only) */
const PJ = { db: null, mem: [], list: [], now: null, nowCrc: 0, nowAt: 0, q: '', sort: 0, sel: -1, undo: null, noDb: false };
function pjOpen() {
  if (PJ.db || PJ.noDb) return Promise.resolve(PJ.db);
  return new Promise(res => {
    try {
      const r = indexedDB.open('love-projects', 1);
      r.onupgradeneeded = () => r.result.createObjectStore('p', { keyPath: 'id', autoIncrement: true });
      r.onsuccess = () => { PJ.db = r.result; res(PJ.db); };
      r.onerror = () => { PJ.noDb = true; res(null); };
    } catch (e) { PJ.noDb = true; res(null); }
  });
}
function pjTx(mode, fn) {
  return pjOpen().then(db => new Promise((res, rej) => {
    if (!db) { res(fn(null)); return; }
    const tx = db.transaction('p', mode), st = tx.objectStore('p'); let out; const q = fn(st);
    if (q) q.onsuccess = () => { out = q.result; };
    tx.oncomplete = () => res(out); tx.onerror = tx.onabort = () => rej(tx.error && tx.error.name === 'QuotaExceededError' ? new Error(L('pjFull')) : tx.error || new Error('IndexedDB'));   /* (no room left: it ends by abort) */
  }));
}
async function pjAll() {
  const got = await pjTx('readonly', st => (st ? st.getAll() : null));
  PJ.list = (got || PJ.mem).map(p => ({ ...p, info: prjInfo(p.bytes) }));
  return PJ.list;
}
async function pjPut(p) {
  const rec = { name: (p.name || 'PROJECT').slice(0, 40), at: p.at || Date.now(), bytes: p.bytes, crc: crc32(p.bytes) };
  if (p.id !== undefined) rec.id = p.id;
  if (PJ.noDb || !(await pjOpen())) { if (rec.id === undefined) rec.id = Date.now() + Math.random(); PJ.mem = PJ.mem.filter(x => x.id !== rec.id).concat([rec]); return rec.id; }
  return pjTx('readwrite', st => st.put(rec));
}
async function pjDelete(id) { if (PJ.noDb || !PJ.db) { PJ.mem = PJ.mem.filter(x => x.id !== id); return; } await pjTx('readwrite', st => st.delete(id)); }
/* ---------------------------------------------------------------- with the FM-1 */
async function pjReadNow() {                              /* the project as it is now (kind 2), its summary */
  PJ.now = null; PJ.nowCrc = 0;
  try { const b = await retryBusy(() => fileRead(2, 0), 80); PJ.now = b; PJ.nowCrc = crc32(b); PJ.nowAt = Date.now(); } catch (e) { if (e.message !== L('err')[3]) fail(e); }
  return PJ.now;
}
/* the FM-1's project kept in the library before another is written over it (not twice the same): if it can't be, nothing is written */
async function pjKeepFirst(name) {
  const cur = await pjReadNow(); if (!cur) throw new Error(L('pjNoKeep'));
  if (!(await pjAll()).some(x => x.crc === crc32(cur))) await pjPut({ name, bytes: cur });
}
const pjStamp = t => { const d = new Date(t), p = v => String(v).padStart(2, '0'); return d.getFullYear() + '-' + p(d.getMonth() + 1) + '-' + p(d.getDate()) + ' ' + p(d.getHours()) + ':' + p(d.getMinutes()); };
async function pjKeep(name) {
  const b = await pjReadNow(); if (!b) { log(L('pjNothing'), 'bad'); return; }
  await pjPut({ name: name || 'PROJECT ' + pjStamp(Date.now()), bytes: b });
  log(L('pjKept').replace('{n}', name), 'ok'); await drawProjects();
}
async function pjSend(p) {
  const auto = L('pjAuto').replace('{n}', p.name).slice(0, 40);
  if (!confirm(L('pjSure').replace('{n}', p.name).replace('{a}', auto))) return;
  liveBusy++;
  try {
    await pjKeepFirst(auto);                              /* (the one there first: nothing lost) */
    await fileWrite(0, 0, p.bytes); await retryBusy(() => refreshInfo(), 80);
    PJ.now = p.bytes; PJ.nowCrc = crc32(p.bytes);
    log(L('pjSent').replace('{n}', p.name), 'ok');
  } catch (e) { fail(e); } finally { liveBusy--; }
  await drawProjects();
}
async function pjAddFiles(files) {
  let k = 0;
  for (const f of files) {
    const b = new Uint8Array(await f.arrayBuffer());
    if (/\.zip$/i.test(f.name)) { for (const z of await zipIn(b)) if (prjInfo(z.data)) { await pjPut({ name: z.name.split('/').pop().replace(/\.s3p$/i, ''), bytes: z.data }); k++; } continue; }
    if (/\.s3b$/i.test(f.name)) { await restoreAll(b); continue; }
    if (!prjInfo(b)) { log(L('pjBad').replace('{f}', f.name), 'bad'); continue; }
    await pjPut({ name: f.name.replace(/\.s3p$/i, ''), at: f.lastModified || Date.now(), bytes: b }); k++;
  }
  if (k) log(L('pjAdded').replace('{k}', k), 'ok');
  await drawProjects();
}
const pjFileName = p => (p.name || 'project').toLowerCase().replace(/[^a-z0-9àâçéèêëîïôûùüÿñæœ_-]+/gi, '-').replace(/^-+|-+$/g, '') + '.s3p';
/* ---------------------------------------------------------------- the page */
function pjBars(info) {                                    /* each track a bar: its patterns (blocks), its notes (height) */
  const w = el('div', ''); w.style.cssText = 'display:flex;gap:3px;align-items:flex-end;height:26px;min-width:84px';
  const most = Math.max(1, ...(info && info.trk.length ? info.trk.map(t => t.notes) : [1]));
  for (let t = 0; t < PJ_TRK; t++) {
    const x = info && info.trk[t], d = el('div', ''), h = x && x.notes ? 6 + Math.round(20 * x.notes / most) : 3;
    d.style.cssText = 'width:18px;border-radius:2px;height:' + h + 'px;background:' + TCOL[t] + ';opacity:' + (x && x.notes ? (x.mute ? 0.45 : 1) : 0.25);
    d.title = prjTrkName(t) + (x ? ' · ' + x.pats + ' ' + L('pjPats') + ' · ' + x.notes + ' ' + L('pjNotes') : '');
    w.appendChild(d);
  }
  return w;
}
function pjSummary(info) {
  if (!info) return '';
  const a = [info.bpm.toFixed(info.bpm % 1 ? 1 : 0) + ' BPM'];
  if (info.trk.length) a.push(info.pats + ' ' + L('pjPats'), info.notes + ' ' + L('pjNotes'));
  if (info.bars) a.push(info.bars + ' ' + L('pjBars'));
  return a.join(' · ');
}
async function drawProjects() {
  const P = $('tab_projects'); if (!P) return; P.innerHTML = '';
  await pjAll();
  const c = card(P, L('pjTitle'), '', L('pjHelp'), 'wide');
  if (PJ.noDb) c.appendChild(el('div', 'warn', L('pjNoDb')));
  /* on the FM-1 */
  const top = el('div', 'pgroup'); top.style.cssText = 'display:flex;gap:14px;align-items:center;flex-wrap:wrap;padding:10px 12px;margin-bottom:12px';
  const ni = PJ.now ? prjInfo(PJ.now) : null, same = PJ.now ? PJ.list.find(x => x.crc === PJ.nowCrc) : null;
  const tl = el('div', ''); tl.append(el('b', '', L('pjOnFm1')), el('br'), el('span', 'dim', PJ.now ? pjSummary(ni) + (same ? ' · ★ ' + same.name : '') : info && !(info.used & 1) ? L('pjNothing') : '—'));
  top.append(tl, pjBars(ni));
  const nm = el('input', 'txt'); nm.placeholder = L('pjKeepName'); nm.maxLength = 40; nm.style.width = '180px'; nm.value = '';
  const kb = button(L('pjKeep'), async () => { kb.disabled = true; try { await pjKeep(nm.value.trim() || 'PROJECT ' + pjStamp(Date.now())); } finally { kb.disabled = false; } }, 'pri');
  const rb = button(L('pjRead'), async () => { rb.textContent = L('pjReading'); await pjReadNow(); drawProjects(); }, 'sm');
  kb.disabled = rb.disabled = !info;
  const sp = el('div', 'row'); sp.style.marginLeft = 'auto'; sp.append(nm, kb, rb); top.appendChild(sp);
  c.appendChild(top);
  /* the library */
  const bar = el('div', 'tools');
  const q = el('input', 'txt'); q.placeholder = L('pjSearch'); q.value = PJ.q; q.style.width = '160px'; q.oninput = () => { PJ.q = q.value; drawRows(); };
  const fi = el('input'); fi.type = 'file'; fi.multiple = true; fi.accept = '.s3p,.zip,.s3b'; fi.style.display = 'none'; fi.onchange = () => pjAddFiles([...fi.files]);
  const zb = button(L('pjAll'), () => { if (PJ.list.length) save(zipOut(PJ.list.map(p => ({ name: 'love-projects/' + pjFileName(p), data: p.bytes }))), 'love-projects-' + new Date().toISOString().slice(0, 10) + '.zip', 'application/zip'); }, 'sm');
  zb.disabled = !PJ.list.length;
  bar.append(el('b', '', L('pjLib') + ' (' + PJ.list.length + ')'), q, select(L('pjSort').map((t, i) => [i, t]), PJ.sort, v => { PJ.sort = +v; drawRows(); }),
    button(L('pjImport'), () => { fi.value = ''; fi.click(); }, 'sm'), fi, zb);
  c.appendChild(bar);
  const rows = el('div', ''); rows.style.cssText = 'display:flex;flex-direction:column;gap:4px;margin-top:6px'; c.appendChild(rows);
  function drawRows() {
    rows.innerHTML = '';
    const s = PJ.q.trim().toLowerCase();
    let l = PJ.list.filter(p => !s || p.name.toLowerCase().includes(s));
    l.sort(PJ.sort === 1 ? (a, b) => a.name.localeCompare(b.name) : PJ.sort === 2 ? (a, b) => ((a.info && a.info.bpm) || 0) - ((b.info && b.info.bpm) || 0) : (a, b) => b.at - a.at);
    if (!l.length) { const e = el('div', 'dim', PJ.list.length ? '—' : L('pjEmpty')); e.style.padding = '18px 4px'; rows.appendChild(e); return; }
    for (const p of l) {
      const on = PJ.now && p.crc === PJ.nowCrc, r = el('div', 'pgroup');
      r.style.cssText = 'display:flex;gap:12px;align-items:center;flex-wrap:wrap;padding:6px 10px' + (on ? ';border-color:var(--acc)' : '');
      const n = el('b', '', p.name); n.title = L('pjRename'); n.style.cssText = 'cursor:text;min-width:140px';
      n.onclick = () => { const i = el('input', 'txt'); i.value = p.name; i.maxLength = 40; i.style.width = '200px'; n.replaceWith(i); i.focus(); i.select();
        const done = async ok => { if (ok && i.value.trim() && i.value.trim() !== p.name) { p.name = i.value.trim(); await pjPut(p); } drawProjects(); };
        i.onkeydown = e => { if (e.key === 'Enter') done(true); if (e.key === 'Escape') done(false); }; i.onblur = () => done(true); };
      const meta = el('div', ''); meta.style.cssText = 'display:flex;flex-direction:column;min-width:220px;flex:1';
      meta.append(n, el('span', 'dim', pjStamp(p.at) + ' · ' + pjSummary(p.info) + ' · ' + Math.ceil(p.bytes.length / 1024) + ' KB' + (on ? ' · ' + L('pjSame') : '')));
      meta.lastChild.style.fontSize = '12px';
      const acts = el('div', 'row');
      const send = button(L('pjSend'), () => pjSend(p), on ? 'sm' : 'sm pri'); send.disabled = !info;
      acts.append(send, button(L('pjFile'), () => save(p.bytes, pjFileName(p)), 'sm'),
        button(L('pjDup'), async () => { await pjPut({ name: (p.name + ' 2').slice(0, 40), bytes: p.bytes.slice() }); drawProjects(); }, 'sm'),
        button(L('pjDel'), async () => {
          if (!confirm(L('pjDelSure').replace('{n}', p.name))) return;
          await pjDelete(p.id); PJ.undo = p; await drawProjects();
          const u = button(L('pjUndo'), async () => { if (PJ.undo) { const x = PJ.undo; PJ.undo = null; await pjPut(x); drawProjects(); } }, 'sm');
          log(L('pjDeleted').replace('{n}', p.name), 'ok'); const t = $('tab_projects').querySelector('.tools'); if (t) t.appendChild(u);
        }, 'sm red'));
      r.append(meta, pjBars(p.info), acts); rows.appendChild(r);
    }
  }
  drawRows();
  /* the whole backup */
  const bk = el('div', 'tools'); bk.style.marginTop = '14px';
  bk.append(button(L('pjBackup'), backupAll, 'sm'), button(L('pjRestore'), () => pick(restoreAll, '.s3b'), 'sm'));
  c.appendChild(bk);
  if (!P.dataset.drop) {                                   /* files dropped anywhere on the page */
    P.dataset.drop = 1;
    P.addEventListener('dragover', e => { e.preventDefault(); P.style.outline = '2px dashed var(--acc)'; });   /* (elsewhere on the page: main.js) */
    P.addEventListener('dragleave', e => { if (e.target === P) P.style.outline = ''; });
    P.addEventListener('drop', e => { e.preventDefault(); P.style.outline = ''; if (e.dataTransfer.files.length) pjAddFiles([...e.dataTransfer.files]); });
  }
  if (info && !PJ.now && !PJ.reading) { PJ.reading = true; pjReadNow().then(() => { PJ.reading = false; if (PJ.now) drawProjects(); }); }
}
/* ---------------------------------------------------------------- a backup: "S3BK", 1, its count; then each: kind (0
 * the project, 1 your sounds, 2 a sample slot (LoVE): its header and data, 3 a DX7 bank of yours), place, length (u32),
 * the bytes */
async function smpRead(k) {
  let off = 0, total = 1; const parts = [];
  while (off < total) { const b = await retryBusy(() => ask(ED.SAMPLE, [5, k, ...w32(off), ...w16(384)]), 80); total = u32(b, 6); const d = b.slice(10); if (!d.length) break; parts.push(d); off += d.length; }
  const out = new Uint8Array(off); let o = 0; for (const d of parts) { out.set(d, o); o += d.length; } return out;
}
async function backupAll() {
  if (!info) return;
  liveBusy++;
  try {
    const parts = [], miss = [];                          /* (what is there and could not be read: said, never passed over) */
    const part = async (k, s, name, read) => { log(name + '…'); try { parts.push([k, s, await retryBusy(read, 80)]); } catch (e) { if (e.message !== L('err')[3]) miss.push(name); } };   /* ("nothing there": nothing to keep) */
    await part(0, 0, L('oneP'), () => fileRead(2, 0));     /* (the project as it is now, saved or not) */
    await part(1, 0, L('libTitle'), () => fileRead(1, 0));
    try { const i = await retryBusy(() => ask(14, [0]), 80);   /* (the banks as the FM-1 lists them: banks.js fRead) */
      for (let b = 0; b < (i[7] || 1) && 8 + 16 * b + 16 <= i.length; b++) if (b ? i[8 + 16 * b + 4] : i[1] === 2) await part(3, b, L('pjBank') + (b + 1), () => bankRead(b));
    } catch (e) { miss.push(L('tab_fm6')); }
    await readPool(); if (!POOL.ok) miss.push(L('tab_samples'));
    if (POOL.ok && !POOL.old) for (let k = 0; k < POOL.slots.length; k++) if (POOL.slots[k].nz) await part(2, k, L('pjSmp') + slotLabel(k), () => smpRead(k));
    let n = 8; for (const p of parts) n += 6 + p[2].length;
    const f = new Uint8Array(n); f.set([0x53, 0x33, 0x42, 0x4B, 1, parts.length, 0, 0]); let o = 8;
    for (const [k, s, d] of parts) { f.set([k, s, ...w32(d.length)], o); f.set(d, o + 6); o += 6 + d.length; }
    const name = 'love-backup-' + new Date().toISOString().slice(0, 10) + '.s3b'; save(f, name);
    log(L('bkDone') + name + ' (' + L('pjBkWhat').replace('{p}', parts.some(p => !p[0]) ? L('oneP') : '—').replace('{s}', parts.some(p => p[0] === 1) ? '✓' : '—').replace('{b}', parts.filter(p => p[0] === 3).length).replace('{k}', parts.filter(p => p[0] === 2).length) + ')', 'ok');
    if (miss.length) log(L('pjMissing') + miss.join(', '), 'bad');
  } catch (e) { fail(e); } finally { liveBusy--; }
}
async function restoreAll(f) {
  if (f.length < 8 || f[0] !== 0x53 || f[1] !== 0x33 || f[2] !== 0x42 || f[3] !== 0x4B) { log(L('bkBad'), 'bad'); return; }
  const parts = []; let o = 8; for (let i = 0; i < f[5] && o + 6 <= f.length; i++) { const len = u32(f, o + 2); parts.push([f[o], f[o + 1], f.slice(o + 6, o + 6 + len)]); o += 6 + len; }
  const projs = parts.filter(p => p[0] === 0);
  if (projs.length > 1) {                                 /* (3.3.5) a backup of the 8 places: one of them goes on the FM-1, all into the library */
    for (const p of projs) if (prjInfo(p[2])) await pjPut({ name: 'BACKUP ' + (p[1] + 1), bytes: p[2] });
    const list = projs.map(p => p[1] + 1).join(', '), a = prompt(L('oldBk').replace('{n}', projs.length).replace('{list}', list), String(projs[projs.length - 1][1] + 1));
    const keep = projs.find(p => String(p[1] + 1) === String(a || '').trim()); if (!keep) { drawProjects(); return; }
    for (let i = parts.length - 1; i >= 0; i--) if (parts[i][0] === 0 && parts[i] !== keep) parts.splice(i, 1);
  }
  if (!confirm(L('sureBk'))) return;
  liveBusy++;
  try {
    if (parts.some(p => p[0] === 0)) await pjKeepFirst(L('pjAuto').replace('{n}', 'BACKUP'));
    for (const [k, s, d] of parts) {
      if (k === 2) { if (d.length > 512) { await sendSlot(s, d.slice(0, 480), d.slice(512)); log(L('restored') + L('pjSmp') + 'U' + (s + 1), 'ok'); } continue; }
      if (k === 3) { if (d.length === XB.FM6) { await retryBusy(() => bankWrite(s, d), 80); log(L('restored') + L('pjBank') + (s + 1), 'ok'); } continue; }
      if (k > 1) continue;
      await fileWrite(k, k ? s : 0, d); log(L('restored') + (k ? L('libTitle') : L('oneP')), 'ok');
    }
    await retryBusy(() => refreshInfo()); await retryBusy(() => readNames()); await readPool();
  } catch (e) { fail(e); } finally { liveBusy--; }
  PJ.now = null; drawProjects();
}
