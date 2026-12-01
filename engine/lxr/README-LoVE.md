# The drum engine: where it comes from, and what LoVE changed

LoVE's drum track plays a modified copy of the LXR drum synthesiser's sound engine. LoVE is not made by, approved by or
affiliated with Erica Synths or Sonic Potions, and this is not official Erica Synths firmware. It is offered free, for
non-commercial use, under the licences in this folder.

- **Origin.** The LXR firmware, Copyright (C) 2012-2026 Erica Synths (GPL-3.0-only with the section 7 terms in
  [NOTICE.md](NOTICE.md); the parts from Sonic Potions: [LICENSES/SonicPotions-LXR.txt](LICENSES/SonicPotions-LXR.txt)),
  as ported to the M-VAVE FM-1 by Tack (github.com/oikoaudio/tack, commit 277abd9472f7d01b47c84d1b34de525a3624abc4).
- **Taken from Tack:** `Inc/`, `Src/` (the sound engine's sources only: no effects, MIDI, menus, sequencer or presets
  code), `tack/` (lxr_core, kit_mutate, lfo_speed) and `shim/` (Tack's FM-1 build shim).
- **Added by LoVE (modified version, 2026):** `love_lxr.[ch]` (the bridge to LoVE's drum track: one voice rendered at
  a time, silent voices skipped), `stubs.c`, `fxstub.c`, `fxbus.c` (the parts of the device firmware the engine expects,
  as no-ops), `kits/` and `kits.c` (four kits: two of Tack's, two walked from them with Tack's kit_mutate),
  `tools/mklxrkits.py`; the engine's sources are built with Tack's shim, its wavetables read from the FM-1's flash.
- **Names.** LoVE's kits are named X-INIT, X-BUD, X-BLOOM, X-BUD2 and X-BLOOM2; the names "LXR", "LXR-02" and
  "Erica Synths" are used only to say where this code comes from.
