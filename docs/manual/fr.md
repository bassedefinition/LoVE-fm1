# Bienvenue dans LoVE {: .ch-love }

**LoVE** est un firmware libre pour la **M-VAVE FM-1**. Il en fait une groovebox de live à **quatre pistes fixes**, une par instrument, que l'on joue sur les touches de la FM-1 et au **MiniLab 3** d'Arturia, sans ordinateur. LoVE est un fork de **SLOOP 3** (isod89) : il en garde le séquenceur, le piano roll, l'édition MIDI et l'éditeur web, et remplace tout le reste par quatre instruments choisis.

<div class="tracks4" markdown="1">
<div class="t sample" markdown="1">
<span class="n">1</span>
**DUST**
Le sampler : vos sons et vos breaks, en tranches ou en instrument.
</div>
<div class="t pad" markdown="1">
<span class="n">2</span>
**HALO**
FM à six opérateurs, avec 96 nappes DX7 choisies.
</div>
<div class="t bass" markdown="1">
<span class="n">3</span>
**ACID**
Une 303 maison : CUTOFF, RESO, ENV MOD, accent et slide.
</div>
<div class="t drums" markdown="1">
<span class="n">4</span>
**PULSE**
Le moteur de batterie LXR-02 : 16 sons, chacun avec sa forme.
</div>
</div>

## Lire ce manuel

Les quatre pistes s'appellent **DUST**, **HALO**, **ACID** et **PULSE**, comme sur l'écran de la FM-1 et dans l'éditeur web (avant la version 0.9, SAMPLE, PAD, BASS et DRUMS). Chaque piste a sa couleur, et ce manuel la reprend : le bleu cobalt pour DUST, le vert jade pour HALO, le jaune acide pour ACID, le corail pour PULSE. Le rose LoVE marque ce qui touche tout le morceau (la page MAIN, la marque).

Les boutons de la FM-1 sont écrits comme ceci : <kbd>PLAY</kbd>, <kbd>EDIT</kbd>. Les commandes du MiniLab 3 comme cela : <kbd class="ml">Pad 1</kbd>, <kbd class="ml">Encodeur 3</kbd>. Un bouton **tapé** est pressé puis relâché ; un bouton **tenu** reste pressé pendant le geste.

LoVE avance vite. Chaque fonction porte donc un repère :

| Repère | Ce qu'il veut dire |
|---|---|
| <b class="st ok">DISPONIBLE</b> | dans le firmware LoVE actuel (branche `main`) |
| <b class="st pr">EN ATTENTE</b> | écrit et testé, dans une demande de fusion qui attend votre feu vert |
| <b class="st plan">PRÉVU</b> | conçu et validé, pas encore programmé. Le manuel décrit ce qui est prévu |

<div class="warn" markdown="1">
**LoVE est en bêta.** Il tourne sur une vraie FM-1 depuis le 3 décembre 2026 (installé avec M-Flasher), et tout est aussi testé sur ordinateur (le « jumeau » PC qui fait tourner le firmware entier). Les essais sur le matériel continuent. Gardez une sauvegarde complète de la FM-1 avant d'installer (chapitre *Installer LoVE*).
</div>

# Le matériel et les branchements {: .ch-love }

## Ce qu'il faut

- une **FM-1** avec **m-bootloader** installé (le filet de sécurité, chapitre suivant) ;
- un câble **USB de données** (pas seulement de charge) ;
- **Chrome, Edge ou Opera** sur un ordinateur, pour l'installation et l'éditeur web (pas Safari, ni iPhone ou iPad : il leur manque le MIDI web) ;
- pour jouer au contrôleur : un **MiniLab 3** et un câble **MIDI DIN 5 broches vers mini-jack TRS** (type A).

## Les branchements

<div class="diagram">
<svg viewBox="0 0 640 180" role="img" aria-label="Branchements : MiniLab 3 vers FM-1 en DIN vers TRS, FM-1 vers ordinateur en USB">
<rect x="10" y="40" width="170" height="100" rx="8" fill="#1B1B20"/><text x="95" y="85" text-anchor="middle" class="d-t">MiniLab 3</text><text x="95" y="108" text-anchor="middle" class="d-s">sortie MIDI DIN</text>
<rect x="250" y="40" width="150" height="100" rx="8" fill="#0A0A0C"/><text x="325" y="85" text-anchor="middle" class="d-t">FM-1</text><text x="325" y="108" text-anchor="middle" class="d-s">LoVE</text>
<rect x="470" y="40" width="160" height="100" rx="8" fill="#34343C"/><text x="550" y="85" text-anchor="middle" class="d-t">Ordinateur</text><text x="550" y="108" text-anchor="middle" class="d-s">éditeur web, installation</text>
<line x1="180" y1="90" x2="250" y2="90" stroke="#FF4FB0" stroke-width="4"/><text x="215" y="78" text-anchor="middle" class="d-l">DIN → TRS</text>
<line x1="400" y1="90" x2="470" y2="90" stroke="#7A7A86" stroke-width="4" stroke-dasharray="8 5"/><text x="435" y="78" text-anchor="middle" class="d-l">USB</text>
<text x="435" y="160" text-anchor="middle" class="d-s2">facultatif sur scène</text>
</svg>
</div>

- **MiniLab 3 → FM-1** : la sortie MIDI DIN du MiniLab dans l'entrée MIDI TRS de la FM-1. C'est le montage de scène : pas d'ordinateur.
- **FM-1 → ordinateur** (USB) : pour installer LoVE, utiliser l'éditeur web, enregistrer le son (la FM-1 est une carte son USB), ou recevoir le MIDI de l'ordinateur. Sur l'ordinateur, son port MIDI s'appelle **FM-1 LoVE**. La FM-1 se charge aussi par ce câble.
- **Alimenter le MiniLab seul** : un chargeur USB suffit d'après un utilisateur, mais Arturia décrit sa prise DIN comme un renvoi de l'ordinateur. C'est à vérifier au premier essai ; sinon, un petit hôte USB MIDI fera l'affaire.

## Les canaux MIDI

Dans LoVE, **le canal MIDI est la piste**. C'est tout ce qu'il faut retenir pour brancher un clavier.

| Canal | Piste | Remarque |
|---|---|---|
| 1 | DUST | |
| 2 | HALO | |
| 3 | ACID | |
| 4 | PULSE | les notes jouent les 16 sons |
| 10 | PULSE aussi | le canal batterie habituel |
| autres | la piste choisie sur la FM-1 | réglage MIDI IN = TRACKS |

# Installer LoVE {: .ch-love }

LoVE s'installe en USB, de deux façons : depuis une page web, par **m-bootloader** (comme SLOOP 3), ou avec **M-Flasher**, l'outil de M-VAVE. m-bootloader (Julius Vitkauskas, libre) vérifie chaque firmware avant de le lancer ; si une installation est coupée, la FM-1 ouvre un menu de secours au lieu de rester bloquée.

## Une fois : m-bootloader

1. Allumez la FM-1 en tenant <kbd>PLAY</kbd>. Si un menu **BOOT APP · DOWNLOAD MODE · MIDI MODE** s'affiche, m-bootloader est là : passez à la suite.
2. Sinon, installez-le avec **M-Flasher** (Windows, macOS, Linux) : mettez la FM-1 en mode téléchargement USB, **sauvegardez toute la mémoire**, puis écrivez `fm1-uboot.boot` (dernière version de m-bootloader). Seule la zone de démarrage est écrite.

## Installer

1. Ouvrez la page d'installation de LoVE (`installer-fm1.html`, produite par la compilation) dans Chrome, Edge ou Opera. Elle est aux couleurs de LoVE et rappelle les crédits de SLOOP 3.
2. Allumez la FM-1 en tenant <kbd>PLAY</kbd>, choisissez **MIDI MODE**, branchez l'USB, cliquez **Connect**. La page trouve la FM-1 toute seule.
3. **Sauvegarde** : toute la mémoire (1 Mo) part dans vos téléchargements. Rien n'est écrit.
4. **Installation** : environ une minute. Le paquet est lu et vérifié en entier avant que quoi que ce soit soit effacé. La FM-1 redémarre sur LoVE. Montez le MASTER doucement.

## Autre voie : M-Flasher <b class="st ok">DISPONIBLE</b>

La compilation produit aussi `build/fw/LoVE.fwsc`, un paquet au format de M-VAVE.

1. Mettez la FM-1 en mode téléchargement USB et ouvrez M-Flasher.
2. **Sauvegardez toute la mémoire** d'abord.
3. Écrivez `LoVE.fwsc`. M-Flasher garde la zone de démarrage de la FM-1.

<div class="tip" markdown="1">
**Essayé sur une vraie FM-1** le 3 décembre 2026 : installé avec M-Flasher en mode téléchargement, LoVE démarre et joue. Gardez quand même votre sauvegarde à portée.
</div>

<div class="tip" markdown="1">
**Revenir en arrière** : restaurez avec M-Flasher la sauvegarde faite avant l'installation. Tout revient tel quel.
</div>

## Au démarrage

<b class="st ok">DISPONIBLE</b> LoVE a son propre démarrage : le cœur rose grandit et bat une fois, le mot **LoVE** apparaît en fondu (le V en rose), et les couleurs des quatre pistes s'affichent dessous. Un bouton, une touche ou un potard interrompt l'animation.

Sur l'écran TRACKS, <kbd>HOME</kbd> tapé encore reste sur TRACKS, le mixer des quatre pistes (LEVEL, PAN) : LoVE n'a plus de visualiseur ni de thèmes de couleur. Il reste le cœur (sur les pages sans dessin) et l'animation de démarrage.

# Prise en main {: .ch-love }

## La règle d'or : taper ou tenir

Sur la FM-1, chaque bouton a deux vies :

- **tapé**, il ouvre ses **pages** (tapé encore : sa première page ; <kbd>SELECT</kbd> tourné les parcourt ; en bas à droite de l'écran, la page et sa place, par exemple **GLUE 4/5**). Les quatre potards <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd> règlent les quatre valeurs affichées ;
- **tenu**, il ouvre sa **couche** : les 16 touches blanches deviennent 16 cases à l'écran (quatre rangées de quatre) et les potards ses quatre réglages. Couche tenue + <kbd>HOME</kbd> tapé : la couche reste ouverte (**LOCK**), les deux mains libres.

## Les quatre commandes de navigation

| Bouton | Rôle |
|---|---|
| <kbd>ALGORITHM</kbd> (tourné) | choisit la **piste** (1 DUST, 2 HALO, 3 ACID, 4 PULSE). Il s'arrête à la piste 1 et à la piste 4 |
| <kbd>PRESETS</kbd> (tourné) | change le **son** de la piste et ouvre **SOUNDS** (la liste des sons par catégorie), la seule porte vers cette liste |
| <kbd>SELECT</kbd> (tourné) | la page suivante ou précédente du bouton tapé (un bouton = un domaine, chaque page n'a qu'un chemin) |
| <kbd>HOME</kbd> | tapé : l'écran **TRACKS** (le mixer des quatre pistes) ; tenu 0,7 s : le menu |
| <kbd>SAVE</kbd> | tapé, depuis n'importe quelle page : l'écran de **lancement** des clips |

Le chapitre *La carte des commandes* montre toutes les pages de chaque bouton.

## Votre premier groove en six gestes

1. <kbd>HOME</kbd> : l'écran TRACKS. <kbd>ALGORITHM</kbd> jusqu'à **PULSE** (piste 4).
2. <kbd>SEQ</kbd> tapé : la grille de PULSE (**GRID**). Les **touches noires** choisissent le son (KICK, SNARE…), les **touches blanches** sont les 16 pas. Posez quatre kicks sur 1, 5, 9, 13.
3. <kbd>PLAY</kbd>. Ajoutez une caisse claire sur 5 et 13, des charleys sur les pas pairs.
4. <kbd>ALGORITHM</kbd> jusqu'à **ACID**. <kbd>REC</kbd> tapé : jouez une ligne sur les touches, elle s'enregistre sur la boucle. <kbd>REC</kbd> pour arrêter.
5. <kbd>EDIT</kbd> tapé : la page **303** (1/4), tournez <kbd>KNOB 1</kbd> (CUT) et <kbd>KNOB 3</kbd> (ENV) : c'est la 303.
6. <kbd>ALGORITHM</kbd> jusqu'à **HALO**, <kbd>PRESETS</kbd> : choisissez une nappe DX7 dans **PADS HISTO**, posez un accord.

Le projet se sauvegarde tout seul (arrêté, après 2,5 s sans toucher à rien).

# L'écran et les couleurs {: .ch-love }

L'écran de la FM-1 (240 × 240 pixels) suit la **charte LoVE** : fond noir, une couleur par piste, le blanc pour les valeurs. On sait où l'on est sans lire.

## Une couleur par piste, cinq nuances

<div class="swatches" markdown="1">
<div class="sw sample"><b>DUST</b><i>Bleu cobalt · #3D7BFF</i></div>
<div class="sw pad"><b>HALO</b><i>Vert jade · #22D39B</i></div>
<div class="sw bass"><b>ACID</b><i>Jaune acide · #FFD21F</i></div>
<div class="sw drums"><b>PULSE</b><i>Corail · #FF5A36</i></div>
<div class="sw love"><b>MAIN</b><i>Rose LoVE · #FF4FB0</i></div>
<div class="sw rec"><b>REC</b><i>Rouge · #FF2A3D</i></div>
</div>

Chaque couleur a cinq nuances, du fond à la pleine couleur. Elles ont toujours le même sens :

| Nuance | Sens à l'écran |
|---|---|
| 1 | case vide |
| 2 | case pleine, au repos |
| 3 | cadres et barres |
| 4 | valeurs |
| 5 | ce qui joue |

Les neutres font le fond : **N0** noir LoVE (fond), **N1** graphite (tuiles), **N2** ardoise (filets, vide), **N3** étain (étiquettes), **N4** brume (texte second), **N5** blanc (valeurs). Le texte est toujours blanc ou noir, jamais coloré sur coloré. Les quatre teintes diffèrent aussi en clarté : elles restent lisibles en daltonisme.

## Le potard que vous tournez <b class="st ok">DISPONIBLE</b>

Sur les pages de réglages, les quatre valeurs sont en haut de l'écran, et **une valeur ne s'affiche jamais deux fois** : le potard que vous tournez passe en blanc, là où il est. Le milieu de l'écran montre ce que fait le son (une courbe de filtre, une enveloppe, un LFO, en un trait de 2 px sur un fond pâle) ; une page sans dessin montre le cœur. **Une seule couleur par écran**, celle de la piste : jauges, cadrans et noms des potards la prennent ; les valeurs sont gris clair, et le potard que vous tournez passe en blanc. Le cœur de la piste s'affiche dans sa couleur. C'est un cœur en pixel art 8 bits. Pendant la lecture, il bat comme un vrai cœur : il grossit d'un bloc sur le temps, puis encore juste après (boum-boum), et quatre étincelles partent à chaque temps, plus grandes sur le premier temps de la mesure. À l'arrêt, il reste immobile. Les pages qui ont leur propre dessin (ENV, LFO, les envois de FX, ARP, SLICER, SLICES de DUST) le gardent.

Tout est calé sur une même grille : le numéro de la piste est centré dans sa case (la batterie juste dessous), chaque nom de potard est aligné sur sa valeur, et la grille de PULSE est centrée à l'écran.

## Les messages

- **Ce qui vient de changer** (un mode, une valeur, le nom d'un son) s'écrit dans la ligne de titre de la page, soulignée, pendant 1,5 s.
- **Ce qui compte** (une sauvegarde demandée, une confirmation comme AGAIN TO ERASE, un projet reçu de l'éditeur) s'ouvre dans une fenêtre en haut, cadre vert ; **une erreur**, cadre rouge.

## Les écrans prévus <b class="st plan">PRÉVU</b>

Avec le contrôle façon Push (chapitre *Le MiniLab 3*), l'écran devient celui d'un Push :

- **MAIN** : les quatre pistes avec leur son, leur niveau et leur pattern (la colonne qui joue en blanc) ; en bas, les 8 encodeurs du MiniLab, chaque nom dans la couleur de la piste qu'il touche.
- **Page de piste** : le bandeau prend la couleur de la piste ; quatre traits disent la banque de paramètres ; huit cases suivent la disposition des encodeurs.
- **Vue Session** : la grille 4 pistes × 8 lignes. Un cadre blanc montre les deux lignes sous les pads du MiniLab.

# La carte des commandes {: .ch-love }

Ce chapitre dit **quel bouton physique mène à quelle page**. Les chapitres suivants reprennent le chemin en tête de chaque réglage, dans un bandeau **Y ALLER**.

## Lire la carte

- **Un bouton = un domaine** : chaque page n'a qu'un chemin. Un bouton **tapé** rouvre la page où vous l'aviez laissé ; **tapé encore**, il revient à sa **première page**. <kbd>SELECT</kbd> **tourné** avance ou recule d'une page. **Juste après un changement de piste**, le bouton tapé rouvre la même page sur la nouvelle piste (par exemple NOTES reste NOTES).
- **Le repère** : en bas à droite de l'écran, le nom de la page et sa place parmi celles du bouton, par exemple **GLUE 4/5**. Les numéros de cette carte sont les mêmes.
- Une page ne s'affiche que sur les pistes qui l'ont : **FILTER** n'existe que sur ACID, et PULSE a ses propres pages sous chaque bouton. Sur ACID et DUST, <kbd>EDIT</kbd> a 4 pages ; sur HALO, 3. La liste des sons (**SOUNDS**) ne s'ouvre que par <kbd>PRESETS</kbd>.
- Sur chaque page, <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd> règlent les quatre valeurs affichées en haut de l'écran, de gauche à droite, dans l'ordre de la carte.
- Un bouton **tenu** ouvre sa **couche** (encadré rose sur la carte) : elle dure tant que le bouton est tenu.

## Plonger dans les menus : les réflexes

1. **D'abord la piste.** <kbd>EDIT</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd>, <kbd>FX</kbd>, <kbd>SEL</kbd>, <kbd>ARP</kbd> et <kbd>SEQ</kbd> règlent **la piste choisie** : tournez <kbd>ALGORITHM</kbd> avant de plonger. La couleur du titre dit laquelle. <kbd>GLO</kbd> règle tout le morceau, quelle que soit la piste.
2. **Lisez le repère.** En bas à droite : la page et sa place (**GLUE 4/5**). C'est votre profondeur dans le bouton.
3. **Un tap = le retour au début.** Le bouton rouvre la page où vous l'aviez laissé ; tapé encore, sa première page. <kbd>SELECT</kbd> tourné va aux autres.
4. **Tenir = une couche, pour le temps du geste.** Elle disparaît quand vous lâchez. Pour la garder ouverte : tenez, tapez <kbd>HOME</kbd> (**LOCK**) ; n'importe quel autre bouton la referme.
5. **Perdu ? <kbd>HOME</kbd>.** Tapé : l'écran TRACKS, le point de départ. <kbd>SAVE</kbd> tapé : le lancement des clips, d'où que vous soyez. Tenu 0,7 s : le menu de la machine (écran, lumières, audio, MIDI, DUCK, TEXTURE…) ; <kbd>HOME</kbd> le referme.
6. **Rien n'est grave.** <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> annule les trois dernières écritures.

<div class="tip" markdown="1">
**Sur PULSE**, chaque bouton a son domaine : <kbd>EDIT</kbd> le son (KIT → SOUND → SOURCE), <kbd>SEL</kbd> son filtre et son attaque (FILTER → HIT), <kbd>ARP</kbd> son ampli et son mix (AMP → MIX), <kbd>SEQ</kbd> les notes (GRID → PATTERN), <kbd>ENV</kbd> les enveloppes des 16 sons (ENVELOPES → ENV), <kbd>LFO</kbd> leurs filtres (FILTERS). Les mutes sont sur <kbd>GLO</kbd> > **MUTE**. Un potard qu'une voix n'a pas affiche **--**.
</div>

## Je veux… : 30 chemins

Les crans de <kbd>SELECT</kbd> se comptent depuis la première page du bouton (le bouton tapé encore y ramène). Fiez-vous au repère, dans la colonne de droite (en bas à droite de l'écran, ou le titre d'une couche).

| Je veux… | Gestes | À l'écran |
|---|---|---|
| Changer de piste | <kbd>ALGORITHM</kbd> tourné | **le nom de la piste, dans sa couleur** |
| Changer de son | <kbd>PRESETS</kbd> tourné (la liste complète s'ouvre) | **SOUNDS** |
| Ouvrir le filtre de la 303 | piste ACID, <kbd>EDIT</kbd> : KNOB 1 CUT, 2 RES, 3 ENV | **303 1/4** |
| Changer le caractère du filtre ACID | piste ACID, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> deux crans, KNOB 1 | **FILTER 3/4** |
| Choisir une nappe HALO par son numéro | piste HALO, <kbd>EDIT</kbd>, KNOB 1 SOUND | **PAD 1/3** |
| Couper un break en tranches | piste DUST en SLICE, <kbd>EDIT</kbd>, KNOB 2 SLICES | **SLICES 1/4** |
| Régler l'enveloppe du son | <kbd>ENV</kbd> : KNOB 1 à 4 ATK DEC SUS REL (sur HALO : MOTION, VELO ; sur ACID : DEC, ACCDEC, SOFT, WIDE) | **ENV** |
| Moduler avec le LFO | <kbd>LFO</kbd> : sa vitesse ; <kbd>SELECT</kbd> deux crans : ses profondeurs | **LFO 1/3 · LFO DEST 3/3** |
| Envoyer la piste en reverb | <kbd>FX</kbd> : KNOB 4 REV | **FX 1/7** |
| Ajouter une saturation à la piste | <kbd>FX</kbd>, <kbd>SELECT</kbd> trois crans : KNOB 1 TYPE | **INSERT 4/7** |
| Hacher la piste en rythme | <kbd>FX</kbd>, <kbd>SELECT</kbd> deux crans | **SLICER 3/7** |
| Lancer un effet sur tout le mix | <kbd>FX</kbd> tenu + une touche, tant qu'elle est tenue | **PUNCH** |
| Régler le tempo | <kbd>GLO</kbd>, <kbd>SELECT</kbd> un cran : KNOB 1 BPM | **TEMPO 2/5** |
| Muter ou isoler une piste | <kbd>GLO</kbd> tapé : noires 1–4 mute, 5–8 solo | **MUTE 1/5** |
| Faire pomper sous le kick | <kbd>HOME</kbd> tenu 0,7 s, <kbd>SELECT</kbd> jusqu'à DUCK | **MENU · DUCK** |
| Souder le mix | <kbd>GLO</kbd>, <kbd>SELECT</kbd> trois crans : KNOB 1 GLUE | **GLUE 4/5** |
| Colorer le master | <kbd>GLO</kbd>, <kbd>SELECT</kbd> quatre crans : TILT, LOW, DRIVE | **COLOUR 5/5** |
| Choisir la gamme et la tonalité | <kbd>SEL</kbd> : KNOB 1 ROOT, 2 SCALE | **SEL 1/2** |
| Jouer des accords d'une touche | <kbd>SEL</kbd> tenu : un accord par touche blanche | **KEY** |
| Lancer un arpège | <kbd>ARP</kbd> : KNOB 1 MODE, 2 RATE | **ARP 1/2** |
| Écrire des notes | <kbd>SEQ</kbd> : le piano roll | **NOTES 1/2** |
| Changer la longueur du pattern | <kbd>SEQ</kbd>, <kbd>SELECT</kbd> un cran : KNOB 1 LEN | **PATTERN 2/2** |
| Programmer la batterie | piste PULSE, <kbd>SEQ</kbd> : noires = le son, blanches = les pas | **GRID** |
| Muter un son de batterie | <kbd>GLO</kbd> tapé : sa touche blanche (allumée = joue) | **MUTE 1/5** |
| Sculpter un son de batterie | piste PULSE, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> deux crans (puis <kbd>SEL</kbd> : FILTER, HIT ; <kbd>ARP</kbd> : AMP, MIX) | **SOURCE 3/3** |
| Lancer un clip ou une scène | <kbd>SAVE</kbd> tapé, puis une touche 1–8 (15 : une piste ou toutes) | **SCENES / CLIPS** |
| Copier ce qui joue dans un pattern | même écran : touche **9 COPY**, puis la touche du pattern | **SAVED** |
| Sauver le projet | <kbd>SAVE</kbd>, <kbd>SELECT</kbd> deux crans, KNOB 1 | **PROJECT** |
| Régler l'entrée MIDI | <kbd>HOME</kbd> tenu 0,7 s, <kbd>SELECT</kbd> jusqu'à MIDI : KNOB 1 IN | **MENU · MIDI** |
| Allumer la correction du haut-parleur | <kbd>HOME</kbd> tenu 0,7 s, <kbd>SELECT</kbd> jusqu'à AUDIO | **MENU · AUDIO** |
| Annuler | <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> (trois niveaux) | **UNDONE** |

## Les commandes du MiniLab 3

Le MiniLab 3 n'a pas de menus à lui : il joue les pistes et tourne les réglages de la FM-1. Pour qu'un de ses boutons ouvre une page de la FM-1, réglez-le en CC sur le canal **REMOTE** (menu > **MIDI 2**, KNOB 3) : il appuie alors sur le bouton de la FM-1 correspondant. 64 ou plus : appuyé ; en dessous : relâché.

| Sur le MiniLab 3 | Ce qu'il atteint sur la FM-1 |
|---|---|
| <kbd class="ml">Clavier</kbd> | les notes de la piste de son canal (1 DUST, 2 HALO, 3 ACID, 4 PULSE), ou la piste choisie en MIDI IN **SEL** |
| <kbd class="ml">Pads</kbd> (canal 10, notes 36–51) | les 16 sons de PULSE (DR MAP **PADS**) ; les tranches quand DUST est en SLICE |
| <kbd class="ml">Encodeurs</kbd> <kbd class="ml">Faders</kbd> | les réglages de la piste par CC (chapitre *Le MiniLab 3*) ; tout autre réglage par **MIDI LEARN** |
| CC 102 · 103 · 104 · 105 | <kbd>FX</kbd> · <kbd>SEL</kbd> · <kbd>ENV</kbd> · <kbd>LFO</kbd> |
| CC 106 · 107 · 108 · 109 | <kbd>EDIT</kbd> · <kbd>GLO</kbd> · <kbd>HOME</kbd> · <kbd>SAVE</kbd> |
| CC 110 · 111 · 112 · 113 | <kbd>ARP</kbd> · <kbd>SEQ</kbd> · <kbd>PLAY</kbd> · <kbd>REC</kbd> |
| CC 114 · 115 | <kbd>OCT-</kbd> · <kbd>OCT+</kbd> |
| Notes 53–79 sur **FX CH** | les 27 punch-ins, comme <kbd>FX</kbd> tenu + une touche |

Un bouton envoyé deux fois de suite fait comme un double tap : la page suivante. Un pad maintenu en CC fait un bouton tenu : sa couche.

## Les boutons de la FM-1 {: .newpage }

@@MAP@@

**Les touches** : 27 touches de F3 à G5, dont 16 blanches. Sur les pistes mélodiques, elles jouent des notes ; sur PULSE, chaque touche blanche joue un des 16 sons ; dans une couche tenue, les 16 blanches sont les 16 cases de l'écran.

**Annuler** : <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> (trois niveaux), <kbd>OCT+</kbd> refait.

# Piste 1 · DUST, le sampler {: .ch-sample }

La piste DUST joue **vos sons**. Elle a deux moteurs, que l'on choisit avec le son (<kbd>PRESETS</kbd>) : **SAMPLE**, un sample joué comme un instrument, et **SLICE**, un sample coupé en tranches, une par touche.

## Le moteur SAMPLE <b class="st ok">DISPONIBLE</b>

@@PATH EDIT|SAMPLE@@

<kbd>EDIT</kbd> tapé, page **SAMPLE** (1/4) puis **TONE** (2/4) :

| Réglage | Ce qu'il fait |
|---|---|
| SAMPLE | le jeu de samples : BASS, VIBES, STRGS, FLUTE, SCRCH (les sons d'usine), ou une de vos cases |
| TUNE | la hauteur, en demi-tons |
| BITS | la résolution, en bits : de 16 (propre) à 4 (le plus écrasé) ; moins de bits, plus de grain lo-fi |
| LOOP | OFF : le sample une fois ; ON : en boucle tant que la note tient |
| CUT | un filtre passe-bas |
| DRIVE | la saturation |

## Le moteur SLICE <b class="st ok">DISPONIBLE</b>

Le SLICE se joue **comme une MPC** :

- les **16 touches blanches** jouent les tranches 1 à 16, et <kbd>OCT+</kbd> donne les 16 suivantes (17 à 32). Les touches noires sont muettes ;
- les tuiles de l'écran s'appellent **PAD 1** à **PAD 16** ;
- les **pads d'un contrôleur** (canal 10, notes 36 à 51, les deux banques du MiniLab) jouent les tranches tant que la piste DUST est choisie, et la batterie sinon ;
- pour **répéter une note**, utilisez le **ROLL** : <kbd>ARP</kbd> tenu + une touche.

En MIDI sur le canal 1, la note 60 est la tranche 1. Le séquenceur joue les tranches dans l'ordre que vous écrivez.

@@PATH EDIT|SLICES@@

<kbd>EDIT</kbd> tapé, page **SLICES** (1/4 : SOURCE, SLICES, START, PITCH) puis **PLAY** (2/4 : MODE, BACK, DECAY, TONE). Sur **SLICES**, l'écran dessine le sample et ses tranches : les 16 jouées par les pads sont allumées, celle du pad 1 plus vive, avec **PAD 1 = SLICE n** ; tournez START et vous les voyez glisser.

| Réglage | Ce qu'il fait |
|---|---|
| SOURCE | **BREAK** (une mesure de batterie à 120 BPM, intégrée) ou une de vos cases |
| SLICES | **4, 8, 16, 32** tranches égales, **AUTO** (une par frappe, trouvée pour vous) ou **EDIT** (vos coupes faites dans l'éditeur) |
| START | décale les tranches sur le clavier |
| PITCH | plus vite = plus aigu |
| MODE | **ONE** la tranche jusqu'au bout ; **GATE** tant que la touche est tenue ; **LOOP** en boucle tant qu'elle est tenue |
| BACK | à l'envers |
| DECAY | un fondu sur la tranche (127 : aucun) |
| TONE | un filtre doux |

<div class="tip" markdown="1">
À 120 BPM et SLICES 16, les tranches du BREAK tombent sur les pas : jouer les 16 dans l'ordre rend la mesure.
</div>

## Vos samples : 24 cases <b class="st ok">DISPONIBLE</b>

Le nouveau sampler de LoVE (inspiré de MASIF) remplace les 4 cases de SLOOP par **24 cases de taille libre**, qui se partagent **372 Ko** de mémoire. Chaque sample prend juste la place dont il a besoin : jusqu'à environ 26 s à 22 kHz pour un seul. Un kit de batterie entier tient dans une case.

- Sur la FM-1, chaque case porte **le nom de son sample**.
- Vos 4 anciens samples sont repris tels quels.
- L'éditeur web montre une **carte de la mémoire** avec la place libre, en Ko et en secondes.

## Envoyer un sample ou un break (éditeur web)

Onglet **Samples** : choisissez un fichier audio (ou **● RECORD** depuis l'entrée de l'ordinateur), réglez START et END, écoutez, inversez, bouclez. Pour un break, **as a BREAK (slices)** :

- coupez-le en **AUTO** (une tranche par frappe, jusqu'à 8, 12 ou 16), en **GRID** (4, 8 ou 16 tranches égales) ou à la main (double-clic ajoute ou retire une coupe ; **SNAP 1/16** cale les coupes sur les doubles-croches) ;
- dites combien de mesures il dure : le tempo s'affiche ;
- **Send to the FM-1** : le break part dans la case et, si vous laissez les cases cochées, sur la piste DUST (moteur SLICE) ou sur **PULSE** comme kit (tranche 1 sur le premier pad, jusqu'à 16), avec le pattern qui le rejoue et son tempo.

## Au MiniLab 3 <b class="st plan">PRÉVU</b>

Page **DUST** : les encodeurs pilotent la banque SON (sample ou tranche, début, longueur, hauteur, cutoff, réso, decay, sens), puis ENV + LFO, puis FX. Les pads jouent les 16 tranches ou notes du sample. Les faders deviennent **DÉBUT**, **LONGUEUR**, **CUTOFF**, **NIVEAU**.

# Piste 2 · HALO, la FM {: .ch-pad }

La piste HALO est une **FM à six opérateurs** (le moteur FM6), compatible avec les voix du DX7. LoVE y ajoute **96 nappes DX7** choisies et équilibrées en volume.

## Les 96 nappes DX7 <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span><kbd>PRESETS</kbd> tourné : <b>SOUNDS</b> <i>la seule porte</i></p>

<kbd>PRESETS</kbd> ouvre **SOUNDS**, une liste façon iPod classic dans la couleur de la piste : 7 lignes visibles sur les 16 de la page, numérotées dans la catégorie, qui suivent le son courant. Le son courant est sur une bande ombrée avec un **>**, un favori porte un point rose, une barre de défilement court à droite, une place vide affiche **--**. Les touches choisissent, <kbd>PRESETS</kbd> fait défiler ; un KNOB tourné garde la liste ouverte ; KNOB 1 **CAT** la catégorie, 2 **PAGE**, 3 **MOVE** (pour ranger vos FAVS), 4 **FAV** ajoute ou retire le son des favoris.

Les nappes sont rangées en trois catégories de 32 :

| Catégorie | Origine | À savoir |
|---|---|---|
| **PADS HISTO** | les voix d'usine Yamaha (ROM du DX7, cartouches VRC) | STRINGS 1, SYN-ORCH (Queen), VOICES… |
| **PADS LIBRES** | la compilation SynprezFM livrée avec Dexed (GPL-3.0) | les plus sûres à redistribuer |
| **PADS HOMMAGES** | des hommages de la communauté (Eno, Vangelis, Jarre…) | auteurs inconnus ; ce ne sont pas les patches des artistes |

<b class="st ok">DISPONIBLE</b> Une 4e banque, **KEYS DX7**, ajoute 32 claviers : pianos (1–8), pianos électriques (9–20), clavinets et clavecin (21–24), orgues (25–29), mallets (30–32). Elle vient aussi de SynprezFM (Dexed, GPL-3.0) : PTCH 131 à 162, banque MIDI 12.

Toutes les nappes ont été jouées et mesurées : un accord tenu 4 s, puis relâché. Chaque nappe a son **trim** pour sonner aussi fort que les autres. La liste complète est en annexe.

**Autres façons de choisir une nappe** : le réglage **SOUND** (<kbd>EDIT</kbd> page **PAD** 1/3, KNOB 1 : P1 à P128) ; en MIDI, **Bank Select 9, 10 ou 11** (12 pour KEYS) puis un Program Change 0–31 sur le canal 2.

## Les réglages FM <b class="st ok">DISPONIBLE</b>

@@PATH EDIT|PAD@@

Les réglages de HALO portent le nom de ce qu'ils font. <kbd>EDIT</kbd> tapé, page **PAD** (1/3 : SOUND, BRIGHT, GRIT, WIDTH) ; son enveloppe sous <kbd>ENV</kbd> (MOTION, VELO) :

| Réglage | Ce qu'il fait |
|---|---|
| SOUND | la voix : F1–F8 (usine), B1–B27 (votre banque), P1–P96 (les nappes LoVE), P97–P128 (les KEYS) |
| BRIGHT | la brillance : le niveau des modulateurs (plus = plus brillant) |
| MOTION | le mouvement : les enveloppes de la voix, plus lentes ou plus vives |
| WIDTH | la largeur : le désaccord entre voix (épaisseur) |
| GRIT | le grain : le feedback de l'opérateur bouclé |
| VELO | la réponse au toucher (vélocité) |

L'algorithme et les rapports des opérateurs viennent de la voix choisie ; ils ne sont plus sur les pages (un projet qui les avait changés les garde).

<kbd>SELECT</kbd> tourné, comme sur DUST : **VOICE** (VOICES : POLY / MONO / LEGATO, GLIDE, MODE, NOTE), **VOICE 2** (TRIM, DETUNE ; le pan est sur <kbd>HOME</kbd>, le mute sur <kbd>GLO</kbd>). Le LFO est sous <kbd>LFO</kbd>.

**Pas de potard mort** : HALO joue les enveloppes de ses opérateurs, donc sur HALO <kbd>ENV</kbd> ouvre sa page **ENV** : **MOTION** (plus lentes ou plus vives) et **VELO** ; **ENV DEST** ne garde que PITCH, et le LFO vers le volume (AMP) est masqué.

## Vos propres voix DX7

Dans l'éditeur web, onglet **FM6 bank** : **Load DX7 voices (.syx)**. Si la banque est vide, les voix vont d'elles-mêmes en B1–B27 (un fichier DX7 en contient 32, la banque 27). **Save the bank to the FM-1** : elles apparaissent dans SOUNDS, catégorie **DX7**, par leur nom.

## Accords, gamme et arpège <b class="st ok">DISPONIBLE</b>

@@PATH SEL|SEL@@

- <kbd>SEL</kbd> tapé, page **SEL** 1/2 : la tonalité (ROOT), la gamme (SCALE : CHROM, MAJ, MIN, DOR, MIX, PENTA, MPENTA, HARM, PHRY, LYD, BLUES…), **KEYS** (KNOB 3) (OFF, SNAP : les fausses notes ramenées dans la gamme, WHITE : les blanches jouent la gamme) et **CHORD** (une touche joue un accord). Page **SEL 2** 2/2 : **PITCH** (transposition), **STRUM** (les notes de l'accord l'une après l'autre, jusqu'à 120 ms ; en dessous de 0, du haut vers le bas) et **SMOOTH** (conduite des voix : l'accord suivant bouge le moins possible).
- <kbd>SEL</kbd> tenu : les accords sur les touches blanches, les **CHORD+** (7e, sus4, 9e, renversement…) sur les noires.
- <kbd>ARP</kbd> tapé, page **ARP** 1/2 : 15 modes (UP, DN, UPDN, RND, ORD, REPEAT, CONV, DIVG, PINKY, THUMB, WALK, CHORD…), RATE de 1/4 à 32T, OCT, GATE ; page **ARP 2** 2/2 : SWING, PROB, HOLD, ORDER. Sur PULSE, <kbd>ARP</kbd> ouvre AMP et MIX, <kbd>SEL</kbd> FILTER et HIT (chapitre PULSE).

## Le mode OMNI <b class="st plan">PRÉVU</b>

La piste HALO jouée **comme un Omnichord**. OMNI se met en marche d'un bouton.

| Zone | Rôle |
|---|---|
| **Gauche** (split réglable, F3–C4 par défaut) | les **boutons d'accord** : les blanches sont les degrés I à VII de la gamme, les noires les modificateurs CHORD+ |
| **Droite** | la **harpe** : chaque touche est une corde, les notes de l'accord en montant sur 2 à 3 octaves |

- **CHORD HOLD** : l'accord tient en nappe sous la harpe jusqu'au suivant.
- **CORDES** : RING (la corde garde sa note) ou FOLLOW (elle passe au nouvel accord).
- **STRUM AUTO** : un changement d'accord joue un arpège calé sur le tempo.
- **DISPOSITION** : SPLIT (par défaut) ou FOMNI (noires = accords, blanches = harpe).
- Le même split au MiniLab 3, et la ACID peut **suivre la fondamentale** de l'accord en direct.

## Au MiniLab 3 <b class="st plan">PRÉVU</b>

Page **HALO** : banques FM (ALG, FB, modulateurs, DTUN, choix de la nappe), ENV + FILTRE, ACCORDS (accord, couleur, strum, voicing, arpège), FX. Pads A : 8 accords de la gamme (I à VII + octave) ; pads B : HOLD, couleur triade / 7e / 9e, OMNI. Faders : **ATTAQUE**, **RELÂCHE**, **CUTOFF**, **REVERB**.

# Piste 3 · ACID, la 303 {: .ch-bass }

La piste ACID est **une 303** écrite pour LoVE : monophonique, une note tenue glisse dans la suivante, et les trois boutons qui comptent sont devant.

## Les réglages <b class="st ok">DISPONIBLE</b>

@@PATH EDIT|303@@

<kbd>EDIT</kbd> tapé, pages **303** (1/4 : CUT, RES, ENV, ACCENT), **MORE** (2/4 : WAVE, DRIVE, SLIDE, TRIM), **FILTER** (3/4 : FILTER, TRACK, FM, MUFFLE), **VOICE** (4/4 : SUB, PW, VOICES, NOTE). Son enveloppe sous <kbd>ENV</kbd> : DEC, ACCDEC, SOFT, WIDE. Sur 303 et FILTER, l'écran dessine la courbe du filtre (CUT, RES) ; sur VOICE 2, l'enveloppe (SOFT, DEC).

| Réglage | Ce qu'il fait |
|---|---|
| **CUT** | la fréquence de coupure du filtre |
| **RES** | la résonance : vers le haut, le filtre chante puis crie |
| **ENV** | ENV MOD : combien l'enveloppe ouvre le filtre à chaque note |
| DEC | la durée de cette enveloppe |
| ACCENT | la force de l'accent (les pas accentués ouvrent plus et frappent plus fort) |
| WAVE | **SAW** (dents de scie) ou **SQR** (carré) |
| DRIVE | la saturation après le filtre |
| SLIDE | le temps du glissé entre deux notes liées |
| **FILTER** | page 3/4, KNOB 1 : le caractère du filtre. **PURE** (par défaut) : le filtre 303 propre ; **ANALOG** : la couleur d'un circuit analogique ; **ANALOG+** : plus marquée encore. Gardé avec le son ; dans l'éditeur web, le knob FILTER du son ACID |
| TRACK | le filtre suit le clavier : plus la note est haute, plus il s'ouvre |
| FM | l'oscillateur module la coupure : un grain plus mordant |
| MUFFLE | un écrêtage doux du VCA, qui arrondit et épaissit |
| SUB | un carré une octave en dessous |
| PW | la largeur du carré (s'entend avec WAVE SQR) |
| VOICES · NOTE | le mode de voix et la priorité des notes |
| ACCDEC | la durée (decay) des notes accentuées |
| SOFT | une attaque douce pour les notes sans accent |
| WIDE | la plage de DEC : **303** (celle d'origine) ou **WIDE** (de 30 ms à 3 s) |
| TRIM | le niveau de la piste |

**Pas de potard mort** : la 303 a sa propre enveloppe, donc sur ACID <kbd>ENV</kbd> ouvre sa page **ENV** : DEC, ACCDEC, SOFT, WIDE (la profondeur, ENV, reste sur la page 303). Les réglages de voix qui n'agissent pas sur la 303 ne sont pas sur ses pages : le LFO vers la hauteur et le volume, GLIDE et MODE (le glissé, c'est SLIDE), DETUNE ; PAN est sur HOME, MUTE sur GLO. Dans **LFO DEST**, la 4e case est vide sur ACID.

Les sons d'usine de la piste : **ACID 303**, **ACID SQR**, **DEEP 303**, **SCREAM 303**.

## Écrire une ligne acid

- **Accent** et **slide** se posent par note, dans le piano roll (<kbd>SEQ</kbd> tapé : NOTES ; <kbd>OCT+</kbd> tenu ouvre la fiche de la note : SLIDE, NUDGE, FILL…) ou dans l'éditeur web (cases ACCENT et SLIDE).
- Deux notes qui se chevauchent glissent l'une dans l'autre (mode LEGATO, automatique sur la 303).
- Gardez la gamme du projet (<kbd>SEL</kbd>) : KEYS SNAP ramène les fausses notes.

<div class="tip" markdown="1">
Pour le geste acid classique : RES vers 100, ENV vers 90, CUT bas, puis montez CUT pendant que ça tourne. ACCENT haut + quelques accents sur les contretemps.
</div>

## Le générateur ACID <b class="st plan">PRÉVU</b>

Une ligne 303 de 16 pas dans la gamme du projet, avec portes, accents et slides (d'après TB-3PO). Réglages : densité, slide %, accent %, étendue d'octaves. Elle peut **éviter ou doubler le kick**, reprendre les accents de la batterie, jouer la fondamentale de l'accord du HALO. Voir le chapitre *Les générateurs*.

## Au MiniLab 3 <b class="st plan">PRÉVU</b>

Page **ACID** : banques 303 (CUTOFF, RESO, ENV MOD, DECAY, ACCENT, onde, drive, accord), GÉNÉRATEUR, FX. Pads A : 8 notes de la gamme ; pads B : ACCENT, SLIDE, OCT−, OCT+ et 4 gestes du générateur. **Les 4 faders deviennent les 4 boutons de la 303** : CUTOFF, RESO, ENV MOD, DECAY.

# Piste 4 · PULSE, la batterie {: .ch-drums }

La piste PULSE joue le moteur **LXR-02** (Sonic Potions, porté sur la FM-1 par Tack) : une batterie de synthèse, 16 sons, et pour chacun sa propre forme, comme une piste Elektron.

## Les 16 sons <b class="st ok">DISPONIBLE</b>

Un son par touche blanche, dans cet ordre :

<div class="drumgrid">
<span>1 KICK</span><span>2 KICK 2</span><span>3 SNARE</span><span>4 CLAP</span>
<span>5 HAT</span><span>6 OPEN HAT</span><span>7 PEDAL</span><span>8 RIM</span>
<span>9 SNARE 2</span><span>10 LOW TOM</span><span>11 HI TOM</span><span>12 CRASH</span>
<span>13 RIDE</span><span>14 SHAKER</span><span>15 CONGA</span><span>16 COWBELL</span>
</div>

Un charley fermé ou pédale coupe le charley ouvert. Les sons d'un même moteur LXR jouent une frappe à la fois (comme un vrai charley).

## Les kits

Comme un Drum Rack, PULSE a **cinq kits** : **INIT** et vos **KIT 1 à KIT 4**. Page **KIT**, KNOB 1 passe de l'un à l'autre (INIT, KIT 1… KIT 4).

| Kit | |
|---|---|
| **INIT** | le kit de base de LoVE (ses 16 moteurs LXR). Il ne change jamais : c'est toujours le même point de départ |
| **KIT 1 à KIT 4** | vos kits, chacun une copie de l'INIT que vous sculptez case par case (moteur ou sample) |
| **USR** | vos cases de samples jouées comme un kit (16 pads) |

**Sculpter sans perdre l'INIT** : si vous touchez une case alors que l'INIT joue, LoVE copie l'INIT dans le premier KIT encore vierge, y fait la modification et passe dessus ; l'écran affiche **KIT 2 · FROM INIT** (par exemple). Les quatre déjà pris : **INIT EDITED: 4 KITS USED**, rien ne change. Sur un KIT, chaque réglage est gardé dans ce kit.

Les kits sont **gardés avec le projet** ; **NEW** les garde aussi (un nouveau projet repart sur l'INIT, vos kits restent là). Un projet d'avant la 0.9 B5.20 dont la batterie avait été modifiée s'ouvre sur **KIT 1**, qui reprend ses sons. Le **PAN**, le **CHOKE** et la **VELO** de chaque son, le niveau, la reverb et le pan de la batterie restent liés à la piste : changer de kit ne les touche pas.

**Un sample dans une case, comme un Drum Rack** <b class="st ok">DISPONIBLE</b> : dans un kit PULSE, chaque case peut jouer un de vos samples au lieu d'un moteur LXR. Page **SOURCE**, tournez **MODEL** jusqu'à **SAMPLE** : KNOB 2 **PITCH** (en demi-tons, ±0 : tel qu'enregistré), KNOB 4 **SAMPLE** la case **U1 à U24**. Si la case U est un kit, le son joué est celui de la même touche ; sinon, son seul son. Il garde **TONE** et **DRIVE** (page FILTER), **LOFI** (page AMP), **DECAY** (page SOUND et vue ENVELOPES : tout en haut, le sample jusqu'au bout), et PAN, VELO, CHOKE (page MIX). Les autres cases gardent leur moteur : un kick gabber à vous en 1, la caisse LXR en 3. Depuis l'éditeur web, onglet **Kit d'échantillons**, **DANS PULSE** le fait pour tous les pads d'un coup.

## Les pages de la batterie <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span>sur PULSE, <kbd>SEQ</kbd> : <b>GRID → PATTERN</b> ; <kbd>EDIT</kbd> : <b>KIT → SOUND → SOURCE → FILTER → HIT → AMP → MIX</b></p>

<kbd>SELECT</kbd> tourné passe d'une page à l'autre :

| Page | Ce qu'elle règle |
|---|---|
| **GRID** (la grille) | les **touches noires** choisissent le son, les **blanches** sont les 16 pas de la page pour ce son. KNOB 1 SOUND, 2 STEP, 3 **LEVEL** (OFF : pas de frappe, GHOST, SOFT, NORM, HARD), 4 **PROB** par crans (100, 90, 70, 50, 30, 10 %, 1 OF 2, 2 OF 2 : une boucle sur deux) ; <kbd>OCT-</kbd> / <kbd>OCT+</kbd> la page ; <kbd>OCT+</kbd> tenu : la fiche de la frappe (RATCHET, NUDGE, FILL, MOVE, COPY, DELETE) |
| **KIT** | KNOB 1 **KIT** le kit (**INIT**, **KIT 1** à **KIT 4**), 2 **LEVEL** le niveau de la batterie, 3 **REVERB** son envoi, 4 **PAN** |
| **SOUND** | KNOB 1 le son, 2 son TUNE, 3 son **DEC** : sa durée par rapport au kit, de X0.06 à X15 (X1.0 : celle du kit ; 8 crans de plus la doublent, 8 de moins la divisent par deux), 4 son LEVEL (de −12 à +6 dB) |
| **SOURCE** | KNOB 1 **MODEL** le modèle du son : DRUM, SNARE, CLAP, HAT, OPEN HAT, CYMBAL, **SAMPLE** (un de vos samples, ci-dessus) (changer de modèle repart de ses valeurs à lui) ; 2 **PITCH** ; 3 **WAVE** l'onde : SINE, TRI, SAW, SQUARE, NOISE, PWM ; 4 **RATIO**, qui s'affiche **FM RAT** (DRUM), **COLOUR** (SNARE, CLAP) ou **METAL** (charleys, cymbale) |
| **FILTER** | **TONE** (la coupure), **RESO**, **TYPE** (LP, HP, BP, BP2, NOTCH, PEAK, LP2), **DRIVE** |
| **HIT** | l'attaque : **PUNCH** (l'enveloppe de hauteur), **SWEEP** (la durée de sa descente), **SNAP** (le clic d'attaque), **CLICK** (SNAP, OFFSET ou un transitoire T1, T2…) |
| **AMP** | **ATTACK**, **CURVE** (la forme de la chute, de linéaire à exponentielle), **BEND**, **LOFI** |
| **MIX** | **PAN**, **VELO** (la sensibilité à la vélocité), **CHOKE** (KIT : les charleys comme avant ; A, B, C : les sons d'un même groupe se coupent), **GRIT**, qui s'affiche **FM** (DRUM), **NOISE** (SNARE, CLAP) ou **RING** (charleys, cymbale) |

Sur **FILTER** et **AMP**, l'écran dessine le son choisi : la courbe de son filtre, ou son enveloppe (montée, descente, courbure), en un trait net. Le bas de l'écran nomme la piste et le son (**PULSE SNARE**). Sur PULSE, <kbd>SEL</kbd> n'a pas de page (**NO SEL ON PULSE**). La durée du son (**DEC**) reste sur la page SOUND. Un potard dont le modèle n'a pas l'usage affiche **--** ; sur un kit **USR**, seuls PAN, VELO et CHOKE agissent.

**Les 16 sons d'un coup** <b class="st ok">DISPONIBLE</b> : sur PULSE, deux boutons montrent tout le kit, chacun son domaine.

| Bouton · page | Ce qu'elle montre | KNOB 1 · 2 · 3 · 4 |
|---|---|---|
| <kbd>LFO</kbd> · **FILTERS** | la courbe du filtre du son choisi : TYPE sa forme, TONE la coupure, RESO une bosse à la coupure | SOUND · TONE · RESO · TYPE |
| <kbd>ENV</kbd> · **ENVELOPES** | l'enveloppe du son choisi : la montée (ATTACK), la descente (DECAY), CURVE qui la courbe (<kbd>SELECT</kbd> : la page ENV) | SOUND · ATTACK · DECAY · CURVE |

**Muter un son** : <kbd>GLO</kbd> tapé, page **MUTE** : une touche blanche tapée mute son son ou le rend (allumée = joue). Ou <kbd>EDIT</kbd> tenu + une touche noire : mode **MUTE**, les touches blanches mutent leur son (non sauvegardé).

**Frappe douce ou forte** : <kbd>OCT-</kbd> / <kbd>OCT+</kbd> tenus pendant que vous jouez.

## En MIDI

Canal 4 ou 10. **Menu > MIDI 2**, réglage des notes de batterie : **GM** (36 kick, 38 snare, 42 charley…) ou **PADS** (notes 36 à 51 : les 16 sons dans l'ordre, idéal pour les pads du MiniLab).

## Au MiniLab 3 <b class="st plan">PRÉVU</b>

Page **PULSE** : banques KIT (kit, accord, decay, niveau), SON FRAPPÉ (les réglages LXR du dernier son joué, façon Elektron), FX. Les pads jouent les 16 sons ; en mode **STEPS**, ils sont les 16 pas du son choisi. Les faders deviennent un mixage du kit par familles : **KICKS**, **SNARES + CLAP**, **HATS + CYMBALES**, **PERCUS**.

# Le séquenceur {: .ch-love }

Le séquenceur de SLOOP 3, entier : **8 patterns par piste**, jusqu'à **128 pas**, chaque pattern avec son propre son.

## Écrire

@@PATH SEQ|NOTES@@

- **Pas à pas** : <kbd>SEQ</kbd> tenu, une touche par pas. Un pas tenu : KNOB note, vélocité, ratchet, nudge ; <kbd>PRESETS</kbd> un lock ; <kbd>OCT+</kbd> sa condition, <kbd>OCT-</kbd> l'efface.
- **NOTES**, le piano roll plein écran : <kbd>SEQ</kbd> tapé, page **NOTES** 1/2. Les touches écrivent le pas ; KNOB STEP, NOTE, LEN, FORCE ; <kbd>PRESETS</kbd> le zoom (8, 16, 32, 64 pas) ; <kbd>OCT+</kbd> tenu, la fiche de la note : SLIDE, NUDGE, FILL, MOVE, COPY, DELETE. **Effacer une note** : <kbd>EDIT</kbd> tenu + sa touche (<kbd>EDIT</kbd> tapé seul n'efface plus).
- **PATTERN** : <kbd>SEQ</kbd>, <kbd>SELECT</kbd> un cran, page 2/2 (sur PULSE aussi, après GRID) : LEN (longueur), DIV (vitesse), SWING, GATE.

## Le piano roll de l'éditeur web <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span>éditeur web, onglet <b>Sequencer</b> <i>la touche B passe d'un mode à l'autre</i></p>

Deux modes, comme dans Ableton :

| Mode | Souris |
|---|---|
| **SÉLECTION** | clic sur une note : la sélectionner (<kbd class="ml">Maj</kbd> : ajouter ou retirer) ; la glisser : déplacer la sélection (<kbd class="ml">Alt</kbd> : une copie ; <kbd class="ml">Ctrl</kbd> tenu : hors grille) ; son bord droit : la longueur, son bord gauche : le début ; glisser sur le vide : un cadre ; clic sur le vide : le marqueur d'insertion ; double-clic : ajouter ou enlever une note |
| **DESSIN** | clic : une note ; glisser : des notes peintes le long de la grille ; clic ou glisser sur des notes : elles sont enlevées |

Dans les deux modes, un clic droit sur une note l'enlève.

| Touches | Effet |
|---|---|
| <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | déplacer la sélection |
| <kbd class="ml">Maj</kbd> + <kbd class="ml">←</kbd> <kbd class="ml">→</kbd> | la longueur |
| <kbd class="ml">Maj</kbd> + <kbd class="ml">↑</kbd> <kbd class="ml">↓</kbd> | une octave |
| <kbd class="ml">Ctrl+C</kbd> <kbd class="ml">Ctrl+X</kbd> <kbd class="ml">Ctrl+V</kbd> | copier, couper, coller au marqueur |
| <kbd class="ml">Ctrl+D</kbd> | dupliquer la sélection ; sans sélection, doubler le pattern |
| <kbd class="ml">Ctrl+U</kbd> | quantifier la sélection (toutes les notes si rien n'est sélectionné) |
| <kbd class="ml">Suppr</kbd> · <kbd class="ml">Échap</kbd> | effacer · tout désélectionner |
| <kbd class="ml">Ctrl+Z</kbd> · <kbd class="ml">Ctrl+Y</kbd> | annuler · refaire |

Le menu **gamme** : **auto**, **off**, ou une tonique en majeur ou mineur. Les lignes hors de la gamme sont assombries, celles de la gamme teintées, la tonique marquée, et le nom de la gamme s'affiche en haut à droite du piano roll.

Sous les notes, une bande règle la **vélocité** (glissez les barres). Plus bas, les **locks** de la valeur choisie : glisser pose un lock, un clic droit l'enlève. Tout part vers la FM-1 au fur et à mesure ; <b>↶</b> annule dans l'éditeur, et sur la FM-1 c'est <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd>.

## Enregistrer en jouant

- <kbd>REC</kbd> puis jouez : les notes s'ajoutent à la boucle. **Une note rejouée là où elle est déjà prend sa place** : un accord joué à chaque tour s'écrit une fois.
- Par défaut, l'enregistrement se cale sur les pas (**QUANT ON**). Pour garder vos notes exactement où vous les jouez : <kbd>REC</kbd> armé à l'arrêt (REC READY), KNOB 4 **QUANT OFF**.
- **La prise libre** : sur un projet vide, <kbd>REC</kbd> puis jouez (PLAY FREELY). La prise démarre sur votre première note. Appuyez sur <kbd>REC</kbd> sur le « 1 » après votre dernière mesure : LoVE fait une boucle de 1, 2 ou 4 mesures au tempo que vous avez joué.
- <kbd>REC</kbd> tenu 2 s : la piste est effacée (<kbd>EDIT</kbd> + <kbd>OCT-</kbd> la rend).

## Locks, conditions, ratchets

| Outil | Ce qu'il fait |
|---|---|
| **Lock** | une valeur du son ou du mix fixée pour un pas seulement |
| **Condition** | le pas joue selon une règle : FILL, NO FILL, 1 sur 2 … 4 sur 4, ou une chance de 10 % à 90 % |
| **Ratchet** | le pas répété rapidement (suit le swing) |
| **Nudge** | le pas décalé finement |
| **Accent / Slide** | pour la 303 surtout : plus fort, glissé |

## Lancer des clips <b class="st ok">DISPONIBLE</b>

Un **clip**, c'est **un pattern d'une piste** : chaque piste en a 8. Une **scène**, c'est **la même ligne sur les 4 pistes** (le pattern 3 partout, par exemple). Un clip lancé part **à la mesure suivante**, jamais au milieu d'un temps. **Chaque clip garde son propre son** : il revient quand le clip démarre.

### Sur la FM-1 : l'écran de lancement

<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd> <b>tapé</b>, depuis n'importe quelle page <i>les mains libres ; titre SCENES (ou le nom de la piste) à l'écran. SAVE tenu donne les mêmes touches.</i></p>

<div class="diagram">
<svg viewBox="0 0 640 268" role="img" aria-label="L'écran de lancement de la FM-1 : SAVE tapé, touches 1 à 8 les clips, 9 COPY, 13 à 16 le morceau et la portée">
<rect x="0" y="0" width="640" height="268" rx="10" fill="#1B1B20"/>
<rect x="20" y="16" width="84" height="40" rx="8" fill="#FF4FB0"/>
<text x="62" y="42" text-anchor="middle" class="d-t" style="fill:#0A0A0C">SAVE</text>
<text x="116" y="33" class="d-t" style="fill:#FF4FB0">① TAPEZ SAVE (DE PARTOUT)</text>
<text x="116" y="50" class="d-s">l'écran de lancement reste ouvert (titre SCENES)</text>
<path d="M20 84 v-8 h302 v8" fill="none" stroke="#FF4FB0" stroke-width="2"/>
<text x="172" y="70" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">② PATTERNS 1–8 : LES CLIPS</text>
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
<text x="620" y="256" text-anchor="end" class="d-s2">SCENES : les 4 pistes · CLIPS : la piste choisie</text>
<text x="20" y="202" class="d-s"><tspan style="fill:#fff;font-weight:700">un appui :</tspan> ce pattern part à la mesure suivante (à l'arrêt : tout de suite)</text>
<text x="20" y="218" class="d-s"><tspan style="fill:#fff;font-weight:700">SAVE tenu, plusieurs :</tspan> une chaîne, jouée dans l'ordre</text>
<text x="20" y="234" class="d-s"><tspan style="fill:#fff;font-weight:700">9 COPY puis une touche :</tspan> ce qui joue est copié dans ce pattern</text>
</svg>
<p class="cap">Les touches blanches de la FM-1, écran de lancement ouvert. Un appui long lance, il n'écrase jamais rien.</p>
</div>

| Je veux… | Geste |
|---|---|
| **lancer une scène** (les 4 pistes) | écran de lancement + touche **1–8** (titre **SCENES**, le réglage de départ) |
| **lancer un clip d'une seule piste** | choisir la piste (<kbd>ALGORITHM</kbd>), touche **15 CLIPS** (le titre devient le nom de la piste), puis touche **1–8** |
| **enchaîner des clips** | <kbd>SAVE</kbd> tenu + plusieurs touches 1–8 tapées à la suite : une **chaîne** (CHAIN 1→3→2) |
| **revenir au clip tel que sauvé** | la touche du pattern qui joue |
| **garder ce qui joue dans un clip** | touche **9 COPY** (elle s'allume), puis la touche **1–8** ; un pattern déjà écrit demande **AGAIN** : la touche encore |
| **donner le son de la piste à ses 8 clips** | touche **9 COPY**, puis <kbd>KNOB 1</kbd> tourné à droite |
| **couper une piste** | <kbd>GLO</kbd> tapé, page MUTE : noire **1–4** |
| **jouer le morceau** | touche **13** (LOOP ↔ SONG) ; **14** l'enregistre en direct ; **16 LINES** ouvre les lignes du morceau |

**À l'écran**, tout dans la couleur de la piste : en **CLIPS**, le pattern qui joue est plein ; en **SCENES**, il est encadré et une barrette en bas de chaque case montre les 4 pistes (allumée : elle joue ce pattern ; sombre : elle y a des notes). Celui qui attend la mesure **clignote**. Un pattern écrit est gris, un vide est sombre ; un point marque un pattern qui a un autre son. Sur les touches : celle qui joue clignote, les patterns écrits sont allumés, les vides faibles.

### Dans l'éditeur web : la grille Clips

<p class="path"><span class="pl">Y ALLER</span>éditeur web, onglet <b>LIVE</b>, carte <b>Clips</b></p>

<div class="diagram">
<svg viewBox="0 0 640 276" role="img" aria-label="La grille Clips de l'éditeur web : une colonne par piste, une ligne par pattern, les scènes à droite, les mutes et STOP en bas">
<rect x="0" y="0" width="640" height="276" rx="10" fill="#1B1B20"/>
<text x="99.0" y="28" text-anchor="middle" class="d-t" style="fill:#3D7BFF;font-size:15px">DUST</text>
<text x="213.0" y="28" text-anchor="middle" class="d-t" style="fill:#22D39B;font-size:15px">HALO</text>
<text x="327.0" y="28" text-anchor="middle" class="d-t" style="fill:#FFD21F;font-size:15px">ACID</text>
<text x="441.0" y="28" text-anchor="middle" class="d-t" style="fill:#FF5A36;font-size:15px">PULSE</text>
<text x="552" y="28" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">SCÈNE</text>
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
<rect x="46" y="253" width="14" height="14" rx="3" fill="#3D7BFF"/><text x="66" y="264" class="d-s">joue (la barre : sa boucle)</text>
<rect x="261" y="253" width="14" height="14" rx="3" fill="#34343C" stroke="#FF4FB0" stroke-width="2" stroke-dasharray="3 2"/><text x="281" y="264" class="d-s">attend la mesure, clignote</text>
<rect x="486" y="253" width="14" height="14" rx="3" fill="#26262C" stroke="#55555E"/><text x="506" y="264" class="d-s">vide</text>
</svg>
<p class="cap">La grille Clips (4 lignes sur 8 montrées). Chaque piste a sa couleur.</p>
</div>

| Je veux… | Geste |
|---|---|
| **lancer un clip** | **clic** sur la case (elle clignote jusqu'à la mesure, puis se remplit) |
| **lancer une scène** | **▶ n** au bout de la ligne, ou <kbd class="ml">Maj</kbd> + clic sur un clip de la ligne |
| **couper une piste** · **tout arrêter** | **■** sous la piste · **■ STOP** |
| **copier, coller, dupliquer, effacer** | clic sur le clip (contour blanc), puis <kbd class="ml">Ctrl+C</kbd> · <kbd class="ml">Ctrl+V</kbd> · <kbd class="ml">Ctrl+D</kbd> (vers la case vide en dessous) · <kbd class="ml">Suppr</kbd> ; <kbd class="ml">Entrée</kbd> le lance |
| **tout ça à la souris** | **clic droit** sur un clip : lancer, copier, coller, dupliquer, effacer, éditer dans le séquenceur |
| **choisir le son d'un clip** | **clic droit** > **Son du clip…** : un preset pour ce clip (son nom s'affiche dans la case) |
| **choisir la piste sur la FM-1** | clic sur le nom de la piste |

Copier, coller et dupliquer emportent le son avec les notes. Un clip de PULSE ne se colle que sur PULSE. Au MiniLab 3, le lancement depuis les pads est décrit au chapitre MiniLab (<b class="st plan">PRÉVU</b>).

### Le morceau

**SONG** : <kbd>SAVE</kbd> tapé (le lancement), puis <kbd>SELECT</kbd> un cran. Le morceau s'enregistre en direct (<kbd>SAVE</kbd> tenu + 14 SONG REC) ou s'écrit ligne par ligne (SONG : LINE, PAT, BARS).

<div class="tip" markdown="1">
**Ce qui joue est libre, les 8 patterns sont sûrs.** Ce que vous changez en jouant est gardé par la sauvegarde automatique ; un pattern ne change que quand vous le sauvegardez. Un pattern que vous quittez puis rejouez revient tel qu'il a été sauvegardé. Tant que le pattern qui joue a des changements non sauvegardés, l'écran affiche une étoile après son numéro (**P1\***). Le premier appui qui le quitterait (ou le remettrait comme sauvegardé) affiche seulement **P1 CHANGED: AGAIN TO LEAVE** ; un nouvel appui dans les 3 s part, et les changements sont perdus. Pour les garder, tenez la touche (sauvegarde). <b class="st ok">DISPONIBLE</b>
</div>

# Mixage et effets {: .ch-love }

## La page MIX <b class="st ok">DISPONIBLE</b>

**Les niveaux, c'est <kbd>HOME</kbd>** : l'écran **TRACKS**, KNOB 1 **LEVEL**, 2 **PAN** de la piste choisie (<kbd>ALGORITHM</kbd>).

**Le jeu, c'est <kbd>GLO</kbd>** : tapé, la page **MUTE** 1/5, les mains libres, allumé = joue.

| Touches | Rôle |
|---|---|
| noires 1–4 | mute DUST, HALO, ACID, PULSE |
| noires 5–8 | solo des mêmes pistes |
| blanches 1–16 | mute des 16 sons de PULSE |

<kbd>GLO</kbd> **tenu**, la couche **FILL** : touche 11 FILL tant que tenue, 12 FILL d'une mesure, 16 TAP tempo.

## Les effets de piste et partagés

@@PATH FX|FX@@

<kbd>FX</kbd> tapé, sept pages :

- **FX** 1/7 : les envois de la piste, DST, CHO, DLY, REV ;
- **FILTER** 2/7 : le filtre de la piste, un seul bouton (gauche passe-bas, droite passe-haut) ;
- **SLICER** 3/7 : un hacheur rythmique de 16 pas (GATE ou STUT) ;
- **INSERT** 4/7 (SOFT, HARD, FOLD, FUZZ, CRUSH, PHASER, FLANGER, CHORUS) et **INSERT 2** 5/7, sa balance ;
- **DLY** 6/7 (TIME, FDBK, COLR, MIX) et **REV/CHO** 7/7 (SIZE, DAMP, CRT, CDP), partagés par les pistes.

**Le delay en ping-pong** <b class="st ok">DISPONIBLE</b> : sur **DLY**, tournez TIME au-delà de **1/4.** : les mêmes durées reviennent, cette fois en ping-pong, et l'étiquette devient **PING**. Chaque écho passe d'un côté à l'autre. Redescendez pour revenir au delay normal, la durée est gardée. Éteint dans un nouveau projet et dans les anciens ; gardé avec le projet.

**La reverb** est plus diffuse : le son entre dans un nuage plutôt qu'en échos rapprochés, sans flottement. **La sortie** est 3 dB plus forte qu'avant la 0.9 B5.17 ; baissez un peu le volume au premier essai.

Le bus master est sous <kbd>GLO</kbd> > **MASTER** 3/5 : VINYL, DUCK, FILT, ROLL.

## Les 27 punch-ins <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span><kbd>FX</kbd> <b>tenu</b> <i>+ une touche</i></p>

<kbd>FX</kbd> tenu + une touche : l'effet sur tout le mix tant que la touche est tenue. <kbd>FX</kbd> tenu + <kbd>HOME</kbd> verrouille la couche.

<div class="punch">
<span>1/4</span><span>1/8</span><span>1/16</span><span>1/32</span><span>STUT</span><span>REV</span><span>STOP</span><span>HALF</span><span>LP</span><span>HP</span><span>PHONE</span><span>CRUSH</span><span>ALIAS</span><span>GATE</span><span>ECHO</span><span>WOBBL</span><span>-LOW</span><span>-MID</span><span>-HIGH</span><span>RWND</span><span>OCT+</span><span>FLANG</span><span>PAN</span><span>FREEZ</span><span>8T</span><span>MONO</span><span>FADE</span>
</div>

Dans la couche : KNOB 1 le **filtre DJ** (gauche passe-bas, droite passe-haut), 2 **VINYL**, 3 **DUCK** (pompe sous le kick), 4 le filtre de la piste ; <kbd>SELECT</kbd> le fondu ; <kbd>OCT-</kbd> REV THROW, <kbd>OCT+</kbd> ECHO THROW.

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b>, <kbd>SELECT</kbd> jusqu'à <b>DUCK</b></p>

**DUCK par piste** <b class="st ok">DISPONIBLE</b> : menu > **DUCK** (<kbd>HOME</kbd> tenu). KNOB 1 à 3 règlent combien DUST, HALO et ACID pompent sous le kick (100 % : tout le DUCK, 0 : pas du tout), KNOB 4 **LEN** sa durée : 1/16, 1/8 (comme avant) ou 1/4. Gardé avec le projet.

@@PATH GLO|GLUE@@

**GLUE** <b class="st ok">DISPONIBLE</b> : <kbd>GLO</kbd> > **GLUE** 4/5 (juste après MASTER), un compresseur de bus qui soude les quatre pistes. KNOB 1 **GLUE** : la quantité, de 0 (éteint) à 100. KNOB 2 **TRACK** : la piste à régler (DUST, HALO, ACID ou PULSE). KNOB 3 **GLUED** : IN, la piste passe dans la colle ; OUT, elle n'est pas compressée mais pousse quand même le compresseur (PULSE en OUT fait respirer le reste sans que la batterie s'écrase). KNOB 4 **GR DB** : ce que GLUE et le limiteur retirent, en dB, en direct. Sur la page **TRACKS**, une petite barre GR apparaît dès que la réduction dépasse 0,5 dB. Gardé avec le projet ; un ancien projet s'ouvre avec GLUE éteint.

@@PATH GLO|COLOUR@@

**COLOUR** <b class="st ok">DISPONIBLE</b> : <kbd>GLO</kbd> > **COLOUR** 5/5 (juste après GLUE), la couleur du master. KNOB 1 **TILT** (−100 à +100) : penche le son vers les graves (en dessous de 0) ou vers les aigus (au-dessus). KNOB 2 **LOW** (−100 à +100) : retire ou ajoute du bas. KNOB 3 **DRIVE** (0 à 100) : une saturation sur tout le mix. KNOB 4 **GR DB** : ce que le limiteur retire, en dB, en direct (DRIVE le pousse).

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b>, <kbd>SELECT</kbd> jusqu'à <b>TEXTURE</b></p>

**TEXTURE** (menu, sections **TEXTURE** : SRC, LEVEL, TONE, MOVE ; **TEXTURE 2** : RATE, WHEN, DUCK) : un fond sonore sous le mix.

<div class="tip" markdown="1">
**Sur le petit haut-parleur de la FM-1** : <kbd>HOME</kbd> tenu, <kbd>SELECT</kbd> jusqu'à AUDIO, **SPEAKER LOWCUT ON**. Sans ce réglage, la batterie sonne très faible sur le haut-parleur. Au casque ou sur enceintes, laissez OFF.
</div>

# Projets et sauvegarde {: .ch-love }

- **Un seul projet** vit sur la FM-1, garanti de tenir même plein (4 pistes × 8 patterns de 128 pas, chaque pattern avec son son, ses notes et ses locks, le morceau).
- **Sauvegarde automatique** : à l'arrêt, après 2,5 s sans toucher, au plus toutes les 20 s, en mémoire flash, à l'abri d'une coupure de courant. Elle ne coupe jamais le son.
<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd>, <kbd>SELECT</kbd> deux crans : <b>PROJECT</b> <i>KNOB 1 SAVE, 2 NEW, 3 LOAD</i></p>

- **Sauvegarder à la main** : page **PROJECT**, KNOB 1 **SAVE** ; KNOB 2 **NEW** (un projet vide), KNOB 3 **LOAD** (le projet sauvegardé). NEW et LOAD demandent une confirmation si quelque chose serait perdu. Les raccourcis <kbd>HOME</kbd> tenu + touche n'existent plus.

## Le gestionnaire de projets (éditeur web) <b class="st ok">DISPONIBLE</b>

Vos autres projets vivent **dans l'éditeur web** : une bibliothèque rangée dans le navigateur (nom, date, tempo, aperçu). Un clic **envoie** un projet dans la FM-1 ou **garde** celui qu'elle a. La **sauvegarde complète** emporte le projet, vos sons et vos samples dans un fichier, et la restauration remet tout.

# Le MiniLab 3 {: .ch-love }

Le MiniLab 3 d'Arturia apporte ce qui manque à la FM-1 en live : **8 encodeurs**, **4 faders**, **8 pads** (deux banques A et B), un **encodeur principal** cliquable et un clavier de 25 touches. Il ne reçoit rien de la FM-1 : **tout l'état se lit sur l'écran de la FM-1**.

## Ce qui marche aujourd'hui <b class="st ok">DISPONIBLE</b>

Avec le MIDI de LoVE tel qu'il est, le MiniLab joue déjà toutes les pistes :

- **Le clavier** : réglez son canal sur 1 (DUST), 2 (HALO), 3 (ACID) ou 4 (PULSE) ; ou laissez la FM-1 en MIDI IN **SEL** pour qu'il joue la piste choisie.
- **Les pads** : canal 10, notes **36 à 51**, et la FM-1 en notes de batterie **PADS** (menu > MIDI 2) : les pads jouent les 16 sons dans l'ordre, ou les 16 tranches quand la piste DUST est choisie en SLICE.
- **Les encodeurs et faders** : les CC standard sont compris directement (tableau ci-dessous). Pour tout autre réglage, **MIDI LEARN** : <kbd>GLO</kbd> + F#3, touchez le réglage sur la FM-1, tournez l'encodeur.
- **Les boutons de la FM-1 à distance** : sur le canal REMOTE (menu > MIDI 2), les CC 102 à 115 appuient sur FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT−, OCT+ (64 et plus : appuyé). Un pad en mode CC peut donc lancer <kbd>PLAY</kbd>.
- **Les punch-ins au pad** : sur le canal FX CH, les notes F3 à G5 (53 à 79) jouent les 27 punch-ins comme <kbd>FX</kbd> tenu + une touche.

| CC | Effet sur la piste du canal |
|---|---|
| 1 | modulation : LFO vers la hauteur |
| 5 | glide |
| 7, 11 | niveau |
| 10 | panoramique |
| 64 | sustain |
| 71 | résonance |
| 72, 73, 75 | relâche, attaque, decay |
| 74 | le filtre de piste : 64 ouvert, en dessous coupe-haut, au-dessus coupe-bas (ACID : CUT de la 303) |
| 76 | vitesse du LFO |
| 91, 93, 94 | envoi reverb, chorus, delay |
| 0 + Program Change | le son (banques 9–11 : les nappes DX7 du HALO) |

### La page mixage <b class="st ok">DISPONIBLE</b>

Sans boîtier ni ordinateur, le MiniLab 3 devient la table de mixage des quatre pistes. **Branchement** : la sortie MIDI DIN du MiniLab, par un adaptateur DIN → jack, dans le **MIDI IN** de la FM-1 ; sur la FM-1, MIDI IN autre que **OFF** (TRACKS conseillé). Le canal n'a pas d'importance. **Réglage** : dans MIDI Control Center d'Arturia, un programme utilisateur où chaque contrôle envoie un **CC**, potards en mode **Absolute** ; envoyez-le au MiniLab et choisissez-le.

| Contrôle | CC | DUST · HALO · ACID · PULSE |
|---|---|---|
| Faders 1–4 | 20–23 | le **volume** de chaque piste |
| Potards 1–4 (rangée du haut) | 24–27 | le **coupe-bas** (ACID : la **résonance** de la 303) |
| Potards 5–8 (rangée du bas) | 28–31 | le **coupe-haut** (ACID : le **cutoff** de la 303) |

Coupe-bas : à 0 rien, en montant le grave disparaît. Coupe-haut : à fond rien, en descendant l'aigu disparaît. DUST, HALO et PULSE n'ont qu'un filtre de piste : le dernier potard tourné le commande ; remettez l'autre au repos pour revenir. Sur ACID, cutoff et résonance sont ceux du son (sauvés avec lui). Pas de reprise douce : la valeur saute à la position du potard au premier mouvement.

## Le contrôle façon Push <b class="st plan">PRÉVU</b>

Comme sur un Push d'Ableton, le contrôle s'organise en **5 pages** : **MAIN** pour jouer le morceau, et une page par piste (**DUST, HALO, ACID, PULSE**) pour jouer et sculpter son instrument. Sur chaque page, les encodeurs, les pads, les faders et l'écran de la FM-1 changent de rôle. **Rien ne se maintient** : chaque geste est une bascule. Toutes les affectations seront **modifiables dans l'éditeur web**, et un preset MiniLab 3 (MIDI Control Center) se charge une seule fois.

<div class="diagram">
<svg viewBox="0 0 640 230" role="img" aria-label="Schéma fonctionnel du MiniLab 3 dans LoVE : encodeur principal, 8 encodeurs, 4 faders, 8 pads, clavier">
<rect x="0" y="0" width="640" height="230" rx="10" fill="#1B1B20"/>
<circle cx="60" cy="62" r="30" fill="#34343C" stroke="#FF4FB0" stroke-width="3"/><text x="60" y="112" text-anchor="middle" class="d-s">principal</text>
<text x="60" y="128" text-anchor="middle" class="d-s2">page · banque</text>
<g fill="#34343C" stroke="#CFCFD8" stroke-width="2">
<circle cx="150" cy="42" r="15"/><circle cx="195" cy="42" r="15"/><circle cx="240" cy="42" r="15"/><circle cx="285" cy="42" r="15"/>
<circle cx="150" cy="88" r="15"/><circle cx="195" cy="88" r="15"/><circle cx="240" cy="88" r="15"/><circle cx="285" cy="88" r="15"/>
</g>
<text x="217" y="128" text-anchor="middle" class="d-s">8 encodeurs : la banque affichée</text>
<g fill="#34343C"><rect x="330" y="22" width="10" height="90" rx="3"/><rect x="370" y="22" width="10" height="90" rx="3"/><rect x="410" y="22" width="10" height="90" rx="3"/><rect x="450" y="22" width="10" height="90" rx="3"/></g>
<g fill="#CFCFD8"><rect x="325" y="60" width="20" height="10" rx="2"/><rect x="365" y="45" width="20" height="10" rx="2"/><rect x="405" y="75" width="20" height="10" rx="2"/><rect x="445" y="52" width="20" height="10" rx="2"/></g>
<text x="395" y="128" text-anchor="middle" class="d-s">4 faders : mixage / gestes</text>
<g><rect x="490" y="24" width="30" height="30" rx="4" fill="#3D7BFF"/><rect x="526" y="24" width="30" height="30" rx="4" fill="#22D39B"/><rect x="562" y="24" width="30" height="30" rx="4" fill="#FFD21F"/><rect x="598" y="24" width="30" height="30" rx="4" fill="#FF5A36"/>
<rect x="490" y="62" width="30" height="30" rx="4" fill="#3D7BFF" opacity=".55"/><rect x="526" y="62" width="30" height="30" rx="4" fill="#22D39B" opacity=".55"/><rect x="562" y="62" width="30" height="30" rx="4" fill="#FFD21F" opacity=".55"/><rect x="598" y="62" width="30" height="30" rx="4" fill="#FF5A36" opacity=".55"/></g>
<text x="559" y="112" text-anchor="middle" class="d-s">8 pads</text>
<text x="559" y="128" text-anchor="middle" class="d-s2">JOUER · CLIPS · STEPS</text>
<g fill="#F2F1EC"><rect x="20" y="150" width="600" height="62" rx="4"/></g>
<g fill="#0A0A0C"><rect x="52" y="150" width="14" height="38"/><rect x="88" y="150" width="14" height="38"/><rect x="160" y="150" width="14" height="38"/><rect x="196" y="150" width="14" height="38"/><rect x="232" y="150" width="14" height="38"/><rect x="304" y="150" width="14" height="38"/><rect x="340" y="150" width="14" height="38"/><rect x="412" y="150" width="14" height="38"/><rect x="448" y="150" width="14" height="38"/><rect x="484" y="150" width="14" height="38"/><rect x="556" y="150" width="14" height="38"/><rect x="592" y="150" width="14" height="38"/></g>
<text x="320" y="206" text-anchor="middle" class="d-k">clavier : joue la piste de la page</text>
</svg>
<p class="cap">Schéma fonctionnel, pas à l'échelle.</p>
</div>

### Les gestes globaux

| Geste | Effet, partout pareil |
|---|---|
| <kbd class="ml">Shift</kbd> + tourner le principal | **la page** : MAIN → DUST → HALO → ACID → PULSE. Une page de piste choisit aussi la piste, et le clavier la joue |
| Tourner le principal | **naviguer dans la page** : en CLIPS, faire défiler les lignes de patterns ; en JOUER, changer de banque de paramètres |
| Cliquer le principal | **le mode des pads** : JOUER ↔ CLIPS (et STEPS sur PULSE) |
| <kbd class="ml">Shift</kbd> + clic | parcourir les sons de la piste (la même liste que SOUNDS) |

### La page MAIN

| Commande | Rôle |
|---|---|
| Encodeurs 1–2 | HALO : cutoff, résonance |
| Encodeurs 3–4–5 | ACID : CUTOFF, RESO, ENV MOD |
| Encodeur 6 | filtre DJ master (gauche passe-bas, droite passe-haut) |
| Encodeurs 7–8 | les 2 réglages du dernier punch-in touché |
| Pads A 1–8 (JOUER) | **8 punch-ins** en bascule (STUTTER, TAPE STOP, LP sweep, HP sweep, BEAT REPEAT, REVERSE, GATE, DUB) |
| Pads B 1–4 (JOUER) | mute DUST, HALO, ACID, PULSE |
| Pads B 5–8 (JOUER) | scènes 1–4 en accès direct |
| Faders 1–4 | KICK, PULSE sans le kick, ACID, DUST |
| Clavier | la dernière piste choisie |

### Les pages des pistes

Sur une page de piste, les 8 encodeurs pilotent les 8 paramètres de la **banque** affichée ; tourner le principal passe à la banque suivante. Les détails sont à la fin de chaque chapitre de piste. Les faders :

| Page | Fader 1 | Fader 2 | Fader 3 | Fader 4 |
|---|---|---|---|---|
| MAIN | KICK | PULSE sans kick | ACID | DUST |
| DUST | DÉBUT | LONGUEUR | CUTOFF | NIVEAU |
| HALO | ATTAQUE | RELÂCHE | CUTOFF | REVERB |
| ACID | CUTOFF | RESO | ENV MOD | DECAY |
| PULSE | KICKS | SNARES + CLAP | HATS + CYMB. | PERCUS |

**Reprise douce** : un fader est une position absolue. En changeant de page, LoVE attend que le fader passe par la valeur actuelle avant de la suivre, et l'écran montre la cible tant qu'il ne l'a pas rattrapée. Rien ne saute en live.

### Lancer les clips : la vue Session

En mode **CLIPS**, la **banque A** des pads est une grille **4 pistes × 2 lignes**, et la **banque B** la rangée de commandes. Les pads prennent les couleurs des pistes (preset MiniLab) : bleu, vert, jaune, corail.

| Banque A | DUST | HALO | ACID | PULSE |
|---|---|---|---|---|
| Pads 1–4 | ligne n | ligne n | ligne n | ligne n |
| Pads 5–8 | ligne n+1 | ligne n+1 | ligne n+1 | ligne n+1 |

| Banque B | Rôle |
|---|---|
| Pads 1–4 | une action par piste : **STOP** (à la fin du pattern), **MUTE** ou **SOLO**, selon le pad 8 |
| Pads 5–6 | lancer la **scène** de la ligne n ou n+1 |
| Pad 7 | **STOP TOUT** à la fin du pattern |
| Pad 8 | change le mode des pads 1–4 : STOP → MUTE → SOLO |

**Les gestes sur un clip :**

- **pad d'un pattern plein** : il part au point de lancement (fin du pattern en cours par défaut) ;
- **double tap** : il part **tout de suite**, en gardant la position dans la mesure ;
- **pad du pattern qui joue** : la piste s'arrête au point de lancement ;
- **pad vide, REC armé** : un nouveau pattern s'enregistre dans la case et boucle aussitôt ;
- **tenir un pad et en toucher un autre de la même colonne** : une **chaîne** du premier au second.

**Point de lancement** : fin du pattern (défaut), 1 mesure, 1/2 mesure, 1 temps, immédiat. **Enchaînements** : après N boucles, SUIVANT, PRÉCÉDENT, PREMIER, HASARD, AUTRE ou STOP. **Les touches de la FM-1 en CLIPS** : blanches 1–8 les scènes ; noires : DUPLIQUER, EFFACER, ×2 longueur, GÉNÉRER, MUTER le dernier clip touché.

**L'écran de la FM-1** montre toute la grille 4 × 8 : la case vide est sombre, la pleine atténuée ; celle qui joue est vive avec une barre de progression ; celle en attente clignote ; celle qui enregistre est rouge.

### Les limites du MiniLab 3

- <kbd class="ml">Shift</kbd> + pads 1–8 sont **réservés par Arturia** (arpège, banque, transport, tap) ; Hold et Oct ne se réaffectent pas. LoVE n'utilise aucun geste Shift + pad.
- Pas de boutons de transport : <kbd>PLAY</kbd> et <kbd>REC</kbd> restent sur la FM-1.
- Aucun retour de LED ni d'écran depuis la FM-1.
- LoVE n'occupe qu'un des 5 programmes utilisateur du MiniLab.

# Les générateurs {: .ch-love }

<b class="st plan">PRÉVU</b> Le moteur des générateurs est écrit et testé ; leur page sur la FM-1 reste à faire.

De petits générateurs, **un par piste**, écrivent dans les patterns normaux. Tout ce qu'ils produisent reste donc éditable, annulable et sauvegardé. Ils sont **reliés** : ce que fait l'un guide les autres.

| Piste | Générateur | Réglages |
|---|---|---|
| PULSE | **GRIDS** (la carte X/Y de Mutable Instruments) ou **EUCLIDE** par voix | X, Y, densité kick / snare / hat, CHAOS |
| ACID | **ACID** (façon TB-3PO), dans la gamme du projet | densité, slide %, accent %, octaves |
| HALO | **ACCORDS** : une progression I–VII et un rythme | longueur, couleur (triade / 7e / 9e), rythme |
| DUST | **CHOP** : déclenchements euclidiens et tranches réordonnées | densité, rotation, % de stutter |

**Par piste** : **DÉ** (une nouvelle graine), **MUT** (re-tire environ un quart des pas en gardant les appuis), **EVL** (un MUT automatique toutes les 4, 8 ou 16 boucles), **LOCK** (protège la piste). **Global** : **DENSITÉ** (pousse tous les générateurs) et **CHAOS** (un dé sur toutes les pistes non verrouillées). Chaque action est une étape d'annulation.

**Les liens**, dans l'ordre PULSE → HALO → ACID → DUST :

| Lien | Effet |
|---|---|
| KICK → ACID | la basse évite le kick (−100), l'ignore (0) ou le double (+100) |
| ACCENTS → ACID | les accents de la batterie deviennent ceux de la basse |
| HALO → ACID | la basse joue la fondamentale de l'accord sur les temps forts |
| ÉNERGIE | la densité des charleys pilote le stutter du DUST |

Tout est **déterministe** : la même graine et les mêmes réglages redonnent le même pattern.

## La page Générateurs de l'éditeur web <b class="st ok">DISPONIBLE</b>

En attendant leur page sur la FM-1, les générateurs se pilotent depuis l'éditeur web, onglet **Générateurs**. On part d'un **genre**, qui donne un tempo, une tonalité et un caractère :

| Genre | Style | Tempo et tonalité |
|---|---|---|
| **ÉCLATS** | IDM | 168 BPM, ré dorien |
| **VELOURS** | UK garage 2-step | 132 BPM, fa mineur, swing 55 |
| **ABYSSE** | deep techno / house hypnotique et indus | 124 BPM, sol phrygien |
| **NÉON** | French touch / outrun | 118 BPM, mi mineur |

- **Tonalité** et **gamme** : mineur, dorien, phrygien, majeur, mineur harmonique, lydien.
- **Pas** (16, 32 ou 64), **densité**, et **destination** : le pattern qui joue ou un des patterns 1 à 8.
- **Son tempo et son swing** : cochée, le projet prend ceux du genre.
- **Pistes à cocher** : une piste non cochée garde ses notes, mais elle guide quand même les autres (une basse écrite à la main oriente les accords, par exemple).
- **🎲** : une nouvelle prise, pour tout ou pour une seule piste. Chaque prise a un **numéro** : le même numéro redonne le même résultat.
- **↶ comme avant** : remet les patterns d'avant la génération.

# L'éditeur web {: .ch-love }

Ouvrez l'éditeur (`editor.html`, produit par la compilation) dans Chrome, Edge ou Opera sur ordinateur, branchez la FM-1 en USB, **Connect**.

En haut, une **barre de transport** reste toujours visible : lecture/arrêt, enregistrement, la position, le **BPM** (boutons − et +, glisser ou molette, **TAP**) et la piste en cours. Quand vous bougez un réglage dans l'éditeur, la FM-1 choisit sa piste et ouvre sa page, avec le cadran du potard.

Les onglets, à gauche :

| Onglet | Ce qu'il fait |
|---|---|
| **LIVE** | la FM-1 jouée depuis l'écran : transport, **Clips** (une grille de session : une colonne par piste, un bouton ▶ de scène au bout de chaque ligne, une ligne de ■ pour muter plus STOP, et une barre de progression sur le clip qui joue), MORPH, mixage, punch-ins (LATCH), clavier et pads, master, set list, enregistrement du son en WAV, MIDI LEARN |
| **Sound** | les réglages du son de la piste en potards, entendus tout de suite ; A / B, COPY / PASTE, RANDOM ; garder parmi vos 32 sons |
| **Sequencer** | le piano roll (PULSE : la grille des 16 sons) ; vélocité, longueur, condition, ratchet, ACCENT, SLIDE ; locks ; fichiers MIDI : les boutons d'import et d'export, et le choix du pattern à exporter, sont dans la barre du haut, à côté du pattern et du suivi |
| **Mixer** | les pistes, le delay, la reverb, le chorus, le master |
| **Song** | le morceau ligne par ligne |
| **Library** | vos 32 sons, vos 16 favoris, les sons de la FM-1 |
| **Générateurs** | les générateurs par genre (chapitre *Les générateurs*) <b class="st ok">DISPONIBLE</b> |
| **Samples** | vos cases : envoi, découpe, enregistrement (chapitre DUST) |
| **Kit d'échantillons** | jusqu'à 16 WAV sur les pads, rangés d'après leur nom ; **DANS PULSE** les écrit dans une case U et met chaque pad qui a un son en case **SAMPLE** du kit PULSE (les autres gardent leur moteur) ; **ENVOYER** écrit seulement la case. En bas, **PULSE joue** : les boutons **INIT**, **KIT 1** à **KIT 4** choisissent le kit joué (comme KNOB 1 de la page KIT) ; **Revenir à INIT** remet le KIT choisi à l'INIT (ses cases sont perdues, après confirmation) |
| **Drum kit** | les kits, TUNE et DECAY par pad |
| **FM6 bank** | B1–B27 et vos fichiers .syx (chapitre HALO) |
| **Projects** | le projet, la bibliothèque, la sauvegarde complète |
| **Settings** | les réglages du menu et du MIDI |

**Les clips de LIVE** : leur schéma et tous leurs gestes sont dans *Lancer des clips* (chapitre du séquenceur).

Pendant un envoi, la FM-1 affiche **EDITOR BUSY** et ne sauvegarde pas. Un transfert interrompu est abandonné après 10 s : renvoyez-le.

<b class="st ok">DISPONIBLE</b> L'éditeur web passe sur la charte LoVE : logo LoVE ♥, mêmes couleurs et mêmes noms que l'écran de la FM-1, la piste choisie dans sa couleur, l'accent rose LoVE des deux côtés. La case de note « probabilité / condition » règle la chance ou la condition d'un pas.

# Réglages, MIDI et secours {: .ch-love }

## Le menu

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b> <i>puis SELECT tourné : les sections</i></p>

<kbd>HOME</kbd> tenu 0,7 s : **SCREEN** (KNOB 1 : **KNOB ACCEL**, l'accélération des potards), **LIGHTS**, **AUDIO** (SPEAKER LOWCUT…), **SEQ**, **REC**, **MIDI**, **MIDI 2**, **SYNC**, **DUCK**, **TEXTURE**, **TEXTURE 2**, **SYSTEM** (KNOB 4 : la **VERSION**, par exemple **0.9 B5.28** ; l'éditeur web l'affiche aussi). <kbd>SELECT</kbd> les sections, KNOB 1–4 leurs réglages, <kbd>HOME</kbd> ferme.

## Le MIDI (menu)

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b>, <kbd>SELECT</kbd> jusqu'à <b>MIDI</b></p>

Trois sections du menu : **MIDI** (IN, GOT, OUT, BEND), **MIDI 2** (FX CH, DR MAP, REMOTE, CLOCK), **SYNC** (SYNC, CPU).

Le potard **CPU** de SYNC est toujours affiché, USB branché ou non : la charge **moyenne/pire** depuis l'allumage (par exemple 41/63%). Si une surcharge arrête le second cœur du processeur, LoVE le relance tout seul ; tant qu'il est arrêté, la valeur se termine par **1C** (par exemple 45/80% 1C).

| Réglage | Où | Choix |
|---|---|---|
| MIDI IN | MIDI · K1 | **TRACKS** (canal = piste, défaut), **SEL** (tout va à la piste choisie), OFF |
| SYNC | SYNC · K1 | **INT** (notre tempo) ou **EXT** (l'horloge reçue, USB ou TRS, avec START / STOP) |
| OUT | MIDI · K3 | OFF, **KEYS** (ce que jouent les touches), **SEQ** (le séquenceur aussi) ; DUST HALO ACID sur 1–3, la batterie sur 10 |
| CLOCK | MIDI 2 · K4 | l'horloge en USB (seulement en SYNC INT) |
| DR MAP | MIDI 2 · K2 | les notes de batterie : **GM** ou **PADS** (36–51) |
| REMOTE | MIDI 2 · K3 | le canal des boutons à distance |
| FX CH | MIDI 2 · K1 | le canal des punch-ins |
| BEND | MIDI · K4 | l'ampleur du pitch bend |

La FM-1 est aussi une **carte son USB** (44,1 ou 48 kHz) : enregistrez votre live directement dans l'ordinateur.

## Secours

| Au démarrage, tenir | Effet |
|---|---|
| <kbd>OCT-</kbd> | **RESCUE** : <kbd>PLAY</kbd> démarre sur un projet vide (le vôtre reste intact) ; <kbd>REC</kbd> met la puce en téléchargement USB |
| <kbd>PLAY</kbd> | le menu de **m-bootloader** (BOOT APP, DOWNLOAD MODE, MIDI MODE pour réinstaller) |
| <kbd>OCT-</kbd> + <kbd>OCT+</kbd> | le calibrage des boutons et potards |

Si LoVE redémarre tout seul, **menu > SYNC** affiche le rapport complet jusqu'à l'extinction : notez-le.

## Problèmes connus

- La nappe **SOFT PAD** est presque muette sous un arpège rapide (attaque lente) : prenez une nappe plus nerveuse pour l'arpège.
- En MIDI, il arrive qu'une voix reste allumée après les note-off : CC 123 (ALL NOTES OFF) ou l'arrêt (<kbd>PLAY</kbd>) la coupe.
- Les pages SOURCE, FILTER, HIT, AMP et MIX de la batterie ne sont pas encore dans l'éditeur web.

# Annexe A · Les voix DX7 de la piste HALO {: .ch-pad .annex }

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

Provenance détaillée et sources : `docs/PADS-DX7.md`. LoVE est gratuit et non commercial ; quiconque le redistribuerait commercialement doit retirer les banques HISTO et HOMMAGES (LIBRES et KEYS viennent de SynprezFM, GPL-3.0).

# Annexe B · Trouver un réglage {: .ch-love .annex }

Chaque nom de réglage tel qu'il s'affiche au-dessus d'un potard, de A à Z, avec le bouton qui y mène, la page et sa place (le repère en bas à droite de l'écran), puis le potard : **K1** à **K4** pour <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd>. Quand une page n'existe que sur certaines pistes, elles sont nommées.

@@INDEX@@

# Annexe C · Crédits et licences {: .ch-love .annex }

- **LoVE** : fork modifié de **SLOOP 3** (isod89, GPL-3.0), lui-même héritier de SLOOP 2.8 et de Felucca (Leo Kuroshita, Hügelton Instruments). LoVE est sous **GPL-3.0**, gratuit et non commercial.
- **Batterie** : le moteur **LXR-02** de Sonic Potions, via le portage FM-1 **Tack** (oikoaudio) : GPL-3.0 et licence Sonic Potions, livrées avec LoVE.
- **Générateurs** : idées de X0X-RMX (Grids, TB-3PO), SHIFL, MYCEL-8, ALTER ; la table Grids vient de Mutable Instruments.
- **Nappes DX7** : Yamaha (HISTO), SynprezFM / Dexed (LIBRES), communauté learnfm (HOMMAGES). Voir l'annexe A.
- **m-bootloader**, **M-Flasher**, chaîne pi32v2 : Julius Vitkauskas (MIT).
- **Samples d'usine** : CC0 (VCSL, VSCO-2 CE, Sonic Pi).
- **Polices** : Inter et Barlow Condensed, SIL Open Font License 1.1.

LoVE n'est ni fait, ni soutenu par M-VAVE ou Arturia. Installer un firmware tiers se fait à vos risques.
