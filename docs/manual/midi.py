#!/usr/bin/env python3
"""The two MIDI documents given with the manual, in French: the CC map (any controller) and the MiniLab 3 sheet.

    pip install markdown        (and Node with Playwright, Chromium)
    python3 docs/manual/midi.py     -> build/manual/LoVE-carte-MIDI-FR.pdf, LoVE-MiniLab3-FR.pdf

The CC numbers follow app/midi.c (midi_cc, midi_cc_place) and fw/main.c (midi_control, drum_cc, surf_note)."""
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build import HERE, OUT, render

COL = {"DUST": "--sample", "HALO": "--pad", "ACID": "--bass", "PULSE": "--drums", "MAIN": "--love"}
CLS = {"DUST": "ch-sample", "HALO": "ch-pad", "ACID": "ch-bass", "PULSE": "ch-drums", "MAIN": "ch-love"}
DRUMS = "KICK KICK2 SNARE CLAP HAT OPEN PEDAL RIM SNR2 TOML TOMH CRASH RIDE SHAKE CONGA BELL".split()
PUNCH = "1/4 1/8 1/16 1/32 STUT REV STOP HALF LP HP PHONE CRUSH ALIAS GATE ECHO WOBBL -LOW -MID -HIGH RWND OCT+ FLANG PAN FREEZ 8T MONO FADE".split()


def cc(place):
    """midi_cc_place, the other way: the CC of a place of the full map"""
    return place + 39 if place < 25 else place + 52 if place < 39 else place + 63


def table(head, rows):
    return ("<table><thead><tr>" + "".join(f"<th>{h}</th>" for h in head) + "</tr></thead><tbody>"
            + "".join("<tr>" + "".join(f"<td>{c}</td>" for c in r) + "</tr>" for r in rows) + "</tbody></table>")


def chapter(cls, label, title, html):
    return (f'<section class="chapter {cls}"><header class="chead"><div class="clabel">{label}</div><h1>{title}</h1>'
            f'<div class="cbar"><i></i><i></i><i></i><i></i></div></header>{html}</section>')


def doc(name, foot, body, css=""):
    style = open(os.path.join(HERE, "fonts", "fonts.css")).read() + open(os.path.join(HERE, "style.css")).read() + css
    os.makedirs(OUT, exist_ok=True)
    with tempfile.NamedTemporaryFile("w", suffix=".html", dir=HERE, delete=False, encoding="utf-8") as f:
        f.write(f'<!doctype html><html lang="fr"><head><meta charset="utf-8"><title>{foot}</title><style>{style}'
                f'.chapter:first-child{{break-before:auto}}</style></head><body>{body}</body></html>')
    try:
        render(f.name, os.path.join(OUT, name), foot)
    finally:
        os.unlink(f.name)
    print(os.path.join(OUT, name))


# ---- the CC map
E = {"DUST": ["", "TUNE (SAMPLE) · SLICES", "BITS · START", "LOOP · PITCH", "CUT · TRIG", "BACK (SLICE)", "DRIVE · DECAY", "TONE (SLICE)"],
     "HALO": ["ALG", "GRIT", "BRIGHT", "RATIO", "MOTION", "VELO", "WIDTH", "SOUND"],
     "ACID": ["CUT", "RES", "ENV", "DEC", "ACCENT", "WAVE", "DRIVE", "SLIDE"]}
# places 8.. of a synth: (DUST, HALO, ACID)
REST = [("ATK", "", "SOFT"), ("DEC", "", "ACCDEC"), ("SUS", "", "PW"), ("REL", "REL", "SAT"), ("ENV > FILTER", "", ""), ("ENV > PITCH", "ENV > PITCH", ""),
        ("", "", ""), ("TRIM",) * 3, ("LFO RATE",) * 3, ("LFO WAVE",) * 3, ("LFO PHASE",) * 3, ("LFO FADE",) * 3,
        ("LFO > PITCH", "LFO > PITCH", ""), ("LFO > FILTER",) * 3, ("", "LFO > FB", ""), ("LFO > AMP", "LFO > AMP", "FM"),
        ("LFO SYNC",) * 3, ("LFO TRIG",) * 3, ("LFO POL",) * 3, ("ENV SYNC", "", "RANGE"), ("VOICES",) * 3, ("GLIDE", "GLIDE", ""),
        ("GLIDE TYPE", "GLIDE TYPE", ""), ("NOTE",) * 3, ("ALLOC",) * 3, ("DETUNE", "DETUNE", ""), ("", "", "FILTER (DIODE PURE ANALOG)"),
        ("DST",) * 3, ("INSERT TYPE",) * 3, ("INSERT KNOB 2",) * 3, ("INSERT KNOB 3",) * 3, ("INSERT KNOB 4",) * 3,
        ("INSERT MIX",) * 3, ("TRANCE MODE",) * 3, ("TRANCE PAT",) * 3, ("TRANCE RATE",) * 3, ("TRANCE DEPTH",) * 3,
        ("", "ATK", "SUB"), ("", "DEC", "TRACK"), ("", "SUS", "MUFFLE")]


def ccmap():
    b = ('<p>Un réglage a <b>un seul CC</b>, le même quel que soit le contrôleur. Choisissez le <b>canal</b> de la piste, puis le <b>CC</b> du réglage. '
         'Rien à régler sur la FM-1 : MIDI IN reste sur <b>TRACKS</b>.</p><h2>Les canaux</h2>'
         + table(["Canal", "Piste", "Ce qui se passe"], [
             ["1 · 2 · 3 · 4", "DUST · HALO · ACID · PULSE", "la valeur s’applique tout de suite, l’écran ne change pas : pour un ordinateur ou un séquenceur (PULSE écoute aussi le canal 10)"],
             ["11 · 12 · 13 · 14", "DUST · HALO · ACID · PULSE", "pour un contrôleur que l’on a en main : la FM-1 passe sur la piste, le potard agit quand il rejoint la valeur en place, l’écran montre jusqu’à 4 réglages à la fois"],
             ["15", "les pads", "punch-ins, clips, scènes, accords (dernière page)"]])
         + '<div class="tip"><p><b>Clavier</b> : laissez-le sur le canal 1. Dès qu’un contrôle des canaux 11 à 15 (ou CC 20 à 31) a été touché, il joue la piste choisie. '
           'Cela vaut pour un contrôleur branché sur l’entrée MIDI TRS.</p></div>'
         + '<h2>Les CC communs à toutes les pistes</h2>'
         + table(["CC", "Réglage", "À savoir"], [
             ["7 · 11", "LEVEL", "volume de la piste"], ["10", "PAN", "64 = centre"], ["14", "LO CUT", "0 = ouvert"], ["19", "HI CUT", "127 = ouvert"],
             ["93 · 94 · 91", "CHORUS · DELAY · REVERB", "départs d’effet"], ["1", "MOD", "dosage du LFO (pas PULSE)"], ["64", "SUSTAIN", "64 et plus : tenu"],
             ["74 · 71", "CUTOFF · RESONANCE", "du son s’il en a ; CC 74 règle sinon le filtre de la piste (64 = neutre)"],
             ["73 · 75 · 72", "ATK · DEC · REL", "comme CC 47, 48, 50 ; pour HALO, voir CC 108 à 110"], ["76 · 5", "LFO RATE · GLIDE", "comme CC 55, 81"], ["120 · 123 · 121", "tout couper · remise à zéro", ""]])
         + '<h2>La table de mixage, sur n’importe quel canal</h2>'
         + table(["CC", "DUST · HALO · ACID · PULSE"], [["20 · 21 · 22 · 23", "LEVEL"], ["24 · 25 · 26 · 27", "LO CUT (ACID : RES)"], ["28 · 29 · 30 · 31", "HI CUT (ACID : CUT)"]]))
    out = chapter("ch-love", "CARTE MIDI", "Canaux et CC communs", b)
    rows = [[cc(k), *(E[t][k] or "·" for t in ("DUST", "HALO", "ACID"))] for k in range(8)]
    rows += [[cc(8 + i), *(x or "·" for x in r)] for i, r in enumerate(REST) if any(r)]
    b = ('<p>Canal 1 ou 11 pour DUST, 2 ou 12 pour HALO, 3 ou 13 pour ACID. Un point : ce réglage n’existe pas sur cette piste. '
         'Les noms sont ceux de l’écran.</p>' + table(["CC", "DUST", "HALO", "ACID"], rows)
         + '<h2>DUST : quatre faders qui suivent le MODE</h2>'
         + table(["CC", "SAMPLE", "SLICE", "KIT (la case jouée)"], [["15", "ATK", "PITCH", "VOLUME"], ["16", "DEC", "DECAY", "PITCH"], ["17", "SUS", "TONE", "DECAY"], ["18", "REL", "START", "TONE du kit"]])
         + '<p>Dans la table, deux noms séparés par un point : en mode SAMPLE, puis en SLICE ou KIT. Le son lui-même se choisit par Program Change, pas par CC.</p>'
         + '<div class="tip"><p><b>HALO</b> : ATK, DEC, SUS et REL (CC 108, 109, 110, 50) s’ajoutent à l’enveloppe du son DX7. Tant qu’on ne les touche pas, le son reste tel quel ; ATK, DEC et SUS sont neutres à 64, REL à 60.</p></div>')
    out += chapter("ch-pad", "CARTE MIDI", "DUST, HALO, ACID : tous les réglages", b)
    b = ('<p>Canal 4, 10 ou 14.</p><h2>Par groupe</h2>'
         + table(["Groupe", "Sons", "Volume", "Decay", "Tone"], [
             ["KICKS", "KICK KICK2", 15, 33, 116], ["SNARES", "SNARE CLAP RIM SNR2", 16, 34, 117],
             ["CYMB", "HAT OPEN PEDAL CRASH RIDE", 17, 35, 118], ["OTHER", "TOML TOMH SHAKE CONGA BELL", 18, 36, 119]])
         + '<p>Par-dessus le kit, qui n’est pas modifié. Volume : 100 = comme le kit. Decay et Tone : 64 = comme le kit. Ces réglages ne sont pas gardés à l’extinction.</p>'
         + '<h2>Son par son</h2>' + table(["Son", "Note des pads", "LEVEL", "DECAY", "TONE"], [[d, 36 + i, cc(i), cc(16 + i), cc(32 + i)] for i, d in enumerate(DRUMS)])
         + '<p>Ici, le kit est modifié et gardé avec le projet. Notes 36 à 51 : sur le canal 14 toujours ; sur les canaux 4 et 10, avec DR MAP sur PADS (menu MIDI 2).</p>')
    out += chapter("ch-drums", "CARTE MIDI", "PULSE", b)
    white = [n for n in range(53, 80) if n % 12 in (0, 2, 4, 5, 7, 9, 11)]; black = [n for n in range(53, 80) if n not in white]
    pk = sorted(list(zip(white, PUNCH)) + list(zip(black, PUNCH[16:])))
    b = (table(["Notes", "Effet"], [["0 à 15", "clips 1 à 16 de DUST"], ["16 à 31", "clips 1 à 16 de HALO"], ["32 à 47", "clips 1 à 16 d’ACID"], ["80 à 95", "clips 1 à 16 de PULSE"],
                                    ["96 à 111", "scènes 1 à 16"], ["112 à 119", "les 8 accords de la gamme de HALO, du 1er degré à l’octave (gamme et type d’accord : bouton SEL)"], ["53 à 79", "punch-ins, tant que le pad est tenu"]])
         + '<h2>Les punch-ins, note par note</h2><div class="punch">' + "".join(f"<span>{n} · {p}</span>" for n, p in pk) + "</div>")
    out += chapter("ch-love", "CARTE MIDI", "Les pads, canal 15", b)
    doc("LoVE-carte-MIDI-FR.pdf", "LoVE · carte MIDI", out, "td{padding:1.05mm 2.4mm}")


# ---- the MiniLab 3's programs: knobs (2 rows of 4), faders, pads A, pads B
PROG = {
    "MAIN": ("Mixer les quatre pistes, lancer les scènes", ["DUST LO CUT", "HALO LO CUT", "ACID RES", "PULSE LO CUT", "DUST HI CUT", "HALO HI CUT", "ACID CUT", "PULSE HI CUT"],
             ["DUST", "HALO", "ACID", "PULSE"], "STUT REV STOP LP HP GATE ECHO FREEZ".split(), [f"SCÈNE {i}" for i in range(1, 9)]),
    "DUST": ("Sampler : les faders suivent le MODE", ["BITS", "RATE", "LPF", "INSERT MIX", "DST", "CHORUS", "DELAY", "REVERB"],
             ["ATK<br>PITCH<br>VOL", "DEC<br>DECAY<br>PITCH", "SUS<br>TONE<br>DECAY", "REL<br>START<br>TONE"], [f"CASE {i}" for i in range(1, 9)], [f"CASE {i}" for i in range(9, 17)]),
    "HALO": ("Nappes : un accord par pad", ["BRIGHT", "GRIT", "WIDTH", "LFO RATE", "HI CUT", "CHORUS", "DELAY", "REVERB"],
             ["ATK", "DEC", "SUS", "REL"], [f"ACCORD {i}" for i in range(1, 9)], [f"CLIP {i}" for i in range(1, 9)]),
    "ACID": ("Basse 303", ["CUT", "RES", "ENV", "ACCENT", "DRIVE", "CHORUS", "DELAY", "REVERB"],
             ["DEC", "ACCDEC", "SLIDE", "SUB"], [f"CLIP {i}" for i in range(1, 9)], [f"CLIP {i}" for i in range(9, 17)]),
    "PULSE": ("Batterie : une colonne par groupe", [f"{g} {w}" for w in ("DECAY", "TONE") for g in ("KICKS", "SNARES", "CYMB", "OTHER")],
              ["KICKS", "SNARES", "CYMB", "OTHER"], DRUMS[:8], DRUMS[8:])}


def minilab():
    css = """.ml{border-radius:2.4mm;background:var(--n1);color:#fff;padding:3.2mm 4mm;margin:0 0 4.6mm;break-inside:avoid;border-top:1.4mm solid var(--c);hyphens:manual}
.ml h2{margin:0 0 2.4mm;color:#fff;font-size:17pt}.ml h2 small{font:500 8.6pt Inter,sans-serif;color:var(--n4)}
.ml .top{display:grid;grid-template-columns:1fr 1fr;gap:5mm}.kn,.fd,.pd{display:grid;gap:1.6mm;text-align:center;font:700 8.4pt/1.12 "Barlow Condensed",sans-serif;letter-spacing:.03em}
.kn,.fd{grid-template-columns:repeat(4,1fr)}.kn i{display:block;width:6.4mm;height:6.4mm;border-radius:50%;background:var(--c);margin:0 auto 1mm;position:relative}
.kn i::after{content:"";position:absolute;left:2.9mm;top:.6mm;width:.6mm;height:2.4mm;background:var(--n0)}
.fd i{display:block;width:.8mm;height:15mm;background:var(--n3);margin:0 auto 1mm;position:relative}.fd i::after{content:"";position:absolute;left:-2.2mm;top:5mm;width:5.2mm;height:2.6mm;border-radius:.6mm;background:var(--c)}
.pd{grid-template-columns:9mm repeat(8,1fr);margin-top:2.6mm;align-items:center}.pd span{background:var(--c);color:var(--n0);border-radius:.8mm;padding:2mm 0}.pd b{color:var(--n4);font-weight:700;text-align:left}"""
    b = ('<ol><li>Branchez la sortie <b>MIDI DIN</b> du MiniLab 3 à l’entrée <b>MIDI TRS</b> de la FM-1.</li>'
         '<li>Dans <b>MIDI Control Center</b> (Arturia, gratuit), importez les 5 fichiers <code>.minilab3</code> fournis, puis rangez-les dans les emplacements User 1 à 5 : MAIN, DUST, HALO, ACID, PULSE.</li>'
         '<li>Laissez le clavier du MiniLab sur le <b>canal 1</b>. Sur la FM-1, rien à régler.</li></ol>'
         '<div class="tip"><p>Changez de programme et touchez un contrôle : la FM-1 passe sur la piste, le clavier aussi. L’écran nomme ce que vous tournez. '
         'Un potard qui semble inactif attend d’avoir rejoint la valeur en place : balayez-le.</p></div>')
    for t, (sub, kn, fd, a, bb) in PROG.items():
        b += (f'<div class="ml {CLS[t]}"><h2>{t} <small>{sub}</small></h2><div class="top"><div class="kn">' + "".join(f"<div><i></i>{x}</div>" for x in kn)
              + '</div><div class="fd">' + "".join(f"<div><i></i>{x}</div>" for x in fd) + '</div></div><div class="pd"><b>PADS A</b>'
              + "".join(f"<span>{x}</span>" for x in a) + '<b>PADS B</b>' + "".join(f"<span>{x}</span>" for x in bb) + "</div></div>")
        if t == "DUST":
            b += '<p>Les trois noms sous chaque fader de DUST : en mode SAMPLE, en SLICE, en KIT (la dernière case jouée).</p>'
    doc("LoVE-MiniLab3-FR.pdf", "LoVE · MiniLab 3", chapter("ch-love", "FICHE CONTRÔLEUR", "Arturia MiniLab 3", b), css)


if __name__ == "__main__":
    ccmap(); minilab()
