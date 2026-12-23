# Welcome to LoVE {: .ch-love }

**LoVE** is a free firmware for the **M-VAVE FM-1**. It turns it into a live groovebox with **four fixed tracks**, one instrument each, played on the FM-1's keys and from Arturia's **MiniLab 3**, with no computer. LoVE is a fork of **SLOOP 3** (isod89): it keeps its sequencer, piano roll, MIDI editing and web editor, and replaces everything else with four chosen instruments.

<div class="tracks4" markdown="1">
<div class="t sample" markdown="1">
<span class="n">1</span>
**DUST**
The sampler: your sounds and your breaks, sliced or played as an instrument.
</div>
<div class="t pad" markdown="1">
<span class="n">2</span>
**HALO**
Six-operator FM, with 96 hand-picked DX7 pads.
</div>
<div class="t bass" markdown="1">
<span class="n">3</span>
**ACID**
A home-made 303: CUTOFF, RESO, ENV MOD, accent and slide.
</div>
<div class="t drums" markdown="1">
<span class="n">4</span>
**PULSE**
The LXR-02 drum engine: 16 sounds, each with its own shape.
</div>
</div>

## Reading this manual

The four tracks are called **DUST**, **HALO**, **ACID** and **PULSE**, as on the FM-1's screen and in the web editor (before 0.9: SAMPLE, PAD, BASS and DRUMS). Each track has its colour, and this manual uses it: blue for DUST, violet for HALO, magenta for ACID, peach for PULSE. LoVE pink marks what concerns the whole song (the MAIN page, the brand).

The FM-1's buttons are written like this: <kbd>PLAY</kbd>, <kbd>EDIT</kbd>. The MiniLab 3's controls like this: <kbd class="ml">Pad 1</kbd>, <kbd class="ml">Encoder 3</kbd>. A button **tapped** is pressed and let go; a button **held** stays pressed during the gesture.

LoVE moves fast. Each feature therefore carries a mark:

| Mark | What it means |
|---|---|
| <b class="st ok">AVAILABLE</b> | in the current LoVE firmware (the `main` branch) |
| <b class="st pr">PENDING</b> | written and tested, in a pull request waiting for your go-ahead |
| <b class="st plan">PLANNED</b> | designed and approved, not yet programmed. The manual describes the plan |

<div class="warn" markdown="1">
**LoVE is in beta.** It has run on a real FM-1 since 3 December 2026 (installed with M-Flasher), and everything is also tested on a computer (the PC "twin" that runs the whole firmware). Hardware testing goes on. Keep a full backup of your FM-1 before installing (chapter *Installing LoVE*).
</div>

# Hardware and connections {: .ch-love }

## What you need

- an **FM-1** with **m-bootloader** installed (the safety net, next chapter);
- a **USB data cable** (not a charge-only one);
- **Chrome, Edge or Opera** on a computer, for installing and for the web editor (not Safari, iPhone or iPad: they lack Web MIDI);
- to play from the controller: a **MiniLab 3** and a **5-pin DIN MIDI to TRS mini-jack** cable (type A).

## Connections

<div class="diagram">
<svg viewBox="0 0 640 180" role="img" aria-label="Connections: MiniLab 3 to FM-1 over DIN to TRS, FM-1 to computer over USB">
<rect x="10" y="40" width="170" height="100" rx="8" fill="#1B1B20"/><text x="95" y="85" text-anchor="middle" class="d-t">MiniLab 3</text><text x="95" y="108" text-anchor="middle" class="d-s">DIN MIDI out</text>
<rect x="250" y="40" width="150" height="100" rx="8" fill="#0A0A0C"/><text x="325" y="85" text-anchor="middle" class="d-t">FM-1</text><text x="325" y="108" text-anchor="middle" class="d-s">LoVE</text>
<rect x="470" y="40" width="160" height="100" rx="8" fill="#34343C"/><text x="550" y="85" text-anchor="middle" class="d-t">Computer</text><text x="550" y="108" text-anchor="middle" class="d-s">web editor, install</text>
<line x1="180" y1="90" x2="250" y2="90" stroke="#FF4FB0" stroke-width="4"/><text x="215" y="78" text-anchor="middle" class="d-l">DIN → TRS</text>
<line x1="400" y1="90" x2="470" y2="90" stroke="#7A7A86" stroke-width="4" stroke-dasharray="8 5"/><text x="435" y="78" text-anchor="middle" class="d-l">USB</text>
<text x="435" y="160" text-anchor="middle" class="d-s2">optional on stage</text>
</svg>
</div>

- **MiniLab 3 → FM-1**: the MiniLab's DIN MIDI out into the FM-1's TRS MIDI in. This is the stage setup: no computer.
- **FM-1 → computer** (USB): to install LoVE, use the web editor, record the sound (the FM-1 is a USB sound card), or receive MIDI from the computer. On the computer, its MIDI port is called **FM-1 LoVE**. The FM-1 also charges over this cable.
- **Powering the MiniLab alone**: a USB charger is enough according to one user, but Arturia describes its DIN socket as a pass-through from the computer. To be checked at the first try; otherwise a small USB MIDI host will do.

## MIDI channels

In LoVE, **the MIDI channel is the track**. That is all you need to remember to plug in a keyboard.

| Channel | Track | Note |
|---|---|---|
| 1 | DUST | |
| 2 | HALO | |
| 3 | ACID | |
| 4 | PULSE | notes play the 16 sounds |
| 10 | PULSE too | the usual drum channel |
| others | the track chosen on the FM-1 | MIDI IN set to TRACKS |

# Installing LoVE {: .ch-love }

LoVE installs over USB, two ways: from a web page through **m-bootloader** (as SLOOP 3 does), or with **M-Flasher**, M-VAVE's own tool. m-bootloader (Julius Vitkauskas, open source) checks every firmware before starting it; if an install is interrupted, the FM-1 opens a recovery menu instead of hanging.

## Once: m-bootloader

1. Switch the FM-1 on holding <kbd>PLAY</kbd>. If a **BOOT APP · DOWNLOAD MODE · MIDI MODE** menu appears, m-bootloader is there: move on.
2. If not, install it with **M-Flasher** (Windows, macOS, Linux): put the FM-1 in USB download mode, **back up the whole flash**, then write `fm1-uboot.boot` (latest m-bootloader release). Only the boot area is written.

## Installing

1. Open LoVE's installer page (`installer-fm1.html`, made by the build) in Chrome, Edge or Opera. It wears LoVE's colours and credits SLOOP 3.
2. Switch the FM-1 on holding <kbd>PLAY</kbd>, choose **MIDI MODE**, plug in USB, click **Connect**. The page finds the FM-1 by itself.
3. **Backup**: the whole flash (1 MB) goes to your downloads. Nothing is written.
4. **Install**: about a minute. The package is read and checked in full before anything is erased. The FM-1 restarts on LoVE. Turn MASTER up gently.

## Another way: M-Flasher <b class="st ok">AVAILABLE</b>

The build also makes `build/fw/LoVE.fwsc`, a package in M-VAVE's format.

1. Put the FM-1 in USB download mode and open M-Flasher.
2. **Back up the whole flash** first.
3. Write `LoVE.fwsc`. M-Flasher keeps the FM-1's boot area.

<div class="tip" markdown="1">
**Tried on a real FM-1** on 3 December 2026: installed with M-Flasher in download mode, LoVE starts and plays. Keep your backup at hand all the same.
</div>

<div class="tip" markdown="1">
**Going back**: restore the backup made before installing, with M-Flasher. Everything comes back as it was.
</div>

## At power-on

<b class="st ok">AVAILABLE</b> LoVE has its own start: a title screen, the glossy heart in volume (the pages' own) and the word **LoVE** drawn, in the four tracks' colours. A button, key or knob stops the animation.

On the TRACKS screen, <kbd>HOME</kbd> tapped again stays on TRACKS, the four tracks (LEVEL, PAN, LO CUT, HI CUT): LoVE no longer has a visualiser or colour themes. The start-up animation with its heart remains (since 0.9 B5.74 the heart is no longer on the pages: the sound comes before the animation). The battery: three steady bars on the cell; charging (a computer or a charger), the bars it holds and the next one blinking.

# Getting started {: .ch-love }

## The golden rule: tap or hold

On the FM-1, every button has two lives:

- **tapped**, it opens its **pages** (tapped again: its first page; <kbd>SELECT</kbd> turned walks them; at the bottom right of the screen, the page and its place, for example **GLUE 5/9**). The four knobs <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd> set the four values shown;
- **held**, it opens its **layer**: the 16 white keys become 16 tiles on the screen (four rows of four) and the knobs its four settings. A layer held + <kbd>HOME</kbd> tapped: the layer stays open (**LOCK**), both hands free.

## The four navigation controls

| Button | Role |
|---|---|
| <kbd>ALGORITHM</kbd> (turned) | picks the **track** (1 DUST, 2 HALO, 3 ACID, 4 PULSE). It stops at track 1 and track 4 |
| <kbd>PRESETS</kbd> (turned) | changes the track's **sound** and opens **SOUNDS** (the sounds by category), the only way into that list |
| <kbd>SELECT</kbd> (turned) | the next or previous page of the button tapped (one button = one domain, each page has one way in) |
| <kbd>HOME</kbd> | tapped: the **TRACKS** screen (the four tracks: LEVEL, PAN, LO CUT, HI CUT; <kbd>SELECT</kbd> the tempo); held 0.7 s: the menu |
| <kbd>SAVE</kbd> | tapped, from any page: the clip **launch** screen |

The chapter *The map of the controls* shows every page of every button.

## Your first groove in six moves

1. <kbd>HOME</kbd>: the TRACKS screen. <kbd>ALGORITHM</kbd> to **PULSE** (track 4).
2. <kbd>SEQ</kbd> tapped: PULSE's grid (**GRID**). The **black keys** pick the sound (KICK, SNARE…), the **white keys** are the 16 steps. Put four kicks on 1, 5, 9, 13.
3. <kbd>PLAY</kbd>. Add a snare on 5 and 13, hats on the even steps.
4. <kbd>ALGORITHM</kbd> to **ACID**. <kbd>REC</kbd> tapped: play a line on the keys, it records over the loop. <kbd>REC</kbd> to stop.
5. <kbd>EDIT</kbd> tapped: the **303** page (1/4), turn <kbd>KNOB 1</kbd> (CUT) and <kbd>KNOB 3</kbd> (ENV): that is the 303.
6. <kbd>ALGORITHM</kbd> to **HALO**, <kbd>PRESETS</kbd>: pick a DX7 pad in **PADS HISTO**, lay down a chord.

The project saves itself (stopped, after 2.5 s without a touch).

# The screen and its colours {: .ch-love }

The FM-1's screen (240 × 240 pixels) follows the **LoVE charte**: a black ground, one colour a track, white for values. You know where you are without reading.

## One colour a track, five shades

<div class="swatches" markdown="1">
<div class="sw sample"><b>DUST</b><i>Blue · #3D8CFF</i></div>
<div class="sw pad"><b>HALO</b><i>Violet · #7E5CFF</i></div>
<div class="sw bass"><b>ACID</b><i>Magenta · #F046F0</i></div>
<div class="sw drums"><b>PULSE</b><i>Peach · #FF9A8C</i></div>
<div class="sw love"><b>MAIN</b><i>LoVE pink · #FF4FB0</i></div>
<div class="sw rec"><b>REC</b><i>Red · #FF2A3D</i></div>
</div>

Each colour has five shades, from the ground to the full colour. They always mean the same thing:

| Shade | Meaning on screen |
|---|---|
| 1 | an empty cell |
| 2 | a full cell, at rest |
| 3 | frames and bars |
| 4 | values |
| 5 | what is playing |

The neutrals are the ground: **N0** LoVE black (ground), **N1** graphite (tiles), **N2** slate (rules, empty), **N3** pewter (labels), **N4** mist (secondary text), **N5** white (values). Text is always white or black, never colour on colour. The four hues also differ in lightness, so they stay readable with colour blindness.

## The knob you turn <b class="st ok">AVAILABLE</b>

On the settings pages, the four values sit along the top of the screen, and **a value never shows twice**: the knob you turn goes white, where it is. The middle of the screen shows what the sound does (a filter curve, an envelope, an LFO, as one 2 px line over a faint fill); a page with no drawing shows its four knobs as faders, with their values (since 0.9 B5.74, in place of the heart). **One colour per screen**, the track's: gauges, dials and knob names take it; values and text take a pale tint of the track, and only the knob you turn goes white.

**Tabs**: at the foot of each settings page, its button's pages line up as tabs (like <kbd>GLO</kbd> > **MIX**), the one you are on lit; when there are too many they scroll, a faint mark at the edge says more are there. At the top, the track's name and its sound replace the number. **FX** > **PUNCH** and **GLO** > **MUTE** have theirs right of the knobs; NOTES and CLIPS have none (no room).

Everything sits on one grid: the track number is centred in its box (the battery just below), each knob name lines up with its value, and the PULSE grid is centred on the screen.

## Messages

- **What just changed** (a mode, a value, a sound's name) is written in the page's title line, underlined, for 1.5 s.
- **What matters** (a save you asked for, a confirmation such as AGAIN TO ERASE, a project received from the editor) shows on a dark band underlined in the track's colour; **an error**, underlined in red.

## The planned screens <b class="st plan">PLANNED</b>

With the Push-style control (chapter *The MiniLab 3*), the screen becomes a Push display:

- **MAIN**: the four tracks with their sound, level and pattern (the playing column in white); at the bottom, the MiniLab's 8 encoders, each name in the colour of the track it touches.
- **A track's page**: the header takes the track's colour; four dashes tell the parameter bank; eight cells follow the encoders' layout.
- **Session view**: the 4 tracks × 8 rows grid. A white frame shows the two rows under the MiniLab's pads.

# The map of the controls {: .ch-love }

This chapter says **which physical button leads to which page**. The chapters after it repeat the way at the head of each setting, in a **GET THERE** strip.

## Reading the map

- **One button = one domain**: each page has one way in. A button **tapped** reopens the page you left it on; **tapped again**, it goes back to its **first page**. <kbd>SELECT</kbd> **turned** goes forward or back one page. **Right after changing track**, the tapped button reopens the same page on the new track (NOTES stays NOTES, for example).
- **The landmark**: at the bottom right of the screen, the page's name and its place among the button's pages, for example **GLUE 5/9**. The numbers on this map are the same.
- A page only shows on the tracks that have it: <kbd>EDIT</kbd>'s **FILTER** only exists on ACID, and PULSE has its own pages under each button. On ACID and DUST, <kbd>EDIT</kbd> has 4 pages; on HALO, 3. The sounds' list (**SOUNDS**) only opens from <kbd>PRESETS</kbd>.
- On every page, <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd> set the four values along the top of the screen, left to right, in the map's order.
- A button **held** opens its **layer** (pink box on the map): it lasts as long as the button is held.

## Diving into the menus: the reflexes

1. **Track first.** <kbd>EDIT</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd>, <kbd>FX</kbd>, <kbd>SEL</kbd>, <kbd>ARP</kbd> and <kbd>SEQ</kbd> set **the chosen track**: turn <kbd>ALGORITHM</kbd> before you dive. The title's colour tells you which. <kbd>GLO</kbd> sets the whole song, whatever the track.
2. **Read the landmark.** Bottom right: the page and its place (**GLUE 5/9**). That is how deep you are in the button.
3. **One tap = back to the start.** The button reopens the page you left it on; tapped again, its first page. <kbd>SELECT</kbd> turned reaches the others.
4. **Holding = a layer, for as long as the move.** It goes when you let go. To keep it open: hold, tap <kbd>HOME</kbd> (**LOCK**); any other button closes it.
5. **Lost? <kbd>HOME</kbd>.** Tapped: the TRACKS screen, the starting point. <kbd>SAVE</kbd> tapped: the clip launcher, wherever you are. Held 0.7 s: the machine's menu (screen, lights, audio, recording, MIDI…); <kbd>HOME</kbd> closes it.
6. **Nothing is final.** <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> undoes the last three writes.

<div class="tip" markdown="1">
**On PULSE**, each button has its own domain, no duplicates: <kbd>EDIT</kbd> the chosen sound (SOUND → SOURCE → HIT → MIX), <kbd>SEL</kbd> the kit (KIT → KIT 2: the whole kit's TUNE and DEC), <kbd>LFO</kbd> its filter (FILTER), <kbd>ARP</kbd> the **ROLL**, <kbd>ENV</kbd> its envelope (AMP), <kbd>SEQ</kbd> the notes (GRID → PATTERN → SWING). Mutes: <kbd>GLO</kbd> held, or <kbd>GLO</kbd> > **MUTE**. A knob a voice lacks shows **--**.
</div>

## I want to…: 34 ways

<kbd>SELECT</kbd> notches are counted from the button's first page (the button tapped again goes back there). Trust the landmark, in the right-hand column (bottom right of the screen, or a layer's title).

| I want to… | Moves | On screen |
|---|---|---|
| Change track | <kbd>ALGORITHM</kbd> turned | **the track's name, in its colour** |
| Change sound | <kbd>PRESETS</kbd> turned (the full list opens) | **SOUNDS** |
| Open up the 303's filter | ACID track, <kbd>EDIT</kbd>: KNOB 1 CUT, 2 RES, 3 ENV | **303 1/4** |
| Change the ACID filter's character | ACID track, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> two notches, KNOB 1 | **FILTER 3/4** |
| Pick a HALO pad by number | HALO track, <kbd>EDIT</kbd>, KNOB 1 SOUND | **PAD 1/3** |
| Cut a break into slices | DUST track, <kbd>EDIT</kbd>, KNOB 1 MODE to SLICE, KNOB 4 SLICES | **SLICE 1/4** |
| Shape the sound's envelope | <kbd>ENV</kbd>: KNOB 1 to 4 ATK DEC SUS REL (on HALO: MOTION, VELO; on ACID: DEC, ACCDEC, SOFT, RANGE) | **ENV** |
| Modulate with the LFO | <kbd>LFO</kbd>: its speed; <kbd>SELECT</kbd> two notches: its depths | **LFO 1/3 · LFO DEST 3/3** |
| Send the track to reverb | <kbd>FX</kbd>, <kbd>SELECT</kbd> one notch: KNOB 4 REV (or <kbd>GLO</kbd> > MIX) | **FX 2/7** |
| Add drive to the track | <kbd>FX</kbd>, <kbd>SELECT</kbd> one notch: KNOB 1 DST; an insert: three notches, KNOB 1 TYPE | **FX 2/7 · INSERT 4/7** |
| Chop the track in rhythm | <kbd>FX</kbd>, <kbd>SELECT</kbd> two notches | **TRANCE GATE 3/7** |
| Throw an effect on the whole mix | <kbd>FX</kbd> tapped, then a key, while it is held | **PUNCH 1/7** |
| Set the tempo | <kbd>HOME</kbd>, <kbd>SELECT</kbd> turned; or <kbd>GLO</kbd>, <kbd>SELECT</kbd> two notches: KNOB 1 BPM | **TEMPO 3/9** |
| Mute or solo a track | <kbd>GLO</kbd> held: black 1–4 mute, 5–8 solo | **MUTE** |
| Mix the four tracks | <kbd>GLO</kbd> tapped, <kbd>SELECT</kbd>: the row (LEVEL PAN FILTER CHO DLY REV) | **MIX 1/9** |
| Pump under the kick | <kbd>GLO</kbd>, <kbd>SELECT</kbd> six notches: KNOB 1–3 DUST HALO ACID | **DUCK 7/9** |
| Glue the mix | <kbd>GLO</kbd>, <kbd>SELECT</kbd> four notches: KNOB 1 GLUE | **GLUE 5/9** |
| Colour the master | <kbd>GLO</kbd>, <kbd>SELECT</kbd> five notches: TILT, LOW, DRIVE | **COLOUR 6/9** |
| Pick the scale and key | <kbd>SEL</kbd>: KNOB 1 ROOT, 2 SCALE | **SEL 1/2** |
| Play chords from one key | <kbd>SEL</kbd> held: a chord per white key | **KEY** |
| Start an arpeggio | <kbd>ARP</kbd>: KNOB 1 MODE, 2 RATE | **ARP 1/2** |
| Write notes | <kbd>SEQ</kbd>: the piano roll | **NOTES 1/2** |
| Change the pattern's length | <kbd>SEQ</kbd>, <kbd>SELECT</kbd> one notch: KNOB 1 LEN | **PATTERN 2/2** |
| Program the drums | PULSE track, <kbd>SEQ</kbd>: black keys = the sound, white = the steps | **GRID** |
| Mute a drum sound | <kbd>GLO</kbd> held: its white key (lit = playing) | **MUTE** |
| Shape a drum sound | PULSE track, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> one notch, then FILTER, HIT, AMP, MIX | **SOURCE 2/6** |
| Launch a clip or a scene | <kbd>SAVE</kbd> tapped: a white key (4 a track) launches a clip, one of the first 4 black keys a scene | **LAUNCH** |
| Copy a clip | same screen: hold its key, tap another's | **DUST 1 → 3** |
| Record a knob's moves | <kbd>REC</kbd> + <kbd>PLAY</kbd>, turn a setting of the track's sound | **MOTION REC** |
| Save the project | <kbd>SAVE</kbd>, <kbd>SELECT</kbd> two notches, KNOB 1 | **PROJECT** |
| Snap recording to a grid | <kbd>REC</kbd> while stopped (REC READY): KNOB 4 QUANT | **QUANT 1/16** |
| Set the MIDI input | <kbd>HOME</kbd> held 0.7 s, <kbd>SELECT</kbd> to MIDI: KNOB 1 IN | **MENU · MIDI** |
| Switch on the speaker correction | <kbd>HOME</kbd> held 0.7 s, <kbd>SELECT</kbd> to AUDIO | **MENU · AUDIO** |
| Undo | <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> (three levels) | **UNDONE** |

## The MiniLab 3's controls

The MiniLab 3 has no menus of its own: it plays the tracks and turns the FM-1's settings. To have one of its buttons open an FM-1 page, set it to CC on the **REMOTE** channel (menu > **MIDI 2**, KNOB 3): it then presses the matching FM-1 button. 64 or more: pressed; below: released.

| On the MiniLab 3 | What it reaches on the FM-1 |
|---|---|
| <kbd class="ml">Keyboard</kbd> | the notes of its channel's track (1 DUST, 2 HALO, 3 ACID, 4 PULSE), or the track picked with MIDI IN **SEL** |
| <kbd class="ml">Pads</kbd> (channel 10, notes 36–51) | PULSE's 16 sounds (DR MAP **PADS**); the slices when DUST is on SLICE |
| <kbd class="ml">Encoders</kbd> <kbd class="ml">Faders</kbd> | the track's settings by CC (chapter *The MiniLab 3*); any other setting by **MIDI LEARN** |
| CC 102 · 103 · 104 · 105 | <kbd>FX</kbd> · <kbd>SEL</kbd> · <kbd>ENV</kbd> · <kbd>LFO</kbd> |
| CC 106 · 107 · 108 · 109 | <kbd>EDIT</kbd> · <kbd>GLO</kbd> · <kbd>HOME</kbd> · <kbd>SAVE</kbd> |
| CC 110 · 111 · 112 · 113 | <kbd>ARP</kbd> · <kbd>SEQ</kbd> · <kbd>PLAY</kbd> · <kbd>REC</kbd> |
| CC 114 · 115 | <kbd>OCT-</kbd> · <kbd>OCT+</kbd> |
| Notes 53–79 on **FX CH** | the 27 punch-ins, as <kbd>FX</kbd> held + a key |

A button sent twice in a row acts as a second tap: the next page. A pad held in CC mode holds the button: its layer.

## The FM-1's buttons {: .newpage }

@@MAP@@

**The keys**: 27 keys from F3 to G5, 16 of them white. On the melodic tracks they play notes; on PULSE each white key plays one of the 16 sounds; in a held layer the 16 white keys are the screen's 16 tiles.

**Undo**: <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> (three levels), <kbd>OCT+</kbd> redoes.

# Track 1 · DUST, the sampler {: .ch-sample }

The DUST track plays **your sounds**, three ways, chosen with <kbd>EDIT</kbd> KNOB 1 **MODE**: **SAMPLE**, a sample played as an instrument; **SLICE**, the parts of one sample or loop, one per key; **KIT**, a whole sample on each key, like a Drum Rack. The MODE stays when you change the source. The screen draws the waveform: the loop lit in SAMPLE, the cuts and the part played in SLICE, the 16 cells and the one played in KIT. Choosing a MODE goes to the first of your slots that fits it (a kit for KIT) and the screen says so (**KIT · name**).

## SAMPLE mode <b class="st ok">AVAILABLE</b>

@@PATH EDIT|SAMPLE@@

<kbd>EDIT</kbd> tapped, page **SAMPLE** (1/4: MODE, SAMPLE, TUNE, LOOP) then **TONE** (2/4: CUT, BITS, DRIVE):

| Setting | What it does |
|---|---|
| SAMPLE | the sound: one of your instruments U1–U24 (a slot with one sample or several key zones; DUST has no factory sounds: an empty slot reads **NONE**, silence) |
| TUNE | the pitch, in semitones |
| BITS | the resolution, in bits: from 16 (clean) down to 4 (most crushed); fewer bits, more lo-fi grit |
| LOOP | OFF: the sample once; ON: looped while the note is held |
| CUT | a low-pass filter |
| DRIVE | drive |

## SLICE mode <b class="st ok">AVAILABLE</b>

SLICE plays **like an MPC**:

- the **16 white keys** play slices 1 to 16, and <kbd>OCT+</kbd> gives the next 16 (17 to 32). The black keys are silent;
- a **controller's pads** (channel 10, notes 36 to 51, both MiniLab banks) play the slices while the DUST track is chosen, and the drums otherwise;
- to **repeat a note**, use the **ROLL**: <kbd>ARP</kbd> held + a key.

In MIDI on channel 1, note 60 is slice 1. The sequencer plays the slices in the order you write.

@@PATH EDIT|SLICE@@

<kbd>EDIT</kbd> tapped, page **SLICE** (1/4: MODE, SOURCE, PITCH, SLICES) then **PLAY** (2/4: TRIG, BACK, DECAY, TONE); **START** (the slice on the first key) is on **VOICE 2**. The screen draws the waveform, its cuts and the slice played.

| Setting | What it does |
|---|---|
| SOURCE | a sound or break from your slots U1–U24 (empty: **NONE**) |
| SLICES | **4, 8, 16, 32** equal slices, **AUTO** (one per hit, found for you) or, for a break sent from the editor, its cuts |
| PITCH | faster = higher |
| TRIG | **ONE** the slice to its end; **GATE** while the key is held; **LOOP** looped while it is held |
| START (VOICE 2) | shifts the slices along the keys |
| BACK | backwards |
| DECAY | a fade over the slice (127: none) |
| TONE | a gentle filter |

<div class="tip" markdown="1">
A one-bar break sent with its tempo and SLICES 16: the slices fall on the steps, playing the 16 in order gives the bar back.
</div>

## KIT mode <b class="st ok">AVAILABLE</b>

@@PATH EDIT|KIT@@

Like a Drum Rack: **a whole sample on each white key**. The screen shows the 16 cells, named, and lights the one playing. <kbd>EDIT</kbd> tapped, page **KIT** (1/4: MODE, SOURCE, VOLUME, PITCH) then **PLAY** (2/4: PLAY, DECAY, BACK, TONE). VOLUME, PITCH, PLAY and DECAY are **the last played cell's**: play a key, then set it.

| Setting | What it does |
|---|---|
| SOURCE | a kit from your slots U1–U24 (made in the web editor, **Make a kit** tab; empty: **NONE**) |
| VOLUME | the cell's level |
| PITCH | its pitch, ±24 semitones |
| PLAY | **ONE** played whole; **GATE** while the key is held; **LOOP** looped while held; **TOGGLE** one tap starts the loop, another stops it |
| DECAY | its fall (OFF: whole) |
| BACK · TONE | backwards, the filter: for the whole kit |

In the web editor, **Samples** > **KIT** tab, each cell of a kit gets a name and settings (NAME, PLAY, VOLUME, PITCH, DECAY) and goes with the kit.

## Your samples: 24 slots <b class="st ok">AVAILABLE</b>

LoVE's new sampler (after MASIF) replaces SLOOP's 4 slots with **24 slots of any size**, sharing **372 KB** of memory. Each sample takes just the room it needs: up to about 26 s at 22 kHz for a single one. A whole drum kit fits in one slot.

- On the FM-1, each slot shows **its sample's name**.
- Your 4 old samples are kept as they are.
- The web editor shows a **memory map** with the free room, in KB and in seconds.

## Sending a sample or a break (web editor)

**Samples** tab, three tabs like the three modes: **SAMPLE**, **KIT**, **SLICE**. Each lists your slots of that kind: **EDIT** reads the slot back from the FM-1 to rework it, **PLAY ON DUST** puts it on the track in that mode, **DELETE** frees its room, **+ NEW** makes one. In SAMPLE, the **ROOT NOTE** is picked by note name, or **DETECT** finds it (to 1/16 of a semitone). For a new slot, choose an audio file (or **● RECORD** from the computer's input), set START and END, listen, reverse, loop. **RENAME** (or a double-click on the slot in "On your FM-1") changes a slot's name without touching the sound. An instrument with several zones (key ranges) goes in the SAMPLE tab. For a break, **as a BREAK (slices)**:

- cut it with **AUTO** (a slice per hit, up to 8, 12 or 16), **GRID** (4, 8 or 16 equal slices) or by hand (double-click adds or removes a cut; **SNAP 1/16** puts the cuts on the 16ths);
- say how many bars it lasts: the tempo shows;
- **Send to the FM-1**: the break goes into the slot and, if you leave the boxes ticked, onto the DUST track (SLICE mode) or onto **PULSE** as a kit (slice 1 on the first pad, up to 16), with the pattern that plays it back and its tempo.

## From the MiniLab 3 <b class="st plan">PLANNED</b>

**DUST** page: the encoders drive the SOUND bank (sample or slice, start, length, pitch, cutoff, reso, decay, direction), then ENV + LFO, then FX. The pads play the sample's 16 slices or notes. The faders become **START**, **LENGTH**, **CUTOFF**, **LEVEL**.

# Track 2 · HALO, the FM {: .ch-pad }

The HALO track is **six-operator FM** (the FM6 engine), compatible with DX7 voices. LoVE adds **96 DX7 pads**, hand-picked and levelled.

## The 96 DX7 pads <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span><kbd>PRESETS</kbd> turned: <b>SOUNDS</b> <i>the only way in</i></p>

<kbd>PRESETS</kbd> opens **SOUNDS**, an iPod classic style list in the track's colour: 7 rows on show out of the page's 16, numbered within the category, following the current sound. The current sound sits on a shaded band with a **>**, a favourite has a pink dot, a scroll bar runs on the right, an empty place reads **--**. <kbd>PRESETS</kbd> picks and scrolls; the keys always **play** the chosen sound so you can try it, they never change the sound; a KNOB turned keeps the list open; KNOB 1 **CAT** the category, 2 **PAGE**, 3 **MOVE** (to order your FAVS), 4 **FAV** adds the sound to or removes it from the favourites. On HALO and ACID the factory sounds sit in **a single FACTORY category**, ordered by kind (basses, keys, organs, pads, plucks, stabs…). **On DUST**, SOUNDS lists **your slots** U1–U24 in three categories, **KITS**, **SLICES** and **SAMPLES** (an empty category doesn't show); choosing one puts DUST in the right MODE. **On PULSE**, SOUNDS lists the **9 kits** (INIT, KIT 606… KIT 909, KIT 1… KIT 4).

The pads sit in three categories of 32:

| Category | Origin | Good to know |
|---|---|---|
| **PADS HISTO** | Yamaha's factory voices (DX7 ROM, VRC cartridges) | STRINGS 1, SYN-ORCH (Queen), VOICES… |
| **PADS LIBRES** | the SynprezFM compilation shipped with Dexed (GPL-3.0) | the safest to redistribute |
| **PADS HOMMAGES** | community tributes (Eno, Vangelis, Jarre…) | authors unknown; not the artists' own patches |

<b class="st ok">AVAILABLE</b> A 4th bank, **KEYS DX7**, adds 32 keyboards: pianos (1–8), electric pianos (9–20), clavinets and harpsichord (21–24), organs (25–29), mallets (30–32). It also comes from SynprezFM (Dexed, GPL-3.0): PTCH 131 to 162, MIDI bank 12.

Every pad was played and measured: a chord held 4 s, then released. Each has its **trim** so it sounds as loud as the others. The full list is in the appendix.

**Other ways to pick a pad**: the **SOUND** setting (<kbd>EDIT</kbd> page **PAD** 1/3, KNOB 1: P1 to P128); in MIDI, **Bank Select 9, 10 or 11** (12 for KEYS) then a Program Change 0–31 on channel 2.

## The FM settings <b class="st ok">AVAILABLE</b>

@@PATH EDIT|PAD@@

HALO's settings are named for what they do. <kbd>EDIT</kbd> tapped, pages **PAD** (1/3: SOUND, BRIGHT, GRIT, WIDTH); its envelope under <kbd>ENV</kbd> (MOTION, VELO):

| Setting | What it does |
|---|---|
| SOUND | the voice: F1–F8 (factory), B1–B27 (your bank), P1–P96 (LoVE's pads), P97–P128 (the KEYS) |
| BRIGHT | brightness: the modulators' level (more = brighter) |
| MOTION | motion: the voice's envelopes, slower or quicker |
| WIDTH | width: detune between voices (thickness) |
| GRIT | grit: the looped operator's feedback |
| VELO | touch response (velocity) |

The algorithm and the operators' ratios come from the chosen voice; they are no longer on the pages (a project that changed them keeps them).

<kbd>SELECT</kbd> turned, as on DUST: **VOICE** (VOICES: POLY / MONO / LEGATO, GLIDE, TYPE, NOTE), **VOICE 2** (TRIM, DETUNE; pan is on <kbd>HOME</kbd>, mute on <kbd>GLO</kbd>). The LFO is under <kbd>LFO</kbd>.

**No dead knobs**: HALO plays its operators' envelopes, so on HALO <kbd>ENV</kbd> opens its **ENV** page: **MOTION** (slower or quicker) and **VELO**; **ENV DEST** keeps PITCH only, and the LFO to volume (AMP) is hidden.

## Your own DX7 voices

<b class="st ok">AVAILABLE</b> You have **8 banks** of 32 voices (a whole DX7 file), each with its own name. In the web editor, **FM6 bank** tab: pick the bank (1 to 8), name it (10 letters), then **Load DX7 voices (.syx)**. If the bank is empty the 32 voices go into B1–B32 by themselves. **Save the bank to the FM-1**: each bank shows in SOUNDS as a category under its name (no name: **DX7**, **DX7 2**…), its voices by name. Bank 1 is your former bank; each saved bank takes 8 KB of the sample room. PTCH B1–B27 plays the slots of the bank the track's sound comes from (B28–B32 are chosen in SOUNDS). Changing sound keeps the mixer's CHO DLY REV sends. **HALO factory bank** fills the chosen bank with 32 new voices (basses, brass, leads, bells, plucked strings, winds; none of the FM-1's 128, levels matched), then save it to the FM-1: it shows in SOUNDS as **HALO**. The MiniLab's MOD strip doses the track's LFO (LFO page: RATE, WAVE; LFO DEST: PITCH for vibrato, AMP for tremolo, or both): down, no LFO; up, all of it.

## Chords, scale and arpeggio <b class="st ok">AVAILABLE</b>

@@PATH SEL|SEL@@

- <kbd>SEL</kbd> tapped, page **SEL** 1/2: the key (ROOT), the scale (SCALE: CHROM, MAJ, MIN, DOR, MIX, PENTA, MPENTA, HARM, PHRY, LYD, BLUES…), **KEYS** (KNOB 3) (OFF, SNAP: wrong notes pulled into the scale, WHITE: the white keys play the scale) and **CHORD** (one key plays a chord). Page **SEL 2** 2/2: **PITCH** (transpose), **STRUM** (the chord's notes one after the other, up to 120 ms; below 0, from the top down) and **SMOOTH** (voice leading: the next chord moves as little as it can).
- <kbd>SEL</kbd> held: chords on the white keys, the **CHORD+** (7th, sus4, 9th, inversion…) on the black ones.
- <kbd>ARP</kbd> tapped, page **ARP** 1/2: 15 modes (UP, DN, UPDN, RND, ORD, REPEAT, CONV, DIVG, PINKY, THUMB, WALK, CHORD…), RATE from 1/4 to 32T, OCT, GATE; page **ARP 2** 2/2: SWING, PROB, HOLD, ORDER. On PULSE, <kbd>ARP</kbd> opens the ROLL, <kbd>SEL</kbd> opens the KIT (PULSE chapter).

## OMNI mode <b class="st plan">PLANNED</b>

The HALO track played **like an Omnichord**. OMNI turns on with one button.

| Zone | Role |
|---|---|
| **Left** (adjustable split, F3–C4 by default) | the **chord buttons**: the white keys are the scale's degrees I to VII, the black ones the CHORD+ modifiers |
| **Right** | the **harp**: each key is a string, the chord's notes going up over 2 to 3 octaves |

- **CHORD HOLD**: the chord holds as a pad under the harp until the next one.
- **STRINGS**: RING (a string keeps its note) or FOLLOW (it moves to the new chord).
- **AUTO STRUM**: a chord change plays an arpeggio locked to the tempo.
- **LAYOUT**: SPLIT (default) or FOMNI (black keys = chords, white = harp).
- The same split on the MiniLab 3, and the ACID can **follow the chord's root** live.

## From the MiniLab 3 <b class="st plan">PLANNED</b>

**HALO** page: banks FM (ALG, FB, modulators, DTUN, the pad chosen), ENV + FILTER, CHORDS (chord, colour, strum, voicing, arpeggio), FX. Pads A: 8 chords of the scale (I to VII + octave); pads B: HOLD, colour triad / 7th / 9th, OMNI. Faders: **ATTACK**, **RELEASE**, **CUTOFF**, **REVERB**.

# Track 3 · ACID, the 303 {: .ch-bass }

The ACID track is **a 303** written for LoVE: monophonic, a held note slides into the next, and the three knobs that matter come first.

## The settings <b class="st ok">AVAILABLE</b>

@@PATH EDIT|303@@

<kbd>EDIT</kbd> tapped, pages **303** (1/5: CUT, RES, ENV, ACCENT), **MORE** (2/5: WAVE, DRIVE, SLIDE, TRIM), **FILTER** (3/5: FILTER, SAT, TRACK, MUFFLE), **VOICE** (4/5: SUB, PW, FM, VOICES), **VOICE 2** (5/5: NOTE). Its envelope under <kbd>ENV</kbd>: DEC, ACCDEC, SOFT, RANGE. On 303 and FILTER the screen draws the filter curve (CUT, RES); on ENV, the envelope (SOFT, DEC).

| Setting | What it does |
|---|---|
| **CUT** | the filter's cutoff, from 150 Hz (closed, dull) to 5 kHz |
| **RES** | resonance: up high, the filter whistles, then sings, and never blows up; the lows get thinner without vanishing |
| **ENV** | ENV MOD: how far the envelope opens the filter on each note |
| DEC | that envelope's length |
| ACCENT | accent strength (accented steps open further and hit harder; accents close together climb on one another, the 303's "wow"). A note played at velocity 127 (keyboard, take, piano roll) is accented |
| WAVE | **SAW**, **REESE** (two detuned saws), **808** (a sine with a long tail, set by DEC) or **SQR** (square) |
| DRIVE | drive after the filter |
| SLIDE | the glide time between two tied notes, even in semitones, up as well as down |
| **FILTER** | page 3/5, KNOB 1: the filter's character. **DIODE** (default): the ladder's diodes squash the loud peaks, the resonance keeps ringing; **PURE**: the clean 303 filter; **ANALOG**: a hard squash. Kept with the sound; in the web editor, the ACID sound's FILTER knob. **SAT**, next to it: the filter's saturation, from 100 % (its grit) to 0 (a clean sound, whatever the filter) |
| TRACK | the filter follows the keyboard: the higher the note, the more it opens |
| FM | the oscillator modulates the cutoff: a sharper bite |
| MUFFLE | a soft clip on the VCA that rounds and thickens |
| SUB | a square one octave down |
| PW | the square's width (WAVE SQR); on REESE, the detune |
| VOICES · NOTE | the voice mode and note priority |
| ACCDEC | the decay of accented notes |
| SOFT | a soft attack for unaccented notes |
| RANGE | DEC's range: **303** (the original) or **WIDE** (30 ms to 3 s) |
| TRIM | the track's level |

**No dead knobs**: the 303 has its own envelope, so on ACID <kbd>ENV</kbd> opens its **ENV** page: DEC, ACCDEC, SOFT, RANGE (the depth, ENV, stays on the 303 page). Voice settings that do nothing on the 303 are not on its pages: the LFO to pitch and volume, GLIDE and TYPE (the glide is SLIDE), DETUNE; PAN is on HOME, MUTE on GLO. In **LFO DEST**, the 4th slot is empty on ACID.

The track's factory sounds: **ACID 303**, **ACID SQR**, **CLEAN SQR** (a clean square, without the diodes' squash), **DEEP 303**, **SCREAM 303**, **808 BASS**, **REESE**.

## Writing an acid line

- **Accent** and **slide** are set per note, in the piano roll (<kbd>SEQ</kbd> tapped: NOTES; <kbd>OCT+</kbd> held opens the note's sheet: SLIDE, NUDGE, FILL…) or in the web editor (ACCENT and SLIDE boxes).
- Two overlapping notes slide into each other (LEGATO mode, automatic on the 303).
- Stay in the project's scale (<kbd>SEL</kbd>): KEYS SNAP pulls wrong notes in.

<div class="tip" markdown="1">
For the classic acid move: RES around 100, ENV around 90, CUT low, then bring CUT up while it plays. ACCENT high + a few accents on the off-beats.
</div>

## The ACID generator <b class="st plan">PLANNED</b>

A 16-step 303 line in the project's scale, with gates, accents and slides (after TB-3PO). Settings: density, slide %, accent %, octave range. It can **avoid or double the kick**, take the drums' accents, play the HALO chord's root. See the chapter *The generators*.

## From the MiniLab 3 <b class="st plan">PLANNED</b>

**ACID** page: banks 303 (CUTOFF, RESO, ENV MOD, DECAY, ACCENT, wave, drive, tuning), GENERATOR, FX. Pads A: 8 notes of the scale; pads B: ACCENT, SLIDE, OCT−, OCT+ and 4 generator gestures. **The 4 faders become the 303's four knobs**: CUTOFF, RESO, ENV MOD, DECAY.

# Track 4 · PULSE, the drums {: .ch-drums }

The PULSE track plays the **LXR-02** engine (Sonic Potions, ported to the FM-1 by Tack): a synthesised drum machine, 16 sounds, each with its own shape, as on an Elektron track.

## The 16 sounds <b class="st ok">AVAILABLE</b>

One sound per white key, in this order:

<div class="drumgrid">
<span>1 KICK</span><span>2 KICK 2</span><span>3 SNARE</span><span>4 CLAP</span>
<span>5 HAT</span><span>6 OPEN HAT</span><span>7 PEDAL</span><span>8 RIM</span>
<span>9 SNARE 2</span><span>10 LOW TOM</span><span>11 HI TOM</span><span>12 CRASH</span>
<span>13 RIDE</span><span>14 SHAKER</span><span>15 CONGA</span><span>16 COWBELL</span>
</div>

A closed or pedal hat chokes the open hat. The sounds of one LXR engine play one hit at a time (as real hats do).

## Kits

Like a Drum Rack, PULSE has **nine kits**: **INIT**, four factory kits **606**, **707**, **808**, **909**, and your **KIT 1 to KIT 4**. On the **KIT** page (<kbd>SEL</kbd>), KNOB 1 goes from one to the next (INIT, 606, 707, 808, 909, KIT 1… KIT 4); **PRESETS** turned opens, from any PULSE page, the same **SOUNDS** list as the other tracks, with the 9 kits. PULSE is **all synthesis** (the LXR engines): a kit of **samples** is played on DUST, in **KIT** mode (DUST chapter).

| Kit | |
|---|---|
| **INIT** | LoVE's base kit (its 16 LXR engines). It never changes: always the same starting point |
| **606 707 808 909** | the classic drum machines' character with PULSE's engines, tuned sound by sound: **808** long booming kick, singing toms, rimshot, maracas, cowbell; **909** punchy kick, noisy snare, bright clap, long crash; **606** small dry kit; **707** tight, clicky kick, big clap, tambourine. Since 0.9 B5.54 their hats and cymbals sound closer to the machines, and the 808 has its own clap (four hands close together, then a small room) and a rimshot that rings instead of clicking; since 0.9 B5.55 the 707 and 909 rimshots are tuned (a knock, no longer a click) and the 909 clap sits lower, near 1.5 kHz. They never change either |
| **KIT 1 to KIT 4** | your kits, each a copy of INIT that you sculpt cell by cell |

**Sculpt without losing INIT**: if you touch a cell while INIT or a factory kit plays, LoVE copies it into the first KIT still blank, makes the change there and switches to it; the screen shows **KIT 2 · FROM INIT** or **KIT 2 · FROM 808** (for example). With all four taken: **INIT EDITED: 4 KITS USED**, and nothing changes. On a KIT, every setting is kept in that kit.

Kits are **kept with the project**; **NEW** keeps them too (a new project starts on INIT, your kits stay). A project from before 0.9 B5.20 whose drums had been edited opens on **KIT 1**, which holds its sounds. Each sound's **PAN**, **CHOKE** and **VELO**, and the drums' level, reverb and pan stay with the track: changing kit leaves them alone.

**And your samples?** Since 0.9 B5.51, PULSE no longer plays samples: the SAMPLE model and the USR kits are gone, so that every cell stays a real engine. A kit of samples (a gabber kick, your hits) goes on **DUST**, **KIT** mode: one sample per key, each with VOLUME, PITCH, PLAY and DECAY. In the web editor, **Make a kit** tab, **INTO DUST** puts it there in one go. An older project opens without losing a track: a SAMPLE cell takes back its key's own sound, drums on a USR kit come back on PULSE.

## The drum pages <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span>on PULSE, <kbd>SEQ</kbd>: <b>GRID → PATTERN → SWING</b>; <kbd>EDIT</kbd>: <b>SOUND → SOURCE → HIT → MIX</b>; <kbd>SEL</kbd>: <b>KIT → KIT 2</b>; <kbd>LFO</kbd> FILTER; <kbd>ENV</kbd> AMP; <kbd>ARP</kbd> ROLL</p>

<kbd>SELECT</kbd> turned moves from page to page:

| Page | What it sets |
|---|---|
| **GRID** (the grid) | the **black keys** pick the sound, the **white keys** are the page's 16 steps for that sound. KNOB 1 SOUND, 2 STEP, 3 **LEVEL** (OFF: no hit, then 7 notches GHOST, LIGHT, SOFT, MEDIUM, NORM, STRONG, HARD), 4 **PROB** in notches (100, 90, 70, 50, 30, 10 %, 1 OF 2, 2 OF 2: every other loop); <kbd>OCT-</kbd> / <kbd>OCT+</kbd> the page; <kbd>OCT+</kbd> held: the hit's sheet (RATCHET, NUDGE, FILL, MOVE, COPY, DELETE) |
| **KIT** (<kbd>SEL</kbd>) | KNOB 1 **KIT** the kit (**INIT**, **606**, **707**, **808**, **909**, **KIT 1** to **KIT 4**), 2 **LEVEL** the drums' level, 3 **REVERB** their send, 4 **PAN** |
| **KIT 2** (<kbd>SEL</kbd>, 2/2) | the whole kit's **TUNE** and **DEC**: the 16 sounds higher or lower, shorter or longer in one move |
| **SOUND** | KNOB 1 the sound, 2 its TUNE, 3 its **LOFI**, 4 its LEVEL (−12 to +6 dB) |
| **SOURCE** | KNOB 1 **MODEL** the sound's model: DRUM, SNARE, CLAP (LoVE's own clap: filtered noise, a few close strikes then the room; it has its own voice and plays along with the snare), HAT, OPEN HAT, CYMBAL, BELL (LoVE's bell, a cowbell: two squares, a strike then the ring) (a new model starts from its own values); 2 **PITCH**; 3 **WAVE**: SINE, TRI, SAW, SQUARE, NOISE, PWM; 4 **RATIO**, shown as **FM RAT** (DRUM), **COLOUR** (SNARE, CLAP) or **METAL** (hats, cymbal) |
| **FILTER** (<kbd>LFO</kbd>) | its curve drawn; **TONE** (the cutoff), **RESO**, **TYPE** (LP, HP, BP, BP2, NOTCH, PEAK, LP2), **DRIVE** |
| **HIT** | the attack: **PUNCH** (the pitch envelope), **SWEEP** (how long it falls), **SNAP** (the attack click), **CLICK** (SNAP, OFFSET or a transient T1, T2…) |
| **AMP** (<kbd>ENV</kbd>) | its envelope drawn; **ATTACK**, **DECAY** (its length against the kit's, X0.06 to X15; X1.0: the kit's own; 8 steps up double it, 8 down halve it), **CURVE** (the decay's shape, linear to exponential), **BEND** |
| **MIX** | **PAN**, **VELO** (velocity sensitivity), **CHOKE** (KIT: the hats as before; A, B, C: sounds of one group cut each other), **GRIT**, shown as **FM** (DRUM), **NOISE** (SNARE, CLAP) or **RING** (hats, cymbal) |

On **FILTER** and **AMP**, the screen draws the chosen sound: its filter curve, or its envelope (rise, fall, curve), in one clean line. The bottom of the screen names the track and the sound (**PULSE SNARE**). A cell keeps its pad's name (KICK, SNARE…) while it plays its own model; with another MODEL, it takes the name of what it plays (e.g. **CYMBAL**), at the foot of the screen, on the pads and on the SOUND knob. <kbd>ARP</kbd> opens the **ROLL** (<kbd>ARP</kbd> held + a key repeats the sound; its rate: <kbd>GLO</kbd> > **MASTER**). Since 0.9 B5.55 the sound's length (**DECAY**) is on AMP with its envelope, and **LOFI** on SOUND; FILTER and AMP follow the chosen sound (SOUND's KNOB 1 or a black key). A knob the model has no use for shows **--**.

**Muting a sound**: <kbd>GLO</kbd> held (or <kbd>GLO</kbd> > **MUTE**): a white key mutes its sound or brings it back (lit = playing). Or <kbd>EDIT</kbd> held + a black key: **MUTE** mode, the white keys mute their sound (not saved).

**Soft or hard hits**: <kbd>OCT-</kbd> / <kbd>OCT+</kbd> held while you play.

## In MIDI

Channel 4 or 10. **Menu > MIDI 2**, the drum notes setting: **GM** (36 kick, 38 snare, 42 hat…) or **PADS** (notes 36 to 51: the 16 sounds in order, ideal for the MiniLab's pads).

## From the MiniLab 3 <b class="st plan">PLANNED</b>

**PULSE** page: banks KIT (kit, tuning, decay, level), SOUND HIT (the LXR settings of the last sound played, Elektron-style), FX. The pads play the 16 sounds; in **STEPS** mode they are the chosen sound's 16 steps. The faders become a kit mixer by family: **KICKS**, **SNARES + CLAP**, **HATS + CYMBALS**, **PERCS**.

# The sequencer {: .ch-love }

SLOOP 3's whole sequencer: **16 patterns per track**, up to **128 steps**, each pattern with its own sound.

## Writing

@@PATH SEQ|NOTES@@

- **Step by step**: <kbd>SEQ</kbd> held, a key per step; <kbd>SELECT</kbd> goes from one block of 16 steps to the next (1–16, 17–32… up to 113–128, as long as the clip; the title says **STEPS 17-32**), as <kbd>OCT-</kbd> / <kbd>OCT+</kbd> do, and on a synth the first 8 black keys; the knobs stay <kbd>SEQ</kbd>'s (NOTE, QUANT, GATE, STEPS). A step held: KNOB note, velocity, ratchet, nudge, and <kbd>SELECT</kbd> the tempo; <kbd>PRESETS</kbd> a lock; <kbd>OCT+</kbd> its condition, <kbd>OCT-</kbd> clears it.
- **NOTES**, the full-screen piano roll: <kbd>SEQ</kbd> tapped, page **NOTES** 1/2. The keys write the step; KNOB STEP, NOTE, LEN, FORCE; <kbd>PRESETS</kbd> the zoom (8, 16, 32, 64 steps); <kbd>OCT+</kbd> held, the note's sheet: SLIDE, NUDGE, FILL, MOVE, COPY, DELETE. **Erasing a note**: <kbd>EDIT</kbd> held + its key (<kbd>EDIT</kbd> tapped alone no longer erases).
- **PATTERN**: <kbd>SEQ</kbd>, <kbd>SELECT</kbd> one notch, page 2/2 (on PULSE too, after GRID): LEN (length), DIV (speed), SWING, GATE. On PULSE, one notch more: **SWING**, each sound's own swing (KNOB 1 **SOUND**, or a key; KNOB 2 **SWING**: **AUTO** follows the pattern's, else 0 to 100): a hat that sways over a straight kick.

## The web editor's piano roll <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span>web editor, <b>Sequencer</b> tab <i>the B key switches mode</i></p>

Two modes, as in Ableton:

| Mode | Mouse |
|---|---|
| **SELECT** | click a note: select it (<kbd class="ml">Shift</kbd>: add or remove); drag it: move the selection (<kbd class="ml">Alt</kbd>: a copy; <kbd class="ml">Ctrl</kbd> held: off the grid); its right edge: the length, its left edge: the start; drag on empty ground: a box; click on empty ground: the insert marker; double-click: add or remove a note |
| **DRAW** | click: a note; drag: notes painted along the grid; click or drag over notes: they go |

In both modes, a right-click on a note removes it.

| Keys | Effect |
|---|---|
| <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | move the selection |
| <kbd class="ml">Shift</kbd> + <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> | the length |
| <kbd class="ml">Shift</kbd> + <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | an octave |
| <kbd class="ml">Ctrl+C</kbd> <kbd class="ml">Ctrl+X</kbd> <kbd class="ml">Ctrl+V</kbd> | copy, cut, paste at the marker |
| <kbd class="ml">Ctrl+D</kbd> | duplicate the selection; with nothing selected, double the pattern |
| <kbd class="ml">Ctrl+U</kbd> | quantize the selection (every note when nothing is selected) |
| <kbd class="ml">Delete</kbd> · <kbd class="ml">Esc</kbd> | delete · deselect all |
| <kbd class="ml">Ctrl+Z</kbd> · <kbd class="ml">Ctrl+Y</kbd> | undo · redo |

The **scale** menu: **auto**, **off**, or a root in major or minor. Rows outside the scale are dimmed, rows inside it tinted, the root marked, and the scale's name shows at the top right of the piano roll.

Under the notes, a lane sets the **velocity** (drag the bars). Below it, the **locks** of the value chosen: dragging sets a lock, a right-click removes it. Everything goes to the FM-1 as you work; <b>↶</b> undoes in the editor, and on the FM-1 it is <kbd>EDIT</kbd> held + <kbd>OCT-</kbd>.

## Recording as you play

- <kbd>REC</kbd> then play: the notes add to the loop. **A note played again where it already is takes its place**: a chord played every loop is written once.
- **QUANT**, the track's grid: <kbd>REC</kbd> armed while stopped (REC READY), KNOB 4: **OFF** (exactly as played), **1/16** (default), **1/8**, **1/4**, **16T**, **8T**. The take is kept as played; QUANT places it on playback, so you can change the grid afterwards. Kept with the project.
- **MOTION REC**: recording and playing, a setting of the sound turned on the recorded track (its pages, and LEVEL, PAN, LO CUT, HI CUT on <kbd>HOME</kbd>) is written as a lock on the step playing: the move plays back step by step. The whole move is undone at once (<kbd>EDIT</kbd> + <kbd>OCT-</kbd>). 32 locks per pattern; past that, **MOTION: LOCKS FULL**. In the web editor (**Sequencer**), the locks list marks each recorded setting with a ● and how many; while recording, the locks lane updates every second, and can be touched up with the mouse.
- **The free take**: on an empty project, <kbd>REC</kbd> then play (PLAY FREELY). The take starts on your first note. Press <kbd>REC</kbd> on the "1" after your last bar: LoVE makes a loop of 1, 2 or 4 bars at the tempo you played.
- <kbd>REC</kbd> held 2 s: the track's clip is erased (<kbd>EDIT</kbd> + <kbd>OCT-</kbd> brings it back).

## Locks, conditions, ratchets

| Tool | What it does |
|---|---|
| **Lock** | a value of the sound or the mix set for one step only |
| **Condition** | the step plays by a rule: FILL, NO FILL, 1 of 2 … 4 of 4, or a 10 % to 90 % chance |
| **Ratchet** | the step repeated quickly (follows the swing) |
| **Nudge** | the step moved finely |
| **Accent / Slide** | mostly for the 303: louder, glided |

## Launching clips <b class="st ok">AVAILABLE</b>

A **clip** is **one track's pattern**: each track has 16. All clips' notes share a pool of **4096 notes** (up to **128 a clip**): a clip only takes the room of its notes. When there is no room left for a copy or a SIZE ×2, the screen says **CLIP MEMORY FULL**: erase a clip you no longer need. A **scene** is **the same row on all 4 tracks** (pattern 3 everywhere, for example). A launched clip starts **on the next bar**, never in the middle of a beat. **Each clip keeps its own sound**: it comes back when the clip starts.

### On the FM-1: the launch screen

<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd> <b>tapped</b>, from any page <i>hands free; LAUNCH on the screen. SAVE held 1 s, alone: the project is saved.</i></p>

The launch screen is **the editor's grid**: a column per track (DUST, HALO, ACID, PULSE), a row per scene. The keyboard becomes that grid.

<div class="diagram">
<svg viewBox="0 0 640 236" role="img" aria-label="The FM-1's keys on the launch screen: 4 white keys a track, its 4 scenes; the first 4 black keys, the whole scenes">
<text x="94" y="24" text-anchor="middle" class="d-t" style="fill:#3D8CFF;font-size:15px">DUST</text>
<text x="246" y="24" text-anchor="middle" class="d-t" style="fill:#7E5CFF;font-size:15px">HALO</text>
<text x="398" y="24" text-anchor="middle" class="d-t" style="fill:#F046F0;font-size:15px">ACID</text>
<text x="550" y="24" text-anchor="middle" class="d-t" style="fill:#FF9A8C;font-size:15px">PULSE</text>
<rect x="20" y="34" width="36" height="120" rx="3" fill="#3D8CFF" opacity="1"/>
<text x="38" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="58" y="34" width="36" height="120" rx="3" fill="#3D8CFF" opacity="0.55"/>
<text x="76" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="96" y="34" width="36" height="120" rx="3" fill="#3D8CFF" opacity="0.55"/>
<text x="114" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="134" y="34" width="36" height="120" rx="3" fill="#3D8CFF" opacity="0.55"/>
<text x="152" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="172" y="34" width="36" height="120" rx="3" fill="#7E5CFF" opacity="1"/>
<text x="190" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="210" y="34" width="36" height="120" rx="3" fill="#7E5CFF" opacity="0.55"/>
<text x="228" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="248" y="34" width="36" height="120" rx="3" fill="#7E5CFF" opacity="0.55"/>
<text x="266" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="286" y="34" width="36" height="120" rx="3" fill="#7E5CFF" opacity="0.55"/>
<text x="304" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="324" y="34" width="36" height="120" rx="3" fill="#F046F0" opacity="1"/>
<text x="342" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="362" y="34" width="36" height="120" rx="3" fill="#F046F0" opacity="0.55"/>
<text x="380" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="400" y="34" width="36" height="120" rx="3" fill="#F046F0" opacity="0.55"/>
<text x="418" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="438" y="34" width="36" height="120" rx="3" fill="#F046F0" opacity="0.55"/>
<text x="456" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">4</text>
<rect x="476" y="34" width="36" height="120" rx="3" fill="#FF9A8C" opacity="1"/>
<text x="494" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">1</text>
<rect x="514" y="34" width="36" height="120" rx="3" fill="#FF9A8C" opacity="0.55"/>
<text x="532" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">2</text>
<rect x="552" y="34" width="36" height="120" rx="3" fill="#FF9A8C" opacity="0.55"/>
<text x="570" y="142" text-anchor="middle" class="d-t" style="fill:#0A0A0C;font-size:13px">3</text>
<rect x="590" y="34" width="36" height="120" rx="3" fill="#FF9A8C" opacity="0.55"/>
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
<text x="20" y="182" class="d-s" style="fill:#3A3A42">white keys 1–4 of each track: its 4 scenes (the 1st, the one at the top of the screen)</text>
<text x="20" y="204" class="d-s" style="fill:#3A3A42">pink black keys 1–4: the whole scene, all 4 tracks; ALGORITHM scrolls the 16 scenes</text>
</svg>
<p class="cap">The FM-1's keys, launch screen open. A key launches when let go, on the bar.</p>
</div>

| I want to… | Gesture |
|---|---|
| **launch a clip** | its white key, let go: it starts on the next bar |
| **launch a scene** (all 4 tracks) | one of the first 4 black keys: the playing scene's key **glows bright**, the one waiting for the bar **blinks** |
| **see the other scenes** | <kbd>ALGORITHM</kbd> turned: the 16 scenes scroll, **6 rows on screen** (the 4 on the keys and their neighbours), a map of all 16 top left |
| **a new clip** | the key of an empty cell: a new clip, kept with the project |
| **stop a clip** | the key of the clip playing: it stops on the bar; again: it comes back |
| **erase, lengthen, transpose, shift a clip** | hold its key (or a scene's) and turn: KNOB 1 **ERASE** erases it (an empty cell), KNOB 2 **SIZE** its size x2 / half, KNOB 3 **PITCH** its pitch by semitones (not on PULSE), KNOB 4 **SHIFT** moves it a step; one hold = one undo (<kbd>EDIT</kbd> + <kbd>OCT-</kbd>) |
| **copy a clip** | hold its key, tap another clip's of the same track (a scene: on another scene); over a written clip, **AGAIN: OVER n**: the key again |
| **get a clip back as when launched** | hold its key + the F♯ on the right; if it has changes, **CHANGES LOST**: again to confirm |
| **cut a track** | <kbd>GLO</kbd> held: black **1–4** |
| **play the song** | <kbd>SELECT</kbd> right: the **SONG** screen, key 1 SONG / LOOP, 2 SONG REC |

A clip left keeps its changes. **Names and colours**: each scene has a number, a colour dot and a name (6 letters), each clip its name in its slot; you give them in the web editor (below), they stay with the project. **On screen**, all in the track's colour: the clip playing is full, with its progress; the one waiting for the bar **blinks**; a written clip is lit, an empty one dark.

### In the web editor: the Clips grid

<p class="path"><span class="pl">GET THERE</span>web editor, <b>LIVE</b> tab, <b>Clips</b> card</p>

<div class="diagram">
<svg viewBox="0 0 640 276" role="img" aria-label="The web editor's Clips grid: a column per track, a row per pattern, the scenes on the right, mutes and STOP below">
<rect x="0" y="0" width="640" height="276" rx="10" fill="#1B1B20"/>
<text x="99.0" y="28" text-anchor="middle" class="d-t" style="fill:#3D8CFF;font-size:15px">DUST</text>
<text x="213.0" y="28" text-anchor="middle" class="d-t" style="fill:#7E5CFF;font-size:15px">HALO</text>
<text x="327.0" y="28" text-anchor="middle" class="d-t" style="fill:#F046F0;font-size:15px">ACID</text>
<text x="441.0" y="28" text-anchor="middle" class="d-t" style="fill:#FF9A8C;font-size:15px">PULSE</text>
<text x="552" y="28" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">SCENE</text>
<text x="22" y="63" text-anchor="middle" class="d-s2">1</text>
<rect x="46" y="40" width="106" height="36" rx="5" fill="#3D8CFF"/>
<rect x="52" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="58" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="160" y="40" width="106" height="36" rx="5" fill="#7E5CFF" opacity=".35"/>
<text x="172" y="63" class="d-l" style="fill:#fff">▶ P1</text>
<rect x="274" y="40" width="106" height="36" rx="5" fill="#F046F0"/>
<rect x="280" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="286" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="388" y="40" width="106" height="36" rx="5" fill="#FF9A8C"/>
<rect x="394" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="400" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="502" y="40" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="63" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 1</text>
<text x="22" y="105" text-anchor="middle" class="d-s2">2</text>
<rect x="46" y="82" width="106" height="36" rx="5" fill="#3D8CFF" opacity=".35"/>
<text x="58" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="160" y="82" width="106" height="36" rx="5" fill="#34343C" stroke="#FF4FB0" stroke-width="2.5" stroke-dasharray="6 4"/>
<text x="172" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="274" y="82" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="388" y="82" width="106" height="36" rx="5" fill="#FF9A8C" opacity=".35"/>
<text x="400" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="502" y="82" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="105" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 2</text>
<text x="22" y="147" text-anchor="middle" class="d-s2">3</text>
<rect x="46" y="124" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="160" y="124" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="274" y="124" width="106" height="36" rx="5" fill="#F046F0" opacity=".35"/>
<text x="286" y="147" class="d-l" style="fill:#fff">▶ P3</text>
<rect x="388" y="124" width="106" height="36" rx="5" fill="#FF9A8C" opacity=".35"/>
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
<rect x="46" y="253" width="14" height="14" rx="3" fill="#3D8CFF"/><text x="66" y="264" class="d-s">playing (the bar: its loop)</text>
<rect x="261" y="253" width="14" height="14" rx="3" fill="#34343C" stroke="#FF4FB0" stroke-width="2" stroke-dasharray="3 2"/><text x="281" y="264" class="d-s">waits for the bar, blinks</text>
<rect x="486" y="253" width="14" height="14" rx="3" fill="#26262C" stroke="#55555E"/><text x="506" y="264" class="d-s">empty</text>
</svg>
<p class="cap">The Clips grid (4 rows of 8 shown). Each track has its colour.</p>
</div>

| I want to… | Gesture |
|---|---|
| **launch a clip** | **click** its slot (it blinks until the bar, then fills) |
| **launch a scene** | **▶ n** at the end of the row, or <kbd class="ml">Shift</kbd> + click a clip of the row |
| **mute a track** · **stop everything** | **■** under the track · **■ STOP** |
| **copy, paste, duplicate, delete** | click the clip (white outline), then <kbd class="ml">Ctrl+C</kbd> · <kbd class="ml">Ctrl+V</kbd> · <kbd class="ml">Ctrl+D</kbd> (to the empty slot below) · <kbd class="ml">Delete</kbd>; <kbd class="ml">Enter</kbd> launches it |
| **all that with the mouse** | **right-click** a clip: launch, copy, paste, duplicate, delete, edit in the sequencer |
| **name, colour** | **right-click** a scene's **▶**: its name and colour; **right-click** a clip > **Nommer…** (Name…) |
| **pick a clip's sound** | **right-click** > **Clip sound…**: a preset for that clip (its name shows in the slot) |
| **pick the track on the FM-1** | click the track's name |

Copy, paste and duplicate carry the sound along with the notes. A PULSE clip only pastes onto PULSE. On the MiniLab 3, launching from the pads is described in the MiniLab chapter (<b class="st plan">PLANNED</b>).

### The song

**SONG**: <kbd>SAVE</kbd> tapped (the launcher), then <kbd>SELECT</kbd> one notch. Key 1: SONG / LOOP; key 2: **SONG REC**, the song records live. It can also be written line by line (SONG: LINE, PAT, BARS).

<div class="tip" markdown="1">
**What plays is free, the 16 patterns are safe.** What you change while playing is kept by the autosave; a pattern only changes when you save it. A pattern you leave and play again comes back as it was saved. While the playing pattern has unsaved changes, the screen shows a star after its number (**P1\***). The first tap that would leave it (or put it back as saved) only shows **P1 CHANGED: AGAIN TO LEAVE**; another tap within 3 s goes, and the changes are lost. To keep them, hold the key (save). <b class="st ok">AVAILABLE</b>
</div>

# Mixing and effects {: .ch-love }

## The MIX page <b class="st ok">AVAILABLE</b>

**The track is on <kbd>HOME</kbd>**: the **TRACKS** screen, KNOB 1 **LEVEL**, 2 **PAN**, 3 **LO CUT**, 4 **HI CUT** of the chosen track (<kbd>ALGORITHM</kbd>); LO CUT is the track's own high-pass, HI CUT its filter's low-pass: both work at once (on the MiniLab, CC 24–27 and 28–31). <kbd>SELECT</kbd>: the tempo.

@@PATH GLO|MIX@@

**The four tracks are on <kbd>GLO</kbd>**: tapped, the **MIX** page 1/9, the 4 tracks side by side, a fader and a meter each, one KNOB per track. <kbd>SELECT</kbd> picks the row set: **LEVEL**, **PAN**, **FILTER** (left low-pass, right high-pass), **CHO**, **DLY**, **REV**, then the next page.

**Live play**: <kbd>GLO</kbd> **held**, from any page, or the **MUTE** page 2/9, keys tapped, lit = playing.

| Keys | Role |
|---|---|
| black 1–4 | mute DUST, HALO, ACID, PULSE |
| black 5–8 | solo the same tracks |
| white 1–16 | mute PULSE's 16 sounds |
| black 9 · 10 · 11 | FILL while held · a one-bar FILL · TAP tempo |

<kbd>GLO</kbd> held + <kbd>OCT+</kbd>: **MIDI LEARN**.

## Track and shared effects

@@PATH FX|FX@@

<kbd>FX</kbd> tapped, seven pages (tapped again: the next page):

- **PUNCH** 1/7: the 27 punch-ins on the keys, without holding <kbd>FX</kbd> (below); KNOB 1 the track's one-knob filter (left low-pass, right high-pass);
- **FX** 2/7: the track's drive and sends, DST, CHO, DLY, REV (also on <kbd>GLO</kbd> > MIX);
- **TRANCE GATE** 3/7: a 16-step rhythmic chopper (MODE GATE or STUT, PAT, RATE, DEPTH);
- **INSERT** 4/7 (SOFT, HARD, FOLD, FUZZ, CRUSH, PHASER, FLANGER, CHORUS; KNOB 2 to 4 DRIVE TONE LEVEL, BITS RATE LPF on CRUSH, RATE DEPTH FDBK on the swept effects) and **DRIVE** 5/7: DST (the same as on FX) and MIX, the insert's balance;
- **DLY** 6/7 (TIME, FDBK, TONE, MIX) and **REV/CHO** 7/7 (SIZE, DAMP, CHORUS, DEPTH), shared by the tracks. The delay holds 0.74 s: a longer time (**1/4** below 81 BPM, for example) sounds at a half or a quarter of it, always in time.

**Ping-pong delay** <b class="st ok">AVAILABLE</b>: on **DLY**, turn TIME past **1/4.**: the same times come back, now in ping-pong, and the label reads **PING**. Each echo bounces from one side to the other. Turn back down for the plain delay; the time is kept. Off in new projects and in older ones; saved with the project.

**The reverb** is more diffuse: the sound blooms into a cloud instead of close-spaced echoes, with no flutter. **The output** is 3 dB louder than before 0.9 B5.17; turn your volume down a little the first time.

The master bus is under <kbd>GLO</kbd> > **MASTER** 4/9, and only there: VINYL, DUCK, FILTER (the DJ filter), ROLL (the ROLL's rate).

## The 27 punch-ins <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span><kbd>FX</kbd> <b>tapped</b>: <b>PUNCH</b> <i>then a key; or FX held + a key</i></p>

<kbd>FX</kbd> tapped opens **PUNCH**: a key held plays its effect on the whole mix, hands free. <kbd>FX</kbd> held + a key does the same from any page.

<div class="punch">
<span>1/4</span><span>1/8</span><span>1/16</span><span>1/32</span><span>STUT</span><span>REV</span><span>STOP</span><span>HALF</span><span>LP</span><span>HP</span><span>PHONE</span><span>CRUSH</span><span>ALIAS</span><span>GATE</span><span>ECHO</span><span>WOBBL</span><span>-LOW</span><span>-MID</span><span>-HIGH</span><span>RWND</span><span>OCT+</span><span>FLANG</span><span>PAN</span><span>FREEZ</span><span>8T</span><span>MONO</span><span>FADE</span>
</div>

In the layer: KNOB 1 the track's filter (left low-pass, right high-pass; the master's DJ filter, vinyl and ducking: <kbd>GLO</kbd> > **MASTER**); <kbd>SELECT</kbd> the fade; <kbd>OCT-</kbd> REV THROW, <kbd>OCT+</kbd> ECHO THROW.

@@PATH GLO|DUCK@@

**DUCK per track** <b class="st ok">AVAILABLE</b>: <kbd>GLO</kbd> > **DUCK** 7/9. KNOB 1 to 3 set how much DUST, HALO and ACID pump under the kick (100 %: all of DUCK, 0: not at all), KNOB 4 **LEN** how long: 1/16, 1/8 (as before) or 1/4. Kept with the project.

@@PATH GLO|GLUE@@

**GLUE** <b class="st ok">AVAILABLE</b>: <kbd>GLO</kbd> > **GLUE** 5/9 (right after MASTER), a bus compressor that welds the four tracks together. KNOB 1 **GLUE**: the amount, from 0 (off) to 100. KNOB 2 **TRACK**: the track to set (DUST, HALO, ACID or PULSE). KNOB 3 **GLUED**: IN, the track goes through the glue; OUT, it is not compressed but still drives the compressor (PULSE set OUT makes the rest breathe while the drums stay unsquashed). KNOB 4 **GR DB**: what GLUE and the limiter take off, in dB, live. On the **TRACKS** page a small GR bar shows once reduction passes 0.5 dB. Kept with the project; an older project opens with GLUE off.

@@PATH GLO|COLOUR@@

**COLOUR** <b class="st ok">AVAILABLE</b>: <kbd>GLO</kbd> > **COLOUR** 6/9 (right after GLUE), the master's colour. KNOB 1 **TILT** (−100 to +100): leans the sound towards the lows (below 0) or the highs (above). KNOB 2 **LOW** (−100 to +100): takes away or adds bottom end. KNOB 3 **DRIVE** (0 to 100): drive on the whole mix. KNOB 4 **GR DB**: what the limiter takes off, in dB, live (DRIVE pushes it).

@@PATH GLO|TEXTURE@@

**TEXTURE**: <kbd>GLO</kbd> > **TEXTURE** 8/9 (SRC, LEVEL, TONE, MOVE) and **TEXTURE 2** 9/9 (RATE, WHEN, DUCK): a bed of sound under the mix.

<div class="tip" markdown="1">
**On the FM-1's small speaker**: <kbd>HOME</kbd> held, <kbd>SELECT</kbd> to AUDIO, **SPEAKER LOWCUT ON**. Without it the drums sound very weak on the speaker. On headphones or speakers, leave it OFF.
</div>

# Projects and saving {: .ch-love }

- **One project** lives on the FM-1, guaranteed to fit even when full (4 tracks × 16 patterns, 4096 notes in all and up to 128 a pattern, each pattern with its sound, notes and locks, the song).
- **Autosave**: stopped, after 2.5 s without a touch, at most every 20 s, in flash, safe from a power cut. It never interrupts the sound.
- **The <kbd>SAVE</kbd> light blinks** (once a second) while changes are not in flash yet: don't switch off then. It stops as soon as everything is saved.
<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd>, <kbd>SELECT</kbd> two notches: <b>PROJECT</b> <i>KNOB 1 SAVE, 2 NEW, 3 LOAD</i></p>

- **Saving by hand**: <kbd>SAVE</kbd> held 1 s, alone (tapped, it stays LAUNCH); or page **PROJECT**, KNOB 1 **SAVE**; KNOB 2 **NEW** (an empty project), KNOB 3 **LOAD** (the saved project). NEW and LOAD ask for confirmation when something would be lost. The <kbd>HOME</kbd> held + key shortcuts are gone.
- **A project written by a newer LoVE** (after going back to an earlier version) is not read, but it is kept: the screen says **PROJECT NOT READ: KEPT**, the autosave does not write over it, and <kbd>SAVE</kbd> held asks a second time (**AGAIN TO SAVE OVER IT**). Put the newer version back to find it again. This protection is there since 0.9 B5.78: an earlier version can still write over it.

## The project manager (web editor) <b class="st ok">AVAILABLE</b>

Your other projects live **in the web editor**: a library kept in the browser (name, date, tempo, preview). One click **sends** a project to the FM-1 or **keeps** the one it has. The **full backup** takes the project, your sounds, your samples and your DX7 banks in one file, and restoring puts it all back.

# The MiniLab 3 {: .ch-love }

Arturia's MiniLab 3 brings what the FM-1 lacks on stage: **8 encoders**, **4 faders**, **8 pads** (two banks, A and B), a clickable **main encoder** and a 25-key keyboard. It receives nothing from the FM-1: **all the state is read on the FM-1's screen**.

## What works today <b class="st ok">AVAILABLE</b>

With LoVE's MIDI as it is, the MiniLab already plays every track:

- **The keyboard**: set its channel to 1 (DUST), 2 (HALO), 3 (ACID) or 4 (PULSE); or set the FM-1's MIDI IN to **SEL** so it plays the track chosen.
- **The pads**: channel 10, notes **36 to 51**, with the FM-1's drum notes on **PADS** (menu > MIDI 2): the pads play the 16 sounds in order, or the 16 slices when the DUST track is chosen in SLICE.
- **Encoders and faders**: the standard CCs are understood directly (table below). For any other setting, **MIDI LEARN**: <kbd>GLO</kbd> held + <kbd>OCT+</kbd>, touch the setting on the FM-1, turn the encoder.
- **The FM-1's buttons, remotely**: on the REMOTE channel (menu > MIDI 2), CC 102 to 115 press FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT−, OCT+ (64 and up: pressed). So a pad in CC mode can press <kbd>PLAY</kbd>.
- **Punch-ins from the pads**: on the FX CH channel, notes F3 to G5 (53 to 79) play the 27 punch-ins like <kbd>FX</kbd> held + a key.

| CC | Effect on the channel's track |
|---|---|
| 1 | modulation: the LFO to pitch |
| 5 | glide |
| 7, 11 | level |
| 10 | pan |
| 64 | sustain |
| 71 | resonance |
| 72, 73, 75 | release, attack, decay |
| 74 | the track filter: 64 open, below a high cut, above a low cut (ACID: the 303's CUT) |
| 76 | LFO rate |
| 91, 93, 94 | reverb, chorus, delay send |
| 0 + Program Change | the sound, among the track's own (DUST: your filled slots in order, program 0 = the first; PULSE: its 9 kits, in the order of <kbd>PRESETS</kbd>; banks 9–11: the HALO's DX7 pads) |

### The mixer page <b class="st ok">AVAILABLE</b>

With no box and no computer, the MiniLab 3 becomes the four tracks' mixing desk. **Wiring**: the MiniLab's MIDI DIN output, through a DIN → jack adapter, into the FM-1's **MIDI IN**; on the FM-1, MIDI IN anything but **OFF** (TRACKS advised). The channel does not matter. **Setup**: in Arturia's MIDI Control Center, a user program where every control sends a **CC**, knobs in **Absolute** mode; send it to the MiniLab and select it.

| Control | CC | DUST · HALO · ACID · PULSE |
|---|---|---|
| Faders 1–4 | 20–23 | each track's **level** |
| Knobs 1–4 (top row) | 24–27 | the **low cut** (ACID: the 303's **resonance**) |
| Knobs 5–8 (bottom row) | 28–31 | the **high cut** (ACID: the 303's **cutoff**) |

Low cut: nothing at 0, the bass goes as you turn up. High cut: nothing at full, the treble goes as you turn down. DUST, HALO and PULSE have one track filter: the last knob turned drives it; set the other back to rest to return. On ACID, cutoff and resonance are the sound's own (saved with it). **Soft takeover**: a fader or knob only acts once it has passed the FM-1's current value; nothing jumps live.

## Push-style control <b class="st plan">PLANNED</b>

As on Ableton's Push, control is organised in **5 pages**: **MAIN** to play the song, and one page per track (**DUST, HALO, ACID, PULSE**) to play and shape its instrument. On each page the encoders, pads, faders and the FM-1's screen change role. **Nothing is held**: every gesture is a toggle. Every assignment will be **editable in the web editor**, and a MiniLab 3 preset (MIDI Control Center) is loaded once.

<div class="diagram">
<svg viewBox="0 0 640 230" role="img" aria-label="Functional sketch of the MiniLab 3 in LoVE: main encoder, 8 encoders, 4 faders, 8 pads, keyboard">
<rect x="0" y="0" width="640" height="230" rx="10" fill="#1B1B20"/>
<circle cx="60" cy="62" r="30" fill="#34343C" stroke="#FF4FB0" stroke-width="3"/><text x="60" y="112" text-anchor="middle" class="d-s">main</text>
<text x="60" y="128" text-anchor="middle" class="d-s2">page · bank</text>
<g fill="#34343C" stroke="#CFCFD8" stroke-width="2">
<circle cx="150" cy="42" r="15"/><circle cx="195" cy="42" r="15"/><circle cx="240" cy="42" r="15"/><circle cx="285" cy="42" r="15"/>
<circle cx="150" cy="88" r="15"/><circle cx="195" cy="88" r="15"/><circle cx="240" cy="88" r="15"/><circle cx="285" cy="88" r="15"/>
</g>
<text x="217" y="128" text-anchor="middle" class="d-s">8 encoders: the bank shown</text>
<g fill="#34343C"><rect x="330" y="22" width="10" height="90" rx="3"/><rect x="370" y="22" width="10" height="90" rx="3"/><rect x="410" y="22" width="10" height="90" rx="3"/><rect x="450" y="22" width="10" height="90" rx="3"/></g>
<g fill="#CFCFD8"><rect x="325" y="60" width="20" height="10" rx="2"/><rect x="365" y="45" width="20" height="10" rx="2"/><rect x="405" y="75" width="20" height="10" rx="2"/><rect x="445" y="52" width="20" height="10" rx="2"/></g>
<text x="395" y="128" text-anchor="middle" class="d-s">4 faders: mix / gestures</text>
<g><rect x="490" y="24" width="30" height="30" rx="4" fill="#3D8CFF"/><rect x="526" y="24" width="30" height="30" rx="4" fill="#7E5CFF"/><rect x="562" y="24" width="30" height="30" rx="4" fill="#F046F0"/><rect x="598" y="24" width="30" height="30" rx="4" fill="#FF9A8C"/>
<rect x="490" y="62" width="30" height="30" rx="4" fill="#3D8CFF" opacity=".55"/><rect x="526" y="62" width="30" height="30" rx="4" fill="#7E5CFF" opacity=".55"/><rect x="562" y="62" width="30" height="30" rx="4" fill="#F046F0" opacity=".55"/><rect x="598" y="62" width="30" height="30" rx="4" fill="#FF9A8C" opacity=".55"/></g>
<text x="559" y="112" text-anchor="middle" class="d-s">8 pads</text>
<text x="559" y="128" text-anchor="middle" class="d-s2">PLAY · CLIPS · STEPS</text>
<g fill="#F2F1EC"><rect x="20" y="150" width="600" height="62" rx="4"/></g>
<g fill="#0A0A0C"><rect x="52" y="150" width="14" height="38"/><rect x="88" y="150" width="14" height="38"/><rect x="160" y="150" width="14" height="38"/><rect x="196" y="150" width="14" height="38"/><rect x="232" y="150" width="14" height="38"/><rect x="304" y="150" width="14" height="38"/><rect x="340" y="150" width="14" height="38"/><rect x="412" y="150" width="14" height="38"/><rect x="448" y="150" width="14" height="38"/><rect x="484" y="150" width="14" height="38"/><rect x="556" y="150" width="14" height="38"/><rect x="592" y="150" width="14" height="38"/></g>
<text x="320" y="206" text-anchor="middle" class="d-k">keyboard: plays the page's track</text>
</svg>
<p class="cap">Functional sketch, not to scale.</p>
</div>

### Global gestures

| Gesture | Effect, the same everywhere |
|---|---|
| <kbd class="ml">Shift</kbd> + turn main | **the page**: MAIN → DUST → HALO → ACID → PULSE. A track page also selects the track, and the keyboard plays it |
| Turn main | **move within the page**: in CLIPS, scroll the pattern rows; in PLAY, change the parameter bank |
| Click main | **the pads' mode**: PLAY ↔ CLIPS (and STEPS on PULSE) |
| <kbd class="ml">Shift</kbd> + click | browse the track's sounds (the same list as SOUNDS) |

### The MAIN page

| Control | Role |
|---|---|
| Encoders 1–2 | HALO: cutoff, resonance |
| Encoders 3–4–5 | ACID: CUTOFF, RESO, ENV MOD |
| Encoder 6 | master DJ filter (left low-pass, right high-pass) |
| Encoders 7–8 | the 2 settings of the last punch-in touched |
| Pads A 1–8 (PLAY) | **8 punch-ins** as toggles (STUTTER, TAPE STOP, LP sweep, HP sweep, BEAT REPEAT, REVERSE, GATE, DUB) |
| Pads B 1–4 (PLAY) | mute DUST, HALO, ACID, PULSE |
| Pads B 5–8 (PLAY) | scenes 1–4, direct |
| Faders 1–4 | KICK, PULSE without the kick, ACID, DUST |
| Keyboard | the last track chosen |

### The track pages

On a track page, the 8 encoders drive the 8 parameters of the **bank** shown; turning main moves to the next bank. The details close each track chapter. The faders:

| Page | Fader 1 | Fader 2 | Fader 3 | Fader 4 |
|---|---|---|---|---|
| MAIN | KICK | PULSE w/o kick | ACID | DUST |
| DUST | START | LENGTH | CUTOFF | LEVEL |
| HALO | ATTACK | RELEASE | CUTOFF | REVERB |
| ACID | CUTOFF | RESO | ENV MOD | DECAY |
| PULSE | KICKS | SNARES + CLAP | HATS + CYMB. | PERCS |

**Soft takeover**: a fader is an absolute position. After a page change, LoVE waits for the fader to cross the current value before following it, and the screen shows the target until it is caught. Nothing jumps on stage.

### Launching clips: Session view

In **CLIPS** mode, pad **bank A** is a **4 tracks × 2 rows** grid and **bank B** the command row. The pads take the tracks' colours (MiniLab preset): blue, violet, magenta, peach.

| Bank A | DUST | HALO | ACID | PULSE |
|---|---|---|---|---|
| Pads 1–4 | row n | row n | row n | row n |
| Pads 5–8 | row n+1 | row n+1 | row n+1 | row n+1 |

| Bank B | Role |
|---|---|
| Pads 1–4 | one action per track: **STOP** (at the pattern's end), **MUTE** or **SOLO**, as set by pad 8 |
| Pads 5–6 | launch the **scene** of row n or n+1 |
| Pad 7 | **STOP ALL** at the pattern's end |
| Pad 8 | changes pads 1–4's mode: STOP → MUTE → SOLO |

**Gestures on a clip:**

- **pad of a full pattern**: it starts at the launch point (end of the current pattern by default);
- **double tap**: it starts **at once**, keeping the position in the bar;
- **pad of the playing pattern**: the track stops at the launch point;
- **empty pad, REC armed**: a new pattern records into the cell and loops straight away;
- **hold a pad and touch another in the same column**: a **chain** from the first to the second.

**Launch point**: end of pattern (default), 1 bar, 1/2 bar, 1 beat, immediate. **Follow actions**: after N loops, NEXT, PREVIOUS, FIRST, RANDOM, OTHER or STOP. **The FM-1's keys in CLIPS**: white 1–8 the scenes; black: DUPLICATE, ERASE, ×2 length, GENERATE, MUTATE the last clip touched.

**The FM-1's screen** shows the whole 4 × 8 grid: an empty cell is dark, a full one dimmed; the playing one is bright with a progress bar; a queued one blinks; a recording one is red.

### The MiniLab 3's limits

- <kbd class="ml">Shift</kbd> + pads 1–8 are **reserved by Arturia** (arpeggiator, bank, transport, tap); Hold and Oct can't be reassigned. LoVE uses no Shift + pad gesture.
- No transport buttons: <kbd>PLAY</kbd> and <kbd>REC</kbd> stay on the FM-1.
- No LED or screen feedback from the FM-1.
- LoVE takes only one of the MiniLab's 5 user programs.

# The generators {: .ch-love }

<b class="st plan">PLANNED</b> The generators' engine is written and tested; their page on the FM-1 is still to come.

Small generators, **one per track**, write into the ordinary patterns. Everything they make stays editable, undoable and saved. They are **linked**: what one does guides the others.

| Track | Generator | Settings |
|---|---|---|
| PULSE | **GRIDS** (Mutable Instruments' X/Y map) or **EUCLID** per voice | X, Y, kick / snare / hat density, CHAOS |
| ACID | **ACID** (after TB-3PO), in the project's scale | density, slide %, accent %, octaves |
| HALO | **CHORDS**: a I–VII progression and a rhythm | length, colour (triad / 7th / 9th), rhythm |
| DUST | **CHOP**: Euclidean hits and reordered slices | density, rotation, stutter % |

**Per track**: **DICE** (a new seed), **MUT** (redraws about a quarter of the steps, keeping the anchors), **EVL** (an automatic MUT every 4, 8 or 16 loops), **LOCK** (protects the track). **Global**: **DENSITY** (pushes every generator) and **CHAOS** (dice on every unlocked track). Each action is one undo step.

**The links**, in the order PULSE → HALO → ACID → DUST:

| Link | Effect |
|---|---|
| KICK → ACID | the bass avoids the kick (−100), ignores it (0) or doubles it (+100) |
| ACCENTS → ACID | the drums' accents become the bass's |
| HALO → ACID | the bass plays the chord's root on the strong beats |
| ENERGY | the hats' density drives the DUST's stutter |

Everything is **deterministic**: the same seed and settings give the same pattern back.

## The web editor's Generators page <b class="st ok">AVAILABLE</b>

Until their page on the FM-1, the generators are driven from the web editor, **Generators** tab. You start from a **genre** (23 to pick from), which gives a tempo, a key and a character:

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

- **Key** and **scale**: minor, dorian, phrygian, major, harmonic minor, lydian.
- **Steps** (16, 32, 64 or 128; over 128 notes, the weak 16ths go, at the same places in every bar), **density**, and **destination**: the playing pattern or one of patterns 1 to 16.
- **Its tempo and swing**: ticked, the project takes the genre's.
- **Tracks to tick**: an unticked track keeps its notes, but still guides the others (a bass written by hand steers the chords, for example).
- **🎲 GENERATE** draws a new take, shown in the editor: nothing is sent yet (a track's own 🎲 redraws that track alone). **▶ LISTEN** plays it here. **SEND TO THE FM-1** writes the ticked tracks, as drawn; the others stay as they are. **VARIATION**: how much the bars stray from the first; **GROOVE**: the genre's feel (late snare, strummed chords, accents), never random timing. Each take has a **number**: the same number gives the same result back.
- **What stays, what moves**: the genre fixes the identity (the kick, the backbeat, the chord colour); each take changes the motif; each bar varies by its place in the phrase: the kick moves little, the backbeat snare never, hats and percussion a lot, and the variation falls at the phrase's end. **Fills** (11 kinds) change from take to take: a small one in bar 4, a big one in bar 8. **Chords** lead into each other: the top voice moves, common notes are held, some changes come early (the bass follows), a 4-3 suspension and a turnaround at the phrase's end.
- **Section**: **MAIN** (the take as it is), **INTRO** (kick and hats first, the bass halfway, the snares at the end), **BUILD** (a snare roll speeding up, kick and bass cut on the last bar), **DROP** (denser, crash on the 1), **BREAK** (no kick, held bass, chords in front), **OUTRO** (the intro backwards). The same take, shaped for its place in the song.
- **↶ as before**: puts back the patterns from before the send.

# The web editor {: .ch-love }

Open the editor (`editor.html`, made by the build) in Chrome, Edge or Opera on a computer, connect the FM-1 over USB, **Connect**.

At the top, a **transport bar** always shows: play/stop, record, the position, the **BPM** (− and + buttons, drag or wheel, **TAP**) and the current track. When you move a setting in the editor, the FM-1 selects its track and opens its page, with the knob's dial.

The tabs, on the left:

| Tab | What it does |
|---|---|
| **LIVE** | the FM-1 played from the screen: transport, **Clips** (a session grid: one column per track, a ▶ scene button at the end of each row, a row of ■ mute buttons plus STOP, and a progress bar on the clip that's playing), MORPH, mix, punch-ins (LATCH), keyboard and pads, master, **Glue · Colour · Duck** (<kbd>GLO</kbd>'s GLUE, COLOUR and DUCK pages), set list, recording the sound as WAV, MIDI LEARN |
| **Sound** | the track's sound as knobs, heard at once, named as on the screen (ACID: WAVE SAW, REESE, 808, SQR; PW becomes DETUNE on REESE); the **TRANCE GATE** drawn, its 16 patterns (a click picks one); A / B, COPY / PASTE, RANDOM; keep among your 32 sounds |
| **Sequencer** | the piano roll (PULSE: the 16 sounds' grid); velocity, length, condition, ratchet, ACCENT, SLIDE; locks (MOTION REC's too, marked ●); MIDI files: the import and export buttons, and the pick of the pattern to export, sit in the top bar, next to the pattern and follow controls; the import says what it had to cut |
| **Mixer** | the tracks, delay, reverb, chorus, master |
| **Song** | the song line by line |
| **Library** | your 32 sounds, your 16 favourites, the FM-1's sounds |
| **Generators** | the generators by genre (chapter *The generators*) <b class="st ok">AVAILABLE</b> |
| **Samples** | your slots, in three tabs SAMPLE, KIT, SLICE: edit, play on DUST, delete, sending, slicing, recording (DUST chapter) |
| **Make a kit** | up to 16 WAVs on the pads, placed by their names; **INTO DUST** writes them to a U slot and DUST plays them as its **KIT** (pad 1 = cell 1, the lowest white key; each cell then set on the FM-1: VOLUME, PITCH, PLAY, DECAY); **SEND** only writes the slot. At the bottom, **PULSE plays**: the **INIT**, **606**, **707**, **808**, **909**, **KIT 1** to **KIT 4** buttons pick PULSE's kit (as KNOB 1 on the KIT page does); **Back to INIT** resets the chosen KIT to INIT (its cells are lost, after a confirmation) |
| **Drum kit** | the kits, TUNE and DECAY per pad |
| **FM6 bank** | your 8 named DX7 banks, B1–B32, your .syx files (HALO chapter) |
| **Projects** | the project, the library, the full backup |
| **Settings** | the menu's and MIDI's settings |

**LIVE's clips**: their diagram and every gesture are in *Launching clips* (the sequencer chapter).

While something is being sent, the FM-1 shows **EDITOR BUSY** and does not save. A transfer cut halfway is dropped after 10 s: send it again. Before replacing a sound, a slot or a bank already taken, the editor asks. If the cable comes out, the page connects again when it is back.

<b class="st ok">AVAILABLE</b> The web editor moves to the LoVE charte: the start's logo (the heart and the LoVE title in pixel art, also as the tab's icon), the same colours and names as the FM-1's screen, the chosen track in its colour, LoVE pink as the accent on both. The note's "probability / condition" box sets a step's chance or condition.

# Settings, MIDI and rescue {: .ch-love }

## The menu

<p class="path"><span class="pl">GET THERE</span><kbd>HOME</kbd> <b>held 0.7 s</b> <i>then SELECT turned: the sections</i></p>

<kbd>HOME</kbd> held 0.7 s, eight sections (sorted since 0.9 B5.75): <kbd>SELECT</kbd> the sections, KNOB 1–4 their settings, <kbd>HOME</kbd> closes.

| Section | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| **PANEL** | LIGHTS | KEYS | NOTES | KNOB ACCEL (knob acceleration) |
| **AUDIO** | SPEAKER LOWCUT | USB AUDIO | USB RATE | FILTER RESO |
| **REC** | TRACK | START | DRUM PREVIEW | |
| **MIDI** | IN | GOT | OUT | BEND |
| **MIDI 2** | FX CH | DR MAP | REMOTE | LEARN CLEAR |
| **SYNC** | SYNC | CLOCK OUT | | |
| **LOAD** | 2ND CORE | | | |
| **SYSTEM** | VERSION (e.g. **0.9 B5.78**; the web editor shows it too) | HARDWARE CALIBRATION | | |

**LOAD** shows where the processor's time goes, one bar each: **DUST**, **HALO**, **ACID**, **PULSE** (their voices, both cores together), **MIX FX** (the rest: track strips, effects, master, sequencer), then **CORE 1** (the **mean/worst** load since power-on, e.g. 71/93%) and **CORE 2**. The mark on the core bars is 85%: above it, LoVE cuts voices so as not to crackle. If an overload stops the second core, LoVE restarts it by itself; while it is off, CORE 2 shows **OFF**. Measuring costs almost nothing (one clock read per voice).

## MIDI (menu)

<p class="path"><span class="pl">GET THERE</span><kbd>HOME</kbd> <b>held 0.7 s</b>, <kbd>SELECT</kbd> to <b>MIDI</b></p>

Three menu sections: **MIDI** (IN, GOT, OUT, BEND), **MIDI 2** (FX CH, DR MAP, REMOTE, LEARN CLEAR), **SYNC** (SYNC, CLOCK OUT). The processor's load is in **LOAD**.

| Setting | Where | Choices |
|---|---|---|
| MIDI IN | MIDI · K1 | **TRACKS** (channel = track, default), **SEL** (everything to the chosen track), OFF |
| SYNC | SYNC · K1 | **INT** (our own tempo) or **EXT** (the clock received, USB or TRS, with START / STOP) |
| OUT | MIDI · K3 | OFF, **KEYS** (what the keys play), **SEQ** (the sequencer too); DUST HALO ACID on 1–3, drums on 10 |
| CLOCK | MIDI 2 · K4 | the clock over USB (only with SYNC INT) |
| DR MAP | MIDI 2 · K2 | the drum notes: **GM** or **PADS** (36–51) |
| REMOTE | MIDI 2 · K3 | the remote buttons' channel |
| FX CH | MIDI 2 · K1 | the punch-ins' channel |
| BEND | MIDI · K4 | the pitch bend range |

The FM-1 is also a **USB sound card** (44.1 or 48 kHz): record your live set straight into the computer.

## Rescue

| Hold at power-on | Effect |
|---|---|
| <kbd>OCT-</kbd> | **RESCUE**: <kbd>PLAY</kbd> starts on an empty project (yours stays untouched); <kbd>REC</kbd> puts the chip in USB download mode |
| <kbd>PLAY</kbd> | **m-bootloader**'s menu (BOOT APP, DOWNLOAD MODE, MIDI MODE to reinstall) |
| <kbd>OCT-</kbd> + <kbd>OCT+</kbd> | the buttons' and knobs' calibration |

If LoVE ever restarts by itself, **menu > SYSTEM** shows the full report until power-off: write it down.

## Known issues

- The **SOFT PAD** sound is almost silent under a fast arpeggio (slow attack): use a snappier pad for arpeggios.
- In MIDI, one voice may stay on after the note-offs: CC 123 (ALL NOTES OFF) or stopping (<kbd>PLAY</kbd>) ends it.
- An old project that played a DUST factory sound (SUB, KEYS, LOOP, the OPERA kit…) opens silent on DUST: put one of your samples there.

# Appendix A · The HALO track's DX7 voices {: .ch-pad .annex }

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

Detailed provenance and sources: `docs/PADS-DX7.md`. LoVE is free and non-commercial; anyone redistributing it commercially must drop the HISTO and HOMMAGES banks (LIBRES and KEYS come from SynprezFM, GPL-3.0).

# Appendix B · Finding a setting {: .ch-love .annex }

Every setting's name as it shows above a knob, A to Z, with the button that leads to it, the page and its place (the landmark at the bottom right of the screen), then the knob: **K1** to **K4** for <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd>. When a page only exists on some tracks, they are named.

@@INDEX@@

# Appendix C · Credits and licences {: .ch-love .annex }

- **LoVE**: a modified fork of **SLOOP 3** (isod89, GPL-3.0), itself heir to SLOOP 2.8 and Felucca (Leo Kuroshita, Hügelton Instruments). LoVE is under the **GPL-3.0**, free and non-commercial.
- **Drums**: Sonic Potions' **LXR-02** engine, through **Tack**'s FM-1 port (oikoaudio): GPL-3.0 and the Sonic Potions licence, shipped with LoVE.
- **Generators**: ideas from X0X-RMX (Grids, TB-3PO), SHIFL, MYCEL-8, ALTER; the Grids table comes from Mutable Instruments.
- **DX7 pads**: Yamaha (HISTO), SynprezFM / Dexed (LIBRES), the learnfm community (HOMMAGES). See appendix A.
- **m-bootloader**, **M-Flasher**, the pi32v2 toolchain: Julius Vitkauskas (MIT).
- **Test samples** (not in the firmware): CC0 (VCSL, VSCO-2 CE, Sonic Pi).
- **Fonts**: Inter and Barlow Condensed, SIL Open Font License 1.1.

LoVE is not made or endorsed by M-VAVE or Arturia. Installing third-party firmware is at your own risk.
