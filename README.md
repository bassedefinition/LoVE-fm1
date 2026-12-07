# LoVE

**Un firmware groovebox libre pour le M-VAVE FM-1, à quatre pistes.** Projet non commercial, version modifiée de
[SLOOP 3](https://github.com/isod89/sloop3-fm1) (GPL-3.0).

| Piste | Instrument | Couleur |
|---|---|---|
| 1 · **DUST** | sampler : SAMPLE (jeux de samples) ou SLICE (découpe façon MPC) | bleu #4C7BFF |
| 2 · **HALO** | nappes FM6, banques DX7 (PADS HISTO, LIBRES, HOMMAGES, KEYS) | violet #8A5CFF |
| 3 · **ACID** | basse 303 (filtre PUR / ANALOG / ANALOG+, ENV MOD, accent, slide) | fuchsia #D33CF2 |
| 4 · **PULSE** | batterie LXR-02 | pêche #FF9A8C |

Séquenceur pas à pas avec piano roll, punch-ins sur tout le mix, master avec DUCK, GLUE et COLOUR, éditeur web.

> **Bêta.** Testé sur un FM-1 réel. Garde une sauvegarde de ton unité avant d'installer.

## Installer

Avec [M-Flasher](https://github.com/jvitkauskas/m-flasher), FM-1 en **USB DOWNLOAD MODE** : « Install firmware
(.fwsc) » avec `LoVE.fwsc`. M-Flasher garde la zone de démarrage de l'unité (m-bootloader) et n'efface rien hors du
paquet. La page d'installation web (`build/fw/installer-fm1.html`) passe par le MIDI MODE de m-bootloader.

## Le manuel

[Français](docs/manual/fr.md) · [English](docs/manual/en.md). La carte des boutons, pages et potards :
[docs/manual/controls.py](docs/manual/controls.py).

## Construire

- Firmware : `EDITOR_E2E=0 INSTALLER_E2E=0 sh fw/build.sh <toolchain pi32v2-llvm>/bin` donne `build/fw/fw.area`,
  `build/fw/LoVE.fwsc` et la page d'installation.
- Tests : `make test` ; le jumeau PC : `make twin` (toutes les scènes) ou `make build/twin` puis
  `./build/twin <scène> <dossier> - 1` (captures d'écran .ppm).
- Éditeur web : `python3 tools/mkeditor.py web/editor.html`.

Voir [CLAUDE.md](CLAUDE.md) pour la carte du code.

## Statut

LoVE n'est ni fait, ni approuvé, ni soutenu par M-VAVE, ni par le projet SLOOP. Installer un firmware tiers se fait
à tes risques.

## Crédits et licences

- LoVE et SLOOP 3 : GPL-3.0 ([LICENSE](LICENSE)). SLOOP 3 est du projet SLOOP
  ([github.com/isod89/sloop3-fm1](https://github.com/isod89/sloop3-fm1)) ; les valeurs de ses sons d'usine viennent de
  SLOOP 2.8.5 ([github.com/isod89/sloop-fm1](https://github.com/isod89/sloop-fm1), GPL-3.0), dont les premières
  versions s'appuyaient sur Felucca de Leo Kuroshita (Hügelton Instruments).
- La batterie : le moteur du LXR-02 (GPL-3.0).
- [m-bootloader](https://github.com/jvitkauskas/m-bootloader), [M-Flasher](https://github.com/jvitkauskas/m-flasher)
  et la [chaîne pi32v2 LLVM](https://github.com/jvitkauskas/pi32v2-llvm) sont de Julius Vitkauskas (MIT). LoVE n'inclut
  rien de leur code : la page d'installation parle le protocole MIDI MODE de m-bootloader d'après sa spécification.
- Les samples d'usine : enregistrements CC0 de VCSL et VSCO-2 Community Edition (Versilian Studios / Sam Gossner) et
  du jeu de samples de Sonic Pi ([assets/CREDITS-SAMPLES.txt](assets/CREDITS-SAMPLES.txt)).
- Les polices de l'écran : [Barlow Condensed](https://github.com/jpt/barlow) Bold, SIL Open Font License 1.1
  ([assets/fonts/OFL-BarlowCondensed.txt](assets/fonts/OFL-BarlowCondensed.txt)), et sa flèche de
  [Inter](https://github.com/rsms/inter), SIL OFL 1.1 ([assets/fonts/OFL-Inter.txt](assets/fonts/OFL-Inter.txt)).
