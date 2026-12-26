# Welcome to LoVE {: .ch-love }

**LoVE** is a free firmware for the **M-VAVE FM-1**. It turns it into a groovebox with **four tracks**, one per instrument. You play everything on the FM-1's keys, without a computer.

<div class="tracks4" markdown="1">
<div class="t sample" markdown="1">
<span class="n">1</span>
**DUST**
The sampler: your sounds, breaks and kits.
</div>
<div class="t pad" markdown="1">
<span class="n">2</span>
**HALO**
A six-operator FM synth, with 96 DX7 pads.
</div>
<div class="t bass" markdown="1">
<span class="n">3</span>
**ACID**
A 303 bass: filter, accent and slide.
</div>
<div class="t drums" markdown="1">
<span class="n">4</span>
**PULSE**
A drum synth with 16 sounds.
</div>
</div>

## Reading this manual

- Each track has its colour, on screen and in this manual: blue for DUST, violet for HALO, magenta for ACID, amber for PULSE. Pink is for the whole song.
- The FM-1's buttons are written like this: <kbd>PLAY</kbd>, <kbd>EDIT</kbd>. To **tap** a button is to press it and let go. To **hold** it is to keep it pressed while you do something else.
- Names in capitals (CUT, KIT, SOUNDS…) are the ones the screen shows.
- The **GET THERE** strip tells you how to open the page being described.

<div class="warn" markdown="1">
**LoVE is in beta.** Make a full backup of your FM-1 before installing it (chapter *Installing LoVE*).
</div>

# Hardware and connections {: .ch-love }

## What you need

- an **FM-1**;
- a **USB data cable** (a charge-only cable is not enough);
- a computer with **Chrome, Edge or Opera** for the web editor. Safari, iPhone and iPad don't work: they have no Web MIDI;
- to play from a MIDI controller (optional): a cable from its MIDI out to a **TRS type A MIDI** mini-jack. Many keyboards need a 5-pin DIN to mini-jack cable.

## Connections

<div class="diagram">
<svg viewBox="0 0 640 180" role="img" aria-label="Connections: controller to FM-1 over TRS MIDI, FM-1 to computer over USB">
<rect x="10" y="40" width="170" height="100" rx="8" fill="#34343C"/><text x="95" y="85" text-anchor="middle" class="d-t">Controller</text><text x="95" y="108" text-anchor="middle" class="d-s">keys, pads, knobs</text>
<rect x="250" y="40" width="150" height="100" rx="8" fill="#0A0A0C"/><text x="325" y="85" text-anchor="middle" class="d-t">FM-1</text><text x="325" y="108" text-anchor="middle" class="d-s">LoVE</text>
<rect x="470" y="40" width="160" height="100" rx="8" fill="#34343C"/><text x="550" y="85" text-anchor="middle" class="d-t">Computer</text><text x="550" y="108" text-anchor="middle" class="d-s">web editor, install</text>
<line x1="180" y1="90" x2="250" y2="90" stroke="#FF4FB0" stroke-width="4" stroke-dasharray="8 5"/><text x="215" y="78" text-anchor="middle" class="d-l">MIDI</text>
<line x1="400" y1="90" x2="470" y2="90" stroke="#7A7A86" stroke-width="4" stroke-dasharray="8 5"/><text x="435" y="78" text-anchor="middle" class="d-l">USB</text>
<text x="325" y="160" text-anchor="middle" class="d-s2">the FM-1 plays on its own: the rest is optional</text>
</svg>
</div>

- **MIDI controller → FM-1**: connect its MIDI out to the FM-1's TRS MIDI in. No computer needed.
- **FM-1 → computer**: over USB, to install LoVE, open the web editor, record the sound (the FM-1 is also a sound card) or receive MIDI. Its MIDI port is called **LoVE FM-1**. This cable also charges the battery.

**The battery**: the screen shows three bars. While charging, the bar being filled blinks.

## MIDI channels

**Each track has its own MIDI channel.**

| Channel | Track | Note |
|---|---|---|
| 1 | DUST | on the TRS in, this channel plays the chosen track as long as no note comes in on channels 2 to 4 |
| 2 | HALO | |
| 3 | ACID | |
| 4, 10 | PULSE | notes play the 16 sounds |
| 11 to 14 | DUST, HALO, ACID, PULSE | for a controller's programs (chapter *Playing from a controller*) |
| 15 | a controller's pads | clips, scenes, punch-ins, chords |
| 5 to 9, 16 | the track chosen on the FM-1 | with MIDI IN on TRACKS |

# Installing LoVE {: .ch-love }

LoVE installs over USB, in either of two ways:

- with **M-Flasher**, a free program for Windows, macOS and Linux;
- from a **web page**, if **m-bootloader** is installed on the FM-1.

m-bootloader checks the firmware at every start. If an install is interrupted, it opens a rescue menu instead of leaving the FM-1 stuck. So it is useful even if you install with M-Flasher.

## With M-Flasher

1. Put the FM-1 in USB download mode and open M-Flasher.
2. **Back up the whole memory** and keep that file.
3. Write LoVE's `.fwsc` file. The FM-1's boot area is left untouched.

## Installing m-bootloader

1. Switch the FM-1 on while holding <kbd>PLAY</kbd>. If the **BOOT APP · DOWNLOAD MODE · MIDI MODE** menu appears, m-bootloader is already installed.
2. If not, put the FM-1 in USB download mode, **back up the whole memory** with M-Flasher, then write `fm1-uboot.boot` (the latest version of m-bootloader). Only the boot area is changed.

## From the web page

1. Open LoVE's installer page (`installer-fm1.html`) in Chrome, Edge or Opera.
2. Switch the FM-1 on while holding <kbd>PLAY</kbd>, choose **MIDI MODE**, plug in USB and click **Connect**.
3. **Backup**: the page copies the whole memory (1 MB) to your downloads.
4. **Install**: allow about a minute. The file is checked before anything is erased. The FM-1 then restarts on LoVE. Start with the volume low.

<div class="tip" markdown="1">
**Going back**: restore the backup you made before installing, with M-Flasher. The FM-1 is then exactly as it was.
</div>

# Getting started {: .ch-love }

## Tap or hold

Each button on the FM-1 does two things:

- **tapped**, it opens its **pages** of settings. Tap it again for the next page, or turn <kbd>SELECT</kbd> to go forward and back. Knobs <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd> set the four values shown;
- **held**, it opens its **layer**: for as long as you hold it, the 16 white keys and the knobs do something else, shown on the screen. To free your hands, tap <kbd>HOME</kbd> while holding the button: the layer stays open (**LOCK**).

## Getting around

| Button | What it does |
|---|---|
| <kbd>ALGORITHM</kbd> turned | picks the **track**: 1 DUST, 2 HALO, 3 ACID, 4 PULSE |
| <kbd>PRESETS</kbd> turned | changes the track's **sound** and opens the **SOUNDS** list |
| <kbd>SELECT</kbd> turned | moves between the pages of the open button |
| <kbd>HOME</kbd> tapped | goes back to the **TRACKS** screen, with the four tracks |
| <kbd>HOME</kbd> held 0.7 s | opens the **menu** |
| <kbd>SAVE</kbd> tapped | opens the **CLIPS** screen, to launch clips |

On the TRACKS screen, the knobs set the chosen track: LEVEL, PAN, LO CUT, HI CUT. <kbd>SELECT</kbd> sets the tempo.

Every page of every button is in the chapter *The map of the controls*.

## Your first groove in six steps

1. Tap <kbd>HOME</kbd> to see the tracks, then turn <kbd>ALGORITHM</kbd> to **PULSE** (track 4).
2. Tap <kbd>SEQ</kbd>: the drum grid opens (**GRID**). The **black keys** pick the sound (KICK, SNARE…), the **white keys** are the 16 steps. Put a kick on steps 1, 5, 9 and 13.
3. Press <kbd>PLAY</kbd>. Add a snare on 5 and 13, then hats on the even steps.
4. Turn <kbd>ALGORITHM</kbd> to **ACID**. Tap <kbd>REC</kbd> and play a bass line: it is recorded into the loop. Tap <kbd>REC</kbd> to stop recording.
5. Tap <kbd>EDIT</kbd>: the **303** page opens. Turn <kbd>KNOB 1</kbd> (CUT) and <kbd>KNOB 3</kbd> (ENV) to open the filter.
6. Turn <kbd>ALGORITHM</kbd> to **HALO**, then <kbd>PRESETS</kbd> to pick a pad in **PADS HISTO**. Play a chord.

The project saves itself when playback is stopped and you touch nothing for 2.5 s.

# Reading the screen {: .ch-love }

## Colours

<div class="swatches" markdown="1">
<div class="sw sample"><b>DUST</b><i>Blue</i></div>
<div class="sw pad"><b>HALO</b><i>Violet</i></div>
<div class="sw bass"><b>ACID</b><i>Magenta</i></div>
<div class="sw drums"><b>PULSE</b><i>Amber</i></div>
<div class="sw love"><b>LoVE</b><i>Pink: the whole song</i></div>
<div class="sw rec"><b>REC</b><i>Red: recording</i></div>
</div>

The screen takes the colour of the track you are setting. The brighter it is, the more active the item: an empty cell is dark, a filled one is lighter, what is playing is in full colour.

## A settings page

- **At the top**: the track's name and its sound.
- **Below**: the four values, in the order of the knobs. The one you turn goes white.
- **In the middle**: a drawing of the setting (filter curve, envelope, LFO, waveform), or the four knobs as faders.
- **At the bottom**: the tabs, one per page of the button. The open page is underlined. When there are too many tabs for the screen, a small mark at the edge shows there are more.

When you turn a MIDI controller's knobs, the screen shows the settings you change for a moment, up to four at a time.

## Messages

- **A change** (a mode, a value, a sound's name) shows at the top of the page for 1.5 s.
- **A confirmation** (AGAIN TO ERASE, for example) or a save shows on a dark band, underlined in the track's colour. **AGAIN** means: make the same gesture again to confirm.
- **An error** shows on a band underlined in red.

## The list of sounds

<p class="path"><span class="pl">GET THERE</span><kbd>PRESETS</kbd> turned: <b>SOUNDS</b></p>

Turn <kbd>PRESETS</kbd> to go through the track's sounds. The chosen sound is loaded at once: play the keys to try it. The knobs are there too:

| Knob | Effect |
|---|---|
| KNOB 1 **CAT** | changes category |
| KNOB 2 **PAGE** | jumps one page of the list |
| KNOB 3 **MOVE** | moves the sound within your favourites |
| KNOB 4 **FAV** | adds the sound to the favourites or removes it. A favourite has a pink dot |

- **HALO and ACID**: the factory sounds are in **FACTORY**, sorted by kind. HALO also has its DX7 banks.
- **DUST**: your slots, sorted into **KITS**, **SLICES** and **SAMPLES**. Choosing one puts DUST in the right mode.
- **PULSE**: the 10 drum kits.

# The map of the controls {: .ch-love }

This chapter tells you which button opens which page.

## Finding your way

1. **Choose the track first** with <kbd>ALGORITHM</kbd>. <kbd>EDIT</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd>, <kbd>FX</kbd>, <kbd>SEL</kbd>, <kbd>ARP</kbd> and <kbd>SEQ</kbd> set the chosen track. <kbd>GLO</kbd> sets the whole song.
2. **Tap the button.** It reopens the page you left it on. Tap again for the next page. After the last one, it goes back to the first.
3. **Turn <kbd>SELECT</kbd>** to go forward or back one page. The tabs at the bottom show where you are.
4. **Lost?** Tap <kbd>HOME</kbd> to go back to the TRACKS screen.
5. **A mistake?** <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> undoes your last changes to the notes.

In this manual, **GLUE 5/9** means: the GLUE page, fifth tab out of nine. Some pages only exist on some tracks. If you change track, tapping the button opens the same page on the new track.

<div class="tip" markdown="1">
**On PULSE**, the buttons open the drums' own pages: <kbd>SEQ</kbd> the notes, <kbd>EDIT</kbd> the chosen sound, <kbd>LFO</kbd> its filter, <kbd>ENV</kbd> its envelope, <kbd>SEL</kbd> the kit, <kbd>ARP</kbd> the repeats (ROLL). A knob with no effect on the chosen sound shows <b style="white-space:nowrap">--</b>.
</div>

## I want to…

<kbd>SELECT</kbd> notches are counted from the button's first page. The right-hand column gives the page to reach.

| I want to… | Moves | Page |
|---|---|---|
| Change track | <kbd>ALGORITHM</kbd> turned | |
| Change sound | <kbd>PRESETS</kbd> turned | **SOUNDS** |
| Open ACID's filter | ACID, <kbd>EDIT</kbd>: KNOB 1 CUT, 2 RES, 3 ENV | **303 1/5** |
| Change the character of ACID's filter | ACID, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> two notches: KNOB 1 | **FILTER 3/5** |
| Pick a HALO pad by its number | HALO, <kbd>EDIT</kbd>: KNOB 1 SOUND | **PAD 1/3** |
| Cut a break into slices | DUST, <kbd>EDIT</kbd>: KNOB 1 MODE on SLICE, KNOB 4 SLICES | **SLICE 1/4** |
| Set the sound's envelope | <kbd>ENV</kbd>: KNOB 1 to 4 | **ENV** (HALO: **ADSR**) |
| Modulate with the LFO | <kbd>LFO</kbd>: speed and wave; <kbd>SELECT</kbd> two notches: what it modulates | **LFO 1/3**, **LFO DEST 3/3** |
| Put reverb on the track | <kbd>FX</kbd>, <kbd>SELECT</kbd> one notch: KNOB 4 REV | **FX 2/9** |
| Add drive to the track | <kbd>FX</kbd>, <kbd>SELECT</kbd> two notches: KNOB 1 TYPE, 2 DST | **DIST 3/9** |
| Set the chorus | <kbd>FX</kbd>, <kbd>SELECT</kbd> three notches | **CHORUS 4/9** |
| Add an insert effect | <kbd>FX</kbd>, <kbd>SELECT</kbd> seven notches: KNOB 1 TYPE | **INSERT 8/9** |
| Chop the track in rhythm | <kbd>FX</kbd>, <kbd>SELECT</kbd> six notches | **TRANCE GATE 7/9** |
| Throw an effect on the whole mix | <kbd>FX</kbd> tapped, then hold a key | **PUNCH 1/9** |
| Set the tempo | <kbd>HOME</kbd>, then <kbd>SELECT</kbd> turned | **TRACKS** |
| Mute or solo a track | <kbd>GLO</kbd> held: black keys 1 to 4 mute, 5 to 8 solo | **MUTE** |
| Mix the four tracks | <kbd>GLO</kbd>: one knob per track; <kbd>SELECT</kbd> picks LEVEL, PAN, FILTER, CHO, DLY or REV | **MIX 1/9** |
| Make the mix pump under the kick | <kbd>GLO</kbd> to MASTER: KNOB 2 DUCK; track by track: <kbd>GLO</kbd> to DUCK | **MASTER 4/9**, **DUCK 7/9** |
| Compress the mix | <kbd>GLO</kbd> to GLUE: KNOB 1 | **GLUE 5/9** |
| Change the mix's colour | <kbd>GLO</kbd> to COLOUR: TILT, LOW, DRIVE | **COLOUR 6/9** |
| Choose the key and scale | <kbd>SEL</kbd>: KNOB 1 ROOT, 2 SCALE | **SEL** |
| Play a chord from one key | <kbd>SEL</kbd> held + a white key | **KEY** |
| Play ready-made chord progressions | HALO, <kbd>SEL</kbd> held + <kbd>OCT+</kbd>: KNOB 1 GROUP, 2 BANK | **OMNI 3/5** |
| Play bass on the left, melody on the right | HALO, <kbd>SEL</kbd> held + <kbd>OCT−</kbd> | **SPLIT 3/4** |
| Start an arpeggio | <kbd>ARP</kbd>: KNOB 1 MODE, 2 RATE | **ARP 1/2** |
| Arpeggiate OMNI's white keys | HALO, OMNI on, <kbd>ARP</kbd>: KNOB 1 MODE | **HARP 1/5** |
| Write notes | <kbd>SEQ</kbd> | **NOTES 1/2** |
| Change the pattern's length | <kbd>SEQ</kbd>, <kbd>SELECT</kbd> one notch: KNOB 1 LEN | **PATTERN 2/2** |
| Program the drums | PULSE, <kbd>SEQ</kbd>: black keys the sound, white keys the steps | **GRID 1/3** |
| Mute a drum sound | <kbd>GLO</kbd> held + its white key | **MUTE** |
| Edit a drum sound | PULSE, <kbd>EDIT</kbd>: SOUND, SOURCE, HIT, MIX; <kbd>LFO</kbd>: FILTER; <kbd>ENV</kbd>: AMP | **SOUND 1/4** |
| Launch a clip or a scene | <kbd>SAVE</kbd>, then a white key (clip) or one of the first 4 black keys (scene) | **CLIPS** |
| Copy a clip | <kbd>SAVE</kbd>, hold the clip's key and tap the destination's | **CLIPS** |
| Record a knob's movement | <kbd>REC</kbd> + <kbd>PLAY</kbd>, then turn the knob | **MOTION REC** |
| Snap recording to a grid | <kbd>REC</kbd> while stopped: KNOB 4 QUANT | **REC READY** |
| Save the project | <kbd>SAVE</kbd> held 1 s | |
| Set the MIDI input | <kbd>HOME</kbd> held, <kbd>SELECT</kbd> to MIDI: KNOB 1 IN | **MIDI** (menu) |
| Hear better on the speaker | <kbd>HOME</kbd> held, <kbd>SELECT</kbd> to AUDIO: KNOB 1 to ON | **AUDIO** (menu) |
| Undo | <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> | |

## The FM-1's buttons {: .newpage }

@@MAP@@

**The keys**: the FM-1 has 27, from F3 to G5, 16 of them white. On DUST, HALO and ACID they play notes. On PULSE each white key plays one of the 16 sounds.

**Undo and redo**: <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> undoes, <kbd>OCT+</kbd> redoes. You can go back four steps. Erasing, copying or shifting a whole scene counts as four steps and is undone in one go. The screen says what came back: **UNDONE: HALO 3**, **UNDONE: SCENE 3**.

# Track 1 · DUST, the sampler {: .ch-sample }

DUST plays **your sounds**. It has no factory sounds: send it your own from the web editor. On <kbd>EDIT</kbd>'s page, KNOB 1 **MODE** chooses how they are played:

| MODE | What the keys play |
|---|---|
| **SAMPLE** | one sound across the keyboard, each key at its pitch |
| **SLICE** | a sound or loop cut up, one slice per white key |
| **KIT** | a different sound on each white key, like a Drum Rack |

When you change MODE, DUST takes your first sound that fits and shows its name (for example **KIT · name**). If there is none, the screen shows **NONE** and the track is silent.

## SAMPLE mode

@@PATH EDIT|SAMPLE@@

| Setting | What it does |
|---|---|
| SAMPLE | picks the sound from your slots U1 to U24 |
| TUNE | the pitch, in semitones |
| LOOP | OFF: the sound plays once. ON: it loops while the note is held |
| CUT (TONE page) | a low-pass filter |
| BITS (TONE page) | the resolution, from 16 bits (clean) to 4 bits (very degraded) |
| DRIVE (TONE page) | drive |

## SLICE mode

@@PATH EDIT|SLICE@@

- The **16 white keys** play slices 1 to 16. <kbd>OCT+</kbd> gives slices 17 to 32. The black keys play nothing.
- To **repeat a slice** in rhythm, hold <kbd>ARP</kbd> and a key.
- In MIDI, on channel 1, note 60 is slice 1. The pads of a controller plugged into **TRS** (channel 10, notes 36 to 51) play the slices when the DUST track is chosen, and the drums the rest of the time. Over **USB**, channel 10 always plays the drums.

| Setting | What it does |
|---|---|
| SOURCE | picks the sound or break from your slots U1 to U24 |
| PITCH | the pitch. Playback gets faster as it goes up |
| SLICES | **4, 8, 16, 32** equal slices, or **AUTO**: one slice per hit. A break cut in the editor keeps its own cuts |
| TRIG (PLAY page) | **ONE**: the slice to its end. **GATE**: while the key is held. **LOOP**: looped while the key is held |
| BACK (PLAY page) | plays the slice backwards |
| DECAY (PLAY page) | shortens the slice with a fade (127: no fade) |
| TONE (PLAY page) | a gentle filter |
| START (VOICE 2 page) | chooses the slice on the first key |

<div class="tip" markdown="1">
To replay a one-bar break: send it from the editor with its tempo, set SLICES to 16 and play the 16 slices in order.
</div>

## KIT mode

@@PATH EDIT|KIT@@

The screen shows the kit's 16 cells with their names. VOLUME, PITCH, PLAY and DECAY set **the last cell played**: tap its key, then turn.

| Setting | What it does |
|---|---|
| SOURCE | picks the kit from your slots U1 to U24 |
| VOLUME | the cell's volume |
| PITCH | its pitch, from −24 to +24 semitones |
| PLAY (PLAY page) | **ONE**: the whole sound. **GATE**: while the key is held. **LOOP**: looped while the key is held. **TOGGLE**: one press starts the loop, the next stops it |
| DECAY (PLAY page) | shortens the sound (OFF: the whole sound) |
| BACK, TONE (PLAY page) | backwards playback and filter, for the whole kit |

## Sample memory

The FM-1 keeps **24 slots** (U1 to U24), sharing **420 KB**. A slot holds one instrument, one break or a whole kit. A single slot can take up to 288 KB, about 26 s at 22 kHz or 36 s at 16 kHz. The web editor shows the room left.

## Sending your sounds from the web editor

The **Samples** tab has three panes, **SAMPLE**, **KIT** and **SLICE**, like DUST's three modes. Each shows the slots of that kind:

- **+ NEW** makes a slot;
- **EDIT** reads the slot back from the FM-1 so you can rework it;
- **PLAY ON DUST** loads it on the track, in the right mode;
- **RENAME** changes its name without touching the sound;
- **DELETE** erases it from the FM-1 and frees its room.

To make an **instrument**:

1. Choose an audio file, or **● RECORD** to use the computer's audio input.
2. Set START and END, and the loop if you need one. ▶ plays the result.
3. Give the **root note**, or click **DETECT**.
4. **Send to the FM-1**.

To cut up a **break**:

1. Put START and END around the bars to keep.
2. Cut: **AUTO** (one slice per hit), **GRID** (equal slices) or by hand, with a double-click to add or remove a cut. **SNAP 1/16** lines the cuts up with the 16ths. A break has 16 slices at most.
3. Say how many bars it lasts: the editor works out the tempo.
4. **Send to the FM-1**. If the options stay ticked, DUST goes to SLICE, its current pattern replays the break and the project takes its tempo.

For a **kit**, fill the cells one by one in the KIT pane, or drop all your files at once in the **Make a kit** tab (chapter *The web editor*).

# Track 2 · HALO, the FM {: .ch-pad }

HALO is a **six-operator FM synth**, compatible with DX7 sounds. It plays up to **12 notes** at once. Beyond that, the least audible notes fade out to make room for the new ones.

## Choosing a DX7 sound

<p class="path"><span class="pl">GET THERE</span><kbd>PRESETS</kbd> turned: <b>SOUNDS</b> <i>KNOB 1: the category</i></p>

The FM-1 holds 128 DX7 sounds, in four banks of 32. They are listed in appendix A.

| Category | Content |
|---|---|
| **PADS HISTO** | Yamaha factory sounds: strings, choirs, orchestras |
| **PADS LIBRES** | pads from the SynprezFM compilation |
| **PADS HOMMAGES** | community pads inspired by Eno, Vangelis, Jarre… |
| **KEYS DX7** | keyboards: pianos (1 to 8), electric pianos (9 to 20), clavinets and harpsichord (21 to 24), organs (25 to 29), mallets (30 to 32) |

You can also pick a sound by its number with **SOUND** (PAD page, KNOB 1). In MIDI, send **Bank Select** 9, 10 or 11 (12 for KEYS) on channel 2, then a Program Change from 0 to 31.

## Setting the sound

@@PATH EDIT|PAD@@

| Setting | What it does |
|---|---|
| SOUND | the sound's number: F1 to F8 (factory), B1 to B27 (your bank), P1 to P96 (the pads), P97 to P128 (KEYS) |
| BRIGHT | brightness |
| GRIT | grit (the FM's feedback) |
| WIDTH | width: detunes the voices against each other to thicken the sound |

<kbd>EDIT</kbd>'s next pages:

- **VOICE**: VOICES (POLY, MONO or LEGATO), GLIDE, TYPE (the kind of glide), NOTE (which note plays when several are held);
- **VOICE 2**: TRIM (the sound's level) and DETUNE.

### The envelope: ADSR

@@PATH ENV|ADSR@@

| Setting | What it does | Range |
|---|---|---|
| ATK | how long the sound takes to come in | 2 ms to 5 s |
| DEC | how long it then takes to fall | 10 ms to 10 s |
| SUS | the level while the note is held | 0 to 100% |
| REL | how long it takes to die away when you let go | 10 ms to 10 s |

Each knob starts from the sound's original value, shown by a mark. The screen draws your curve, with the original behind it.

### The MOTION page

@@PATH ENV|MOTION@@

| Setting | What it does |
|---|---|
| MOTION | slows down or speeds up all the sound's envelopes |
| VELO | the response to how hard you play |
| ADSR | **OFF**: the sound goes back to its original envelope and your settings are kept. **ON**: your settings come back. Turning ATK, DEC, SUS or REL also switches to ON |

The next page, **ENV DEST**, applies the envelope to the pitch (PITCH).

### The LFO and the mod wheel

<kbd>LFO</kbd> sets the speed and the wave. Its **LFO DEST** page chooses what it modulates: PITCH for vibrato, AMP for tremolo. A keyboard's MOD wheel (CC 1) then sets how much of the LFO you hear: none at the bottom, all of it at the top.

## Your own DX7 sounds

The FM-1 keeps **8 banks** of 32 sounds of your own. In the web editor, **FM6 bank** tab:

1. Choose a bank (1 to 8) and give it a name of up to 10 letters.
2. **Load DX7 voices (.syx)**. If the bank is empty, the 32 sounds go in by themselves. If not, place them one by one.
3. **Save the bank to the FM-1**.

The bank shows in SOUNDS as a category, under the name you gave it. Each bank takes 8 KB. When the space set aside for banks is full, they use the samples'.

**HALO factory bank** fills the chosen bank with 32 more sounds: basses, brass, leads, bells, plucked strings, winds. Then save it to the FM-1.

<div class="tip" markdown="1">
The SOUND setting reaches sounds B1 to B27 of your bank. Choose sounds 28 to 32 in SOUNDS.
</div>

## Chords, scale and arpeggio

@@PATH SEL|SEL@@

These settings exist on DUST, HALO and ACID.

| Setting | What it does |
|---|---|
| ROOT | the key |
| SCALE | the scale: CHROM, MAJ, MIN, DOR, MIX, PENTA, MPENTA, HARM, PHRY, LYD, BLUES… |
| KEYS | **OFF**: normal keyboard. **SNAP**: notes outside the scale are moved into it. **WHITE**: the white keys play the scale |
| CHORD | each key plays a chord |
| PITCH (SEL 2 page) | transposes |
| STRUM (SEL 2 page) | spreads the chord's notes, up to 120 ms. Below 0, from the highest to the lowest |
| SMOOTH (SEL 2 page) | picks inversions so that chords lead smoothly into each other |

**Chords on the fly**: hold <kbd>SEL</kbd>. The white keys play the chords, the black keys enrich them (7th, sus4, 9th, inversion…).

**Arpeggio**: <kbd>ARP</kbd>, **ARP** page. MODE picks one of 15 movements (UP, DN, UPDN, RND…), RATE the speed (from 1/4 to 32T), OCT the number of octaves, GATE the length of the notes. The **ARP 2** page adds SWING, PROB (the chance of each note), HOLD (the arpeggio goes on when you let go) and ORDER (**NOTE**: the notes in keyboard order, **PLAY**: in the order you play them).

## The OMNI and SPLIT keyboards

HALO has two keyboard modes, which record into clips as normal notes. Only one can be on at a time.

| Mode | Turn on or off | What it does |
|---|---|---|
| **OMNI** | <kbd>SEL</kbd> held + <kbd>OCT+</kbd> | the black keys play chords, the white keys the notes of the chord |
| **SPLIT** | <kbd>SEL</kbd> held + <kbd>OCT−</kbd> | bass on the left, melody on the right |

### OMNI: playing chord progressions

@@PATH SEL|OMNI@@

A **black key** plays a chord. The **white keys** play the notes of that chord, higher and higher. Slide a finger over them for a harp effect.

| Setting | What it does |
|---|---|
| GROUP | picks a family of banks. When OMNI is off, turn it right to switch it on |
| BANK | picks the bank of chords in the family |
| AUTO | plays the progression by itself: a chord every half bar, 1, 2 or 4 bars. A black key restarts the progression from that chord. The lit key stops it |
| HOLD | the chord goes on when you let go, until the next one |

Each bank holds ten chords, left to right on the black keys:

- keys 1 to 5: **progression A**, four chords and a fifth that leads back to the start;
- keys 6 to 9: **progression B**, four chords;
- key 10: a **surprise** chord.

The eleventh black key plays nothing. The CLASSIC bank is the exception: it holds the chords F, C, G, Dm, Am, Em, G7, E7, D7 and A7 (in C).

| GROUP | BANK | Key |
|---|---|---|
| **SONGS** | CLASSIC, POP, CITY, SOUL, RNB, LOFI, JAZZ, BOSSA | <kbd>SEL</kbd>'s |
| **CLUB** | DISCO, HOUSE, DEEP, FRENCH, GARAGE, ITALO, AFRO, DUB | <kbd>SEL</kbd>'s |
| **PEAK** | TECHNO, MELODIC, PROG, TRANCE, EDM, RAVE, HARD | <kbd>SEL</kbd>'s |
| **BREAKS** | JUNGLE, LIQUID, FUTURE, TRIPHOP, IDM | <kbd>SEL</kbd>'s |
| **MOOD** | AMBIENT, SPACE, CINEMA, SYNTH, DARK | <kbd>SEL</kbd>'s |
| **MAJ** | MAJ 1 to 4 | major |
| **DOR** | DOR 1 to 4 | dorian |
| **PHRY** | PHRY 1 to 4 | phrygian |
| **LYD** | LYD 1 to 4 | lydian |
| **MIX** | MIX 1 to 4 | mixolydian |
| **MIN** | MIN 1 to 8 | minor |
| **LOC** | LOC 1 to 4 | locrian |
| **USER** | USER | the copied bank's |

For the families MAJ to LOC, only set the starting note with **ROOT** (<kbd>SEL</kbd>, KNOB 1). SCALE has no effect on them. To play in F♯ phrygian, for example: ROOT on F#, GROUP on PHRY.

**Changing a chord as you play**: hold <kbd>ENV</kbd> and a black key for the **minor** chord, <kbd>LFO</kbd> for the **7th**, both for the minor 7th.

**OMNI 2** page:

| Setting | What it does |
|---|---|
| SUS | how long the white keys' notes last after you let go |
| STRING | when the chord changes, those notes die away (**RING**) or move to the new chord (**FOLLOW**) |
| LEVEL | the chord's volume |
| ACID | see *ACID follows the chord*, below |

**OMNI 3** page, to make your own bank:

| Setting | What it does |
|---|---|
| COPY | to the right, copies the chosen bank into **USER**. To the left, undoes the copy, as long as you haven't changed it |
| ROOT, TYPE | change the chord of the last black key played. They only work on the USER bank; on the others, the screen shows **FIXED BANK · KNOB 4 COPIES IT** |
| LOOP | the length of the progression AUTO plays: **4** chords (A), **8** (A twice, with the fifth chord at the end) or **16** (the same, then B twice) |

The USER bank is saved with the project.

<div class="tip" markdown="1">
**Recording a chord progression**: choose an empty HALO clip, turn AUTO on, then <kbd>REC</kbd> + <kbd>PLAY</kbd>. The clip takes the progression's length. The white keys and ACID then follow the clip's chords.
</div>

### HARP: arpeggiating the white keys

@@PATH ARP|HARP@@

When OMNI is on, <kbd>ARP</kbd> opens the three **HARP** pages first. Choose a MODE, play a chord on a black key and hold one or more white keys. The arpeggio always plays the notes of the chord and follows it when it changes.

| Setting | What it does |
|---|---|
| MODE | the movement. On **OFF**, the white keys play with no arpeggio |
| RATE | the speed, from 1/4 to 32T. A dot (1/8., 1/16.) is a dotted value, a T a triplet |
| SIZE | how many notes the arpeggio has, from 2 to 12 |
| RHYTHM | the rhythm: **FULL** plays every note, the others leave rests |
| GATE (HARP 2 page) | the length of the notes |
| SWING (HARP 2 page) | the swing |
| ACCENT (HARP 2 page) | the higher it is, the softer the notes between the accents |
| VARY (HARP 2 page) | the amount of chance: notes moved, doubled or skipped |
| HOLD (HARP 3 page) | the arpeggio goes on when you let go |
| MOVE (HARP 3 page) | shifts the arpeggio each time round, up (**+1**, **+2**, **OCT**) or down (**-1**, **-2**). It comes back to the start after four rounds |
| DOUBLE (HARP 3 page) | adds to each note another note of the chord (**HARM**), its octave (**OCT**) or both (**BOTH**) |
| LOCK (HARP 3 page) | **ON**: the arpeggio stays locked to the tempo and starts over on each chord. **OFF**: it starts the moment you press |

Main movements: **UP** goes up, **DN** goes down, **UPDN** goes there and back, **CONV** goes from the edges to the centre, **DIVG** from the centre to the edges, **CO+DI** plays one then the other. **RND** picks notes at random, **SHUFFL** plays them all in a different order each time round, **WALK** wanders from note to note. **THIRDS** skips every other note, **STAIRS** climbs in groups of three, **BROKEN** plays broken chords.

The **ARP 4/5** and **ARP 2 5/5** pages set the arpeggio of the chord played on the black keys.

### SPLIT: bass on the left, melody on the right

@@PATH SEL|SPLIT@@

| Setting | What it does |
|---|---|
| SPLIT | turns the mode on or off |
| HOLD | the left hand goes on when you let go |
| POINT | the right hand's first key. You can also hold <kbd>SEL</kbd> and tap that key. The FM-1 and the MIDI keyboard each have their own point |
| FOLLOW | the melody plays as it is (**OFF**), is moved into the scale (**SNAP**), or the white keys play the bass's scale (**WHITE**) |
| DROP (SPLIT 2 page) | takes the left hand 0 to 3 octaves down |
| EPIC (SPLIT 2 page) | one left-hand key plays the root, the fifth and the octave |
| LEVEL (SPLIT 2 page) | the left hand's volume |
| ACID (SPLIT 2 page) | see below |

### ACID follows the chord

On the **OMNI 2** or **SPLIT 2** page, set KNOB 4 **ACID** to **FOLLOW**: ACID's clip is transposed to follow the chord or bass you play. On **FREE**, it stays as you wrote it.

# Track 3 · ACID, the 303 {: .ch-bass }

ACID is a **TB-303 style bass**. It plays one note at a time. When two notes overlap, the first slides into the second.

## The settings

@@PATH EDIT|303@@

| 303 page | What it does |
|---|---|
| CUT | how open the filter is, from 150 Hz (dull) to 5 kHz (bright) |
| RES | resonance: the filter whistles as you turn it up, and the lows get thinner |
| ENV | how far the envelope opens the filter on each note |
| ACCENT | the strength of accents: an accented note is louder and brighter. Several accents close together add up |

| MORE page | What it does |
|---|---|
| WAVE | **SAW**, **REESE** (two detuned saws), **808** (a sine with a long tail, set by DEC) or **SQR** (square) |
| DRIVE | the amount of distortion |
| SLIDE | the glide time between two tied notes |
| TRIM | the sound's level |

| FILTER page | What it does |
|---|---|
| FILTER | the filter's character: **DIODE** (saturated, with a singing resonance), **PURE** (clean) or **ANALOG** (heavily squashed) |
| SAT | the filter's saturation. At 0 the sound is clean, whatever the filter |
| TRACK | opens the filter further on high notes |
| MUFFLE | rounds and thickens the sound |

| VOICE page | What it does |
|---|---|
| SUB | adds a square one octave down |
| PW | the square's width with SQR, the detune with REESE |
| FM | a sharper bite: the oscillator modulates the filter |
| VOICES | MONO or LEGATO |

| VOICE 2 page | What it does |
|---|---|
| NOTE | which note plays when several are held |
| DIST | DRIVE's type of distortion: **OD** (soft, mids forward), **DS** (hard, scooped mids), **TURBO** (hard, a peak near 1 kHz) or **METAL** (the strongest) |

@@PATH ENV@@

| ENV page | What it does |
|---|---|
| DEC | the length of the filter's envelope |
| ACCDEC | the same length on accented notes |
| SOFT | softens the attack of unaccented notes |
| RANGE | DEC's range: **303** or **WIDE** (30 ms to 3 s) |

On ACID, the LFO acts on the filter, but not on the pitch or the volume.

**Factory sounds**: ACID 303, ACID SQR, CLEAN SQR (a clean square), DEEP 303, SCREAM 303, 808 BASS and REESE.

## Writing an acid line

- **Accent** and **slide** are set note by note. On the FM-1: <kbd>SEQ</kbd>, NOTES page, then hold <kbd>OCT+</kbd> to open the note's sheet. In the web editor: the ACCENT and SLIDE boxes.
- A note played at full velocity (127) is accented.
- To stay in the scale, set **KEYS** to SNAP (<kbd>SEL</kbd>, KNOB 3).

<div class="tip" markdown="1">
**The classic acid sound**: RES around 100, ENV around 90, CUT low. Start playback and bring CUT up little by little. Add ACCENT and a few accents on the off-beats.
</div>

# Track 4 · PULSE, the drums {: .ch-drums }

PULSE is a **drum synth** with 16 sounds. To play a kit of samples, use DUST in KIT mode.

## The 16 sounds

One white key per sound, in this order:

<div class="drumgrid">
<span>1 KICK</span><span>2 KICK 2</span><span>3 SNARE</span><span>4 CLAP</span>
<span>5 HAT</span><span>6 OPEN HAT</span><span>7 PEDAL</span><span>8 RIM</span>
<span>9 SNARE 2</span><span>10 LOW TOM</span><span>11 HI TOM</span><span>12 CRASH</span>
<span>13 RIDE</span><span>14 SHAKER</span><span>15 CONGA</span><span>16 COWBELL</span>
</div>

- HAT and PEDAL cut OPEN HAT, as on a real drum kit.
- Hold <kbd>OCT-</kbd> to hit softly, <kbd>OCT+</kbd> to hit hard.
- To **mute a sound**, hold <kbd>GLO</kbd> and tap its white key. A lit key plays, an unlit key is muted.
- To **repeat a sound** in rhythm, hold <kbd>ARP</kbd> and its key. ROLL sets the speed (<kbd>GLO</kbd>, MASTER page).

## The kits

<p class="path"><span class="pl">GET THERE</span><kbd>PRESETS</kbd> turned, or <kbd>SEL</kbd>: <b>KIT</b> <i>KNOB 1</i></p>

| Kit | |
|---|---|
| **INIT** | the basic kit |
| **606** | small and dry |
| **707** | tight, with a clicky kick and a big clap |
| **808** | long deep kick, singing toms, cowbell |
| **909** | punchy kick, noisy snare, long crash |
| **BREAK** | an acoustic kit, for breaks. **SNARE 2** is the same snare hit softly, for ghost notes |
| **KIT 1 to KIT 4** | your kits |

**Making your kit**: change a sound. INIT and the factory kits never change: LoVE copies the kit into the first free KIT, applies your setting and switches to that copy. The screen shows **KIT 2 · FROM 808**, for example. If your four kits are already taken, it shows **INIT EDITED: 4 KITS USED** and nothing changes.

Your kits are saved with the project and stay there when you start a new project. Changing kit leaves the drums' volume, reverb and pan alone, as well as each sound's PAN, CHOKE and VELO.

## Programming the grid

@@PATH SEQ|GRID@@

**GRID** page: the **black keys** pick the sound, the **white keys** place its hits on 16 steps. <kbd>OCT-</kbd> and <kbd>OCT+</kbd> go to the previous or next 16 steps.

| Setting | What it does |
|---|---|
| SOUND | the sound |
| STEP | the step to set |
| LEVEL | how hard the hit is: OFF, GHOST, LIGHT, SOFT, MEDIUM, NORM, STRONG, HARD |
| PROB | the chance that the hit plays, from 100% to 10%, or every other loop (**1 OF 2**, **2 OF 2**) |

Hold <kbd>OCT+</kbd> to open the hit's sheet: RATCHET, NUDGE, FILL, MOVE, COPY, DELETE.

The **PATTERN** page sets the pattern's length and swing. The **SWING** page gives one sound a different swing: choose it with KNOB 1, then turn KNOB 2. On **AUTO**, it follows the pattern's.

## Editing a sound

Choose the sound with KNOB 1 on the SOUND page or with a black key. The other pages then set that sound.

| Page | Button | Settings |
|---|---|---|
| **SOUND** | <kbd>EDIT</kbd> | **SOUND** the sound, **TUNE** the pitch, **LOFI** the degradation, **LEVEL** the volume (−12 to +6 dB) |
| **SOURCE** | <kbd>EDIT</kbd> | **MODEL** the type of sound, **PITCH** the pitch, **WAVE** the wave, and a fourth setting that depends on the model (see below) |
| **HIT** | <kbd>EDIT</kbd> | the attack: **PUNCH** how far the pitch drops, **SWEEP** how long it takes, **SNAP** the click's level, **CLICK** its type |
| **MIX** | <kbd>EDIT</kbd> | **PAN**, **VELO** the response to how hard you hit, **CHOKE** which sounds cut each other (**KIT**: the hats; **A**, **B**, **C**: your own groups), and a fourth setting that depends on the model |
| **FILTER** | <kbd>LFO</kbd> | **TONE** the frequency, **RESO** the resonance, **TYPE** (LP, HP, BP, BP2, NOTCH, PEAK, LP2), **DRIVE** the drive |
| **AMP** | <kbd>ENV</kbd> | **ATTACK**, **DECAY** the length compared with the kit's (X1.0: the kit's own), **CURVE** the shape of the decay, **BEND** the shape of the pitch drop |
| **KIT** | <kbd>SEL</kbd> | **KIT** the kit, then **LEVEL**, **REVERB** and **PAN** of all the drums |
| **KIT 2** | <kbd>SEL</kbd> | **TUNE** and **DEC**: the pitch and length of all 16 sounds at once |

Changing MODEL loads that model's basic settings. The cell then takes its name on screen.

| MODEL | WAVE | 4th setting of SOURCE | 4th setting of MIX |
|---|---|---|---|
| DRUM | SINE, TRI, SAW, SQUARE, NOISE, PWM | **FM RAT**: the FM's ratio | **FM**: its amount |
| SNARE | the same | **COLOUR**: the noise's colour | **NOISE**: its amount |
| HAT, OPEN HAT | the same, plus **METAL** (drum machine hat) and **BRONZE** (real cymbal) | **SPREAD**: how far apart the metal's notes are; with BRONZE, **BODY**: the lows against the shine | **RING**; with BRONZE, **WASH**: the noise |
| CYMBAL | the same, plus **METAL**, **CRASH** and **RIDE** | **SPREAD**; with CRASH and RIDE, **BODY** | **RING**; with CRASH and RIDE, **WASH** |
| BELL (cowbell) | -- | -- | **RING**: the resonance |
| CLAP | -- | -- | **ROOM**: the room |

On CLAP, the HIT page sets **CLAPS** (how many hands) and **SPREAD** (how far apart they are).

## In MIDI

PULSE listens to channels 4 and 10.

- **Changing kit** by Program Change: 0 INIT, 1 to 4 the 606, 707, 808 and 909 kits, 5 BREAK, 6 to 9 KIT 1 to KIT 4.
- **Choosing the notes** with DR MAP (**MIDI 2** menu, KNOB 2): **GM** follows General MIDI (36 kick, 38 snare, 42 hat…); **PADS** puts the 16 sounds in order on notes 36 to 51.

# The sequencer {: .ch-love }

Each track has **16 patterns** of up to **128 steps**. Each pattern keeps its own sound. On the launch screen, a pattern is called a **clip**.

## Writing notes

@@PATH SEQ|NOTES@@

**With the piano roll** (NOTES page, on DUST, HALO and ACID):

- KNOB 1 **STEP** chooses the step. The keyboard's keys write notes there.
- KNOB 2 **NOTE** changes the pitch, KNOB 3 **LEN** the length, KNOB 4 **FORCE** the velocity.
- <kbd>PRESETS</kbd> zooms: 8, 16, 32 or 64 steps on screen.
- Hold <kbd>OCT+</kbd> to open the note's sheet: SLIDE, NUDGE, FILL, MOVE, COPY, DELETE.
- To erase a note from the pattern, hold <kbd>EDIT</kbd> and tap its key.

**Step by step**: hold <kbd>SEQ</kbd>. Each white key turns a step on or off.

- Turn <kbd>SELECT</kbd>, or use <kbd>OCT-</kbd> and <kbd>OCT+</kbd>, to go to the next 16 steps. The screen says which, for example **STEPS 17-32**.
- While you hold a step, the knobs set its note, velocity, ratchet and nudge. <kbd>PRESETS</kbd> adds a lock, <kbd>OCT+</kbd> a condition, <kbd>OCT-</kbd> clears it.

**The PATTERN page** sets the whole pattern: LEN its length, DIV its speed, SWING, and GATE the length of the notes.

## Recording as you play

- **Into a loop**: tap <kbd>REC</kbd> and play. Notes are added on each pass. A note played again in the same place replaces the one before.
- **With no set tempo**: in an empty project, tap <kbd>REC</kbd> and play freely. Recording starts on the first note. Tap <kbd>REC</kbd> on the first beat after your last bar: LoVE makes a loop of 1, 2 or 4 bars and works out the tempo.
- **Snapping the notes**: tap <kbd>REC</kbd> while stopped, then set KNOB 4 **QUANT**: OFF, 1/16, 1/8, 1/4, 16T or 8T. Your original playing is kept: you can change the grid or go back to OFF afterwards.
- **Erasing the clip**: hold <kbd>REC</kbd> for 2 s. <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> brings it back.

**Recording the knobs (MOTION REC)**: while recording and playing, turn a setting of the sound, or LEVEL, PAN, LO CUT or HI CUT on <kbd>HOME</kbd>. The movement is written step by step into the pattern. A pattern holds 32 values; beyond that, the screen shows **MOTION: LOCKS FULL**. <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> undoes the whole movement.

## Varying each step

| Tool | What it does |
|---|---|
| **Lock** | gives a setting a different value on that step only |
| **Condition** | plays the step only in some cases: during a fill (FILL) or outside one (NO FILL), one pass in 2, 3 or 4, or with a 10 to 90% chance (PROB). A chord plays whole or not at all |
| **Ratchet** | repeats the step quickly |
| **Nudge** | shifts the step slightly in time |
| **Accent**, **Slide** | plays louder, or slides to the next note. Mostly useful on ACID |

## The web editor's piano roll

<p class="path"><span class="pl">GET THERE</span>web editor, <b>Sequencer</b> tab <i>the B key changes mode</i></p>

| Mode | With the mouse |
|---|---|
| **SELECT** | **click**: select a note (<kbd class="ml">Shift</kbd> to add more). **Drag a note**: move it (<kbd class="ml">Alt</kbd> to copy it, <kbd class="ml">Ctrl</kbd> to leave the grid). **Drag its edge**: change its length or its start. **Drag on empty ground**: select an area. **Click on empty ground**: place the marker. **Double-click**: add or remove a note |
| **DRAW** | **click**: add a note. **Drag**: draw several notes. **Click or drag over notes**: remove them |

In both modes, a right-click removes a note.

| Keys | Effect |
|---|---|
| <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | move the selection |
| <kbd class="ml">Shift</kbd> + <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> | change the length |
| <kbd class="ml">Shift</kbd> + <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | move by an octave |
| <kbd class="ml">Ctrl+C</kbd> <kbd class="ml">Ctrl+X</kbd> <kbd class="ml">Ctrl+V</kbd> | copy, cut, paste at the marker |
| <kbd class="ml">Ctrl+D</kbd> | duplicate the selection, or double the pattern if nothing is selected |
| <kbd class="ml">Ctrl+U</kbd> | quantize the selection, or every note if nothing is selected |
| <kbd class="ml">Delete</kbd> · <kbd class="ml">Esc</kbd> | delete · deselect all |
| <kbd class="ml">Ctrl+Z</kbd> · <kbd class="ml">Ctrl+Y</kbd> | undo · redo |

- The **scale** menu tints the rows in the scale and dims the others: **auto**, **off**, or a key of your choice.
- Under the notes, drag the bars to set the **velocity**.
- Below that, the **locks** lane: choose a setting, drag to place values, right-click to remove them. A ● marks the settings that have some, including those recorded with MOTION REC.

Your changes go to the FM-1 as you make them.

# Clips and the song {: .ch-love }

A **clip** is one track's pattern. A **scene** is a row of four clips, one per track. There are 16 scenes.

A launched clip starts **on the next bar** and loads its own sound. What you change in a clip is kept when you launch another.

## The CLIPS screen

<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd> tapped: <b>CLIPS</b></p>

The screen shows one column per track and one row per scene. The keys are laid out the same way:

<div class="diagram">
<svg viewBox="0 0 640 236" role="img" aria-label="The FM-1's keys on the launch screen: 4 white keys a track, its 4 scenes; the first 4 black keys, the whole scenes">
<text x="94" y="24" text-anchor="middle" class="d-t" style="fill:#33A0FF;font-size:15px">DUST</text>
<text x="246" y="24" text-anchor="middle" class="d-t" style="fill:#9152FF;font-size:15px">HALO</text>
<text x="398" y="24" text-anchor="middle" class="d-t" style="fill:#F05CFF;font-size:15px">ACID</text>
<text x="550" y="24" text-anchor="middle" class="d-t" style="fill:#FFA24A;font-size:15px">PULSE</text>
<rect x="20" y="34" width="36" height="120" rx="3" fill="#33A0FF" opacity="1"/>
<text x="38" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="58" y="34" width="36" height="120" rx="3" fill="#33A0FF" opacity="0.55"/>
<text x="76" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="96" y="34" width="36" height="120" rx="3" fill="#33A0FF" opacity="0.55"/>
<text x="114" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="134" y="34" width="36" height="120" rx="3" fill="#33A0FF" opacity="0.55"/>
<text x="152" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="172" y="34" width="36" height="120" rx="3" fill="#9152FF" opacity="1"/>
<text x="190" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="210" y="34" width="36" height="120" rx="3" fill="#9152FF" opacity="0.55"/>
<text x="228" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="248" y="34" width="36" height="120" rx="3" fill="#9152FF" opacity="0.55"/>
<text x="266" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="286" y="34" width="36" height="120" rx="3" fill="#9152FF" opacity="0.55"/>
<text x="304" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="324" y="34" width="36" height="120" rx="3" fill="#F05CFF" opacity="1"/>
<text x="342" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="362" y="34" width="36" height="120" rx="3" fill="#F05CFF" opacity="0.55"/>
<text x="380" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="400" y="34" width="36" height="120" rx="3" fill="#F05CFF" opacity="0.55"/>
<text x="418" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="438" y="34" width="36" height="120" rx="3" fill="#F05CFF" opacity="0.55"/>
<text x="456" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="476" y="34" width="36" height="120" rx="3" fill="#FFA24A" opacity="1"/>
<text x="494" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="514" y="34" width="36" height="120" rx="3" fill="#FFA24A" opacity="0.55"/>
<text x="532" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="552" y="34" width="36" height="120" rx="3" fill="#FFA24A" opacity="0.55"/>
<text x="570" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="590" y="34" width="36" height="120" rx="3" fill="#FFA24A" opacity="0.55"/>
<text x="608" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="47" y="34" width="20" height="72" rx="2" fill="#FF4FB0" stroke="#0A0A0C" stroke-width="1"/>
<text x="57" y="98" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:12px">1</text>
<rect x="85" y="34" width="20" height="72" rx="2" fill="#FF4FB0" stroke="#0A0A0C" stroke-width="1"/>
<text x="95" y="98" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:12px">2</text>
<rect x="123" y="34" width="20" height="72" rx="2" fill="#FF4FB0" stroke="#0A0A0C" stroke-width="1"/>
<text x="133" y="98" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:12px">3</text>
<rect x="199" y="34" width="20" height="72" rx="2" fill="#FF4FB0" stroke="#0A0A0C" stroke-width="1"/>
<text x="209" y="98" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:12px">4</text>
<rect x="237" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<rect x="313" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<rect x="351" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<rect x="389" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<rect x="465" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<rect x="503" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<rect x="579" y="34" width="20" height="72" rx="2" fill="#0A0A0C" stroke="#0A0A0C" stroke-width="1"/>
<text x="20" y="182" class="d-s" style="fill:#3A3A42">white keys: each track's 4 clips, the first at the top of the screen</text>
<text x="20" y="204" class="d-s" style="fill:#3A3A42">pink keys 1 to 4: a whole scene, all 4 tracks at once</text>
</svg>
<p class="cap">The FM-1's keys when the CLIPS screen is open.</p>
</div>

| I want to… | Gesture |
|---|---|
| **Launch a clip** | tap its white key |
| **Launch a scene** | tap one of the first four black keys |
| **See the other scenes** | turn <kbd>SELECT</kbd> |
| **Make a clip** | tap the key of an empty cell |
| **Stop a clip** | tap the key of the clip that is playing. Tap it again to restart it |
| **Copy a clip or a scene** | hold its key and tap the destination's. If that one already has notes, **AGAIN: OVER** shows: tap again to replace it |
| **Erase** | hold the key and turn KNOB 1 **ERASE**. For a whole scene, **AGAIN: ERASE SCENE** shows: wait a moment, then turn one more notch |
| **Double or halve the length** | hold the key and turn KNOB 2 **SIZE** |
| **Transpose** (not PULSE) | hold the key and turn KNOB 3 **PITCH** |
| **Shift by a step** | hold the key and turn KNOB 4 **SHIFT** |
| **Go back to the clip as it was when launched** | hold its key and tap the F♯ on the right. If it was changed, **CHANGES LOST** shows: tap again to confirm |
| **Mute a track** | hold <kbd>GLO</kbd> and tap a black key from 1 to 4 |

The copies, erasures and changes above are undone with <kbd>EDIT</kbd> held + <kbd>OCT-</kbd>.

**On screen**: the clip that is playing is in full colour, with its progress. The one waiting for the bar blinks. A written clip is lit, an empty cell is dark. Six scenes show at a time: the four on the keys and their neighbours, in grey.

**A track muted** with <kbd>GLO</kbd> stays muted when you launch a scene. Launching one of its clips brings it back.

**Memory**: a clip holds up to **128 notes**, and all the clips together up to **4096**. If the screen shows **CLIP MEMORY FULL**, erase the clips you no longer use.

## Clips in the web editor

<p class="path"><span class="pl">GET THERE</span>web editor, <b>LIVE</b> tab, <b>Clips</b> card</p>

<div class="diagram">
<svg viewBox="0 0 640 276" role="img" aria-label="The web editor's Clips grid: a column per track, a row per pattern, the scenes on the right, mutes and STOP below">
<rect x="0" y="0" width="640" height="276" rx="10" fill="#1B1B20"/>
<text x="99.0" y="28" text-anchor="middle" class="d-t" style="fill:#33A0FF;font-size:15px">DUST</text>
<text x="213.0" y="28" text-anchor="middle" class="d-t" style="fill:#9152FF;font-size:15px">HALO</text>
<text x="327.0" y="28" text-anchor="middle" class="d-t" style="fill:#F05CFF;font-size:15px">ACID</text>
<text x="441.0" y="28" text-anchor="middle" class="d-t" style="fill:#FFA24A;font-size:15px">PULSE</text>
<text x="552" y="28" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">SCENE</text>
<text x="22" y="63" text-anchor="middle" class="d-s2">1</text>
<rect x="46" y="40" width="106" height="36" rx="5" fill="#33A0FF"/>
<rect x="52" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="58" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="160" y="40" width="106" height="36" rx="5" fill="#9152FF" opacity=".35"/>
<text x="172" y="63" class="d-l" style="fill:#fff">▶ P1</text>
<rect x="274" y="40" width="106" height="36" rx="5" fill="#F05CFF"/>
<rect x="280" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="286" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="388" y="40" width="106" height="36" rx="5" fill="#FFA24A"/>
<rect x="394" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="400" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="502" y="40" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="63" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 1</text>
<text x="22" y="105" text-anchor="middle" class="d-s2">2</text>
<rect x="46" y="82" width="106" height="36" rx="5" fill="#33A0FF" opacity=".35"/>
<text x="58" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="160" y="82" width="106" height="36" rx="5" fill="#34343C" stroke="#FF4FB0" stroke-width="2.5" stroke-dasharray="6 4"/>
<text x="172" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="274" y="82" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="388" y="82" width="106" height="36" rx="5" fill="#FFA24A" opacity=".35"/>
<text x="400" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="502" y="82" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="105" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 2</text>
<text x="22" y="147" text-anchor="middle" class="d-s2">3</text>
<rect x="46" y="124" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="160" y="124" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="274" y="124" width="106" height="36" rx="5" fill="#F05CFF" opacity=".35"/>
<text x="286" y="147" class="d-l" style="fill:#fff">▶ P3</text>
<rect x="388" y="124" width="106" height="36" rx="5" fill="#FFA24A" opacity=".35"/>
<text x="400" y="147" class="d-l" style="fill:#fff">▶ P3</text>
<rect x="502" y="124" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="147" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 3</text>
<text x="22" y="189" text-anchor="middle" class="d-s2">4</text>
<rect x="46" y="166" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="160" y="166" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="274" y="166" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="388" y="166" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="502" y="166" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="189" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 4</text>
<rect x="46" y="212" width="106" height="28" rx="5" fill="#34343C"/>
<text x="99.0" y="231" text-anchor="middle" class="d-l" style="fill:#CFCFD8">■ MUTE</text>
<rect x="160" y="212" width="106" height="28" rx="5" fill="#34343C"/>
<text x="213.0" y="231" text-anchor="middle" class="d-l" style="fill:#CFCFD8">■ MUTE</text>
<rect x="274" y="212" width="106" height="28" rx="5" fill="#34343C"/>
<text x="327.0" y="231" text-anchor="middle" class="d-l" style="fill:#CFCFD8">■ MUTE</text>
<rect x="388" y="212" width="106" height="28" rx="5" fill="#34343C"/>
<text x="441.0" y="231" text-anchor="middle" class="d-l" style="fill:#CFCFD8">■ MUTE</text>
<rect x="502" y="212" width="100" height="28" rx="5" fill="#CFCFD8"/>
<text x="552" y="231" text-anchor="middle" class="d-l" style="fill:#0A0A0C">■ STOP</text>
<rect x="46" y="253" width="14" height="14" rx="3" fill="#33A0FF"/><text x="66" y="264" class="d-s">playing (the bar: its loop)</text>
<rect x="261" y="253" width="14" height="14" rx="3" fill="#34343C" stroke="#FF4FB0" stroke-width="2" stroke-dasharray="3 2"/><text x="281" y="264" class="d-s">waits for the bar, blinks</text>
<rect x="486" y="253" width="14" height="14" rx="3" fill="#26262C" stroke="#55555E"/><text x="506" y="264" class="d-s">empty</text>
</svg>
<p class="cap">The clips' grid: four of the sixteen scenes.</p>
</div>

| I want to… | Gesture |
|---|---|
| **Launch a clip** | click its cell. It blinks until the bar |
| **Launch a scene** | click **▶** at the end of the row, or <kbd class="ml">Shift</kbd> + click one of its clips |
| **Mute a track** · **stop everything** | **■** under the track · **■ STOP** |
| **Copy, paste, duplicate, delete** | select the clip, then <kbd class="ml">Ctrl+C</kbd>, <kbd class="ml">Ctrl+V</kbd>, <kbd class="ml">Ctrl+D</kbd> or <kbd class="ml">Delete</kbd>. The right-click menu offers the same |
| **Name a clip** | right-click > **Name…** (6 characters) |
| **Name and colour a scene** | right-click its **▶** |
| **Choose a clip's sound** | right-click > **Clip sound…** |
| **Choose the track on the FM-1** | click the track's name |

Copying a clip also copies its sound. A PULSE clip only pastes onto PULSE. Names and colours show on the FM-1 and are saved with the project.

## Recording a song

<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd> tapped, then <kbd>ALGORITHM</kbd> one notch right: <b>SONG</b></p>

- **Key 1**: switches between the loop (LOOP) and the song (SONG).
- **Key 2**: **SONG REC** records the clips you launch and makes a song of them.
- You can also write it line by line: LINE the line, PAT the pattern, BARS the number of bars.

# Mixing and effects {: .ch-love }

## Mixing

**One track**: <kbd>HOME</kbd> sets the chosen track. LEVEL the volume, PAN the position, **LO CUT** takes lows away, **HI CUT** takes highs away.

@@PATH GLO|MIX@@

**All four tracks at once**: the **MIX** page gives each track a knob. <kbd>SELECT</kbd> chooses what they set: LEVEL, PAN, FILTER, CHO, DLY, REV. With **FILTER**, turn left to cut the highs, right to cut the lows.

**Mute and solo**: hold <kbd>GLO</kbd>, or open the **MUTE** page. A lit key plays.

| Keys | What they do |
|---|---|
| black 1 to 4 | mute DUST, HALO, ACID, PULSE |
| black 5 to 8 | solo one of those tracks |
| white 1 to 16 | mute one of PULSE's sounds |
| black 9 | a fill while it is held |
| black 10 | a one-bar fill |
| black 11 | tap tempo |

## The track's effects

@@PATH FX|FX@@

| Page | Settings |
|---|---|
| **PUNCH** 1/9 | the punch-ins on the keys (see below). KNOB 1 is the track's filter |
| **FX** 2/9 | **DST** drive, **CHO**, **DLY** and **REV** the sends to the chorus, delay and reverb |
| **DIST** 3/9 | the drive in detail. **TYPE**: TAPE, TUBE, AMP or FUZZ. **DST** the amount, the same as on the FX page, **TONE** the tone, **MIX** the balance. The lows stay clean |
| **TRANCE GATE** 7/9 | chops the track over 16 steps: **MODE** (GATE or STUT), **PAT** the pattern, **RATE** the speed, **DEPTH** the amount |
| **INSERT** 8/9 | an effect of the track's own. **TYPE**: SOFT, HARD, FOLD, FUZZ, CRUSH, PHASER, FLANGER or CHORUS. The three other knobs change with the effect |
| **INSERT 2** 9/9 | **MIX** the insert's balance |

Changing sound leaves the CHO, DLY and REV sends alone.

## Delay, reverb and chorus

All the tracks share them. Each track sets how much it sends.

- **CHORUS** 4/9: **TYPE** the character (WARM, WIDE, STRING or DETUNE), **RATE** the speed, **DEPTH** the depth, **TONE** the tone. DETUNE has no speed.
- **DLY** 5/9: **TIME** the time, **FDBK** the repeats, **TONE** the tone, **MIX** the level.
- **REVERB** 6/9: **SIZE** the size, **DAMP** how much the highs are damped.

**Ping-pong delay**: turn TIME past the longest time. The setting is then called **PING** and the echoes move from one side to the other. Turn back for the normal delay.

The delay lasts 0.74 s at most. At slow tempos the longest times are therefore not offered (1/4 below 81 BPM, for example). If you then slow the tempo down, the delay drops to half or a quarter of its time to stay in rhythm.

## The punch-ins

<p class="path"><span class="pl">GET THERE</span><kbd>FX</kbd> tapped: <b>PUNCH</b>, then a key <i>or FX held + a key, from any page</i></p>

Hold a key to put its effect on the whole mix. Let go to stop it.

<div class="punch">
<span>1/4</span><span>1/8</span><span>1/16</span><span>1/32</span><span>STUT</span><span>REV</span><span>STOP</span><span>HALF</span><span>LP</span><span>HP</span><span>PHONE</span><span>CRUSH</span><span>ALIAS</span><span>GATE</span><span>ECHO</span><span>WOBBL</span><span>-LOW</span><span>-MID</span><span>-HIGH</span><span>RWND</span><span>OCT+</span><span>FLANG</span><span>PAN</span><span>FREEZ</span><span>8T</span><span>MONO</span><span>FADE</span>
</div>

- <kbd>OCT-</kbd> sends the whole mix to the reverb (**REV THROW**), <kbd>OCT+</kbd> to the delay (**ECHO THROW**).
- <kbd>SELECT</kbd> sets the fade.
- From a controller's pads, how hard you hit doses LP, HP, PHONE, CRUSH, ALIAS, ECHO, WOBBL, OCT+, FLANG and PAN.

## The master

<kbd>GLO</kbd> holds the settings of the whole mix.

| Page | Settings |
|---|---|
| **TEMPO** 3/9 | **BPM** the tempo, **SWING**, **CLICK** the metronome |
| **MASTER** 4/9 | **VINYL** a vinyl effect, **DUCK** how far the mix drops under the kick, **FILTER** a DJ filter, **ROLL** the speed of the repeats |
| **GLUE** 5/9 | a compressor that ties the tracks together. **GLUE** the amount, **TRACK** a track, **GLUED** whether that track is compressed (**IN**) or not (**OUT**), **REDUCE** the reduction right now, in dB |
| **COLOUR** 6/9 | **TILT** more lows (left) or highs (right), **LOW** the level of the bass, **DRIVE** drive on the mix, **REDUCE** the limiter's reduction, in dB |
| **DUCK** 7/9 | DUCK's effect on **DUST**, **HALO** and **ACID**, from 0 to 100%, and **LEN** its length (1/16, 1/8 or 1/4) |
| **TEXTURE** 8/9 | a bed of sound under the mix: **SRC** the source, **LEVEL** the level, **TONE** the filter, **MOVE** the movement |
| **TEXTURE 2** 9/9 | **RATE** its rhythm, **WHEN** when it plays, **DUCK** whether it drops under the kick |

A track set to **OUT** on the GLUE page still triggers the compressor. With PULSE on OUT, for example, the other tracks breathe with the drums while the drums are not squashed.

<div class="tip" markdown="1">
**On the FM-1's speaker**, the drums are very weak while **SPEAKER LOWCUT** is OFF. To turn it on: <kbd>HOME</kbd> held, <kbd>SELECT</kbd> to **AUDIO**, KNOB 1 to ON. On headphones or speakers, leave it OFF.
</div>

# Projects and saving {: .ch-love }

The FM-1 holds **one project** at a time: each track's 16 patterns with their sounds, the song and the mix. Keep the others in the web editor.

## Saving

- **By itself**: when playback is stopped and you touch nothing for 2.5 s.
- **By hand**: hold <kbd>SAVE</kbd> for 1 s.

<div class="warn" markdown="1">
**The <kbd>SAVE</kbd> button blinks** while there are unsaved changes. Don't switch the FM-1 off then.
</div>

## New project, reload

<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd>, <kbd>ALGORITHM</kbd> one notch right, <kbd>SELECT</kbd> one notch: <b>PROJECT</b></p>

- KNOB 1 **SAVE**: saves.
- KNOB 2 **NEW**: opens an empty project.
- KNOB 3 **LOAD**: reloads the last save.

NEW and LOAD ask for confirmation if you could lose something.

**If the screen shows PROJECT NOT READ: KEPT**, the project comes from another version of LoVE and can't be opened. Version 0.9 B5.90 does not read projects from earlier versions. That project stays in memory and the autosave does not overwrite it: reinstall the version it came from to get it back. If you hold <kbd>SAVE</kbd>, the screen shows **AGAIN TO SAVE OVER IT**: only do it again if you want to replace it.

## Keeping several projects

In the web editor, the **Projects** tab has a library, stored in your browser. You can put the FM-1's project there or send it another one.

The **full backup** puts the project, your sounds, your samples and your DX7 banks in a single file. You can put everything back on the FM-1 from that file.

# Playing from a controller {: .ch-love }

You can plug in a MIDI keyboard, pads or knobs. The full list of CCs is in **appendix C**. Ready-made programs for the MiniLab 3 are in **appendix D**.

## Plug in and play

1. Connect the controller's MIDI out to the FM-1's **TRS MIDI** in, or go through a computer over USB.
2. Check that MIDI IN is on **TRACKS** (menu, **MIDI** section). It is the original setting.
3. Over TRS, set your keyboard to channel **1**: it plays the **chosen track**. To always play the same track, set it to that track's channel: **2** HALO, **3** ACID, **4** or **10** PULSE.

Over USB, channel 1 always plays DUST. Over TRS too, if notes come in on channels 2 to 4, from a sequencer for example.

## One program per track

If your controller has several programs, give each one a track's channel: **11** DUST, **12** HALO, **13** ACID, **14** PULSE. Set the pads to channel **15**.

- **The track follows**: touch a knob and the FM-1 goes to its track, except while recording. The keyboard (TRS, channel 1) plays it too.
- **No jumps**: the setting starts from its current value, wherever your knob is. If it no longer moves one way, turn the other way.
- **The screen shows** the name and value of what you turn.
- **The pads** launch the punch-ins, clips, scenes and HALO's chords. An empty clip or scene is not launched. While recording, an empty clip's pad makes a clip.

## Mixing the four tracks

These twelve CCs work on any channel:

| CC | DUST · HALO · ACID · PULSE |
|---|---|
| 20 · 21 · 22 · 23 | the **volume** |
| 24 · 25 · 26 · 27 | **LO CUT**: takes lows away as you turn up. On ACID: the **resonance** |
| 28 · 29 · 30 · 31 | **HI CUT**: takes highs away as you turn down. On ACID: the **filter's frequency** |

## Playback and recording

Over TRS, on channel **1**: CC **106** STOP, **107** PLAY, **108** REC, **109** TAP.

## Other options

- **MIDI LEARN**, if your controller's CCs can't be changed: hold <kbd>GLO</kbd> and tap <kbd>OCT+</kbd>, touch the setting on the FM-1, then turn the controller's knob.
- **Pressing the FM-1's buttons**: choose a channel with REMOTE (**MIDI 2** menu, KNOB 3). CCs 102 to 115 are then FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT− and OCT+. A value of 64 or more presses the button.
- **Playing the punch-ins on another channel**: choose it with FX CH (**MIDI 2** menu, KNOB 1), then play notes 53 to 79.

REMOTE and FX CH can't use channels 11 to 15. The FM-1 sends nothing to the controller: its lights don't follow what happens on the FM-1.

# The web editor {: .ch-love }

Open `editor.html` in Chrome, Edge or Opera on a computer, plug the FM-1 in over USB and click **Connect**. If the cable comes out, the page connects again as soon as it is back.

At the top, a bar keeps playback, recording, the **BPM** and the chosen track at hand. When you change a setting in the editor, the FM-1 opens the matching page.

| Tab | What it does |
|---|---|
| **LIVE** | play from the screen: clips, mix, punch-ins, keyboard and pads, master. It can also record the sound as WAV and map a controller (MIDI LEARN) |
| **Sound** | all the settings of the track's sound. You can compare two versions (A / B), copy, paste, draw a random sound and keep the result among your 32 sounds |
| **Sequencer** | the piano roll, or PULSE's grid, with MIDI file import and export |
| **Generators** | make patterns by genre (below) |
| **Mixer** | the tracks, delay, reverb, chorus and master |
| **Song** | the song, line by line |
| **Library** | your 32 sounds, your 16 favourites and the FM-1's sounds |
| **Samples** | send your samples to DUST (*DUST* chapter) |
| **Make a kit** | make a DUST kit from up to 16 WAV files (below) |
| **Drum kit** | choose and edit PULSE's kits. **Back to INIT** wipes every change made to one of your kits |
| **FM6 bank** | your banks of DX7 sounds (*HALO* chapter) |
| **Projects** | the project library and the full backup |
| **Settings** | the menu's and MIDI's settings |

During a transfer, the FM-1 shows **EDITOR BUSY** and does not save. If a transfer is interrupted, wait 10 s and start again.

## Making a kit for DUST

1. Drop your WAV files. The editor places them on the pads by their names (kick, snare, hh…).
2. Adjust each one's pitch, gain and length. **Match levels** brings the sounds to a similar volume.
3. Choose a slot and name the kit.
4. **Into DUST** sends it and plays it in KIT mode. **Send** only stores it in the slot.

## The generators

The **Generators** tab writes patterns for the four tracks from a genre.

1. Choose a **genre**. It sets the tempo, the key and the style.
2. Tick the **tracks** to write. The others keep their notes, and the generator takes them into account.
3. Click **🎲 GENERATE**, then **▶ LISTEN**. Do it as many times as you like: nothing is sent yet. A track's own 🎲 only redoes that track.
4. Click **SEND TO THE FM-1**. **↶ as before** puts the previous patterns back.

| Setting | What it does |
|---|---|
| **Key** and **scale** | minor, dorian, phrygian, major, harmonic minor or lydian |
| **steps** | the length: 16, 32, 64 or 128 steps |
| **density** | more or fewer notes |
| **variation** | how different the bars are |
| **groove** | the genre's feel: late snare, strummed chords, accents |
| **section** | suits the pattern to its place in the song: **MAIN** (normal), **INTRO**, **BUILD**, **DROP**, **BREAK** or **OUTRO** |
| **into** | the pattern to write to |
| **its tempo and swing** | the project takes the genre's |
| **take** | the result's number. The same number, with the same settings, gives the same pattern again |

| Genre | Style | Tempo and key |
|---|---|---|
| **ÉCLATS** | IDM, drill'n'bass | 168 BPM, D dorian |
| **VELOURS** | UK garage, 2-step | 132 BPM, F minor |
| **ABYSSE** | Deep techno, dub | 124 BPM, G phrygian |
| **NÉON** | French touch, outrun | 118 BPM, E minor |
| **ACIDE** | Acid house and techno | 126 BPM, A minor |
| **JUNGLE** | Jungle, drum'n'bass | 170 BPM, C minor |
| **BRUME** | Lo-fi hip-hop, boom bap | 88 BPM, D dorian |
| **MARTEAU** | Hardcore, gabber | 180 BPM, C# harmonic minor |
| **SOIE** | Deep house | 122 BPM, C dorian |
| **PAILLETTES** | French touch, filter house | 124 BPM, A dorian |
| **SPIRALE** | Hypnotic techno | 128 BPM, E phrygian |
| **ÉPURE** | Minimal, microhouse | 124 BPM, D minor |
| **AURORE** | Trance | 138 BPM, B minor |
| **GOUFFRE** | Dubstep | 140 BPM, F phrygian |
| **ACIER** | Neurofunk, dark drum'n'bass | 174 BPM, E minor |
| **ONDÉE** | Liquid drum'n'bass | 174 BPM, F# dorian |
| **MIRAGE** | Dreamwave | 92 BPM, G major |
| **SPECTRE** | Darksynth | 132 BPM, E minor |
| **PELLICULE** | Boards of Canada | 92 BPM, F major |
| **BRAISE** | Amapiano | 112 BPM, C# dorian |
| **BITUME** | Free party, hardtek, tribe | 176 BPM, E phrygian |
| **CHROME** | Electro, electroclash | 128 BPM, A minor |
| **ÉTHER** | Ambient | 80 BPM, D lydian |

# Settings and troubleshooting {: .ch-love }

## The menu

<p class="path"><span class="pl">GET THERE</span><kbd>HOME</kbd> <b>held 0.7 s</b> <i>SELECT chooses the section, HOME closes the menu</i></p>

| Section | Settings |
|---|---|
| **PANEL** | **LIGHTS**: how strong the backlight is. **KEYS**: which keys are lit. **NOTES**: the keys light up when the sequencer plays them. **KNOB ACCEL**: turning a knob fast moves it faster |
| **AUDIO** | **SPEAKER LOWCUT**: turn it on for the FM-1's speaker. **USB AUDIO** and **USB RATE**: the sound sent to the computer and its rate (44.1 or 48 kHz). **FILTER RESO**: the resonance of the tracks' filters |
| **REC** | **TRACK**: whether recording goes on when you change track. **START**: start on the first note (**NOTE**) or after a bar of clicks (**CLICK**). **DRUM PREVIEW**: hear a PULSE sound when you choose it in the grid |
| **MIDI** | **IN**, **GOT**, **OUT**, **BEND** (see below) |
| **MIDI 2** | **FX CH**, **DR MAP**, **REMOTE**, **LEARN CLEAR** |
| **SYNC** | **SYNC**, **CLOCK OUT** |
| **LOAD** | the processor's load, by track and by core |
| **SYSTEM** | **VERSION** (0.9 B5.90, for example) and **HARDWARE CALIBRATION**, the calibration of the buttons and knobs |

**Reading LOAD**: CORE 1 shows the average load and the highest since power-on, for example 71/93%. Past the mark, at 85%, LoVE cuts notes to avoid crackles. If that happens often, play fewer notes at once or remove some effects.

## MIDI settings

| Setting | Section | Choices |
|---|---|---|
| IN | MIDI | **TRACKS**: one channel per track. **SEL**: everything goes to the chosen track. **OFF** |
| GOT | MIDI | the last note or CC received: `13:45` means channel 13, CC 45 |
| OUT | MIDI | **OFF**, **KEYS** (the FM-1's keys) or **SEQ** (the keys and the sequencer). DUST, HALO and ACID go out on channels 1 to 3, PULSE on channel 10 |
| BEND | MIDI | the pitch bend range |
| FX CH | MIDI 2 | the punch-ins' channel |
| DR MAP | MIDI 2 | the drum notes: **GM** or **PADS** |
| REMOTE | MIDI 2 | the channel that presses the buttons |
| LEARN CLEAR | MIDI 2 | clears the MIDI LEARN mappings |
| SYNC | SYNC | **INT**: the FM-1's tempo. **EXT**: the MIDI clock received, with START and STOP |
| CLOCK OUT | SYNC | sends the MIDI clock over USB, when SYNC is on INT |

## If the FM-1 doesn't start properly

| At power-on, hold | Effect |
|---|---|
| <kbd>OCT-</kbd> | **RESCUE**: <kbd>PLAY</kbd> starts with an empty project, without erasing yours. <kbd>REC</kbd> goes to USB download mode |
| <kbd>PLAY</kbd> | the **m-bootloader** menu, to reinstall |
| <kbd>OCT-</kbd> + <kbd>OCT+</kbd> | the calibration of the buttons and knobs |

If LoVE restarts by itself, open **SYSTEM** in the menu before switching off and write down the message shown.

## Known issues

- **A MIDI note stays stuck**: send CC 123 (ALL NOTES OFF) or stop playback with <kbd>PLAY</kbd>.
- **SOFT PAD lacks attack in a fast arpeggio**: turn **ATK** down (<kbd>ENV</kbd>) or choose a snappier sound.

# Appendix A · HALO's DX7 sounds {: .ch-pad .annex }

<div class="padlist" markdown="1">
<div markdown="1">
### PADS HISTO

@@PADS1@@
</div>
<div markdown="1">
### PADS LIBRES

@@PADS2@@
</div>
<div markdown="1">
### PADS HOMMAGES

@@PADS3@@
</div>
<div markdown="1">
### KEYS DX7

@@PADS4@@
</div>
</div>

# Appendix B · Finding a setting {: .ch-love .annex }

Every setting from A to Z, with its button, its page and its knob: **K1** to **K4** for <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd>. The tracks are given when the page does not exist on all of them.

@@INDEX@@

# Appendix C · The MIDI CC map {: .ch-love .annex }

@@CCMAP@@

# Appendix D · Arturia's MiniLab 3 {: .ch-love .annex }

@@MINILAB@@

# Appendix E · Credits and licences {: .ch-love .annex }

- **LoVE** is a modified version of **SLOOP 3** (isod89, GPL-3.0), which descends from SLOOP 2.8 and Felucca (Leo Kuroshita, Hügelton Instruments). LoVE is free, non-commercial and under the **GPL-3.0** licence.
- **Drums**: Sonic Potions' **LXR-02** engine, through the FM-1 port **Tack** (oikoaudio), under the GPL-3.0 and the Sonic Potions licence.
- **Generators**: ideas from X0X-RMX (Grids, TB-3PO), SHIFL, MYCEL-8 and ALTER; Grids table by Mutable Instruments.
- **DX7 sounds**: Yamaha (HISTO), SynprezFM and Dexed, GPL-3.0 (LIBRES and KEYS), the learnfm community, authors unknown (HOMMAGES). The HOMMAGES are not the artists' own sounds. For commercial redistribution, the HISTO and HOMMAGES banks must be removed. Detailed sources: `docs/PADS-DX7.md`.
- **m-bootloader**, **M-Flasher** and the pi32v2 toolchain: Julius Vitkauskas (MIT).
- **Fonts**: Inter and Barlow Condensed, SIL Open Font License 1.1.

LoVE is not made or endorsed by M-VAVE or Arturia. Installing third-party firmware is at your own risk.
