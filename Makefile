# The PC side: tests and the twin (the FM-1 build comes with hal/fm1)
CC ?= cc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -Wno-unused-parameter -ffp-contract=off
.DEFAULT_GOAL := test
ENGINE = engine/sound.c engine/fx.c engine/master.c engine/common.c engine/drum.c engine/cymbal.c engine/fm6.c engine/fm6_patches.c engine/sample.c engine/slice.c engine/slice_scan.c engine/trackfx.c engine/texture.c engine/engines.c engine/acid.c engine/bass303.c build/liblxr.a
# (LoVE) the LXR engine (engine/lxr: the LXR firmware by Erica Synths via Tack), with its own flags: Tack's FM-1 shim
# (fm1_prefix.h: double is float; shim/math.h: fastmath), so the PC computes the device's samples
LXRSRC = $(sort $(wildcard engine/lxr/Src/*.c engine/lxr/Src/*/*.c engine/lxr/Src/*/*/*.c)) engine/lxr/tack/lxr_core.c \
         engine/lxr/love_lxr.c engine/lxr/fxstub.c engine/lxr/fxbus.c engine/lxr/stubs.c
LXRFLAGS = -O2 -std=gnu11 -DPLAT_HOST -include engine/lxr/shim/fm1_prefix.h -Iengine/lxr -Iengine/lxr/shim -Iengine/lxr/tack -Iengine/lxr/Inc -Iengine \
           -DNUM_PATTERN=16 -DREAL_FS=44100.f -fsingle-precision-constant -fcommon -ffp-contract=off -w
build/liblxr.a: $(LXRSRC) engine/lxr/love_lxr.h
	mkdir -p build/lxr && for f in $(LXRSRC); do $(CC) $(LXRFLAGS) -c $$f -o build/lxr/$$(echo $$f | tr / _).o || exit 1; done && ar rcs $@ build/lxr/*.o
.PHONY: test clean levels fm6lock fuzz twin denorm fonts
test: build/sound_test build/seq_test build/store_test build/harmony_test build/gen_test build/arp_test build/level_tool build/midi_test build/ui_shots build/pads_test build/pad_levels build/pool_test build/fm6_lock
	./build/sound_test
	./build/seq_test
	./build/store_test
	./build/harmony_test
	./build/gen_test
	./build/arp_test
	./build/level_tool check
	./build/midi_test
	./build/pads_test
	./build/pad_levels check
	./build/fm6_lock check
	mkdir -p build/shots && ./build/ui_shots
	./build/pool_test
	python3 tools/chartecheck.py
build/pool_test: tests/pool_test.c app/pool.c app/pool.h app/store.c app/store.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/pool_test.c app/pool.c app/store.c
build/fm6_lock: tests/fm6_lock.c app/love_pads.c app/love_pads.h app/presets.c app/preset_data.c $(ENGINE)
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/fm6_lock.c app/love_pads.c app/presets.c app/preset_data.c $(ENGINE) -lm
fm6lock: build/fm6_lock     # HALO's sounds as they are now, the reference again (only when a change of sound is wanted)
	./build/fm6_lock
build/pad_levels: tests/pad_levels.c app/love_pads.c app/love_pads.h $(ENGINE)
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/pad_levels.c app/love_pads.c $(ENGINE) -lm
build/pads_test: tests/pads_test.c app/love_pads.c app/love_pads.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/pads_test.c app/love_pads.c
build/harmony_test: tests/harmony_test.c app/harmony.c app/harmony.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/harmony_test.c app/harmony.c
build/level_tool: tests/level_tool.c app/presets.c app/preset_data.c app/presets.h $(ENGINE)
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/level_tool.c app/presets.c app/preset_data.c $(ENGINE) -lm
levels: build/level_tool
	./build/level_tool && python3 tools/mkpresets.py app/preset_data.c
build/midi_test: tests/midi_test.c app/midi.c app/midi.h app/edproto.c app/edproto.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/midi_test.c app/midi.c app/edproto.c
build/arp_test: tests/arp_test.c app/arp.c app/arp.h app/harp.c app/harp.h app/harmony.c app/harmony.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/arp_test.c app/arp.c app/harp.c app/harmony.c
build/ui_shots: tests/ui_shots.c app/ui.c app/ui.h app/gfx.c app/gfx.h app/fonts.c app/vis.c app/vis.h app/harmony.c app/harmony.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/ui_shots.c app/ui.c app/gfx.c app/vis.c app/fonts.c app/harmony.c engine/common.c -lm
fonts:                  # the screen's fonts again (app/fonts.c, from Barlow Condensed Bold: tools/mkfont.py)
	python3 tools/mkfont.py app/fonts.c
build/store_test: tests/store_test.c app/harmony.c app/harmony.h app/store.c app/store.h app/project.c app/project.h app/psound.c app/psound.h app/xbank.c app/xbank.h app/usersnd.c app/usersnd.h app/presets.c app/preset_data.c seq/seq.c $(ENGINE)
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/store_test.c app/store.c app/project.c app/harmony.c app/psound.c app/xbank.c app/usersnd.c app/presets.c app/preset_data.c seq/seq.c $(ENGINE) -lm
seq/grids_map.h: tools/gen_grids.py assets/grids/resources.cc
	python3 tools/gen_grids.py $@
build/gen_test: tests/gen_test.c seq/gen.c seq/gen.h seq/grids_map.h seq/seq.c seq/seq.h app/harmony.c app/harmony.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/gen_test.c seq/gen.c seq/seq.c app/harmony.c -lm
build/seq_test: tests/seq_test.c seq/seq.c seq/seq.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/seq_test.c seq/seq.c -lm
build/sound_test: tests/sound_test.c $(ENGINE) engine/engine.h core/gb.h
	mkdir -p build && $(CC) $(CFLAGS) -o $@ tests/sound_test.c $(ENGINE) -lm
# the denormal hunt (3.1.8): every sound, every effect, their tails, the FPU trapping on a denormal (x86-64)
denorm: build/denorm_test
	./build/denorm_test 12 | tail -3
build/denorm_test: tests/denorm_test.c app/presets.c app/preset_data.c $(ENGINE)
	mkdir -p build && gcc -O2 -g -no-pie -std=gnu11 -w -ffp-contract=off -o $@ tests/denorm_test.c app/presets.c app/preset_data.c $(ENGINE) -lm
# the readers of what comes from outside, fed damaged inputs, under the sanitizers (gcc: its ASan runtime is here)
FUZZSRC = tests/fuzz.c app/pool.c app/project.c app/psound.c app/presets.c app/preset_data.c app/legacyflash.c app/usersnd.c app/xbank.c app/edproto.c app/store.c seq/seq.c $(ENGINE)
fuzz: build/fuzz
	ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 ./build/fuzz 3000
build/fuzz: $(FUZZSRC)
	mkdir -p build && gcc -O1 -g -std=c11 -Wall -Wextra -Wno-unused-parameter -ffp-contract=off -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer -o $@ $(FUZZSRC) -lm
# the PC twin: fw/main.c itself on a simulated FM-1 (host/), its scenarios (host/twin.sh), under the sanitizers
TWINSRC = host/twin.c host/hal.c app/pool.c app/project.c app/psound.c app/presets.c app/preset_data.c app/legacyflash.c app/usersnd.c app/xbank.c app/edproto.c app/store.c app/ui.c app/gfx.c app/vis.c app/fonts.c app/harmony.c app/midi.c app/arp.c app/harp.c app/engdesc.c app/love_pads.c seq/seq.c $(ENGINE)
twin: build/twin build/fw/fw.area
	sh host/twin.sh 60 "1 2"
# (3.4.1) the window's code (fw/ram.ld .xtext: these files whole, and main.c's COLD, store.c's XT) in the twin's
# section tw_xt, every call into it seen (-finstrument-functions): one while the window is off stops the twin
# (host/hal.c), as it would freeze the FM-1 (3.4.0: CPU OVERLOAD said during a save)
TWINWIN = app/harp.c app/ui.c app/gfx.c app/fonts.c app/presets.c app/preset_data.c app/engdesc.c app/project.c app/harmony.c app/legacyflash.c app/usersnd.c app/xbank.c app/vis.c engine/slice_scan.c
TWFLAGS = -DHOST -O1 -g -std=gnu11 -w -ffp-contract=off -fno-reorder-functions -fsanitize=address,undefined -fno-omit-frame-pointer -pthread
build/twin: $(TWINSRC) fw/main.c host/twin.h
	mkdir -p build/twobj && for f in $(TWINWIN); do o=build/twobj/$$(echo $$f | tr / _).o; gcc $(TWFLAGS) -finstrument-functions -c $$f -o $$o && objcopy --rename-section .text=tw_xt $$o || exit 1; done
	gcc $(TWFLAGS) -finstrument-functions -finstrument-functions-exclude-file-list=engine/,seq/,core/,host/hal.c,app/midi.c,app/arp.c,app/edproto.c,app/psound.c -o $@ $(filter-out $(TWINWIN),$(TWINSRC)) $(foreach f,$(TWINWIN),build/twobj/$(subst /,_,$(f)).o) -lm
clean:
	rm -rf build
