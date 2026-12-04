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
    ("SAMPLE", ["SAMPLE", "TUNE", "BITS", "LOOP"], "DUST en SAMPLE : le jeu de samples, la hauteur, le grain, la boucle",
     "DUST as SAMPLE: the sample set, pitch, grain, loop", ("DUST",)),
    ("TONE", ["CUT", "", "DRIVE", ""], "DUST en SAMPLE : le filtre, la saturation", "DUST as SAMPLE: filter, drive", ("DUST",)),
    ("SLICES", ["SOURCE", "SLICES", "START", "PITCH"], "DUST en SLICE : la source, les tranches, le départ, la hauteur ; l'écran dessine les tranches, celles des 16 pads allumées",
     "DUST as SLICE: source, slices, start, pitch; the screen draws the slices, the 16 on the pads lit", ("DUST",)),
    ("PLAY", ["MODE", "BACK", "DECAY", "TONE"], "DUST en SLICE : comment la tranche joue", "DUST as SLICE: how a slice plays", ("DUST",)),
    ("PAD", ["SOUND", "BRIGHT", "MOTION", "WIDTH"], "HALO : le son DX7, sa brillance, son mouvement (enveloppes plus lentes ou plus vives), sa largeur",
     "HALO: the DX7 sound, its brightness, its motion (slower or quicker envelopes), its width", ("HALO",)),
    ("TONE", ["GRIT", "VELO", "", ""], "HALO : le grain (feedback), la réponse au toucher", "HALO: grit (feedback), touch response", ("HALO",)),
    ("303", ["CUT", "RES", "ENV", "DEC"], "ACID : le filtre et son enveloppe", "ACID: the filter and its envelope", ("ACID",)),
    ("MORE", ["ACCENT", "WAVE", "DRIVE", "SLIDE"], "ACID : accent, onde, saturation, glissé", "ACID: accent, wave, drive, slide", ("ACID",)),
]

BUTTONS = [
    dict(key="HOME", count=False, pages=[
        ("TRACKS", ["SWING", "LEVEL", "STEPS", "PAN"], "les quatre pistes ; tapé encore : reste sur TRACKS",
         "the four tracks; tapped again: stays on TRACKS", None)],
         hold=("MENU", "0,7 s : le menu. SELECT : SCREEN, LIGHTS, AUDIO, SEQ, SYSTEM ; KNOB 1–4 : leurs réglages ; HOME le ferme. "
                       "Tenu + touche blanche 1 OPEN, 3 NEW, 5 SAVE. Une couche tenue + HOME tapé : LOCK",
               "0.7 s: the menu. SELECT: SCREEN, LIGHTS, AUDIO, SEQ, SYSTEM; KNOB 1–4: their settings; HOME closes it. "
               "Held + white key 1 OPEN, 3 NEW, 5 SAVE. A layer held + HOME tapped: LOCK")),
    dict(key="EDIT", count=True, engine=True, pages=[
        ("FILTER", ["FILTER", "TRACK", "FM", "MUFFLE"], "ACID seulement : le filtre (PURE, ANALOG, ANALOG+), son suivi du clavier, la FM de l'oscillateur sur la coupure, l'écrêtage doux du VCA (Devilfish)",
         "ACID only: the filter (PURE, ANALOG, ANALOG+), its key tracking, the oscillator's FM on the cutoff, the VCA's soft clip (Devilfish)", ("ACID",)),
        ("VOICE", ["VOICES", "GLIDE", "MODE", "NOTE"], "POLY, MONO, LEGATO ; le glide ; la priorité",
         "POLY, MONO, LEGATO; glide; priority", ("DUST", "HALO")),
        ("VOICE", ["SUB", "PW", "VOICES", "NOTE"], "ACID : sous-oscillateur carré −1 octave, largeur du carré (WAVE SQR), MONO ou LEGATO, priorité",
         "ACID: square sub-oscillator −1 octave, square width (WAVE SQR), MONO or LEGATO, priority", ("ACID",)),
        ("VOICE 2", ["TRIM", "DETUNE", "PAN", "MUTE"], "le niveau du son, le désaccord, le panoramique, le mute",
         "the sound's level, detune, pan, mute", ("DUST", "HALO")),
        ("VOICE 2", ["ACCDEC", "SOFT", "DECAY", "TRIM"], "ACID : decay des notes accentuées, attaque douce des autres, plage du DEC (303 ou WIDE 30 ms–3 s), niveau",
         "ACID: accented notes' decay, soft attack of the others, DEC's range (303 or WIDE 30 ms–3 s), level", ("ACID",)),
        ("SOUNDS", ["CAT", "PAGE", "MOVE", "FAV"], "la liste numérotée des sons, façon iPod ; les touches ou PRESETS choisissent", "the numbered list of sounds, iPod style; the keys or PRESETS choose", SYNTH)],
         drums=("GRID → KIT → SOUND → SOURCE → FILTER → HIT → AMP → MIX", "sur PULSE, EDIT ouvre les pages de la batterie (comme SEQ)",
                "on PULSE, EDIT opens the drum pages (as SEQ does)"),
         hold=("ERASE", "une touche efface ses notes ; KNOB décalage, longueur, transposition ; OCT− annule, OCT+ refait. "
                        "PULSE : + touche noire, MUTE d'un son",
               "a key erases its notes; KNOB shift, length, transpose; OCT− undoes, OCT+ redoes. PULSE: + a black key, a sound's MUTE")),
    dict(key="SEQ", count=True, pages=[
        ("NOTES", ["STEP", "NOTE", "LEN", "FORCE"], "le piano roll ; OCT+ tenu : la fiche de la note", "the piano roll; OCT+ held: the note's sheet", SYNTH),
        ("PATTERN", ["LEN", "DIV", "SWING", "GATE"], "la longueur, la vitesse, le swing, la durée des notes", "length, speed, swing, note length", None),
        ("SONG", [], "le morceau, sur un écran à lui (non compté)", "the song, on a screen of its own (not counted)", None)],
         drums=("GRID → KIT → SOUND → SOURCE → FILTER → HIT → AMP → MIX → PATTERN → SONG", "sur PULSE : la grille, le kit, chaque son, sa source, son filtre, son attaque, son ampli, son mix, puis PATTERN et SONG",
                "on PULSE: the grid, the kit, each sound, its source, filter, hit, amp, mix, then PATTERN and SONG"),
         hold=("STEPS", "une touche par pas ; un pas tenu : KNOB note, vélocité, ratchet, nudge ; PRESETS un lock",
               "one key a step; a step held: KNOB note, velocity, ratchet, nudge; PRESETS a lock")),
    dict(key="FX", count=True, pages=[
        ("FX", ["DST", "CHO", "DLY", "REV"], "les envois de la piste", "the track's sends", None),
        ("FILTER", ["FILT", "", "", ""], "le filtre de la piste, un seul bouton (gauche passe-bas, droite passe-haut)",
         "the track's one-knob filter (left low-pass, right high-pass)", None),
        ("SLICER", ["SLCR", "PAT", "RATE", "DEPTH"], "le hacheur rythmique de la piste", "the track's rhythmic chopper", None),
        ("INSERT", ["TYPE", "A", "B", "C"], "l'effet d'insert de la piste", "the track's insert effect", None),
        ("INSERT 2", ["MIX", "", "", ""], "sa balance", "its balance", None),
        ("DLY", ["TIME", "FDBK", "COLR", "MIX"], "le delay partagé ; TIME après 1/4. : les mêmes durées en ping-pong (PING, l'écho passe d'un côté à l'autre)",
         "the shared delay; TIME past 1/4.: the same times in ping-pong (PING, the echo bounces side to side)", None),
        ("REV/CHO", ["SIZE", "DAMP", "CRT", "CDP"], "la reverb et le chorus partagés", "the shared reverb and chorus", None)],
         hold=("PUNCH", "une touche tenue : un des 27 punch-ins sur tout le mix ; OCT− REV THROW, OCT+ ECHO THROW",
               "a key held: one of the 27 punch-ins on the whole mix; OCT− REV THROW, OCT+ ECHO THROW")),
    dict(key="ENV", count=True, pages=[
        ("ENV", ["ATK", "DEC", "SUS", "REL"], "l'enveloppe du son", "the sound's envelope", None),
        ("ENV DEST", ["FILTER", "PITCH", "FB", "SYNC"], "où elle va : filtre, hauteur, feedback (HALO) ; SYNC : calée au tempo", "where it goes: filter, pitch, feedback (HALO); SYNC: in tempo", None)]),
    dict(key="LFO", count=True, pages=[
        ("LFO", ["RATE", "WAVE", "PHASE", "FADE"], "le LFO", "the LFO", None),
        ("LFO 2", ["SYNC", "TRIG", "POL", ""], "calé au tempo, redéclenché, polarité", "tempo sync, retrigger, polarity", None),
        ("LFO DEST", ["PITCH", "FILTER", "FB", "AMP"], "ses profondeurs : hauteur, filtre, feedback (HALO), volume", "its depths: pitch, filter, feedback (HALO), volume", None)]),
    dict(key="SEL", count=True, pages=[
        ("SEL", ["ROOT", "SCALE", "KEYS", "CHORD"], "tonalité, gamme, KEYS (OFF, SNAP, WHITE), accord", "key, scale, KEYS (OFF, SNAP, WHITE), chord", None),
        ("SEL 2", ["PITCH", "STRUM", "SMOOTH", ""], "transposition, strum, conduite des voix", "transpose, strum, voice leading", None)],
         hold=("KEY", "les accords sur les blanches, les CHORD+ sur les noires", "chords on the white keys, CHORD+ on the black")),
    dict(key="ARP", count=True, pages=[
        ("ARP", ["MODE", "RATE", "OCT", "GATE"], "l'arpégiateur (15 modes)", "the arpeggiator (15 modes)", None),
        ("ARP 2", ["SWING", "PROB", "HOLD", "ORDER"], "swing, probabilité, maintien, ordre", "swing, probability, hold, order", None)],
         drums=("MIXER → FILTERS → ENVELOPES", "sur PULSE, ARP ouvre la vue des 16 sons : le mixer (LEVEL, PAN, MUTE), les filtres (TONE, RESO, TYPE), les enveloppes (ATTACK, DECAY, CURVE) ; KNOB 1 choisit le son",
                "on PULSE, ARP opens the 16 sounds at a glance: the mixer (LEVEL, PAN, MUTE), filters (TONE, RESO, TYPE), envelopes (ATTACK, DECAY, CURVE); KNOB 1 picks the sound"),
         hold=("ROLL", "+ une touche : la note répétée sur la grille", "+ a key: the note repeated on the grid")),
    dict(key="GLO", count=True, pages=[
        ("GLOBAL", ["BPM", "SWING", "CLICK", ""], "tempo, swing, clic", "tempo, swing, click", None),
        ("MASTER", ["VINYL", "DUCK", "FILT", "ROLL"], "le bus master", "the master bus", None),
        ("DUCK", ["DUST", "HALO", "ACID", "LEN"], "la pompe sous le kick, par piste", "the pump under the kick, per track", None),
        ("GLUE", ["GLUE", "TRACK", "GLUED", "GR DB"], "le compresseur de bus", "the bus compressor", None),
        ("COLOUR", ["TILT", "LOW", "DRIVE", "GR DB"], "la couleur du master : aigus/graves, bas, saturation", "the master's colour: tilt, lows, drive", None),
        ("SYSTEM", ["OUT", "SYNC", "IN", "CPU"], "le MIDI en bref, la charge (moyenne/pire depuis l'allumage)", "MIDI at a glance, the load (mean/worst since power-on)", None),
        ("DRUMS", ["CH", "LVL", "REV", "DLY"], "la batterie au mix", "the drums in the mix", None),
        ("TEXTURE", ["SRC", "LEVEL", "TONE", "MOVE"], "le fond sonore", "the sound bed", None),
        ("TEXTURE 2", ["RATE", "WHEN", "DUCK", ""], "son mouvement, quand il joue", "its movement, when it plays", None),
        ("MIDI", ["IN", "GOT", "OUT", "BEND"], "entrée, sortie, pitch bend", "in, out, pitch bend", None),
        ("MIDI 2", ["FX CH", "DR MAP", "REMOTE", "CLOCK"], "les canaux des punch-ins et de REMOTE, les notes de batterie, l'horloge",
         "the punch-in and REMOTE channels, the drum notes, the clock", None),
        ("REC", ["TRACK", "START", "", ""], "changer de piste en enregistrant ; ce qui lance une prise",
         "changing track while recording; what starts a take", None)],
         hold=("MIX", "mutes, solos, fill, tap tempo ; KNOB 1–4 les niveaux. GLO + F#3 : MIDI LEARN",
               "mutes, solos, fill, tap tempo; KNOB 1–4 the levels. GLO + F#3: MIDI LEARN")),
    dict(key="SAVE", count=True, pages=[
        ("PRESETS", ["SOUND", "ENG", "", "FAV"], "le son, son moteur, favori", "the sound, its engine, favourite", None),
        ("USER", ["SLOT", "LOAD", "ERASE", "SAVE"], "vos sons : une case, charger, effacer, sauver", "your sounds: a slot, load, erase, save", None),
        ("PATTERNS", ["PAT", "ERASE", "LOAD", "SAVE"], "un pattern : effacer, recharger, sauver", "a pattern: erase, reload, save", None),
        ("TOOLS", ["CLRSQ", "INIT", "", "NEW"], "vider la séquence, son initial, projet neuf", "clear the sequence, initial sound, new project", None)],
         home=("LAUNCH → PROJECT", "sur TRACKS (ou les pages de PULSE) : l'écran de lancement, grille pistes × scènes comme l'éditeur, mains libres : le clavier est la grille, 4 touches blanches par piste (1-4 DUST, 5-8 HALO, 9-12 ACID, 13-16 PULSE) = ses 4 scènes, relâchée, elle lance ce clip à la mesure (sur une case vide : un clip neuf, gardé avec le projet ; le clip qui joue : il s'arrête à la mesure, encore : il repart ; un clip quitté garde ses changements ; tenu + le fa♯ de droite : revient tel qu'au lancement) ; les 4 premières noires lancent les scènes entières ; tenir un clip (ou une scène) et taper un autre : copié là ; SELECT à droite : l'écran SONG (1 SONG, 2 SONG REC) ; ALGORITHM fait défiler les 8 scènes (4 sur le clavier) ; le clip qui joue plein avec sa progression, celui qui attend clignote); tapé encore : PROJECT, KNOB 1 SAVE, 2 NEW, 3 LOAD",
               "on TRACKS (or PULSE's pages): the launch screen, a tracks × scenes grid as in the editor, hands free: the keyboard is the grid, 4 white keys a track (1-4 DUST, 5-8 HALO, 9-12 ACID, 13-16 PULSE) = its 4 scenes, let go, it launches that clip on the bar (on an empty cell: a new clip, kept with the project; the clip playing: it stops on the bar, again: it comes back; a clip left keeps its changes; held + the F♯ on the right: back as it was when launched); the first 4 black keys launch the whole scenes; hold a clip (or a scene) and tap another: copied there; SELECT right: the SONG screen (1 SONG, 2 SONG REC); ALGORITHM scrolls the 8 scenes (4 on the keys); the clip playing full with its progress, the one waiting blinks); tapped again: PROJECT, KNOB 1 SAVE, 2 NEW, 3 LOAD"),
         hold=("LAUNCH", "les mêmes touches tant que SAVE est tenu ; plusieurs scènes (touches noires) : une chaîne",
               "the same keys while SAVE is held; several scenes (black keys): a chain")),
]

OTHERS = {
    "fr": [("ALGORITHM", "tourné : la piste (1 DUST, 2 HALO, 3 ACID, 4 PULSE), s'arrête aux bouts"),
           ("PRESETS", "tourné : le son de la piste ; ouvre SOUNDS"),
           ("SELECT", "tourné : la page précédente ou suivante du bouton ouvert ; une couche tenue : le tempo"),
           ("KNOB 1–4", "les quatre valeurs affichées en haut de l'écran ; celle qui bouge, en grand au milieu"),
           ("PLAY", "lecture, arrêt"), ("REC", "enregistrement ; tenu 2 s : la piste effacée"),
           ("OCT− OCT+", "l'octave ; PULSE : tenus, frappe douce ou forte")],
    "en": [("ALGORITHM", "turned: the track (1 DUST, 2 HALO, 3 ACID, 4 PULSE), stops at the ends"),
           ("PRESETS", "turned: the track's sound; opens SOUNDS"),
           ("SELECT", "turned: the open button's previous or next page; with a layer held: the tempo"),
           ("KNOB 1–4", "the four values along the top of the screen; the one moving, large in the middle"),
           ("PLAY", "play, stop"), ("REC", "record; held 2 s: the track erased"),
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


def _counted(b, track):
    return [p for p in _pages(b, track) if p[0] != "SONG"]


def where(key, page):
    """'4/11' or, where the tracks differ, 'DUST HALO 3/5 · ACID 4/6'"""
    b = _btn(key)
    eng = [p for p in EDIT_ENGINE if p[0] == page and key == "EDIT"]
    if eng:   # EDIT 1 or 2: the engine's page, numbered among five (ACID: six)
        i = EDIT_ENGINE.index(eng[0]) % 2 + 1
        return f"{i}/{6 if eng[0][4] == ('ACID',) else 5}"
    pos = {}
    for t in ("DUST", "HALO", "ACID", "PULSE"):
        c = _counted(b, t)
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
    a, b = w.split(" · ")
    return f'{a.rsplit(" ", 1)[1]} ({b})'


def _knobs(ks):
    ks = [k for k in ks if k]
    return f'<span class="kn">{" · ".join(html.escape(k) for k in ks)}</span>' if ks else ""


def card(lang, b):
    L = T[lang]
    d = 2 if lang == "en" else 1
    rows = []
    if b.get("engine"):
        rows.append(f'<li><b>1–2</b><i></i><em>{L["engine"]} (DUST : SET · TONE ou CUT · PLAY ; HALO : OPS · PATCH ; ACID : 303 · MORE)</em></li>'
                    if lang == "fr" else
                    f'<li><b>1–2</b><i></i><em>{L["engine"]} (DUST: SET · TONE or CUT · PLAY; HALO: OPS · PATCH; ACID: 303 · MORE)</em></li>')
    for p in b["pages"]:
        w = where(b["key"], p[0]) if b["count"] and p[0] != "SONG" else ""
        extra = ""
        if " · " in w:   # EDIT: ACID has a page more; SAVE: PULSE a page less
            main, other = w.split(" · ")
            w, extra = main.rsplit(" ", 1)[1], f" · {other}"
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
