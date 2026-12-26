"""LoVE's manual: which FM-1 button opens which page, as fw/main.c has them (GRP_* and the pages' knobs).

One source for both languages: build.py draws from it the map of the buttons (@@MAP@@), the "get there" line at the
head of each menu (@@PATH BUTTON PAGE@@) and the index of the settings (@@INDEX@@). The page names and the knob labels
are the screen's, the same in French and English. When a page moves in the firmware, change it here."""
import html

# a page: (name on screen, [KNOB 1..4 labels], French, English, the tracks it shows on or None for all: as pg_shown(),
# only EDIT's pages and NOTES differ by track; the others are in every track's count)
# a button: its pages in tap order; "count" says how the screen numbers them (the screens of their own aren't counted)
SYNTH = ("DUST", "HALO", "ACID")

EDIT_ENGINE = [   # EDIT pages 1 and 2: the engine's own
    ("SAMPLE", ["MODE", "SAMPLE", "TUNE", "LOOP"], "DUST en SAMPLE (MODE) : un son joué sur tout le clavier, chaque touche à sa hauteur ; l'écran dessine sa forme d'onde, sa boucle éclairée ; le son (tes cases U1-U24 ; pas de son d'usine : NONE tant qu'aucune n'est choisie), la hauteur, la boucle ; MODE vers SLICE (un son découpé) puis KIT (un son par touche)",
     "DUST as SAMPLE (MODE): one sound on every key, each key its pitch; the screen draws its waveform, its loop lit; the sound (your slots U1-U24; no factory sound: NONE until one is chosen), pitch, loop; MODE to SLICE (one sound cut) then KIT (a sound a key)", ("DUST",)),
    ("TONE", ["CUT", "BITS", "DRIVE", ""], "DUST en SAMPLE : le filtre, le grain, la saturation", "DUST as SAMPLE: filter, grain, drive", ("DUST",)),
    ("SLICE", ["MODE", "SOURCE", "PITCH", "SLICES"], "DUST en SLICE (MODE) : un seul son ou loop découpé, une partie par touche blanche ; l'écran dessine la forme d'onde, ses coupes, la partie jouée ; la source (tes cases U1-U24 ; pas de loop d'usine), la hauteur, le nombre de parties (4 8 16 32 ou AUTO sur les attaques)",
     "DUST as SLICE (MODE): one sound or loop cut, a part on each white key; the screen draws the waveform, its cuts, the part played; source (your slots U1-U24; no factory loop), pitch, how many parts (4 8 16 32 or AUTO on the hits)", ("DUST",)),
    ("PLAY", ["TRIG", "BACK", "DECAY", "TONE"], "DUST en SLICE : comment une partie joue (ONE : en entier, GATE : tant que la touche est tenue, LOOP), à l'envers, sa chute, le filtre",
     "DUST as SLICE: how a part plays (ONE: whole, GATE: while the key is held, LOOP), backwards, its decay, the filter", ("DUST",)),
    ("KIT", ["MODE", "SOURCE", "VOLUME", "PITCH"], "DUST en KIT (MODE), façon Drum Rack : un son entier par touche blanche, l'écran montre les 16 cases et allume celle jouée ; chaque case a ses réglages, ceux de la dernière jouée : VOLUME, PITCH (±24 demi-tons) ; la source (tes cases U1-U24, remplies case par case dans l'éditeur ; pas de kit d'usine : MODE KIT va directement sur ton premier kit)",
     "DUST as KIT (MODE), like a Drum Rack: a whole sound on each white key, the screen shows the 16 cells and lights the one played; each cell has its own settings, the last played one's: VOLUME, PITCH (±24 semitones); source (your slots U1-U24, filled cell by cell in the editor; no factory kit: MODE KIT goes straight to your first kit)", ("DUST",)),
    ("PLAY", ["PLAY", "DECAY", "BACK", "TONE"], "DUST en KIT : la dernière case jouée : PLAY = ONE (lu en entier), GATE (tant que la touche est tenue), LOOP (en boucle tant que tenue), TOGGLE (un appui lance la boucle, un autre l'arrête) ; DECAY sa chute (OFF : entière) ; BACK et TONE pour tout le kit",
     "DUST as KIT: the last played cell: PLAY = ONE (whole), GATE (while the key is held), LOOP (looped while held), TOGGLE (one tap starts the loop, another stops it); DECAY its fall (OFF: whole); BACK and TONE for the whole kit", ("DUST",)),
    ("PAD", ["SOUND", "BRIGHT", "GRIT", "WIDTH"], "HALO : le son DX7, sa brillance, son grain (feedback), sa largeur",
     "HALO: the DX7 sound, its brightness, its grit (feedback), its width", ("HALO",)),
    ("303", ["CUT", "RES", "ENV", "ACCENT"], "ACID : le filtre, la profondeur de son enveloppe, l'accent (la décroissance : ENV)", "ACID: the filter, its envelope's depth, accent (the decay: ENV)", ("ACID",)),
    ("MORE", ["WAVE", "DRIVE", "SLIDE", "TRIM"], "ACID : onde (SAW, REESE : deux dents de scie désaccordées, 808 : sinus à longue chute sur DEC, SQR), saturation, glissé, niveau",
     "ACID: wave (SAW, REESE: two detuned saws, 808: a sine with a long tail on DEC, SQR), drive, slide, level", ("ACID",)),
]

BUTTONS = [
    dict(key="HOME", count=True, pages=[
        ("TRACKS", ["LEVEL", "PAN", "LO CUT", "HI CUT"], "les quatre pistes ; LO CUT coupe les basses, HI CUT les aigus (deux filtres à part, ensemble si tu veux) ; SELECT : le tempo ; les touches jouent ; tapé encore : reste sur TRACKS",
         "the four tracks; LO CUT cuts the lows, HI CUT the highs (two filters of their own, both at once if you like); SELECT: the tempo; the keys play; tapped again: stays on TRACKS", None)],
         hold=("MENU", "0,7 s : le menu. SELECT : PANEL (LIGHTS KEYS NOTES KNOB ACCEL), AUDIO, REC (TRACK START DRUM PREVIEW), MIDI, MIDI 2 (… LEARN CLEAR), SYNC (SYNC, CLOCK OUT), LOAD (charge par piste et par cœur ; KNOB 1 : 2ND CORE), SYSTEM (VERSION, CALIBRATION) ; KNOB 1–4 : leurs réglages ; HOME le ferme. "
                       "Une couche tenue + HOME tapé : LOCK",
               "0.7 s: the menu. SELECT: PANEL (LIGHTS KEYS NOTES KNOB ACCEL), AUDIO, REC (TRACK START DRUM PREVIEW), MIDI, MIDI 2 (… LEARN CLEAR), SYNC (SYNC, CLOCK OUT), LOAD (load per track and per core; KNOB 1: 2ND CORE), SYSTEM (VERSION, CALIBRATION); KNOB 1–4: their settings; HOME closes it. "
               "A layer held + HOME tapped: LOCK")),
    dict(key="EDIT", count=True, engine=True, pages=[
        ("FILTER", ["FILTER", "SAT", "TRACK", "MUFFLE"], "ACID seulement : le filtre (DIODE par défaut, PURE, ANALOG), sa saturation (100 % : le grain du filtre ; 0 : un son propre, quel que soit le filtre), son suivi du clavier, l'écrêtage doux du VCA (Devilfish)",
         "ACID only: the filter (DIODE by default, PURE, ANALOG), its saturation (100 %: the filter's grit; 0: a clean sound, whatever the filter), its key tracking, the VCA's soft clip (Devilfish)", ("ACID",)),
        ("VOICE", ["VOICES", "GLIDE", "TYPE", "NOTE"], "POLY, MONO, LEGATO ; le glide ; la priorité",
         "POLY, MONO, LEGATO; glide; priority", ("DUST", "HALO")),
        ("VOICE", ["SUB", "PW", "FM", "VOICES"], "ACID : sous-oscillateur carré −1 octave, largeur du carré (WAVE SQR ; DETUNE en REESE), la FM de l'oscillateur sur la coupure, MONO ou LEGATO",
         "ACID: square sub-oscillator −1 octave, square width (WAVE SQR; DETUNE on REESE), the oscillator's FM on the cutoff, MONO or LEGATO", ("ACID",)),
        ("VOICE 2", ["NOTE", "DIST", "", ""], "ACID : la priorité des notes tenues ensemble, la pédale de DRIVE (OD, DS, TURBO, METAL)",
         "ACID: which held note plays, DRIVE's pedal (OD, DS, TURBO, METAL)", ("ACID",)),
        ("VOICE 2", ["TRIM", "DETUNE", "", ""], "le niveau du son, le désaccord (pan et mute : sur HOME)",
         "the sound's level, detune (pan and mute: on HOME)", ("DUST", "HALO")),
        ("VOICE 2", ["TRIM", "DETUNE", "START", ""], "DUST en SLICE ou KIT : le niveau, le désaccord, la partie ou la case sur la 1re touche",
         "DUST as SLICE or KIT: level, detune, the part or cell on the first key", ("DUST",)),
],
         drums=("SOUND → SOURCE → HIT → MIX", "sur PULSE, EDIT ouvre le son choisi : SOUND (le son, TUNE, LOFI, LEVEL), sa source, son attaque, son mix (le kit : SEL ; le filtre : LFO ; l'enveloppe : ENV)",
                "on PULSE, EDIT opens the chosen sound: SOUND (the sound, TUNE, LOFI, LEVEL), its source, hit, mix (the kit: SEL; the filter: LFO; the envelope: ENV)"),
         hold=("ERASE", "une touche efface ses notes ; KNOB décalage, longueur, transposition ; OCT− annule, OCT+ refait. "
                        "PULSE : + touche noire, MUTE d'un son",
               "a key erases its notes; KNOB shift, length, transpose; OCT− undoes, OCT+ redoes. PULSE: + a black key, a sound's MUTE")),
    dict(key="SEQ", count=True, pages=[
        ("NOTES", ["STEP", "NOTE", "LEN", "FORCE"], "le piano roll ; OCT+ tenu : la fiche de la note", "the piano roll; OCT+ held: the note's sheet", SYNTH),
        ("PATTERN", ["LEN", "DIV", "SWING", "GATE"], "la longueur, la vitesse, le swing, la durée des notes", "length, speed, swing, note length", None),
        ("SWING", ["SOUND", "SWING"], "le swing propre d'un son (AUTO : celui du pattern ; une touche choisit le son)", "a sound's own swing (AUTO: the pattern's; a key picks the sound)", ("PULSE",)),
],
         drums=("GRID → PATTERN → SWING", "sur PULSE : la grille (LEVEL : OFF puis 7 crans GHOST LIGHT SOFT MEDIUM NORM STRONG HARD), puis PATTERN, puis le swing de chaque son",
                "on PULSE: the grid (LEVEL: OFF then 7 notches GHOST LIGHT SOFT MEDIUM NORM STRONG HARD), then PATTERN, then each sound's swing"),
         hold=("STEPS", "une touche par pas ; SELECT les blocs de 16 pas (1–16, 17–32… jusqu'à 113–128, selon la longueur ; aussi OCT− OCT+, et sur un synthé les 8 premières touches noires) ; KNOB NOTE QUANT GATE STEPS, comme SEQ tapé (DIV et SWING : sur PATTERN) ; un pas tenu : KNOB note, vélocité, ratchet, nudge ; PRESETS un lock",
               "one key a step; SELECT the blocks of 16 steps (1–16, 17–32… up to 113–128, as long as the clip; also OCT− OCT+, and on a synth the first 8 black keys); KNOB NOTE QUANT GATE STEPS, as SEQ tapped (DIV and SWING: on PATTERN); a step held: KNOB note, velocity, ratchet, nudge; PRESETS a lock")),
    dict(key="FX", count=True, pages=[
        ("PUNCH", ["FILTER", "", "", ""], "les 27 punch-ins sur les touches, sans tenir FX (FX tapé encore : la page suivante) : une touche tenue, son effet sur tout le mix ; OCT− REV THROW, OCT+ ECHO THROW ; KNOB 1 le filtre de la piste (gauche passe-bas, droite passe-haut ; le filtre, le vinyle et le ducking du master : GLO > MASTER)",
         "the 27 punch-ins on the keys, FX not held (FX tapped again: the next page): a key held, its effect on the whole mix; OCT− REV THROW, OCT+ ECHO THROW; KNOB 1 the track's filter (left low-pass, right high-pass; the master's filter, vinyl and ducking: GLO > MASTER)", None),
        ("FX", ["DST", "CHO", "DLY", "REV"], "la saturation et les envois de la piste (aussi sur GLO > MIX)", "the track's drive and sends (also on GLO > MIX)", None),
        ("TRANCE GATE", ["MODE", "PAT", "RATE", "DEPTH"], "le hacheur rythmique de la piste", "the track's rhythmic chopper", None),
        ("INSERT", ["TYPE", "DRIVE", "TONE", "LEVEL"], "l'effet d'insert de la piste (CRUSH : BITS RATE LPF ; PHASR FLANG CHOR : RATE DEPTH FDBK)", "the track's insert effect (CRUSH: BITS RATE LPF; PHASR FLANG CHOR: RATE DEPTH FDBK)", None),
        ("DRIVE", ["DST", "MIX", "", ""], "la saturation de la piste (la même que FX > DST), la balance de l'insert", "the track's drive (the same as FX > DST), the insert's balance", None),
        ("DLY", ["TIME", "FDBK", "TONE", "MIX"], "le delay partagé ; TIME, la durée jouée : au-delà de 0,74 s (tempo lent), les durées trop longues sont sautées ; après la dernière : les mêmes durées en ping-pong (PING, l'écho passe d'un côté à l'autre)",
         "the shared delay; TIME, the time played: past 0.74 s (slow tempos) the times too long are passed over; after the last one: the same times in ping-pong (PING, the echo bounces side to side)", None),
        ("REV/CHO", ["SIZE", "DAMP", "CHORUS", "DEPTH"], "la reverb et le chorus partagés", "the shared reverb and chorus", None)],
         hold=("PUNCH", "une touche tenue : un des 27 punch-ins sur tout le mix ; OCT− REV THROW, OCT+ ECHO THROW",
               "a key held: one of the 27 punch-ins on the whole mix; OCT− REV THROW, OCT+ ECHO THROW")),
    dict(key="ENV", count=True, pages=[
        ("ENV", ["ATK", "DEC", "SUS", "REL"], "l'enveloppe du son", "the sound's envelope", ("DUST",)),
        ("ADSR", ["ATK", "DEC", "SUS", "REL"], "HALO : l'ADSR du son en vrais temps, dessinée comme elle s'entend ; chaque knob part de la valeur du son, sa courbe reste en fond", "HALO: the sound's ADSR in real times, drawn as it is heard; each knob starts from the sound's own value, whose curve stays behind", ("HALO",)),
        ("MOTION", ["MOTION", "VELO", "ADSR", ""], "HALO : toutes ses enveloppes, plus lentes ou plus vives, la réponse au toucher ; ADSR OFF : le son d'origine, tes réglages gardés", "HALO: all its envelopes, slower or quicker, touch response; ADSR OFF: the sound's own, your settings kept", ("HALO",)),
        ("ENV", ["DEC", "ACCDEC", "SOFT", "RANGE"], "ACID : la décroissance du filtre, celle des notes accentuées, l'attaque douce des autres, la plage du DEC (303 ou WIDE 30 ms–3 s)",
         "ACID: the filter's decay, the accented notes', the soft attack of the others, DEC's range (303 or WIDE 30 ms–3 s)", ("ACID",)),
        ("ENV DEST", ["FILTER", "PITCH", "FB", "SYNC"], "où elle va : filtre, hauteur, feedback (HALO) ; SYNC : calée au tempo", "where it goes: filter, pitch, feedback (HALO); SYNC: in tempo", ("DUST", "HALO"))],
         drums=("AMP", "sur PULSE : l'enveloppe du son choisi (ATTACK, DECAY, CURVE, BEND) et son dessin", "on PULSE: the chosen sound's envelope (ATTACK, DECAY, CURVE, BEND) and its picture")),
    dict(key="LFO", count=True, pages=[
        ("LFO", ["RATE", "WAVE", "PHASE", "FADE"], "le LFO", "the LFO", None),
        ("LFO 2", ["SYNC", "TRIG", "POL", ""], "calé au tempo, redéclenché, polarité", "tempo sync, retrigger, polarity", None),
        ("LFO DEST", ["PITCH", "FILTER", "FB", "AMP"], "ses profondeurs : hauteur, filtre, feedback (HALO), volume ; la bande MOD (CC 1) dose tout le LFO, de rien (en bas) à tout (en haut)", "its depths: pitch, filter, feedback (HALO), volume; the MOD strip (CC 1) doses the whole LFO, none (down) to all (up)", None)],
         drums=("FILTER", "sur PULSE : le filtre du son choisi (TONE, RESO, TYPE, DRIVE) et sa courbe", "on PULSE: the chosen sound's filter (TONE, RESO, TYPE, DRIVE) and its curve")),
    dict(key="SEL", count=True, pages=[
        ("SEL", ["ROOT", "SCALE", "KEYS", "CHORD"], "tonalité, gamme, KEYS (OFF, SNAP, WHITE), accord", "key, scale, KEYS (OFF, SNAP, WHITE), chord", None),
        ("SEL 2", ["PITCH", "STRUM", "SMOOTH", ""], "transposition, strum, conduite des voix", "transpose, strum, voice leading", None),
        ("OMNI", ["GROUP", "BANK", "AUTO", "HOLD"], "HALO, le clavier OMNI (SEL tenu + OCT+ l'allume et l'éteint) : les touches noires jouent des accords, les blanches les notes de l'accord. GROUP (OMNI OFF quand il est éteint ; à droite l'allume) : les familles de banques, SONGS, CLUB, PEAK, BREAKS, MOOD, MAJ, DOR, PHRY, LYD, MIX, MIN, LOC, USER ; BANK, dans la famille : les accords des touches noires, 33 suites par style (CLASSIC, POP, CITY, SOUL, RNB, LOFI, JAZZ, BOSSA, DISCO, HOUSE, DEEP, TECHNO, TRANCE, RAVE, JUNGLE, AMBIENT, SYNTH, CINEMA, DARK, SPACE, GARAGE, FRENCH, ITALO, PROG, MELODIC, EDM, FUTURE, LIQUID, DUB, AFRO, TRIPHOP, HARD, IDM), dans la tonalité de SEL, 32 dans un mode (MAJ, DOR, PHRY, LYD, MIX, LOC 1 à 4, MIN 1 à 8), sur la ROOT de SEL, quel que soit son SCALE, et USER, la seule qui se modifie : cinq touches pour la suite A (4 accords et celui qui relance), quatre pour la suite B, la dixième une surprise ; aucun accord en double, la onzième noire ne joue rien. AUTO : la suite se joue seule, un accord par demi-mesure, 1, 2 ou 4 mesures ; la touche allumée encore l'arrête ; REC l'enregistre dans le clip. HOLD : l'accord continue. ENV tenu : mineur ; LFO tenu : 7e ; les deux : mineur 7",
         "HALO, the OMNI keyboard (SEL held + OCT+ turns it on and off): the black keys play chords, the white keys the notes of the chord. GROUP (OMNI OFF when it is off; to the right turns it on): the families of banks, SONGS, CLUB, PEAK, BREAKS, MOOD, MAJ, DOR, PHRY, LYD, MIX, MIN, LOC, USER; BANK, in the family: the black keys' chords, 33 progressions by style (CLASSIC, POP, CITY, SOUL, RNB, LOFI, JAZZ, BOSSA, DISCO, HOUSE, DEEP, TECHNO, TRANCE, RAVE, JUNGLE, AMBIENT, SYNTH, CINEMA, DARK, SPACE, GARAGE, FRENCH, ITALO, PROG, MELODIC, EDM, FUTURE, LIQUID, DUB, AFRO, TRIPHOP, HARD, IDM), in SEL's key, 32 in a mode (MAJ, DOR, PHRY, LYD, MIX, LOC 1 to 4, MIN 1 to 8), on SEL's ROOT, whatever its SCALE, and USER, the only one you can change: five keys for progression A (4 chords and the one that turns it round), four for progression B, the tenth a surprise; no chord twice, the eleventh black key plays nothing. AUTO: the progression plays by itself, a chord every half bar, 1, 2 or 4 bars; the lit key again stops it; REC records it into the clip. HOLD: the chord goes on. ENV held: minor; LFO held: 7th; both: minor 7th", ("HALO",)),
        ("OMNI 2", ["SUS", "STRING", "LEVEL", "ACID"], "OMNI allumé : SUS, combien de temps une note blanche sonne après la touche ; STRING, ce qu'elle fait quand l'accord change (RING : elle finit, FOLLOW : elle suit) ; LEVEL, le niveau de l'accord sous les notes ; ACID, le clip d'ACID suit l'accord (FOLLOW) ou non (FREE)",
         "OMNI on: SUS, how long a white key's note rings after the key; STRING, what it does when the chord changes (RING: it ends, FOLLOW: it follows); LEVEL, the chord's level under the notes; ACID, ACID's clip follows the chord (FOLLOW) or not (FREE)", ("HALO",)),
        ("OMNI 3", ["ROOT", "TYPE", "LOOP", "COPY"], "OMNI allumé : ROOT et TYPE changent l'accord de la dernière touche noire jouée, sur la BANK USER seulement (les autres sont fixes) ; COPY à droite copie la BANK choisie dans USER, à gauche rend l'ancienne USER tant que la copie n'est pas modifiée ; LOOP, le tour d'AUTO : 4 accords, 8 (la suite deux fois, le cinquième accord à la fin) ou 16 (A puis B)",
         "OMNI on: ROOT and TYPE change the chord of the last black key played, on the USER BANK only (the others are fixed); COPY to the right copies the chosen BANK into USER, to the left brings the old USER back as long as the copy is unchanged; LOOP, AUTO's round: 4 chords, 8 (the progression twice, the fifth chord last) or 16 (A then B)", ("HALO",)),
        ("SPLIT", ["SPLIT", "HOLD", "POINT", "FOLLOW"], "HALO, le clavier SPLIT (SEL tenu + OCT− l'allume et l'éteint) : à gauche de POINT la basse ou un accord, à droite la mélodie. HOLD : la basse continue. POINT : la touche où il se coupe (aussi SEL tenu + une touche, sur la FM-1 ou le clavier MIDI, chacun le sien). FOLLOW, la mélodie : OFF telle que jouée, SNAP sur la gamme, WHITE la gamme de la basse sur les touches blanches",
         "HALO, the SPLIT keyboard (SEL held + OCT− turns it on and off): left of POINT the bass or a chord, right of it the melody. HOLD: the bass goes on. POINT: the key where it splits (also SEL held + a key, on the FM-1 or the MIDI keyboard, each its own). FOLLOW, the melody: OFF as played, SNAP to the scale, WHITE the bass note's scale on the white keys", ("HALO",)),
        ("SPLIT 2", ["DROP", "EPIC", "LEVEL", "ACID"], "SPLIT allumé : DROP, les octaves dont la basse descend ; EPIC, fondamentale, quinte et octave d'une seule touche ; LEVEL, le niveau de la basse ; ACID, le clip d'ACID suit la basse (FOLLOW) ou non (FREE)",
         "SPLIT on: DROP, how many octaves down the bass plays; EPIC, root, fifth and octave from one key; LEVEL, the bass's level; ACID, ACID's clip follows the bass (FOLLOW) or not (FREE)", ("HALO",))],
         drums=("KIT → KIT 2", "sur PULSE : le kit (INIT, 606, 707, 808, 909, BREAK, KIT 1–4), puis TUNE et DEC de tout le kit",
                "on PULSE: the kit (INIT, 606, 707, 808, 909, BREAK, KIT 1–4), then the whole kit's TUNE and DEC"),
         hold=("KEY", "les accords sur les blanches, les CHORD+ sur les noires", "chords on the white keys, CHORD+ on the black")),
    dict(key="ARP", count=True, pages=[
        ("ARP", ["MODE", "RATE", "OCT", "GATE"], "l'arpégiateur (15 modes)", "the arpeggiator (15 modes)", None),
        ("ARP 2", ["SWING", "PROB", "HOLD", "ORDER"], "swing, probabilité, maintien, ordre", "swing, probability, hold, order", None)],
         drums=("ROLL", "sur PULSE : ROLL (ARP tenu + une touche la répète ; sa vitesse : GLO > MASTER)", "on PULSE: ROLL (ARP held + a key repeats it; its rate: GLO > MASTER)"),
         hold=("ROLL", "+ une touche : la note répétée sur la grille", "+ a key: the note repeated on the grid")),
    dict(key="GLO", count=True, pages=[
        ("MIX", ["DUST", "HALO", "ACID", "PULSE"], "les 4 pistes côte à côte, fader et vumètre, un KNOB par piste ; SELECT : la ligne réglée, LEVEL PAN FILTER (gauche passe-bas, droite passe-haut) CHO DLY REV, puis la page suivante",
         "the 4 tracks side by side, fader and meter, one KNOB a track; SELECT: the row set, LEVEL PAN FILTER (left low-pass, right high-pass) CHO DLY REV, then the next page", None),
        ("MUTE", [], "le jeu, touches tapées : blanches = les 16 sons de PULSE, noires 1–4 = DUST HALO ACID PULSE, 5–8 = leur solo, 9 FILL, 10 BAR, 11 TAP ; allumé = joue (le même que GLO tenu)",
         "live, keys tapped: white = PULSE's 16 sounds, black 1–4 = DUST HALO ACID PULSE, 5–8 = their solo, 9 FILL, 10 BAR, 11 TAP; lit = playing (the same as GLO held)", None),
        ("TEMPO", ["BPM", "SWING", "CLICK", ""], "tempo, swing, clic", "tempo, swing, click", None),
        ("MASTER", ["VINYL", "DUCK", "FILTER", "ROLL"], "le bus master : le vinyle, le ducking, le filtre DJ, le ROLL", "the master bus: vinyl, ducking, the DJ filter, ROLL", None),
        ("GLUE", ["GLUE", "TRACK", "GLUED", "REDUCE"], "le compresseur de bus", "the bus compressor", None),
        ("COLOUR", ["TILT", "LOW", "DRIVE", "REDUCE"], "la couleur du master : aigus/graves, bas, saturation", "the master's colour: tilt, lows, drive", None),
        ("DUCK", ["DUST", "HALO", "ACID", "LEN"], "le ducking par le kick : la profondeur de chaque piste, sa durée", "ducking by the kick: each track's depth, its length", None),
        ("TEXTURE", ["SRC", "LEVEL", "TONE", "MOVE"], "le fond sous le mix : la source, son niveau, son filtre, son mouvement", "the bed under the mix: source, level, filter, movement", None),
        ("TEXTURE 2", ["RATE", "WHEN", "DUCK", ""], "son rythme, quand il joue, ducké ou non", "its rate, when it plays, ducked or not", None)],
         hold=("MUTE", "depuis n'importe quelle page : blanches = les 16 sons de PULSE, noires 1–4 = mute de DUST HALO ACID PULSE, 5–8 = leur solo, 9 FILL, 10 BAR, 11 TAP (tempo) ; allumé = joue ; OCT+ : MIDI LEARN",
               "from any page: white = PULSE's 16 sounds, black 1–4 = mute DUST HALO ACID PULSE, 5–8 = their solo, 9 FILL, 10 BAR, 11 TAP (tempo); lit = playing; OCT+: MIDI LEARN")),
    dict(key="SAVE", count=True, pages=[
        ("PROJECT", ["SAVE", "NEW", "LOAD", ""], "le projet : sauver, neuf, recharger", "the project: save, new, load", None),
        ("USER", ["SLOT", "LOAD", "ERASE", "SAVE"], "vos sons : une case, charger, effacer, sauver", "your sounds: a slot, load, erase, save", None),
        ("PATTERNS", ["PAT", "ERASE", "LOAD", "SAVE"], "un pattern : effacer, recharger, sauver", "a pattern: erase, reload, save", None),
        ("TOOLS", ["CLRSQ", "INIT", "", ""], "vider la séquence, son initial", "clear the sequence, initial sound", None)],
         home=("LAUNCH", "depuis n'importe quelle page, un appui : l'écran de lancement, grille pistes × scènes comme l'éditeur, mains libres : le clavier est la grille, 4 touches blanches par piste (1-4 DUST, 5-8 HALO, 9-12 ACID, 13-16 PULSE) = ses 4 scènes, relâchée, elle lance ce clip à la mesure (sur une case vide : un clip neuf, gardé avec le projet ; le clip qui joue : il s'arrête à la mesure, encore : il repart ; un clip quitté garde ses changements ; tenu + le fa♯ de droite : revient tel qu'au lancement) ; les 4 premières noires lancent les scènes entières (une piste coupée à la main dans GLO > MUTE le reste ; son clip lancé seul la rallume) ; tenir un clip (ou une scène) et taper un autre : copié là ; tenir un clip (ou une scène) et tourner : KNOB 1 l'efface (case vide ; une scène : redemandé, AGAIN), KNOB 2 sa taille ×2 / ÷2, KNOB 3 sa hauteur au demi-ton (pas PULSE), KNOB 4 le décale d'un pas (annuler : EDIT + OCT-) ; ALGORITHM à droite : l'écran SONG (1 SONG, 2 SONG REC) ; SELECT fait défiler les 16 scènes (l'écran en montre 6, les 4 du clavier et leurs voisines en gris, chacune son nom (ou son numéro) et sa pastille de couleur choisis dans l'éditeur : clic droit sur ▶ d'une scène ; un clip nommé dans l'éditeur, clic droit > Nommer…, montre son nom dans sa case) ; le clip qui joue plein avec sa progression, celui qui attend clignote) ; dans SONG, SELECT : PROJECT, puis USER, PATTERNS, TOOLS",
               "from any page, one tap: the launch screen, a tracks × scenes grid as in the editor, hands free: the keyboard is the grid, 4 white keys a track (1-4 DUST, 5-8 HALO, 9-12 ACID, 13-16 PULSE) = its 4 scenes, let go, it launches that clip on the bar (on an empty cell: a new clip, kept with the project; the clip playing: it stops on the bar, again: it comes back; a clip left keeps its changes; held + the F♯ on the right: back as it was when launched); the first 4 black keys launch the whole scenes (a track muted by hand in GLO > MUTE stays so; its clip launched alone brings it back); hold a clip (or a scene) and tap another: copied there; hold a clip (or a scene) and turn: KNOB 1 erases it (an empty cell; a scene: asked again, AGAIN), KNOB 2 its size x2 / half, KNOB 3 its pitch by semitones (not PULSE), KNOB 4 shifts it a step (undo: EDIT + OCT-); ALGORITHM right: the SONG screen (1 SONG, 2 SONG REC); SELECT scrolls the 16 scenes (the screen shows 6, the 4 on the keys and their neighbours greyed, each its name (or number) and colour dot set in the editor: right-click a scene's ▶; a clip named in the editor, right-click > Name…, shows its name in its cell; 4096 notes in all, up to 128 a clip); the clip playing full with its progress, the one waiting blinks); in SONG, SELECT: PROJECT, then USER, PATTERNS, TOOLS"),
         hold=("LAUNCH", "les mêmes touches tant que SAVE est tenu ; SELECT les scènes, ALGORITHM le tempo",
               "the same keys while SAVE is held; SELECT the scenes, ALGORITHM the tempo")),
]

OTHERS = {
    "fr": [("ALGORITHM", "tourné : la piste (1 DUST, 2 HALO, 3 ACID, 4 PULSE), s'arrête aux bouts ; dans CLIPS, à droite : SONG"),
           ("PRESETS", "tourné : le son de la piste ; ouvre SOUNDS (la seule porte) ; un KNOB tourné : SOUNDS reste ; les touches jouent toujours ; sur DUST, tes cases U1-U24 rangées en KITS (jouées en KIT), SLICES (en SLICE) et SAMPLES (un son, en SAMPLE) ; sur PULSE, la liste des 10 kits (INIT 606 707 808 909 BREAK KIT 1-4)"),
           ("SELECT", "tourné : la page précédente ou suivante du bouton ouvert (un bouton tapé encore : sa page suivante, en boucle ; SAVE : toujours LAUNCH) ; dans CLIPS, les scènes ; sur un écran d'une seule page ou une couche tenue : le tempo (SEQ tenu : les blocs de 16 pas)"),
           ("KNOB 1–4", "les quatre valeurs affichées en haut de l'écran ; celle qui bouge, en grand au milieu"),
           ("PLAY", "lecture, arrêt"), ("REC", "enregistrement ; tenu 2 s : le clip de la piste effacé"),
           ("OCT− OCT+", "l'octave ; PULSE : tenus, frappe douce ou forte")],
    "en": [("ALGORITHM", "turned: the track (1 DUST, 2 HALO, 3 ACID, 4 PULSE), stops at the ends; on CLIPS, right: SONG"),
           ("PRESETS", "turned: the track's sound; opens SOUNDS (the only way in); a KNOB turned: SOUNDS stays; the keys always play; on DUST, your slots U1-U24 sorted as KITS (played as KIT), SLICES (as SLICE) and SAMPLES (one sound, as SAMPLE); on PULSE, the list of the 10 kits (INIT 606 707 808 909 BREAK KIT 1-4)"),
           ("SELECT", "turned: the open button's previous or next page (a button tapped again: its next page, round; SAVE: always LAUNCH); on CLIPS, the scenes; on a one-page screen or with a layer held: the tempo (SEQ held: the blocks of 16 steps)"),
           ("KNOB 1–4", "the four values along the top of the screen; the one moving, large in the middle"),
           ("PLAY", "play, stop"), ("REC", "record; held 2 s: the track's clip erased"),
           ("OCT− OCT+", "the octave; PULSE: held, soft or hard hits")],
}

T = {
    "fr": dict(tap="TAPÉ", hold="TENU", drums="SUR PULSE", home="SUR TRACKS", go="Y ALLER", tapped="tapé", until="jusqu'à",
               knob="KNOB", other="ENCODEURS ET AUTRES BOUTONS", engine="pages 1 et 2 : celles du moteur",
               only="seulement", pages="pages"),
    "en": dict(tap="TAPPED", hold="HELD", drums="ON PULSE", home="ON TRACKS", go="GET THERE", tapped="tapped", until="to",
               knob="KNOB", other="ENCODERS AND OTHER BUTTONS", engine="pages 1 and 2: the engine's own",
               only="only", pages="pages"),
}


def _btn(key):
    return next(b for b in BUTTONS if b["key"] == key)


def _pages(b, track):
    """the button's pages on that track, in tap order"""
    ps = list(b["pages"])
    if b.get("engine"):
        ps = [p for p in EDIT_ENGINE if track in p[4]][:2] + ps
        if track == "DUST":   # SAMPLE (SET TONE) or SLICE (CUT PLAY): two pages either way
            ps = [EDIT_ENGINE[0], EDIT_ENGINE[1]] + list(b["pages"])
    return [p for p in ps if p[4] is None or track in p[4]]


# HALO's OMNI and SPLIT are never on together: the one on hides the other's pages, both off show the first page of each (fw/main.c pg_shown)
SPLIT_KB = {"OMNI": ("SPLIT", "SPLIT 2"), "SPLIT": ("OMNI", "OMNI 2", "OMNI 3")}


def _counted(b, track, page=""):
    away = SPLIT_KB.get(page.split(" ")[0], ("OMNI 2", "OMNI 3", "SPLIT 2"))
    return [p for p in _pages(b, track) if p[0] != "SONG" and p[0] not in away]


def where(key, page):
    """'4/11' or, where the tracks differ, 'DUST HALO 3/5 · ACID 4/6'"""
    b = _btn(key)
    eng = [p for p in EDIT_ENGINE if p[0] == page and key == "EDIT"]
    if eng:   # EDIT's first pages: the engine's own, numbered among the track's EDIT pages
        t = eng[0][4][0]
        own = [p for p in EDIT_ENGINE if t in p[4]]
        i = own.index(eng[0]) % 2 + 1 if t == "DUST" else own.index(eng[0]) + 1
        return f"{i}/{len(_counted(b, t))}"
    pos = {}
    for t in ("DUST", "HALO", "ACID", "PULSE"):
        c = _counted(b, t, page)
        for i, p in enumerate(c):
            if p[0] == page and len(c) > 1:
                pos.setdefault(f"{i + 1}/{len(c)}", []).append(t)
    if len(pos) <= 1:
        return next(iter(pos), "")
    return " · ".join(f"{' '.join(ts)} {n}" for n, ts in pos.items())


def path(lang, key, page):
    L = T[lang]
    w = where(key, page) if page else ""
    tail = f" {L['until']} <b>{html.escape(page)}</b> <i>{w}</i>" if page else ""
    return f'<p class="path"><span class="pl">{L["go"]}</span><kbd>{key}</kbd> {L["tapped"]}{tail}</p>'


def _short(w):
    """'DUST HALO 3/5 · ACID 4/6' -> '3/5 (ACID 4/6)'"""
    if " · " not in w:
        return w
    a, *b = w.split(" · ")
    return f'{a.rsplit(" ", 1)[1]} ({", ".join(b)})'


def _knobs(ks):
    ks = [k for k in ks if k]
    return f'<span class="kn">{" · ".join(html.escape(k) for k in ks)}</span>' if ks else ""


def card(lang, b):
    L = T[lang]
    d = 2 if lang == "en" else 1
    rows = []
    if b.get("engine"):
        rows.append(f'<li><b>1–2</b><i></i><em>{L["engine"]} (DUST : SAMPLE · TONE, SLICE · PLAY ou KIT · PLAY ; HALO : PAD ; ACID : 303 · MORE)</em></li>'
                    if lang == "fr" else
                    f'<li><b>1–2</b><i></i><em>{L["engine"]} (DUST: SAMPLE · TONE, SLICE · PLAY or KIT · PLAY; HALO: PAD; ACID: 303 · MORE)</em></li>')
    for p in b["pages"]:
        w = where(b["key"], p[0]) if b["count"] and p[0] != "SONG" else ""
        extra = ""
        if " · " in w:   # EDIT: ACID has a page more; SAVE: PULSE a page less
            main, *other = w.split(" · ")
            w, extra = main.rsplit(" ", 1)[1], "".join(f" · {o}" for o in other)
        only = f' ({" ".join(p[4])} {L["only"]})' if p[4] and len(p[4]) == 1 else ""
        rows.append(f'<li><b>{html.escape(p[0])}</b><i>{w}</i>{_knobs(p[1])}<em>{html.escape(p[d + 1])}{only}{extra}</em></li>')
    out = [f'<div class="bcard"><div class="bh"><kbd>{b["key"]}</kbd></div>',
           f'<div class="bl">{L["tap"]}</div><ol>{"".join(rows)}</ol>']
    if b.get("home"):
        out.append(f'<div class="bx"><span>{L["home"]}</span> <b>{b["home"][0]}</b> {html.escape(b["home"][d])}</div>')
    if b.get("drums"):
        out.append(f'<div class="bx"><span>{L["drums"]}</span> <b>{b["drums"][0]}</b> {html.escape(b["drums"][d])}</div>')
    if b.get("hold"):
        out.append(f'<div class="bx hold"><span>{L["hold"]}</span> <b>{b["hold"][0]}</b> {html.escape(b["hold"][d])}</div>')
    return "".join(out) + "</div>"


def map_html(lang):
    cards = "".join(card(lang, b) for b in BUTTONS)
    others = "".join(f"<li><kbd>{html.escape(k)}</kbd> {html.escape(v)}</li>" for k, v in OTHERS[lang])
    return (f'<div class="bmap">{cards}<div class="bcard other"><div class="bl">{T[lang]["other"]}</div>'
            f'<ul>{others}</ul></div></div>')


def index_html(lang):
    """every knob label, A to Z, and where it is"""
    ent = {}
    for b in BUTTONS:
        pages = list(b["pages"]) + (EDIT_ENGINE if b.get("engine") else [])
        for p in pages:
            for i, k in enumerate(p[1]):
                if not k:
                    continue
                w = where(b["key"], p[0]) if b["count"] else ""
                tr = f' {"/".join(p[4])}' if p[4] and len(p[4]) < 3 else ""
                ent.setdefault(k, []).append(f'<kbd>{b["key"]}</kbd> {html.escape(p[0])}{(" " + _short(w)) if w else ""}'
                                              f'{tr} · K{i + 1}')
    rows = "".join(f'<li><b>{html.escape(k)}</b> {" ; ".join(v)}</li>' for k, v in sorted(ent.items(), key=lambda e: e[0].lstrip("0123456789")))
    return f'<ul class="kindex">{rows}</ul>'
