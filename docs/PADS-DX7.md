# LoVE's DX7 pads and keys

128 DX7 voices (4 banks of 32: 3 of pads, 1 of keys) for the PAD track, in `data/pads-dx7/*.syx` and compiled into `app/love_pads.c` by `tools/mkpads.py` (16 KB of flash). `tests/pads_test.c` checks every value is in the DX7's ranges and that no voice appears twice.

`love_pads_trim[]` gives each pad a trim (1/2 dB, the track's TRIM) so that all are as loud as FM6's SOFT PAD, measured as `tests/level_tool.c` measures the factory sounds, with the note held 3 s since a pad can rise slowly. `make build/pad_levels && ./build/pad_levels` writes `data/pads-dx7/trims.txt`, then `python3 tools/mkpads.py`; `pad_levels check` (in `make test`) keeps them within 1.5 dB.

The 96 pads were played on msfa (Dexed's DX7 core): a C3-G3-C4-E4 chord held 4 s, then released. Voices that went silent, duplicated another, or were percussive rather than pads were replaced.

## Provenance and licences

- **HISTO (bank 1)**: Yamaha factory voices: DX7 ROM1A-4B (1983) and the VRC103-110 voice cartridges (VRC107/108: David Bristow and Gary Leuenberger, VRC110: Bo Tomlyn). They carry no explicit licence. They have been freely circulated for 40 years (Dave Benson's archive, yamahablackboxes.com, MiniDexed, learnfm). Yamaha may hold rights in them.
- **LIBRES (bank 2)**: from the SynprezFM compilation by Jean-Marc Desprez, shipped with Dexed (GPL-3.0) in `assets/builtin_pgm.zip`. Dexed credits the programs to Dave Benson, Frank Carvalho, Tim Conrardy, Jack Deckard, Chris Dodunski, Tim Garrett, Hitaye, Stephan Ibsen, Christian Jezreel, Narfman and Godric Wilkie. Slot 1 (Slow3D Pad) comes from Dexed_01.
- **KEYS (bank 4)**: pianos, electric pianos, clavinets and harpsichord, organs, mallets, all from the SynprezFM compilation shipped with Dexed (GPL-3.0), as bank 2. On the FM-1: SOUNDS, category KEYS DX7; over MIDI, bank 12.
- **HALO (bank 5)**, HALO's factory bank: 32 voices none of the others has (basses, brass, leads, bells, plucks, winds), from the SynprezFM compilation shipped with Dexed (GPL-3.0), as bank 2; made by tools/mkhalobank.py (each as loud as FM6's SOFT PAD), the same bank the editor's FM6 tab offers. On the FM-1: HALO's SOUNDS, category FACTORY, after the 8 FM6 sounds; over MIDI, bank 13.
- **HOMMAGES (bank 3)**: community tributes ("ENO GLIDE", "VANGELIS", "BLADERUNNR"...) taken from `compact.bin` in github.com/bwhitman/learnfm (31,380 unique voices collected from dxsysex.com). Their authors are unknown. They are **not** the artists' own patches. Slots 25-32 come from SynprezFM.

LoVE is free and non-commercial. These voices are included as-is, unmodified and with their original names, for that use. Anyone redistributing LoVE commercially should drop banks 1 and 3.

## The voices

### LoVE-PADS-1-HISTORIQUES

| # | Voice | Source |
|---|---|---|
| 1 | SYN-ORCH | ROM2B 14 |
| 2 | STRINGS 1 | ROM1A 4 |
| 3 | ORCH-CHIME | ROM1A 25 |
| 4 | VOICE   1 | ROM1A 30 |
| 5 | VOICES | ROM4A 25 |
| 6 | SHIMMER | ROM2B 23 |
| 7 | EVOLUTION | ROM2B 24 |
| 8 | Hall Orch | VRC107A 29 |
| 9 | CHIME-STRG | ROM2B 21 |
| 10 | SYN-VOX | ROM2B 13 |
| 11 | STRINGS 3 | ROM1A 6 |
| 12 | STRINGS 2 | ROM1A 5 |
| 13 | ORCHESTRA | ROM1A 7 |
| 14 | VOICE   2 | ROM2A 20 |
| 15 | M.CHORUS 1 | VRC103B 1 |
| 16 | STRG ENS 1 | ROM3A 3 |
| 17 | VOICES BC | ROM3A 24 |
| 18 | STRG-CHIME | ROM4B 8 |
| 19 | Digi Pad  | VRC110B 4 |
| 20 | SoftEgStr | VRC110B 1 |
| 21 | SOFT CHOIR | VRC109B 23 |
| 22 | WHISP-CHOR | VRC109B 24 |
| 23 | SOFT STRGS | VRC109B 18 |
| 24 | CHORUS   1 | VRC103B 8 |
| 25 | SYN.STR. 1 | VRC106A 1 |
| 26 | SYN. VOX 1 | VRC106B 5 |
| 27 | ReverbStrg | VRC108A 29 |
| 28 | F.CHORUS 1 | VRC103B 5 |
| 29 | STRG ENS 2 | ROM4A 14 |
| 30 | HIGH STRGS | ROM4A 17 |
| 31 | ANALOG-STG | VRC109B 20 |
| 32 | ANGEL FALL | VRC109B 32 |

### LoVE-PADS-2-LIBRES

| # | Voice | Source |
|---|---|---|
| 1 | Slow3D Pad | Dexed_01 31 |
| 2 | OB8 PAD | SynprezFM_02 5 |
| 3 | Warm Stg A | SynprezFM_13 23 |
| 4 | IN THE AIR | SynprezFM_21 28 |
| 5 | Etherial a | SynprezFM_05 29 |
| 6 | ANALOG PAD | SynprezFM_17 28 |
| 7 | DYNASTRING | SynprezFM_06 8 |
| 8 | ArielWASH1 | SynprezFM_15 15 |
| 9 | Voices 2 | SynprezFM_06 2 |
| 10 | <I> Choir | SynprezFM_27 25 |
| 11 | LOW -SPACE | SynprezFM_11 12 |
| 12 | DeepSpace | SynprezFM_28 24 |
| 13 | NIGHTVOICE | SynprezFM_21 2 |
| 14 | Dna-Pad/4 | SynprezFM_13 18 |
| 15 | 'Airy' | SynprezFM_23 11 |
| 16 | CURVED AIR | SynprezFM_09 12 |
| 17 | SpaceMusic | SynprezFM_03 20 |
| 18 | AnlgStrng8 | SynprezFM_12 18 |
| 19 | 106STRINGS | SynprezFM_21 31 |
| 20 | PolyString | SynprezFM_14 15 |
| 21 | AmbiSYNTH1 | SynprezFM_22 26 |
| 22 | NARFStrgs | SynprezFM_07 9 |
| 23 | StringFlex | SynprezFM_02 21 |
| 24 | ARM  PAD 1 | SynprezFM_27 23 |
| 25 | HeavenHarp | SynprezFM_11 32 |
| 26 | RHODES PAD | SynprezFM_23 18 |
| 27 | FAIRLIGHT | SynprezFM_22 2 |
| 28 | Spacebird3 | SynprezFM_24 26 |
| 29 | Saws Pad1b | SynprezFM_12 6 |
| 30 | HEAVEN | SynprezFM_12 15 |
| 31 | Wet.String | SynprezFM_20 2 |
| 32 | L.A.Pad 4B | SynprezFM_06 9 |

### LoVE-PADS-3-HOMMAGES

| # | Voice | Source |
|---|---|---|
| 1 | ENO GLIDE | learnfm compact.bin #5534 |
| 2 | Violen eno | learnfm compact.bin #1859 |
| 3 | ENO TAMBOR | learnfm compact.bin #26750 |
| 4 | APOLLO | learnfm compact.bin #27506 |
| 5 | ENO-BUDD | learnfm compact.bin #6403 |
| 6 | GLIDEPAD | learnfm compact.bin #10038 |
| 7 | GLIDE STR. | learnfm compact.bin #20816 |
| 8 | VANGELIS | learnfm compact.bin #2303 |
| 9 | VANGELIS 1 | learnfm compact.bin #21662 |
| 10 | VANGELIS 2 | learnfm compact.bin #24374 |
| 11 | VANGELIS 3 | learnfm compact.bin #26311 |
| 12 | *Vangelis | learnfm compact.bin #20483 |
| 13 | VANGELIEN | learnfm compact.bin #13178 |
| 14 | <Vangelis> | SynprezFM_08 2 |
| 15 | BLADERUNNR | learnfm compact.bin #373 |
| 16 | OXYGENE RF | learnfm compact.bin #13921 |
| 17 | Oxygene | learnfm compact.bin #19435 |
| 18 | J M JARREe | learnfm compact.bin #25373 |
| 19 | TotoSwell | learnfm compact.bin #13394 |
| 20 | Tomita 1 | learnfm compact.bin #771 |
| 21 | Chariots A | learnfm compact.bin #24180 |
| 22 | TEARSdb2 | learnfm compact.bin #24159 |
| 23 | MIAMI RISE | learnfm compact.bin #28644 |
| 24 | Ryuichi | learnfm compact.bin #22024 |
| 25 | Fairyland | SynprezFM_04 6 |
| 26 | ANGELS | SynprezFM_07 12 |
| 27 | BellDreams | SynprezFM_14 8 |
| 28 | MushString | SynprezFM_03 21 |
| 29 | SpaceBeach | SynprezFM_11 10 |
| 30 | EtherharpA | SynprezFM_24 18 |
| 31 | NICE STRGS | SynprezFM_31 30 |
| 32 |  STR PAD2 | SynprezFM_17 7 |

### LoVE-PADS-4-KEYS

Pianos 1-8, electric pianos 9-20, clavs and harpsichord 21-24, organs 25-29, mallets 30-32. Each is level-matched to SOFT PAD by its trim, as the pads are.

| # | Voice | Source |
|---|---|---|
| 1 | PIANO   3 | SynprezFM_01 1 |
| 2 | PIANO    2 | SynprezFM_08 18 |
| 3 | GRANDPIANO | SynprezFM_30 30 |
| 4 | E.GRAND 12 | SynprezFM_16 1 |
| 5 | ELEC GRAND | SynprezFM_31 20 |
| 6 | Tack Piano | SynprezFM_06 7 |
| 7 | PIANO | SynprezFM_28 29 |
| 8 | A.PNO 17.3 | SynprezFM_17 10 |
| 9 | rhodos | SynprezFM_01 13 |
| 10 | FmRhodes18 | SynprezFM_02 16 |
| 11 | E.-PIANO | SynprezFM_02 24 |
| 12 |  -RHODES- | SynprezFM_04 23 |
| 13 | DL RHODES4 | SynprezFM_08 1 |
| 14 | DX CP70B 1 | SynprezFM_12 28 |
| 15 | EPIANO 9 | SynprezFM_13 15 |
| 16 | E.Piano 44 | SynprezFM_15 4 |
| 17 | WURLITZER | SynprezFM_28 30 |
| 18 | PIANET | SynprezFM_05 31 |
| 19 | DIGI-TINES | SynprezFM_18 26 |
| 20 | TineChimes | SynprezFM_24 15 |
| 21 | Clavinet50 | SynprezFM_12 8 |
| 22 | Clavinet | SynprezFM_21 23 |
| 23 | STEVI CLAV | SynprezFM_23 7 |
| 24 | HARPSICH 1 | SynprezFM_01 2 |
| 25 | *Hammond 3 | SynprezFM_01 20 |
| 26 | HAMMOND2 | SynprezFM_02 26 |
| 27 | ROCK ORGAN | SynprezFM_20 26 |
| 28 | 60-S ORGAN | SynprezFM_21 6 |
| 29 | PIPE ORGAN | SynprezFM_27 24 |
| 30 | VIBRAPHON2 | SynprezFM_13 1 |
| 31 | MARIMBA 2 | SynprezFM_30 23 |
| 32 | Celesta | SynprezFM_18 9 |
