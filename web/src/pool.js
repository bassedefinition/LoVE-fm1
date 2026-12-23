/* SPDX-License-Identifier: GPL-3.0-only
 * (LoVE) the sample pool (app/pool.h): 24 slots in the FM-1's flash, each as long as its sample, in two rooms (288 KB
 * and 84 KB). SAMPLE 0 tells the pool and each slot: its zones, name, data, place, the most it may take, where it is.
 * A slot is sent as BEGIN (its whole size: the FM-1 finds it a place), DATA, END (the header). Shared by the samples,
 * the kit maker and the library. */
words({
  poolTitle: 'Sample memory', poolFree: '{f} KB free of {t} KB (about {s} s at 22 kHz) · the longest place: {l} KB ({ls} s)', poolOld: 'This FM-1\'s firmware has only 4 sample slots: install LoVE for the pool of 24.',
  poolFull: 'Not enough room in one place: {n} KB wanted, {l} KB at most for this slot. Empty a slot, or shorten the sound.',
  poolHint: 'Each bar is a slot, as long as its sample. Click one to choose it.', poolMost: 'up to {m} KB here ({ms} s)',
  poolBanks: 'Your DX7 banks take {b} KB of it.', poolTidy: 'MOVE THE BANKS UP', poolTidyTip: 'Writes your DX7 banks 2-8 again: each goes to the very end of the memory, the big room stays whole for your samples.', poolTidied: 'DX7 banks moved to the end of the memory.'
}, {
  poolTitle: 'Mémoire des échantillons', poolFree: '{f} Ko libres sur {t} Ko (environ {s} s à 22 kHz) · la plus grande place : {l} Ko ({ls} s)', poolOld: 'Le firmware de cette FM-1 n\'a que 4 cases de samples : installe LoVE pour le pool de 24.',
  poolFull: 'Pas assez de place d\'un seul tenant : {n} Ko demandés, {l} Ko au plus pour cette case. Vide une case, ou raccourcis le son.',
  poolHint: 'Chaque barre est une case, aussi longue que son échantillon. Clique pour la choisir.', poolMost: 'jusqu\'à {m} Ko ici ({ms} s)',
  poolBanks: 'Tes banques DX7 en prennent {b} Ko.', poolTidy: 'RANGER LES BANQUES', poolTidyTip: 'Réécrit tes banques DX7 2 à 8 : chacune va tout au bout de la mémoire, la grande zone reste entière pour tes échantillons.', poolTidied: 'Banques DX7 rangées au bout de la mémoire.'
});
/* KB of the pool as seconds of sound: IMA ADPCM, 4 bits a sample, at 22.05 kHz */
const poolSec = kb => Math.floor(kb * 2048 / 22050);
const POOL_N = 24, POOL_ROOMS = [[0, 288], [288, 372]], POOL_COL = 'var(--t1)';   /* (KB from the pool's start: app/pool.c) */
const POOL = { ok: false, old: false, total: 0, free: 0, largest: 0, slots: [] };
const slotLabel = k => { const s = POOL.slots[k]; return s && s.nz && s.name ? s.name : 'U' + (k + 1); };
async function readPool() {
  try {
    const b = await ask(ED.SAMPLE, [0]), n = b[1];
    POOL.slots = [];
    if (b[2]) {                                            /* (SLOOP: 4 slots of b[2] KB each, where they are) */
      POOL.old = true; POOL.total = n * b[2]; POOL.free = 0; POOL.largest = b[2];
      for (let i = 0; i < n; i++) { const o = 3 + 11 * i; POOL.slots.push({ nz: b[o], name: str(b, o + 1, 8), kb: u16(b, o + 9), place: b[2], most: b[2], at: i * b[2] }); POOL.free += b[o] ? 0 : b[2]; }
    } else {
      POOL.old = false; POOL.total = u16(b, 3); POOL.free = u16(b, 5); POOL.largest = u16(b, 7);
      for (let i = 0; i < n; i++) { const o = 9 + 17 * i; POOL.slots.push({ nz: b[o], name: str(b, o + 1, 8), kb: u16(b, o + 9), place: u16(b, o + 11), most: u16(b, o + 13), at: u16(b, o + 15) * 4 }); }
    }
    POOL.ok = true;
  } catch (e) { POOL.ok = false; }
  return POOL;
}
/* the most a sample may take in slot k, its header included (bytes) */
const slotRoom = k => (POOL.slots[k] ? POOL.slots[k].most * 1024 : 0);
/* the first empty slot (else the current one) */
const firstEmpty = cur => { const i = POOL.slots.findIndex(s => !s.nz); return i >= 0 ? i : cur; };
/* a slot to the FM-1: its header (480 bytes) and its data; prog(fraction) while it goes */
async function sendSlot(k, h, data, prog) {
  const total = 512 + data.length;
  if (POOL.ok && !POOL.old && total > slotRoom(k)) throw new Error(L('poolFull').replace('{n}', Math.ceil(total / 1024)).replace('{l}', POOL.slots[k].most));
  await retryBusy(() => ask(ED.SAMPLE, POOL.old ? [1, k] : [1, k, ...w32(total)]), 80);
  for (let off = 0; off < data.length; off += 384) { await ask(ED.SAMPLE, [2, k, ...w32(off), ...data.slice(off, off + 384)]); if (prog) prog(off / data.length); }
  await ask(ED.SAMPLE, [3, k, ...h]);
}
/* (LoVE) your DX7 banks 2..8 written again: the FM-1 puts each as high as it goes (app/pool.c), so they leave the
 * samples' big room whole */
async function poolTidy() {
  const i = await ask(14, [0]);
  for (let b = 1; b < (i[7] || 1) && 8 + 16 * b + 16 <= i.length; b++) if (i[8 + 16 * b + 4]) { const img = await retryBusy(() => bankRead(b), 80); await retryBusy(() => bankWrite(b, img), 80); }
}
/* the pool drawn: the two rooms, each slot a bar where it is (its data dark in its place), the free room; onPick(k) */
function poolMap(sel, onPick) {
  const w = el('div', 'poolmap');
  const head = el('div', 'row'); head.append(el('b', '', L('poolTitle')));
  if (POOL.ok) head.append(el('span', 'dim', POOL.old ? L('poolOld') : L('poolFree').replace('{f}', POOL.free).replace('{t}', POOL.total).replace('{l}', POOL.largest).replace('{s}', poolSec(POOL.free)).replace('{ls}', poolSec(POOL.largest))));
  const bkb = POOL.ok && !POOL.old ? POOL.total - POOL.free - POOL.slots.reduce((a, s) => a + s.place, 0) : 0;   /* (LoVE) what no sample slot holds: the DX7 banks */
  if (bkb > 0) head.append(el('span', 'dim', ' ' + L('poolBanks').replace('{b}', bkb)), button(L('poolTidy'), async () => { try { await poolTidy(); log(L('poolTidied'), 'ok'); } catch (e) { fail(e); } await readPool(); if (onPick) onPick(sel); }, 'sm', L('poolTidyTip')));
  w.appendChild(head);
  if (!POOL.ok || POOL.old) return w;
  const bar = el('div', ''); bar.style.cssText = 'display:flex;gap:6px;margin:6px 0 2px;height:34px';
  for (const [a, b] of POOL_ROOMS) {
    const room = el('div', ''); room.style.cssText = 'position:relative;flex:' + (b - a) + ' 1 0;background:var(--bg2);border:1px solid var(--line);border-radius:6px;overflow:hidden';
    POOL.slots.forEach((s, k) => {
      if (!s.place || s.at < a || s.at >= b) return;
      const d = el('div', ''); d.title = slotLabel(k) + ' · U' + (k + 1) + ' · ' + s.kb + ' / ' + s.place + ' KB';
      d.style.cssText = 'position:absolute;top:2px;bottom:2px;cursor:pointer;border-radius:3px;overflow:hidden;font-size:10px;line-height:30px;padding-left:3px;white-space:nowrap;color:#fff;' +
        'left:' + ((s.at - a) / (b - a) * 100) + '%;width:calc(' + (s.place / (b - a) * 100) + '% - 2px);background:' + (k === sel ? '#fff' : POOL_COL) + (k === sel ? ';color:#0A0A0C' : '');
      d.textContent = s.place >= 12 ? slotLabel(k) : '';
      d.onclick = () => onPick && onPick(k);
      room.appendChild(d);
    });
    bar.appendChild(room);
  }
  w.appendChild(bar);
  w.appendChild(el('div', 'dim', L('poolHint'))); w.lastChild.style.fontSize = '11px';
  return w;
}
/* the 24 slots to choose from: name, size, the most it may take */
function slotGrid(sel, onPick) {
  const g = el('div', 'slots'); g.style.cssText = 'display:grid;grid-template-columns:repeat(auto-fill,minmax(128px,1fr));gap:6px;margin-top:6px';
  for (let k = 0; k < (POOL.slots.length || POOL_N); k++) {
    const s = POOL.slots[k], d = el('div', 'slot' + (k === sel ? ' on' : '')); d.style.cursor = 'pointer';
    d.append(el('b', '', 'U' + (k + 1) + ' '), el('span', s && s.nz ? '' : 'dim', s && s.nz ? s.name : L('emptySlot')), el('br'),
      el('span', 'dim', s && s.nz ? s.kb + ' KB · ' + s.nz + L('zones') : s && k === sel ? L('poolMost').replace('{m}', s.most).replace('{ms}', poolSec(s.most)) : ''));   /* (an empty slot: its room only when chosen, the same for all) */
    d.lastChild.style.fontSize = '11px';
    d.onclick = () => onPick(k); if (s && s.nz && typeof renameSlot === 'function') { d.ondblclick = () => renameSlot(k); d.title = L('onRen'); } g.appendChild(d);   /* (double-click: rename) */
  }
  return g;
}
