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

The four tracks are called **DUST**, **HALO**, **ACID** and **PULSE**, as on the FM-1's screen and in the web editor (before 0.9: SAMPLE, PAD, BASS and DRUMS). Each track has its colour, and this manual uses it: cobalt blue for DUST, jade green for HALO, acid yellow for ACID, coral for PULSE. LoVE pink marks what concerns the whole song (the MAIN page, the brand).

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

<b class="st ok">AVAILABLE</b> LoVE has its own start: the pink heart grows in and beats once, the word **LoVE** fades in (the V in pink), and the four tracks' colours show beneath. A button, key or knob stops the animation.

On the TRACKS screen, <kbd>HOME</kbd> tapped again stays on TRACKS, the four tracks' mixer (LEVEL, PAN, MUTE, SOLO): LoVE no longer has a visualiser or colour themes. The heart (on pages with no picture) and the start-up animation remain.

# Getting started {: .ch-love }

## The golden rule: tap or hold

On the FM-1, every button has two lives:

- **tapped**, it opens its **pages** (tapped again: its first page; <kbd>SELECT</kbd> turned walks them; at the bottom right of the screen, the page and its place, for example **GLUE 4/11**). The four knobs <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd> set the four values shown;
- **held**, it opens its **layer**: the 16 white keys become 16 tiles on the screen (four rows of four) and the knobs its four settings. A layer held + <kbd>HOME</kbd> tapped: the layer stays open (**LOCK**), both hands free.

## The four navigation controls

| Button | Role |
|---|---|
| <kbd>ALGORITHM</kbd> (turned) | picks the **track** (1 DUST, 2 HALO, 3 ACID, 4 PULSE). It stops at track 1 and track 4 |
| <kbd>PRESETS</kbd> (turned) | changes the track's **sound** and opens **SOUNDS** (the sounds by category), the only way into that list |
| <kbd>SELECT</kbd> (turned) | the next or previous page of the button tapped (one button = one domain, each page has one way in) |
| <kbd>HOME</kbd> | tapped: the **TRACKS** screen (the four tracks' mixer); held 0.7 s: the menu |
| <kbd>SAVE</kbd> | tapped, from any page: the clip **launch** screen |

The chapter *The map of the controls* shows every page of every button.

## Your first groove in six moves

1. <kbd>HOME</kbd>: the TRACKS screen. <kbd>ALGORITHM</kbd> to **PULSE** (track 4).
2. <kbd>SEQ</kbd> tapped: PULSE's grid (**GRID**). The **black keys** pick the sound (KICK, SNARE…), the **white keys** are the 16 steps. Put four kicks on 1, 5, 9, 13.
3. <kbd>PLAY</kbd>. Add a snare on 5 and 13, hats on the even steps.
4. <kbd>ALGORITHM</kbd> to **ACID**. <kbd>REC</kbd> tapped: play a line on the keys, it records over the loop. <kbd>REC</kbd> to stop.
5. <kbd>EDIT</kbd> tapped: the **303** page (1/5), turn <kbd>KNOB 1</kbd> (CUT) and <kbd>KNOB 3</kbd> (ENV): that is the 303.
6. <kbd>ALGORITHM</kbd> to **HALO**, <kbd>PRESETS</kbd>: pick a DX7 pad in **PADS HISTO**, lay down a chord.

The project saves itself (stopped, after 2.5 s without a touch).

# The screen and its colours {: .ch-love }

The FM-1's screen (240 × 240 pixels) follows the **LoVE charte**: a black ground, one colour a track, white for values. You know where you are without reading.

## One colour a track, five shades

<div class="swatches" markdown="1">
<div class="sw sample"><b>DUST</b><i>Cobalt blue · #3D7BFF</i></div>
<div class="sw pad"><b>HALO</b><i>Jade green · #22D39B</i></div>
<div class="sw bass"><b>ACID</b><i>Acid yellow · #FFD21F</i></div>
<div class="sw drums"><b>PULSE</b><i>Coral · #FF5A36</i></div>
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

On the settings pages, the four values sit along the top of the screen, and **a value never shows twice**: the knob you turn goes white, where it is. The middle of the screen shows what the sound does (a filter curve, an envelope, an LFO, as one 2 px line over a faint fill); a page with no drawing shows the heart. **One colour per screen**, the track's: gauges, dials and knob names take it; values are light grey, and the knob you turn goes white. The track's heart shows in its colour. It is an 8-bit pixel-art heart. While playing it beats like a real heart: it grows one block on the beat, then again just after (lub-dub), and four sparks go out on each beat, bigger on the bar's first beat. When stopped, it stays still. Pages with a drawing of their own (ENV, LFO, the FX sends, ARP, SLICER, DUST's SLICES) keep it.

Everything sits on one grid: the track number is centred in its box (the battery just below), each knob name lines up with its value, and the PULSE grid is centred on the screen.

## Messages

- **What just changed** (a mode, a value, a sound's name) is written in the page's title line, underlined, for 1.5 s.
- **What matters** (a save you asked for, a confirmation such as AGAIN TO ERASE, a project received from the editor) opens a window at the top, green frame; **an error**, red frame.

## The planned screens <b class="st plan">PLANNED</b>

With the Push-style control (chapter *The MiniLab 3*), the screen becomes a Push display:

- **MAIN**: the four tracks with their sound, level and pattern (the playing column in white); at the bottom, the MiniLab's 8 encoders, each name in the colour of the track it touches.
- **A track's page**: the header takes the track's colour; four dashes tell the parameter bank; eight cells follow the encoders' layout.
- **Session view**: the 4 tracks × 8 rows grid. A white frame shows the two rows under the MiniLab's pads.

# The map of the controls {: .ch-love }

This chapter says **which physical button leads to which page**. The chapters after it repeat the way at the head of each setting, in a **GET THERE** strip.

## Reading the map

- **One button = one domain**: each page has one way in. A button **tapped** reopens the page you left it on; **tapped again**, it goes back to its **first page**. <kbd>SELECT</kbd> **turned** goes forward or back one page. **Right after changing track**, the tapped button reopens the same page on the new track (NOTES stays NOTES, for example).
- **The landmark**: at the bottom right of the screen, the page's name and its place among the button's pages, for example **GLUE 4/11**. The numbers on this map are the same.
- A page only shows on the tracks that have it: **FILTER** only exists on ACID, and PULSE has its own pages under <kbd>EDIT</kbd>, <kbd>SEQ</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd> and <kbd>ARP</kbd>. So on ACID <kbd>EDIT</kbd> has 5 pages; on DUST and HALO, 4. The sounds' list (**SOUNDS**) only opens from <kbd>PRESETS</kbd>.
- On every page, <kbd>KNOB 1</kbd> to <kbd>KNOB 4</kbd> set the four values along the top of the screen, left to right, in the map's order.
- A button **held** opens its **layer** (pink box on the map): it lasts as long as the button is held.

## Diving into the menus: the reflexes

1. **Track first.** <kbd>EDIT</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd>, <kbd>FX</kbd>, <kbd>SEL</kbd>, <kbd>ARP</kbd> and <kbd>SEQ</kbd> set **the chosen track**: turn <kbd>ALGORITHM</kbd> before you dive. The title's colour tells you which. <kbd>GLO</kbd> sets the whole song, whatever the track.
2. **Read the landmark.** Bottom right: the page and its place (**GLUE 4/11**). That is how deep you are in the button.
3. **One tap = back to the start.** The button reopens the page you left it on; tapped again, its first page. <kbd>SELECT</kbd> turned reaches the others.
4. **Holding = a layer, for as long as the move.** It goes when you let go. To keep it open: hold, tap <kbd>HOME</kbd> (**LOCK**); any other button closes it.
5. **Lost? <kbd>HOME</kbd>.** Tapped: the TRACKS screen, the starting point. <kbd>SAVE</kbd> tapped: the clip launcher, wherever you are. Held 0.7 s: the machine's menu (screen, lights, audio); <kbd>HOME</kbd> closes it.
6. **Nothing is final.** <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> undoes the last three writes.

<div class="tip" markdown="1">
**On PULSE**, each button has its domain: <kbd>EDIT</kbd> the sound (KIT → SOUND → SOURCE → FILTER → HIT → AMP → MIX), <kbd>SEQ</kbd> the notes (GRID → PATTERN), <kbd>ENV</kbd> the 16 sounds' envelopes (ENVELOPES → ENV), <kbd>LFO</kbd> their filters (FILTERS), <kbd>ARP</kbd> their mixer (MIXER, a key tapped mutes its sound). A knob a voice lacks shows **--**.
</div>

## I want to…: 30 ways

<kbd>SELECT</kbd> notches are counted from the button's first page (the button tapped again goes back there). Trust the landmark, in the right-hand column (bottom right of the screen, or a layer's title).

| I want to… | Moves | On screen |
|---|---|---|
| Change track | <kbd>ALGORITHM</kbd> turned | **the track's name, in its colour** |
| Change sound | <kbd>PRESETS</kbd> turned (the full list opens) | **SOUNDS** |
| Open up the 303's filter | ACID track, <kbd>EDIT</kbd>: KNOB 1 CUT, 2 RES, 3 ENV | **303 1/5** |
| Change the ACID filter's character | ACID track, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> two notches, KNOB 1 | **FILTER 3/5** |
| Pick a HALO pad by number | HALO track, <kbd>EDIT</kbd>, KNOB 1 SOUND | **PAD 1/4** |
| Cut a break into slices | DUST track on SLICE, <kbd>EDIT</kbd>, KNOB 2 SLICES | **SLICES 1/4** |
| Shape the sound's envelope | <kbd>ENV</kbd>: KNOB 1 to 4 ATK DEC SUS REL (on HALO: <kbd>EDIT</kbd>, KNOB 3 MOTION; on ACID: page 303) | **ENV 1/2** |
| Modulate with the LFO | <kbd>LFO</kbd>: its speed; <kbd>SELECT</kbd> two notches: its depths | **LFO 1/3 · LFO DEST 3/3** |
| Send the track to reverb | <kbd>FX</kbd>: KNOB 4 REV | **FX 1/7** |
| Add drive to the track | <kbd>FX</kbd>, <kbd>SELECT</kbd> three notches: KNOB 1 TYPE | **INSERT 4/7** |
| Chop the track in rhythm | <kbd>FX</kbd>, <kbd>SELECT</kbd> two notches | **SLICER 3/7** |
| Throw an effect on the whole mix | <kbd>FX</kbd> held + a key, while it is held | **PUNCH** |
| Set the tempo | <kbd>GLO</kbd>: KNOB 1 BPM | **GLOBAL 1/11** |
| Mute or solo a track | <kbd>HOME</kbd>: KNOB 3 MUTE, 4 SOLO (or <kbd>GLO</kbd> held: keys 1–4 mute, 6–9 solo) | **TRACKS** |
| Pump under the kick | <kbd>GLO</kbd>, <kbd>SELECT</kbd> two notches | **DUCK 3/11** |
| Glue the mix | <kbd>GLO</kbd>, <kbd>SELECT</kbd> three notches: KNOB 1 GLUE | **GLUE 4/11** |
| Colour the master | <kbd>GLO</kbd>, <kbd>SELECT</kbd> four notches: TILT, LOW, DRIVE | **COLOUR 5/11** |
| Pick the scale and key | <kbd>SEL</kbd>: KNOB 1 ROOT, 2 SCALE | **SEL 1/2** |
| Play chords from one key | <kbd>SEL</kbd> held: a chord per white key | **KEY** |
| Start an arpeggio | <kbd>ARP</kbd>: KNOB 1 MODE, 2 RATE | **ARP 1/2** |
| Write notes | <kbd>SEQ</kbd>: the piano roll | **NOTES 1/2** |
| Change the pattern's length | <kbd>SEQ</kbd>, <kbd>SELECT</kbd> one notch: KNOB 1 LEN | **PATTERN 2/2** |
| Program the drums | PULSE track, <kbd>SEQ</kbd>: black keys = the sound, white = the steps | **GRID** |
| Mix the drums sound by sound | PULSE track, <kbd>ARP</kbd>: KNOB 1 SOUND, 2 LEVEL, 3 PAN, 4 MUTE; a key tapped mutes its sound | **MIXER** |
| Shape a drum sound | PULSE track, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> two notches (then FILTER, HIT, AMP, MIX) | **SOURCE 3/7** |
| Launch a clip or a scene | <kbd>SAVE</kbd> tapped, then a key 1–8 (15: one track or all) | **SCENES / CLIPS** |
| Copy what plays into a pattern | same screen: key **9 COPY**, then the pattern's key | **SAVED** |
| Save the project | <kbd>SAVE</kbd>, <kbd>SELECT</kbd> two notches, KNOB 1 | **PROJECT** |
| Set the MIDI input | <kbd>GLO</kbd>, <kbd>SELECT</kbd> seven notches: KNOB 1 IN | **MIDI 8/11** |
| Switch on the speaker correction | <kbd>HOME</kbd> held 0.7 s, <kbd>SELECT</kbd> to AUDIO | **MENU · AUDIO** |
| Undo | <kbd>EDIT</kbd> held + <kbd>OCT-</kbd> (three levels) | **UNDONE** |

## The MiniLab 3's controls

The MiniLab 3 has no menus of its own: it plays the tracks and turns the FM-1's settings. To have one of its buttons open an FM-1 page, set it to CC on the **REMOTE** channel (<kbd>GLO</kbd> > **MIDI 2**, KNOB 3): it then presses the matching FM-1 button. 64 or more: pressed; below: released.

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

The DUST track plays **your sounds**. It has two engines, chosen with the sound (<kbd>PRESETS</kbd>): **SAMPLE**, a sample played as an instrument, and **SLICE**, a sample cut into slices, one per key.

## The SAMPLE engine <b class="st ok">AVAILABLE</b>

@@PATH EDIT|SAMPLE@@

<kbd>EDIT</kbd> tapped, page **SAMPLE** (1/4) then **TONE** (2/4):

| Setting | What it does |
|---|---|
| SAMPLE | the sample set: BASS, VIBES, STRGS, FLUTE, SCRCH (factory), or one of your slots |
| TUNE | the pitch, in semitones |
| BITS | the resolution, in bits: from 16 (clean) down to 4 (most crushed); fewer bits, more lo-fi grit |
| LOOP | OFF: the sample once; ON: looped while the note is held |
| CUT | a low-pass filter |
| DRIVE | drive |

## The SLICE engine <b class="st ok">AVAILABLE</b>

SLICE plays **like an MPC**:

- the **16 white keys** play slices 1 to 16, and <kbd>OCT+</kbd> gives the next 16 (17 to 32). The black keys are silent;
- the screen's tiles read **PAD 1** to **PAD 16**;
- a **controller's pads** (channel 10, notes 36 to 51, both MiniLab banks) play the slices while the DUST track is chosen, and the drums otherwise;
- to **repeat a note**, use the **ROLL**: <kbd>ARP</kbd> held + a key.

In MIDI on channel 1, note 60 is slice 1. The sequencer plays the slices in the order you write.

@@PATH EDIT|SLICES@@

<kbd>EDIT</kbd> tapped, page **SLICES** (1/4: SOURCE, SLICES, START, PITCH) then **PLAY** (2/4: MODE, BACK, DECAY, TONE). On **SLICES**, the screen draws the sample and its slices: the 16 played by the pads are lit, pad 1's brighter, with **PAD 1 = SLICE n**; turn START and you see them move.

| Setting | What it does |
|---|---|
| SOURCE | **BREAK** (a bar of drums at 120 BPM, built in) or one of your slots |
| SLICES | **4, 8, 16, 32** equal slices, **AUTO** (one per hit, found for you) or **EDIT** (your cuts, made in the editor) |
| START | shifts the slices along the keys |
| PITCH | faster = higher |
| MODE | **ONE** the slice to its end; **GATE** while the key is held; **LOOP** looped while it is held |
| BACK | backwards |
| DECAY | a fade over the slice (127: none) |
| TONE | a gentle filter |

<div class="tip" markdown="1">
At 120 BPM and SLICES 16, the BREAK's slices fall on the steps: playing the 16 in order gives the bar back.
</div>

## Your samples: 24 slots <b class="st ok">AVAILABLE</b>

LoVE's new sampler (after MASIF) replaces SLOOP's 4 slots with **24 slots of any size**, sharing **372 KB** of memory. Each sample takes just the room it needs: up to about 26 s at 22 kHz for a single one. A whole drum kit fits in one slot.

- On the FM-1, each slot shows **its sample's name**.
- Your 4 old samples are kept as they are.
- The web editor shows a **memory map** with the free room, in KB and in seconds.

## Sending a sample or a break (web editor)

**Samples** tab: choose an audio file (or **● RECORD** from the computer's input), set START and END, listen, reverse, loop. For a break, **as a BREAK (slices)**:

- cut it with **AUTO** (a slice per hit, up to 8, 12 or 16), **GRID** (4, 8 or 16 equal slices) or by hand (double-click adds or removes a cut; **SNAP 1/16** puts the cuts on the 16ths);
- say how many bars it lasts: the tempo shows;
- **Send to the FM-1**: the break goes into the slot and, if you leave the boxes ticked, onto the DUST track (SLICE engine) or onto **PULSE** as a kit (slice 1 on the first pad, up to 16), with the pattern that plays it back and its tempo.

## From the MiniLab 3 <b class="st plan">PLANNED</b>

**DUST** page: the encoders drive the SOUND bank (sample or slice, start, length, pitch, cutoff, reso, decay, direction), then ENV + LFO, then FX. The pads play the sample's 16 slices or notes. The faders become **START**, **LENGTH**, **CUTOFF**, **LEVEL**.

# Track 2 · HALO, the FM {: .ch-pad }

The HALO track is **six-operator FM** (the FM6 engine), compatible with DX7 voices. LoVE adds **96 DX7 pads**, hand-picked and levelled.

## The 96 DX7 pads <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span><kbd>PRESETS</kbd> turned: <b>SOUNDS</b> <i>the only way in</i></p>

<kbd>PRESETS</kbd> opens **SOUNDS**, an iPod classic style list in the track's colour: 7 rows on show out of the page's 16, numbered within the category, following the current sound. The current sound sits on a shaded band with a **>**, a favourite has a pink dot, a scroll bar runs on the right, an empty place reads **--**. The keys pick, <kbd>PRESETS</kbd> scrolls; a KNOB turned keeps the list open; KNOB 1 **CAT** the category, 2 **PAGE**, 3 **MOVE** (to order your FAVS), 4 **FAV** adds the sound to or removes it from the favourites.

The pads sit in three categories of 32:

| Category | Origin | Good to know |
|---|---|---|
| **PADS HISTO** | Yamaha's factory voices (DX7 ROM, VRC cartridges) | STRINGS 1, SYN-ORCH (Queen), VOICES… |
| **PADS LIBRES** | the SynprezFM compilation shipped with Dexed (GPL-3.0) | the safest to redistribute |
| **PADS HOMMAGES** | community tributes (Eno, Vangelis, Jarre…) | authors unknown; not the artists' own patches |

<b class="st ok">AVAILABLE</b> A 4th bank, **KEYS DX7**, adds 32 keyboards: pianos (1–8), electric pianos (9–20), clavinets and harpsichord (21–24), organs (25–29), mallets (30–32). It also comes from SynprezFM (Dexed, GPL-3.0): PTCH 131 to 162, MIDI bank 12.

Every pad was played and measured: a chord held 4 s, then released. Each has its **trim** so it sounds as loud as the others. The full list is in the appendix.

**Other ways to pick a pad**: the **SOUND** setting (<kbd>EDIT</kbd> page **PAD** 1/4, KNOB 1: P1 to P128); in MIDI, **Bank Select 9, 10 or 11** (12 for KEYS) then a Program Change 0–31 on channel 2.

## The FM settings <b class="st ok">AVAILABLE</b>

@@PATH EDIT|PAD@@

HALO's settings are named for what they do. <kbd>EDIT</kbd> tapped, pages **PAD** (1/4: SOUND, BRIGHT, MOTION, WIDTH) then **TONE** (2/4: GRIT, VELO):

| Setting | What it does |
|---|---|
| SOUND | the voice: F1–F8 (factory), B1–B27 (your bank), P1–P96 (LoVE's pads), P97–P128 (the KEYS) |
| BRIGHT | brightness: the modulators' level (more = brighter) |
| MOTION | motion: the voice's envelopes, slower or quicker |
| WIDTH | width: detune between voices (thickness) |
| GRIT | grit: the looped operator's feedback |
| VELO | touch response (velocity) |

The algorithm and the operators' ratios come from the chosen voice; they are no longer on the pages (a project that changed them keeps them).

<kbd>SELECT</kbd> turned, as on DUST: **VOICE** 3/4 (VOICES: POLY / MONO / LEGATO, GLIDE, MODE, NOTE), **VOICE 2** 4/4 (TRIM, DETUNE; pan and mute are on <kbd>HOME</kbd>). The LFO is under <kbd>LFO</kbd>.

**No dead knobs**: HALO plays its operators' envelopes, so on HALO <kbd>ENV</kbd> tapped opens <kbd>EDIT</kbd>'s **PAD** page straight away, the **MOTION** knob in front; **ENV DEST** keeps PITCH only, and the LFO to volume (AMP) is hidden.

## Your own DX7 voices

In the web editor, **FM6 bank** tab: **Load DX7 voices (.syx)**. If the bank is empty the voices go into B1–B27 by themselves (a DX7 file holds 32, the bank 27). **Save the bank to the FM-1**: they show in SOUNDS, category **DX7**, by name.

## Chords, scale and arpeggio <b class="st ok">AVAILABLE</b>

@@PATH SEL|SEL@@

- <kbd>SEL</kbd> tapped, page **SEL** 1/2: the key (ROOT), the scale (SCALE: CHROM, MAJ, MIN, DOR, MIX, PENTA, MPENTA, HARM, PHRY, LYD, BLUES…), **KEYS** (KNOB 3) (OFF, SNAP: wrong notes pulled into the scale, WHITE: the white keys play the scale) and **CHORD** (one key plays a chord). Page **SEL 2** 2/2: **PITCH** (transpose), **STRUM** (the chord's notes one after the other, up to 120 ms; below 0, from the top down) and **SMOOTH** (voice leading: the next chord moves as little as it can).
- <kbd>SEL</kbd> held: chords on the white keys, the **CHORD+** (7th, sus4, 9th, inversion…) on the black ones.
- <kbd>ARP</kbd> tapped, page **ARP** 1/2: 15 modes (UP, DN, UPDN, RND, ORD, REPEAT, CONV, DIVG, PINKY, THUMB, WALK, CHORD…), RATE from 1/4 to 32T, OCT, GATE; page **ARP 2** 2/2: SWING, PROB, HOLD, ORDER. On PULSE, <kbd>ARP</kbd> opens the 16 sounds' mixer (PULSE chapter).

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

<kbd>EDIT</kbd> tapped, pages **303** (1/5: CUT, RES, ENV, DEC), **MORE** (2/5: ACCENT, WAVE, DRIVE, SLIDE), **FILTER** (3/5: FILTER, TRACK, FM, MUFFLE), **VOICE** (4/5: SUB, PW, VOICES, NOTE), **VOICE 2** (5/5: ACCDEC, SOFT, DECAY, TRIM). On 303 and FILTER the screen draws the filter curve (CUT, RES); on VOICE 2, the envelope (SOFT, DEC).

| Setting | What it does |
|---|---|
| **CUT** | the filter's cutoff |
| **RES** | resonance: up high, the filter sings, then screams |
| **ENV** | ENV MOD: how far the envelope opens the filter on each note |
| DEC | that envelope's length |
| ACCENT | accent strength (accented steps open further and hit harder) |
| WAVE | **SAW** or **SQR** (square) |
| DRIVE | drive after the filter |
| SLIDE | the glide time between two tied notes |
| **FILTER** | page 3/5, KNOB 1: the filter's character. **PURE** (default): the clean 303 filter; **ANALOG**: an analog circuit's colour; **ANALOG+**: stronger still. Kept with the sound; in the web editor, the ACID sound's FILTER knob |
| TRACK | the filter follows the keyboard: the higher the note, the more it opens |
| FM | the oscillator modulates the cutoff: a sharper bite |
| MUFFLE | a soft clip on the VCA that rounds and thickens |
| SUB | a square one octave down |
| PW | the square's width (heard with WAVE SQR) |
| VOICES · NOTE | the voice mode and note priority |
| ACCDEC | the decay of accented notes |
| SOFT | a soft attack for unaccented notes |
| DECAY | DEC's range: **303** (the original) or **WIDE** (30 ms to 3 s) |
| TRIM | the track's level |

**No dead knobs**: the 303 has its own envelope (DEC, page 303), so on ACID <kbd>ENV</kbd> tapped opens <kbd>EDIT</kbd>'s **303** page straight away, the **ENV** knob in front. Voice settings that do nothing on the 303 are not on its pages: the LFO to pitch and volume, GLIDE and MODE (the glide is SLIDE), DETUNE; PAN and MUTE are on HOME. In **LFO DEST**, the 4th slot is empty on ACID.

The track's factory sounds: **ACID 303**, **ACID SQR**, **DEEP 303**, **SCREAM 303**.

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

Like a Drum Rack, PULSE has **five kits**: **INIT** and your **KIT 1 to KIT 4**. On the **KIT** page, KNOB 1 steps through them (INIT, KIT 1… KIT 4).

| Kit | |
|---|---|
| **INIT** | LoVE's base kit (its 16 LXR engines). It never changes: always the same starting point |
| **KIT 1 to KIT 4** | your kits, each a copy of INIT that you sculpt cell by cell (engine or sample) |
| **USR** | your sample slots played as a kit (16 pads) |

**Sculpt without losing INIT**: if you touch a cell while INIT plays, LoVE copies INIT into the first KIT still blank, makes the change there and switches to it; the screen shows **KIT 2 · FROM INIT** (for example). With all four taken: **INIT EDITED: 4 KITS USED**, and nothing changes. On a KIT, every setting is kept in that kit.

Kits are **kept with the project**; **NEW** keeps them too (a new project starts on INIT, your kits stay). A project from before 0.9 B5.20 whose drums had been edited opens on **KIT 1**, which holds its sounds. Each sound's **PAN**, **CHOKE** and **VELO**, and the drums' level, reverb and pan stay with the track: changing kit leaves them alone.

**A sample in a cell, like a Drum Rack** <b class="st ok">AVAILABLE</b>: in a PULSE kit, any cell can play one of your samples instead of an LXR engine. On the **SOURCE** page, turn **MODEL** to **SAMPLE**: KNOB 2 **PITCH** (in semitones, ±0: as recorded), KNOB 4 **SAMPLE** the slot **U1 to U24**. If the U slot holds a kit, the sound on the same key plays; otherwise its one sound. It keeps **TONE** and **DRIVE** (FILTER page), **LOFI** (AMP page), **DECAY** (SOUND page and the ENVELOPES view: at the top, the sample to its end), and PAN, VELO, CHOKE (MIX page). The other cells keep their engines: your own gabber kick on 1, the LXR snare on 3. From the web editor, **Kit from samples** tab, **INTO PULSE** does it for every pad at once.

## The drum pages <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span>on PULSE, <kbd>SEQ</kbd>: <b>GRID → PATTERN</b>; <kbd>EDIT</kbd>: <b>KIT → SOUND → SOURCE → FILTER → HIT → AMP → MIX</b></p>

<kbd>SELECT</kbd> turned moves from page to page:

| Page | What it sets |
|---|---|
| **GRID** (the grid) | the **black keys** pick the sound, the **white keys** are the page's 16 steps for that sound. KNOB 1 SOUND, 2 STEP, 3 **LEVEL** (OFF: no hit, GHOST, SOFT, NORM, HARD), 4 **PROB** in notches (100, 90, 70, 50, 30, 10 %, 1 OF 2, 2 OF 2: every other loop); <kbd>OCT-</kbd> / <kbd>OCT+</kbd> the page; <kbd>OCT+</kbd> held: the hit's sheet (RATCHET, NUDGE, FILL, MOVE, COPY, DELETE) |
| **KIT** | KNOB 1 **KIT** the kit (**INIT**, **KIT 1** to **KIT 4**), 2 **LEVEL** the drums' level, 3 **REVERB** their send, 4 **PAN** |
| **SOUND** | KNOB 1 the sound, 2 its TUNE, 3 its **DEC**: its length against the kit's, from X0.06 to X15 (X1.0: the kit's own; 8 steps up double it, 8 down halve it), 4 its LEVEL (−12 to +6 dB) |
| **SOURCE** | KNOB 1 **MODEL** the sound's model: DRUM, SNARE, CLAP, HAT, OPEN HAT, CYMBAL, **SAMPLE** (one of your samples, above) (a new model starts from its own values); 2 **PITCH**; 3 **WAVE**: SINE, TRI, SAW, SQUARE, NOISE, PWM; 4 **RATIO**, shown as **FM RAT** (DRUM), **COLOUR** (SNARE, CLAP) or **METAL** (hats, cymbal) |
| **FILTER** | **TONE** (the cutoff), **RESO**, **TYPE** (LP, HP, BP, BP2, NOTCH, PEAK, LP2), **DRIVE** |
| **HIT** | the attack: **PUNCH** (the pitch envelope), **SWEEP** (how long it falls), **SNAP** (the attack click), **CLICK** (SNAP, OFFSET or a transient T1, T2…) |
| **AMP** | **ATTACK**, **CURVE** (the decay's shape, linear to exponential), **BEND**, **LOFI** |
| **MIX** | **PAN**, **VELO** (velocity sensitivity), **CHOKE** (KIT: the hats as before; A, B, C: sounds of one group cut each other), **GRIT**, shown as **FM** (DRUM), **NOISE** (SNARE, CLAP) or **RING** (hats, cymbal) |

On **FILTER** and **AMP**, the screen draws the chosen sound: its filter curve, or its envelope (rise, fall, curve), in one clean line. The bottom of the screen names the track and the sound (**PULSE SNARE**). On PULSE, <kbd>SEL</kbd> has no page (**NO SEL ON PULSE**). The sound's length (**DEC**) stays on the SOUND page. A knob the model has no use for shows **--**; on a **USR** kit, only PAN, VELO and CHOKE act.

**The 16 sounds at once** <b class="st ok">AVAILABLE</b>: on PULSE, three buttons show the whole kit, each its own domain.

| Button · page | What it shows | KNOB 1 · 2 · 3 · 4 |
|---|---|---|
| <kbd>ARP</kbd> · **MIXER** | 16 faders, one per sound | SOUND · LEVEL (dB) · PAN · MUTE |
| <kbd>LFO</kbd> · **FILTERS** | the chosen sound's filter curve: TYPE its shape, TONE the cutoff, RESO a bump at the cutoff | SOUND · TONE · RESO · TYPE |
| <kbd>ENV</kbd> · **ENVELOPES** | the chosen sound's envelope: the rise (ATTACK), the fall (DECAY), CURVE bending it (<kbd>SELECT</kbd>: the ENV page) | SOUND · ATTACK · DECAY · CURVE |

**Muting a sound**: on **MIXER** (<kbd>ARP</kbd>), a key tapped mutes its sound or brings it back, in one tap. Or <kbd>EDIT</kbd> held + a black key: **MUTE** mode, the white keys mute their sound (not saved).

**Soft or hard hits**: <kbd>OCT-</kbd> / <kbd>OCT+</kbd> held while you play.

## In MIDI

Channel 4 or 10. **GLO > MIDI**, the drum notes setting: **GM** (36 kick, 38 snare, 42 hat…) or **PADS** (notes 36 to 51: the 16 sounds in order, ideal for the MiniLab's pads).

## From the MiniLab 3 <b class="st plan">PLANNED</b>

**PULSE** page: banks KIT (kit, tuning, decay, level), SOUND HIT (the LXR settings of the last sound played, Elektron-style), FX. The pads play the 16 sounds; in **STEPS** mode they are the chosen sound's 16 steps. The faders become a kit mixer by family: **KICKS**, **SNARES + CLAP**, **HATS + CYMBALS**, **PERCS**.

# The sequencer {: .ch-love }

SLOOP 3's whole sequencer: **8 patterns per track**, up to **128 steps**, each pattern with its own sound.

## Writing

@@PATH SEQ|NOTES@@

- **Step by step**: <kbd>SEQ</kbd> held, a key per step. A step held: KNOB note, velocity, ratchet, nudge; <kbd>PRESETS</kbd> a lock; <kbd>OCT+</kbd> its condition, <kbd>OCT-</kbd> clears it.
- **NOTES**, the full-screen piano roll: <kbd>SEQ</kbd> tapped, page **NOTES** 1/2. The keys write the step; KNOB STEP, NOTE, LEN, FORCE; <kbd>PRESETS</kbd> the zoom (8, 16, 32, 64 steps); <kbd>OCT+</kbd> held, the note's sheet: SLIDE, NUDGE, FILL, MOVE, COPY, DELETE. **Erasing a note**: <kbd>EDIT</kbd> held + its key (<kbd>EDIT</kbd> tapped alone no longer erases).
- **PATTERN**: <kbd>SEQ</kbd>, <kbd>SELECT</kbd> one notch, page 2/2 (on PULSE too, after GRID): LEN (length), DIV (speed), SWING, GATE.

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
- By default, recording snaps to the steps (**QUANT ON**). To keep your notes exactly where you played them: <kbd>REC</kbd> armed while stopped (REC READY), KNOB 4 **QUANT OFF**.
- **The free take**: on an empty project, <kbd>REC</kbd> then play (PLAY FREELY). The take starts on your first note. Press <kbd>REC</kbd> on the "1" after your last bar: LoVE makes a loop of 1, 2 or 4 bars at the tempo you played.
- <kbd>REC</kbd> held 2 s: the track is erased (<kbd>EDIT</kbd> + <kbd>OCT-</kbd> brings it back).

## Locks, conditions, ratchets

| Tool | What it does |
|---|---|
| **Lock** | a value of the sound or the mix set for one step only |
| **Condition** | the step plays by a rule: FILL, NO FILL, 1 of 2 … 4 of 4, or a 10 % to 90 % chance |
| **Ratchet** | the step repeated quickly (follows the swing) |
| **Nudge** | the step moved finely |
| **Accent / Slide** | mostly for the 303: louder, glided |

## Launching clips <b class="st ok">AVAILABLE</b>

A **clip** is **one track's pattern**: each track has 8. A **scene** is **the same row on all 4 tracks** (pattern 3 everywhere, for example). A launched clip starts **on the next bar**, never in the middle of a beat. **Each clip keeps its own sound**: it comes back when the clip starts.

### On the FM-1: the launch screen

<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd> <b>tapped</b>, from any page <i>hands free; title SCENES (or the track's name) on screen. SAVE held gives the same keys.</i></p>

<div class="diagram">
<svg viewBox="0 0 640 268" role="img" aria-label="The FM-1's launch screen: SAVE tapped, keys 1 to 8 the clips, 9 COPY, 13 to 16 the song and the scope">
<rect x="0" y="0" width="640" height="268" rx="10" fill="#1B1B20"/>
<rect x="20" y="16" width="84" height="40" rx="8" fill="#FF4FB0"/>
<text x="62" y="42" text-anchor="middle" class="d-t" style="fill:#0A0A0C">SAVE</text>
<text x="116" y="33" class="d-t" style="fill:#FF4FB0">① TAP SAVE (FROM ANYWHERE)</text>
<text x="116" y="50" class="d-s">the launch screen stays open (title SCENES)</text>
<path d="M20 84 v-8 h302 v8" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="172" y="70" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">② PATTERNS 1–8: THE CLIPS</text>
<rect x="20" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="20" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="38.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P1</text>
<text x="38.0" y="162" text-anchor="middle" class="d-k">1</text>
<rect x="58" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="58" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="76.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P2</text>
<text x="76.0" y="162" text-anchor="middle" class="d-k">2</text>
<rect x="96" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="96" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="114.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P3</text>
<text x="114.0" y="162" text-anchor="middle" class="d-k">3</text>
<rect x="134" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="134" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="152.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P4</text>
<text x="152.0" y="162" text-anchor="middle" class="d-k">4</text>
<rect x="172" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="172" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="190.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P5</text>
<text x="190.0" y="162" text-anchor="middle" class="d-k">5</text>
<rect x="210" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="210" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="228.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P6</text>
<text x="228.0" y="162" text-anchor="middle" class="d-k">6</text>
<rect x="248" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="248" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="266.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P7</text>
<text x="266.0" y="162" text-anchor="middle" class="d-k">7</text>
<rect x="286" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="286" y="92" width="36" height="22" rx="3" fill="#FF4FB0"/>
<text x="304.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">P8</text>
<text x="304.0" y="162" text-anchor="middle" class="d-k">8</text>
<rect x="324" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="324" y="92" width="36" height="22" rx="3" fill="#F2F1EC" stroke="#0A0A0C" stroke-width="1.5"/>
<text x="342.0" y="108" text-anchor="middle" class="d-l" style="fill:#0A0A0C">COPY</text>
<text x="342.0" y="162" text-anchor="middle" class="d-k">9</text>
<rect x="362" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<text x="380.0" y="162" text-anchor="middle" class="d-k" style="fill:#B0B0B8">10</text>
<rect x="400" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<text x="418.0" y="162" text-anchor="middle" class="d-k" style="fill:#B0B0B8">11</text>
<rect x="438" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<text x="456.0" y="162" text-anchor="middle" class="d-k" style="fill:#B0B0B8">12</text>
<rect x="476" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="476" y="92" width="36" height="22" rx="3" fill="#7A7A86"/>
<text x="494.0" y="162" text-anchor="middle" class="d-k">13</text>
<rect x="514" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="514" y="92" width="36" height="22" rx="3" fill="#7A7A86"/>
<text x="532.0" y="162" text-anchor="middle" class="d-k">14</text>
<rect x="552" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="552" y="92" width="36" height="22" rx="3" fill="#7A7A86"/>
<text x="570.0" y="162" text-anchor="middle" class="d-k">15</text>
<rect x="590" y="92" width="36" height="78" rx="3" fill="#F2F1EC"/>
<rect x="590" y="92" width="36" height="22" rx="3" fill="#7A7A86"/>
<text x="608.0" y="162" text-anchor="middle" class="d-k">16</text>
<line x1="494.0" y1="172" x2="494.0" y2="184" stroke="#7A7A86" stroke-width="1.5"/>
<line x1="532.0" y1="172" x2="532.0" y2="184" stroke="#7A7A86" stroke-width="1.5"/>
<line x1="570.0" y1="172" x2="570.0" y2="184" stroke="#7A7A86" stroke-width="1.5"/>
<line x1="608.0" y1="172" x2="608.0" y2="184" stroke="#7A7A86" stroke-width="1.5"/>
<text x="552" y="202" text-anchor="middle" class="d-s">13 LOOP/SONG · 14 SONG REC</text>
<text x="552" y="218" text-anchor="middle" class="d-s">15 <tspan style="fill:#FF4FB0;font-weight:700">SCENES/CLIPS</tspan> · 16 LINES</text>
<text x="620" y="256" text-anchor="end" class="d-s2">SCENES: the 4 tracks · CLIPS: the chosen track</text>
<text x="20" y="202" class="d-s"><tspan style="fill:#fff;font-weight:700">one press:</tspan> that pattern starts on the next bar (stopped: at once)</text>
<text x="20" y="218" class="d-s"><tspan style="fill:#fff;font-weight:700">SAVE held, several:</tspan> a chain, played in order</text>
<text x="20" y="234" class="d-s"><tspan style="fill:#fff;font-weight:700">9 COPY then a key:</tspan> what plays is copied into that pattern</text>
</svg>
<p class="cap">The FM-1's white keys, the launch screen open. A long press launches, it never overwrites.</p>
</div>

| I want to… | Gesture |
|---|---|
| **launch a scene** (all 4 tracks) | launch screen + key **1–8** (title **SCENES**, the default) |
| **launch one track's clip** | pick the track (<kbd>ALGORITHM</kbd>), key **15 CLIPS** (the title becomes the track's name), then key **1–8** |
| **chain clips** | <kbd>SAVE</kbd> held + several keys 1–8 tapped in a row: a **chain** (CHAIN 1→3→2) |
| **go back to the clip as saved** | the playing pattern's key |
| **keep what plays in a clip** | key **9 COPY** (it lights), then key **1–8**; a written pattern asks **AGAIN**: the key again |
| **give the track's sound to its 8 clips** | key **9 COPY**, then <kbd>KNOB 1</kbd> turned right |
| **mute a track** | <kbd>GLO</kbd> held + key **1–4** (the MIX layer) |
| **play the song** | key **13** (LOOP ↔ SONG); **14** records it live; **16 LINES** opens the song's lines |

**On screen**, all in the track's colour: in **CLIPS** the playing pattern is full; in **SCENES** it is framed and a strip at each tile's foot shows the 4 tracks (lit: it plays that pattern; dark: it has notes there). The one waiting for the bar **blinks**. A written pattern is grey, an empty one dark; a dot marks a pattern with another sound. On the keys: the playing one blinks, written patterns lit, empty ones faint.

### In the web editor: the Clips grid

<p class="path"><span class="pl">GET THERE</span>web editor, <b>LIVE</b> tab, <b>Clips</b> card</p>

<div class="diagram">
<svg viewBox="0 0 640 276" role="img" aria-label="The web editor's Clips grid: a column per track, a row per pattern, the scenes on the right, mutes and STOP below">
<rect x="0" y="0" width="640" height="276" rx="10" fill="#1B1B20"/>
<text x="99.0" y="28" text-anchor="middle" class="d-t" style="fill:#3D7BFF;font-size:15px">DUST</text>
<text x="213.0" y="28" text-anchor="middle" class="d-t" style="fill:#22D39B;font-size:15px">HALO</text>
<text x="327.0" y="28" text-anchor="middle" class="d-t" style="fill:#FFD21F;font-size:15px">ACID</text>
<text x="441.0" y="28" text-anchor="middle" class="d-t" style="fill:#FF5A36;font-size:15px">PULSE</text>
<text x="552" y="28" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">SCENE</text>
<text x="22" y="63" text-anchor="middle" class="d-s2">1</text>
<rect x="46" y="40" width="106" height="36" rx="5" fill="#3D7BFF"/>
<rect x="52" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="58" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="160" y="40" width="106" height="36" rx="5" fill="#22D39B" opacity=".35"/>
<text x="172" y="63" class="d-l" style="fill:#fff">▶ P1</text>
<rect x="274" y="40" width="106" height="36" rx="5" fill="#FFD21F"/>
<rect x="280" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="286" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="388" y="40" width="106" height="36" rx="5" fill="#FF5A36"/>
<rect x="394" y="68" width="56" height="4" rx="2" fill="#fff"/>
<text x="400" y="61" class="d-l" style="fill:#0A0A0C">▶ P1</text>
<rect x="502" y="40" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="63" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 1</text>
<text x="22" y="105" text-anchor="middle" class="d-s2">2</text>
<rect x="46" y="82" width="106" height="36" rx="5" fill="#3D7BFF" opacity=".35"/>
<text x="58" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="160" y="82" width="106" height="36" rx="5" fill="#34343C" stroke="#FF4FB0" stroke-width="2.5" stroke-dasharray="6 4"/>
<text x="172" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="274" y="82" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="388" y="82" width="106" height="36" rx="5" fill="#FF5A36" opacity=".35"/>
<text x="400" y="105" class="d-l" style="fill:#fff">▶ P2</text>
<rect x="502" y="82" width="100" height="36" rx="5" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="552" y="105" text-anchor="middle" class="d-l" style="fill:#FF4FB0">▶ 2</text>
<text x="22" y="147" text-anchor="middle" class="d-s2">3</text>
<rect x="46" y="124" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="160" y="124" width="106" height="36" rx="5" fill="#26262C"/>
<rect x="274" y="124" width="106" height="36" rx="5" fill="#FFD21F" opacity=".35"/>
<text x="286" y="147" class="d-l" style="fill:#fff">▶ P3</text>
<rect x="388" y="124" width="106" height="36" rx="5" fill="#FF5A36" opacity=".35"/>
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
<rect x="46" y="253" width="14" height="14" rx="3" fill="#3D7BFF"/><text x="66" y="264" class="d-s">playing (the bar: its loop)</text>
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
| **pick a clip's sound** | **right-click** > **Clip sound…**: a preset for that clip (its name shows in the slot) |
| **pick the track on the FM-1** | click the track's name |

Copy, paste and duplicate carry the sound along with the notes. A PULSE clip only pastes onto PULSE. On the MiniLab 3, launching from the pads is described in the MiniLab chapter (<b class="st plan">PLANNED</b>).

### The song

**SONG**: <kbd>SAVE</kbd> tapped (the launcher), then <kbd>SELECT</kbd> one notch. The song records live (<kbd>SAVE</kbd> held + 14 SONG REC) or is written line by line (SONG: LINE, PAT, BARS).

<div class="tip" markdown="1">
**What plays is free, the 8 patterns are safe.** What you change while playing is kept by the autosave; a pattern only changes when you save it. A pattern you leave and play again comes back as it was saved. While the playing pattern has unsaved changes, the screen shows a star after its number (**P1\***). The first tap that would leave it (or put it back as saved) only shows **P1 CHANGED: AGAIN TO LEAVE**; another tap within 3 s goes, and the changes are lost. To keep them, hold the key (save). <b class="st ok">AVAILABLE</b>
</div>

# Mixing and effects {: .ch-love }

## The MIX page <b class="st ok">AVAILABLE</b>

**The mixer is <kbd>HOME</kbd>**: the **TRACKS** screen, KNOB 1 **LEVEL**, 2 **PAN**, 3 **MUTE**, 4 **SOLO** of the chosen track (<kbd>ALGORITHM</kbd>). Swing is on <kbd>GLO</kbd> > GLOBAL (or PATTERN), the step count on PATTERN. The MIX layer stays for live play:

<p class="path"><span class="pl">GET THERE</span><kbd>GLO</kbd> <b>held</b> <i>the MIX layer, while GLO is held</i></p>

One column per track.

| Keys | Role |
|---|---|
| 1–4 | mute DUST, HALO, ACID, PULSE |
| 6–9 | solo the same tracks (the row under the mutes) |
| 11 | FILL while held |
| 12 | a one-bar FILL |
| 16 | TAP tempo |
| KNOB 1–4 | the levels |

## Track and shared effects

@@PATH FX|FX@@

<kbd>FX</kbd> tapped, seven pages:

- **FX** 1/7: the track's sends, DST, CHO, DLY, REV;
- **FILTER** 2/7: the track's one-knob filter (left low-pass, right high-pass);
- **SLICER** 3/7: a 16-step rhythmic chopper (GATE or STUT);
- **INSERT** 4/7 (SOFT, HARD, FOLD, FUZZ, CRUSH, PHASER, FLANGER, CHORUS) and **INSERT 2** 5/7, its mix;
- **DLY** 6/7 (TIME, FDBK, COLR, MIX) and **REV/CHO** 7/7 (SIZE, DAMP, CRT, CDP), shared by the tracks.

**Ping-pong delay** <b class="st ok">AVAILABLE</b>: on **DLY**, turn TIME past **1/4.**: the same times come back, now in ping-pong, and the label reads **PING**. Each echo bounces from one side to the other. Turn back down for the plain delay; the time is kept. Off in new projects and in older ones; saved with the project.

**The reverb** is more diffuse: the sound blooms into a cloud instead of close-spaced echoes, with no flutter. **The output** is 3 dB louder than before 0.9 B5.17; turn your volume down a little the first time.

The master bus is under <kbd>GLO</kbd> > **MASTER** 2/11: VINYL, DUCK, FILT, ROLL.

## The 27 punch-ins <b class="st ok">AVAILABLE</b>

<p class="path"><span class="pl">GET THERE</span><kbd>FX</kbd> <b>held</b> <i>+ a key</i></p>

<kbd>FX</kbd> held + a key: the effect on the whole mix while the key is held. <kbd>FX</kbd> held + <kbd>HOME</kbd> locks the layer.

<div class="punch">
<span>1/4</span><span>1/8</span><span>1/16</span><span>1/32</span><span>STUT</span><span>REV</span><span>STOP</span><span>HALF</span><span>LP</span><span>HP</span><span>PHONE</span><span>CRUSH</span><span>ALIAS</span><span>GATE</span><span>ECHO</span><span>WOBBL</span><span>-LOW</span><span>-MID</span><span>-HIGH</span><span>RWND</span><span>OCT+</span><span>FLANG</span><span>PAN</span><span>FREEZ</span><span>8T</span><span>MONO</span><span>FADE</span>
</div>

In the layer: KNOB 1 the **DJ filter** (left low-pass, right high-pass), 2 **VINYL**, 3 **DUCK** (pumping under the kick), 4 the track's filter; <kbd>SELECT</kbd> the fade; <kbd>OCT-</kbd> REV THROW, <kbd>OCT+</kbd> ECHO THROW.

@@PATH GLO|DUCK@@

**DUCK per track** <b class="st ok">AVAILABLE</b>: <kbd>GLO</kbd> > **DUCK** 3/11 (right after MASTER). KNOB 1 to 3 set how much DUST, HALO and ACID pump under the kick (100 %: all of DUCK, 0: not at all), KNOB 4 **LEN** how long: 1/16, 1/8 (as before) or 1/4. Kept with the project.

@@PATH GLO|GLUE@@

**GLUE** <b class="st ok">AVAILABLE</b>: <kbd>GLO</kbd> > **GLUE** 4/11 (right after DUCK), a bus compressor that welds the four tracks together. KNOB 1 **GLUE**: the amount, from 0 (off) to 100. KNOB 2 **TRACK**: the track to set (DUST, HALO, ACID or PULSE). KNOB 3 **GLUED**: IN, the track goes through the glue; OUT, it is not compressed but still drives the compressor (PULSE set OUT makes the rest breathe while the drums stay unsquashed). KNOB 4 **GR DB**: what GLUE and the limiter take off, in dB, live. On the **TRACKS** page a small GR bar shows once reduction passes 0.5 dB. Kept with the project; an older project opens with GLUE off.

@@PATH GLO|COLOUR@@

**COLOUR** <b class="st ok">AVAILABLE</b>: <kbd>GLO</kbd> > **COLOUR** 5/11 (right after GLUE), the master's colour. KNOB 1 **TILT** (−100 to +100): leans the sound towards the lows (below 0) or the highs (above). KNOB 2 **LOW** (−100 to +100): takes away or adds bottom end. KNOB 3 **DRIVE** (0 to 100): drive on the whole mix. KNOB 4 **GR DB**: what the limiter takes off, in dB, live (DRIVE pushes it).

@@PATH GLO|TEXTURE@@

**TEXTURE** (<kbd>GLO</kbd>, pages **TEXTURE** 6/11: SRC, LEVEL, TONE, MOVE; **TEXTURE 2** 7/11: RATE, WHEN, DUCK): a bed of sound under the mix.

<div class="tip" markdown="1">
**On the FM-1's small speaker**: <kbd>HOME</kbd> held, <kbd>SELECT</kbd> to AUDIO, **SPEAKER LOWCUT ON**. Without it the drums sound very weak on the speaker. On headphones or speakers, leave it OFF.
</div>

# Projects and saving {: .ch-love }

- **One project** lives on the FM-1, guaranteed to fit even when full (4 tracks × 8 patterns of 128 steps, each pattern with its sound, notes and locks, the song).
- **Autosave**: stopped, after 2.5 s without a touch, at most every 20 s, in flash, safe from a power cut. It never interrupts the sound.
<p class="path"><span class="pl">GET THERE</span><kbd>SAVE</kbd>, <kbd>SELECT</kbd> two notches: <b>PROJECT</b> <i>KNOB 1 SAVE, 2 NEW, 3 LOAD</i></p>

- **Saving by hand**: page **PROJECT**, KNOB 1 **SAVE**; KNOB 2 **NEW** (an empty project), KNOB 3 **LOAD** (the saved project). NEW and LOAD ask for confirmation when something would be lost. The menu (<kbd>HOME</kbd> held) has a PROJECT section too. The <kbd>HOME</kbd> held + key shortcuts are gone.

## The project manager (web editor) <b class="st ok">AVAILABLE</b>

Your other projects live **in the web editor**: a library kept in the browser (name, date, tempo, preview). One click **sends** a project to the FM-1 or **keeps** the one it has. The **full backup** takes the project, your sounds and your samples in one file, and restoring puts it all back.

# The MiniLab 3 {: .ch-love }

Arturia's MiniLab 3 brings what the FM-1 lacks on stage: **8 encoders**, **4 faders**, **8 pads** (two banks, A and B), a clickable **main encoder** and a 25-key keyboard. It receives nothing from the FM-1: **all the state is read on the FM-1's screen**.

## What works today <b class="st ok">AVAILABLE</b>

With LoVE's MIDI as it is, the MiniLab already plays every track:

- **The keyboard**: set its channel to 1 (DUST), 2 (HALO), 3 (ACID) or 4 (PULSE); or set the FM-1's MIDI IN to **SEL** so it plays the track chosen.
- **The pads**: channel 10, notes **36 to 51**, with the FM-1's drum notes on **PADS** (GLO > MIDI): the pads play the 16 sounds in order, or the 16 slices when the DUST track is chosen in SLICE.
- **Encoders and faders**: the standard CCs are understood directly (table below). For any other setting, **MIDI LEARN**: <kbd>GLO</kbd> + F#3, touch the setting on the FM-1, turn the encoder.
- **The FM-1's buttons, remotely**: on the REMOTE channel (GLO > MIDI), CC 102 to 115 press FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT−, OCT+ (64 and up: pressed). So a pad in CC mode can press <kbd>PLAY</kbd>.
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
| 0 + Program Change | the sound (banks 9–11: the HALO's DX7 pads) |

### The mixer page <b class="st ok">AVAILABLE</b>

With no box and no computer, the MiniLab 3 becomes the four tracks' mixing desk. **Wiring**: the MiniLab's MIDI DIN output, through a DIN → jack adapter, into the FM-1's **MIDI IN**; on the FM-1, MIDI IN anything but **OFF** (TRACKS advised). The channel does not matter. **Setup**: in Arturia's MIDI Control Center, a user program where every control sends a **CC**, knobs in **Absolute** mode; send it to the MiniLab and select it.

| Control | CC | DUST · HALO · ACID · PULSE |
|---|---|---|
| Faders 1–4 | 20–23 | each track's **level** |
| Knobs 1–4 (top row) | 24–27 | the **low cut** (ACID: the 303's **resonance**) |
| Knobs 5–8 (bottom row) | 28–31 | the **high cut** (ACID: the 303's **cutoff**) |

Low cut: nothing at 0, the bass goes as you turn up. High cut: nothing at full, the treble goes as you turn down. DUST, HALO and PULSE have one track filter: the last knob turned drives it; set the other back to rest to return. On ACID, cutoff and resonance are the sound's own (saved with it). No pickup: the value jumps to the knob's position on its first move.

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
<g><rect x="490" y="24" width="30" height="30" rx="4" fill="#3D7BFF"/><rect x="526" y="24" width="30" height="30" rx="4" fill="#22D39B"/><rect x="562" y="24" width="30" height="30" rx="4" fill="#FFD21F"/><rect x="598" y="24" width="30" height="30" rx="4" fill="#FF5A36"/>
<rect x="490" y="62" width="30" height="30" rx="4" fill="#3D7BFF" opacity=".55"/><rect x="526" y="62" width="30" height="30" rx="4" fill="#22D39B" opacity=".55"/><rect x="562" y="62" width="30" height="30" rx="4" fill="#FFD21F" opacity=".55"/><rect x="598" y="62" width="30" height="30" rx="4" fill="#FF5A36" opacity=".55"/></g>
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

In **CLIPS** mode, pad **bank A** is a **4 tracks × 2 rows** grid and **bank B** the command row. The pads take the tracks' colours (MiniLab preset): blue, green, yellow, coral.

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

Until they have their page on the FM-1, the generators are driven from the web editor, **Generators** tab. You start from a **genre**, which sets a tempo, a key and a character:

| Genre | Style | Tempo and key |
|---|---|---|
| **ÉCLATS** | IDM | 168 BPM, D dorian |
| **VELOURS** | UK garage 2-step | 132 BPM, F minor, swing 55 |
| **ABYSSE** | hypnotic deep techno / house and industrial | 124 BPM, G phrygian |
| **NÉON** | French touch / outrun | 118 BPM, E minor |

- **Key** and **scale**: minor, dorian, phrygian, major, harmonic minor, lydian.
- **Steps** (16, 32 or 64), **density**, and **destination**: the playing pattern or one of patterns 1 to 8.
- **Its tempo and swing**: ticked, the project takes the genre's.
- **Tracks to tick**: an unticked track keeps its notes, but still guides the others (a bass written by hand steers the chords, for example).
- **🎲**: a new take, for everything or for one track. Each take has a **number**: the same number gives the same result back.
- **↶ as before**: puts back the patterns from before the generation.

# The web editor {: .ch-love }

Open the editor (`editor.html`, made by the build) in Chrome, Edge or Opera on a computer, connect the FM-1 over USB, **Connect**.

At the top, a **transport bar** always shows: play/stop, record, the position, the **BPM** (− and + buttons, drag or wheel, **TAP**) and the current track. When you move a setting in the editor, the FM-1 selects its track and opens its page, with the knob's dial.

The tabs, on the left:

| Tab | What it does |
|---|---|
| **LIVE** | the FM-1 played from the screen: transport, **Clips** (a session grid: one column per track, a ▶ scene button at the end of each row, a row of ■ mute buttons plus STOP, and a progress bar on the clip that's playing), MORPH, mix, punch-ins (LATCH), keyboard and pads, master, set list, recording the sound as WAV, MIDI LEARN |
| **Sound** | the track's sound as knobs, heard at once; A / B, COPY / PASTE, RANDOM; keep among your 32 sounds |
| **Sequencer** | the piano roll (PULSE: the 16 sounds' grid); velocity, length, condition, ratchet, ACCENT, SLIDE; locks; MIDI files: the import and export buttons, and the pick of the pattern to export, sit in the top bar, next to the pattern and follow controls |
| **Mixer** | the tracks, delay, reverb, chorus, master |
| **Song** | the song line by line |
| **Library** | your 32 sounds, your 16 favourites, the FM-1's sounds |
| **Generators** | the generators by genre (chapter *The generators*) <b class="st ok">AVAILABLE</b> |
| **Samples** | your slots: sending, slicing, recording (DUST chapter) |
| **Kit from samples** | up to 16 WAVs on the pads, placed by their names; **INTO PULSE** writes them to a U slot and makes each pad with a sound a **SAMPLE** cell of the PULSE kit (the others keep their engines); **SEND** only writes the slot. At the bottom, **PULSE plays**: the **INIT**, **KIT 1** to **KIT 4** buttons pick the kit played (as KNOB 1 on the KIT page does); **Back to INIT** resets the chosen KIT to INIT (its cells are lost, after a confirmation) |
| **Drum kit** | the kits, TUNE and DECAY per pad |
| **FM6 bank** | B1–B27 and your .syx files (HALO chapter) |
| **Projects** | the project, the library, the full backup |
| **Settings** | the menu's and MIDI's settings |

**LIVE's clips**: their diagram and every gesture are in *Launching clips* (the sequencer chapter).

While something is being sent, the FM-1 shows **EDITOR BUSY** and does not save. A transfer cut halfway is dropped after 10 s: send it again.

<b class="st ok">AVAILABLE</b> The web editor moves to the LoVE charte: the LoVE ♥ logo, the same colours and names as the FM-1's screen, the chosen track in its colour, LoVE pink as the accent on both. The note's "probability / condition" box sets a step's chance or condition.

# Settings, MIDI and rescue {: .ch-love }

## The menu

<p class="path"><span class="pl">GET THERE</span><kbd>HOME</kbd> <b>held 0.7 s</b> <i>then SELECT turned: the sections</i></p>

<kbd>HOME</kbd> held 0.7 s: **PROJECT**, **SCREEN** (KNOB 1: **KNOB ACCEL**, knob acceleration), **LIGHTS**, **AUDIO** (SPEAKER LOWCUT…), **SEQ**, **SYSTEM** (KNOB 4: the **VERSION**, e.g. **0.9 B5.27**; the web editor shows it too). <kbd>SELECT</kbd> the sections, KNOB 1–4 their settings, <kbd>HOME</kbd> closes.

## The MIDI pages (<kbd>GLO</kbd>)

@@PATH GLO|MIDI@@

Three <kbd>GLO</kbd> pages: **MIDI** 8/11 (IN, GOT, OUT, BEND), **MIDI 2** 9/11 (FX CH, DR MAP, REMOTE, CLOCK), **SYNC** 10/11 (SYNC, CPU).

SYNC's **CPU** knob always shows, USB plugged in or not: the **mean/worst** load since power-on (for example 41/63%). If an overload stops the processor's second core, LoVE restarts it by itself; while it is off, the value ends in **1C** (for example 45/80% 1C).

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

If LoVE ever restarts by itself, **GLO > SYNC** shows the full report until power-off: write it down.

## Known issues

- The **SOFT PAD** sound is almost silent under a fast arpeggio (slow attack): use a snappier pad for arpeggios.
- In MIDI, one voice may stay on after the note-offs: CC 123 (ALL NOTES OFF) or stopping (<kbd>PLAY</kbd>) ends it.
- The drums' SOURCE, FILTER, HIT, AMP and MIX pages are not in the web editor yet.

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
- **Factory samples**: CC0 (VCSL, VSCO-2 CE, Sonic Pi).
- **Fonts**: Inter and Barlow Condensed, SIL Open Font License 1.1.

LoVE is not made or endorsed by M-VAVE or Arturia. Installing third-party firmware is at your own risk.
