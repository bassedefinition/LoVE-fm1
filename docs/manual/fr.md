# Bienvenue dans LoVE {: .ch-love }

**LoVE** est un firmware libre pour la **M-VAVE FM-1**. Il la transforme en groovebox à **quatre pistes**, une par instrument. Tout se joue sur les touches de la FM-1, sans ordinateur.

<div class="tracks4" markdown="1">
<div class="t sample" markdown="1">
<span class="n">1</span>
**DUST**
Le sampler : vos sons, vos breaks et vos kits.
</div>
<div class="t pad" markdown="1">
<span class="n">2</span>
**HALO**
Un synthé FM à six opérateurs, avec 96 nappes DX7.
</div>
<div class="t bass" markdown="1">
<span class="n">3</span>
**ACID**
Une basse 303 : filtre, accent et slide.
</div>
<div class="t drums" markdown="1">
<span class="n">4</span>
**PULSE**
Une batterie de synthèse de 16 sons.
</div>
</div>

## Lire ce manuel

- Chaque piste a sa couleur, à l'écran comme dans ce manuel : bleu pour DUST, violet pour HALO, magenta pour ACID, ambre pour PULSE. Le rose concerne tout le morceau.
- Les boutons de la FM-1 sont écrits ainsi : <kbd>PLAY</kbd>, <kbd>EDIT</kbd>. **Taper** un bouton, c'est appuyer puis relâcher. Le **tenir**, c'est le garder enfoncé pendant que vous faites autre chose.
- Les noms en capitales (CUT, KIT, SOUNDS…) sont ceux que l'écran affiche.
- Le bandeau **Y ALLER** indique comment ouvrir la page dont il est question.

<div class="warn" markdown="1">
**LoVE est en bêta.** Faites une sauvegarde complète de votre FM-1 avant de l'installer (chapitre *Installer LoVE*).
</div>

# Le matériel et les branchements {: .ch-love }

## Ce qu'il faut

- une **FM-1** ;
- un câble **USB de données** (un câble de charge seule ne suffit pas) ;
- un ordinateur avec **Chrome, Edge ou Opera** pour l'éditeur web. Safari, l'iPhone et l'iPad ne conviennent pas : ils ne gèrent pas le MIDI web ;
- pour jouer avec un contrôleur MIDI (facultatif) : un câble entre sa sortie MIDI et un mini-jack **MIDI TRS type A**. Beaucoup de claviers demandent un câble DIN 5 broches vers mini-jack.

## Les branchements

<div class="diagram">
<svg viewBox="0 0 640 180" role="img" aria-label="Branchements : contrôleur vers FM-1 en MIDI TRS, FM-1 vers ordinateur en USB">
<rect x="10" y="40" width="170" height="100" rx="8" fill="#34343C"/><text x="95" y="85" text-anchor="middle" class="d-t">Contrôleur</text><text x="95" y="108" text-anchor="middle" class="d-s">clavier, pads, potards</text>
<rect x="250" y="40" width="150" height="100" rx="8" fill="#0A0A0C"/><text x="325" y="85" text-anchor="middle" class="d-t">FM-1</text><text x="325" y="108" text-anchor="middle" class="d-s">LoVE</text>
<rect x="470" y="40" width="160" height="100" rx="8" fill="#34343C"/><text x="550" y="85" text-anchor="middle" class="d-t">Ordinateur</text><text x="550" y="108" text-anchor="middle" class="d-s">éditeur web, installation</text>
<line x1="180" y1="90" x2="250" y2="90" stroke="#FF4FB0" stroke-width="4" stroke-dasharray="8 5"/><text x="215" y="78" text-anchor="middle" class="d-l">MIDI</text>
<line x1="400" y1="90" x2="470" y2="90" stroke="#7A7A86" stroke-width="4" stroke-dasharray="8 5"/><text x="435" y="78" text-anchor="middle" class="d-l">USB</text>
<text x="325" y="160" text-anchor="middle" class="d-s2">la FM-1 se joue seule : le reste est facultatif</text>
</svg>
</div>

- **Contrôleur MIDI → FM-1** : reliez sa sortie MIDI à l'entrée MIDI TRS de la FM-1. Pas besoin d'ordinateur.
- **FM-1 → ordinateur** : en USB, pour installer LoVE, ouvrir l'éditeur web, enregistrer le son (la FM-1 est aussi une carte son) ou recevoir du MIDI. Son port MIDI s'appelle **FM-1 LoVE**. Ce câble recharge aussi la batterie.

**La batterie** : l'écran affiche trois barres. Pendant la charge, la barre en cours de remplissage clignote.

## Les canaux MIDI

**Chaque piste a son canal MIDI.**

| Canal | Piste | Remarque |
|---|---|---|
| 1 | DUST | sur l'entrée TRS, ce canal joue la piste choisie tant qu'aucune note n'arrive sur les canaux 2 à 4 |
| 2 | HALO | |
| 3 | ACID | |
| 4, 10 | PULSE | les notes jouent les 16 sons |
| 11 à 14 | DUST, HALO, ACID, PULSE | pour les programmes d'un contrôleur (chapitre *Jouer avec un contrôleur*) |
| 15 | les pads d'un contrôleur | clips, scènes, punch-ins, accords |
| 5 à 9, 16 | la piste choisie sur la FM-1 | avec MIDI IN sur TRACKS |

# Installer LoVE {: .ch-love }

LoVE s'installe en USB, de deux façons au choix :

- avec **M-Flasher**, un logiciel gratuit pour Windows, macOS et Linux ;
- depuis une **page web**, si **m-bootloader** est installé sur la FM-1.

m-bootloader vérifie le firmware à chaque démarrage. Si une installation est interrompue, il ouvre un menu de secours au lieu de laisser la FM-1 bloquée. Il est donc utile même si vous installez avec M-Flasher.

## Avec M-Flasher

1. Mettez la FM-1 en mode téléchargement USB et ouvrez M-Flasher.
2. **Sauvegardez toute la mémoire** et gardez ce fichier.
3. Écrivez le fichier `.fwsc` de LoVE. La zone de démarrage de la FM-1 n'est pas touchée.

## Installer m-bootloader

1. Allumez la FM-1 en tenant <kbd>PLAY</kbd>. Si le menu **BOOT APP · DOWNLOAD MODE · MIDI MODE** s'affiche, m-bootloader est déjà installé.
2. Sinon, mettez la FM-1 en mode téléchargement USB, **sauvegardez toute la mémoire** avec M-Flasher, puis écrivez `fm1-uboot.boot` (la dernière version de m-bootloader). Seule la zone de démarrage est modifiée.

## Depuis la page web

1. Ouvrez la page d'installation de LoVE (`installer-fm1.html`) dans Chrome, Edge ou Opera.
2. Allumez la FM-1 en tenant <kbd>PLAY</kbd>, choisissez **MIDI MODE**, branchez l'USB et cliquez sur **Connect**.
3. **Sauvegarde** : la page copie toute la mémoire (1 Mo) dans vos téléchargements.
4. **Installation** : comptez environ une minute. Le fichier est vérifié avant que quoi que ce soit soit effacé. La FM-1 redémarre ensuite sur LoVE. Commencez avec le volume bas.

<div class="tip" markdown="1">
**Revenir en arrière** : restaurez avec M-Flasher la sauvegarde faite avant l'installation. La FM-1 redevient exactement comme avant.
</div>

# Prise en main {: .ch-love }

## Taper ou tenir

Chaque bouton de la FM-1 a deux fonctions :

- **tapé**, il ouvre ses **pages** de réglages. Tapez-le encore pour passer à la page suivante, ou tournez <kbd>SELECT</kbd> pour avancer et reculer. Les potards <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd> règlent les quatre valeurs affichées ;
- **tenu**, il ouvre sa **couche** : tant que vous le tenez, les 16 touches blanches et les potards ont une autre fonction, indiquée à l'écran. Pour garder les mains libres, tapez <kbd>HOME</kbd> pendant que vous tenez le bouton : la couche reste ouverte (**LOCK**).

## Se déplacer

| Bouton | Rôle |
|---|---|
| <kbd>ALGORITHM</kbd> tourné | choisit la **piste** : 1 DUST, 2 HALO, 3 ACID, 4 PULSE |
| <kbd>PRESETS</kbd> tourné | change le **son** de la piste et ouvre la liste **SOUNDS** |
| <kbd>SELECT</kbd> tourné | passe d'une page à l'autre du bouton ouvert |
| <kbd>HOME</kbd> tapé | revient à l'écran **TRACKS**, avec les quatre pistes |
| <kbd>HOME</kbd> tenu 0,7 s | ouvre le **menu** |
| <kbd>SAVE</kbd> tapé | ouvre l'écran **CLIPS**, pour lancer les clips |

Sur l'écran TRACKS, les potards règlent la piste choisie : LEVEL, PAN, LO CUT, HI CUT. <kbd>SELECT</kbd> règle le tempo.

Toutes les pages de chaque bouton sont au chapitre *La carte des commandes*.

## Votre premier groove en six étapes

1. Tapez <kbd>HOME</kbd> pour voir les pistes, puis tournez <kbd>ALGORITHM</kbd> jusqu'à **PULSE** (piste 4).
2. Tapez <kbd>SEQ</kbd> : la grille de la batterie s'ouvre (**GRID**). Les **touches noires** choisissent le son (KICK, SNARE…), les **touches blanches** sont les 16 pas. Posez un kick sur les pas 1, 5, 9 et 13.
3. Appuyez sur <kbd>PLAY</kbd>. Ajoutez une caisse claire sur 5 et 13, puis des charleys sur les pas pairs.
4. Tournez <kbd>ALGORITHM</kbd> jusqu'à **ACID**. Tapez <kbd>REC</kbd> et jouez une ligne de basse : elle s'enregistre dans la boucle. Tapez <kbd>REC</kbd> pour arrêter l'enregistrement.
5. Tapez <kbd>EDIT</kbd> : la page **303** s'ouvre. Tournez <kbd>KNOB 1</kbd> (CUT) et <kbd>KNOB 3</kbd> (ENV) pour ouvrir le filtre.
6. Tournez <kbd>ALGORITHM</kbd> jusqu'à **HALO**, puis <kbd>PRESETS</kbd> pour choisir une nappe dans **PADS HISTO**. Jouez un accord.

Le projet se sauvegarde tout seul quand la lecture est arrêtée et que vous ne touchez à rien pendant 2,5 s.

# Lire l'écran {: .ch-love }

## Les couleurs

<div class="swatches" markdown="1">
<div class="sw sample"><b>DUST</b><i>Bleu</i></div>
<div class="sw pad"><b>HALO</b><i>Violet</i></div>
<div class="sw bass"><b>ACID</b><i>Magenta</i></div>
<div class="sw drums"><b>PULSE</b><i>Ambre</i></div>
<div class="sw love"><b>LoVE</b><i>Rose : tout le morceau</i></div>
<div class="sw rec"><b>REC</b><i>Rouge : enregistrement</i></div>
</div>

La couleur de l'écran est celle de la piste que vous réglez. Plus elle est vive, plus l'élément est actif : une case vide est sombre, une case remplie est plus claire, ce qui joue est en pleine couleur.

## Une page de réglages

- **En haut** : le nom de la piste et de son son.
- **Dessous** : les quatre valeurs, dans l'ordre des potards. Celle que vous tournez passe en blanc.
- **Au milieu** : le dessin du réglage (courbe de filtre, enveloppe, LFO, forme d'onde), ou quatre faders.
- **En bas** : les onglets, un par page du bouton. La page ouverte est soulignée. S'il y a trop d'onglets pour l'écran, un petit repère sur le bord indique qu'il y en a d'autres.

Quand vous tournez les potards d'un contrôleur MIDI, l'écran affiche un instant les réglages que vous changez.

## Les messages

- **Un changement** (mode, valeur, nom d'un son) s'affiche en haut de la page pendant 1,5 s.
- **Une confirmation** (AGAIN TO ERASE, par exemple) ou une sauvegarde s'affiche dans un bandeau sombre, souligné de la couleur de la piste. **AGAIN** veut dire : refaites le même geste pour confirmer.
- **Une erreur** s'affiche dans un bandeau souligné de rouge.

## La liste des sons

<p class="path"><span class="pl">Y ALLER</span><kbd>PRESETS</kbd> tourné : <b>SOUNDS</b></p>

Tournez <kbd>PRESETS</kbd> pour parcourir les sons de la piste. Le son choisi est chargé tout de suite : jouez sur les touches pour l'essayer. Les potards restent disponibles :

| Potard | Effet |
|---|---|
| KNOB 1 **CAT** | change de catégorie |
| KNOB 2 **PAGE** | saute une page de la liste |
| KNOB 3 **MOVE** | déplace le son dans vos favoris |
| KNOB 4 **FAV** | ajoute le son aux favoris ou l'enlève. Un favori porte un point rose |

- **HALO et ACID** : les sons d'usine sont dans **FACTORY**, classés par type. HALO a en plus ses banques DX7.
- **DUST** : vos cases, classées en **KITS**, **SLICES** et **SAMPLES**. En choisir une met DUST dans le bon mode.
- **PULSE** : les 10 kits de batterie.

# La carte des commandes {: .ch-love }

Ce chapitre indique quel bouton ouvre quelle page.

## Trouver son chemin

1. **Choisissez d'abord la piste** avec <kbd>ALGORITHM</kbd>. <kbd>EDIT</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd>, <kbd>FX</kbd>, <kbd>SEL</kbd>, <kbd>ARP</kbd> et <kbd>SEQ</kbd> règlent la piste choisie. <kbd>GLO</kbd> règle tout le morceau.
2. **Tapez le bouton.** Il rouvre la page où vous l'aviez laissé. Tapez-le encore pour la page suivante. Après la dernière, il revient à la première.
3. **Tournez <kbd>SELECT</kbd>** pour avancer ou reculer d'une page. Les onglets du bas montrent où vous êtes.
4. **Perdu ?** Tapez <kbd>HOME</kbd> pour revenir à l'écran TRACKS.
5. **Une erreur ?** <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> annule vos dernières modifications de notes.

Dans ce manuel, **GLUE 5/9** veut dire : la page GLUE, cinquième onglet sur neuf. Certaines pages n'existent que sur certaines pistes. Si vous changez de piste, taper le bouton ouvre la même page sur la nouvelle piste.

<div class="tip" markdown="1">
**Sur PULSE**, les boutons ouvrent des pages propres à la batterie : <kbd>SEQ</kbd> les notes, <kbd>EDIT</kbd> le son choisi, <kbd>LFO</kbd> son filtre, <kbd>ENV</kbd> son enveloppe, <kbd>SEL</kbd> le kit, <kbd>ARP</kbd> les répétitions (ROLL). Un potard sans effet sur le son choisi affiche <b style="white-space:nowrap">--</b>.
</div>

## Je veux…

Les crans de <kbd>SELECT</kbd> sont comptés depuis la première page du bouton. La colonne de droite donne la page à atteindre.

| Je veux… | Gestes | Page |
|---|---|---|
| Changer de piste | <kbd>ALGORITHM</kbd> tourné | |
| Changer de son | <kbd>PRESETS</kbd> tourné | **SOUNDS** |
| Ouvrir le filtre d'ACID | ACID, <kbd>EDIT</kbd> : KNOB 1 CUT, 2 RES, 3 ENV | **303 1/5** |
| Changer le caractère du filtre d'ACID | ACID, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> deux crans : KNOB 1 | **FILTER 3/5** |
| Choisir une nappe de HALO par son numéro | HALO, <kbd>EDIT</kbd> : KNOB 1 SOUND | **PAD 1/3** |
| Couper un break en tranches | DUST, <kbd>EDIT</kbd> : KNOB 1 MODE sur SLICE, KNOB 4 SLICES | **SLICE 1/4** |
| Régler l'enveloppe du son | <kbd>ENV</kbd> : KNOB 1 à 4 | **ENV** (HALO : **ADSR**) |
| Moduler avec le LFO | <kbd>LFO</kbd> : la vitesse et l'onde ; <kbd>SELECT</kbd> deux crans : ce qu'il module | **LFO 1/3**, **LFO DEST 3/3** |
| Mettre de la reverb sur la piste | <kbd>FX</kbd>, <kbd>SELECT</kbd> un cran : KNOB 4 REV | **FX 2/9** |
| Saturer la piste | <kbd>FX</kbd>, <kbd>SELECT</kbd> deux crans : KNOB 1 TYPE, 2 DST | **DIST 3/9** |
| Régler le chorus | <kbd>FX</kbd>, <kbd>SELECT</kbd> trois crans | **CHORUS 4/9** |
| Ajouter un effet d'insert | <kbd>FX</kbd>, <kbd>SELECT</kbd> sept crans : KNOB 1 TYPE | **INSERT 8/9** |
| Hacher la piste en rythme | <kbd>FX</kbd>, <kbd>SELECT</kbd> six crans | **TRANCE GATE 7/9** |
| Lancer un effet sur tout le mix | <kbd>FX</kbd> tapé, puis tenir une touche | **PUNCH 1/9** |
| Régler le tempo | <kbd>HOME</kbd>, puis <kbd>SELECT</kbd> tourné | **TRACKS** |
| Couper ou isoler une piste | <kbd>GLO</kbd> tenu : touches noires 1 à 4 mute, 5 à 8 solo | **MUTE** |
| Mixer les quatre pistes | <kbd>GLO</kbd> : un potard par piste ; <kbd>SELECT</kbd> choisit LEVEL, PAN, FILTER, CHO, DLY ou REV | **MIX 1/9** |
| Faire pomper le mix sous le kick | <kbd>GLO</kbd> jusqu'à MASTER : KNOB 2 DUCK ; piste par piste : <kbd>GLO</kbd> jusqu'à DUCK | **MASTER 4/9**, **DUCK 7/9** |
| Compresser le mix | <kbd>GLO</kbd> jusqu'à GLUE : KNOB 1 | **GLUE 5/9** |
| Changer la couleur du mix | <kbd>GLO</kbd> jusqu'à COLOUR : TILT, LOW, DRIVE | **COLOUR 6/9** |
| Choisir la tonalité et la gamme | <kbd>SEL</kbd> : KNOB 1 ROOT, 2 SCALE | **SEL** |
| Jouer un accord par touche | <kbd>SEL</kbd> tenu + une touche blanche | **KEY** |
| Jouer des suites d'accords toutes prêtes | HALO, <kbd>SEL</kbd> tenu + <kbd>OCT+</kbd> : KNOB 1 GROUP, 2 BANK | **OMNI 3/5** |
| Jouer la basse à gauche et la mélodie à droite | HALO, <kbd>SEL</kbd> tenu + <kbd>OCT−</kbd> | **SPLIT 3/4** |
| Lancer un arpège | <kbd>ARP</kbd> : KNOB 1 MODE, 2 RATE | **ARP 1/2** |
| Arpéger les touches blanches d'OMNI | HALO, OMNI allumé, <kbd>ARP</kbd> : KNOB 1 MODE | **HARP 1/5** |
| Écrire des notes | <kbd>SEQ</kbd> | **NOTES 1/2** |
| Changer la longueur du pattern | <kbd>SEQ</kbd>, <kbd>SELECT</kbd> un cran : KNOB 1 LEN | **PATTERN 2/2** |
| Programmer la batterie | PULSE, <kbd>SEQ</kbd> : noires le son, blanches les pas | **GRID 1/3** |
| Couper un son de batterie | <kbd>GLO</kbd> tenu + sa touche blanche | **MUTE** |
| Modifier un son de batterie | PULSE, <kbd>EDIT</kbd> : SOUND, SOURCE, HIT, MIX ; <kbd>LFO</kbd> : FILTER ; <kbd>ENV</kbd> : AMP | **SOUND 1/4** |
| Lancer un clip ou une scène | <kbd>SAVE</kbd>, puis une touche blanche (clip) ou une des 4 premières noires (scène) | **CLIPS** |
| Copier un clip | <kbd>SAVE</kbd>, tenir la touche du clip et taper celle de la destination | **CLIPS** |
| Enregistrer le mouvement d'un potard | <kbd>REC</kbd> + <kbd>PLAY</kbd>, puis tourner le potard | **MOTION REC** |
| Caler l'enregistrement sur une grille | <kbd>REC</kbd> à l'arrêt : KNOB 4 QUANT | **REC READY** |
| Sauvegarder le projet | <kbd>SAVE</kbd> tenu 1 s | |
| Régler l'entrée MIDI | <kbd>HOME</kbd> tenu, <kbd>SELECT</kbd> jusqu'à MIDI : KNOB 1 IN | **MIDI** (menu) |
| Mieux entendre sur le haut-parleur | <kbd>HOME</kbd> tenu, <kbd>SELECT</kbd> jusqu'à AUDIO : KNOB 1 sur ON | **AUDIO** (menu) |
| Annuler | <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> | |

## Les boutons de la FM-1 {: .newpage }

@@MAP@@

**Les touches** : la FM-1 en a 27, de F3 à G5, dont 16 blanches. Sur DUST, HALO et ACID, elles jouent des notes. Sur PULSE, chaque touche blanche joue un des 16 sons.

**Annuler et refaire** : <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> annule, <kbd>OCT+</kbd> refait. Vous pouvez remonter de quatre étapes. Effacer, copier ou décaler une scène entière compte pour quatre étapes et s'annule en une fois. L'écran indique ce qui est revenu : **UNDONE: HALO 3**, **UNDONE: SCENE 3**.

# Piste 1 · DUST, le sampler {: .ch-sample }

DUST joue **vos sons**. Il n'a pas de sons d'usine : envoyez-lui les vôtres depuis l'éditeur web. Sur la page d'<kbd>EDIT</kbd>, KNOB 1 **MODE** choisit la façon de les jouer :

| MODE | Ce que jouent les touches |
|---|---|
| **SAMPLE** | un seul son sur tout le clavier, chaque touche à sa hauteur |
| **SLICE** | un son ou une boucle découpé, une tranche par touche blanche |
| **KIT** | un son différent par touche blanche, comme un Drum Rack |

Quand vous changez de MODE, DUST prend votre premier son qui convient et affiche son nom (par exemple **KIT · nom**). S'il n'y en a pas, l'écran affiche **NONE** et la piste est muette.

## Le mode SAMPLE

@@PATH EDIT|SAMPLE@@

| Réglage | Ce qu'il fait |
|---|---|
| SAMPLE | choisit le son parmi vos cases U1 à U24 |
| TUNE | la hauteur, en demi-tons |
| LOOP | OFF : le son est lu une fois. ON : il tourne en boucle tant que la note est tenue |
| CUT (page TONE) | un filtre passe-bas |
| BITS (page TONE) | la résolution, de 16 bits (propre) à 4 bits (très dégradé) |
| DRIVE (page TONE) | la saturation |

## Le mode SLICE

@@PATH EDIT|SLICE@@

- Les **16 touches blanches** jouent les tranches 1 à 16. <kbd>OCT+</kbd> donne les tranches 17 à 32. Les touches noires ne jouent rien.
- Pour **répéter une tranche** en rythme, tenez <kbd>ARP</kbd> et une touche.
- En MIDI, sur le canal 1, la note 60 est la tranche 1. Les pads d'un contrôleur branché en **TRS** (canal 10, notes 36 à 51) jouent les tranches quand la piste DUST est choisie, et la batterie le reste du temps. En **USB**, le canal 10 joue toujours la batterie.

| Réglage | Ce qu'il fait |
|---|---|
| SOURCE | choisit le son ou le break parmi vos cases U1 à U24 |
| PITCH | la hauteur. La lecture est plus rapide quand elle monte |
| SLICES | **4, 8, 16, 32** tranches égales, ou **AUTO** : une tranche par attaque. Un break découpé dans l'éditeur garde ses propres coupes |
| TRIG (page PLAY) | **ONE** : la tranche jusqu'au bout. **GATE** : tant que la touche est tenue. **LOOP** : en boucle tant que la touche est tenue |
| BACK (page PLAY) | lit la tranche à l'envers |
| DECAY (page PLAY) | raccourcit la tranche par un fondu (127 : pas de fondu) |
| TONE (page PLAY) | un filtre doux |
| START (page VOICE 2) | choisit la tranche jouée par la première touche |

<div class="tip" markdown="1">
Pour rejouer un break d'une mesure : envoyez-le depuis l'éditeur avec son tempo, mettez SLICES sur 16 et jouez les 16 tranches dans l'ordre.
</div>

## Le mode KIT

@@PATH EDIT|KIT@@

L'écran montre les 16 cases du kit avec leur nom. VOLUME, PITCH, PLAY et DECAY règlent **la dernière case jouée** : tapez sa touche, puis tournez.

| Réglage | Ce qu'il fait |
|---|---|
| SOURCE | choisit le kit parmi vos cases U1 à U24 |
| VOLUME | le volume de la case |
| PITCH | sa hauteur, de −24 à +24 demi-tons |
| PLAY (page PLAY) | **ONE** : le son entier. **GATE** : tant que la touche est tenue. **LOOP** : en boucle tant que la touche est tenue. **TOGGLE** : un appui lance la boucle, le suivant l'arrête |
| DECAY (page PLAY) | raccourcit le son (OFF : le son entier) |
| BACK, TONE (page PLAY) | lecture à l'envers et filtre, pour tout le kit |

## La mémoire des samples

La FM-1 garde **24 cases** (U1 à U24), qui se partagent **420 Ko**. Une case contient un instrument, un break ou un kit entier. Une seule case peut occuper jusqu'à 288 Ko, soit environ 26 s à 22 kHz ou 36 s à 16 kHz. L'éditeur web affiche la place qui reste.

## Envoyer vos sons depuis l'éditeur web

L'onglet **Échantillons** a trois volets, **SAMPLE**, **KIT** et **SLICE**, comme les trois modes de DUST. Chacun montre les cases de ce type :

- **+ NOUVEAU** crée une case ;
- **MODIFIER** relit la case depuis la FM-1 pour la retoucher ;
- **JOUER SUR DUST** la charge sur la piste, dans le bon mode ;
- **RENOMMER** change son nom, sans toucher au son ;
- **SUPPRIMER** l'efface de la FM-1 et libère sa place.

Pour créer un **instrument** :

1. Choisissez un fichier audio, ou **● ENREGISTRER** pour utiliser l'entrée audio de l'ordinateur.
2. Réglez START et END, et la boucle si besoin. ▶ fait entendre le résultat.
3. Indiquez la **note de base**, ou cliquez sur **DÉTECTER**.
4. **Envoyer à la FM-1**.

Pour découper un **break** :

1. Placez START et END autour des mesures à garder.
2. Découpez : **AUTO** (une tranche par attaque), **GRILLE** (tranches égales) ou à la main, avec un double-clic pour ajouter ou enlever une coupe. **CALER 1/16** aligne les coupes sur les doubles-croches. Un break a 16 tranches au plus.
3. Indiquez combien de mesures il dure : l'éditeur calcule le tempo.
4. **Envoyer à la FM-1**. Si les options restent cochées, DUST passe en SLICE, son pattern en cours rejoue le break et le projet prend son tempo.

Pour un **kit**, remplissez les cases une par une dans le volet KIT, ou déposez tous vos fichiers à la fois dans l'onglet **Créer un kit** (chapitre *L'éditeur web*).

# Piste 2 · HALO, la FM {: .ch-pad }

HALO est un synthé **FM à six opérateurs**, compatible avec les sons du DX7. Il joue jusqu'à **12 notes** à la fois. Au-delà, les notes les moins audibles s'éteignent en fondu pour laisser la place aux nouvelles.

## Choisir un son DX7

<p class="path"><span class="pl">Y ALLER</span><kbd>PRESETS</kbd> tourné : <b>SOUNDS</b> <i>KNOB 1 : la catégorie</i></p>

La FM-1 contient 128 sons DX7, en quatre banques de 32. Leur liste est à l'annexe A.

| Catégorie | Contenu |
|---|---|
| **PADS HISTO** | des sons d'usine Yamaha : cordes, chœurs, orchestres |
| **PADS LIBRES** | des nappes de la compilation SynprezFM |
| **PADS HOMMAGES** | des nappes de la communauté, inspirées d'Eno, de Vangelis, de Jarre… |
| **KEYS DX7** | des claviers : pianos (1 à 8), pianos électriques (9 à 20), clavinets et clavecin (21 à 24), orgues (25 à 29), percussions à lames (30 à 32) |

Vous pouvez aussi choisir un son par son numéro avec **SOUND** (page PAD, KNOB 1). En MIDI, envoyez sur le canal 2 un **Bank Select** 9, 10 ou 11 (12 pour KEYS), puis un Program Change de 0 à 31.

## Régler le son

@@PATH EDIT|PAD@@

| Réglage | Ce qu'il fait |
|---|---|
| SOUND | le numéro du son : F1 à F8 (usine), B1 à B27 (votre banque), P1 à P96 (les nappes), P97 à P128 (KEYS) |
| BRIGHT | la brillance |
| GRIT | le grain (le feedback de la FM) |
| WIDTH | la largeur : désaccorde les voix entre elles pour épaissir le son |

Les pages suivantes d'<kbd>EDIT</kbd> :

- **VOICE** : VOICES (POLY, MONO ou LEGATO), GLIDE (le glissé), TYPE (son type), NOTE (la note prioritaire quand plusieurs sont tenues) ;
- **VOICE 2** : TRIM (le niveau du son) et DETUNE (le désaccord).

### L'enveloppe : ADSR

@@PATH ENV|ADSR@@

| Réglage | Ce qu'il fait | Plage |
|---|---|---|
| ATK | le temps que met le son à apparaître | 2 ms à 5 s |
| DEC | le temps qu'il met à redescendre ensuite | 10 ms à 10 s |
| SUS | le niveau tant que la note est tenue | 0 à 100 % |
| REL | le temps qu'il met à s'éteindre quand vous lâchez | 10 ms à 10 s |

Chaque potard part de la valeur d'origine du son, marquée par un repère. L'écran dessine votre courbe, avec celle d'origine derrière.

### La page MOTION

@@PATH ENV|MOTION@@

| Réglage | Ce qu'il fait |
|---|---|
| MOTION | ralentit ou accélère toutes les enveloppes du son |
| VELO | la réponse à la force de frappe |
| ADSR | **OFF** : le son retrouve son enveloppe d'origine et vos réglages sont gardés. **ON** : vos réglages reviennent. Tourner ATK, DEC, SUS ou REL remet aussi sur ON |

La page suivante, **ENV DEST**, applique l'enveloppe à la hauteur (PITCH).

### Le LFO et la molette de modulation

<kbd>LFO</kbd> règle la vitesse et l'onde. Sa page **LFO DEST** choisit ce qu'il module : PITCH pour un vibrato, AMP pour un trémolo. La molette MOD d'un clavier (CC 1) dose ensuite le LFO : en bas, aucun effet ; en haut, l'effet complet.

## Vos propres sons DX7

La FM-1 garde **8 banques** de 32 sons à vous. Dans l'éditeur web, onglet **Banque FM6** :

1. Choisissez une banque (1 à 8) et donnez-lui un nom de 10 lettres au plus.
2. **Charger des voix DX7 (.syx)**. Si la banque est vide, les 32 sons s'y placent tout seuls. Sinon, placez-les un par un.
3. **Enregistrer la banque sur la FM-1**.

La banque apparaît dans SOUNDS comme une catégorie, sous le nom que vous lui avez donné. Chaque banque occupe 8 Ko. Quand l'espace prévu pour les banques est plein, elles prennent sur celui des samples.

**Banque d'usine HALO** remplit la banque choisie avec 32 sons supplémentaires : basses, cuivres, leads, cloches, cordes pincées, vents. Enregistrez-la ensuite sur la FM-1.

<div class="tip" markdown="1">
Le réglage SOUND atteint les sons B1 à B27 de votre banque. Les sons 28 à 32 se choisissent dans SOUNDS.
</div>

## Accords, gamme et arpège

@@PATH SEL|SEL@@

Ces réglages existent sur DUST, HALO et ACID.

| Réglage | Ce qu'il fait |
|---|---|
| ROOT | la tonalité |
| SCALE | la gamme : CHROM, MAJ, MIN, DOR, MIX, PENTA, MPENTA, HARM, PHRY, LYD, BLUES… |
| KEYS | **OFF** : clavier normal. **SNAP** : les notes hors de la gamme sont ramenées dedans. **WHITE** : les touches blanches jouent la gamme |
| CHORD | chaque touche joue un accord |
| PITCH (page SEL 2) | transpose |
| STRUM (page SEL 2) | égrène les notes de l'accord, jusqu'à 120 ms. En négatif, de la plus haute à la plus basse |
| SMOOTH (page SEL 2) | choisit les renversements pour que les accords s'enchaînent en douceur |

**Accords à la volée** : tenez <kbd>SEL</kbd>. Les touches blanches jouent les accords, les noires les enrichissent (7e, sus4, 9e, renversement…).

**Arpège** : <kbd>ARP</kbd>, page **ARP**. MODE choisit parmi 15 mouvements (UP, DN, UPDN, RND…), RATE la vitesse (de 1/4 à 32T), OCT le nombre d'octaves, GATE la durée des notes. La page **ARP 2** ajoute SWING, PROB (la probabilité de chaque note), HOLD (l'arpège continue quand vous lâchez) et ORDER (**NOTE** : les notes dans l'ordre du clavier, **PLAY** : dans l'ordre où vous les jouez).

## Les claviers OMNI et SPLIT

HALO a deux modes de clavier, qui s'enregistrent dans les clips comme des notes normales. Un seul peut être allumé à la fois.

| Mode | Allumer ou éteindre | Ce qu'il fait |
|---|---|---|
| **OMNI** | <kbd>SEL</kbd> tenu + <kbd>OCT+</kbd> | les touches noires jouent des accords, les blanches les notes de l'accord |
| **SPLIT** | <kbd>SEL</kbd> tenu + <kbd>OCT−</kbd> | la basse à gauche, la mélodie à droite |

### OMNI : jouer des suites d'accords

@@PATH SEL|OMNI@@

Une **touche noire** joue un accord. Les **touches blanches** jouent les notes de cet accord, de plus en plus aiguës. Glissez le doigt dessus pour un effet de harpe.

| Réglage | Ce qu'il fait |
|---|---|
| GROUP | choisit une famille de banques. Quand OMNI est éteint, tournez-le à droite pour l'allumer |
| BANK | choisit la banque d'accords dans la famille |
| AUTO | joue la suite tout seul : un accord toutes les demi-mesures, 1, 2 ou 4 mesures. Une touche noire fait repartir la suite de cet accord. La touche allumée l'arrête |
| HOLD | l'accord continue quand vous lâchez, jusqu'au suivant |

Chaque banque contient dix accords, de gauche à droite sur les touches noires :

- touches 1 à 5 : la **suite A**, quatre accords et un cinquième qui ramène au début ;
- touches 6 à 9 : la **suite B**, quatre accords ;
- touche 10 : un accord **surprise**.

La onzième touche noire ne joue rien. La banque CLASSIC fait exception : elle contient les accords F, C, G, Dm, Am, Em, G7, E7, D7 et A7 (en do).

| GROUP | BANK | Tonalité |
|---|---|---|
| **SONGS** | CLASSIC, POP, CITY, SOUL, RNB, LOFI, JAZZ, BOSSA | celle de <kbd>SEL</kbd> |
| **CLUB** | DISCO, HOUSE, DEEP, FRENCH, GARAGE, ITALO, AFRO, DUB | celle de <kbd>SEL</kbd> |
| **PEAK** | TECHNO, MELODIC, PROG, TRANCE, EDM, RAVE, HARD | celle de <kbd>SEL</kbd> |
| **BREAKS** | JUNGLE, LIQUID, FUTURE, TRIPHOP, IDM | celle de <kbd>SEL</kbd> |
| **MOOD** | AMBIENT, SPACE, CINEMA, SYNTH, DARK | celle de <kbd>SEL</kbd> |
| **MAJ** | MAJ 1 à 4 | majeur |
| **DOR** | DOR 1 à 4 | dorien |
| **PHRY** | PHRY 1 à 4 | phrygien |
| **LYD** | LYD 1 à 4 | lydien |
| **MIX** | MIX 1 à 4 | mixolydien |
| **MIN** | MIN 1 à 8 | mineur |
| **LOC** | LOC 1 à 4 | locrien |
| **USER** | USER | celle de la banque copiée |

Pour les familles MAJ à LOC, réglez seulement la note de départ avec **ROOT** (<kbd>SEL</kbd>, KNOB 1). Le réglage SCALE n'a pas d'effet sur elles. Pour jouer en fa♯ phrygien, par exemple : ROOT sur F#, GROUP sur PHRY.

**Changer un accord en jouant** : tenez <kbd>ENV</kbd> et une touche noire pour l'accord **mineur**, <kbd>LFO</kbd> pour la **7e**, les deux pour la 7e mineure.

Page **OMNI 2** :

| Réglage | Ce qu'il fait |
|---|---|
| SUS | combien de temps les notes des touches blanches durent après le lâcher |
| STRING | quand l'accord change, ces notes s'éteignent (**RING**) ou passent au nouvel accord (**FOLLOW**) |
| LEVEL | le volume de l'accord |
| ACID | voir *ACID suit l'accord*, plus bas |

Page **OMNI 3**, pour créer votre propre banque :

| Réglage | Ce qu'il fait |
|---|---|
| COPY | à droite, copie la banque choisie dans **USER**. À gauche, annule la copie, tant que vous ne l'avez pas modifiée |
| ROOT, TYPE | changent l'accord de la dernière touche noire jouée. Ils n'agissent que sur la banque USER ; sur les autres, l'écran affiche **FIXED BANK · KNOB 4 COPIES IT** |
| LOOP | la longueur de la suite jouée par AUTO : **4** accords (A), **8** (A deux fois, avec le cinquième accord à la fin) ou **16** (la même chose, puis B deux fois) |

La banque USER est sauvegardée avec le projet.

<div class="tip" markdown="1">
**Enregistrer une suite d'accords** : choisissez un clip vide de HALO, allumez AUTO, puis <kbd>REC</kbd> + <kbd>PLAY</kbd>. Le clip prend la longueur de la suite. Ensuite, les touches blanches et ACID suivent les accords du clip.
</div>

### HARP : arpéger les touches blanches

@@PATH ARP|HARP@@

Quand OMNI est allumé, <kbd>ARP</kbd> ouvre d'abord les trois pages **HARP**. Choisissez un MODE, jouez un accord sur une touche noire et tenez une ou plusieurs touches blanches. L'arpège joue toujours les notes de l'accord et le suit quand il change.

| Réglage | Ce qu'il fait |
|---|---|
| MODE | le mouvement. Sur **OFF**, les touches blanches jouent sans arpège |
| RATE | la vitesse, de 1/4 à 32T. Un point (1/8., 1/16.) donne une valeur pointée, un T un triolet |
| SIZE | le nombre de notes de l'arpège, de 2 à 12 |
| RHYTHM | le rythme : **FULL** joue toutes les notes, les autres laissent des silences |
| GATE (page HARP 2) | la durée des notes |
| SWING (page HARP 2) | le swing |
| ACCENT (page HARP 2) | plus il est haut, plus les notes entre les accents sont douces |
| VARY (page HARP 2) | la part de hasard : des notes déplacées, doublées ou sautées |
| HOLD (page HARP 3) | l'arpège continue quand vous lâchez |
| MOVE (page HARP 3) | décale l'arpège à chaque tour, vers l'aigu (**+1**, **+2**, **OCT**) ou vers le grave (**-1**, **-2**). Il revient au départ après quatre tours |
| DOUBLE (page HARP 3) | ajoute à chaque note une autre note de l'accord (**HARM**), son octave (**OCT**) ou les deux (**BOTH**) |
| LOCK (page HARP 3) | **ON** : l'arpège reste calé sur le tempo et repart du début à chaque accord. **OFF** : il démarre au moment où vous appuyez |

Principaux mouvements : **UP** monte, **DN** descend, **UPDN** fait l'aller-retour, **CONV** va des bords vers le centre, **DIVG** du centre vers les bords, **CO+DI** enchaîne les deux. **RND** tire les notes au hasard, **SHUFFL** les joue toutes dans un ordre différent à chaque tour, **WALK** avance au hasard de note en note. **THIRDS** saute une note sur deux, **STAIRS** monte par groupes de trois, **BROKEN** joue des accords brisés.

Les pages **ARP 4/5** et **ARP 2 5/5** règlent l'arpège de l'accord joué sur les touches noires.

### SPLIT : la basse à gauche, la mélodie à droite

@@PATH SEL|SPLIT@@

| Réglage | Ce qu'il fait |
|---|---|
| SPLIT | allume ou éteint le mode |
| HOLD | la main gauche continue quand vous lâchez |
| POINT | la première touche de la main droite. Vous pouvez aussi tenir <kbd>SEL</kbd> et taper cette touche. La FM-1 et le clavier MIDI ont chacun leur point |
| FOLLOW | la mélodie est jouée telle quelle (**OFF**), ramenée dans la gamme (**SNAP**), ou les touches blanches jouent la gamme de la basse (**WHITE**) |
| DROP (page SPLIT 2) | descend la main gauche de 0 à 3 octaves |
| EPIC (page SPLIT 2) | une touche de la main gauche joue la fondamentale, la quinte et l'octave |
| LEVEL (page SPLIT 2) | le volume de la main gauche |
| ACID (page SPLIT 2) | voir ci-dessous |

### ACID suit l'accord

Sur la page **OMNI 2** ou **SPLIT 2**, mettez KNOB 4 **ACID** sur **FOLLOW** : le clip d'ACID se transpose pour suivre l'accord ou la basse que vous jouez. Sur **FREE**, il reste tel que vous l'avez écrit.

# Piste 3 · ACID, la 303 {: .ch-bass }

ACID est une **basse de type TB-303**. Elle joue une note à la fois. Quand deux notes se chevauchent, la première glisse vers la seconde.

## Les réglages

@@PATH EDIT|303@@

| Page 303 | Ce qu'il fait |
|---|---|
| CUT | l'ouverture du filtre, de 150 Hz (sourd) à 5 kHz (brillant) |
| RES | la résonance : le filtre siffle quand vous montez, et les graves s'amincissent |
| ENV | de combien l'enveloppe ouvre le filtre à chaque note |
| ACCENT | la force des accents : la note accentuée est plus forte et plus brillante. Plusieurs accents rapprochés s'additionnent |

| Page MORE | Ce qu'il fait |
|---|---|
| WAVE | **SAW** (dent de scie), **REESE** (deux dents de scie désaccordées), **808** (sinus à longue chute, réglée par DEC) ou **SQR** (carré) |
| DRIVE | la quantité de distorsion |
| SLIDE | la durée du glissé entre deux notes liées |
| TRIM | le niveau du son |

| Page FILTER | Ce qu'il fait |
|---|---|
| FILTER | le caractère du filtre : **DIODE** (saturé, avec une résonance qui chante), **PURE** (propre) ou **ANALOG** (très écrasé) |
| SAT | la saturation du filtre. À 0, le son est propre quel que soit le filtre |
| TRACK | ouvre davantage le filtre dans les notes aiguës |
| MUFFLE | arrondit et épaissit le son |

| Page VOICE | Ce qu'il fait |
|---|---|
| SUB | ajoute un carré une octave en dessous |
| PW | la largeur du carré avec SQR, le désaccord avec REESE |
| FM | un grain plus mordant : l'oscillateur module le filtre |
| VOICES | MONO ou LEGATO |

| Page VOICE 2 | Ce qu'il fait |
|---|---|
| NOTE | la note prioritaire quand plusieurs sont tenues |
| DIST | le type de distorsion de DRIVE : **OD** (douce, médiums en avant), **DS** (dure, médiums creusés), **TURBO** (dure, bosse vers 1 kHz) ou **METAL** (la plus forte) |

@@PATH ENV@@

| Page ENV | Ce qu'il fait |
|---|---|
| DEC | la durée de l'enveloppe du filtre |
| ACCDEC | cette même durée sur les notes accentuées |
| SOFT | adoucit l'attaque des notes sans accent |
| RANGE | la plage de DEC : **303** ou **WIDE** (de 30 ms à 3 s) |

Sur ACID, le LFO agit sur le filtre, mais pas sur la hauteur ni sur le volume.

**Les sons d'usine** : ACID 303, ACID SQR, CLEAN SQR (un carré propre), DEEP 303, SCREAM 303, 808 BASS et REESE.

## Écrire une ligne acid

- L'**accent** et le **slide** se règlent note par note. Sur la FM-1 : <kbd>SEQ</kbd>, page NOTES, puis tenez <kbd>OCT+</kbd> pour ouvrir la fiche de la note. Dans l'éditeur web : cases ACCENT et SLIDE.
- Une note jouée à la vélocité maximale (127) est accentuée.
- Pour rester dans la gamme, mettez **KEYS** sur SNAP (<kbd>SEL</kbd>, KNOB 3).

<div class="tip" markdown="1">
**Le son acid classique** : RES vers 100, ENV vers 90, CUT bas. Lancez la lecture et montez CUT petit à petit. Ajoutez du ACCENT et quelques accents sur les contretemps.
</div>

# Piste 4 · PULSE, la batterie {: .ch-drums }

PULSE est une **batterie de synthèse** de 16 sons. Pour jouer un kit de samples, utilisez DUST en mode KIT.

## Les 16 sons

Une touche blanche par son, dans cet ordre :

<div class="drumgrid">
<span>1 KICK</span><span>2 KICK 2</span><span>3 SNARE</span><span>4 CLAP</span>
<span>5 HAT</span><span>6 OPEN HAT</span><span>7 PEDAL</span><span>8 RIM</span>
<span>9 SNARE 2</span><span>10 LOW TOM</span><span>11 HI TOM</span><span>12 CRASH</span>
<span>13 RIDE</span><span>14 SHAKER</span><span>15 CONGA</span><span>16 COWBELL</span>
</div>

- HAT et PEDAL coupent OPEN HAT, comme sur une vraie batterie.
- Tenez <kbd>OCT-</kbd> pour frapper doucement, <kbd>OCT+</kbd> pour frapper fort.
- Pour **couper un son**, tenez <kbd>GLO</kbd> et tapez sa touche blanche. Une touche allumée joue, une touche éteinte est coupée.
- Pour **répéter un son** en rythme, tenez <kbd>ARP</kbd> et sa touche. La vitesse se règle avec ROLL (<kbd>GLO</kbd>, page MASTER).

## Les kits

<p class="path"><span class="pl">Y ALLER</span><kbd>PRESETS</kbd> tourné, ou <kbd>SEL</kbd> : <b>KIT</b> <i>KNOB 1</i></p>

| Kit | |
|---|---|
| **INIT** | le kit de base |
| **606** | petit et sec |
| **707** | serré, avec un kick qui claque et un gros clap |
| **808** | kick long et grave, toms chantants, cowbell |
| **909** | kick percutant, caisse claire bruitée, longue crash |
| **BREAK** | un kit acoustique, pour les breaks. **SNARE 2** est la même caisse claire frappée doucement, pour les ghost notes |
| **KIT 1 à KIT 4** | vos kits |

**Créer votre kit** : modifiez un son. INIT et les kits d'usine ne changent jamais : LoVE copie le kit dans le premier KIT libre, applique votre réglage et passe sur cette copie. L'écran affiche par exemple **KIT 2 · FROM 808**. Si vos quatre kits sont déjà pris, il affiche **INIT EDITED: 4 KITS USED** et rien ne change.

Vos kits sont sauvegardés avec le projet et restent là quand vous créez un nouveau projet. Changer de kit ne modifie pas le volume, la reverb ni le pan de la batterie, ni les réglages PAN, CHOKE et VELO de chaque son.

## Programmer la grille

@@PATH SEQ|GRID@@

Page **GRID** : les **touches noires** choisissent le son, les **touches blanches** placent ses frappes sur 16 pas. <kbd>OCT-</kbd> et <kbd>OCT+</kbd> passent aux 16 pas précédents ou suivants.

| Réglage | Ce qu'il fait |
|---|---|
| SOUND | le son |
| STEP | le pas à régler |
| LEVEL | la force de la frappe : OFF, GHOST, LIGHT, SOFT, MEDIUM, NORM, STRONG, HARD |
| PROB | la chance que la frappe soit jouée, de 100 % à 10 %, ou une boucle sur deux (**1 OF 2**, **2 OF 2**) |

Tenez <kbd>OCT+</kbd> pour ouvrir la fiche de la frappe : RATCHET, NUDGE, FILL, MOVE, COPY, DELETE.

La page **PATTERN** règle la longueur et le swing du pattern. La page **SWING** donne un swing différent à un son : choisissez-le avec KNOB 1, puis tournez KNOB 2. Sur **AUTO**, il suit celui du pattern.

## Modifier un son

Choisissez le son avec KNOB 1 de la page SOUND ou avec une touche noire. Les autres pages règlent alors ce son.

| Page | Bouton | Réglages |
|---|---|---|
| **SOUND** | <kbd>EDIT</kbd> | **SOUND** le son, **TUNE** la hauteur, **LOFI** la dégradation, **LEVEL** le volume (−12 à +6 dB) |
| **SOURCE** | <kbd>EDIT</kbd> | **MODEL** le type de son, **PITCH** la hauteur, **WAVE** l'onde, et un quatrième réglage qui dépend du modèle (voir plus bas) |
| **HIT** | <kbd>EDIT</kbd> | l'attaque : **PUNCH** la force de la descente de hauteur, **SWEEP** sa durée, **SNAP** le niveau du clic, **CLICK** son type |
| **MIX** | <kbd>EDIT</kbd> | **PAN**, **VELO** la réponse à la force de frappe, **CHOKE** les sons qui se coupent entre eux (**KIT** : les charleys ; **A**, **B**, **C** : vos propres groupes), et un quatrième réglage qui dépend du modèle |
| **FILTER** | <kbd>LFO</kbd> | **TONE** la fréquence, **RESO** la résonance, **TYPE** (LP, HP, BP, BP2, NOTCH, PEAK, LP2), **DRIVE** la saturation |
| **AMP** | <kbd>ENV</kbd> | **ATTACK**, **DECAY** la durée par rapport au kit (X1.0 : celle du kit), **CURVE** la forme de la chute, **BEND** la forme de la descente de hauteur |
| **KIT** | <kbd>SEL</kbd> | **KIT** le kit, puis **LEVEL**, **REVERB** et **PAN** de toute la batterie |
| **KIT 2** | <kbd>SEL</kbd> | **TUNE** et **DEC** : la hauteur et la durée des 16 sons à la fois |

Changer de MODEL charge les réglages de base de ce modèle. La case prend alors son nom à l'écran.

| MODEL | WAVE | 4e réglage de SOURCE | 4e réglage de MIX |
|---|---|---|---|
| DRUM | SINE, TRI, SAW, SQUARE, NOISE, PWM | **FM RAT** : le rapport de la FM | **FM** : sa quantité |
| SNARE | les mêmes | **COLOUR** : la couleur du bruit | **NOISE** : sa quantité |
| HAT, OPEN HAT | les mêmes, plus **METAL** (charley de boîte à rythmes) et **BRONZE** (vraie cymbale) | **SPREAD** : l'écart entre les notes du métal ; avec BRONZE, **BODY** : le grave par rapport au brillant | **RING** ; avec BRONZE, **WASH** : le souffle |
| CYMBAL | les mêmes, plus **METAL**, **CRASH** et **RIDE** | **SPREAD** ; avec CRASH et RIDE, **BODY** | **RING** ; avec CRASH et RIDE, **WASH** |
| BELL (cowbell) | -- | -- | **RING** : la résonance |
| CLAP | -- | -- | **ROOM** : la salle |

Sur CLAP, la page HIT règle **CLAPS** (le nombre de frappes) et **SPREAD** (leur écart).

## En MIDI

PULSE écoute les canaux 4 et 10.

- **Changer de kit** par Program Change : 0 INIT, 1 à 4 les kits 606, 707, 808 et 909, 5 BREAK, 6 à 9 KIT 1 à KIT 4.
- **Choisir les notes** avec DR MAP (menu **MIDI 2**, KNOB 2) : **GM** suit la norme General MIDI (36 kick, 38 snare, 42 charley…) ; **PADS** place les 16 sons dans l'ordre sur les notes 36 à 51.

# Le séquenceur {: .ch-love }

Chaque piste a **16 patterns**, de **128 pas** au plus. Chaque pattern garde son propre son. Sur l'écran de lancement, un pattern s'appelle un **clip**.

## Écrire des notes

@@PATH SEQ|NOTES@@

**Avec le piano roll** (page NOTES, sur DUST, HALO et ACID) :

- KNOB 1 **STEP** choisit le pas. Les touches du clavier y écrivent des notes.
- KNOB 2 **NOTE** change la hauteur, KNOB 3 **LEN** la durée, KNOB 4 **FORCE** la vélocité.
- <kbd>PRESETS</kbd> zoome : 8, 16, 32 ou 64 pas à l'écran.
- Tenez <kbd>OCT+</kbd> pour ouvrir la fiche de la note : SLIDE, NUDGE, FILL, MOVE, COPY, DELETE.
- Pour effacer une note du pattern, tenez <kbd>EDIT</kbd> et tapez sa touche.

**Pas à pas** : tenez <kbd>SEQ</kbd>. Chaque touche blanche allume ou éteint un pas.

- Tournez <kbd>SELECT</kbd>, ou utilisez <kbd>OCT-</kbd> et <kbd>OCT+</kbd>, pour passer aux 16 pas suivants. L'écran indique lesquels, par exemple **STEPS 17-32**.
- En tenant un pas, les potards règlent sa note, sa vélocité, son ratchet et son nudge. <kbd>PRESETS</kbd> lui ajoute un lock, <kbd>OCT+</kbd> une condition, <kbd>OCT-</kbd> l'efface.

**La page PATTERN** règle tout le pattern : LEN sa longueur, DIV sa vitesse, SWING, et GATE la durée des notes.

## Enregistrer en jouant

- **Dans une boucle** : tapez <kbd>REC</kbd> et jouez. Les notes s'ajoutent à chaque tour. Une note rejouée au même endroit remplace la précédente.
- **Sans tempo fixé** : dans un projet vide, tapez <kbd>REC</kbd> et jouez librement. L'enregistrement démarre à la première note. Tapez <kbd>REC</kbd> sur le premier temps qui suit votre dernière mesure : LoVE en fait une boucle de 1, 2 ou 4 mesures et en déduit le tempo.
- **Caler les notes** : tapez <kbd>REC</kbd> à l'arrêt, puis réglez KNOB 4 **QUANT** : OFF, 1/16, 1/8, 1/4, 16T ou 8T. Votre jeu d'origine est conservé : vous pouvez changer de grille ou revenir à OFF après coup.
- **Effacer le clip** : tenez <kbd>REC</kbd> pendant 2 s. <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> le fait revenir.

**Enregistrer les potards (MOTION REC)** : pendant l'enregistrement et la lecture, tournez un réglage du son, ou LEVEL, PAN, LO CUT ou HI CUT sur <kbd>HOME</kbd>. Le mouvement est écrit pas à pas dans le pattern. Un pattern retient 32 valeurs ; au-delà, l'écran affiche **MOTION: LOCKS FULL**. <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> annule tout le mouvement.

## Varier chaque pas

| Outil | Ce qu'il fait |
|---|---|
| **Lock** | donne à un réglage une valeur différente sur ce pas seulement |
| **Condition** | joue le pas seulement dans certains cas : pendant un fill (FILL) ou en dehors (NO FILL), un tour sur 2, 3 ou 4, ou avec une chance de 10 à 90 % (PROB). Un accord est joué en entier ou pas du tout |
| **Ratchet** | répète rapidement le pas |
| **Nudge** | décale légèrement le pas dans le temps |
| **Accent**, **Slide** | joue plus fort, ou glisse vers la note suivante. Surtout utile sur ACID |

## Le piano roll de l'éditeur web

<p class="path"><span class="pl">Y ALLER</span>éditeur web, onglet <b>Séquenceur</b> <i>la touche B change de mode</i></p>

| Mode | À la souris |
|---|---|
| **SÉLECTION** | **clic** : sélectionner une note (<kbd class="ml">Maj</kbd> pour en ajouter). **Glisser une note** : la déplacer (<kbd class="ml">Alt</kbd> pour la copier, <kbd class="ml">Ctrl</kbd> pour sortir de la grille). **Glisser son bord** : changer sa durée ou son début. **Glisser dans le vide** : sélectionner une zone. **Clic dans le vide** : placer le marqueur. **Double-clic** : ajouter ou enlever une note |
| **DESSIN** | **clic** : ajouter une note. **Glisser** : dessiner plusieurs notes. **Clic ou glisser sur des notes** : les enlever |

Dans les deux modes, un clic droit enlève une note.

| Touches | Effet |
|---|---|
| <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | déplacer la sélection |
| <kbd class="ml">Maj</kbd> + <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> | changer la durée |
| <kbd class="ml">Maj</kbd> + <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | déplacer d'une octave |
| <kbd class="ml">Ctrl+C</kbd> <kbd class="ml">Ctrl+X</kbd> <kbd class="ml">Ctrl+V</kbd> | copier, couper, coller au marqueur |
| <kbd class="ml">Ctrl+D</kbd> | dupliquer la sélection, ou doubler le pattern si rien n'est sélectionné |
| <kbd class="ml">Ctrl+U</kbd> | quantifier la sélection, ou toutes les notes si rien n'est sélectionné |
| <kbd class="ml">Suppr</kbd> · <kbd class="ml">Échap</kbd> | effacer · tout désélectionner |
| <kbd class="ml">Ctrl+Z</kbd> · <kbd class="ml">Ctrl+Y</kbd> | annuler · refaire |

- Le menu **gamme** colore les lignes de la gamme et assombrit les autres : **auto**, **off**, ou une tonalité au choix.
- Sous les notes, glissez les barres pour régler la **vélocité**.
- Plus bas, la bande des **locks** : choisissez un réglage, glissez pour poser des valeurs, clic droit pour les enlever. Un ● signale les réglages qui en ont, y compris ceux enregistrés avec MOTION REC.

Vos modifications partent vers la FM-1 au fur et à mesure.

# Les clips et le morceau {: .ch-love }

Un **clip** est un pattern d'une piste. Une **scène** est une ligne de quatre clips, un par piste. Il y a 16 scènes.

Un clip lancé démarre **à la mesure suivante** et charge son propre son. Ce que vous modifiez dans un clip est gardé quand vous en lancez un autre.

## L'écran CLIPS

<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd> tapé : <b>CLIPS</b></p>

L'écran montre une colonne par piste et une ligne par scène. Les touches suivent la même disposition :

<div class="diagram">
<svg viewBox="0 0 640 236" role="img" aria-label="Le clavier de la FM-1 sur l'écran de lancement : 4 touches blanches par piste, ses 4 scènes ; les 4 premières noires, les scènes entières">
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
<text x="20" y="182" class="d-s" style="fill:#3A3A42">touches blanches : les 4 clips de chaque piste, le premier en haut de l'écran</text>
<text x="20" y="204" class="d-s" style="fill:#3A3A42">touches roses 1 à 4 : une scène entière, les 4 pistes à la fois</text>
</svg>
<p class="cap">Les touches de la FM-1 quand l'écran CLIPS est ouvert.</p>
</div>

| Je veux… | Geste |
|---|---|
| **Lancer un clip** | tapez sa touche blanche |
| **Lancer une scène** | tapez une des quatre premières touches noires |
| **Voir les autres scènes** | tournez <kbd>SELECT</kbd> |
| **Créer un clip** | tapez la touche d'une case vide |
| **Arrêter un clip** | tapez la touche du clip qui joue. Tapez-la encore pour le relancer |
| **Copier un clip ou une scène** | tenez sa touche et tapez celle de la destination. Si elle contient déjà des notes, **AGAIN: OVER** s'affiche : tapez encore pour remplacer |
| **Effacer** | tenez la touche et tournez KNOB 1 **ERASE**. Pour une scène entière, **AGAIN: ERASE SCENE** s'affiche : attendez un instant, puis tournez encore d'un cran |
| **Doubler ou diviser la longueur** | tenez la touche et tournez KNOB 2 **SIZE** |
| **Transposer** (sauf PULSE) | tenez la touche et tournez KNOB 3 **PITCH** |
| **Décaler d'un pas** | tenez la touche et tournez KNOB 4 **SHIFT** |
| **Revenir au clip tel qu'il était au lancement** | tenez sa touche et tapez le fa♯ de droite. S'il a été modifié, **CHANGES LOST** s'affiche : tapez encore pour confirmer |
| **Couper une piste** | tenez <kbd>GLO</kbd> et tapez une touche noire de 1 à 4 |

Les copies, effacements et changements ci-dessus s'annulent avec <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd>.

**À l'écran** : le clip qui joue est en pleine couleur, avec sa progression. Celui qui attend la mesure clignote. Un clip écrit est éclairé, une case vide est sombre. Six scènes sont visibles à la fois : les quatre que jouent les touches et leurs voisines, en gris.

**Une piste coupée** avec <kbd>GLO</kbd> le reste quand vous lancez une scène. Lancer un de ses clips la rallume.

**La mémoire** : un clip contient jusqu'à **128 notes**, et tous les clips réunis jusqu'à **4096**. Si l'écran affiche **CLIP MEMORY FULL**, effacez les clips dont vous ne vous servez plus.

## Les clips dans l'éditeur web

<p class="path"><span class="pl">Y ALLER</span>éditeur web, onglet <b>LIVE</b>, carte <b>Clips</b></p>

<div class="diagram">
<svg viewBox="0 0 640 276" role="img" aria-label="La grille Clips de l'éditeur web : une colonne par piste, une ligne par pattern, les scènes à droite, les mutes et STOP en bas">
<rect x="0" y="0" width="640" height="276" rx="10" fill="#1B1B20"/>
<text x="99.0" y="28" text-anchor="middle" class="d-t" style="fill:#33A0FF;font-size:15px">DUST</text>
<text x="213.0" y="28" text-anchor="middle" class="d-t" style="fill:#9152FF;font-size:15px">HALO</text>
<text x="327.0" y="28" text-anchor="middle" class="d-t" style="fill:#F05CFF;font-size:15px">ACID</text>
<text x="441.0" y="28" text-anchor="middle" class="d-t" style="fill:#FFA24A;font-size:15px">PULSE</text>
<text x="552" y="28" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">SCÈNE</text>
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
<rect x="46" y="253" width="14" height="14" rx="3" fill="#33A0FF"/><text x="66" y="264" class="d-s">joue (la barre : sa boucle)</text>
<rect x="261" y="253" width="14" height="14" rx="3" fill="#34343C" stroke="#FF4FB0" stroke-width="2" stroke-dasharray="3 2"/><text x="281" y="264" class="d-s">attend la mesure, clignote</text>
<rect x="486" y="253" width="14" height="14" rx="3" fill="#26262C" stroke="#55555E"/><text x="506" y="264" class="d-s">vide</text>
</svg>
<p class="cap">La grille des clips : quatre scènes sur les seize.</p>
</div>

| Je veux… | Geste |
|---|---|
| **Lancer un clip** | cliquez sur sa case. Elle clignote jusqu'à la mesure |
| **Lancer une scène** | cliquez sur **▶** au bout de la ligne, ou <kbd class="ml">Maj</kbd> + clic sur un de ses clips |
| **Couper une piste** · **tout arrêter** | **■** sous la piste · **■ STOP** |
| **Copier, coller, dupliquer, supprimer** | sélectionnez le clip, puis <kbd class="ml">Ctrl+C</kbd>, <kbd class="ml">Ctrl+V</kbd>, <kbd class="ml">Ctrl+D</kbd> ou <kbd class="ml">Suppr</kbd>. Le menu du clic droit propose la même chose |
| **Nommer un clip** | clic droit > **Nommer…** (6 caractères) |
| **Nommer et colorer une scène** | clic droit sur son **▶** |
| **Choisir le son d'un clip** | clic droit > **Son du clip…** |
| **Choisir la piste sur la FM-1** | cliquez sur le nom de la piste |

Copier un clip copie aussi son son. Un clip de PULSE ne se colle que sur PULSE. Les noms et les couleurs s'affichent sur la FM-1 et sont sauvegardés avec le projet.

## Enregistrer un morceau

<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd> tapé, puis <kbd>ALGORITHM</kbd> un cran à droite : <b>SONG</b></p>

- **Touche 1** : passe de la boucle (LOOP) au morceau (SONG).
- **Touche 2** : **SONG REC** enregistre les clips que vous lancez pour en faire un morceau.
- Vous pouvez aussi l'écrire ligne par ligne : LINE la ligne, PAT le pattern, BARS le nombre de mesures.

# Mixage et effets {: .ch-love }

## Mixer

**Une piste** : <kbd>HOME</kbd> règle la piste choisie. LEVEL le volume, PAN le panoramique, **LO CUT** enlève des graves, **HI CUT** enlève des aigus.

@@PATH GLO|MIX@@

**Les quatre pistes à la fois** : la page **MIX** donne un potard à chaque piste. <kbd>SELECT</kbd> choisit ce qu'ils règlent : LEVEL, PAN, FILTER, CHO, DLY, REV. Avec **FILTER**, tournez à gauche pour couper les aigus, à droite pour couper les graves.

**Couper et isoler** : tenez <kbd>GLO</kbd>, ou ouvrez la page **MUTE**. Une touche allumée joue.

| Touches | Rôle |
|---|---|
| noires 1 à 4 | couper DUST, HALO, ACID, PULSE |
| noires 5 à 8 | isoler une de ces pistes (solo) |
| blanches 1 à 16 | couper un son de PULSE |
| noire 9 | fill tant qu'elle est tenue |
| noire 10 | fill pendant une mesure |
| noire 11 | tap tempo |

## Les effets de la piste

@@PATH FX|FX@@

| Page | Réglages |
|---|---|
| **PUNCH** 1/9 | les punch-ins sur les touches (voir plus bas). KNOB 1 est le filtre de la piste |
| **FX** 2/9 | **DST** la saturation, **CHO**, **DLY** et **REV** les envois vers le chorus, le delay et la reverb |
| **DIST** 3/9 | la saturation en détail. **TYPE** : TAPE, TUBE, AMP ou FUZZ. **DST** la quantité, la même que sur la page FX, **TONE** le timbre, **MIX** le dosage. Les basses restent nettes |
| **TRANCE GATE** 7/9 | hache la piste sur 16 pas : **MODE** (GATE ou STUT), **PAT** le motif, **RATE** la vitesse, **DEPTH** l'intensité |
| **INSERT** 8/9 | un effet propre à la piste. **TYPE** : SOFT, HARD, FOLD, FUZZ, CRUSH, PHASER, FLANGER ou CHORUS. Les trois autres potards changent selon l'effet |
| **INSERT 2** 9/9 | **MIX** le dosage de l'insert |

Un changement de son ne modifie pas les envois CHO, DLY et REV.

## Le delay, la reverb et le chorus

Ils sont communs à toutes les pistes. Chaque piste dose ce qu'elle leur envoie.

- **CHORUS** 4/9 : **TYPE** le caractère (WARM, WIDE, STRING ou DETUNE), **RATE** la vitesse, **DEPTH** la profondeur, **TONE** le timbre. DETUNE n'a pas de vitesse.
- **DLY** 5/9 : **TIME** la durée, **FDBK** les répétitions, **TONE** le timbre, **MIX** le niveau.
- **REVERB** 6/9 : **SIZE** la taille, **DAMP** l'amortissement des aigus.

**Delay ping-pong** : tournez TIME au-delà de la plus longue durée. Le réglage s'appelle alors **PING** et les échos passent d'un côté à l'autre. Revenez en arrière pour le delay normal.

Le delay dure au plus 0,74 s. À tempo lent, les durées les plus longues ne sont donc pas proposées (1/4 en dessous de 81 BPM, par exemple). Si vous ralentissez ensuite le tempo, le delay passe à la moitié ou au quart de sa durée pour rester en rythme.

## Les punch-ins

<p class="path"><span class="pl">Y ALLER</span><kbd>FX</kbd> tapé : <b>PUNCH</b>, puis une touche <i>ou FX tenu + une touche, depuis n'importe quelle page</i></p>

Tenez une touche pour appliquer son effet à tout le mix. Lâchez-la pour l'arrêter.

<div class="punch">
<span>1/4</span><span>1/8</span><span>1/16</span><span>1/32</span><span>STUT</span><span>REV</span><span>STOP</span><span>HALF</span><span>LP</span><span>HP</span><span>PHONE</span><span>CRUSH</span><span>ALIAS</span><span>GATE</span><span>ECHO</span><span>WOBBL</span><span>-LOW</span><span>-MID</span><span>-HIGH</span><span>RWND</span><span>OCT+</span><span>FLANG</span><span>PAN</span><span>FREEZ</span><span>8T</span><span>MONO</span><span>FADE</span>
</div>

- <kbd>OCT-</kbd> envoie tout le mix dans la reverb (**REV THROW**), <kbd>OCT+</kbd> dans le delay (**ECHO THROW**).
- <kbd>SELECT</kbd> règle le fondu.
- Avec les pads d'un contrôleur, la force de frappe dose LP, HP, PHONE, CRUSH, ALIAS, ECHO, WOBBL, OCT+, FLANG et PAN.

## Le master

<kbd>GLO</kbd> regroupe les réglages de tout le mix.

| Page | Réglages |
|---|---|
| **TEMPO** 3/9 | **BPM** le tempo, **SWING**, **CLICK** le métronome |
| **MASTER** 4/9 | **VINYL** un effet de vinyle, **DUCK** la compression du mix sous le kick, **FILTER** un filtre DJ, **ROLL** la vitesse des répétitions |
| **GLUE** 5/9 | un compresseur qui lie les pistes entre elles. **GLUE** la quantité, **TRACK** une piste, **GLUED** cette piste est compressée (**IN**) ou non (**OUT**), **REDUCE** la réduction en cours, en dB |
| **COLOUR** 6/9 | **TILT** plus de graves (à gauche) ou d'aigus (à droite), **LOW** le niveau des basses, **DRIVE** la saturation du mix, **REDUCE** la réduction du limiteur, en dB |
| **DUCK** 7/9 | l'effet de DUCK sur **DUST**, **HALO** et **ACID**, de 0 à 100 %, et **LEN** sa durée (1/16, 1/8 ou 1/4) |
| **TEXTURE** 8/9 | un fond sonore sous le mix : **SRC** la source, **LEVEL** le niveau, **TONE** le filtre, **MOVE** le mouvement |
| **TEXTURE 2** 9/9 | **RATE** son rythme, **WHEN** quand il joue, **DUCK** s'il baisse sous le kick |

Une piste en **OUT** sur la page GLUE continue de déclencher le compresseur. Avec PULSE en OUT, par exemple, les autres pistes respirent au rythme de la batterie sans que celle-ci soit écrasée.

<div class="tip" markdown="1">
**Sur le haut-parleur de la FM-1**, la batterie est très faible tant que **SPEAKER LOWCUT** est sur OFF. Pour l'activer : <kbd>HOME</kbd> tenu, <kbd>SELECT</kbd> jusqu'à **AUDIO**, KNOB 1 sur ON. Au casque ou sur des enceintes, laissez-le sur OFF.
</div>

# Projets et sauvegarde {: .ch-love }

La FM-1 contient **un projet** à la fois : les 16 patterns de chaque piste avec leurs sons, le morceau et le mix. Les autres se rangent dans l'éditeur web.

## Sauvegarder

- **Automatiquement** : quand la lecture est arrêtée et que vous ne touchez à rien pendant 2,5 s.
- **À la main** : tenez <kbd>SAVE</kbd> pendant 1 s.

<div class="warn" markdown="1">
**Le bouton <kbd>SAVE</kbd> clignote** tant que des changements ne sont pas sauvegardés. N'éteignez pas la FM-1 à ce moment-là.
</div>

## Nouveau projet, recharger

<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd>, <kbd>ALGORITHM</kbd> un cran à droite, <kbd>SELECT</kbd> un cran : <b>PROJECT</b></p>

- KNOB 1 **SAVE** : sauvegarde.
- KNOB 2 **NEW** : ouvre un projet vide.
- KNOB 3 **LOAD** : recharge la dernière sauvegarde.

NEW et LOAD demandent une confirmation si vous risquez de perdre quelque chose.

**Si l'écran affiche PROJECT NOT READ: KEPT**, le projet vient d'une autre version de LoVE et ne peut pas être ouvert. La version 0.9 B5.90 ne lit pas les projets des versions précédentes. Ce projet reste en mémoire et la sauvegarde automatique ne l'écrase pas : réinstallez la version d'origine pour le retrouver. Si vous tenez <kbd>SAVE</kbd>, l'écran affiche **AGAIN TO SAVE OVER IT** : recommencez seulement si vous voulez le remplacer.

## Garder plusieurs projets

Dans l'éditeur web, l'onglet **Projets** contient une bibliothèque, enregistrée dans votre navigateur. Vous pouvez y ranger le projet de la FM-1 ou lui en envoyer un autre.

La **sauvegarde complète** réunit dans un seul fichier le projet, vos sons, vos samples et vos banques DX7. Vous pouvez tout remettre sur la FM-1 à partir de ce fichier.

# Jouer avec un contrôleur {: .ch-love }

Vous pouvez brancher un clavier, des pads ou des potards MIDI. La liste complète des CC est à l'**annexe C**. Des programmes prêts à l'emploi pour le MiniLab 3 sont à l'**annexe D**.

## Brancher et jouer

1. Reliez la sortie MIDI du contrôleur à l'entrée **MIDI TRS** de la FM-1, ou passez par un ordinateur en USB.
2. Vérifiez que MIDI IN est sur **TRACKS** (menu, section **MIDI**). C'est le réglage d'origine.
3. En TRS, réglez votre clavier sur le canal **1** : il joue la **piste choisie**. Pour jouer toujours la même piste, réglez-le sur son canal : **2** HALO, **3** ACID, **4** ou **10** PULSE.

En USB, le canal 1 joue toujours DUST. En TRS aussi, si des notes arrivent sur les canaux 2 à 4, par exemple depuis un séquenceur.

## Un programme par piste

Si votre contrôleur a plusieurs programmes, donnez à chacun le canal d'une piste : **11** DUST, **12** HALO, **13** ACID, **14** PULSE. Réglez les pads sur le canal **15**.

- **La piste suit** : touchez un potard et la FM-1 passe sur sa piste, sauf pendant un enregistrement. Le clavier (TRS, canal 1) la joue aussi.
- **Pas de saut** : le réglage part de sa valeur actuelle, où que soit votre potard. S'il ne bouge plus dans un sens, tournez dans l'autre.
- **L'écran affiche** le nom et la valeur de ce que vous tournez.
- **Les pads** lancent les punch-ins, les clips, les scènes et les accords de HALO. Un clip ou une scène vide n'est pas lancé. Pendant un enregistrement, le pad d'un clip vide crée un clip.

## Mixer les quatre pistes

Ces douze CC fonctionnent sur n'importe quel canal :

| CC | DUST · HALO · ACID · PULSE |
|---|---|
| 20 · 21 · 22 · 23 | le **volume** |
| 24 · 25 · 26 · 27 | **LO CUT** : enlève les graves en montant. Sur ACID : la **résonance** |
| 28 · 29 · 30 · 31 | **HI CUT** : enlève les aigus en descendant. Sur ACID : la **fréquence du filtre** |

## Lecture et enregistrement

En TRS, sur le canal **1** : CC **106** STOP, **107** PLAY, **108** REC, **109** TAP.

## Autres possibilités

- **MIDI LEARN**, si les CC de votre contrôleur ne peuvent pas être changés : tenez <kbd>GLO</kbd> et tapez <kbd>OCT+</kbd>, touchez le réglage sur la FM-1, puis tournez le potard du contrôleur.
- **Commander les boutons de la FM-1** : choisissez un canal avec REMOTE (menu **MIDI 2**, KNOB 3). Les CC 102 à 115 correspondent alors à FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT− et OCT+. Une valeur de 64 ou plus appuie sur le bouton.
- **Jouer les punch-ins sur un autre canal** : choisissez-le avec FX CH (menu **MIDI 2**, KNOB 1), puis jouez les notes 53 à 79.

REMOTE et FX CH ne peuvent pas utiliser les canaux 11 à 15. La FM-1 n'envoie rien au contrôleur : ses voyants ne suivent pas ce qui se passe sur la FM-1.

# L'éditeur web {: .ch-love }

Ouvrez `editor.html` dans Chrome, Edge ou Opera sur un ordinateur, branchez la FM-1 en USB et cliquez sur **Connecter**. Si le câble se débranche, la page se reconnecte dès qu'il revient.

En haut, une barre garde toujours sous la main la lecture, l'enregistrement, le **BPM** et la piste choisie. Quand vous changez un réglage dans l'éditeur, la FM-1 ouvre la page correspondante.

| Onglet | Ce qu'il fait |
|---|---|
| **LIVE** | jouer depuis l'écran : clips, mixage, punch-ins, clavier et pads, master. Il permet aussi d'enregistrer le son en WAV et d'associer un contrôleur (MIDI LEARN) |
| **Son** | tous les réglages du son de la piste. Vous pouvez comparer deux versions (A / B), copier, coller, tirer un son au hasard et garder le résultat parmi vos 32 sons |
| **Séquenceur** | le piano roll, ou la grille de PULSE, avec l'import et l'export de fichiers MIDI |
| **Générateurs** | créer des patterns par genre (ci-dessous) |
| **Mixage** | les pistes, le delay, la reverb, le chorus et le master |
| **Song** | le morceau, ligne par ligne |
| **Bibliothèque** | vos 32 sons, vos 16 favoris et les sons de la FM-1 |
| **Échantillons** | envoyer vos samples sur DUST (chapitre *DUST*) |
| **Créer un kit** | faire un kit DUST avec 16 fichiers WAV au plus (ci-dessous) |
| **Kit batterie** | choisir et modifier les kits de PULSE. **Revenir à INIT** efface toutes les modifications d'un de vos kits |
| **Banque FM6** | vos banques de sons DX7 (chapitre *HALO*) |
| **Projets** | la bibliothèque de projets et la sauvegarde complète |
| **Réglages** | les réglages du menu et du MIDI |

Pendant un transfert, la FM-1 affiche **EDITOR BUSY** et ne sauvegarde pas. Si un transfert est interrompu, attendez 10 s et recommencez.

## Créer un kit pour DUST

1. Déposez vos fichiers WAV. L'éditeur les place sur les pads d'après leur nom (kick, snare, hh…).
2. Ajustez le pitch, le gain et la durée de chacun. **Égaliser les niveaux** met les sons à un volume proche.
3. Choisissez une case et donnez un nom au kit.
4. **Dans DUST** l'envoie et le joue en mode KIT. **Envoyer** l'enregistre seulement dans la case.

## Les générateurs

L'onglet **Générateurs** écrit des patterns pour les quatre pistes à partir d'un genre.

1. Choisissez un **genre**. Il fixe le tempo, la tonalité et le style.
2. Cochez les **pistes** à écrire. Les autres gardent leurs notes, et le générateur en tient compte.
3. Cliquez sur **🎲 GÉNÉRER**, puis sur **▶ ÉCOUTER**. Recommencez autant de fois que vous voulez : rien n'est encore envoyé. Le 🎲 d'une piste ne refait que cette piste.
4. Cliquez sur **ENVOYER À LA FM-1**. **↶ comme avant** remet les patterns précédents.

| Réglage | Ce qu'il fait |
|---|---|
| **Tonalité** et **gamme** | mineur, dorien, phrygien, majeur, mineur harmonique ou lydien |
| **pas** | la longueur : 16, 32, 64 ou 128 pas |
| **densité** | plus ou moins de notes |
| **variation** | la différence entre les mesures |
| **groove** | le jeu du genre : caisse claire en retard, accords égrenés, accents |
| **section** | adapte le pattern à sa place dans le morceau : **MAIN** (normal), **INTRO**, **MONTÉE**, **DROP**, **BREAK** ou **OUTRO** |
| **dans** | le pattern de destination |
| **son tempo et son swing** | le projet prend ceux du genre |
| **prise** | le numéro du résultat. Le même numéro, avec les mêmes réglages, redonne le même pattern |

| Genre | Style | Tempo et tonalité |
|---|---|---|
| **ÉCLATS** | IDM, drill'n'bass | 168 BPM, ré dorien |
| **VELOURS** | UK garage, 2-step | 132 BPM, fa mineur |
| **ABYSSE** | Deep techno, dub | 124 BPM, sol phrygien |
| **NÉON** | French touch, outrun | 118 BPM, mi mineur |
| **ACIDE** | Acid house et techno | 126 BPM, la mineur |
| **JUNGLE** | Jungle, drum'n'bass | 170 BPM, do mineur |
| **BRUME** | Lo-fi hip-hop, boom bap | 88 BPM, ré dorien |
| **MARTEAU** | Hardcore, gabber | 180 BPM, do# mineur harmonique |
| **SOIE** | Deep house | 122 BPM, do dorien |
| **PAILLETTES** | French touch, filter house | 124 BPM, la dorien |
| **SPIRALE** | Techno hypnotique | 128 BPM, mi phrygien |
| **ÉPURE** | Minimal, microhouse | 124 BPM, ré mineur |
| **AURORE** | Trance | 138 BPM, si mineur |
| **GOUFFRE** | Dubstep | 140 BPM, fa phrygien |
| **ACIER** | Neurofunk, drum'n'bass sombre | 174 BPM, mi mineur |
| **ONDÉE** | Liquid drum'n'bass | 174 BPM, fa# dorien |
| **MIRAGE** | Dreamwave | 92 BPM, sol majeur |
| **SPECTRE** | Darksynth | 132 BPM, mi mineur |
| **PELLICULE** | Boards of Canada | 92 BPM, fa majeur |
| **BRAISE** | Amapiano | 112 BPM, do# dorien |
| **BITUME** | Free party, hardtek, tribe | 176 BPM, mi phrygien |
| **CHROME** | Electro, electroclash | 128 BPM, la mineur |
| **ÉTHER** | Ambient | 80 BPM, ré lydien |

# Réglages et dépannage {: .ch-love }

## Le menu

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b> <i>SELECT choisit la section, HOME ferme le menu</i></p>

| Section | Réglages |
|---|---|
| **PANEL** | **LIGHTS** : la force du rétroéclairage. **KEYS** : les touches éclairées. **NOTES** : les touches s'allument quand le séquenceur les joue. **KNOB ACCEL** : tourner vite un potard le fait avancer plus vite |
| **AUDIO** | **SPEAKER LOWCUT** : à activer pour le haut-parleur de la FM-1. **USB AUDIO** et **USB RATE** : le son envoyé à l'ordinateur et sa fréquence (44,1 ou 48 kHz). **FILTER RESO** : la résonance des filtres de piste |
| **REC** | **TRACK** : continuer ou non l'enregistrement quand vous changez de piste. **START** : démarrer à la première note (**NOTE**) ou après une mesure de clic (**CLICK**). **DRUM PREVIEW** : entendre un son de PULSE quand vous le choisissez dans la grille |
| **MIDI** | **IN**, **GOT**, **OUT**, **BEND** (voir ci-dessous) |
| **MIDI 2** | **FX CH**, **DR MAP**, **REMOTE**, **LEARN CLEAR** |
| **SYNC** | **SYNC**, **CLOCK OUT** |
| **LOAD** | la charge du processeur, par piste et par cœur |
| **SYSTEM** | **VERSION** (par exemple 0.9 B5.90) et **HARDWARE CALIBRATION**, le calibrage des boutons et des potards |

**Lire LOAD** : CORE 1 affiche la charge moyenne et la charge la plus haute depuis l'allumage, par exemple 71/93%. Au-delà du repère, à 85 %, LoVE coupe des notes pour éviter les craquements. Si cela arrive souvent, jouez moins de notes à la fois ou enlevez des effets.

## Les réglages MIDI

| Réglage | Section | Choix |
|---|---|---|
| IN | MIDI | **TRACKS** : un canal par piste. **SEL** : tout va à la piste choisie. **OFF** |
| GOT | MIDI | la dernière note ou le dernier CC reçu : `13:45` veut dire canal 13, CC 45 |
| OUT | MIDI | **OFF**, **KEYS** (les touches de la FM-1) ou **SEQ** (les touches et le séquenceur). DUST, HALO et ACID sortent sur les canaux 1 à 3, PULSE sur le canal 10 |
| BEND | MIDI | l'amplitude du pitch bend |
| FX CH | MIDI 2 | le canal des punch-ins |
| DR MAP | MIDI 2 | les notes de batterie : **GM** ou **PADS** |
| REMOTE | MIDI 2 | le canal qui commande les boutons |
| LEARN CLEAR | MIDI 2 | efface les associations MIDI LEARN |
| SYNC | SYNC | **INT** : le tempo de la FM-1. **EXT** : l'horloge MIDI reçue, avec START et STOP |
| CLOCK OUT | SYNC | envoie l'horloge MIDI en USB, quand SYNC est sur INT |

## Si la FM-1 ne démarre pas bien

| À l'allumage, tenez | Effet |
|---|---|
| <kbd>OCT-</kbd> | **RESCUE** : <kbd>PLAY</kbd> démarre avec un projet vide, sans effacer le vôtre. <kbd>REC</kbd> passe en mode téléchargement USB |
| <kbd>PLAY</kbd> | le menu de **m-bootloader**, pour réinstaller |
| <kbd>OCT-</kbd> + <kbd>OCT+</kbd> | le calibrage des boutons et des potards |

Si LoVE redémarre tout seul, ouvrez **SYSTEM** dans le menu avant d'éteindre et notez le message affiché.

## Problèmes connus

- **Une note MIDI reste bloquée** : envoyez le CC 123 (ALL NOTES OFF) ou arrêtez la lecture avec <kbd>PLAY</kbd>.
- **SOFT PAD manque d'attaque dans un arpège rapide** : baissez **ATK** (<kbd>ENV</kbd>) ou choisissez un son plus vif.

# Annexe A · Les sons DX7 de HALO {: .ch-pad .annex }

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

# Annexe B · Trouver un réglage {: .ch-love .annex }

Tous les réglages de A à Z, avec leur bouton, leur page et leur potard : **K1** à **K4** pour <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd>. Les pistes sont indiquées quand la page n'existe pas sur toutes.

@@INDEX@@

# Annexe C · La carte MIDI CC {: .ch-love .annex }

@@CCMAP@@

# Annexe D · Le MiniLab 3 d'Arturia {: .ch-love .annex }

@@MINILAB@@

# Annexe E · Crédits et licences {: .ch-love .annex }

- **LoVE** est une version modifiée de **SLOOP 3** (isod89, GPL-3.0), qui descend de SLOOP 2.8 et de Felucca (Leo Kuroshita, Hügelton Instruments). LoVE est gratuit, non commercial et sous licence **GPL-3.0**.
- **Batterie** : le moteur **LXR-02** de Sonic Potions, par le portage FM-1 **Tack** (oikoaudio), sous GPL-3.0 et licence Sonic Potions.
- **Générateurs** : idées de X0X-RMX (Grids, TB-3PO), SHIFL, MYCEL-8 et ALTER ; table Grids de Mutable Instruments.
- **Sons DX7** : Yamaha (HISTO), SynprezFM et Dexed, GPL-3.0 (LIBRES et KEYS), communauté learnfm, auteurs inconnus (HOMMAGES). Les HOMMAGES ne sont pas les sons des artistes eux-mêmes. Pour une redistribution commerciale, il faut retirer les banques HISTO et HOMMAGES. Sources détaillées : `docs/PADS-DX7.md`.
- **m-bootloader**, **M-Flasher** et la chaîne de compilation pi32v2 : Julius Vitkauskas (MIT).
- **Polices** : Inter et Barlow Condensed, SIL Open Font License 1.1.

LoVE n'est ni fait ni soutenu par M-VAVE ou Arturia. L'installation d'un firmware tiers se fait à vos risques.
