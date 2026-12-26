#!/usr/bin/env python3
"""The CC map (any controller) and the MiniLab 3 sheet, FR and EN: the manual's two last annexes (build.py takes them:
annex), and given apart too, as the sheets one keeps by the controller.

    pip install markdown        (and Node with Playwright, Chromium)
    python3 docs/manual/midi.py     -> build/manual/LoVE-{carte-MIDI,MiniLab3}-FR.pdf, LoVE-{MIDI-map,MiniLab3}-EN.pdf

The CC numbers follow app/midi.c (midi_cc, midi_cc_place) and fw/main.c (midi_control, drum_cc, surf_note)."""
import os, re, subprocess, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(os.path.dirname(os.path.dirname(HERE)), "build", "manual")
LANG = "fr"


def F(fr, en):
    return en if LANG == "en" else fr


CLS = {"DUST": "ch-sample", "HALO": "ch-pad", "ACID": "ch-bass", "PULSE": "ch-drums", "MAIN": "ch-love"}
DRUMS = "KICK KICK2 SNARE CLAP HAT OPEN PEDAL RIM SNR2 TOML TOMH CRASH RIDE SHAKE CONGA BELL".split()
PUNCH = "1/4 1/8 1/16 1/32 STUT REV STOP HALF LP HP PHONE CRUSH ALIAS GATE ECHO WOBBL -LOW -MID -HIGH RWND OCT+ FLANG PAN FREEZ 8T MONO FADE".split()


def cc(place):
    """midi_cc_place, the other way: the CC of a place of the full map"""
    return place + 39 if place < 25 else place + 52 if place < 39 else place + 63


def table(head, rows):
    return ("<table><thead><tr>" + "".join(f"<th>{h}</th>" for h in head) + "</tr></thead><tbody>"
            + "".join("<tr>" + "".join(f"<td>{c}</td>" for c in r) + "</tr>" for r in rows) + "</tbody></table>")


def pages(parts, label):
    """the sheets given apart: each part a page of its colour"""
    return "".join(f'<section class="chapter {cls}"><header class="chead"><div class="clabel">{label}</div><h1>{title}</h1>'
                   f'<div class="cbar"><i></i><i></i><i></i><i></i></div></header>{h}</section>' for cls, title, h in parts)


def annex(parts):
    """the same in the manual: the parts one after the other in its annex, their titles a step down"""
    down = lambda h: re.sub(r"<(/?)h2>", r"<\1h3>", h)
    return "".join((f'<h2 class="newpage">{t}</h2>' if k else f"<h2>{t}</h2>" if len(parts) > 1 else "") + down(h) for k, (_, t, h) in enumerate(parts))


def doc(name, foot, body):
    style = open(os.path.join(HERE, "fonts", "fonts.css")).read() + open(os.path.join(HERE, "style.css")).read()
    os.makedirs(OUT, exist_ok=True)
    with tempfile.NamedTemporaryFile("w", suffix=".html", dir=HERE, delete=False, encoding="utf-8") as f:
        f.write(f'<!doctype html><html lang="{LANG}"><head><meta charset="utf-8"><title>{foot}</title><style>{style}'
                f'.chapter:first-child{{break-before:auto}}</style></head><body>{body}</body></html>')
    try:
        subprocess.run(["node", os.path.join(HERE, "render.js"), f.name, os.path.join(OUT, name), foot], check=True)
    finally:
        os.unlink(f.name)
    print(os.path.join(OUT, name))


# ---- the CC map
E = {"DUST": ["", "TUNE (SAMPLE) · SLICES", "BITS · START", "LOOP · PITCH", "CUT · TRIG", "BACK (SLICE)", "DRIVE · DECAY", "TONE (SLICE)"],
     "HALO": ["ALG", "GRIT", "BRIGHT", "RATIO", "MOTION", "VELO", "WIDTH", "SOUND"],
     "ACID": ["CUT", "RES", "ENV", "DEC", "ACCENT", "WAVE", "DRIVE", "SLIDE"]}
# places 8.. of a synth: (DUST, HALO, ACID)
REST = [("ATK", "ATK", "SOFT"), ("DEC", "DEC", "ACCDEC"), ("SUS", "SUS", "PW"), ("REL", "REL", "SAT"), ("ENV > FILTER", "", ""), ("ENV > PITCH", "ENV > PITCH", ""),
        ("", "", ""), ("TRIM",) * 3, ("LFO RATE",) * 3, ("LFO WAVE",) * 3, ("LFO PHASE",) * 3, ("LFO FADE",) * 3,
        ("LFO > PITCH", "LFO > PITCH", ""), ("LFO > FILTER",) * 3, ("", "LFO > FB", ""), ("LFO > AMP", "LFO > AMP", "FM"),
        ("LFO SYNC",) * 3, ("LFO TRIG",) * 3, ("LFO POL",) * 3, ("ENV SYNC", "", "RANGE"), ("VOICES",) * 3, ("GLIDE", "GLIDE", ""),
        ("GLIDE TYPE", "GLIDE TYPE", "DIST"), ("NOTE",) * 3, ("ALLOC", "ADSR ON / OFF", "ALLOC"), ("DETUNE", "DETUNE", ""), ("", "", "FILTER (DIODE PURE ANALOG)"),
        ("DST",) * 3, ("INSERT TYPE",) * 3, ("INSERT KNOB 2",) * 3, ("INSERT KNOB 3",) * 3, ("INSERT KNOB 4",) * 3,
        ("INSERT MIX",) * 3, ("TRANCE MODE",) * 3, ("TRANCE PAT",) * 3, ("TRANCE RATE",) * 3, ("TRANCE DEPTH",) * 3,
        ("", "ATK", "SUB"), ("", "DEC", "TRACK"), ("", "SUS", "MUFFLE")]


def ccmap(lang):
    global LANG
    LANG = lang
    b = (F('<p>Chaque réglage a <b>un seul CC</b>, le même pour tous les contrôleurs. Choisissez le <b>canal</b> de la piste, puis le <b>CC</b> du réglage. '
           'Rien à régler sur la FM-1 : MIDI IN reste sur <b>TRACKS</b>.</p>',
           '<p>A setting has <b>one CC</b>, the same whatever the controller. Pick the track’s <b>channel</b>, then the setting’s <b>CC</b>. '
           'Nothing to set on the FM-1: MIDI IN stays on <b>TRACKS</b>.</p>')
         + F("<h2>Les canaux</h2>", "<h2>Channels</h2>")
         + table([F("Canal", "Channel"), F("Piste", "Track"), F("Ce qui se passe", "What happens")], [
             ["1 · 2 · 3 · 4", "DUST · HALO · ACID · PULSE", F("pour un ordinateur ou un séquenceur. La valeur s’applique tout de suite et l’écran ne change pas. PULSE écoute aussi le canal 10",
                                                                "the value applies at once, the screen stays as it is: for a computer or a sequencer (PULSE listens to channel 10 too)")],
             ["11 · 12 · 13 · 14", "DUST · HALO · ACID · PULSE", F("pour un contrôleur que vous tenez en main. La FM-1 passe sur la piste et l’écran affiche les réglages, jusqu’à 4 à la fois. Chaque réglage part de sa valeur actuelle, sans saut",
                                                                    "for a controller in your hands: the FM-1 goes to the track, a value starts from where it stands and follows the knob from the first step, the screen shows up to 4 settings at a time")],
             ["15", F("les pads", "the pads"), F("punch-ins, clips, scènes, accords", "punch-ins, clips, scenes, chords")]])
         + '<div class="tip"><p>' + F('<b>Clavier</b> : sur l’entrée MIDI TRS, laissez-le sur le canal 1 pour jouer la piste choisie. '
                                     'Si un séquenceur joue aussi les canaux 2 à 4, le canal 1 joue DUST.',
                                     '<b>Keyboard</b>: leave it on channel 1: it plays the chosen track. (A sequencer that plays channels 2 to 4 too: channel 1 is then DUST.) '
                                     'This holds for a controller plugged into the TRS MIDI in.') + '</p></div>'
         + F("<h2>Les CC communs à toutes les pistes</h2>", "<h2>CCs shared by every track</h2>")
         + table(["CC", F("Réglage", "Setting"), F("À savoir", "Good to know")], [
             ["7 · 11", "LEVEL", F("volume de la piste", "the track’s volume")], ["10", "PAN", F("64 = centre", "64 = centre")],
             ["14", "LO CUT", F("0 = ouvert", "0 = open")], ["19", "HI CUT", F("127 = ouvert", "127 = open")],
             ["93 · 94 · 91", "CHORUS · DELAY · REVERB", F("les envois vers les effets", "effect sends")], ["1", "MOD", F("dosage du LFO (pas PULSE)", "how much of the LFO is heard (not PULSE)")],
             ["64", "SUSTAIN", F("64 et plus : tenu", "64 or more: held")],
             ["74 · 71", "CUTOFF · RESONANCE", F("le filtre du son. Si le son n’en a pas, CC 74 règle le filtre de la piste (64 = neutre)", "the sound’s, if it has them; CC 74 otherwise sets the track’s filter (64 = neutral)")],
             ["73 · 75 · 72", "ATK · DEC · REL", F("comme CC 47, 48, 50", "as CC 47, 48, 50")],
             ["106 · 107 · 108 · 109", "STOP · PLAY · REC · TAP", F("comme les boutons de la FM-1. Sur le canal 1 de l’entrée TRS seulement", "on channel 1, from the TRS in only: the FM-1’s buttons, on the press")],
             ["114 · 112", "PRESETS", F("comme PRESETS sur la FM-1. Sur le canal 1 de l’entrée TRS seulement. Le gros encodeur du MiniLab envoie 114, ou 112 avec Shift. Quand HALO est en OMNI, 114 change la BANK d’accords", "the MiniLab’s big encoder, turned · with Shift; on channel 1, from the TRS in only: the FM-1’s PRESETS; 114, with HALO on OMNI: the BANK of its chords")],
             ["76 · 5", "LFO RATE · GLIDE", F("comme CC 55, 81", "as CC 55, 81")],
             ["0 + Program Change", F("LE SON", "THE SOUND"), F("DUST : vos cases remplies, dans l’ordre. PULSE : les 10 kits. HALO : les nappes DX7, banques 9 à 11", "DUST: your filled slots, in order; PULSE: its 10 kits; HALO: banks 9 to 11, the DX7 pads")],
             ["120 · 123 · 121", F("TOUT COUPER · REMISE À ZÉRO", "ALL OFF · RESET"), ""]])
         + F("<h2>La table de mixage, sur n’importe quel canal</h2>", "<h2>The mixer, on any channel</h2>")
         + table(["CC", "DUST · HALO · ACID · PULSE"], [["20 · 21 · 22 · 23", "LEVEL"], ["24 · 25 · 26 · 27", F("LO CUT (ACID : RES)", "LO CUT (ACID: RES)")],
                                                         ["28 · 29 · 30 · 31", F("HI CUT (ACID : CUT)", "HI CUT (ACID: CUT)")]]))
    out = [("ch-love", F("Canaux et CC communs", "Channels and shared CCs"), b)]
    rows = [[cc(k), *(E[t][k] or "·" for t in ("DUST", "HALO", "ACID"))] for k in range(8)]
    rows += [[cc(8 + i), *(x or "·" for x in r)] for i, r in enumerate(REST) if any(r)]
    b = (F('<p>Canal 1 ou 11 pour DUST, 2 ou 12 pour HALO, 3 ou 13 pour ACID. Un point veut dire que le réglage n’existe pas sur cette piste. Les noms sont ceux de l’écran.</p>',
           '<p>Channel 1 or 11 for DUST, 2 or 12 for HALO, 3 or 13 for ACID. A dot: this track has no such setting. The names are the screen’s.</p>')
         + table(["CC", "DUST", "HALO", "ACID"], rows)
         + F("<h2>DUST : quatre faders qui suivent le MODE</h2>", "<h2>DUST: four faders that follow the MODE</h2>")
         + table(["CC", "SAMPLE", "SLICE", F("KIT (la case jouée)", "KIT (the cell played)")],
                 [["15", "ATK", "PITCH", "VOLUME"], ["16", "DEC", "DECAY", "PITCH"], ["17", "SUS", "TONE", "DECAY"], ["18", "REL", "START", F("TONE du kit", "the kit’s TONE")]])
         + F('<p>Quand le tableau donne deux noms pour DUST, le premier vaut en mode SAMPLE, le second en SLICE ou KIT. Le son se choisit par Program Change, pas par CC.</p>',
             '<p>In the table, two names with a dot between: in SAMPLE mode, then in SLICE or KIT. The sound itself is picked by Program Change, not by CC.</p>')
         + '<div class="tip"><p>' + F('<b>HALO</b> : ATK, DEC, SUS et REL (CC 108, 109, 110, 50 ; aussi 47, 48, 49) règlent l’enveloppe du son DX7. Chacun part de la valeur d’origine du son. Le son ne change pas tant que vous n’y touchez pas.',
                                     '<b>HALO</b>: ATK, DEC, SUS and REL (CC 108, 109, 110, 50; also 47, 48, 49) set the DX7 sound’s envelope, in real times. Each starts from the sound’s own value, which the screen shows with its curve; untouched, the sound stays as it is.') + '</p></div>')
    out.append(("ch-pad", F("DUST, HALO, ACID : tous les réglages", "DUST, HALO, ACID: every setting"), b))
    b = (F('<p>Canal 4, 10 ou 14.</p><h2>Par groupe</h2>', '<p>Channel 4, 10 or 14.</p><h2>By group</h2>')
         + table([F("Groupe", "Group"), F("Sons", "Sounds"), "Volume", "Decay", "Tone"], [
             ["KICKS", "KICK KICK2", 15, 33, 116], ["SNARES", "SNARE CLAP RIM SNR2", 16, 34, 117],
             ["CYMB", "HAT OPEN PEDAL CRASH RIDE", 17, 35, 118], ["OTHER", "TOML TOMH SHAKE CONGA BELL", 18, 36, 119]])
         + F('<p>Ces réglages s’ajoutent à ceux du kit sans le modifier. Pour retrouver le kit : Volume sur 100, Decay et Tone sur 64. Ils ne sont pas gardés quand vous éteignez la FM-1.</p><h2>Son par son</h2>',
             '<p>On top of the kit, which is left unchanged. Volume: 100 = as the kit. Decay and Tone: 64 = as the kit. These settings are not kept when switched off.</p><h2>Sound by sound</h2>')
         + table([F("Son", "Sound"), F("Note des pads", "Pad note"), "LEVEL", "DECAY", "TONE"], [[d, 36 + i, cc(i), cc(16 + i), cc(32 + i)] for i, d in enumerate(DRUMS)])
         + F('<p>Ces réglages modifient le kit et sont gardés avec le projet. Les notes 36 à 51 fonctionnent toujours sur le canal 14. Sur les canaux 4 et 10, il faut mettre DR MAP sur PADS (menu MIDI 2).</p>',
             '<p>Here the kit is changed, and kept with the project. Notes 36 to 51: always on channel 14; on channels 4 and 10, with DR MAP on PADS (menu MIDI 2).</p>'))
    out.append(("ch-drums", "PULSE", b))
    white = [n for n in range(53, 80) if n % 12 in (0, 2, 4, 5, 7, 9, 11)]; black = [n for n in range(53, 80) if n not in white]
    pk = sorted(list(zip(white, PUNCH)) + list(zip(black, PUNCH[16:])))
    to = F("à", "to")
    b = (table(["Notes", F("Effet", "Effect")], [[f"0 {to} 15", F("clips 1 à 16 de DUST", "DUST’s clips 1 to 16")], [f"16 {to} 31", F("clips 1 à 16 de HALO", "HALO’s clips 1 to 16")],
                                                 [f"32 {to} 47", F("clips 1 à 16 d’ACID", "ACID’s clips 1 to 16")], [f"80 {to} 95", F("clips 1 à 16 de PULSE", "PULSE’s clips 1 to 16")],
                                                 [f"96 {to} 111", F("scènes 1 à 16 (une scène vide n’est pas lancée)", "scenes 1 to 16 (an empty scene is not launched)")],
                                                 [f"112 {to} 119", F("HALO : les 8 accords de la gamme, du 1er degré à l’octave. La gamme et le type d’accord se règlent avec SEL. En OMNI : les 4 accords de la suite A, puis les 4 de la suite B", "the 8 chords of HALO’s scale, from the 1st degree to the octave (scale and chord type: SEL button); on OMNI: the BANK’s two progressions, A then B, 4 chords each")],
                                                 ["120 · 121", F("OMNI · SPLIT : allume un des deux claviers de HALO. Retapez le pad pour l’éteindre", "OMNI · SPLIT, HALO’s two keyboards, one at a time; the same pad again: off")],
                                                 ["122", F("HOLD : l’accord (OMNI) ou la basse (SPLIT) continue", "HOLD: the chord (OMNI) or the bass (SPLIT) goes on")],
                                                 ["123 · 124", F("OMNI : MINOR · 7TH, tant que le pad est tenu ; SPLIT : DROP · EPIC", "OMNI: MINOR · 7TH, while the pad is held; SPLIT: DROP · EPIC")],
                                                 ["125", F("OMNI : AUTO, la suite se joue seule ; SPLIT : FOLLOW (OFF, SNAP, WHITE)", "OMNI: AUTO, the progression plays by itself; SPLIT: FOLLOW (OFF, SNAP, WHITE)")],
                                                 ["126 · 127", F("ARP de HALO (en OMNI : HARP, l’arpégiateur des touches blanches) · ACID suit l’accord ou la basse", "HALO’s ARP (on OMNI: HARP, the white keys’ arpeggiator) · ACID follows the chord or the bass")],
                                                 [f"53 {to} 79", F("punch-ins, actifs tant que le pad est tenu. La force de frappe dose LP, HP, PHONE, CRUSH, ALIAS, ECHO, WOBBL, OCT+, FLANG et PAN", "punch-ins, while the pad is held; how hard it is hit doses LP, HP, PHONE, CRUSH, ALIAS, ECHO, WOBBL, OCT+, FLANG and PAN, the others are always whole")]])
         + F("<h2>Les punch-ins, note par note</h2>", "<h2>The punch-ins, note by note</h2>") + '<div class="punch">' + "".join(f"<span>{n} · {p}</span>" for n, p in pk) + "</div>")
    out.append(("ch-love", F("Les pads, canal 15", "The pads, channel 15"), b))
    return [(c, t, f'<div class="ccmap">{h}</div>') for c, t, h in out]


# ---- the MiniLab 3's programs: knobs (2 rows of 4), faders, pads A, pads B
def progs():
    clip, cell, chord = F("CLIP", "CLIP"), F("CASE", "CELL"), F("ACCORD", "CHORD")
    row = lambda w, a: [f"{w} {i}" for i in range(a, a + 8)]
    return {
        "MAIN": (F("Mixer les quatre pistes, jouer les punch-ins", "Mix the four tracks, play the punch-ins"),
                 ["DUST LO CUT", "HALO LO CUT", "ACID RES", "PULSE LO CUT", "DUST HI CUT", "HALO HI CUT", "ACID CUT", "PULSE HI CUT"],
                 ["DUST", "HALO", "ACID", "PULSE"], "STUT REV STOP LP HP GATE ECHO FREEZ".split(), "1/4 1/8 1/16 1/32 HALF -LOW CRUSH FLANG".split()),
        "DUST": (F("Sampler : les faders suivent le MODE", "Sampler: the faders follow the MODE"), ["BITS", "RATE", "LPF", "INSERT MIX", "DST", "CHORUS", "DELAY", "REVERB"],
                 ["ATK<br>PITCH<br>VOL", "DEC<br>DECAY<br>PITCH", "SUS<br>TONE<br>DECAY", "REL<br>START<br>TONE"], row(cell, 1), row(cell, 9)),
        "HALO": (F("Nappes : un accord par pad", "Pads: a chord on each pad"), ["BRIGHT", "MOTION", "WIDTH", "LFO RATE", "HI CUT", "CHORUS", "DELAY", "REVERB"],
                 ["ATK", "DEC", "SUS", "REL"], row(chord, 1), ["OMNI", "SPLIT", "HOLD", "MINOR<br>DROP", "7TH<br>EPIC", "AUTO<br>FOLLOW", "ARP", "ACID"]),
        "ACID": (F("Basse 303", "303 bass"), ["CUT", "RES", "ENV", "ACCENT", "DRIVE", "CHORUS", "DELAY", "REVERB"],
                 ["DEC", "ACCDEC", "SLIDE", "SUB"], row(clip, 1), row(clip, 9)),
        "PULSE": (F("Batterie : une colonne par groupe", "Drums: a column for each group"), [f"{g} {w}" for w in ("DECAY", "TONE") for g in ("KICKS", "SNARES", "CYMB", "OTHER")],
                  ["KICKS", "SNARES", "CYMB", "OTHER"], DRUMS[:8], DRUMS[8:])}


def minilab(lang):
    global LANG
    LANG = lang
    b = (F('<ol><li>Branchez la sortie <b>MIDI DIN</b> du MiniLab 3 à l’entrée <b>MIDI TRS</b> de la FM-1 (câble DIN 5 broches vers mini-jack TRS, type A).</li>'
           '<li>Dans <b>MIDI Control Center</b> (Arturia, gratuit), importez les 5 fichiers <code>.minilab3</code> fournis avec ce manuel, puis rangez-les dans les emplacements User 1 à 5 : MAIN, DUST, HALO, ACID, PULSE.</li>'
           '<li>Laissez le clavier du MiniLab sur le <b>canal 1</b>. Sur la FM-1, rien à régler.</li></ol>',
           '<ol><li>Plug the MiniLab 3’s <b>DIN MIDI</b> out into the FM-1’s <b>TRS MIDI</b> in (5-pin DIN to TRS mini-jack cable, type A).</li>'
           '<li>In <b>MIDI Control Center</b> (Arturia, free), import the 5 <code>.minilab3</code> files given with this manual, then store them in User slots 1 to 5: MAIN, DUST, HALO, ACID, PULSE.</li>'
           '<li>Leave the MiniLab’s keyboard on <b>channel 1</b>. Nothing to set on the FM-1.</li></ol>')
         + '<div class="tip"><p>' + F('Changez de programme et touchez un potard : la FM-1 et le clavier passent sur cette piste. L’écran affiche le nom et la valeur de ce que vous tournez. '
                                     'Le réglage part de sa valeur actuelle. S’il ne bouge plus dans un sens, tournez dans l’autre.</p><p><b>Le gros encodeur</b> change le son de la piste, comme PRESETS. <b>Shift + pad 2</b> passe des pads A aux pads B, et inversement. <b>Shift + STOP, PLAY ou REC</b> commande la FM-1.',
                                     'Change program and touch a control: the FM-1 goes to the track, and so does the keyboard. The screen names what you turn. '
                                     'A value starts from where it stands, with no jump. Already at its end? Turn the other way. <b>The big encoder</b>: PRESETS, the track’s sound. <b>Shift + pad 2</b>: from pads A to pads B, and back. <b>Shift + STOP, PLAY, REC</b>: the FM-1’s own.') + '</p></div>')
    for t, (sub, kn, fd, a, bb) in progs().items():
        b += (f'<div class="mlp {CLS[t]}"><div class="mt">{t} <small>{sub}</small></div><div class="top"><div class="kn">' + "".join(f"<div><i></i>{x}</div>" for x in kn)
              + '</div><div class="fd">' + "".join(f"<div><i></i>{x}</div>" for x in fd) + '</div></div><div class="pd"><b>PADS A</b>'
              + "".join(f"<span>{x}</span>" for x in a) + '<b>PADS B</b>' + "".join(f"<span>{x}</span>" for x in bb) + "</div></div>")
        if t == "HALO":
            b += F('<p><b>Pads B</b> : tapez OMNI ou SPLIT pour allumer ce clavier, et encore une fois pour l’éteindre. Quand un pad a deux noms, le premier sert en OMNI, le second en SPLIT. MINOR et 7TH agissent tant que vous tenez le pad.</p>'
                   '<p>'
                   '<b>En OMNI</b>, les touches noires jouent les accords : la suite A sur la première octave, la suite B sur la seconde. La dernière touche noire est l’accord surprise. Les touches blanches jouent les notes de l’accord. Les pads A 1 à 4 jouent aussi la suite A, les pads 5 à 8 la suite B. Le gros encodeur choisit la BANK.</p>'
                   '<p>'
                   '<b>En SPLIT</b>, la basse est à gauche, la mélodie à droite. Pour choisir où elles se séparent, tenez SEL sur la FM-1 et tapez une touche du MiniLab.</p>',
                   '<p>Pads B: where a pad has two names, the first is in OMNI (MINOR and 7TH: while the pad is held), the second in SPLIT. OMNI or SPLIT again: off. '
                   '<b>On OMNI</b>, the black keys play the chords, the white keys the notes of the chord: progression A on the first octave, B on the second, whose last black key is the surprise; pads A play the same, 1 to 4 progression A, 5 to 8 progression B; the big encoder picks the BANK, a chord progression by style. '
                   '<b>On SPLIT</b>, the bass is on the left, the melody on the right; on the FM-1, SEL held + a key of the MiniLab: they split there.</p>')
        if t == "DUST":
            b += F('<p>Sous chaque fader de DUST, les trois noms correspondent aux modes SAMPLE, SLICE et KIT, dans cet ordre. En KIT, le fader règle la dernière case jouée.</p>',
                   '<p>The three names under each DUST fader: in SAMPLE mode, in SLICE, in KIT (the last cell played).</p>')
    return [("ch-love", "Arturia MiniLab 3", b)]


if __name__ == "__main__":
    doc("LoVE-carte-MIDI-FR.pdf", "LoVE · carte MIDI", pages(ccmap("fr"), "CARTE MIDI"))
    doc("LoVE-MiniLab3-FR.pdf", "LoVE · MiniLab 3", pages(minilab("fr"), "FICHE CONTRÔLEUR"))
    doc("LoVE-MIDI-map-EN.pdf", "LoVE · MIDI map", pages(ccmap("en"), "MIDI MAP"))
    doc("LoVE-MiniLab3-EN.pdf", "LoVE · MiniLab 3", pages(minilab("en"), "CONTROLLER SHEET"))
