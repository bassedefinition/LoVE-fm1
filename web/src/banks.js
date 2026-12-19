/* Your DX7 banks (LoVE: 8, each named; B1-B32: DX7 voices), app/xbank.h, ED_BANK (LoVE: SLOOP 3's SYN kits gone). As in the editor
 * of 3.1.4, laid out again. (SLOOP's colour theme, ED_THEME, gone 2026-12-04: one charte) */
words({
  fm6: 'Your DX7 banks (8 banks of 32 voices)', bank: 'Bank', bname: 'Name', bnone: '(empty)', bhalo: 'HALO factory bank', bhaloq: 'Replace this bank\'s voices with the 32 of HALO\'s factory bank?', bhalook: 'HALO\'s factory bank (32 voices) in this bank. Now: Save the bank to the FM-1.', syn: 'Your SYN kits (SYN1-4)', bread: 'Read from the FM-1', bload: 'Load DX7 voices (.syx)', fsave: 'Save the bank to the FM-1',
  fsyx: 'Save as .syx', put: 'Into the slot selected', fillall: 'Fill the slots from the one selected', bempty: 'empty', bclear: 'Empty this slot',
  bhear: 'Hear it', bsrc: ['nothing yet', 'the factory\'s', 'yours'], ysrc: ['the defaults', 'the factory\'s', 'yours'], fsaved: 'Bank saved on the FM-1. There: turn PRESETS to the bank\'s category (its name; or SOUNDS, EDIT\'s last page): the voices by name.',
  bplaced: ' voices put in B1 and on. Now: Save the bank to the FM-1.', bmore: ' (The file has more voices than the 32 slots: the rest is in the list, to put by hand.)', bunsaved: '● not saved on the FM-1 yet',
  ysaved: 'SYN kits saved on the FM-1.', ysave: 'Save the kits to the FM-1', crush: 'crush', kitN: 'SYN', btracks: ' track(s) play it',
  fhelp: 'Choose one of your 8 banks and give it a name (10 letters): on the FM-1 it is a category of SOUNDS by that name. Load a .syx: into an empty bank its voices go to B1-B32 at once; then Save. On the FM-1 they are in SOUNDS (turn PRESETS, or EDIT\'s last page), in the bank\'s category, by name. Banks 2-8 take 4 KB each of the sample pool. Changes are heard at once on the tracks that play that slot (FM6, PTCH B1-B32); they stay only once saved. The factory bank is never written: saving makes your own.',
  yhelp: 'Each change is heard at once (the PULSE track on that SYN kit); ▶ plays the sound. They stay only once saved. The factory kits are never written.',
  nosyx: 'Not DX7 voices: a 32-voice bank (4104 bytes) or a single voice (163 bytes).', bgot: ' voices in the file', op: 'OP', voices: 'voices of the file',
}, {
  fm6: 'Tes banques DX7 (8 banques de 32 voix)', bank: 'Banque', bname: 'Nom', bnone: '(vide)', bhalo: 'Banque d\'usine HALO', bhaloq: 'Remplacer les voix de cette banque par les 32 de la banque d\'usine HALO ?', bhalook: 'Banque d\'usine HALO (32 voix) dans cette banque. Maintenant : Enregistrer la banque sur le FM-1.', syn: 'Tes kits SYN (SYN1-4)', bread: 'Lire depuis le FM-1', bload: 'Charger des voix DX7 (.syx)', fsave: 'Enregistrer la banque sur le FM-1',
  fsyx: 'Enregistrer en .syx', put: 'Dans la case choisie', fillall: 'Remplir les cases depuis celle choisie', bempty: 'vide', bclear: 'Vider cette case',
  bhear: 'Écouter', bsrc: ['rien encore', 'celle d\'usine', 'la tienne'], ysrc: ['ceux d\'origine', 'ceux d\'usine', 'les tiens'], fsaved: 'Banque enregistrée sur le FM-1. Là-bas : tourne PRESETS jusqu\'à sa catégorie (son nom ; ou SOUNDS, la dernière page d\'EDIT) : les voix par leur nom.',
  bplaced: ' voix mises en B1 et suivantes. Maintenant : Enregistrer la banque sur le FM-1.', bmore: ' (Le fichier a plus de voix que les 32 cases : le reste est dans la liste, à placer à la main.)', bunsaved: '● pas encore enregistrée sur le FM-1',
  ysaved: 'Kits SYN enregistrés sur le FM-1.', ysave: 'Enregistrer les kits sur le FM-1', crush: 'crush', kitN: 'SYN', btracks: ' piste(s) la jouent',
  fhelp: 'Choisis une de tes 8 banques et donne-lui un nom (10 lettres) : sur le FM-1 c\'est une catégorie de SOUNDS à ce nom. Charge un .syx : dans une banque vide ses voix vont en B1-B32 d\'un coup ; puis Enregistrer. Sur le FM-1 elles sont dans SOUNDS (tourne PRESETS, ou la dernière page d\'EDIT), dans la catégorie de la banque, par leur nom. Les banques 2 à 8 prennent 4 Ko chacune de la réserve des samples. Les changements s\'entendent tout de suite sur les pistes qui jouent cette case (FM6, PTCH B1-B32) ; ils restent une fois enregistrés. La banque d\'usine n\'est jamais écrite : enregistrer crée la tienne.',
  yhelp: 'Chaque changement s\'entend tout de suite (la piste PULSE sur ce kit SYN) ; ▶ joue le son. Ils restent une fois enregistrés. Les kits d\'usine ne sont jamais écrits.',
  nosyx: 'Pas des voix DX7 : une banque de 32 voix (4104 octets) ou une voix seule (163 octets).', bgot: ' voix dans le fichier', op: 'OP', voices: 'voix du fichier',
});
const L2 = L;
const XB = { FM6: 16 + 32 * 128 + 16, KIT: 4 + 16 * 22, SYN: 16 + 4 * (4 + 16 * 22) };   /* (LoVE: FM6 version 3, 32 voices (a whole DX7 bank), the bank's name after them) */
const FB_NBK = 8;
async function bankRead(which) {
  const len = XB.FM6, img = new Uint8Array(len);   /* (which: the bank, 0..7) */
  for (let off = 0; off < len;) { const b = await ask(14, [1, which, ...w16(off), ...w16(384)]); const m = b.length - 6; img.set(b.slice(6), off); off += m; if (!m) break; }
  return img;
}
/* an image with its header (app/xbank.h), written: begin, the bytes, end (the FM-1 answers once its sector is written) */
async function bankWrite(which, img) {
  img.set([0x53, 0x33, 0x46, 0x36, 3, 0, 32, 0], 0);   /* (which: the bank, 0..7) */
  img.set(w32(crc32(img.slice(16))), 12);
  await ask(14, [2, which, ...w16(img.length)]);
  for (let off = 0; off < img.length; off += 380) await ask(14, [3, which, ...w16(off), ...img.slice(off, off + 380)]);
  await ask(14, [4, which]);
}
/* ---- DX7 voices: the packed 128 bytes (VMEM) <-> their values */
const OPF = [['R1', 99], ['R2', 99], ['R3', 99], ['R4', 99], ['L1', 99], ['L2', 99], ['L3', 99], ['L4', 99], ['BP', 99], ['LD', 99], ['RD', 99], ['LC', 3], ['RC', 3],
  ['RS', 7], ['AMS', 3], ['KVS', 7], ['OUT', 99], ['MODE', 1], ['CRS', 31], ['FINE', 99], ['DET', 14]];
const GLF = [['ALG', 31], ['FB', 7], ['SYNC', 1], ['TRSP', 48], ['PR1', 99], ['PR2', 99], ['PR3', 99], ['PR4', 99], ['PL1', 99], ['PL2', 99], ['PL3', 99], ['PL4', 99],
  ['LSPD', 99], ['LDLY', 99], ['LPMD', 99], ['LAMD', 99], ['LSYNC', 1], ['LWAVE', 5], ['PMS', 7]];
function vUnpack(b) {   /* op 0 = OP1 (stored last) */
  const v = { op: [], g: {} };
  for (let k = 0; k < 6; k++) { const o = (5 - k) * 17, x = {};
    for (let i = 0; i < 4; i++) { x['R' + (i + 1)] = b[o + i]; x['L' + (i + 1)] = b[o + 4 + i]; }
    x.BP = b[o + 8]; x.LD = b[o + 9]; x.RD = b[o + 10]; x.LC = b[o + 11] & 3; x.RC = b[o + 11] >> 2 & 3; x.RS = b[o + 12] & 7; x.DET = b[o + 12] >> 3 & 15;
    x.AMS = b[o + 13] & 3; x.KVS = b[o + 13] >> 2 & 7; x.OUT = b[o + 14]; x.MODE = b[o + 15] & 1; x.CRS = b[o + 15] >> 1 & 31; x.FINE = b[o + 16]; v.op.push(x); }
  const g = v.g; for (let i = 0; i < 4; i++) { g['PR' + (i + 1)] = b[102 + i]; g['PL' + (i + 1)] = b[106 + i]; }
  g.ALG = b[110] & 31; g.FB = b[111] & 7; g.SYNC = b[111] >> 3 & 1; g.LSPD = b[112]; g.LDLY = b[113]; g.LPMD = b[114]; g.LAMD = b[115];
  g.LSYNC = b[116] & 1; g.LWAVE = b[116] >> 1 & 7; g.PMS = b[116] >> 4 & 7; g.TRSP = b[117];
  v.name = String.fromCharCode(...b.slice(118, 128)).replace(/[\x00-\x1f\x7f-\xff]/g, ' ').trimEnd();
  return v;
}
function vPack(v) {
  const b = new Uint8Array(128), c = (x, m) => Math.max(0, Math.min(m, x | 0));
  for (let k = 0; k < 6; k++) { const o = (5 - k) * 17, x = v.op[k];
    for (let i = 0; i < 4; i++) { b[o + i] = c(x['R' + (i + 1)], 99); b[o + 4 + i] = c(x['L' + (i + 1)], 99); }
    b[o + 8] = c(x.BP, 99); b[o + 9] = c(x.LD, 99); b[o + 10] = c(x.RD, 99); b[o + 11] = c(x.LC, 3) | c(x.RC, 3) << 2; b[o + 12] = c(x.RS, 7) | c(x.DET, 14) << 3;
    b[o + 13] = c(x.AMS, 3) | c(x.KVS, 7) << 2; b[o + 14] = c(x.OUT, 99); b[o + 15] = c(x.MODE, 1) | c(x.CRS, 31) << 1; b[o + 16] = c(x.FINE, 99); }
  const g = v.g; for (let i = 0; i < 4; i++) { b[102 + i] = c(g['PR' + (i + 1)], 99); b[106 + i] = c(g['PL' + (i + 1)], 99); }
  b[110] = c(g.ALG, 31); b[111] = c(g.FB, 7) | c(g.SYNC, 1) << 3; b[112] = c(g.LSPD, 99); b[113] = c(g.LDLY, 99); b[114] = c(g.LPMD, 99); b[115] = c(g.LAMD, 99);
  b[116] = c(g.LSYNC, 1) | c(g.LWAVE, 5) << 1 | c(g.PMS, 7) << 4; b[117] = c(g.TRSP, 48);
  const nm = (v.name || '').toUpperCase().padEnd(10).slice(0, 10); for (let i = 0; i < 10; i++) b[118 + i] = nm.charCodeAt(i) & 127;
  return b;
}
/* a single voice's 155 values (DX7 format 0) -> packed */
function vFrom155(u) {
  const v = { op: [], g: {} };
  for (let k = 0; k < 6; k++) { const o = (5 - k) * 21, x = {}; OPF.forEach(([n], i) => x[n] = u[o + i]); v.op.push(x); }
  ['PR1', 'PR2', 'PR3', 'PR4', 'PL1', 'PL2', 'PL3', 'PL4', 'ALG', 'FB', 'SYNC', 'LSPD', 'LDLY', 'LPMD', 'LAMD', 'LSYNC', 'LWAVE', 'PMS', 'TRSP'].forEach((n, i) => v.g[n] = u[126 + i]);
  v.name = String.fromCharCode(...u.slice(145, 155)); return vPack(v);
}
function syxVoices(d) {
  const out = [];
  for (let i = 0; i + 6 < d.length; i++) {
    if (d[i] !== 0xF0 || d[i + 1] !== 0x43) continue;
    if (d[i + 3] === 9 && d[i + 4] === 0x20 && d[i + 5] === 0 && i + 6 + 4096 <= d.length) { for (let k = 0; k < 32; k++) out.push(Uint8Array.from(d.slice(i + 6 + 128 * k, i + 6 + 128 * k + 128))); i += 4100; }
    else if (d[i + 3] === 0 && d[i + 4] === 1 && d[i + 5] === 0x1B && i + 6 + 155 <= d.length) { out.push(vFrom155(d.slice(i + 6, i + 161))); i += 160; }
  }
  return out;
}
function numIn(val, max, min, on) { const i = document.createElement('input'); i.type = 'number'; i.className = 'cell'; i.min = min; i.max = max; i.value = val; i.oninput = () => on(+i.value); return i; }
/* ---- the FM6 bank */
const F = { img: null, used: 0, sel: 0, file: [], src: 0, dirty: false, bank: 0, banks: [] };
const fNameAt = 16 + 32 * 128;
function fBankName() { return F.img ? String.fromCharCode(...F.img.slice(fNameAt, fNameAt + 10)).replace(/[\x00-\x1f\x7f-\xff]/g, ' ').trimEnd() : ''; }
function fBankLabel(b) { const x = F.banks[b]; return (x && x.name) || (b ? 'DX7 ' + (b + 1) : 'DX7'); }
const fVoice = k => F.img.subarray(16 + 128 * k, 144 + 128 * k);
function fName(k) { return (F.used >>> k) & 1 ? vUnpack(fVoice(k)).name || '?' : L('bempty'); }
let fTry = 0;
/* a sound numbered 2000 + k (bank 1) or (LoVE) 2300 + 32 (b - 1) + k (bank b + 1): the FM-1's SOUNDS */
function dxName(k) {
  let b = 0; if (k >= 300) { b = 1 + ((k - 300) >> 5); k = (k - 300) & 31; }
  return F.img && F.bank === b && (F.used >>> k) & 1 ? fName(k) : fBankLabel(b) + ' B' + (k + 1);
}
async function fRead() {
  const i = await ask(14, [0]); F.src = i[1]; F.banks = [];
  for (let b = 0; b < (i[7] || 1) && 8 + 16 * b + 16 <= i.length; b++) { const o = 8 + 16 * b; F.banks.push({ used: u32(i, o), on: i[o + 4], name: String.fromCharCode(...i.slice(o + 5, o + 15)).replace(/\x00.*$/, '').trimEnd() }); }
  F.img = await bankRead(F.bank); F.used = u32(F.img, 8) >>> 0; F.dirty = false;
}
function fChanged() { F.dirty = true; if (F.info) fInfo(); F.used = (F.used | 1 << F.sel) >>> 0; clearTimeout(fTry); fTry = setTimeout(() => ask(14, [6, F.sel, ...fVoice(F.sel), F.bank]).catch(fail), 120); drawFm6Slots(); }
function fInfo() { F.info.textContent = !F.img ? '' : F.dirty ? L('bunsaved') : L('bsrc')[F.src] || ''; F.info.style.color = F.dirty ? 'var(--acc)' : ''; }
function drawFm6() {
  const P = $('tab_fm6'); P.innerHTML = '';
  const c = card(P, L('fm6'), '', L('fhelp'), 'wide');
  const r = el('div', 'tools'); F.info = el('span', 'dim', ''); fInfo();
  const bs = button(L('fsave'), async () => { try { F.img.set(w32(F.used), 8); await bankWrite(F.bank, F.img); if (!F.bank) F.src = 2; F.dirty = false; await fRead(); drawFm6(); log(L('fsaved'), 'ok'); } catch (e) { fail(e); } }, 'pri');
  const bk = select(Array.from({ length: FB_NBK }, (_, b) => [b, L('bank') + ' ' + (b + 1) + ' · ' + (F.banks[b] && F.banks[b].on ? fBankLabel(b) : L('bnone'))]), F.bank);
  bk.onchange = async () => { F.bank = +bk.value; F.sel = 0; try { await fRead(); } catch (e) { fail(e); } drawFm6(); };
  const bn = el('input', 'txt'); bn.maxLength = 10; bn.placeholder = L('bname'); bn.value = fBankName(); bn.disabled = !F.img;
  bn.oninput = () => { const v = bn.value.toUpperCase().replace(/[^ -_]/g, ''); if (v !== bn.value) bn.value = v; F.img.fill(0, fNameAt, fNameAt + 16); for (let i = 0; i < v.length && i < 10; i++) F.img[fNameAt + i] = v.charCodeAt(i); F.dirty = true; fInfo(); };
  const bx = button(L('fsyx'), () => save(fm6Syx(), 'love-fm6-bank.syx')); bs.disabled = bx.disabled = !F.img;
  r.append(el('span', 'dim', L('bank')), bk, bn, button(L('bread'), async () => { try { await fRead(); drawFm6(); } catch (e) { fail(e); } }),
    button(L('bload'), () => pick(async d => {
      const v = syxVoices(d); if (!v.length) { log(L('nosyx'), 'bad'); return; }
      F.file = v;
      try { if (!F.img) await fRead(); } catch (e) { fail(e); return; }   /* (3.2: the bank as the FM-1 has it, read first: until then the file's voices had nowhere to go) */
      if (!F.used) {                                                      /* an empty bank: the file's voices in B1 and on, at once */
        const n = Math.min(32, v.length); for (let k = 0; k < n; k++) { fVoice(k).set(v[k]); F.used = (F.used | 1 << k) >>> 0; }
        F.dirty = true; log(n + L('bplaced') + (v.length > 32 ? L('bmore') : ''), 'ok');
      } else log(v.length + L('bgot'), 'ok');
      drawFm6();
    }, '.syx')), bs, bx, button(L('bhalo'), async () => {        /* (LoVE, Loup) 32 voices none of the FM-1's 128 has (web/src/halobank.js) */
      try { if (!F.img) await fRead(); } catch (e) { fail(e); return; }
      if (F.used && !confirm(L('bhaloq'))) return;
      const v = Uint8Array.from(atob(HALO_BANK.vmem), c => c.charCodeAt(0));
      for (let k = 0; k < 32; k++) fVoice(k).set(v.subarray(128 * k, 128 * k + 128));
      F.used = 0xFFFFFFFF; F.img.fill(0, fNameAt, fNameAt + 16); for (let i = 0; i < HALO_BANK.name.length; i++) F.img[fNameAt + i] = HALO_BANK.name.charCodeAt(i);
      F.dirty = true; log(L('bhalook'), 'ok'); drawFm6();
    }), F.info);
  c.appendChild(r);
  if (F.file.length) {
    const fr = el('div', 'tools'); const fs = select(F.file.map((b, i) => [i, (i + 1) + ' ' + vUnpack(b).name]), 0);
    fr.append(el('span', 'dim', L('voices')), fs, button(L('put'), () => { if (!F.img) return; fVoice(F.sel).set(F.file[+fs.value]); fChanged(); drawFm6Edit(); }, 'sm'),
      button(L('fillall'), () => { if (!F.img) return; let i = +fs.value; for (let k = F.sel; k < 32 && i < F.file.length; k++, i++) { fVoice(k).set(F.file[i]); F.used = (F.used | 1 << k) >>> 0; } F.dirty = true; fInfo(); drawFm6Slots(); drawFm6Edit(); }, 'sm'));
    c.appendChild(fr);
  }
  F.slots = el('div', 'slots'); F.edit = el('div'); F.edit.style.marginTop = '10px'; F.edit.style.overflowX = 'auto'; c.append(F.slots, F.edit);
  drawFm6Slots(); drawFm6Edit();
}
function drawFm6Slots() {
  const E = F.slots; if (!E || !F.img) return; E.innerHTML = '';
  for (let k = 0; k < 32; k++) { const d = el('div', 'slot' + (k === F.sel ? ' on' : '')); d.style.cursor = 'pointer'; const s = el('span', (F.used >>> k) & 1 ? '' : 'dim', fName(k));
    d.append(el('b', '', 'B' + (k + 1) + ' '), s); d.onclick = () => { F.sel = k; drawFm6Slots(); drawFm6Edit(); }; E.appendChild(d); }
}
function drawFm6Edit() {
  const E = F.edit; if (!E || !F.img) return; E.innerHTML = ''; const k = F.sel, used = (F.used >>> k) & 1;
  const v = used ? vUnpack(fVoice(k)) : null, row = el('div', 'row'); row.appendChild(el('b', '', 'B' + (k + 1)));
  if (used) {
    const nm = el('input', 'txt'); nm.maxLength = 10; nm.value = v.name; nm.oninput = () => { v.name = nm.value; fVoice(k).set(vPack(v)); fChanged(); };
    row.append(nm, button(L('bhear'), () => ask(14, [6, k, ...fVoice(k), F.bank]).then(b => log('B' + (k + 1) + ': ' + b[2] + L('btracks'))).catch(fail), 'sm'),
      button(L('bclear'), () => { F.used = (F.used & ~(1 << k)) >>> 0; fVoice(k).fill(0); F.dirty = true; fInfo(); drawFm6Slots(); drawFm6Edit(); }, 'sm red'));
  }
  E.appendChild(row); if (!used) return;
  const set = () => { fVoice(k).set(vPack(v)); fChanged(); };
  const g = el('div', 'knobs'); g.style.marginTop = '8px';
  for (const [n, m] of GLF) g.appendChild(knob({ label: n, min: n === 'ALG' ? 1 : 0, max: n === 'ALG' ? 32 : m, value: n === 'ALG' ? v.g[n] + 1 : v.g[n], onChange: x => { v.g[n] = n === 'ALG' ? x - 1 : x; set(); } }));
  E.appendChild(g);
  const tb = el('table', 'tb'); tb.style.marginTop = '8px'; const hr = el('tr'); hr.appendChild(el('th'));
  for (const [n] of OPF) hr.appendChild(el('th', 'dim', n)); tb.appendChild(hr);
  for (let o = 0; o < 6; o++) { const tr = el('tr'); tr.appendChild(el('th', '', L('op') + (o + 1)));
    for (const [n, m] of OPF) { const td = el('td'); td.appendChild(numIn(v.op[o][n], m, 0, x => { v.op[o][n] = clamp(x | 0, 0, m); set(); })); tr.appendChild(td); }
    tb.appendChild(tr); }
  E.appendChild(tb);
}
function initVoice() {
  return vPack({ op: Array.from({ length: 6 }, (_, o) => ({ R1: 99, R2: 99, R3: 99, R4: 99, L1: 99, L2: 99, L3: 99, L4: 0, BP: 39, LD: 0, RD: 0, LC: 0, RC: 0, RS: 0, AMS: 0, KVS: 0, OUT: o ? 0 : 99, MODE: 0, CRS: 1, FINE: 0, DET: 7 })),
    g: { ALG: 0, FB: 0, SYNC: 1, TRSP: 24, PR1: 99, PR2: 99, PR3: 99, PR4: 99, PL1: 50, PL2: 50, PL3: 50, PL4: 50, LSPD: 35, LDLY: 0, LPMD: 0, LAMD: 0, LSYNC: 1, LWAVE: 0, PMS: 3 }, name: 'INIT VOICE' });
}
function fm6Syx() {                                    /* a DX7 32-voice bank: B1-B32 (empty: the init voice) */
  const d = new Uint8Array(4104); d.set([0xF0, 0x43, 0, 9, 0x20, 0]);
  for (let k = 0; k < 32; k++) d.set((F.used >>> k) & 1 ? fVoice(k) : initVoice(), 6 + 128 * k);
  let s = 0; for (let i = 6; i < 4102; i++) s += d[i];
  d[4102] = (128 - (s & 127)) & 127; d[4103] = 0xF7; return d;
}
