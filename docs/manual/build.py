#!/usr/bin/env python3
"""LoVE's manual, FR and EN: docs/manual/{fr,en}.md -> build/manual/LoVE-manuel-FR-beta5.N.pdf, LoVE-manual-EN-beta5.N.pdf (the beta in the name: a new edition never overwrites the last).

    pip install markdown        (and Node with Playwright, Chromium; pdftotext for the contents' page numbers)
    python3 docs/manual/build.py [fr|en ...]

The text lives in fr.md and en.md (Markdown, with a little HTML for the charte's blocks). The look is style.css, on
the LoVE charte (palette, Barlow Condensed + Inter). The 96 DX7 pads' names come from docs/PADS-DX7.md, and the buttons' map from controls.py, so both
follow the firmware. Two passes: the PDF is printed once, the chapters' pages read back, then printed again
with the page numbers in the contents."""
import html, os, re, subprocess, sys, tempfile
import markdown
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import controls
import midi

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "build", "manual")

LANG = {
    "fr": dict(file="LoVE-manuel-FR-beta5.85.pdf", title="Manuel", sub="Groovebox live à 4 pistes<br>pour la M-VAVE FM-1",
               toc="Sommaire", ed="LoVE 0.9 · BÊTA 5.85 · ÉDITION 32 · DÉCEMBRE 2026", foot="LoVE · manuel", chap="CHAPITRE", annex="ANNEXE",
               fork="FORK MODIFIÉ DE SLOOP 3 · GPL-3.0",
               nobank="*La liste arrive avec la banque (PR en attente).*"),
    "en": dict(file="LoVE-manual-EN-beta5.85.pdf", title="Manual", sub="A 4-track live groovebox<br>for the M-VAVE FM-1",
               toc="Contents", ed="LoVE 0.9 · BETA 5.85 · EDITION 32 · DECEMBER 2026", foot="LoVE · manual", chap="CHAPTER", annex="APPENDIX",
               fork="A MODIFIED FORK OF SLOOP 3 · GPL-3.0",
               nobank="*The list comes with the bank (pull request pending).*"),
}

def pads():
    """the three banks' names, in order, from docs/PADS-DX7.md"""
    banks, cur = [], None
    for line in open(os.path.join(ROOT, "docs", "PADS-DX7.md"), encoding="utf-8"):
        if line.startswith("### LoVE-PADS-"):
            cur = []; banks.append(cur)
        m = re.match(r"\|\s*(\d+)\s*\|\s*(.*?)\s*\|", line)
        if cur is not None and m:
            cur.append(re.sub(r"\s+", " ", m.group(2)))
    assert len(banks) >= 3 and all(len(b) == 32 for b in banks), "docs/PADS-DX7.md: banks of 32 expected"
    return ["\n".join(f"{i + 1}. {html.escape(n)}" for i, n in enumerate(b)) for b in banks]


def body(lang):
    src = open(os.path.join(HERE, f"{lang}.md"), encoding="utf-8").read()
    for i, p in enumerate(pads()):
        src = src.replace(f"@@PADS{i + 1}@@", p)
    # a bank docs/PADS-DX7.md doesn't have yet (its pull request not merged): its column says so
    src = re.sub(r"@@PADS\d+@@", LANG[lang]["nobank"], src)
    # the buttons: the map, the index of the settings, the "get there" lines (docs/manual/controls.py, from fw/main.c)
    src = src.replace("@@MAP@@", controls.map_html(lang)).replace("@@INDEX@@", controls.index_html(lang))
    src = re.sub(r"@@PATH ([A-Z]+)\|?([^@]*)@@", lambda m: controls.path(lang, m.group(1), m.group(2).strip()), src)
    md = markdown.Markdown(extensions=["tables", "attr_list", "md_in_html", "sane_lists"])
    h = md.convert(src)
    # the CC map and the MiniLab 3's sheet (docs/manual/midi.py, given apart too)
    h = h.replace("<p>@@CCMAP@@</p>", midi.annex(midi.ccmap(lang))).replace("<p>@@MINILAB@@</p>", midi.annex(midi.minilab(lang)))
    # chapters: each <h1> opens a <section> of its colour, numbered (annexes lettered)
    parts = re.split(r"(<h1[^>]*>.*?</h1>)", h, flags=re.S)
    out, toc, n = [], [], 0
    L = LANG[lang]
    for i in range(1, len(parts), 2):
        m = re.match(r'<h1(?: class="([^"]*)")?[^>]*>(.*?)</h1>', parts[i], re.S)
        cls, title = (m.group(1) or "ch-love"), m.group(2)
        annex = "annex" in cls
        if annex:
            label = L["annex"]
        else:
            n += 1; label = f'{L["chap"]} {n:02d}'
        cid = f"c{i}"
        toc.append((cid, label if annex else f"{n:02d}", title, cls))
        out.append(f'<section class="chapter {cls}" id="{cid}"><header class="chead"><div class="clabel">{label}</div>'
                   f'<h1>{title}</h1><div class="cbar"><i></i><i></i><i></i><i></i></div></header>{parts[i + 1]}</section>')
    return "".join(out), toc


def page(lang, toc_pages=None):
    L = LANG[lang]
    chapters, toc = body(lang)
    rows = []
    for cid, num, title, cls in toc:
        pg = (toc_pages or {}).get(cid, "")
        rows.append(f'<li class="{cls}"><a href="#{cid}"><span class="tn">{num}</span><span class="tt">{title}</span>'
                    f'<span class="tp">{pg}</span></a></li>')
    cover = f'''<section class="cover">
  <div class="cv-top">{L["ed"]}</div>
  <img class="cv-logo" src="love-logo.png" alt="LoVE">
  <div class="cv-title">{L["title"]}</div>
  <div class="cv-sub">{L["sub"]}</div>
  <div class="cv-tracks"><b class="t1">DUST</b> · <b class="t2">HALO</b> · <b class="t3">ACID</b> · <b class="t4">PULSE</b></div>
  <div class="cv-foot">{L["fork"]}</div>
</section>'''
    tocs = f'<section class="toc"><h2 class="toch">{L["toc"]}</h2><ol>{"".join(rows)}</ol></section>'
    css = open(os.path.join(HERE, "fonts", "fonts.css")).read() + open(os.path.join(HERE, "style.css")).read()
    return (f'<!doctype html><html lang="{lang}"><head><meta charset="utf-8"><title>LoVE {L["title"]} {L["ed"].split(" · ")[1].title()}</title>'
            f'<style>{css}</style></head><body>{cover}{tocs}{chapters}</body></html>')


def render(html_path, pdf_path, foot):
    js = os.path.join(HERE, "render.js")
    subprocess.run(["node", js, html_path, pdf_path, foot], check=True)


def chapter_pages(pdf_path, lang):
    """the page each chapter starts on: its label (CHAPITRE 03 / ANNEXE) read back from the PDF"""
    txt = subprocess.run(["pdftotext", "-layout", pdf_path, "-"], capture_output=True, text=True, check=True).stdout
    pages = txt.split("\f")
    _, toc = body(lang)
    L = LANG[lang]
    res, annex_seen = {}, 0
    for cid, num, title, cls in toc:
        if num == L["annex"]:
            want = L["annex"]; k = annex_seen; annex_seen += 1
        else:
            want = f'{L["chap"]} {num}'; k = 0
        hits = [i + 1 for i, p in enumerate(pages) if re.search(r"^\s*" + re.escape(want) + r"\s*$", p, re.M)]
        if len(hits) > k:
            res[cid] = hits[k]
    return res


def main():
    langs = sys.argv[1:] or ["fr", "en"]
    os.makedirs(OUT, exist_ok=True)
    for lang in langs:
        L = LANG[lang]
        pdf = os.path.join(OUT, L["file"])
        with tempfile.NamedTemporaryFile("w", suffix=".html", dir=HERE, delete=False, encoding="utf-8") as f:
            f.write(page(lang)); tmp = f.name
        try:
            render(tmp, pdf, L["foot"])
            tp = chapter_pages(pdf, lang)
            open(tmp, "w", encoding="utf-8").write(page(lang, tp))
            render(tmp, pdf, L["foot"])
            keep = os.path.join(OUT, f"manual-{lang}.html")
            open(keep, "w", encoding="utf-8").write(page(lang, tp).replace("url(fonts/", "url(../../docs/manual/fonts/"))
        finally:
            os.unlink(tmp)
        print(pdf, f"({len(tp)} chapters placed)")


if __name__ == "__main__":
    main()
