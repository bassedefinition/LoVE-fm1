# LoVE (FM-1 custom firmware) — quick map

Non-commercial fork of SLOOP 3 for the M-VAVE FM-1. 4 tracks: DUST (sampler/slice, track 1), HALO (pads, FM6/DX7),
ACID (303 bass), PULSE (LXR drums). Owner: Loup (reply in French). Beta phase: read only what the task needs.

## Map
- `fw/main.c` UI pages/buttons/knobs (page enum, GRP_* groups, views and handlers). `fw/build.sh` builds the firmware.
- `app/` project save/load (`project.c`, format PVERSION), splash/visualisers (`vis.c`), gfx/fonts.
- `engine/` sound engines: owned by the engine thread, do not edit here.
- `seq/` sequencer, `core/` shared DSP, `hal/fm1/` hardware (USB name "FM-1 LoVE").
- `host/twin.c` + `host/twin.sh` PC twin: scenario screenshots of the real UI.
- `web/` editor + installer (`web/src/*.js`, built by `tools/mkeditor.py`); `web/fwpkg.js` package format.
- `tools/mkfwsc.js` .fwsc for M-Flasher; `tools/mkimage.py` restore image; `tools/mkfont.py` fonts.
- `docs/manual/controls.py` = button→page→knob map (source of truth for the manual).

## Commands
- Firmware: `EDITOR_E2E=0 INSTALLER_E2E=0 sh fw/build.sh <toolchain bin>` → `build/fw/fw.area`, `build/fw/LoVE.fwsc`.
- Unit tests: `make test`. Twin: `make build/twin` then `./build/twin <scenario> <existing dir> - 1` (.ppm);
  full suite `make twin` (~5 min).
- Editor: `python3 tools/mkeditor.py web/editor.html && node tests/editor_e2e.js web/editor.html build/e2e`.

## Rules
- Flash is tight (~4 KB free): check size after firmware changes.
- Changing saved state = bump PVERSION in `app/project.c`, keep older loads working.
- Any UI page/knob rename: update `docs/manual/controls.py` and the twin walks.
- Colours: DUST #3D7BFF, HALO #22D39B, ACID #FFD21F, PULSE #FF5A36, LoVE rose #FF4FB0. Font Barlow Condensed Bold.
- No SLOOP branding left in UI, names or files (facts about SLOOP history may stay).
