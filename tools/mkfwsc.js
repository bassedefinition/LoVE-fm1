/* SPDX-License-Identifier: GPL-3.0-only
 * LoVE as a .fwsc package, for M-Flasher's "Install firmware (.fwsc)" in USB download mode (it keeps the unit's boot
 * area, m-bootloader, and erases nothing outside the package). The package the installer page serves to
 * m-bootloader's MIDI MODE (web/fwpkg.js buildPackage: header, one entry, flash.bin with LoVE's area at 0x4000,
 * encrypted with the chip key), with the identity marks M-VAVE's packages carry (m-bootloader docs/SPEC.md 5.6):
 * byte 47 of each of the first 20 blocks of 48 bytes is inserted, (identity char + i + 1) & 255, then 0x7D.
 * The key: 0x980F, every known FM-1's (SPEC 3.5); a unit with another one: M-Flasher's key check refuses it.
 *   node tools/mkfwsc.js build/fw/fw.area OUT.fwsc [IDENTITY] */
const fs = require('fs');
const { crc16, enc, buildPackage, checkPackage } = require('../web/fwpkg.js');
const [areaFile, out, ident = 'FM-1_015'] = process.argv.slice(2);
const KEY = 0x980F, BLOCKS = 20;
const area = fs.readFileSync(areaFile);
const p = buildPackage(area, KEY, null);
const bad = checkPackage(p, KEY); if (bad) { console.error('package check: ' + bad); process.exit(1); }
const img = p.pkg;
/* the marks: 47 bytes of the image, then the mark, 20 times; then the rest as it is */
const parts = [];
for (let i = 0; i < BLOCKS; i++) {
  parts.push(img.subarray(i * 47, (i + 1) * 47));
  parts.push(Uint8Array.of(i < ident.length ? (ident.charCodeAt(i) + i + 1) & 255 : 0x7D));
}
parts.push(img.subarray(BLOCKS * 47));
const fwsc = Buffer.concat(parts.map(x => Buffer.from(x)));
/* read back as SPEC 5.6 says a host does: the marks off (at least 20 blocks, on while the next mark is 7D), the
 * identity from them, then the header, the list, flash.bin and its CRC, LoVE's first record under the key */
function unwrap(f) {
  const kept = [], marks = []; let i = 0;
  for (; ; i++) { if (i >= BLOCKS && f[i * 48 + 47] !== 0x7D) break; kept.push(f.subarray(i * 48, i * 48 + 47)); marks.push(f[i * 48 + 47]); }
  let id = ''; for (let j = 0; j < marks.length && marks[j] !== 0x7D; j++) id += String.fromCharCode((marks[j] - j - 1) & 255);
  return { id, img: Buffer.concat([...kept.map(x => Buffer.from(x)), Buffer.from(f.subarray(i * 48))]) };
}
const u = unwrap(fwsc);
const ok = u.id === ident && Buffer.compare(u.img, Buffer.from(img)) === 0 && !checkPackage({ pkg: Uint8Array.from(u.img) }, KEY);   /* (a copy: a Buffer's slice is a view, and the check decrypts in place) */
const h = Uint8Array.from(u.img.subarray(0, 64)); enc(h, 0, 64, 0xFFFF);
const e = Uint8Array.from(u.img.subarray(64, 144)); enc(e, 0, 80, 0xFFFF);
const size = (e[12] | e[13] << 8 | e[14] << 16 | e[15] << 24) >>> 0;
if (!ok || size > 0x78000) { console.error('the .fwsc does not read back'); process.exit(1); }
fs.writeFileSync(out, fwsc);
console.log(`${out}: ${fwsc.length} bytes, identity ${u.id}, flash.bin ${size} bytes (flash 0x0..0x${size.toString(16)}, LoVE at 0x4000, `
  + `boot area left to the unit), list CRC ${(h[2] | h[3] << 8).toString(16).toUpperCase()}, key 0x${KEY.toString(16).toUpperCase()}`);
