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
    ("SAMPLE", ["MODE", "SAMPLE", "TUNE", "LOOP"], "DUST en mode SAMPLE : le son, sa hauteur, sa boucle",
     "DUST in SAMPLE mode: the sound, its pitch, its loop", ("DUST",)),
    ("TONE", ["CUT", "BITS", "DRIVE", ""], "DUST en mode SAMPLE : le filtre, la résolution, la saturation",
     "DUST in SAMPLE mode: filter, resolution, drive", ("DUST",)),
    ("SLICE", ["MODE", "SOURCE", "PITCH", "SLICES"], "DUST en mode SLICE : le son, sa hauteur, le nombre de tranches",
     "DUST in SLICE mode: the sound, its pitch, how many slices", ("DUST",)),
    ("PLAY", ["TRIG", "BACK", "DECAY", "TONE"], "DUST en mode SLICE : la façon de jouer les tranches, la lecture à l'envers, la durée, le filtre",
     "DUST in SLICE mode: how slices play, backwards, length, filter", ("DUST",)),
    ("KIT", ["MODE", "SOURCE", "VOLUME", "PITCH"], "DUST en mode KIT : le kit, puis le volume et la hauteur de la dernière case jouée",
     "DUST in KIT mode: the kit, then the volume and pitch of the last cell played", ("DUST",)),
    ("PLAY", ["PLAY", "DECAY", "BACK", "TONE"], "DUST en mode KIT : la façon de jouer la case et sa durée ; lecture à l'envers et filtre pour tout le kit",
     "DUST in KIT mode: how the cell plays and its length; backwards and filter for the whole kit", ("DUST",)),
    ("PAD", ["SOUND", "BRIGHT", "GRIT", "WIDTH"], "HALO : le son DX7, sa brillance, son grain, sa largeur",
     "HALO: the DX7 sound, its brightness, grit and width", ("HALO",)),
    ("303", ["CUT", "RES", "ENV", "ACCENT"], "ACID : le filtre, sa résonance, son enveloppe, les accents",
     "ACID: the filter, its resonance, its envelope, accents", ("ACID",)),
    ("MORE", ["WAVE", "DRIVE", "SLIDE", "TRIM"], "ACID : l'onde, la distorsion, le glissé, le niveau",
     "ACID: wave, distortion, slide, level", ("ACID",)),
]

BUTTONS = [
    dict(key="HOME", count=True, pages=[
        ("TRACKS", ["LEVEL", "PAN", "LO CUT", "HI CUT"], "le volume, le panoramique et les filtres de la piste choisie ; SELECT règle le tempo",
     "the chosen track's volume, position and filters; SELECT sets the tempo", None)],
         hold=("MENU", "0,7 s : le menu de la FM-1 (chapitre Réglages et dépannage). Tapé pendant qu'un autre bouton est tenu : garde sa couche ouverte (LOCK)",
               "0.7 s: the FM-1's menu (chapter Settings and troubleshooting). Tapped while another button is held: keeps its layer open (LOCK)")),
    dict(key="EDIT", count=True, engine=True, pages=[
        ("FILTER", ["FILTER", "SAT", "TRACK", "MUFFLE"], "ACID : le caractère du filtre, sa saturation, le suivi du clavier, l'épaisseur",
     "ACID: the filter's character, its saturation, key tracking, thickness", ("ACID",)),
        ("VOICE", ["VOICES", "GLIDE", "TYPE", "NOTE"], "DUST et HALO : POLY, MONO ou LEGATO, le glissé, la note prioritaire",
     "DUST and HALO: POLY, MONO or LEGATO, the glide, which held note plays", ("DUST", "HALO")),
        ("VOICE", ["SUB", "PW", "FM", "VOICES"], "ACID : l'octave du dessous, la largeur du carré (ou le désaccord de REESE), le mordant, MONO ou LEGATO",
     "ACID: the octave below, the square's width (or REESE's detune), bite, MONO or LEGATO", ("ACID",)),
        ("VOICE 2", ["NOTE", "DIST", "", ""], "ACID : la note prioritaire, le type de distorsion",
     "ACID: which held note plays, the type of distortion", ("ACID",)),
        ("VOICE 2", ["TRIM", "DETUNE", "", ""], "HALO : le niveau et le désaccord du son", "HALO: the sound's level and detune", ("HALO",)),
        ("VOICE 2", ["TRIM", "DETUNE", "START", ""], "DUST : le niveau et le désaccord du son ; en SLICE et KIT, la tranche ou la case de la première touche",
         "DUST: the sound's level and detune; in SLICE and KIT, the slice or cell on the first key", ("DUST",)),
],
         drums=("SOUND → SOURCE → HIT → MIX", "le son choisi : ses réglages, sa source, son attaque, son mix",
               "the chosen sound: its settings, source, attack and mix"),
         hold=("ERASE", "+ une touche : efface ses notes ; les potards décalent, allongent ou transposent le pattern ; OCT− annule, OCT+ refait. Sur PULSE, + une touche noire : couper des sons",
               "+ a key: erases its notes; the knobs shift, lengthen or transpose the pattern; OCT− undoes, OCT+ redoes. On PULSE, + a black key: mute sounds")),
    dict(key="SEQ", count=True, pages=[
        ("GRID", ["SOUND", "STEP", "LEVEL", "PROB"], "PULSE : la grille de la batterie", "PULSE: the drum grid", ("PULSE",)),
        ("NOTES", ["STEP", "NOTE", "LEN", "FORCE"], "DUST, HALO, ACID : le piano roll ; tenez OCT+ pour la fiche de la note",
     "DUST, HALO, ACID: the piano roll; hold OCT+ for the note's sheet", SYNTH),
        ("PATTERN", ["LEN", "DIV", "SWING", "GATE"], "la longueur, la vitesse, le swing, la durée des notes",
     "length, speed, swing, length of the notes", None),
        ("SWING", ["SOUND", "SWING"], "PULSE : le swing d'un seul son (AUTO : celui du pattern)",
     "PULSE: one sound's own swing (AUTO: the pattern's)", ("PULSE",)),
],
         hold=("STEPS", "une touche par pas ; SELECT ou OCT− OCT+ : les 16 pas suivants ; un pas tenu : les potards règlent sa note",
               "one key per step; SELECT or OCT− OCT+: the next 16 steps; a step held: the knobs set its note")),
    dict(key="FX", count=True, pages=[
        ("PUNCH", ["FILTER", "", "", ""], "les 27 punch-ins sur les touches ; KNOB 1 : le filtre de la piste ; OCT− REV THROW, OCT+ ECHO THROW",
     "the 27 punch-ins on the keys; KNOB 1: the track's filter; OCT− REV THROW, OCT+ ECHO THROW", None),
        ("FX", ["DST", "CHO", "DLY", "REV"], "la saturation et les envois de la piste",
     "the track's drive and sends", None),
        ("DIST", ["TYPE", "DST", "TONE", "MIX"], "la disto de la piste : TAPE, TUBE, AMP ou FUZZ, sa force, son timbre, son dosage",
     "the track's distortion: TAPE, TUBE, AMP or FUZZ, its amount, tone and balance", None),
        ("CHORUS", ["TYPE", "RATE", "DEPTH", "TONE"], "le chorus, commun aux pistes : WARM, WIDE, STRING ou DETUNE (DETUNE n'a pas de vitesse)",
     "the chorus the tracks share: WARM, WIDE, STRING or DETUNE (DETUNE has no rate)", None),
        ("DLY", ["TIME", "FDBK", "TONE", "MIX"], "le delay ; au-delà de la plus longue durée : ping-pong",
     "the delay; past the longest time: ping-pong", None),
        ("REVERB", ["SIZE", "DAMP", "", ""], "la reverb", "the reverb", None),
        ("TRANCE GATE", ["MODE", "PAT", "RATE", "DEPTH"], "hache la piste en rythme",
     "chops the track in rhythm", None),
        ("INSERT", ["TYPE", "DRIVE", "TONE", "LEVEL"], "l'effet d'insert de la piste ; KNOB 2 à 4 changent selon l'effet",
     "the track's insert effect; KNOB 2 to 4 change with the effect", None),
        ("INSERT 2", ["MIX", "", "", ""], "le dosage de l'insert", "the insert's balance", None)],
         hold=("PUNCH", "+ une touche : un punch-in, depuis n'importe quelle page",
               "+ a key: a punch-in, from any page")),
    dict(key="ENV", count=True, pages=[
        ("ENV", ["ATK", "DEC", "SUS", "REL"], "DUST : l'enveloppe du son", "DUST: the sound's envelope", ("DUST",)),
        ("ADSR", ["ATK", "DEC", "SUS", "REL"], "HALO : l'enveloppe du son",
     "HALO: the sound's envelope", ("HALO",)),
        ("MOTION", ["MOTION", "VELO", "ADSR", ""], "HALO : la vitesse des enveloppes, la réponse à la frappe, l'ADSR sur ON ou OFF",
     "HALO: the envelopes' speed, the response to how hard you play, the ADSR ON or OFF", ("HALO",)),
        ("ENV", ["DEC", "ACCDEC", "SOFT", "RANGE"], "ACID : la durée de l'enveloppe, celle des notes accentuées, l'attaque douce, la plage de DEC",
     "ACID: the envelope's length, the accented notes', the soft attack, DEC's range", ("ACID",)),
        ("ENV DEST", ["FILTER", "PITCH", "FB", "SYNC"], "ce que l'enveloppe module, et son calage au tempo",
     "what the envelope modulates, and whether it follows the tempo", ("DUST", "HALO"))],
         drums=("AMP", "l'enveloppe du son choisi : ATTACK, DECAY, CURVE, BEND",
               "the chosen sound's envelope: ATTACK, DECAY, CURVE, BEND")),
    dict(key="LFO", count=True, pages=[
        ("LFO", ["RATE", "WAVE", "PHASE", "FADE"], "la vitesse, l'onde, le départ, l'arrivée progressive",
     "speed, wave, starting point, fade-in", None),
        ("LFO 2", ["SYNC", "TRIG", "POL", ""], "le calage au tempo, le redéclenchement, la polarité",
     "tempo sync, retrigger, polarity", None),
        ("LFO DEST", ["PITCH", "FILTER", "FB", "AMP"], "ce que le LFO module : hauteur, filtre, feedback (HALO), volume",
     "what the LFO modulates: pitch, filter, feedback (HALO), volume", None)],
         drums=("FILTER", "le filtre du son choisi : TONE, RESO, TYPE, DRIVE",
               "the chosen sound's filter: TONE, RESO, TYPE, DRIVE")),
    dict(key="SEL", count=True, pages=[
        ("SEL", ["ROOT", "SCALE", "KEYS", "CHORD"], "la tonalité, la gamme, le clavier dans la gamme, l'accord par touche",
     "key, scale, the keyboard in the scale, a chord per key", None),
        ("SEL 2", ["PITCH", "STRUM", "SMOOTH", ""], "la transposition, les accords égrenés, l'enchaînement des accords",
     "transpose, strummed chords, how chords lead into each other", None),
        ("OMNI", ["GROUP", "BANK", "AUTO", "HOLD"], "HALO : les suites d'accords sur les touches noires (allumer : SEL tenu + OCT+)",
     "HALO: chord progressions on the black keys (turn on: SEL held + OCT+)", ("HALO",)),
        ("OMNI 2", ["SUS", "STRING", "LEVEL", "ACID"], "OMNI allumé : la durée des notes des touches blanches, leur réaction à un nouvel accord, le volume de l'accord, ACID qui suit",
     "OMNI on: how long the white keys' notes last, what they do on a new chord, the chord's volume, ACID following", ("HALO",)),
        ("OMNI 3", ["ROOT", "TYPE", "LOOP", "COPY"], "OMNI allumé : créer votre banque USER, choisir la longueur jouée par AUTO",
     "OMNI on: make your USER bank, choose the length AUTO plays", ("HALO",)),
        ("SPLIT", ["SPLIT", "HOLD", "POINT", "FOLLOW"], "HALO : la basse à gauche, la mélodie à droite (allumer : SEL tenu + OCT−)",
     "HALO: bass on the left, melody on the right (turn on: SEL held + OCT−)", ("HALO",)),
        ("SPLIT 2", ["DROP", "EPIC", "LEVEL", "ACID"], "SPLIT allumé : l'octave de la basse, la quinte et l'octave ajoutées, son volume, ACID qui suit",
     "SPLIT on: the bass's octave, the added fifth and octave, its volume, ACID following", ("HALO",))],
         drums=("KIT → KIT 2", "le kit, puis la hauteur et la durée de tous ses sons",
               "the kit, then the pitch and length of all its sounds"),
         hold=("KEY", "les accords sur les touches blanches, leurs variantes sur les noires",
               "chords on the white keys, their variations on the black keys")),
    dict(key="ARP", count=True, pages=[
        ("HARP", ["MODE", "RATE", "SIZE", "RHYTHM"], "OMNI allumé : l'arpégiateur des touches blanches : le mouvement, la vitesse, le nombre de notes, le rythme",
     "OMNI on: the white keys' arpeggiator: movement, speed, number of notes, rhythm", ("HALO",)),
        ("HARP 2", ["GATE", "SWING", "ACCENT", "VARY"], "OMNI allumé : la durée des notes, le swing, les accents, la part de hasard",
     "OMNI on: length of the notes, swing, accents, amount of chance", ("HALO",)),
        ("HARP 3", ["HOLD", "MOVE", "DOUBLE", "LOCK"], "OMNI allumé : le maintien, le décalage à chaque tour, les notes doublées, le calage sur le tempo",
     "OMNI on: hold, a shift each time round, doubled notes, lock to the tempo", ("HALO",)),
        ("ARP", ["MODE", "RATE", "OCT", "GATE"], "l'arpège : le mouvement, la vitesse, les octaves, la durée des notes",
     "the arpeggio: movement, speed, octaves, length of the notes", None),
        ("ARP 2", ["SWING", "PROB", "HOLD", "ORDER"], "le swing, la probabilité, le maintien, l'ordre des notes",
     "swing, probability, hold, order of the notes", None)],
         drums=("ROLL", "tenez ARP et une touche pour répéter un son",
               "hold ARP and a key to repeat a sound"),
         hold=("ROLL", "+ une touche : la note est répétée en rythme",
               "+ a key: the note repeats in rhythm")),
    dict(key="GLO", count=True, pages=[
        ("MIX", ["DUST", "HALO", "ACID", "PULSE"], "un potard par piste ; SELECT choisit LEVEL, PAN, FILTER, CHO, DLY ou REV",
     "one knob per track; SELECT chooses LEVEL, PAN, FILTER, CHO, DLY or REV", None),
        ("MUTE", [], "couper ou isoler les pistes et les sons de PULSE, comme avec GLO tenu",
     "mute or solo the tracks and PULSE's sounds, as with GLO held", None),
        ("TEMPO", ["BPM", "SWING", "CLICK", ""], "le tempo, le swing, le métronome",
     "tempo, swing, metronome", None),
        ("MASTER", ["VINYL", "DUCK", "FILTER", "ROLL"], "l'effet vinyle, le ducking, le filtre DJ, la vitesse des répétitions",
     "vinyl effect, ducking, the DJ filter, the speed of the repeats", None),
        ("GLUE", ["GLUE", "TRACK", "GLUED", "REDUCE"], "le compresseur du mix",
     "the mix's compressor", None),
        ("COLOUR", ["TILT", "LOW", "DRIVE", "REDUCE"], "la couleur du mix : graves ou aigus, basses, saturation",
     "the mix's colour: lows or highs, bass, drive", None),
        ("DUCK", ["DUST", "HALO", "ACID", "LEN"], "le ducking piste par piste, et sa durée",
     "ducking track by track, and its length", None),
        ("TEXTURE", ["SRC", "LEVEL", "TONE", "MOVE"], "le fond sonore sous le mix",
     "the bed of sound under the mix", None),
        ("TEXTURE 2", ["RATE", "WHEN", "DUCK", ""], "son rythme, quand il joue, son ducking",
     "its rhythm, when it plays, its ducking", None)],
         hold=("MUTE", "touches noires 1 à 4 : couper une piste ; 5 à 8 : l'isoler ; 9 : fill ; 10 : fill d'une mesure ; 11 : tap tempo ; touches blanches : couper un son de PULSE ; OCT+ : MIDI LEARN",
               "black keys 1 to 4: mute a track; 5 to 8: solo it; 9: fill; 10: one-bar fill; 11: tap tempo; white keys: mute a PULSE sound; OCT+: MIDI LEARN")),
    dict(key="SAVE", count=True, pages=[
        ("PROJECT", ["SAVE", "NEW", "LOAD", ""], "sauvegarder, créer ou recharger le projet",
     "save, create or reload the project", None),
        ("USER", ["SLOT", "LOAD", "ERASE", "SAVE"], "vos 32 sons : la case, charger, effacer, sauvegarder",
     "your 32 sounds: slot, load, erase, save", None),
        ("PATTERNS", ["PAT", "ERASE", "LOAD", "SAVE"], "un pattern : effacer, recharger, sauvegarder",
     "a pattern: erase, reload, save", None),
        ("TOOLS", ["CLRSQ", "INIT", "", ""], "vider le pattern, remettre le son à zéro",
     "empty the pattern, reset the sound", None)],
         home=("CLIPS", "lancer, copier et modifier les clips (chapitre Les clips et le morceau) ; ALGORITHM à droite : l'écran SONG, puis SELECT : les pages ci-dessus",
               "launch, copy and edit the clips (chapter Clips and the song); ALGORITHM right: the SONG screen, then SELECT: the pages above"),
         hold=("PROJECT", "1 s : sauvegarde le projet",
               "1 s: saves the project")),
]

# PULSE's own pages under the buttons' names (the cards say them in their "drums" line; the index lists their knobs)
PULSE_PAGES = {
    "EDIT": [("SOUND", ["SOUND", "TUNE", "LOFI", "LEVEL"]), ("SOURCE", ["MODEL", "PITCH", "WAVE", "RATIO"]),
             ("HIT", ["PUNCH", "SWEEP", "SNAP", "CLICK"]), ("MIX", ["PAN", "VELO", "CHOKE", "GRIT"])],
    "SEL": [("KIT", ["KIT", "LEVEL", "REVERB", "PAN"]), ("KIT 2", ["TUNE", "DEC"])],
    "LFO": [("FILTER", ["TONE", "RESO", "TYPE", "DRIVE"])],
    "ENV": [("AMP", ["ATTACK", "DECAY", "CURVE", "BEND"])],
}
# the 4th knob of SOURCE and MIX is named after the model
PULSE_NAMES = {"RATIO": ["FM RAT", "COLOUR", "SPREAD", "BODY"], "GRIT": ["FM", "NOISE", "RING", "WASH", "ROOM"], "PUNCH": ["PUNCH", "CLAPS"], "SWEEP": ["SWEEP", "SPREAD"]}

OTHERS = {
    "fr": [("ALGORITHM", "tourné : choisit la piste ; sur l'écran CLIPS, à droite : SONG"),
           ("PRESETS", "tourné : choisit le son dans la liste SOUNDS"),
           ("SELECT", "tourné : page suivante ou précédente ; sur l'écran CLIPS : les scènes ; sur l'écran TRACKS : le tempo"),
           ("KNOB 1–4", "les quatre valeurs affichées"),
           ("PLAY", "lecture et arrêt"), ("REC", "enregistrement ; tenu 2 s : efface le clip de la piste"),
           ("OCT− OCT+", "l'octave du clavier ; sur PULSE, tenus : frappe douce ou forte")],
    "en": [("ALGORITHM", "turned: chooses the track; on the CLIPS screen, right: SONG"),
           ("PRESETS", "turned: chooses the sound in the SOUNDS list"),
           ("SELECT", "turned: next or previous page; on the CLIPS screen: the scenes; on the TRACKS screen: the tempo"),
           ("KNOB 1–4", "the four values shown"),
           ("PLAY", "play and stop"), ("REC", "record; held 2 s: erases the track's clip"),
           ("OCT− OCT+", "the keyboard's octave; on PULSE, held: soft or hard hits")],
}

T = {
    "fr": dict(tap="TAPÉ", hold="TENU", drums="SUR PULSE", home="EN PREMIER", go="Y ALLER", tapped="tapé", until="jusqu'à",
               knob="KNOB", other="ENCODEURS ET AUTRES BOUTONS", engine="propres à chaque piste",
               ),
    "en": dict(tap="TAPPED", hold="HELD", drums="ON PULSE", home="FIRST", go="GET THERE", tapped="tapped", until="to",
               knob="KNOB", other="ENCODERS AND OTHER BUTTONS", engine="different on each track",
               ),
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
SPLIT_KB = {"OMNI": ("SPLIT", "SPLIT 2"), "SPLIT": ("OMNI", "OMNI 2", "OMNI 3"), "HARP": ("SPLIT", "SPLIT 2")}   # (HARP: ARP's pages while OMNI is on)


def _counted(b, track, page=""):
    away = SPLIT_KB.get(page.split(" ")[0], ("OMNI 2", "OMNI 3", "SPLIT 2", "HARP", "HARP 2", "HARP 3"))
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


def place(b, p):
    """a page's place on each of its tracks: [('4/5', ['ACID'])]"""
    pos = {}
    for t in p[4] or ("DUST", "HALO", "ACID", "PULSE"):
        c = _counted(b, t, p[0])
        if p in EDIT_ENGINE and t == "DUST":
            n = [q for q in EDIT_ENGINE if t in q[4]].index(p) % 2 + 1
        elif p in c:
            n = c.index(p) + 1
        else:
            continue
        if len(c) > 1:
            pos.setdefault(f"{n}/{len(c)}", []).append(t)
    return list(pos.items())


def path(lang, key, page):
    L = T[lang]
    w = where(key, page) if page else ""
    tail = f" {L['until']} <b>{html.escape(page)}</b> <i>{w}</i>" if page else ""
    return f'<p class="path"><span class="pl">{L["go"]}</span><kbd>{key}</kbd> {L["tapped"]}{tail}</p>'


def _knobs(ks):
    ks = [k for k in ks if k]
    return f'<span class="kn">{" · ".join(html.escape(k) for k in ks)}</span>' if ks else ""


def card(lang, b):
    L = T[lang]
    d = 2 if lang == "en" else 1
    rows = []
    if b.get("engine"):
        rows.append(f'<li><b>1–2</b><i></i><em>{L["engine"]} : sur DUST, SAMPLE et TONE, SLICE et PLAY, ou KIT et PLAY ; sur HALO, PAD ; sur ACID, 303 et MORE</em></li>'
                    if lang == "fr" else
                    f'<li><b>1–2</b><i></i><em>{L["engine"]} : on DUST, SAMPLE and TONE, SLICE and PLAY, or KIT and PLAY; on HALO, PAD; on ACID, 303 and MORE</em></li>')
    for p in b["pages"]:
        ps = place(b, p) if b["count"] else []
        w = ps[0][0] if len(ps) == 1 else ""
        # several places: a line of its own under the page's text
        wh = "".join(f'<span class="wh">{", ".join(ts)} : {n}</span>' if lang == "fr" else f'<span class="wh">{", ".join(ts)}: {n}</span>' for n, ts in ps) if len(ps) > 1 else ""
        rows.append(f'<li><b>{html.escape(p[0])}</b><i>{w}</i>{_knobs(p[1])}<em>{html.escape(p[d + 1])}{wh}</em></li>')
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
                ps = place(b, p) if b["count"] else []
                w = ", ".join((f"{'/'.join(ts)} " if len(ps) > 1 or p[4] and len(p[4]) < 3 else "") + n for n, ts in ps) or "/".join(p[4] or ())
                ent.setdefault(k, []).append(f'<kbd>{b["key"]}</kbd> {html.escape(p[0])} {w} · K{i + 1}')
        dp = PULSE_PAGES.get(b["key"], [])
        for n, (name, ks) in enumerate(dp):
            for i, k in enumerate(ks):
                for kk in PULSE_NAMES.get(k, [k]):
                    at = f" {n + 1}/{len(dp)}" if len(dp) > 1 else ""
                    ent.setdefault(kk, []).append(f'<kbd>{b["key"]}</kbd> {name} PULSE{at} · K{i + 1}')
    rows = "".join(f'<li><b>{html.escape(k)}</b> {" ; ".join(dict.fromkeys(v))}</li>' for k, v in sorted(ent.items(), key=lambda e: e[0].lstrip("0123456789")))
    return f'<ul class="kindex">{rows}</ul>'
