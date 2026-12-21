#!/bin/sh
# Build the firmware for flash: build/fw/fw.area, the plain application area the installer page encrypts and
# installs through m-bootloader's MIDI mode.   fw/build.sh [LLVM_BIN]
set -eu
TC=${1:-${PI32V2_LLVM:-toolchain/bin}}
O=build/fw; rm -rf $O; mkdir -p $O/o
CF="${BOOT_DIAG:+-DBOOT_DIAG} -mcpu=ac791n -O2 -ffreestanding -fno-builtin -ffunction-sections -fdata-sections -Wall -Wextra -Wno-unused-parameter"
for f in engine/sound.c engine/fx.c engine/common.c engine/drum.c engine/fm6.c engine/sample.c engine/trackfx.c engine/texture.c engine/engines.c engine/acid.c engine/bass303.c core/libc.c hal/fm1/audio.c; do
  "$TC/clang" $CF -c $f -o $O/o/$(basename $f .c).o
done
# the interface and the projects: small rather than fast (they run between audio blocks, with time to spare); the
# master bus too (its loops run once a block, on the mix: not per voice); the hardware's drivers
for f in engine/fm6_patches.c hal/fm1/irq.c hal/fm1/board.c hal/fm1/cpu1.c hal/fm1/adc.c hal/fm1/panel.c hal/fm1/flash.c hal/fm1/uart.c hal/fm1/sys.c \
         engine/master.c app/harmony.c app/psound.c fw/main.c; do
  "$TC/clang" $(echo "$CF" | sed 's/-O2/-Os/') -c $f -o $O/o/$(basename $f .c).o
done
# what runs seldom, or once a screen: the smallest (3.1.6: the room for the visualiser; LoVE 2026-12-19/20: store arp midi slice seq, the
# room the ACID release fade and SAT took; 2026-12-21: the USB driver, 56 B)
for f in engine/slice_scan.c engine/slice.c seq/seq.c app/store.c app/arp.c app/midi.c app/pool.c app/fonts.c app/presets.c app/preset_data.c app/legacyflash.c app/usersnd.c \
         app/xbank.c app/engdesc.c app/project.c app/gfx.c app/vis.c app/ui.c app/edproto.c app/love_pads.c hal/fm1/usb.c; do
  "$TC/clang" $(echo "$CF" | sed 's/-O2/-Oz/') -c $f -o $O/o/$(basename $f .c).o
done
# (LoVE) the LXR engine (engine/lxr: the LXR firmware by Erica Synths, via Tack) with Tack's FM-1 flags: its shim
# (fm1_prefix.h: double is float, literals too; shim/math.h: fastmath), the files as they are; in RAM with the audio.
# Its MIDI, menu, preset and parameter files (a knob turned, a hit's values, a kit loaded: not the samples) the smallest.
LX="-mcpu=ac791n -O2 -ffreestanding -fno-builtin -ffunction-sections -fdata-sections -include engine/lxr/shim/fm1_prefix.h -Iengine/lxr -Iengine/lxr/shim
    -Iengine/lxr/tack -Iengine/lxr/Inc -Iengine -DNUM_PATTERN=16 -DREAL_FS=44100.f -Xclang -cl-single-precision-constant -Wno-everything
    -Werror=implicit-function-declaration -Werror=implicit-int"
for f in $(ls engine/lxr/Src/*.c engine/lxr/Src/*/*.c engine/lxr/Src/*/*/*.c 2>/dev/null) engine/lxr/tack/lxr_core.c \
         engine/lxr/love_lxr.c engine/lxr/fxstub.c engine/lxr/fxbus.c engine/lxr/stubs.c; do
  "$TC/clang" $LX $(case $f in */MIDI/*|*/menu/*|*/Preset/*|*/Parameters.c|*/lxr_core.c) echo -Oz;; esac) -c $f -o $O/o/lxr_$(echo $f | tr / _ | sed 's/^engine_lxr_//; s/\.c$//').o
done
"$TC/clang" -mcpu=ac791n -c hal/fm1/ramapp_start.S -o $O/o/start.o
"$TC/clang" -mcpu=ac791n -c hal/fm1/cpu1_entry.S -o $O/o/cpu1_entry.o
"$TC/clang" -mcpu=ac791n -c hal/fm1/irq.S -o $O/o/irq_s.o
RT=$(dirname "$TC")/lib/clang/23/lib/pi32v2/libclang_rt.builtins.a
# the firmware itself, linked for RAM as the RAM apps
# (LoVE 2026-12-21, flash: +780 B, the code unchanged) --icf=safe folds identical functions whose address is never taken;
# -O2 lets a string share the tail of a longer one
"$TC/ld.lld" -T fw/ram.ld --gc-sections --icf=safe -O2 -o $O/ram.elf $O/o/*.o "$RT"
"$TC/llvm-objcopy" -O binary --only-section=.entry --only-section=.text --only-section=.data $O/ram.elf $O/ram.bin
"$TC/llvm-objcopy" -O binary --only-section=.xtext $O/ram.elf $O/xcode.bin
# the entry's own words (hal/fm1/ramapp_start.S) on a word: a word stored off it faults at the very start (3.0)
"$TC/llvm-nm" $O/ram.elf | python3 -c "import sys; a=[int(l.split()[0],16) for l in sys.stdin if l.split()[-1]=='__caller_sp']; sys.exit('__caller_sp is not on a word' if not a or a[0]%4 else 0)"
# the flash window's rule: nothing that runs while a save has it off may be in it, or read it
python3 tools/xipcheck.py $O/ram.elf "$TC"
# (3.4.1) the stacks' worst case against their room (the main stack, the interrupts', the second core's)
python3 tools/stackcheck.py $O/ram.elf "$TC" > $O/stack.txt || { cat $O/stack.txt; exit 1; }
# app.bin: the XIP stub and the RAM image after it, packed (3.2: tools/lz4pack.py, unpacked by fw/unpack.c at the start;
# tests/unpack_test.c runs that same code on the PC over this very image, and over damaged ones)
python3 tools/lz4pack.py $O/ram.bin $O/ram.pk
cc -O1 -g -std=c11 -Wall -Wextra -fsanitize=address,undefined -fno-sanitize-recover=undefined -o build/unpack_test tests/unpack_test.c
ASAN_OPTIONS=detect_leaks=0 ./build/unpack_test $O/ram.pk $O/ram.bin
"$TC/clang" -mcpu=ac791n -Os -ffreestanding -fno-builtin -Wall -Wextra -c fw/unpack.c -o $O/unpack.o
test -z "$("$TC/llvm-nm" -u $O/unpack.o)" || { echo "fw/unpack.c calls something"; exit 1; }
# BOOT_DIAG: the sum of the RAM image's words, which the stub checks its copy against (fw/xip.S)
XS=""
[ -n "${BOOT_DIAG:-}" ] && XS="-DXSUM=$(python3 -c "
import struct; b=open('$O/ram.bin','rb').read(); b+=bytes(-len(b)%4); print(hex(sum(struct.unpack('<%dI'%(len(b)//4),b))&0xFFFFFFFF))")"
"$TC/clang" -mcpu=ac791n ${BOOT_DIAG:+-DBOOT_DIAG} -DPACKED -DPAYLOAD="\"$O/ram.pk\"" -DXCODE="\"$O/xcode.bin\"" -c fw/xip.S -o $O/xip.o
"$TC/ld.lld" -T fw/xip.ld -o $O/app.elf $O/xip.o $O/unpack.o
"$TC/llvm-objcopy" -O binary $O/app.elf $O/app.bin
# the area: the firmware, then the sample bank at flash 0x63000 (fw/main.c SMP_BANK_AT; 0x65000 in 5.38, 0x6B000 in 5.36, 0x63800 before, 0x62000 until 2026-12-04, 0x60000 until 2026-12-03; 0x49400 in 3.4.2) (assets/samples.bin, tools/mklovebank.py); the projects
# begin at 0x7A000 (app/store.h): the area, from 0x4000, must end before
python3 tools/mkfw.py $O/app.bin $O/fw.area assets/samples-none.bin   # (LoVE, Loup 2026-12-20: no factory samples, DUST plays yours; assets/samples.bin stays for the tests)
test $(wc -c < $O/fw.area) -le $((0x78000 - 0x4000)) || { echo "the area would run into your FM6 bank and SYN kits (0x78000, app/xbank.h)"; exit 1; }
"$TC/llvm-size" $O/ram.elf | tail -1
# the installer page: through m-bootloader's MIDI MODE only (3.3.1: the way straight from SLOOP 2.8 is gone)
VER=$(sed -n 's/^#define VERSION "\([^"]*\)".*/\1/p' fw/main.c)   # (3.4.2: the page says the firmware's own number)
python3 tools/mkpage.py $O/fw.area "$VER" $O/installer-fm1.html
python3 tools/mkeditor.py web/editor.html > /dev/null
cp web/editor.html $O/editor-love.html
# the page against a simulated m-bootloader: the package it serves, decrypted, is fw.area (tests/install_sim.js)
node tests/install_sim.js $O/installer-fm1.html $O/fw.area | tail -1
# (LoVE) the same package as a .fwsc, for M-Flasher in USB download mode (tools/mkfwsc.js; read back as SPEC 5.6 says)
node tools/mkfwsc.js $O/fw.area $O/LoVE.fwsc | tail -1
# the web editor's FM6 bank (tests/editor_test.js)
node tests/editor_test.js web/editor.html | tail -1
# the whole editor in Chromium against the PC twin (tests/editor_e2e.js; EDITOR_E2E=0 to skip)
if [ "${EDITOR_E2E:-1}" = 1 ] && [ -x build/twin ]; then node tests/editor_e2e.js web/editor.html build/e2e | tail -1; fi
# the installer page in Chromium, as a user goes through it, in English and in French (tests/installer_e2e.js; INSTALLER_E2E=0 to skip)
if [ "${INSTALLER_E2E:-1}" = 1 ]; then node tests/installer_e2e.js $O/installer-fm1.html build/inst-e2e | tail -1; fi
