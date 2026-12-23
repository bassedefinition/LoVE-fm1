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

Les quatre pistes s'appellent **DUST**, **HALO**, **ACID** et **PULSE**, comme sur l'écran de la FM-1 et dans l'éditeur web (avant la version 0.9, SAMPLE, PAD, BASS et DRUMS). Chaque piste a sa couleur, et ce manuel la reprend : le bleu pour DUST, le violet pour HALO, le magenta pour ACID, le pêche pour PULSE. Le rose LoVE marque ce qui touche tout le morceau (la page MAIN, la marque).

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

<b class="st ok">DISPONIBLE</b> LoVE a son propre démarrage : un écran titre, le cœur brillant en volume (celui des pages) et le mot **LoVE** dessiné, dans les couleurs des quatre pistes. Un bouton, une touche ou un potard interrompt l'animation.

Sur l'écran TRACKS, <kbd>HOME</kbd> tapé encore reste sur TRACKS, les quatre pistes (LEVEL, PAN, LO CUT, HI CUT) : LoVE n'a plus de visualiseur ni de thèmes de couleur. Il reste l'animation de démarrage avec son cœur (depuis la 0.9 B5.74, le cœur n'est plus sur les pages : le son passe avant l'animation). La pile : trois barres, stables sur batterie ; en charge (ordinateur ou chargeur), les barres acquises et la suivante qui clignote.

# Prise en main {: .ch-love }

## La règle d'or : taper ou tenir

Sur la FM-1, chaque bouton a deux vies :

- **tapé**, il ouvre ses **pages** (tapé encore : sa première page ; <kbd>SELECT</kbd> tourné les parcourt ; en bas à droite de l'écran, la page et sa place, par exemple **GLUE 5/9**). Les quatre potards <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd> règlent les quatre valeurs affichées ;
- **tenu**, il ouvre sa **couche** : les 16 touches blanches deviennent 16 cases à l'écran (quatre rangées de quatre) et les potards ses quatre réglages. Couche tenue + <kbd>HOME</kbd> tapé : la couche reste ouverte (**LOCK**), les deux mains libres.

## Les quatre commandes de navigation

| Bouton | Rôle |
|---|---|
| <kbd>ALGORITHM</kbd> (tourné) | choisit la **piste** (1 DUST, 2 HALO, 3 ACID, 4 PULSE). Il s'arrête à la piste 1 et à la piste 4 |
| <kbd>PRESETS</kbd> (tourné) | change le **son** de la piste et ouvre **SOUNDS** (la liste des sons par catégorie), la seule porte vers cette liste |
| <kbd>SELECT</kbd> (tourné) | la page suivante ou précédente du bouton tapé (un bouton = un domaine, chaque page n'a qu'un chemin) |
| <kbd>HOME</kbd> | tapé : l'écran **TRACKS** (les quatre pistes : LEVEL, PAN, LO CUT, HI CUT ; <kbd>SELECT</kbd> le tempo) ; tenu 0,7 s : le menu |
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
<div class="sw sample"><b>DUST</b><i>Bleu · #3D8CFF</i></div>
<div class="sw pad"><b>HALO</b><i>Violet · #7E5CFF</i></div>
<div class="sw bass"><b>ACID</b><i>Magenta · #F046F0</i></div>
<div class="sw drums"><b>PULSE</b><i>Pêche · #FF9A8C</i></div>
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

Sur les pages de réglages, les quatre valeurs sont en haut de l'écran, et **une valeur ne s'affiche jamais deux fois** : le potard que vous tournez passe en blanc, là où il est. Le milieu de l'écran montre ce que fait le son (une courbe de filtre, une enveloppe, un LFO, en un trait de 2 px sur un fond pâle) ; une page sans dessin montre ses quatre potards en faders, avec leurs valeurs (depuis la 0.9 B5.74, à la place du cœur). **Une seule couleur par écran**, celle de la piste : jauges, cadrans et noms des potards la prennent ; les valeurs et les textes prennent une teinte pâle de la piste, et seul le potard que vous tournez passe en blanc.

**Les onglets** : au pied de chaque page de réglages, les pages de son bouton s'alignent en onglets (comme <kbd>GLO</kbd> > **MIX**), celle où vous êtes allumée ; trop nombreux, ils défilent, un repère pâle au bord dit qu'il y en a d'autres. En haut, le nom de la piste et son son remplacent le numéro. **FX** > **PUNCH** et **GLO** > **MUTE** ont les leurs à droite des potards ; NOTES et CLIPS n'en ont pas (pas la place).

Tout est calé sur une même grille : le numéro de la piste est centré dans sa case (la batterie juste dessous), chaque nom de potard est aligné sur sa valeur, et la grille de PULSE est centrée à l'écran.

## Les messages

- **Ce qui vient de changer** (un mode, une valeur, le nom d'un son) s'écrit dans la ligne de titre de la page, soulignée, pendant 1,5 s.
- **Ce qui compte** (une sauvegarde demandée, une confirmation comme AGAIN TO ERASE, un projet reçu de l'éditeur) s'affiche dans un bandeau sombre, souligné de la couleur de la piste ; **une erreur**, souligné de rouge.

## Les écrans prévus <b class="st plan">PRÉVU</b>

Avec le contrôle façon Push (chapitre *Le MiniLab 3*), l'écran devient celui d'un Push :

- **MAIN** : les quatre pistes avec leur son, leur niveau et leur pattern (la colonne qui joue en blanc) ; en bas, les 8 encodeurs du MiniLab, chaque nom dans la couleur de la piste qu'il touche.
- **Page de piste** : le bandeau prend la couleur de la piste ; quatre traits disent la banque de paramètres ; huit cases suivent la disposition des encodeurs.
- **Vue Session** : la grille 4 pistes × 8 lignes. Un cadre blanc montre les deux lignes sous les pads du MiniLab.

# La carte des commandes {: .ch-love }

Ce chapitre dit **quel bouton physique mène à quelle page**. Les chapitres suivants reprennent le chemin en tête de chaque réglage, dans un bandeau **Y ALLER**.

## Lire la carte

- **Un bouton = un domaine** : chaque page n'a qu'un chemin. Un bouton **tapé** rouvre la page où vous l'aviez laissé ; **tapé encore**, il revient à sa **première page**. <kbd>SELECT</kbd> **tourné** avance ou recule d'une page. **Juste après un changement de piste**, le bouton tapé rouvre la même page sur la nouvelle piste (par exemple NOTES reste NOTES).
- **Le repère** : en bas à droite de l'écran, le nom de la page et sa place parmi celles du bouton, par exemple **GLUE 5/9**. Les numéros de cette carte sont les mêmes.
- Une page ne s'affiche que sur les pistes qui l'ont : le **FILTER** d'<kbd>EDIT</kbd> n'existe que sur ACID, et PULSE a ses propres pages sous chaque bouton. Sur ACID et DUST, <kbd>EDIT</kbd> a 4 pages ; sur HALO, 3. La liste des sons (**SOUNDS**) ne s'ouvre que par <kbd>PRESETS</kbd>.
- Sur chaque page, <kbd>KNOB 1</kbd> à <kbd>KNOB 4</kbd> règlent les quatre valeurs affichées en haut de l'écran, de gauche à droite, dans l'ordre de la carte.
- Un bouton **tenu** ouvre sa **couche** (encadré rose sur la carte) : elle dure tant que le bouton est tenu.

## Plonger dans les menus : les réflexes

1. **D'abord la piste.** <kbd>EDIT</kbd>, <kbd>ENV</kbd>, <kbd>LFO</kbd>, <kbd>FX</kbd>, <kbd>SEL</kbd>, <kbd>ARP</kbd> et <kbd>SEQ</kbd> règlent **la piste choisie** : tournez <kbd>ALGORITHM</kbd> avant de plonger. La couleur du titre dit laquelle. <kbd>GLO</kbd> règle tout le morceau, quelle que soit la piste.
2. **Lisez le repère.** En bas à droite : la page et sa place (**GLUE 5/9**). C'est votre profondeur dans le bouton.
3. **Un tap = le retour au début.** Le bouton rouvre la page où vous l'aviez laissé ; tapé encore, sa première page. <kbd>SELECT</kbd> tourné va aux autres.
4. **Tenir = une couche, pour le temps du geste.** Elle disparaît quand vous lâchez. Pour la garder ouverte : tenez, tapez <kbd>HOME</kbd> (**LOCK**) ; n'importe quel autre bouton la referme.
5. **Perdu ? <kbd>HOME</kbd>.** Tapé : l'écran TRACKS, le point de départ. <kbd>SAVE</kbd> tapé : le lancement des clips, d'où que vous soyez. Tenu 0,7 s : le menu de la machine (écran, lumières, audio, enregistrement, MIDI…) ; <kbd>HOME</kbd> le referme.
6. **Rien n'est grave.** <kbd>EDIT</kbd> tenu + <kbd>OCT-</kbd> annule les trois dernières écritures.

<div class="tip" markdown="1">
**Sur PULSE**, chaque bouton a son domaine, sans doublon : <kbd>EDIT</kbd> le son choisi (SOUND → SOURCE → HIT → MIX), <kbd>SEL</kbd> le kit (KIT → KIT 2 : TUNE et DEC de tout le kit), <kbd>LFO</kbd> son filtre (FILTER), <kbd>ARP</kbd> le **ROLL**, <kbd>ENV</kbd> son enveloppe (AMP), <kbd>SEQ</kbd> les notes (GRID → PATTERN → SWING). Les mutes : <kbd>GLO</kbd> tenu, ou <kbd>GLO</kbd> > **MUTE**. Un potard qu'une voix n'a pas affiche **--**.
</div>

## Je veux… : 34 chemins

Les crans de <kbd>SELECT</kbd> se comptent depuis la première page du bouton (le bouton tapé encore y ramène). Fiez-vous au repère, dans la colonne de droite (en bas à droite de l'écran, ou le titre d'une couche).

| Je veux… | Gestes | À l'écran |
|---|---|---|
| Changer de piste | <kbd>ALGORITHM</kbd> tourné | **le nom de la piste, dans sa couleur** |
| Changer de son | <kbd>PRESETS</kbd> tourné (la liste complète s'ouvre) | **SOUNDS** |
| Ouvrir le filtre de la 303 | piste ACID, <kbd>EDIT</kbd> : KNOB 1 CUT, 2 RES, 3 ENV | **303 1/4** |
| Changer le caractère du filtre ACID | piste ACID, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> deux crans, KNOB 1 | **FILTER 3/4** |
| Choisir une nappe HALO par son numéro | piste HALO, <kbd>EDIT</kbd>, KNOB 1 SOUND | **PAD 1/3** |
| Couper un break en tranches | piste DUST, <kbd>EDIT</kbd>, KNOB 1 MODE sur SLICE, KNOB 4 SLICES | **SLICE 1/4** |
| Régler l'enveloppe du son | <kbd>ENV</kbd> : KNOB 1 à 4 ATK DEC SUS REL (sur HALO : MOTION, VELO ; sur ACID : DEC, ACCDEC, SOFT, RANGE) | **ENV** |
| Moduler avec le LFO | <kbd>LFO</kbd> : sa vitesse ; <kbd>SELECT</kbd> deux crans : ses profondeurs | **LFO 1/3 · LFO DEST 3/3** |
| Envoyer la piste en reverb | <kbd>FX</kbd>, <kbd>SELECT</kbd> un cran : KNOB 4 REV (ou <kbd>GLO</kbd> > MIX) | **FX 2/7** |
| Ajouter une saturation à la piste | <kbd>FX</kbd>, <kbd>SELECT</kbd> un cran : KNOB 1 DST ; un insert : trois crans, KNOB 1 TYPE | **FX 2/7 · INSERT 4/7** |
| Hacher la piste en rythme | <kbd>FX</kbd>, <kbd>SELECT</kbd> deux crans | **TRANCE GATE 3/7** |
| Lancer un effet sur tout le mix | <kbd>FX</kbd> tapé, puis une touche, tant qu'elle est tenue | **PUNCH 1/7** |
| Régler le tempo | <kbd>HOME</kbd>, <kbd>SELECT</kbd> tourné ; ou <kbd>GLO</kbd>, <kbd>SELECT</kbd> deux crans : KNOB 1 BPM | **TEMPO 3/9** |
| Muter ou isoler une piste | <kbd>GLO</kbd> tenu : noires 1–4 mute, 5–8 solo | **MUTE** |
| Mixer les quatre pistes | <kbd>GLO</kbd> tapé, <kbd>SELECT</kbd> : la ligne (LEVEL PAN FILTER CHO DLY REV) | **MIX 1/9** |
| Faire pomper sous le kick | <kbd>GLO</kbd>, <kbd>SELECT</kbd> six crans : KNOB 1–3 DUST HALO ACID | **DUCK 7/9** |
| Souder le mix | <kbd>GLO</kbd>, <kbd>SELECT</kbd> quatre crans : KNOB 1 GLUE | **GLUE 5/9** |
| Colorer le master | <kbd>GLO</kbd>, <kbd>SELECT</kbd> cinq crans : TILT, LOW, DRIVE | **COLOUR 6/9** |
| Choisir la gamme et la tonalité | <kbd>SEL</kbd> : KNOB 1 ROOT, 2 SCALE | **SEL 1/2** |
| Jouer des accords d'une touche | <kbd>SEL</kbd> tenu : un accord par touche blanche | **KEY** |
| Lancer un arpège | <kbd>ARP</kbd> : KNOB 1 MODE, 2 RATE | **ARP 1/2** |
| Écrire des notes | <kbd>SEQ</kbd> : le piano roll | **NOTES 1/2** |
| Changer la longueur du pattern | <kbd>SEQ</kbd>, <kbd>SELECT</kbd> un cran : KNOB 1 LEN | **PATTERN 2/2** |
| Programmer la batterie | piste PULSE, <kbd>SEQ</kbd> : noires = le son, blanches = les pas | **GRID** |
| Muter un son de batterie | <kbd>GLO</kbd> tenu : sa touche blanche (allumée = joue) | **MUTE** |
| Sculpter un son de batterie | piste PULSE, <kbd>EDIT</kbd>, <kbd>SELECT</kbd> un cran, puis FILTER, HIT, AMP, MIX | **SOURCE 2/6** |
| Lancer un clip ou une scène | <kbd>SAVE</kbd> tapé : une blanche (4 par piste) lance un clip, une des 4 premières noires une scène | **LAUNCH** |
| Copier un clip | même écran : tenir sa touche, taper celle d'un autre | **DUST 1 → 3** |
| Enregistrer les mouvements d'un potard | <kbd>REC</kbd> + <kbd>PLAY</kbd>, tournez un réglage du son de la piste | **MOTION REC** |
| Sauver le projet | <kbd>SAVE</kbd>, <kbd>SELECT</kbd> deux crans, KNOB 1 | **PROJECT** |
| Caler l'enregistrement sur une grille | <kbd>REC</kbd> à l'arrêt (REC READY) : KNOB 4 QUANT | **QUANT 1/16** |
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

La piste DUST joue **vos sons**, de trois façons, au choix de <kbd>EDIT</kbd> KNOB 1 **MODE** : **SAMPLE**, un sample joué comme un instrument ; **SLICE**, les parties d'un seul sample ou d'un loop, une par touche ; **KIT**, un sample entier par touche, comme un Drum Rack. Le MODE reste quand vous changez de source. L'écran dessine la forme d'onde : la boucle éclairée en SAMPLE, les coupes et la partie jouée en SLICE, les 16 cases et celle jouée en KIT. Choisir un MODE va sur la première de vos cases qui lui convient (un kit pour KIT) et l'écran le dit (**KIT · nom**).

## Le mode SAMPLE <b class="st ok">DISPONIBLE</b>

@@PATH EDIT|SAMPLE@@

<kbd>EDIT</kbd> tapé, page **SAMPLE** (1/4 : MODE, SAMPLE, TUNE, LOOP) puis **TONE** (2/4 : CUT, BITS, DRIVE) :

| Réglage | Ce qu'il fait |
|---|---|
| SAMPLE | le son : un de vos instruments U1–U24 (une case à un sample ou à plusieurs zones de touches ; DUST n'a pas de sons d'usine : case vide **NONE**, silence) |
| TUNE | la hauteur, en demi-tons |
| BITS | la résolution, en bits : de 16 (propre) à 4 (le plus écrasé) ; moins de bits, plus de grain lo-fi |
| LOOP | OFF : le sample une fois ; ON : en boucle tant que la note tient |
| CUT | un filtre passe-bas |
| DRIVE | la saturation |

## Le mode SLICE <b class="st ok">DISPONIBLE</b>

Le SLICE se joue **comme une MPC** :

- les **16 touches blanches** jouent les tranches 1 à 16, et <kbd>OCT+</kbd> donne les 16 suivantes (17 à 32). Les touches noires sont muettes ;
- les **pads d'un contrôleur** (canal 10, notes 36 à 51, les deux banques du MiniLab) jouent les tranches tant que la piste DUST est choisie, et la batterie sinon ;
- pour **répéter une note**, utilisez le **ROLL** : <kbd>ARP</kbd> tenu + une touche.

En MIDI sur le canal 1, la note 60 est la tranche 1. Le séquenceur joue les tranches dans l'ordre que vous écrivez.

@@PATH EDIT|SLICE@@

<kbd>EDIT</kbd> tapé, page **SLICE** (1/4 : MODE, SOURCE, PITCH, SLICES) puis **PLAY** (2/4 : TRIG, BACK, DECAY, TONE) ; **START** (la tranche sur la 1re touche) est sur **VOICE 2**. L'écran dessine la forme d'onde, ses coupes et la tranche jouée.

| Réglage | Ce qu'il fait |
|---|---|
| SOURCE | un son ou un break de vos cases U1–U24 (vide : **NONE**) |
| SLICES | **4, 8, 16, 32** tranches égales, **AUTO** (une par frappe, trouvée pour vous) ou, pour un break envoyé de l'éditeur, ses coupes |
| PITCH | plus vite = plus aigu |
| TRIG | **ONE** la tranche jusqu'au bout ; **GATE** tant que la touche est tenue ; **LOOP** en boucle tant qu'elle est tenue |
| START (VOICE 2) | décale les tranches sur le clavier |
| BACK | à l'envers |
| DECAY | un fondu sur la tranche (127 : aucun) |
| TONE | un filtre doux |

<div class="tip" markdown="1">
Un break d'une mesure envoyé avec son tempo et SLICES 16 : les tranches tombent sur les pas, jouer les 16 dans l'ordre rend la mesure.
</div>

## Le mode KIT <b class="st ok">DISPONIBLE</b>

@@PATH EDIT|KIT@@

Comme un Drum Rack : **un sample entier par touche blanche**. L'écran montre les 16 cases, nommées, et allume celle qui joue. <kbd>EDIT</kbd> tapé, page **KIT** (1/4 : MODE, SOURCE, VOLUME, PITCH) puis **PLAY** (2/4 : PLAY, DECAY, BACK, TONE). VOLUME, PITCH, PLAY et DECAY sont **ceux de la dernière case jouée** : jouez une touche, puis réglez-la.

| Réglage | Ce qu'il fait |
|---|---|
| SOURCE | un kit de vos cases U1–U24 (fait dans l'éditeur web, onglet **Créer un kit** ; vide : **NONE**) |
| VOLUME | le niveau de la case |
| PITCH | sa hauteur, ±24 demi-tons |
| PLAY | **ONE** lu en entier ; **GATE** tant que la touche est tenue ; **LOOP** en boucle tant qu'elle est tenue ; **TOGGLE** un appui lance la boucle, un autre l'arrête |
| DECAY | sa chute (OFF : entière) |
| BACK · TONE | à l'envers, le filtre : pour tout le kit |

Dans l'éditeur web, onglet **Samples** > **KIT**, chaque case d'un kit se nomme et se règle (NAME, PLAY, VOLUME, PITCH, DECAY) et part avec le kit.

## Vos samples : 24 cases <b class="st ok">DISPONIBLE</b>

Le nouveau sampler de LoVE (inspiré de MASIF) remplace les 4 cases de SLOOP par **24 cases de taille libre**, qui se partagent **372 Ko** de mémoire. Chaque sample prend juste la place dont il a besoin : jusqu'à environ 26 s à 22 kHz pour un seul. Un kit de batterie entier tient dans une case.

- Sur la FM-1, chaque case porte **le nom de son sample**.
- Vos 4 anciens samples sont repris tels quels.
- L'éditeur web montre une **carte de la mémoire** avec la place libre, en Ko et en secondes.

## Envoyer un sample ou un break (éditeur web)

Onglet **Samples**, trois onglets comme les trois modes : **SAMPLE**, **KIT**, **SLICE**. Chacun liste vos cases de ce type : **MODIFIER** relit la case depuis la FM-1 pour la retoucher, **JOUER SUR DUST** la met sur la piste dans ce mode, **SUPPRIMER** libère sa place, **+ NOUVEAU** en crée une. En SAMPLE, la **ROOT NOTE** se choisit par son nom de note, ou **DETECT** la trouve (au 1/16 de demi-ton). Pour une nouvelle case, choisissez un fichier audio (ou **● RECORD** depuis l'entrée de l'ordinateur), réglez START et END, écoutez, inversez, bouclez. **RENOMMER** (ou un double-clic sur la case dans « Sur ta FM-1 ») change le nom d'une case sans toucher au son. Un instrument à plusieurs zones (plages de touches) va dans l'onglet SAMPLE. Pour un break, **as a BREAK (slices)** :

- coupez-le en **AUTO** (une tranche par frappe, jusqu'à 8, 12 ou 16), en **GRID** (4, 8 ou 16 tranches égales) ou à la main (double-clic ajoute ou retire une coupe ; **SNAP 1/16** cale les coupes sur les doubles-croches) ;
- dites combien de mesures il dure : le tempo s'affiche ;
- **Send to the FM-1** : le break part dans la case et, si vous laissez les cases cochées, sur la piste DUST (mode SLICE) ou sur **PULSE** comme kit (tranche 1 sur le premier pad, jusqu'à 16), avec le pattern qui le rejoue et son tempo.

## Au MiniLab 3 <b class="st plan">PRÉVU</b>

Page **DUST** : les encodeurs pilotent la banque SON (sample ou tranche, début, longueur, hauteur, cutoff, réso, decay, sens), puis ENV + LFO, puis FX. Les pads jouent les 16 tranches ou notes du sample. Les faders deviennent **DÉBUT**, **LONGUEUR**, **CUTOFF**, **NIVEAU**.

# Piste 2 · HALO, la FM {: .ch-pad }

La piste HALO est une **FM à six opérateurs** (le moteur FM6), compatible avec les voix du DX7. LoVE y ajoute **96 nappes DX7** choisies et équilibrées en volume.

## Les 96 nappes DX7 <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span><kbd>PRESETS</kbd> tourné : <b>SOUNDS</b> <i>la seule porte</i></p>

<kbd>PRESETS</kbd> ouvre **SOUNDS**, une liste façon iPod classic dans la couleur de la piste : 7 lignes visibles sur les 16 de la page, numérotées dans la catégorie, qui suivent le son courant. Le son courant est sur une bande ombrée avec un **>**, un favori porte un point rose, une barre de défilement court à droite, une place vide affiche **--**. <kbd>PRESETS</kbd> choisit et fait défiler ; les touches **jouent** toujours le son choisi pour l'essayer, elles ne changent jamais de son ; un KNOB tourné garde la liste ouverte ; KNOB 1 **CAT** la catégorie, 2 **PAGE**, 3 **MOVE** (pour ranger vos FAVS), 4 **FAV** ajoute ou retire le son des favoris. Sur HALO et ACID, les sons d'usine sont réunis dans **une seule catégorie FACTORY**, rangés par type (basses, claviers, orgues, nappes, plucks, stabs…). **Sur DUST**, SOUNDS liste **vos cases** U1–U24 en trois catégories, **KITS**, **SLICES** et **SAMPLES** (une catégorie vide n'apparaît pas) ; en choisir une met DUST dans le bon MODE. **Sur PULSE**, SOUNDS liste les **9 kits** (INIT, KIT 606… KIT 909, KIT 1… KIT 4).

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

<kbd>SELECT</kbd> tourné, comme sur DUST : **VOICE** (VOICES : POLY / MONO / LEGATO, GLIDE, TYPE, NOTE), **VOICE 2** (TRIM, DETUNE ; le pan est sur <kbd>HOME</kbd>, le mute sur <kbd>GLO</kbd>). Le LFO est sous <kbd>LFO</kbd>.

**Pas de potard mort** : HALO joue les enveloppes de ses opérateurs, donc sur HALO <kbd>ENV</kbd> ouvre sa page **ENV** : **MOTION** (plus lentes ou plus vives) et **VELO** ; **ENV DEST** ne garde que PITCH, et le LFO vers le volume (AMP) est masqué.

## Vos propres voix DX7

<b class="st ok">DISPONIBLE</b> Vous avez **8 banques** de 32 voix (un fichier DX7 entier), chacune avec son nom. Dans l'éditeur web, onglet **FM6 bank** : choisissez la banque (1 à 8), donnez-lui un nom (10 lettres), puis **Load DX7 voices (.syx)**. Si la banque est vide, les 32 voix vont d'elles-mêmes en B1–B32. **Save the bank to the FM-1** : chaque banque apparaît dans SOUNDS comme une catégorie à son nom (sans nom : **DX7**, **DX7 2**…), ses voix par leur nom. La banque 1 est votre ancienne banque ; chaque banque enregistrée prend 8 Ko de la place des samples. PTCH B1–B27 joue les cases de la banque d'où vient le son de la piste (B28–B32 se choisissent dans SOUNDS). Changer de son garde les envois CHO DLY REV du mixer. **HALO factory bank** remplit la banque choisie avec 32 voix nouvelles (basses, cuivres, leads, cloches, cordes pincées, vents ; aucune parmi les 128 de la FM-1, volumes égalisés), à enregistrer ensuite sur la FM-1 : elle apparaît dans SOUNDS sous le nom **HALO**. La bande MOD du MiniLab dose le LFO de la piste (page LFO : RATE, WAVE ; LFO DEST : PITCH pour le vibrato, AMP pour le trémolo, ou les deux) : en bas, aucun LFO ; en haut, tout.

## Accords, gamme et arpège <b class="st ok">DISPONIBLE</b>

@@PATH SEL|SEL@@

- <kbd>SEL</kbd> tapé, page **SEL** 1/2 : la tonalité (ROOT), la gamme (SCALE : CHROM, MAJ, MIN, DOR, MIX, PENTA, MPENTA, HARM, PHRY, LYD, BLUES…), **KEYS** (KNOB 3) (OFF, SNAP : les fausses notes ramenées dans la gamme, WHITE : les blanches jouent la gamme) et **CHORD** (une touche joue un accord). Page **SEL 2** 2/2 : **PITCH** (transposition), **STRUM** (les notes de l'accord l'une après l'autre, jusqu'à 120 ms ; en dessous de 0, du haut vers le bas) et **SMOOTH** (conduite des voix : l'accord suivant bouge le moins possible).
- <kbd>SEL</kbd> tenu : les accords sur les touches blanches, les **CHORD+** (7e, sus4, 9e, renversement…) sur les noires.
- <kbd>ARP</kbd> tapé, page **ARP** 1/2 : 15 modes (UP, DN, UPDN, RND, ORD, REPEAT, CONV, DIVG, PINKY, THUMB, WALK, CHORD…), RATE de 1/4 à 32T, OCT, GATE ; page **ARP 2** 2/2 : SWING, PROB, HOLD, ORDER. Sur PULSE, <kbd>ARP</kbd> ouvre le ROLL, <kbd>SEL</kbd> ouvre le KIT (chapitre PULSE).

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

<kbd>EDIT</kbd> tapé, pages **303** (1/5 : CUT, RES, ENV, ACCENT), **MORE** (2/5 : WAVE, DRIVE, SLIDE, TRIM), **FILTER** (3/5 : FILTER, SAT, TRACK, MUFFLE), **VOICE** (4/5 : SUB, PW, FM, VOICES), **VOICE 2** (5/5 : NOTE). Son enveloppe sous <kbd>ENV</kbd> : DEC, ACCDEC, SOFT, RANGE. Sur 303 et FILTER, l'écran dessine la courbe du filtre (CUT, RES) ; sur ENV, l'enveloppe (SOFT, DEC).

| Réglage | Ce qu'il fait |
|---|---|
| **CUT** | la fréquence de coupure du filtre, de 150 Hz (fermé, sourd) à 5 kHz |
| **RES** | la résonance : vers le haut, le filtre siffle puis chante, sans jamais exploser ; les graves s'amincissent sans disparaître |
| **ENV** | ENV MOD : combien l'enveloppe ouvre le filtre à chaque note |
| DEC | la durée de cette enveloppe |
| ACCENT | la force de l'accent (les pas accentués ouvrent plus et frappent plus fort ; des accents rapprochés montent l'un sur l'autre, le « wow » du 303). Une note jouée à vélocité 127 (clavier, prise, piano roll) est accentuée |
| WAVE | **SAW** (dents de scie), **REESE** (deux dents de scie désaccordées), **808** (un sinus à longue chute, réglée par DEC) ou **SQR** (carré) |
| DRIVE | la saturation après le filtre |
| SLIDE | le temps du glissé entre deux notes liées, régulier en demi-tons, à la montée comme à la descente |
| **FILTER** | page 3/5, KNOB 1 : le caractère du filtre. **DIODE** (par défaut) : les diodes de l'échelle tassent les crêtes fortes, la résonance continue de sonner ; **PURE** : le filtre 303 propre ; **ANALOG** : un écrasement fort. Gardé avec le son ; dans l'éditeur web, le knob FILTER du son ACID. **SAT**, à côté : la saturation du filtre, de 100 % (son grain) à 0 (un son propre, quel que soit le filtre) |
| TRACK | le filtre suit le clavier : plus la note est haute, plus il s'ouvre |
| FM | l'oscillateur module la coupure : un grain plus mordant |
| MUFFLE | un écrêtage doux du VCA, qui arrondit et épaissit |
| SUB | un carré une octave en dessous |
| PW | la largeur du carré (WAVE SQR) ; en REESE, le désaccord |
| VOICES · NOTE | le mode de voix et la priorité des notes |
| ACCDEC | la durée (decay) des notes accentuées |
| SOFT | une attaque douce pour les notes sans accent |
| RANGE | la plage de DEC : **303** (celle d'origine) ou **WIDE** (de 30 ms à 3 s) |
| TRIM | le niveau de la piste |

**Pas de potard mort** : la 303 a sa propre enveloppe, donc sur ACID <kbd>ENV</kbd> ouvre sa page **ENV** : DEC, ACCDEC, SOFT, RANGE (la profondeur, ENV, reste sur la page 303). Les réglages de voix qui n'agissent pas sur la 303 ne sont pas sur ses pages : le LFO vers la hauteur et le volume, GLIDE et TYPE (le glissé, c'est SLIDE), DETUNE ; PAN est sur HOME, MUTE sur GLO. Dans **LFO DEST**, la 4e case est vide sur ACID.

Les sons d'usine de la piste : **ACID 303**, **ACID SQR**, **CLEAN SQR** (un carré propre, sans l'écrasement des diodes), **DEEP 303**, **SCREAM 303**, **808 BASS**, **REESE**.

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

Comme un Drum Rack, PULSE a **neuf kits** : **INIT**, quatre kits d'usine **606**, **707**, **808**, **909**, et vos **KIT 1 à KIT 4**. Page **KIT** (<kbd>SEL</kbd>), KNOB 1 passe de l'un à l'autre (INIT, 606, 707, 808, 909, KIT 1… KIT 4) ; **PRESETS** tourné ouvre depuis n'importe quelle page de PULSE la même liste **SOUNDS** que les autres pistes, avec les 9 kits. PULSE est **tout en synthèse** (les moteurs LXR) : un kit de **samples** se joue sur DUST, en mode **KIT** (chapitre DUST).

| Kit | |
|---|---|
| **INIT** | le kit de base de LoVE (ses 16 moteurs LXR). Il ne change jamais : c'est toujours le même point de départ |
| **606 707 808 909** | le caractère des boîtes à rythmes classiques avec les moteurs de PULSE, réglé son par son : **808** kick long qui gronde, toms chantants, rimshot, maracas, cowbell ; **909** kick qui cogne, caisse claire bruitée, clap brillant, longue crash ; **606** petit kit sec ; **707** serré, kick qui claque, gros clap, tambourin. Depuis la 0.9 B5.54, leurs charleys et cymbales sonnent plus près des machines, et la 808 a son propre clap (quatre mains rapprochées puis une petite salle) et un rimshot qui sonne au lieu de cliquer ; depuis la 0.9 B5.55, les rimshots 707 et 909 sont accordés (un toc, plus un clic) et le clap 909 descend vers 1,5 kHz. Ils ne changent jamais non plus |
| **KIT 1 à KIT 4** | vos kits, chacun une copie de l'INIT que vous sculptez case par case |

**Sculpter sans perdre l'INIT** : si vous touchez une case alors que l'INIT ou un kit d'usine joue, LoVE le copie dans le premier KIT encore vierge, y fait la modification et passe dessus ; l'écran affiche **KIT 2 · FROM INIT** ou **KIT 2 · FROM 808** (par exemple). Les quatre déjà pris : **INIT EDITED: 4 KITS USED**, rien ne change. Sur un KIT, chaque réglage est gardé dans ce kit.

Les kits sont **gardés avec le projet** ; **NEW** les garde aussi (un nouveau projet repart sur l'INIT, vos kits restent là). Un projet d'avant la 0.9 B5.20 dont la batterie avait été modifiée s'ouvre sur **KIT 1**, qui reprend ses sons. Le **PAN**, le **CHOKE** et la **VELO** de chaque son, le niveau, la reverb et le pan de la batterie restent liés à la piste : changer de kit ne les touche pas.

**Et vos samples ?** Depuis la 0.9 B5.51, PULSE ne joue plus de samples : le modèle SAMPLE et les kits USR sont partis, pour que chaque case reste un vrai moteur. Un kit de samples (un kick gabber, vos frappes) va sur **DUST**, mode **KIT** : un sample par touche, chacun avec VOLUME, PITCH, PLAY et DECAY. Dans l'éditeur web, onglet **Créer un kit**, **DANS DUST** l'y met d'un coup. Un ancien projet s'ouvre sans perte de piste : une case SAMPLE reprend le son de sa touche, une batterie sur un kit USR repart sur PULSE.

## Les pages de la batterie <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span>sur PULSE, <kbd>SEQ</kbd> : <b>GRID → PATTERN → SWING</b> ; <kbd>EDIT</kbd> : <b>SOUND → SOURCE → HIT → MIX</b> ; <kbd>SEL</kbd> : <b>KIT → KIT 2</b> ; <kbd>LFO</kbd> FILTER ; <kbd>ENV</kbd> AMP ; <kbd>ARP</kbd> ROLL</p>

<kbd>SELECT</kbd> tourné passe d'une page à l'autre :

| Page | Ce qu'elle règle |
|---|---|
| **GRID** (la grille) | les **touches noires** choisissent le son, les **blanches** sont les 16 pas de la page pour ce son. KNOB 1 SOUND, 2 STEP, 3 **LEVEL** (OFF : pas de frappe, puis 7 crans GHOST, LIGHT, SOFT, MEDIUM, NORM, STRONG, HARD), 4 **PROB** par crans (100, 90, 70, 50, 30, 10 %, 1 OF 2, 2 OF 2 : une boucle sur deux) ; <kbd>OCT-</kbd> / <kbd>OCT+</kbd> la page ; <kbd>OCT+</kbd> tenu : la fiche de la frappe (RATCHET, NUDGE, FILL, MOVE, COPY, DELETE) |
| **KIT** (<kbd>SEL</kbd>) | KNOB 1 **KIT** le kit (**INIT**, **606**, **707**, **808**, **909**, **KIT 1** à **KIT 4**), 2 **LEVEL** le niveau de la batterie, 3 **REVERB** son envoi, 4 **PAN** |
| **KIT 2** (<kbd>SEL</kbd>, 2/2) | **TUNE** et **DEC** de tout le kit : les 16 sons plus aigus ou plus graves, plus courts ou plus longs d'un seul geste |
| **SOUND** | KNOB 1 le son, 2 son TUNE, 3 son **LOFI**, 4 son LEVEL (de −12 à +6 dB) |
| **SOURCE** | KNOB 1 **MODEL** le modèle du son : DRUM, SNARE, CLAP (le clap de LoVE : du bruit filtré, plusieurs frappes rapprochées puis la salle ; il a sa propre voix et sonne en même temps que la caisse claire), HAT, OPEN HAT, CYMBAL, BELL (la cloche de LoVE, une cowbell : deux carrés, une frappe puis la résonance) (changer de modèle repart de ses valeurs à lui) ; 2 **PITCH** ; 3 **WAVE** l'onde : SINE, TRI, SAW, SQUARE, NOISE, PWM ; 4 **RATIO**, qui s'affiche **FM RAT** (DRUM), **COLOUR** (SNARE, CLAP) ou **METAL** (charleys, cymbale) |
| **FILTER** (<kbd>LFO</kbd>) | sa courbe dessinée ; **TONE** (la coupure), **RESO**, **TYPE** (LP, HP, BP, BP2, NOTCH, PEAK, LP2), **DRIVE** |
| **HIT** | l'attaque : **PUNCH** (l'enveloppe de hauteur), **SWEEP** (la durée de sa descente), **SNAP** (le clic d'attaque), **CLICK** (SNAP, OFFSET ou un transitoire T1, T2…) |
| **AMP** (<kbd>ENV</kbd>) | son enveloppe dessinée ; **ATTACK**, **DECAY** (sa durée par rapport au kit, de X0.06 à X15 ; X1.0 : celle du kit ; 8 crans de plus la doublent, 8 de moins la divisent par deux), **CURVE** (la forme de la chute, de linéaire à exponentielle), **BEND** |
| **MIX** | **PAN**, **VELO** (la sensibilité à la vélocité), **CHOKE** (KIT : les charleys comme avant ; A, B, C : les sons d'un même groupe se coupent), **GRIT**, qui s'affiche **FM** (DRUM), **NOISE** (SNARE, CLAP) ou **RING** (charleys, cymbale) |

Sur **FILTER** et **AMP**, l'écran dessine le son choisi : la courbe de son filtre, ou son enveloppe (montée, descente, courbure), en un trait net. Le bas de l'écran nomme la piste et le son (**PULSE SNARE**). Une case garde le nom de son pad (KICK, SNARE…) tant qu'elle joue son modèle d'origine ; changée de MODEL, elle prend le nom de ce qu'elle joue (par exemple **CYMBAL**), au pied de l'écran, sur les pads et au potard SOUND. <kbd>ARP</kbd> ouvre le **ROLL** (<kbd>ARP</kbd> tenu + une touche répète le son ; sa vitesse : <kbd>GLO</kbd> > **MASTER**). Depuis la 0.9 B5.55, la durée du son (**DECAY**) est sur AMP avec son enveloppe, et **LOFI** sur SOUND ; FILTER et AMP suivent le son choisi (KNOB 1 de SOUND ou une touche noire). Un potard dont le modèle n'a pas l'usage affiche **--**.

**Muter un son** : <kbd>GLO</kbd> tenu (ou <kbd>GLO</kbd> > **MUTE**) : une touche blanche mute son son ou le rend (allumée = joue). Ou <kbd>EDIT</kbd> tenu + une touche noire : mode **MUTE**, les touches blanches mutent leur son (non sauvegardé).

**Frappe douce ou forte** : <kbd>OCT-</kbd> / <kbd>OCT+</kbd> tenus pendant que vous jouez.

## En MIDI

Canal 4 ou 10. **Menu > MIDI 2**, réglage des notes de batterie : **GM** (36 kick, 38 snare, 42 charley…) ou **PADS** (notes 36 à 51 : les 16 sons dans l'ordre, idéal pour les pads du MiniLab).

## Au MiniLab 3 <b class="st plan">PRÉVU</b>

Page **PULSE** : banques KIT (kit, accord, decay, niveau), SON FRAPPÉ (les réglages LXR du dernier son joué, façon Elektron), FX. Les pads jouent les 16 sons ; en mode **STEPS**, ils sont les 16 pas du son choisi. Les faders deviennent un mixage du kit par familles : **KICKS**, **SNARES + CLAP**, **HATS + CYMBALES**, **PERCUS**.

# Le séquenceur {: .ch-love }

Le séquenceur de SLOOP 3, entier : **16 patterns par piste**, jusqu'à **128 pas**, chaque pattern avec son propre son.

## Écrire

@@PATH SEQ|NOTES@@

- **Pas à pas** : <kbd>SEQ</kbd> tenu, une touche par pas ; <kbd>SELECT</kbd> passe d'un bloc de 16 pas au suivant (1–16, 17–32… jusqu'à 113–128, selon la longueur ; le titre dit **STEPS 17-32**), comme <kbd>OCT-</kbd> / <kbd>OCT+</kbd>, et sur un synthé les 8 premières touches noires ; les potards gardent ceux de <kbd>SEQ</kbd> (NOTE, QUANT, GATE, STEPS). Un pas tenu : KNOB note, vélocité, ratchet, nudge, et <kbd>SELECT</kbd> le tempo ; <kbd>PRESETS</kbd> un lock ; <kbd>OCT+</kbd> sa condition, <kbd>OCT-</kbd> l'efface.
- **NOTES**, le piano roll plein écran : <kbd>SEQ</kbd> tapé, page **NOTES** 1/2. Les touches écrivent le pas ; KNOB STEP, NOTE, LEN, FORCE ; <kbd>PRESETS</kbd> le zoom (8, 16, 32, 64 pas) ; <kbd>OCT+</kbd> tenu, la fiche de la note : SLIDE, NUDGE, FILL, MOVE, COPY, DELETE. **Effacer une note** : <kbd>EDIT</kbd> tenu + sa touche (<kbd>EDIT</kbd> tapé seul n'efface plus).
- **PATTERN** : <kbd>SEQ</kbd>, <kbd>SELECT</kbd> un cran, page 2/2 (sur PULSE aussi, après GRID) : LEN (longueur), DIV (vitesse), SWING, GATE. Sur PULSE, un cran de plus : **SWING**, le swing propre de chaque son (KNOB 1 **SOUND**, ou une touche ; KNOB 2 **SWING** : **AUTO** suit celui du pattern, sinon 0 à 100) : un charley qui balance sur un kick droit.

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
- **QUANT**, la grille de la piste : <kbd>REC</kbd> armé à l'arrêt (REC READY), KNOB 4 : **OFF** (exactement comme joué), **1/16** (par défaut), **1/8**, **1/4**, **16T**, **8T**. La prise est gardée telle que jouée ; QUANT la cale à la lecture, vous pouvez donc changer de grille après coup. Gardé avec le projet.
- **MOTION REC** : en enregistrement et en lecture, un réglage du son tourné sur la piste enregistrée (ses pages, et LEVEL, PAN, LO CUT, HI CUT sur <kbd>HOME</kbd>) s'écrit comme un lock sur le pas qui joue : le mouvement est rejoué pas à pas. Le mouvement s'annule en une fois (<kbd>EDIT</kbd> + <kbd>OCT-</kbd>). 32 locks par pattern ; au-delà, **MOTION: LOCKS FULL**. Dans l'éditeur web (**Sequencer**), la liste des locks marque d'un ● chaque réglage enregistré et combien ; pendant l'enregistrement, la bande des locks se met à jour chaque seconde, et se retouche à la souris.
- **La prise libre** : sur un projet vide, <kbd>REC</kbd> puis jouez (PLAY FREELY). La prise démarre sur votre première note. Appuyez sur <kbd>REC</kbd> sur le « 1 » après votre dernière mesure : LoVE fait une boucle de 1, 2 ou 4 mesures au tempo que vous avez joué.
- <kbd>REC</kbd> tenu 2 s : le clip de la piste est effacé (<kbd>EDIT</kbd> + <kbd>OCT-</kbd> le rend).

## Locks, conditions, ratchets

| Outil | Ce qu'il fait |
|---|---|
| **Lock** | une valeur du son ou du mix fixée pour un pas seulement |
| **Condition** | le pas joue selon une règle : FILL, NO FILL, 1 sur 2 … 4 sur 4, ou une chance de 10 % à 90 % |
| **Ratchet** | le pas répété rapidement (suit le swing) |
| **Nudge** | le pas décalé finement |
| **Accent / Slide** | pour la 303 surtout : plus fort, glissé |

## Lancer des clips <b class="st ok">DISPONIBLE</b>

Un **clip**, c'est **un pattern d'une piste** : chaque piste en a 16. Les notes de tous les clips partagent une réserve de **4096 notes** (jusqu'à **128 par clip**) : un clip ne prend que la place de ses notes. Quand il n'y a plus de place pour une copie ou un SIZE ×2, l'écran dit **CLIP MEMORY FULL** : effacez un clip qui ne sert plus. Une **scène**, c'est **la même ligne sur les 4 pistes** (le pattern 3 partout, par exemple). Un clip lancé part **à la mesure suivante**, jamais au milieu d'un temps. **Chaque clip garde son propre son** : il revient quand le clip démarre.

### Sur la FM-1 : l'écran de lancement

<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd> <b>tapé</b>, depuis n'importe quelle page <i>les mains libres ; titre LAUNCH à l'écran. SAVE tenu 1 s, seul : le projet est sauvé.</i></p>

L'écran de lancement est **la grille de l'éditeur** : une colonne par piste (DUST, HALO, ACID, PULSE), une ligne par scène. Le clavier devient cette grille.

<div class="diagram">
<svg viewBox="0 0 640 236" role="img" aria-label="Le clavier de la FM-1 sur l'écran de lancement : 4 touches blanches par piste, ses 4 scènes ; les 4 premières noires, les scènes entières">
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
<text x="20" y="182" class="d-s" style="fill:#3A3A42">touches blanches 1–4 de chaque piste : ses 4 scènes (la 1re, celle du haut de l'écran)</text>
<text x="20" y="204" class="d-s" style="fill:#3A3A42">noires roses 1–4 : la scène entière, les 4 pistes ; ALGORITHM fait défiler les 16 scènes</text>
</svg>
<p class="cap">Les touches de la FM-1, écran de lancement ouvert. Une touche lance à son relâchement, à la mesure.</p>
</div>

| Je veux… | Geste |
|---|---|
| **lancer un clip** | sa touche blanche, relâchée : il part à la mesure suivante |
| **lancer une scène** (les 4 pistes) | une des 4 premières touches noires : celle de la scène qui joue **brille fort**, celle qui attend la mesure **clignote** |
| **voir les autres scènes** | <kbd>ALGORITHM</kbd> tourné : les 16 scènes défilent, **6 lignes à l'écran** (les 4 du clavier et leurs voisines), un plan des 16 en haut à gauche |
| **un clip neuf** | la touche d'une case vide : un clip neuf, gardé avec le projet |
| **arrêter un clip** | la touche du clip qui joue : il s'arrête à la mesure ; encore : il repart |
| **effacer, allonger, transposer, décaler un clip** | tenir sa touche (ou celle d'une scène) et tourner : KNOB 1 **ERASE** l'efface (case vide), KNOB 2 **SIZE** sa taille ×2 / ÷2, KNOB 3 **PITCH** sa hauteur au demi-ton (pas sur PULSE), KNOB 4 **SHIFT** le décale d'un pas ; un maintien = une annulation (<kbd>EDIT</kbd> + <kbd>OCT-</kbd>) |
| **copier un clip** | tenir sa touche, taper celle d'un autre clip de la même piste (une scène : sur une autre scène) ; sur un clip écrit, **AGAIN: OVER n** : la touche encore |
| **revenir au clip tel qu'au lancement** | tenir sa touche + le fa♯ de droite ; s'il a des changements, **CHANGES LOST** : encore pour confirmer |
| **couper une piste** | <kbd>GLO</kbd> tenu : noire **1–4** |
| **jouer le morceau** | <kbd>SELECT</kbd> à droite : l'écran **SONG**, touche 1 SONG / LOOP, 2 SONG REC |

Un clip quitté garde ses changements. **Noms et couleurs** : chaque scène porte un numéro, une pastille de couleur et un nom (6 lettres), chaque clip son nom dans sa case ; on les donne dans l'éditeur web (ci-dessous), ils restent avec le projet. **À l'écran**, tout dans la couleur de la piste : le clip qui joue est plein, avec sa progression ; celui qui attend la mesure **clignote** ; un clip écrit est allumé, un vide sombre.

### Dans l'éditeur web : la grille Clips

<p class="path"><span class="pl">Y ALLER</span>éditeur web, onglet <b>LIVE</b>, carte <b>Clips</b></p>

<div class="diagram">
<svg viewBox="0 0 640 276" role="img" aria-label="La grille Clips de l'éditeur web : une colonne par piste, une ligne par pattern, les scènes à droite, les mutes et STOP en bas">
<rect x="0" y="0" width="640" height="276" rx="10" fill="#1B1B20"/>
<text x="99.0" y="28" text-anchor="middle" class="d-t" style="fill:#3D8CFF;font-size:15px">DUST</text>
<text x="213.0" y="28" text-anchor="middle" class="d-t" style="fill:#7E5CFF;font-size:15px">HALO</text>
<text x="327.0" y="28" text-anchor="middle" class="d-t" style="fill:#F046F0;font-size:15px">ACID</text>
<text x="441.0" y="28" text-anchor="middle" class="d-t" style="fill:#FF9A8C;font-size:15px">PULSE</text>
<text x="552" y="28" text-anchor="middle" class="d-t" style="fill:#FF4FB0;font-size:15px">SCÈNE</text>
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
<rect x="46" y="253" width="14" height="14" rx="3" fill="#3D8CFF"/><text x="66" y="264" class="d-s">joue (la barre : sa boucle)</text>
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
| **nommer, colorer** | **clic droit** sur le **▶** d'une scène : son nom et sa couleur ; **clic droit** sur un clip > **Nommer…** |
| **choisir le son d'un clip** | **clic droit** > **Son du clip…** : un preset pour ce clip (son nom s'affiche dans la case) |
| **choisir la piste sur la FM-1** | clic sur le nom de la piste |

Copier, coller et dupliquer emportent le son avec les notes. Un clip de PULSE ne se colle que sur PULSE. Au MiniLab 3, le lancement depuis les pads est décrit au chapitre MiniLab (<b class="st plan">PRÉVU</b>).

### Le morceau

**SONG** : <kbd>SAVE</kbd> tapé (le lancement), puis <kbd>SELECT</kbd> un cran. Touche 1 : SONG / LOOP ; touche 2 : **SONG REC**, le morceau s'enregistre en direct. Il s'écrit aussi ligne par ligne (SONG : LINE, PAT, BARS).

<div class="tip" markdown="1">
**Ce qui joue est libre, les 16 patterns sont sûrs.** Ce que vous changez en jouant est gardé par la sauvegarde automatique ; un pattern ne change que quand vous le sauvegardez. Un pattern que vous quittez puis rejouez revient tel qu'il a été sauvegardé. Tant que le pattern qui joue a des changements non sauvegardés, l'écran affiche une étoile après son numéro (**P1\***). Le premier appui qui le quitterait (ou le remettrait comme sauvegardé) affiche seulement **P1 CHANGED: AGAIN TO LEAVE** ; un nouvel appui dans les 3 s part, et les changements sont perdus. Pour les garder, tenez la touche (sauvegarde). <b class="st ok">DISPONIBLE</b>
</div>

# Mixage et effets {: .ch-love }

## La page MIX <b class="st ok">DISPONIBLE</b>

**La piste, c'est <kbd>HOME</kbd>** : l'écran **TRACKS**, KNOB 1 **LEVEL**, 2 **PAN**, 3 **LO CUT**, 4 **HI CUT** de la piste choisie (<kbd>ALGORITHM</kbd>) ; LO CUT est un passe-haut propre à la piste, HI CUT le passe-bas de son filtre : les deux agissent ensemble (au MiniLab, CC 24–27 et 28–31). <kbd>SELECT</kbd> : le tempo.

@@PATH GLO|MIX@@

**Les quatre pistes, c'est <kbd>GLO</kbd>** : tapé, la page **MIX** 1/9, les 4 pistes côte à côte, un fader et un vumètre chacune, un KNOB par piste. <kbd>SELECT</kbd> choisit la ligne réglée : **LEVEL**, **PAN**, **FILTER** (gauche passe-bas, droite passe-haut), **CHO**, **DLY**, **REV**, puis la page suivante.

**Le jeu** : <kbd>GLO</kbd> **tenu**, depuis n'importe quelle page, ou la page **MUTE** 2/9, touches tapées, allumé = joue.

| Touches | Rôle |
|---|---|
| noires 1–4 | mute DUST, HALO, ACID, PULSE |
| noires 5–8 | solo des mêmes pistes |
| blanches 1–16 | mute des 16 sons de PULSE |
| noires 9 · 10 · 11 | FILL tant que tenue · FILL d'une mesure · TAP tempo |

<kbd>GLO</kbd> tenu + <kbd>OCT+</kbd> : **MIDI LEARN**.

## Les effets de piste et partagés

@@PATH FX|FX@@

<kbd>FX</kbd> tapé, sept pages (tapé encore : la page suivante) :

- **PUNCH** 1/7 : les 27 punch-ins sur les touches, sans tenir <kbd>FX</kbd> (ci-dessous) ; KNOB 1 le filtre de la piste, un seul bouton (gauche passe-bas, droite passe-haut) ;
- **FX** 2/7 : la saturation et les envois de la piste, DST, CHO, DLY, REV (aussi sur <kbd>GLO</kbd> > MIX) ;
- **TRANCE GATE** 3/7 : un hacheur rythmique de 16 pas (MODE GATE ou STUT, PAT, RATE, DEPTH) ;
- **INSERT** 4/7 (SOFT, HARD, FOLD, FUZZ, CRUSH, PHASER, FLANGER, CHORUS ; KNOB 2 à 4 DRIVE TONE LEVEL, BITS RATE LPF sur CRUSH, RATE DEPTH FDBK sur les effets qui tournent) et **DRIVE** 5/7 : DST (la même que sur FX) et MIX, la balance de l'insert ;
- **DLY** 6/7 (TIME, FDBK, TONE, MIX) et **REV/CHO** 7/7 (SIZE, DAMP, CHORUS, DEPTH), partagés par les pistes. Le delay retient 0,74 s : une durée plus longue (**1/4** sous 81 BPM, par exemple) sonne à la moitié ou au quart, toujours en mesure.

**Le delay en ping-pong** <b class="st ok">DISPONIBLE</b> : sur **DLY**, tournez TIME au-delà de **1/4.** : les mêmes durées reviennent, cette fois en ping-pong, et l'étiquette devient **PING**. Chaque écho passe d'un côté à l'autre. Redescendez pour revenir au delay normal, la durée est gardée. Éteint dans un nouveau projet et dans les anciens ; gardé avec le projet.

**La reverb** est plus diffuse : le son entre dans un nuage plutôt qu'en échos rapprochés, sans flottement. **La sortie** est 3 dB plus forte qu'avant la 0.9 B5.17 ; baissez un peu le volume au premier essai.

Le bus master est sous <kbd>GLO</kbd> > **MASTER** 4/9, et seulement là : VINYL, DUCK, FILTER (le filtre DJ), ROLL (la vitesse du ROLL).

## Les 27 punch-ins <b class="st ok">DISPONIBLE</b>

<p class="path"><span class="pl">Y ALLER</span><kbd>FX</kbd> <b>tapé</b> : <b>PUNCH</b> <i>puis une touche ; ou FX tenu + une touche</i></p>

<kbd>FX</kbd> tapé ouvre **PUNCH** : une touche tenue joue son effet sur tout le mix, les mains libres. <kbd>FX</kbd> tenu + une touche fait de même depuis n'importe quelle page.

<div class="punch">
<span>1/4</span><span>1/8</span><span>1/16</span><span>1/32</span><span>STUT</span><span>REV</span><span>STOP</span><span>HALF</span><span>LP</span><span>HP</span><span>PHONE</span><span>CRUSH</span><span>ALIAS</span><span>GATE</span><span>ECHO</span><span>WOBBL</span><span>-LOW</span><span>-MID</span><span>-HIGH</span><span>RWND</span><span>OCT+</span><span>FLANG</span><span>PAN</span><span>FREEZ</span><span>8T</span><span>MONO</span><span>FADE</span>
</div>

Dans la couche : KNOB 1 le filtre de la piste (gauche passe-bas, droite passe-haut ; le filtre DJ, le vinyle et le ducking du master : <kbd>GLO</kbd> > **MASTER**) ; <kbd>SELECT</kbd> le fondu ; <kbd>OCT-</kbd> REV THROW, <kbd>OCT+</kbd> ECHO THROW.

@@PATH GLO|DUCK@@

**DUCK par piste** <b class="st ok">DISPONIBLE</b> : <kbd>GLO</kbd> > **DUCK** 7/9. KNOB 1 à 3 règlent combien DUST, HALO et ACID pompent sous le kick (100 % : tout le DUCK, 0 : pas du tout), KNOB 4 **LEN** sa durée : 1/16, 1/8 (comme avant) ou 1/4. Gardé avec le projet.

@@PATH GLO|GLUE@@

**GLUE** <b class="st ok">DISPONIBLE</b> : <kbd>GLO</kbd> > **GLUE** 5/9 (juste après MASTER), un compresseur de bus qui soude les quatre pistes. KNOB 1 **GLUE** : la quantité, de 0 (éteint) à 100. KNOB 2 **TRACK** : la piste à régler (DUST, HALO, ACID ou PULSE). KNOB 3 **GLUED** : IN, la piste passe dans la colle ; OUT, elle n'est pas compressée mais pousse quand même le compresseur (PULSE en OUT fait respirer le reste sans que la batterie s'écrase). KNOB 4 **GR DB** : ce que GLUE et le limiteur retirent, en dB, en direct. Sur la page **TRACKS**, une petite barre GR apparaît dès que la réduction dépasse 0,5 dB. Gardé avec le projet ; un ancien projet s'ouvre avec GLUE éteint.

@@PATH GLO|COLOUR@@

**COLOUR** <b class="st ok">DISPONIBLE</b> : <kbd>GLO</kbd> > **COLOUR** 6/9 (juste après GLUE), la couleur du master. KNOB 1 **TILT** (−100 à +100) : penche le son vers les graves (en dessous de 0) ou vers les aigus (au-dessus). KNOB 2 **LOW** (−100 à +100) : retire ou ajoute du bas. KNOB 3 **DRIVE** (0 à 100) : une saturation sur tout le mix. KNOB 4 **GR DB** : ce que le limiteur retire, en dB, en direct (DRIVE le pousse).

@@PATH GLO|TEXTURE@@

**TEXTURE** : <kbd>GLO</kbd> > **TEXTURE** 8/9 (SRC, LEVEL, TONE, MOVE) et **TEXTURE 2** 9/9 (RATE, WHEN, DUCK) : un fond sonore sous le mix.

<div class="tip" markdown="1">
**Sur le petit haut-parleur de la FM-1** : <kbd>HOME</kbd> tenu, <kbd>SELECT</kbd> jusqu'à AUDIO, **SPEAKER LOWCUT ON**. Sans ce réglage, la batterie sonne très faible sur le haut-parleur. Au casque ou sur enceintes, laissez OFF.
</div>

# Projets et sauvegarde {: .ch-love }

- **Un seul projet** vit sur la FM-1, garanti de tenir même plein (4 pistes × 16 patterns, 4096 notes en tout et jusqu'à 128 par pattern, chaque pattern avec son son, ses notes et ses locks, le morceau).
- **Sauvegarde automatique** : à l'arrêt, après 2,5 s sans toucher, au plus toutes les 20 s, en mémoire flash, à l'abri d'une coupure de courant. Elle ne coupe jamais le son.
- **Le voyant de <kbd>SAVE</kbd> clignote** (une fois par seconde) tant que des changements ne sont pas encore dans la mémoire flash : n'éteignez pas à ce moment-là. Il s'arrête dès que tout est sauvé.
<p class="path"><span class="pl">Y ALLER</span><kbd>SAVE</kbd>, <kbd>SELECT</kbd> deux crans : <b>PROJECT</b> <i>KNOB 1 SAVE, 2 NEW, 3 LOAD</i></p>

- **Sauvegarder à la main** : <kbd>SAVE</kbd> tenu 1 s, seul (tapé, il reste LAUNCH) ; ou page **PROJECT**, KNOB 1 **SAVE** ; KNOB 2 **NEW** (un projet vide), KNOB 3 **LOAD** (le projet sauvegardé). NEW et LOAD demandent une confirmation si quelque chose serait perdu. Les raccourcis <kbd>HOME</kbd> tenu + touche n'existent plus.
- **Un projet écrit par un LoVE plus récent** (après un retour à une version d'avant) n'est pas lu, mais il est gardé : l'écran dit **PROJECT NOT READ: KEPT**, la sauvegarde automatique ne l'écrase pas, et <kbd>SAVE</kbd> tenu demande une deuxième fois (**AGAIN TO SAVE OVER IT**). Remettez la version récente pour le retrouver. Cette protection existe depuis la 0.9 B5.78 : une version d'avant peut encore l'écraser.

## Le gestionnaire de projets (éditeur web) <b class="st ok">DISPONIBLE</b>

Vos autres projets vivent **dans l'éditeur web** : une bibliothèque rangée dans le navigateur (nom, date, tempo, aperçu). Un clic **envoie** un projet dans la FM-1 ou **garde** celui qu'elle a. La **sauvegarde complète** emporte le projet, vos sons, vos samples et vos banques DX7 dans un fichier, et la restauration remet tout.

# Le MiniLab 3 {: .ch-love }

Le MiniLab 3 d'Arturia apporte ce qui manque à la FM-1 en live : **8 encodeurs**, **4 faders**, **8 pads** (deux banques A et B), un **encodeur principal** cliquable et un clavier de 25 touches. Il ne reçoit rien de la FM-1 : **tout l'état se lit sur l'écran de la FM-1**.

## Ce qui marche aujourd'hui <b class="st ok">DISPONIBLE</b>

Avec le MIDI de LoVE tel qu'il est, le MiniLab joue déjà toutes les pistes :

- **Le clavier** : réglez son canal sur 1 (DUST), 2 (HALO), 3 (ACID) ou 4 (PULSE) ; ou laissez la FM-1 en MIDI IN **SEL** pour qu'il joue la piste choisie.
- **Les pads** : canal 10, notes **36 à 51**, et la FM-1 en notes de batterie **PADS** (menu > MIDI 2) : les pads jouent les 16 sons dans l'ordre, ou les 16 tranches quand la piste DUST est choisie en SLICE.
- **Les encodeurs et faders** : les CC standard sont compris directement (tableau ci-dessous). Pour tout autre réglage, **MIDI LEARN** : <kbd>GLO</kbd> tenu + <kbd>OCT+</kbd>, touchez le réglage sur la FM-1, tournez l'encodeur.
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
| 0 + Program Change | le son, parmi ceux de la piste (DUST : vos cases remplies dans l'ordre, programme 0 = la première ; PULSE : ses 9 kits, dans l'ordre de <kbd>PRESETS</kbd> ; banques 9–11 : les nappes DX7 du HALO) |

### La page mixage <b class="st ok">DISPONIBLE</b>

Sans boîtier ni ordinateur, le MiniLab 3 devient la table de mixage des quatre pistes. **Branchement** : la sortie MIDI DIN du MiniLab, par un adaptateur DIN → jack, dans le **MIDI IN** de la FM-1 ; sur la FM-1, MIDI IN autre que **OFF** (TRACKS conseillé). Le canal n'a pas d'importance. **Réglage** : dans MIDI Control Center d'Arturia, un programme utilisateur où chaque contrôle envoie un **CC**, potards en mode **Absolute** ; envoyez-le au MiniLab et choisissez-le.

| Contrôle | CC | DUST · HALO · ACID · PULSE |
|---|---|---|
| Faders 1–4 | 20–23 | le **volume** de chaque piste |
| Potards 1–4 (rangée du haut) | 24–27 | le **coupe-bas** (ACID : la **résonance** de la 303) |
| Potards 5–8 (rangée du bas) | 28–31 | le **coupe-haut** (ACID : le **cutoff** de la 303) |

Coupe-bas : à 0 rien, en montant le grave disparaît. Coupe-haut : à fond rien, en descendant l'aigu disparaît. DUST, HALO et PULSE n'ont qu'un filtre de piste : le dernier potard tourné le commande ; remettez l'autre au repos pour revenir. Sur ACID, cutoff et résonance sont ceux du son (sauvés avec lui). **Reprise douce** : un fader ou un potard n'agit qu'une fois passé par la valeur actuelle de la FM-1 ; rien ne saute en live.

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
<g><rect x="490" y="24" width="30" height="30" rx="4" fill="#3D8CFF"/><rect x="526" y="24" width="30" height="30" rx="4" fill="#7E5CFF"/><rect x="562" y="24" width="30" height="30" rx="4" fill="#F046F0"/><rect x="598" y="24" width="30" height="30" rx="4" fill="#FF9A8C"/>
<rect x="490" y="62" width="30" height="30" rx="4" fill="#3D8CFF" opacity=".55"/><rect x="526" y="62" width="30" height="30" rx="4" fill="#7E5CFF" opacity=".55"/><rect x="562" y="62" width="30" height="30" rx="4" fill="#F046F0" opacity=".55"/><rect x="598" y="62" width="30" height="30" rx="4" fill="#FF9A8C" opacity=".55"/></g>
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

En mode **CLIPS**, la **banque A** des pads est une grille **4 pistes × 2 lignes**, et la **banque B** la rangée de commandes. Les pads prennent les couleurs des pistes (preset MiniLab) : bleu, violet, magenta, pêche.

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

En attendant leur page sur la FM-1, les générateurs se pilotent depuis l'éditeur web, onglet **Générateurs**. On part d'un **genre** (23 au choix), qui donne un tempo, une tonalité et un caractère :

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

- **Tonalité** et **gamme** : mineur, dorien, phrygien, majeur, mineur harmonique, lydien.
- **Pas** (16, 32, 64 ou 128 ; au-delà de 128 notes, les doubles-croches faibles partent, aux mêmes places dans chaque mesure), **densité**, et **destination** : le pattern qui joue ou un des patterns 1 à 16.
- **Son tempo et son swing** : cochée, le projet prend ceux du genre.
- **Pistes à cocher** : une piste non cochée garde ses notes, mais elle guide quand même les autres (une basse écrite à la main oriente les accords, par exemple).
- **🎲 GÉNÉRER** tire une nouvelle prise, dessinée dans l'éditeur : rien n'est encore envoyé (le 🎲 d'une piste ne refait qu'elle). **▶ ÉCOUTER** la joue ici. **ENVOYER À LA FM-1** écrit les pistes cochées, telles que dessinées ; les autres restent comme elles sont. **VARIATION** : combien les mesures s'écartent de la première ; **GROOVE** : le jeu du genre (caisse claire en retard, accords grattés, accents), jamais de placement au hasard. Chaque prise a un **numéro** : le même numéro redonne le même résultat.
- **Ce qui reste, ce qui bouge** : le genre fixe l'identité (le kick, le contretemps, la couleur des accords) ; chaque prise change le motif ; chaque mesure varie selon sa place dans la phrase : le kick bouge peu, la caisse claire du contretemps jamais, les charleys et les percussions beaucoup, et la variation tombe en fin de phrase. Les **fills** (11 sortes) changent d'une prise à l'autre : un petit en mesure 4, un grand en mesure 8. Les **accords** s'enchaînent : la voix du haut bouge, les notes communes restent tenues, certains changements arrivent en avance (la basse suit), retard 4-3 et retour en fin de phrase.
- **Section** : **MAIN** (la prise telle quelle), **INTRO** (kick et charleys d'abord, la basse à mi-chemin, les caisses claires à la fin), **MONTÉE** (roulement de caisse claire qui accélère, kick et basse coupés sur la dernière mesure), **DROP** (plus dense, crash sur le 1), **BREAK** (sans kick, basse tenue, accords devant), **OUTRO** (l'intro à l'envers). La même prise, mise en forme pour sa place dans le morceau.
- **↶ comme avant** : remet les patterns d'avant l'envoi.

# L'éditeur web {: .ch-love }

Ouvrez l'éditeur (`editor.html`, produit par la compilation) dans Chrome, Edge ou Opera sur ordinateur, branchez la FM-1 en USB, **Connect**.

En haut, une **barre de transport** reste toujours visible : lecture/arrêt, enregistrement, la position, le **BPM** (boutons − et +, glisser ou molette, **TAP**) et la piste en cours. Quand vous bougez un réglage dans l'éditeur, la FM-1 choisit sa piste et ouvre sa page, avec le cadran du potard.

Les onglets, à gauche :

| Onglet | Ce qu'il fait |
|---|---|
| **LIVE** | la FM-1 jouée depuis l'écran : transport, **Clips** (une grille de session : une colonne par piste, un bouton ▶ de scène au bout de chaque ligne, une ligne de ■ pour muter plus STOP, et une barre de progression sur le clip qui joue), MORPH, mixage, punch-ins (LATCH), clavier et pads, master, **Glue · Colour · Duck** (les pages GLUE, COLOUR et DUCK de <kbd>GLO</kbd>), set list, enregistrement du son en WAV, MIDI LEARN |
| **Sound** | les réglages du son de la piste en potards, entendus tout de suite, nommés comme à l'écran (ACID : WAVE SAW, REESE, 808, SQR ; PW devient DETUNE en REESE) ; le **TRANCE GATE** dessiné, ses 16 motifs (un clic en choisit un) ; A / B, COPY / PASTE, RANDOM ; garder parmi vos 32 sons |
| **Sequencer** | le piano roll (PULSE : la grille des 16 sons) ; vélocité, longueur, condition, ratchet, ACCENT, SLIDE ; locks (ceux de MOTION REC compris, marqués ●) ; fichiers MIDI : les boutons d'import et d'export, et le choix du pattern à exporter, sont dans la barre du haut, à côté du pattern et du suivi ; l'import dit ce qu'il a dû couper |
| **Mixer** | les pistes, le delay, la reverb, le chorus, le master |
| **Song** | le morceau ligne par ligne |
| **Library** | vos 32 sons, vos 16 favoris, les sons de la FM-1 |
| **Générateurs** | les générateurs par genre (chapitre *Les générateurs*) <b class="st ok">DISPONIBLE</b> |
| **Samples** | vos cases, en trois onglets SAMPLE, KIT, SLICE : modifier, jouer sur DUST, supprimer, envoi, découpe, enregistrement (chapitre DUST) |
| **Créer un kit** | jusqu'à 16 WAV sur les pads, rangés d'après leur nom ; **DANS DUST** les écrit dans une case U et DUST les joue en **KIT** (pad 1 = case 1, la touche blanche la plus grave ; chaque case se règle ensuite sur la FM-1 : VOLUME, PITCH, PLAY, DECAY) ; **ENVOYER** écrit seulement la case. En bas, **PULSE joue** : les boutons **INIT**, **606**, **707**, **808**, **909**, **KIT 1** à **KIT 4** choisissent le kit de PULSE (comme KNOB 1 de la page KIT) ; **Revenir à INIT** remet le KIT choisi à l'INIT (ses cases sont perdues, après confirmation) |
| **Drum kit** | les kits, TUNE et DECAY par pad |
| **FM6 bank** | vos 8 banques DX7 nommées, B1–B32, vos fichiers .syx (chapitre HALO) |
| **Projects** | le projet, la bibliothèque, la sauvegarde complète |
| **Settings** | les réglages du menu et du MIDI |

**Les clips de LIVE** : leur schéma et tous leurs gestes sont dans *Lancer des clips* (chapitre du séquenceur).

Pendant un envoi, la FM-1 affiche **EDITOR BUSY** et ne sauvegarde pas. Un transfert interrompu est abandonné après 10 s : renvoyez-le. Avant de remplacer un son, une case ou une banque déjà pris, l'éditeur demande. Si le câble se débranche, la page se reconnecte quand il revient.

<b class="st ok">DISPONIBLE</b> L'éditeur web passe sur la charte LoVE : le logo de l'allumage (le cœur et le titre LoVE en pixel art, aussi en icône d'onglet), mêmes couleurs et mêmes noms que l'écran de la FM-1, la piste choisie dans sa couleur, l'accent rose LoVE des deux côtés. La case de note « probabilité / condition » règle la chance ou la condition d'un pas.

# Réglages, MIDI et secours {: .ch-love }

## Le menu

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b> <i>puis SELECT tourné : les sections</i></p>

<kbd>HOME</kbd> tenu 0,7 s, huit sections (rangées depuis la 0.9 B5.75) : <kbd>SELECT</kbd> les sections, KNOB 1–4 leurs réglages, <kbd>HOME</kbd> ferme.

| Section | KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 |
|---|---|---|---|---|
| **PANEL** | LIGHTS | KEYS | NOTES | KNOB ACCEL (l'accélération des potards) |
| **AUDIO** | SPEAKER LOWCUT | USB AUDIO | USB RATE | FILTER RESO |
| **REC** | TRACK | START | DRUM PREVIEW | |
| **MIDI** | IN | GOT | OUT | BEND |
| **MIDI 2** | FX CH | DR MAP | REMOTE | LEARN CLEAR |
| **SYNC** | SYNC | CLOCK OUT | | |
| **LOAD** | 2ND CORE | | | |
| **SYSTEM** | VERSION (par exemple **0.9 B5.78** ; l'éditeur web l'affiche aussi) | HARDWARE CALIBRATION | | |

**LOAD** montre où part le temps du processeur, une barre chacun : **DUST**, **HALO**, **ACID**, **PULSE** (le calcul de leurs voix, les deux cœurs ensemble), **MIX FX** (le reste : tranches de piste, effets, master, séquenceur), puis **CORE 1** (la charge **moyenne/pire** depuis l'allumage, par exemple 71/93%) et **CORE 2**. Le trait sur les barres des cœurs marque 85 % : au-delà, LoVE coupe des voix pour ne pas craquer. Si une surcharge arrête le second cœur, LoVE le relance tout seul ; tant qu'il est arrêté, CORE 2 affiche **OFF**. La mesure ne coûte presque rien (une lecture d'horloge par voix).

## Le MIDI (menu)

<p class="path"><span class="pl">Y ALLER</span><kbd>HOME</kbd> <b>tenu 0,7 s</b>, <kbd>SELECT</kbd> jusqu'à <b>MIDI</b></p>

Trois sections du menu : **MIDI** (IN, GOT, OUT, BEND), **MIDI 2** (FX CH, DR MAP, REMOTE, LEARN CLEAR), **SYNC** (SYNC, CLOCK OUT). La charge du processeur est dans **LOAD**.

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

Si LoVE redémarre tout seul, **menu > SYSTEM** affiche le rapport complet jusqu'à l'extinction : notez-le.

## Problèmes connus

- La nappe **SOFT PAD** est presque muette sous un arpège rapide (attaque lente) : prenez une nappe plus nerveuse pour l'arpège.
- En MIDI, il arrive qu'une voix reste allumée après les note-off : CC 123 (ALL NOTES OFF) ou l'arrêt (<kbd>PLAY</kbd>) la coupe.
- Un ancien projet qui jouait un son d'usine de DUST (SUB, KEYS, LOOP, kit OPERA…) s'ouvre en silence sur DUST : mettez-y un de vos samples.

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
- **Samples de test** (hors firmware) : CC0 (VCSL, VSCO-2 CE, Sonic Pi).
- **Polices** : Inter et Barlow Condensed, SIL Open Font License 1.1.

LoVE n'est ni fait, ni soutenu par M-VAVE ou Arturia. Installer un firmware tiers se fait à vos risques.
