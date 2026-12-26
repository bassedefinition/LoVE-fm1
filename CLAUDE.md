# LoVE (FM-1 custom firmware) — quick map

Non-commercial fork of SLOOP 3 for the M-VAVE FM-1. 4 tracks: DUST (sampler/slice, track 1), HALO (pads, FM6/DX7),
ACID (303 bass), PULSE (LXR drums). Owner: Loup (reply in French). Beta phase: read only what the task needs.

## Map
- `fw/main.c` UI pages/buttons/knobs (page enum, GRP_* groups, views and handlers). `fw/build.sh` builds the firmware.
- `app/` project save/load (`project.c`, format PVERSION), splash/visualisers (`vis.c`), gfx/fonts.
- `engine/` sound engines: owned by the engine thread, do not edit here.
- `engine/cymbal.c` PULSE's hats and cymbals (WAVE METAL, BRONZE, CRASH, RIDE); `cymbal_shapes.h` = their bands' levels and decays.
- `seq/` sequencer, `core/` shared DSP, `hal/fm1/` hardware (USB name "FM-1 LoVE").
- `host/twin.c` + `host/twin.sh` PC twin: scenario screenshots of the real UI.
- `web/` editor + installer (`web/src/*.js`, built by `tools/mkeditor.py`); `web/fwpkg.js` package format.
- `tools/mkfwsc.js` .fwsc for M-Flasher; `tools/mkimage.py` restore image; `tools/mkfont.py` fonts.
- `docs/manual/controls.py` = button→page→knob map (source of truth for the manual).
- `docs/manual/midi.py` = CC map + MiniLab 3 sheet: the manual's annexes C, D and PDFs of their own (keep in step with `app/midi.c`).
- HALO's ADSR (ENV; SP_X0 X1 X2 SP_REL; ENV 2 KNOB 3 = its switch, SP_H_OFF): real times laid over the DX7 sound's own envelopes, 0 (REL 60) = the sound's own:
  `engine/fm6.c` lay_adsr / fm6_adsr_pic, `fw/main.c` halo_k halo_pic halo_put; `pic_of` = the picture a value is in, a
  controller's controls shown over it by `surf_view`; twins `haloadsr`, `halomute`; an open envelope page stays one on another track.
- HALO's 168 sounds are locked: `build/fm6_lock check` (in `make test`) names any that moved by 0.5 dB; `make fm6lock` rewrites
  `tests/fm6_lock.txt`, only for a change of sound Loup wants. A note struck again starts its operators together (`fm6_again`).
- HALO's two split keyboards, two modes that share no setting and no page (Loup, 2026-12-24): OMNI (SEL held + OCT+; black keys =
  chords, white keys = the chord's notes, HALO's DX7 sounds) and SPLIT (SEL held + OCT−; bass left, melody right). `app/harmony.c` (notes,
  names, `BANK[]` = OMNI's 65 fixed progressions of ten chords, none twice (Loup; `OMNI_BTN`, a 25-key keyboard's black keys, the FM-1's 11th silent), 33 by style in SEL's key, 32 by mode (`scale`: MAJ DOR PHRY LYD MIX MIN LOC, over SEL's ROOT whatever SCALE), then USER, the only one written on (`omni_ch`, OMNI 3 COPY), kept in `GROUP[]` (KNOB 1 GROUP, KNOB 2 BANK; a new bank goes in one); `om[]` bytes OMV_*, SPV_*, saved), the OMNI block in `fw/main.c` (`om_*`; `au` = AUTO plays
  the progression, `cq` = HALO's clip has the chords), `graph_chords` / `graph_split` in `app/ui.c`; twins `omni`, `omnisplit`, `omniauto`,
  `omnihear` (wavs: OMNI_BANK=1..66).
- OMNI's HARP (Loup, 2026-12-26), the white keys' own arpeggiator, ARP's first pages while OMNI is on (`PG_HARP`..3; OMV_H* in `om[]`): `app/harp.c` = its modes,
  rhythms, VARY, on the chord's strings by number (never a note), portable; `H`, `harp_*` in `fw/main.c` = keys, clock. Always the black keys' chord (`harp_chord`: a wrong
  note ends, struck again); a note plays a tick after its place so AUTO's or the clip's chord is there first; LOCK ON = the tempo's grid, OFF = from the key. Twins `omniharp`, `harphear` (HARP_EX=1..12).
- FX > DIST (each track's: `dist_block` in `engine/sound.c`, its types the `DST[]` table; amount SP_DIST, the rest `gb_track.dst_*`) and FX > CHORUS (shared:
  `chorus_block` in `engine/master.c`, `cho_taps` = its types; `fxv[]`), pages `fx_view` / `fx_turn` in `fw/main.c`; twin `fxpages`. What is worked out once a
  block calls `gb_exp2 gb_dbx gb_sin1` (one copy, saves the RAM slot), not the inline `gb_exp2f`.
- HALO plays 12 notes (GB_FM6_POLY), the split keyboards' low part (GB_OWN_LOW) taken last. Whose place a new note takes: one rule for a
  track's limit, the whole's and the load guard, `least_missed` in `engine/sound.c` (as heard, held before released, the bass kept); how it goes:
  `to_tail_soft`; the guard: `snd_guard`; tests: `voices_test`. The FM-1's CPU is the limit, not the RAM (`snd_shed`).

## Commands
- Firmware: `EDITOR_E2E=0 INSTALLER_E2E=0 sh fw/build.sh <toolchain bin>` → `build/fw/fw.area`, `build/fw/LoVE.fwsc`.
- Unit tests: `make test`. Twin: `make build/twin` then `./build/twin <scenario> <existing dir> - 1` (.ppm);
  full suite `make twin` (~5 min).
- Editor: `python3 tools/mkeditor.py web/editor.html && node tests/editor_e2e.js web/editor.html build/e2e`.

## Rules
- Flash: the whole map is in `app/store.h` (firmware to 0x70000, project, samples, sounds, banks). 5.4 KB free for the firmware (after HARP, 2026-12-26:
  0x6BF00 - 0x120 - size of build/fw/app.bin): check size after firmware changes.
- RAM (2026-12-24, the delay in 12 bits: engine.h `dl_write`): slot 2 KB free (2026-12-26), low 4.1 KB, boot 0.2 KB (`llvm-readelf -S build/fw/ram.elf`). Patterns' events live in
  one pool (seq_t.evp, 4096 events / 1024 locks): write past p->n only after seq_room(); copy patterns with seq_pat_assign.
- MIDI in: channels 11-14 = a controller's LoVE programs (track follows, taken softly from the first step: `soft_take`, values on screen: `surf_say`), 15 = pads
  (`surf_note`; an empty clip or scene is never launched from there; a pad's force: `snd_punch_hit`), channel 1 by TRS = the keys on the chosen track (`surf_keys`), CC 106-109 = STOP PLAY REC TAP, 114 (112 with Shift) = the MiniLab's big knob: SELECT (with Shift PRESETS); one CC per value whatever the controller: `midi_cc_place` (app/midi.h). Twins `surf`, `surfsafe`;
  after any CC change: `midimap`, its output through `tools/midimap.py` (every CC on every channel against docs/manual/midi.py).
- Changing saved state = bump PVERSION in `app/project.c`. Beta: a clean firmware first, no code kept for old projects or samples
  (Loup, 2026-12-23); say so before a beta that loses them.
- Any UI page/knob rename: update `docs/manual/controls.py` and the twin walks.
- Colours: DUST #33A0FF, HALO #9152FF, ACID #F05CFF, PULSE #FFA24A, LoVE rose #FF4FB0. Font Barlow Condensed Bold.
- No SLOOP branding left in UI, names or files (facts about SLOOP history may stay).

## UI sheet (screen 240x240, app/ui.c; Loup's rules)
- Show what the sound does, never a value twice: filter curve / envelope drawn as one 2 px stroke over a faint fill
  (`graph_drums` + `stroke2`, fed by `v->shape_kind/a/b/c`; set in fw/main.c `dk_shape` and the ACID block). The heart only
  on pages with no picture. Minimal, ergonomic, deep sound design; no decoration without information.
- One accent per screen = the track's colour (`tcol(v)`); values C_HI, the knob being turned WHITE. HOME: chosen track
  `litc` (brighter), others 1/5 fill, 3/5 text.
- Text is placed by the top of its capitals: `ts` font_s caps 13 px from y+2, `tm` font_m 17 px from y, `tl` font_l 24 px
  from y+3. Centre in a box: caps_top = box_y + (h - cap) / 2. Measure pixels on twin shots, don't guess.
- Labels: upper case, ≤6 chars, words a player says (no code names), French/English never mixed on one screen.
- Pages by button: EDIT = engine pages (DUST SET/TONE/PLAY…, HALO, ACID 303 · MORE · FILTER · VOICE · VOICE 2 · SOUNDS);
  HALO: ENV = ADSR, MOTION, ENV DEST; PULSE: SEQ = GRID PATTERN SWING; EDIT = SOUND SOURCE HIT MIX; SEL = KIT, KIT 2; LFO = FILTER; ENV = AMP;
  ARP = ROLL; no LFO/SEL synth pages
  on PULSE (`pg_shown`). Full map: docs/manual/controls.py.
- Agents: `.claude/agents/design-lead.md` (UI review before shipping), `sound-engineer.md` (engine, run by the engine thread).

## Shipping a beta
- Bump `VERSION` in fw/main.c ("0.9 B5.N", shown on SYSTEM), build, copy `build/fw/LoVE.fwsc` to
  /mnt/project-files/beta/LoVE-beta5.N.fwsc and web/editor.html to editeur-LoVE-beta5.N.html; tell the manual thread
  what changed on screen. Loup flashes with M-Flasher. Merge green PRs without asking (standing go-ahead).
