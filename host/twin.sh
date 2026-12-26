#!/bin/sh
# The PC twin's scenarios, one after the other (each a start of the FM-1; some on the flash the one before left).
#   host/twin.sh [MONKEY_SECONDS] [SEEDS]
set -u
T=./build/twin; O=build/tw
export ASAN_OPTIONS=detect_leaks=0:handle_segv=0:allow_user_segv_handler=1:handle_sigfpe=0
export UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1
MS=${1:-120}; SEEDS=${2:-"1 2 3"}; CUTS=${CUTS:-"11 12 13 14 15 16 17 18"}
fail=0
same() {  # the state a scenario saved, found again by the next start
  if diff -q $O/$1/end-state.txt $O/$2/boot-state.txt > /dev/null 2>&1; then printf '%-22s ok  the state saved came back\n' "$1 = $2"
  else printf '%-22s FAIL\n' "$1 = $2"; diff $O/$1/end-state.txt $O/$2/boot-state.txt | head -6; fail=1; fi
}
run() {   # name scenario flash_in seed
  mkdir -p $O/$1
  if timeout 900 $T $2 $O/$1 $3 ${4:-1} > $O/$1/log.txt 2>&1; then r=0; else r=$?; fi
  printf '%-22s %s  %s\n' "$1" "$([ $r = 0 ] && echo ok || echo "FAIL ($r)")" "$(grep '^TWIN:' $O/$1/log.txt | tail -1 | cut -c7-)"
  [ $r = 0 ] || { fail=1; grep -E "FAIL|ERROR|runtime error|TWIN: the|!! TWIN" $O/$1/log.txt | head -8; }
}
run boot boot -
TWIN_DRAW_US=1500 run boot-slow boot -     # each tile drawn costing the CPU 1.5 ms, as on the FM-1 (3.1.6: the start hung)
TWIN_DRAW_US=1500 run vis-slow vis -
run reboot reboot $O/boot/flash.bin
same boot reboot
run pages pages -
run record record -
run groove groove -                      # (Loup) motion rec as locks, faders taken over softly, SAVE flashes while unsaved, GLUE COLOUR DUCK from the editor
run drums285 drums285 -                  # 3.3.8: SLOOP 2.8.5's drum gestures, the hits lit, HOME held: the menu
run shape shape -                        # (LoVE) each drum sound's TONE RESO DRIVE PUNCH: the SHAPE page, kept by the project
run dmixer dmixer -                      # (LoVE, Loup) ARP on PULSE: the MIXER (LEVEL PAN MUTE)
run savestutter savestutter -            # 3.3.8: a save while it plays: no half with the flash off
run punchsnd punchsnd -                  # 4.0.9, issue #6: FX + 1/4 on the sound browsers, at 40 BPM too
run midiimp midiimp -                    # 3.4.0, Sam: notes from the editor (a MIDI file) heard, each track alone
run arpall arpall -                      # 3.4.2, issue #22: ARP on every synth track, stopped and playing
run omni omni -                          # (LoVE, Loup) HALO's OMNI: black keys chords, white keys notes, by keys, MIDI and pads, recorded, saved
run omnisplit omnisplit -                # (LoVE, Loup) SPLIT, and nothing of one mode in the other
run omniharp omniharp -                # (LoVE, Loup) OMNI's HARP: the white keys arpeggiated, over AUTO, recorded, during a save
run omniauto omniauto -                  # (LoVE, Loup) OMNI's banks of progressions, AUTO in time, recorded, left to the clip
run haloadsr haloadsr -                  # (Loup) HALO: ENV, its ADSR in real times over the sound's own, the curve wherever it is moved from
run halomute halomute -                  # (Loup, 5.81) HALO heard on one key: ARP, ATK at the top, OMNI with no chord yet
run filtshut filtshut -                  # (Loup, 5.81) a controller never shuts HALO filter unseen
run chordrec chordrec -                  # 3.4.2, issues #28, #30: a SEL chord recorded whole, STRUM both ways
run songeng songeng -                    # 3.4.2, issue #24: a song changing a track's engine: step 1 heard each bar
run midi2 midi2 -                        # 3.4.2, Sam: every track's channel (CCs, bend, pedal, programs), MIDI LEARN of CC 1 / 11, the pressure, notes out, REMOTE, FX channel
TWIN_BYTE_NS=500 TWIN_HALF_US=3000 TWIN_DRAW_US=1500 run savecrackle savecrackle -   # 3.4.3, Sam: no half late (a crackle) saving, opening, NEW, the pages, playing; a save that must erase waits for the stop
TWIN_EV_NS=80 TWIN_BYTE_NS=500 TWIN_HALF_US=4300 TWIN_DRAW_US=1000 run pagecost pagecost -   # 3.4.4, Sam: each page of a full project, playing a heavy sound: no half late (3.4.3: 37, the drums' GRID 10)
TWIN_SECS=30 TWIN_HALF_US=4300 run punchbig punchbig -   # 3.4.4, Sam: "a restart with PUNCH on a big track": the punch-ins as fast as hands go on the fullest project, a heavy sound
run savepat savepat -                    # 3.4.0, Sam: patterns saved while it plays, the autosave with PLAY: no erase, no cut
TWIN_ERASE_MS=300 run oversave oversave -   # 3.4.1: CPU OVERLOAD during a slow erase: said once the window is back (3.4.0 froze)
run recsave recsave -                    # 3.4.1 (the monkey, seed 6): REC armed, SAVE > PROJECT still saves
run selwalk selwalk -                    # 4.0.8: every button's pages, SELECT right and left
run saveproj saveproj -                  # 4.0.4: SAVE > PROJECT (SAVE, NEW)
run keptproj keptproj -                  # LoVE: a project this firmware cannot read (a newer one's): never saved over by itself
run surf surf -                          # LoVE: a controller's programs by the TRS jack: the track follows, PULSE groups, HALO chords
run midimap midimap -                    # LoVE, Loup: "qu'il y ait pas de trucs qui se melangent": every CC on every channel, against the manual's map
python3 tools/midimap.py $O/midimap/log.txt | tail -20; python3 tools/midimap.py $O/midimap/log.txt > /dev/null || fail=1
run surfsafe surfsafe -                  # LoVE: no pad empties the clips; what MIDI holds ends; pressure, bend, REC
run allend allend -                      # LoVE: every note ends: ARP turned on under held keys, KBD HOLD past 16 notes, ALL NOTES OFF
run ownthings ownthings -                # LoVE: NEW during a mix lock, your sounds on their own track, MOTION REC in one undo
run dlytime dlytime -                    # LoVE: the delay in time at every tempo, ECHO let go
run clipknobs clipknobs -                # LoVE: LAUNCH, a clip held + a knob: ERASE SIZE PITCH SHIFT, one undo a hold
run scenes scenes -                      # LoVE: the scenes, their names and colours from the editor, kept with the project
run patlen patlen -                      # LoVE: a clip's length from the pages
run seqblocks seqblocks -                # LoVE: SEQ held: the blocks of 16 steps
run dswing dswing -                      # LoVE: PULSE: a swing and seven levels a sound
run dsample dsample -                    # LoVE: PULSE: each cell's MODEL and its name
run kitsheet kitsheet -                  # LoVE: a KIT of yours and its cells' sheet
run dustmodes dustmodes -                # LoVE: DUST's SAMPLE SLICE KIT kept as chosen
run instpages instpages -                # LoVE: each track's sound pages, drawn
run quantrec quantrec -                  # LoVE: REC's grid, the take kept as played
run charge charge -                      # LoVE: the battery's level on the charger and off it
run load load -                          # LoVE: MENU > LOAD
run crumb crumb -                        # 3.3.2: the restart report
run nan nan -                            # 3.3.2: a value gone wrong in the effects: a block silent, the sound back
run sections sections -                  # 4.0: SLOOP 2.8's sections: a pattern changes only when saved
TWIN_BYTE_NS=500 TWIN_HALF_US=3000 TWIN_DRAW_US=1500 run patswitch patswitch -   # LoVE (the Electribe 2's hole at a change): 8 switches on the bar, each its own sound: heard at once, no half late
run duck duck -                          # LoVE (the audit): GLO > DUCK, each synth track's depth and LEN, kept, heard
run acidflt acidflt -                    # LoVE: the 303's FILTER, PUR ANALOG ANALOG+, on EDIT, kept, heard
run glue glue -                          # LoVE: GLO > GLUE, a track out, kept; the TRACKS meter at work
run colour colour -                      # LoVE: GLO > COLOUR, flat in a new project, TILT LOW DRIVE set and kept
run fxpages fxpages -                    # LoVE: FX > DIST and CHORUS, their knobs, on PULSE too, kept
run freetake freetake -                  # 3.3.8: the free take: REC pressed late on the "1", every hit on its step
run record-reboot reboot $O/record/flash.bin
same record record-reboot
run settings settings $O/boot/flash.bin
run settings-reboot reboot $O/settings/flash.bin
same settings settings-reboot
run sounds sounds -                        # 3.2: a DX7 bank's voices by name, SOUNDS, the favourites, the lights
run sounds-reboot reboot $O/sounds/flash.bin
same sounds sounds-reboot
run ukit ukit -                            # (5.51) PULSE is all synthesis: a sample slot is never a drum kit (nothing saved: no reboot)
run calib calib -
run calib-reboot reboot $O/calib/flash.bin
same calib calib-reboot
run rescue rescue $O/boot/flash.bin
run play play -
run follow follow -   # LoVE: a value set from the web editor shows its page on the FM-1
run pulseplay pulseplay -   # LoVE: notes typed track by track, then PLAY: they stay
TWIN_C1FAIL=400 run core2 core2 -   # LoVE beta 5: core 2 lost once (a job over 4 ms) is started again, not every voice on core 0 till a power-off
run play-reboot reboot $O/play/flash.bin
same play play-reboot
run sample sample -
run sample-reboot reboot $O/sample/flash.bin
run editor editor -
run editor-reboot reboot $O/editor/flash.bin
same editor editor-reboot
run midi midi -
run ukits ukits -                        # (beta 5.20) PULSE: INIT, your 4 kits, kept with the project
run editor2 editor2 -
run editor2-reboot reboot $O/editor2/flash.bin
same editor2 editor2-reboot
run fx fx -
run banksave banksave -                    # 3.1.8: a save under every factory sound (nothing reads the window)
run vis vis -
TWIN_SECS=60 run punch punch -             # 3.3: the punch-ins chained, FX held or locked (Sam: GATE, ECHO, 1/16 froze it)
TWIN_SECS=60 TWIN_LOCK=1 TWIN_DRAW_US=1500 run punch-lock punch -
run bigproj bigproj -                      # 3.3.5: the fullest project the sequencer holds: saved, opened, the same
run bigproj-reboot reboot $O/bigproj/flash.bin
same bigproj bigproj-reboot
for s in $SEEDS 21 22 23 24 25 26; do       # (its save cut by a power cut anywhere: the copy before stays whole)
  run bigcut-$s bigcut $O/bigproj/flash.bin $s
  run bigaftercut-$s aftercut $O/bigcut-$s/flash.bin $s
done
for s in $SEEDS $CUTS; do
  run cut-$s powercut $O/record/flash.bin $s
  run aftercut-$s aftercut $O/cut-$s/flash.bin $s
done
for s in $SEEDS; do TWIN_DENORM=1 TWIN_SECS=$MS run monkey-$s monkey - $s; run monkey-$s-reboot reboot $O/monkey-$s/flash.bin; same monkey-$s monkey-$s-reboot; done
exit $fail
