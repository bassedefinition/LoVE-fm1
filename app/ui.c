/* SPDX-License-Identifier: GPL-3.0-only
 * SLOOP 3's screens (ui.h), 4.0: SLOOP 2.8.5's screens, which its players know, drawn again for this firmware
 * (written for this project; the layout, the sizes and the colours are SLOOP 2.8.5's, Felucca's before it, by Leo
 * Kuroshita, Hügelton Instruments, GPL-3.0). 4.0.1 (Sam): in SLOOP 3's smoother, bigger lettering (fonts.c, Inter Bold),
 * placed in SLOOP 2.8.5's 16 px cells (font_s), its 32 px ones (font_l), its values in font_m where they fit.
 *   - the sound's pages: a status line (transport, tempo, track, battery), four 60 px columns (the knobs' label,
 *     value and gauge), a picture (or the four values large, 2 x 2 as the knobs), the steps and the engine, sound and
 *     page at the foot;
 *   - the live screens (TRACKS, DRUMS, REC): the tempo large, the transport, the four beats; the tracks; the dials;
 *   - the layers (a button held): the title large, 16 tiles as the 16 white keys, the dials.
 * White is what you touch, red is recording. */
#include "ui.h"
#include "gfx.h"
#include "charte.h"
#include "vis.h"
#include "harmony.h"           /* (OMNI: its chords' names) */
#include "../engine/engine.h"   /* (SP_*: which value is which) */
#include "../seq/seq.h"         /* (SEQ_NPAT: LAUNCH's scenes) */

/* ---------------------------------------------------------------- the colours */
/* SLOOP 2.8.5's: the screen in five steps of one colour (MONO by default) on black, white the accent, its greys for the
 * tiles and the dials, the tracks' colours in three strengths */
ui_palette ui_pal = { RGB(0, 0, 0), LV_N1, LV_N2, LV_N1, LV_N4, LV_N3 };   /* (LoVE: the charte's neutrals, app/charte.h; the background pure black, Loup 2026-12-04) */
/* (LoVE, Loup 2026-12-07: less white and grey) the neutrals are tinted with the screen's track: pastels of its colour,
 * the same steps of light as the charte's N1..N4 (ui_tint, once a frame); pure white only for the knob being turned */
static uint16_t P[5] = { LV_N1, LV_N2, LV_N3, RGB(0xA4, 0xA4, 0xAE), LV_N4 }, GG[5], INK = LV_WHITE;
#define BG      ui_pal.bg
#define C_LINE  P[0]                       /* rules, separators */
#define C_DIM   P[1]                       /* inactive, empty steps, units */
#define C_GRAY  P[2]                       /* labels */
#define C_AMB   P[3]                       /* secondary text */
#define C_HI    P[4]                       /* values, curves */
#define HOT     RGB(255, 255, 255)         /* the knob being turned */
#define WHITE   INK                        /* (LoVE) titles, what is chosen: a white with a breath of the track */
#define TE_RED  LV_REC           /* recording, erasing */
#define GREEN   LV_WHITE
/* the tiles' steps: 1 tiles, 2 empty steps, 3 labels, 4 secondary */
#define G1 GG[1]
#define G2 GG[2]
#define G3 GG[3]
#define G4 GG[4]
static void ui_tint(uint16_t c)
{
    static uint16_t was = 1; if (c == was) return; was = c;
    uint16_t pl = gfx_mix(HOT, c, 22u);           /* the pastel: two thirds the colour (Loup: still too white) */
    static const uint8_t A[5] = { 0, 3, 7, 15, 25 };
    for (int k = 0; k < 5; k++) GG[k] = gfx_mix(BG, pl, A[k]);
    P[0] = gfx_mix(BG, pl, 4u); P[1] = gfx_mix(BG, pl, 8u); P[2] = gfx_mix(BG, pl, 17u); P[3] = gfx_mix(BG, pl, 23u);
    P[4] = gfx_mix(HOT, c, 21u); INK = gfx_mix(HOT, c, 15u);
}
/* the knobs' colours, SLOOP 2.8.5's (the colours of tracks 1 .. 4) */
const uint16_t ui_knob_col[4] = LV_TRACKS;
static uint16_t scale565(uint16_t c, int num, int den)
{
    int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    return (uint16_t)(((r * num / den) << 11) | ((g * num / den) << 5) | (b * num / den));
}
static uint16_t dimc(uint16_t c) { return scale565(c, 1, 3); }   /* TE_DIM */
static uint16_t litc(uint16_t c)                 /* (LoVE, Loup) a colour lit: a quarter of the way to white */
{
    int r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    return (uint16_t)(((r + (31 - r) / 4) << 11) | ((g + (63 - g) / 4) << 5) | (b + (31 - b) / 4));
}

/* ---------------------------------------------------------------- text: Barlow Condensed Bold (tools/mkfont.py), by the top of its cell */
#define CX_S 100                                 /* (LoVE: Barlow Condensed is narrow already: the letters at their own width) */
#define CX_L 100
static int pend;                                  /* (cut: the small type narrower still for the next text, so that it fits) */
static int ts(int x, int y, const char *s, uint16_t c) { gfx_condense(pend ? pend : CX_S); pend = 0; int r = gfx_text(&font_s, x, y + 2, s, c); gfx_condense(100); return r; }
static int tl(int x, int y, const char *s, uint16_t c) { pend = 0; gfx_condense(CX_L); int r = gfx_text(&font_l, x, y + 3, s, c); gfx_condense(100); return r; }
static int tm(int x, int y, const char *s, uint16_t c) { gfx_condense(CX_S); int r = gfx_text(&font_m, x, y, s, c); gfx_condense(100); return r; }
static int ws(const char *s) { gfx_condense(pend ? pend : CX_S); int r = gfx_text_w(&font_s, s); gfx_condense(100); return r; }
static int wl(const char *s) { gfx_condense(CX_L); int r = gfx_text_w(&font_l, s); gfx_condense(100); return r; }
static int wm(const char *s) { gfx_condense(CX_S); int r = gfx_text_w(&font_m, s); gfx_condense(100); return r; }
static void tsc(int cx, int y, const char *s, uint16_t c) { ts(cx - ws(s) / 2, y, s, c); }
static void tsr(int rx, int y, const char *s, uint16_t c) { ts(rx - ws(s), y, s, c); }
/* (LoVE) a tile's name too wide for its two lines even condensed: counted, the last one kept (the twin checks none is) */
int ui_cuts; char ui_cut_last[24];
static void ui_cut_seen(const char *s) { ui_cuts++; int i = 0; while (s[i] && i < 23) { ui_cut_last[i] = s[i]; i++; } ui_cut_last[i] = 0; }
/* s cut to n characters and to w px (b holds 24) */
static const char *cut(char *b, const char *s, int n, int w)   /* (n characters: a UTF-8 one is never split) */
{
    int i = 0, c = 0;
    if (!s) s = "";
    while (s[i] && c < n) {
        int l = ((uint8_t)s[i] & 0xE0) == 0xC0 ? 2 : ((uint8_t)s[i] & 0xF0) == 0xE0 ? 3 : 1;
        if (i + l > 23) break;
        for (int k = 0; k < l && s[i]; k++, i++) b[i] = s[i];
        c++;
    }
    b[i] = 0;
    pend = 0;
    if (ws(b) <= w) return b;
    for (pend = 94; pend > 82 && ws(b) > w; pend -= 4) { }   /* (narrower first: the whole word kept) */
    while (i && ws(b) > w) { do i--; while (i && ((uint8_t)b[i] & 0xC0) == 0x80); b[i] = 0; }
    return b;
}
static int tile_fits(const char *s) { pend = 82; int r = ws(s) <= 56; pend = 0; return r; }   /* (a tile's line, as narrow as cut() goes) */
static void rect(int x, int y, int w, int h, uint16_t c) { if (w > 0 && h > 0) gfx_fill(x, y, w, h, c); }
static void frame1(int x, int y, int w, int h, uint16_t c)
{
    rect(x, y, w, 1, c); rect(x, y + h - 1, w, 1, c); rect(x, y, 1, h, c); rect(x + w - 1, y, 1, h, c);
}
static char *put_u(char *p, uint32_t v) { char t[12]; int n = 0; do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v); while (n) *p++ = t[--n]; return p; }

/* ---------------------------------------------------------------- maths for the pictures */
static void sincos_(float a, float *sn, float *cs)       /* a in radians, to about 1e-4 */
{
    float q = a / 1.5707963f; int k = (int)(q + (q >= 0.0f ? 0.5f : -0.5f));
    float z = a - (float)k * 1.5707963f, z2 = z * z;
    float s0 = z * (1.0f - z2 / 6.0f * (1.0f - z2 / 20.0f)), c0 = 1.0f - z2 / 2.0f * (1.0f - z2 / 12.0f);
    int m = ((k % 4) + 4) % 4;
    *cs = m == 0 ? c0 : m == 1 ? -s0 : m == 2 ? -c0 : s0;
    *sn = m == 0 ? s0 : m == 1 ? c0 : m == 2 ? -s0 : -c0;
}
static void disc(int cx, int cy, int r, uint16_t c)
{
    if (!gfx_visible(cx - r, cy - r, 2 * r + 1, 2 * r + 1)) return;
    for (int y = -r; y <= r; y++) for (int x = -r; x <= r; x++) if (x * x + y * y <= r * r + r) rect(cx + x, cy + y, 1, 1, c);
}

/* ---------------------------------------------------------------- shared parts */
static uint16_t tcol(const ui_view *v) { return v->col[v->trk] ? v->col[v->trk] : ui_knob_col[0]; }
static int hot(const ui_view *v, int k) { return v->knob[k].hot || v->hot_k == k; }
/* the battery: three bars; charging, the bars it holds and the next one blinking (full: none); x the right edge */
static void battery(const ui_view *v, int rx, int y)
{
    int bx = rx - 19, lvl = v->batt > 100 ? 0 : v->batt >= 60 ? 3 : v->batt >= 30 ? 2 : v->batt >= 8 ? 1 : 0;
    if (v->batt_usb && v->batt < 95) { if (lvl > 2) lvl = 2; if (v->blink) lvl++; }
    uint16_t c = C_GRAY;
    rect(bx, y + 4, 17, 1, c); rect(bx, y + 12, 17, 1, c); rect(bx, y + 4, 1, 9, c); rect(bx + 16, y + 4, 1, 9, c);
    rect(bx + 17, y + 6, 2, 5, c);
    for (int k = 0; k < lvl; k++) rect(bx + 2 + k * 5, y + 6, 3, 5, !v->batt_usb && v->batt < 15 ? (v->blink ? TE_RED : C_DIM) : C_HI);
}
static void dial3(int cx, int cy, int r, int t, int val, uint16_t c, uint16_t needle);
/* the dial strip of the live screens and the layers, from y0: KNOB 1 .. 4, a dial, its label, its value (white while
 * turned); a message takes its place (dark, a line of the track's colour under it) */
static void dials(const ui_view *v, int y0, const char *msg, int bad)
{
    if (!gfx_visible(0, y0, GFX_W, GFX_H - y0)) return;
    if (msg && msg[0]) {
        char b[32];
        uint16_t c = bad ? TE_RED : tcol(v);           /* (LoVE, Loup 2026-12-07: no black on white) dark, the track's line */
        rect(0, y0 + 10, 240, 32, BG); rect(4, y0 + 40, 232, 2, c);
        tsc(120, y0 + 18, cut(b, msg, 29, 232), bad ? TE_RED : WHITE);
        return;
    }
    for (int k = 0; k < 4; k++) {
        const ui_knob *kn = &v->knob[k];
        int cx = 30 + 60 * k;
        char b[24];
        if (!kn->label || !kn->label[0]) continue;
        if (kn->dial && kn->bar >= 0) dial3(cx, y0 + 12, 11, 4, kn->bar, tcol(v), hot(v, k) ? LV_ROSE : WHITE);   /* (4.0.1: SLOOP 3's dials) */
        else gfx_rframe(cx - 11, y0 + 1, 22, 22, 11, 2, gfx_mix(BG, tcol(v), 12));
        tsc(cx, y0 + 22, cut(b, kn->label, 12, 58), G3);
        tsc(cx, y0 + 37, cut(b, kn->value, 12, 58), hot(v, k) ? HOT : G4);
    }
}
static void play_icon(int x, int y, int playing)
{
    if (playing) for (int i = 0; i < 12; i++) rect(x + i, y + i / 2, 1, 14 - i, WHITE);
    else rect(x, y + 1, 12, 12, G3);
}
/* the header of the live screens: the tempo large, the transport, bar.beat, the four beats; REC; the title right,
 * the pattern playing beside it */
static void te_header(const ui_view *v, const char *title, uint16_t tc)
{
    if (!gfx_visible(0, 0, GFX_W, 40)) return;
    char b[16];
    *put_u(b, v->bpm) = 0;
    tl(4, 4, b, G4);
    ts(4 + wl(b) + 4, 16, "BPM", G3);
    play_icon(104, 6, v->playing);
    if (v->playing) { char *p = put_u(b, v->bar); *p++ = '.'; *put_u(p, v->beat) = 0; ts(122, 5, b, WHITE); }
    else ts(122, 5, v->status[0] == 'S' && v->status[1] == ' ' ? "SONG" : "LOOP", G3);
    for (int k = 0; k < 4; k++) rect(104 + k * 9, 26, 7, 7, v->playing && v->beat == k + 1 ? (k ? WHITE : TE_RED) : G2);
    int nx = v->pat_next != 255; char sb[4]; *put_u(sb, (uint32_t)(nx ? v->pat_next : v->pat_badge) + 1u) = 0;   /* the scene waiting for the bar, else the one playing: 1..16 */
    uint16_t bc = nx ? LV_ROSE : v->playing ? tcol(v) : dimc(tcol(v));
    if (v->recording || v->armed) {
        disc(224, 12, 8, v->recording || v->blink ? TE_RED : dimc(TE_RED));
        ts(176, 4, "REC", TE_RED);
    } else if (!title[0]) {                              /* (4.0.3, Sam) TRACKS: the pattern's square alone, large, in the
                                                            corner; the battery under it */
        if (v->pat_badge >= 0) {
            if (!nx || v->blink) { rect(208, 1, 28, 21, bc); tm(222 - wm(sb) / 2, 3, sb, RGB(0, 0, 0)); }   /* (caps 17 px centred in 21; the battery under it) */
            else { frame1(208, 1, 28, 21, bc); tm(222 - wm(sb) / 2, 3, sb, bc); }
        }
        battery(v, 236, 20);   /* (2 px under the badge) */
        if (v->gr10) {                                   /* (LoVE) GLUE and the limiter at work: GR, a bar of 12 dB */
            int w = v->gr10 >= 120 ? 44 : v->gr10 * 44 / 120; if (w < 2) w = 2;
            ts(150, 21, "GR", G3); rect(176, 30, 30, 5, G1); rect(176, 30, w * 30 / 44, 5, v->gr10 >= 60 ? TE_RED : LV_ROSE);
        }
    } else {
        char tb[24]; cut(tb, title, 10, 66);
        int tx = 240 - ws(tb) - 4;
        ts(tx, 5, tb, tc);
        int bw = ws(sb) + 8, bx = tx - bw - 6;
        if (v->pat_badge >= 0 && bx >= 158) {            /* the pattern playing, in the track's colour (room: past LOOP);
                                                            the one waiting for the bar instead, blinking */
            if (!nx || v->blink) { rect(bx, 4, bw, 19, bc); ts(bx + 4, 5, sb, RGB(0, 0, 0)); }   /* (around the caps, 7..20, as the title's) */
            else { frame1(bx, 4, bw, 19, bc); ts(bx + 4, 5, sb, bc); }
        }
        battery(v, 236, 18);
    }
    rect(0, 39, 240, 1, G1);
}

/* ---------------------------------------------------------------- the sound's pages */
#define H_HEAD 20
#define Y_LABEL 26
#define Y_VALUE 44
#define Y_GAUGE 64
#define Y_SEP_END 70
#define Y_GRAPH 74
#define H_GRAPH 124
#define G_OY 24
#define Y_FOOT 202
/* the status line: the transport, REC, the tempo, the octave, the track, the battery; a message takes it */
static void draw_head(const ui_view *v, const char *msg, int bad)
{
    if (!gfx_visible(0, 0, GFX_W, H_HEAD + 1)) return;
    char b[24];
    rect(0, H_HEAD, 240, 1, C_LINE);
    if (msg && msg[0]) { pend = 0; ts(4, 1, ws(msg) <= 232 ? msg : cut(b, msg, 29, 232), bad ? TE_RED : C_HI); return; }   /* (cut: 23 bytes at most) */
    if (v->playing) for (int i = 0; i < 5; i++) rect(4 + i * 2, 4 + i, 2, 10 - 2 * i, WHITE);
    else rect(4, 5, 8, 8, C_HI);
    if (v->recording || v->armed) disc(21, 9, 4, v->recording || v->blink ? TE_RED : C_GRAY);
    /* the metronome, then the tempo */
    *put_u(b, v->bpm) = 0;
    int x = ts(34, 1, b, C_HI);
    if (v->octave) {
        char *p = b; if (v->octave > 0) *p++ = '+'; else *p++ = '-';
        *put_u(p, (uint32_t)(v->octave > 0 ? v->octave : -v->octave)) = 0;
        ts(x + 12, 1, "OCT", C_GRAY); ts(x + 40, 1, b, C_HI);
    }
    if (v->ntab) {                                       /* (5.69, the foot's tabs) the track: its name on its colour, its sound beside it */
        const char *en = v->kind[v->trk] ? v->kind[v->trk] : "", *sn = v->sound[v->trk] ? v->sound[v->trk] : "";
        int same = 1; for (int k = 0; same && (sn[k] || en[k]); k++) same = sn[k] == en[k];
        if (same && v->pad_names[0]) sn = v->pad_names[v->drum_sel & 15];
        int tw = ws(cut(b, en, 8, 60)) + 8, tx = 208 - tw;
        rect(tx, 1, tw, 18, tcol(v)); ts(tx + 4, 1, b, RGB(0, 0, 0));
        int sx = (v->octave ? x + 64 : x) + 10;
        if (tx - 6 - sx > 20) tsr(tx - 6, 1, cut(b, sn, 14, tx - 6 - sx), C_AMB);
    } else {                                             /* the track: its number on its colour */
        b[0] = (char)('1' + v->trk); b[1] = 0;
        rect(166, 1, 16, 18, tcol(v)); ts(174 - ws(b) / 2, 1, b, RGB(0, 0, 0));   /* (caps 13 px centred in 18, on the tempo's line) */
    }
    battery(v, 236, 1);
}
/* one column: LABEL / value / gauge, KNOB c's colour (white while turned, dim when it does nothing) */
static void column(const ui_view *v, int c)
{
    const ui_knob *k = &v->knob[c];
    int x0 = c * 60 + 4;
    char b[24];
    if (!k->label || !k->label[0] || !gfx_visible(x0, Y_LABEL, 56, Y_SEP_END - Y_LABEL)) return;
    uint16_t tc = k->col ? k->col : tcol(v); ui_tint(tc);
    uint16_t vc = hot(v, c) ? HOT : C_HI;
    if (k->value[0] == '-' && k->value[1] == '-') vc = C_DIM;
    ts(x0, Y_LABEL, cut(b, k->label, 6, 54), C_GRAY);
    int n = 0; while (k->value[n] && !(k->value[n] >= 'a' && k->value[n] <= 'z')) { b[n] = k->value[n]; n++; }
    b[n] = 0;                                              /* (LoVE) its unit (ms, s, k, dB: the large type has no small letters) */
    int w = wm(b), uw = k->value[n] ? 1 + ws(k->value + n) : 0;
    if (w + uw <= 54) { tm(x0, Y_VALUE - 1, b, vc); if (uw) ts(x0 + w + 1, Y_VALUE + 1, k->value + n, vc == HOT ? HOT : C_GRAY); }   /* (4.0.1: the value larger where it fits) */
    else ts(x0, Y_VALUE + 1, cut(b, k->value, 9, 53), vc);
    if (k->bar >= 0) {
        int gy = Y_GAUGE, fx = k->bar * 52 / 100;
        rect(x0, gy + 1, 52, 1, C_LINE);
        rect(x0, gy, fx, 3, vc == C_DIM ? C_DIM : dimc(tc));
        if (k->own) rect(x0 + (k->own - 1) * 52 / 100, gy - 1, 1, 5, C_GRAY);   /* (LoVE) where the sound itself is */
        rect(x0 + fx, gy - 1, 1, 5, vc == C_DIM ? C_HI : vc);
    }
}
static void columns(const ui_view *v)
{
    for (int i = 1; i < 4; i++)                                   /* (design-lead: none beside a knob with nothing) */
        if (v->knob[i - 1].label && v->knob[i - 1].label[0] && v->knob[i].label && v->knob[i].label[0]) rect(i * 60 - 1, H_HEAD + 4, 1, Y_SEP_END - H_HEAD - 4, C_LINE);
    for (int c = 0; c < 4; c++) column(v, c);
    ui_tint(tcol(v));
}
/* (LoVE, Loup: never a value twice; design-lead) a page with no picture: its knobs as faders (graph_bars) */
static void graph_wave(const ui_view *v);
static void graph_bars(const ui_view *v, uint16_t c, int num);
static void fit3(const gfx_font *big, int x, int y, int w, int h, const char *s, uint16_t c, int align);
/* (LoVE) a chord's name as a chart writes it, from the top of its capitals y: the root big, its # or b small at its shoulder;
 * under: what follows below it, small (OMNI's cells), or on the same line in font_m; centred in w */
static void chord_name(int x, int y, int w, const char *s, const char *rest, int under, uint16_t c)
{
    const gfx_font *f = under ? &font_s : &font_m;
    char r[2] = { s[0], 0 }, a[2] = { s[1] == 'b' || s[1] == '#' ? s[1] : 0, 0 };
    int wr = gfx_text_w(&font_l, r), wa = a[0] ? gfx_text_w(f, a) : 0, wx = under ? 0 : gfx_text_w(f, rest);
    x += (w - wr - wa - wx) / 2;
    gfx_text(&font_l, x, y, r, c);
    if (a[0]) gfx_text(f, x + wr, y, a, c);
    if (under) { if (rest[0]) fit3(&font_s, x + (wr + wa - w) / 2, y + 28, w, font_s.cap, rest, c, 1); }
    else gfx_text(f, x + wr + wa, y + font_l.cap - f->cap, rest, c);
}
/* (LoVE, Loup) OMNI: the bank's chords as the black keys lie, the left octave's five over the right's, the surprise the
 * last: the one that sounds lit, AUTO's next half lit (nothing sounding: the one the white keys play). Below, the 16 white
 * keys: those to land on marked, those that ring lit */
static void graph_chords(const ui_view *v)
{
    static const uint8_t X[5] = { 4, 50, 96, 145, 191 };
    uint16_t c = tcol(v);
    for (int i = 0; i < 10; i++) {
        int x = X[i % 5], y = Y_GRAPH + 4 + i / 5 * 47;
        if (!gfx_visible(x, y, 44, 45)) continue;
        int lit = i == v->om_cur && v->om_on, half = i == v->om_next || (i == v->om_cur && !v->om_on);
        const char *sx = omni_suffix[v->om_ch[i] / 12];
        uint16_t t = lit ? BG : v->om_dim ? C_GRAY : C_HI;
        rect(x, y, 44, 45, gfx_mix(BG, c, lit ? 32u : half ? 15u : v->om_dim ? 4u : 7u));
        chord_name(x + 1, sx[0] ? y + 2 : y + 10, 42, omni_note(v->om_ch[i] % 12, v->om_key, v->om_min), sx, 1, t);
    }
    for (int w = 0; w < 16; w++) {
        int on = (v->om_lit >> w) & 1u, mark = (v->om_lit >> (16 + w)) & 1u;
        rect(4 + w * 29 / 2 + w / 8, Y_GRAPH + 106, 13, 12, on ? c : gfx_mix(BG, C_HI, v->om_dim ? 3u : mark ? 12u : 5u));
    }
}
/* (LoVE, Loup) SPLIT: the chord held, the FM-1's 27 keys, the left hand's side in the track's colour, the melody's plain; what
 * sounds lit */
static void graph_split(const ui_view *v)
{
    static const uint8_t W[16] = { 0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26 };
    uint16_t c = tcol(v), lowc = gfx_mix(BG, c, v->om_dim ? 7u : 14u), hi = gfx_mix(BG, C_HI, v->om_dim ? 4u : 7u);
    if (v->om_name[0]) chord_name(8, Y_GRAPH + 14, 224, v->om_name, v->om_name + 1 + (v->om_name[1] == 'b' || v->om_name[1] == '#'), 0, v->om_on ? C_HI : gfx_mix(BG, c, 16u));
    int y = Y_GRAPH + 54, i;
    if (!gfx_visible(0, y, GFX_W, 62)) return;
    for (i = 0; i < 16; i++) rect(8 + i * 14, y, 13, 62, (v->om_lit >> W[i]) & 1u ? c : W[i] < v->om_pt ? lowc : hi);
    for (i = 0; i < 15; i++) if (W[i + 1] - W[i] == 2) {
        int k = W[i] + 1, x = 8 + i * 14 + 9;
        rect(x, y, 9, 38, BG);
        rect(x + 1, y, 7, 37, (v->om_lit >> k) & 1u ? litc(c) : k < v->om_pt ? gfx_mix(BG, c, 9u) : gfx_mix(BG, C_HI, 3u));
    }
}
static void graph_big(const ui_view *v)
{
    if (!gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH)) return;
    if (v->om) { if (v->om == 3) graph_chords(v); else graph_split(v); return; }
    if (v->chop_n && !v->wave) {                     /* (LoVE 5.37, Loup: "like Ableton's Drum Rack") KIT: 16 cells, a sound */
        uint16_t c = tcol(v);                        /* each, in the white keys' order (4 a row); the one last played lit */
        int n = v->chop_n < 16 ? v->chop_n : 16;
        for (int j = 0; j < n; j++) {
            int x = 4 + (j & 3) * 58, y = Y_GRAPH + 2 + (j >> 2) * 30, hit = j == v->kit_hit;
            rect(x, y, 56, 28, gfx_mix(BG, c, hit ? 32u : 7u));
            int k = (j + v->chop_s) % n; char b[8], *p = b; const char *nm = 0;   /* (5.40: the sound it plays) */
            if (!nm && v->kit_sheet && v->kit_sheet[10 * k] > ' ') {   /* (5.42) the name given in the editor, as much as fits */
                int i = 0; while (i < 6 && v->kit_sheet[10 * k + i] >= ' ' && v->kit_sheet[10 * k + i] < 127) { b[i] = (char)v->kit_sheet[10 * k + i]; i++; }
                b[i] = 0; while (i > 1 && ws(b) > 54) b[--i] = 0; nm = b; }
            if (!nm) { int s = k + 1; if (s >= 10) *p++ = (char)('0' + s / 10); *p++ = (char)('0' + s % 10); *p = 0; nm = b; }
            ts(x + 28 - ws(nm) / 2, y + 5, nm, hit ? BG : C_HI);
            if (v->kit_vol) rect(x + 3, y + 24, 50 * v->kit_vol[k] / 100, 2, hit ? gfx_mix(BG, c, 12u) : gfx_mix(BG, c, 14u));   /* (5.38) its volume */
        }
        return;
    }
    if (v->wave) { graph_wave(v); return; }
    /* (Loup 2026-12-21, 5.73: "il y a toujours des craquements, enlève le coeur") the room it had: the four knobs as
     * faders, as FX's sends, the knob turned white; drawn again only when a value moves */
    graph_bars(v, tcol(v), 1);
}
/* four bars, as the knobs (FX's sends) */
static void graph_bars(const ui_view *v, uint16_t c, int num)   /* num: amounts only */
{
    int oy = Y_GRAPH + G_OY;
    if (!gfx_visible(0, oy, GFX_W, 100)) return;
    for (int i = 0; i < 4; i++) {
        if (!v->knob[i].label || v->knob[i].bar < 0) continue;
        const char *val = v->knob[i].value;   /* (a fader for an amount; a name, POLY, SIN, OFF: none) */
        if (num && !((val[0] >= '0' && val[0] <= '9') || ((val[0] == '-' || val[0] == '+') && val[1] >= '0' && val[1] <= '9'))) continue;
        int h = v->knob[i].bar * 80 / 100, x = i * 60 + 28;
        rect(x, oy + 10, 1, 80, C_LINE);
        uint16_t k = hot(v, i) ? HOT : v->knob[i].col ? v->knob[i].col : c;
        rect(x, oy + 90 - h, 1, h, k);
        rect(x - 3, oy + 90 - h, 7, 1, k);
    }
}
/* the arpeggiator: what it plays of the chord held, 16 steps */
static void graph_arp(const ui_view *v, uint16_t c)
{
    int oy = Y_GRAPH + G_OY;
    if (!gfx_visible(0, oy, GFX_W, 100)) return;
    for (int i = 0; i < v->arp_n && i < 16; i++) {
        int x = 6 + i * 14 + i / 4 * 4;
        if (v->arp_seq[i] == 255) { rect(x, oy + 85, 8, 1, C_DIM); continue; }
        int y = oy + 80 - v->arp_seq[i] * 60 / 100;
        rect(x, y, 8, 6, (v->arp_soft >> i) & 1u ? scale565(c, 3, 5) : c);
    }
}
/* (LoVE 5.69, Loup: "on sait où on en est dans les pages") the button's pages as GLO > MIX's rows: the one shown lit and
 * underlined in the track's colour, the others dim; spread over x0..236, or (too many) a window round the one shown, a
 * dim mark at a side cut */
static void draw_tabs(const ui_view *v, int x0, int y)
{
    int n = v->ntab, at = v->tab_at, room = 236 - x0, w[10], s = 0, e;
    if (!n || !gfx_visible(x0, y, GFX_W - x0, 20)) return;
    for (int k = 0; k < n; k++) w[k] = ws(v->tab[k]);
    for (;;) {                                           /* the first shown: the one shown and the next fit after it */
        int t = 0; e = at + 1 < n ? at + 1 : at;
        for (int k = s; k <= e; k++) t += w[k] + 8;
        if (t - 8 <= room - (s ? 6 : 0) - (e < n - 1 ? 6 : 0) || s == at) break;
        s++;
    }
    int t = 0; e = s;
    while (e < n && t + w[e] <= room - (s ? 6 : 0) - (e < n - 1 ? 6 : 0)) t += w[e++] + 8;
    int gap = 8;
    if (!s && e == n && n > 1) { gap = (room - t + 8 * n) / (n - 1); if (gap > 16) gap = 16; }   /* (all of them: spread as MIX's) */
    int x = x0;
    if (s) { rect(x, y + 6, 2, 6, G3); x += 6; }
    for (int k = s; k < e; k++) {
        ts(x, y, v->tab[k], k == at ? C_HI : G3);
        if (k == at) rect(x, y + 17, w[k], 2, tcol(v));
        x += w[k] + gap;
    }
    if (e < n) rect(234, y + 6, 2, 6, G3);
}
/* the foot: the 16 steps in view as thin bars (the playhead under), then the engine, the sound, the page */
static void draw_foot(const ui_view *v)
{
    if (!gfx_visible(0, Y_FOOT - 2, GFX_W, 40)) return;
    char b[24];
    rect(0, Y_FOOT - 2, 240, 1, C_LINE);
    for (int i = 0; i < 16; i++) {
        uint8_t f = v->cells[v->trk][i];
        int sx = 6 + i * 14 + i / 4 * 4;
        if (f & UC_OUT) continue;
        if (f & UC_NOTE) rect(sx, Y_FOOT + 2, 2, 9, tcol(v));
        else rect(sx, Y_FOOT + 9, 2, 2, C_DIM);
        if (f & UC_PLAY) rect(sx - 1, Y_FOOT + 13, 3, 3, WHITE);
    }
    if (v->ntab) { draw_tabs(v, 4, Y_FOOT + 18); return; }   /* (5.69: the engine and its sound in the head) */
    const char *en = v->kind[v->trk] ? v->kind[v->trk] : "";
    int x = ts(4, Y_FOOT + 20, cut(b, en, 8, 72), C_HI);
    char ti[24]; cut(ti, v->page_name, 16, 120);
    int room = 236 - ws(ti) - 10 - (x + 10);
    const char *sn = v->sound[v->trk] ? v->sound[v->trk] : "";
    { int same = 1; for (int k = 0; same && (sn[k] || en[k]); k++) same = sn[k] == en[k];   /* (PULSE PULSE: the sound chosen instead) */
      if (same && v->pad_names[0]) sn = v->pad_names[v->drum_sel & 15]; }
    ts(x + 10, Y_FOOT + 20, cut(b, sn, 12, room), C_AMB);
    tsr(236, Y_FOOT + 20, ti, C_GRAY);
}
static void fit3(const gfx_font *big, int x, int y, int w, int h, const char *s, uint16_t c, int align);
/* (3.4.4) a line too long for the title (HOME > SYSTEM: the last stop, "RESTART IN MIX/FX · ECHO · 3 MIN · CPU 97% ·
 * 24 V · R04"): on two lines over the title, cut at the " · " nearest its middle */
static void long_info(const char *s)
{
    if (!gfx_visible(0, 0, GFX_W, 44)) return;
    int n = 0; while (s[n]) n++;
    int at = -1;
    for (int i = 0; i + 3 < n; i++)
        if (s[i] == ' ' && (unsigned char)s[i + 1] == 0xC2 && (unsigned char)s[i + 2] == 0xB7 && s[i + 3] == ' ' &&
            (at < 0 || (i > n / 2 ? i - n / 2 : n / 2 - i) < (at > n / 2 ? at - n / 2 : n / 2 - at))) at = i;
    char a[48], b[48];
    int la = at < 0 ? n : at; if (la > 47) la = 47;
    for (int i = 0; i < la; i++) a[i] = s[i];
    a[la] = 0;
    int lb = 0; if (at >= 0) for (const char *q = s + at + 4; *q && lb < 47; q++) b[lb++] = *q;
    b[lb] = 0;
    rect(0, 0, 240, 44, BG);
    fit3(&font_s, 4, 3, 232, font_s.cap, a, WHITE, 0);
    if (lb) fit3(&font_s, 4, 22, 232, font_s.cap, b, WHITE, 0);
    rect(4, 41, 232, 2, LV_ROSE);
}
/* (LoVE, Loup: "joli, fonctionnel, minimal") the sound chosen's filter (FILTERS, FILTER) or envelope (ENVELOPES, AMP):
 * one clean 2 px stroke in the track's colour over a faint fill, 2 px columns; a column = a fill and a stroke
 * (cheap: no per-pixel work) */
static void stroke2(const uint8_t *h, int n, int x0, int yb, uint16_t c)
{
    uint16_t fill = gfx_mix(BG, c, 7u);
    for (int k = 0; k < n; k++) {
        if (!h[k] && (!k || !h[k - 1])) continue;          /* (after its end: nothing, the base line only) */
        int y = yb - h[k], yn = k + 1 < n ? yb - h[k + 1] : y, t = y < yn ? y : yn, b = y > yn ? y : yn;
        if (h[k] > 2) rect(x0 + 2 * k, y + 2, 2, h[k] - 2, fill);
        rect(x0 + 2 * k, t, 2, b - t + 2, c);              /* (the stroke, joined to the next column) */
    }
}
/* (LoVE 5.38, Loup: show what the sound does, no sentence) the sample drawn: its peaks as one stroke over a faint fill;
 * SAMPLE: its loop lit; a break of yours: its cuts, the slice played lit */
static void graph_wave(const ui_view *v)
{
    if (!gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH)) return;
    uint16_t c = tcol(v); int yb = Y_GRAPH + 108, top = yb - 96;
    if (v->wv_ls != 255) rect(8 + 2 * v->wv_ls, top, 2 * (v->wv_le - v->wv_ls + 1), 98, gfx_mix(BG, c, 5u));
    for (int j = 0; j < v->wcut_n; j++) {
        int a = v->wcut[j], b = v->wcut[j + 1];
        if (j == v->wv_hit) rect(8 + 2 * a, top, 2 * (b - a), 98, gfx_mix(BG, c, 9u));
        if (j) rect(8 + 2 * a, top, 1, 98, C_LINE);
    }
    stroke2(v->wave, 112, 8, yb, c);
}
static void graph_drums(const ui_view *v, uint16_t c)
{
    if (!gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH)) return;
    int a = v->shape_a, b = v->shape_b, yb = Y_GRAPH + 108;
    uint8_t h[112];
    rect(8, yb + 2, 224, 1, C_LINE);
    if (a > 100) return;                                   /* (a sound without: the line alone) */
    if (v->shape_kind == 2) {                              /* ENVELOPE: up in ATTACK, down in DECAY (by its root: short ones seen), CURVE bends */
        int sq = 0; while ((sq + 1) * (sq + 1) <= b * 100) sq++;
        int at = 1 + a * 24 / 100, dc = 4 + sq * (104 - at) / 100, cu = v->shape_c / 34;
        for (int k = 0; k < 112; k++) {
            int l = k < at ? 256 * (k + 1) / at : k < at + dc ? 256 - 256 * (k - at + 1) / dc : 0;
            for (int q = cu; q > 0 && k >= at; q--) l = l * l / 256;
            h[k] = (uint8_t)(l * 92 / 256);
        }
    } else {                                               /* FILTER: TYPE's shape, TONE the cutoff, RESO the peak at it */
        int ty = v->shape_c;
        for (int k = 0; k < 112; k++) {
            int dx = k * 100 / 111 - a, ad = dx < 0 ? -dx : dx, g;   /* (g: 0 cut .. 60 passed, px) */
            if (ty == 1) dx = -dx;                         /* HP: LP's mirror */
            switch (ty) {
            case 2: case 3: g = 60 - ad * (ty == 3 ? 5 : 3); break;          /* BP, BP2 (narrower) */
            case 4: g = ad < 8 ? 8 + ad * 52 / 8 : 60; break;                 /* NOTCH */
            case 5: g = 40 + (ad < 10 ? (10 - ad) * 4 : 0); break;            /* PEAK */
            default: g = dx <= 0 ? 60 : 60 - dx * (ty == 6 ? 5 : 3); break;   /* LP, LP2 (steeper) */
            }
            if (ad < 6 && ty != 4 && ty != 5) g += b * (6 - ad) * 32 / 600;  /* RESO: up to 32 px at the cutoff */
            h[k] = (uint8_t)(g < 0 ? 0 : g > 92 ? 92 : g);
        }
    }
    stroke2(h, 112, 8, yb, c);
}
/* (LoVE, Loup 2026-12-24: "quand on touche on voit l'ADSR plutot que des faders") an envelope's 112 columns, its parts A D S R
 * (at, dc, rl: where the last three begin): one 2 px stroke over a faint fill, the parts of the knobs being turned lit, on their
 * length of the base line too; h0: the sound's own under it, once a knob has left it */
static void env_draw(const ui_view *v, const uint8_t *h, const uint8_t *h0, int at, int dc, int rl, uint16_t c)
{
    static const char N[4][4] = { "ATK", "DEC", "SUS", "REL" };
    int yb = Y_GRAPH + 108, e[5] = { 0, at, dc, rl, 112 }, lit = 0;
    for (int k = 0; k < 4; k++) if (hot(v, k) && v->knob[k].label) for (int j = 0; j < 4; j++) {
        const char *l = v->knob[k].label; int i = 0; while (i < 3 && l[i] == N[j][i]) i++;
        if (i == 3 && !l[3]) lit |= 1 << j;
    }
    rect(8, yb + 2, 224, 1, C_LINE);
    for (int j = 0; j < 4; j++) {
        if (j) rect(8 + 2 * e[j], yb + 2, 1, 4, C_DIM);
        if ((lit >> j) & 1) rect(8 + 2 * e[j], yb + 2, 2 * (e[j + 1] - e[j]), 2, HOT);
    }
    uint16_t fill = gfx_mix(BG, c, 7u), fill1 = gfx_mix(BG, c, 12u), own = gfx_mix(BG, c, 15u);
    int tx, ty, tw, th; gfx_tile(&tx, &ty, &tw, &th); int lo = yb - ty, hi = lo - th;   /* (this tile's heights over the base: the rest is not its own) */
    for (int k = 0, j = 0; k < 112; k++) {
        while (j < 3 && k >= e[j + 1]) j++;
        int x = 8 + 2 * k, in = (lit >> j) & 1;
        if (x + 2 <= tx || x >= tx + tw) continue;
        if (lo > 0 && h[k] - 2 > hi) rect(x, yb - h[k] + 2, 2, h[k] - 2, in ? fill1 : fill);
        for (int g = h0 ? 0 : 1; g < 2; g++) {             /* (each column's stroke joined to the one before: a part's first step is its own) */
            const uint8_t *q = g ? h : h0; int p = k ? q[k - 1] : 0, n = q[k], t = p > n ? p : n, b = p < n ? p : n;
            if (t && t > hi && b - 2 < lo) rect(x, yb - t, 2, t - b + (g ? 2 : 1), g ? in ? HOT : c : own);
        }
    }
}
/* the synths' ADSR (design-lead: as the drums' pictures): HALO's as it is heard (ev), else drawn from its four values */
static void graph_adsr(const ui_view *v, uint16_t c)
{
    if (!gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH)) return;
    if (v->ev_on) { env_draw(v, v->ev[0], v->ev_on > 1 ? v->ev[1] : 0, v->ev_part[0], v->ev_part[1], v->ev_part[2], c); return; }
    int at = 2 + v->prm[SP_ATK] * 26 / 100, dc = 3 + v->prm[SP_DEC] * 26 / 100, rl = 3 + v->prm[SP_REL] * 28 / 100;
    int sus = v->prm[SP_SUS] * 256 / 100, rs = 112 - rl, l = 0;
    uint8_t h[112];
    for (int k = 0; k < 112; k++) {                        /* (attack straight; decay and release fall as the voice does) */
        if (k < at) l = 256 * (k + 1) / at;
        else if (k < at + dc) l = sus + (256 - sus) * (at + dc - k - 1) * (at + dc - k - 1) / (dc * dc);
        else if (k < rs) l = sus;
        else l = sus * (112 - k - 1) * (112 - k - 1) / (rl * rl);
        h[k] = (uint8_t)(l * 92 / 256);
    }
    env_draw(v, h, 0, at, at + dc, rs, c);
}
static void graph_lfo(const ui_view *v, uint16_t c)
{
    if (!gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH)) return;
    int yb = Y_GRAPH + 108, wv = (v->prm[SP_LWAVE] * 4 + 50) / 100, l = 0;
    uint32_t r = 0x2545F491u;
    uint8_t h[112];
    rect(8, yb + 2, 224, 1, C_LINE);
    for (int k = 0; k < 112; k++) {                        /* two cycles; l -64..64 */
        int ph = k * 256 / 56 & 255;
        switch (wv) {
        case 0: { float sn, cs; sincos_((float)ph * (6.2831853f / 256.0f), &sn, &cs); l = (int)(sn * 64.0f); break; }
        case 1: l = ph < 128 ? ph - 64 : 191 - ph; break;
        case 2: l = 64 - ph / 2; break;
        case 3: l = ph < 128 ? 64 : -64; break;
        default: if (!(k % 19)) { r ^= r << 13; r ^= r >> 17; r ^= r << 5; l = (int)(r >> 25) - 64; } break;
        }
        h[k] = (uint8_t)(46 + l * 40 / 64);
    }
    stroke2(h, 112, 8, yb, c);
}
/* (LoVE, Loup 2026-12-26) DIST: the wave that comes out, over the one that went in; CHORUS: where its left and its right go */
static void graph_two(const ui_view *v, uint16_t c)
{
    if (!gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH)) return;
    int yb = Y_GRAPH + 108;
    rect(8, yb - 46, 224, 1, C_LINE);
    for (int g = 1; g >= 0; g--) {
        const uint8_t *h = v->ev[g]; uint16_t col = g ? gfx_mix(BG, c, 15u) : c;
        for (int k = 0; k < 112; k++) { int p = h[k ? k - 1 : 0], n = h[k], t = p > n ? p : n, b = p < n ? p : n; rect(8 + 2 * k, yb - t, 2, t - b + 2, col); }
    }
}
static void page_frame(const ui_view *v)
{
    const char *msg = v->toast ? v->toast : v->info;
    if (v->saving) msg = "SAVING";
    draw_head(v, msg, v->toast && v->toast_kind);
    uint16_t c = tcol(v);
    columns(v);
    switch (v->page) {
    case UI_ENV: graph_adsr(v, c); break;
    case UI_LFO: graph_lfo(v, c); break;
    case UI_FX: graph_bars(v, c, 0); break;
    case UI_ARP: graph_arp(v, c); break;
    case UI_SLICER:                                      /* (4.0.3) as SLOOP 2.8.5: a step that plays a full bar; GATE a closed
                                                            step as high as it stays open; STUT hatched (it repeats); the playing one */
        if (gfx_visible(0, Y_GRAPH, GFX_W, H_GRAPH))
            for (int i = 0; i < 16; i++) {
                int x = 6 + i * 14 + i / 4 * 2, y0 = Y_GRAPH + 14, h = 90; uint16_t col = v->slc_mode ? c : C_DIM;
                if ((v->slc_pat >> i) & 1u) rect(x, y0, 11, h, col);
                else if (v->slc_mode == 2) for (int y = y0; y < y0 + h; y += 4) rect(x, y, 11, 1, col);
                else { int o = h * (100 - v->slc_depth) / 100; rect(x, y0 + h - 1, 11, 1, C_LINE); if (o) rect(x, y0 + h - o, 11, o, C_DIM); }
                if (v->slc_mode && i == v->slc_at) rect(x, y0 + h + 4, 11, 3, WHITE);
            }
        break;
    default: if (v->shape_kind == 3) graph_two(v, c); else if (v->shape_kind) graph_drums(v, c); else graph_big(v); break;
    }
    if (!v->toast && !v->saving && v->info && v->page == UI_GENERIC && ws(v->info) > 232) long_info(v->info);
    draw_foot(v);
}

/* ---------------------------------------------------------------- TRACKS */
static void page_overview(const ui_view *v)          /* HOME 1: every track, its sound, its steps, its level */
{
    te_header(v, "", G3);                                /* (4.0.3, Sam: no title, the pattern's square in the corner) */
    int n = v->ntrk ? v->ntrk : 4, rh = 144 / n;     /* (five tracks: 28 px each, SLOOP 2.8.5's four: 36) */
    for (int i = 0; i < n; i++) {
        int y = 40 + i * rh, sel = i == v->trk, silent = v->mute[i] || !v->level[i];
        if (!gfx_visible(0, y, GFX_W, rh)) continue;
        uint16_t col = v->col[i], dm = dimc(col), on = litc(col), off = scale565(col, 1, 5), offt = scale565(col, 3, 5);   /* (Loup: lit brighter, off darker) */
        ui_tint(col);                                /* (LoVE, Loup) each row in its own track's pastels, never another's */
        char b[24], e[24], nm[2] = { (char)('1' + i), 0 };
        int big = rh >= 34, th = big ? 28 : rh - 4, sy = big ? 21 : rh - 11, sh = big ? 9 : 6;
        rect(2, y + 2, 26, th, sel ? on : off);
        tsc(15, y + 2 + (th - 16) / 2, nm, sel ? RGB(0, 0, 0) : offt);
        /* (LoVE, Loup) the track's name by its number, as its square: lit (its colour, black) when chosen, else dim */
        { int i2 = 0; const char *kd = v->kind[i] ? v->kind[i] : ""; for (; kd[i2] && i2 < 23; i2++) e[i2] = kd[i2]; e[i2] = 0; }
        int ty = y + (big ? 1 : 0), nx = 34;
        if (e[0]) { int we = ws(e); rect(30, y + 2, we + 8, 15, sel ? on : off); ts(34, ty, e, sel ? RGB(0, 0, 0) : offt); nx = 30 + we + 8 + 6; }
        { const char *sn = v->sound[i] ? v->sound[i] : ""; int same = 1; for (int k = 0; same && (sn[k] || e[k]); k++) same = sn[k] == e[k];   /* (PULSE's kit: its name again, not shown) */
          if (nx < 190 && !same) { cut(b, sn, 13, 196 - nx); ts(nx, ty, b, sel ? WHITE : G4); } }
        if (v->rec[i]) { rect(200, y + 2, 36, 15, TE_RED); ts(206, y + 1, "REC", WHITE); }
        else if (v->solo[i]) { rect(200, y + 2, 36, 15, WHITE); ts(202, y + 1, "SOLO", RGB(0, 0, 0)); }
        else if (v->mute[i]) ts(204, y + 1, "MUTE", G3);
        for (int j = 0; j < 16; j++) {
            uint8_t f = v->cells[i][j];
            int x = 34 + j * 10;
            if (f & UC_OUT) continue;
            uint16_t cc = (f & UC_NOTE) ? (silent ? G3 : sel ? col : dm) : G1;
            rect(x, y + sy, 8, sh, cc);
            if ((f & UC_NOTE) && !sel && !silent) rect(x, y + sy, 8, 2, col);
            if (f & UC_PLAY) rect(x, y + sy + sh + 1, 8, 2, WHITE);
        }
        rect(198, y + sy + 2, 38, 5, G1);
        if (!silent) rect(198, y + sy + 2, v->level[i] * 38 / 100, 5, sel ? col : G3);
    }
    ui_tint(tcol(v));
    dials(v, 184, v->toast ? v->toast : v->info, v->toast && v->toast_kind);
}

static void page_tracks(const ui_view *v)              /* (LoVE 5.46, Loup) HOME: the tracks' view; GLO > MIX (mx_row 1..6): the 4 tracks side by side, as the editor's */
{
    static const char *const ROW[6] = { "LEVEL", "PAN", "FILTER", "CHO", "DLY", "REV" };
    if (!v->mx_row) { page_overview(v); return; }
    te_header(v, "", G3);
    int n = v->ntrk > 4 || !v->ntrk ? 4 : v->ntrk;
    for (int i = 0; i < n; i++) {
        int cx = 30 + 60 * i, x0 = cx - 28, sel = i == v->trk, silent = v->mute[i] || !v->level[i];
        if (!gfx_visible(x0, 40, 56, 160)) continue;
        uint16_t col = v->col[i], on = litc(col), off = scale565(col, 1, 5), offt = scale565(col, 3, 5);
        ui_tint(col);                                    /* (each strip in its own track's pastels) */
        char b[16];
        rect(x0, 42, 56, 15, sel ? on : off);            /* its name, lit when chosen */
        tsc(cx, 41, v->kind[i] ? v->kind[i] : "", sel ? RGB(0, 0, 0) : offt);
        rect(cx - 9, 62, 10, 80, G1); rect(cx + 4, 62, 4, 80, G1);   /* the fader, the meter beside it */
        { int h = v->level[i] * 80 / 100; rect(cx - 9, 142 - h, 10, h, silent ? G3 : col); }
        { int h = v->mx_vu[i] * 80 / 100; rect(cx + 4, 142 - h, 4, h, v->mx_vu[i] >= 98 ? TE_RED : on); }
        int r = v->mx_row - 1;
        if (r) {                                         /* the row turned: where it stands */
            rect(cx - 24, 147, 48, 5, G1);
            if (r == 1) { rect(cx - 1, 145, 2, 9, G2); rect(cx - 2 + v->mx_pan[i] * 44 / 100, 146, 4, 7, C_HI); }
            else if (r == 2) { int f = v->mx_flt[i] * 24 / 100; rect(f < 0 ? cx + f : cx, 147, f < 0 ? -f : f, 5, C_HI); rect(cx - 1, 145, 2, 9, G2); }
            else rect(cx - 24, 147, v->mx_snd[i][r - 3] * 48 / 100, 5, C_HI);
        }
        tsc(cx, 155, cut(b, v->knob[i].value, 9, 56), hot(v, i) ? HOT : C_HI);
        if (v->mute[i]) { rect(cx - 26, 175, 24, 15, col); tsc(cx - 14, 174, "M", RGB(0, 0, 0)); }
        else { frame1(cx - 26, 175, 24, 15, G2); tsc(cx - 14, 174, "M", G3); }
        if (v->solo[i]) { rect(cx + 2, 175, 24, 15, WHITE); tsc(cx + 14, 174, "S", RGB(0, 0, 0)); }
        else { frame1(cx + 2, 175, 24, 15, G2); tsc(cx + 14, 174, "S", G3); }
    }
    ui_tint(tcol(v));
    const char *msg = v->toast ? v->toast : v->info;
    if (msg && msg[0]) { dials(v, 196, msg, v->toast && v->toast_kind); return; }
    if (!gfx_visible(0, 214, GFX_W, 26)) return;
    int w = 0; for (int k = 0; k < 6; k++) w += ws(ROW[k]);
    int gap = (232 - w) / 5, x = 4;
    for (int k = 0; k < 6; k++) {                        /* the rows SELECT turns, the one on the knobs lit */
        int wk = ws(ROW[k]);
        ts(x, 218, ROW[k], k == v->mx_row - 1 ? C_HI : G3);
        if (k == v->mx_row - 1) rect(x, 235, wk, 2, tcol(v));
        x += wk + gap;
    }
}

/* ---------------------------------------------------------------- REC: armed, its count-in, a free take */
static void rec_rows(const ui_view *v, int y0)
{
    int n = v->ntrk ? v->ntrk : 4, rh = n > 4 ? 15 : 19;
    for (int i = 0; i < n; i++) {
        int y = y0 + i * rh, armed = i == v->trk;
        char b[24];
        if (!gfx_visible(0, y, GFX_W, rh)) continue;
        if (armed) { rect(0, y, 240, rh - 1, TE_RED); rect(1, y + 1, 238, rh - 3, BG); }
        rect(4, y + 2, 11, rh - 5, armed ? v->col[i] : dimc(v->col[i]));
        ts(22, y + (rh - 16) / 2, cut(b, v->sound[i], 10, 80), armed ? WHITE : G3);
        for (int j = 0; j < 16; j++) {
            uint8_t f = v->cells[i][j];
            rect(106 + j * 8, y + 4, 6, rh - 8, (f & UC_NOTE) ? (armed ? v->col[i] : dimc(v->col[i])) : (f & UC_OUT) ? BG : G1);
        }
    }
}
static void page_rec(const ui_view *v)
{
    static const char *const TT[5] = { "REC READY", "REC READY", "REC READY", "COUNT-IN", "FREE TAKE" };
    te_header(v, TT[v->rec_kind % 5], TE_RED);
    char b[24];
    if (v->rec_kind == 4) {                              /* a free take: its seconds, the loop it would make */
        if (gfx_visible(0, 42, GFX_W, 106)) {
            int n = v->take_secs > 99 ? 99 : v->take_secs;
            disc(18, 72, 9, v->blink ? TE_RED : dimc(ui_knob_col[3]));
            *put_u(b, (uint32_t)n) = 0; tl(108 - wl(b), 60, b, WHITE);   /* (4.0.1: the seconds in the large type) */
            ts(112, 86, "S", G3);
            rect(132, 48, 1, 54, G1);
            if (v->take_bars) {
                *put_u(b, v->take_bars) = 0;
                tl(146, 46, b, tcol(v));
                ts(146 + wl(b) + 6, 60, v->take_bars == 1 ? "BAR" : "BARS", G3);
                *put_u(b, v->take_bpm) = 0;
                int x = ts(146, 84, b, WHITE); ts(x + 4, 84, "BPM", G3);
            } else tl(146, 46, "-", G3);
            tsc(120, 122, "PRESS REC ON THE 1", TE_RED);
        }
        rec_rows(v, 148);
        if (gfx_visible(0, 224, GFX_W, 16)) { ts(4, 224, "REC: CLOSE", G3); tsr(236, 224, "PLAY: DROP", G3); }
        return;
    }
    if (gfx_visible(0, 42, GFX_W, 64)) {
        static const char *const L1[3] = { "PLAY FREELY", "PLAY A NOTE", "PRESS PLAY" };
        static const char *const L2[3] = { "THEN REC ON THE 1", "IT STARTS THE LOOP", "4 CLICKS, THEN REC" };
        static const char *const L3[3] = { "THE TEMPO FOLLOWS", "PLAY: GO  REC: OFF", "REC: CANCEL" };
        if (v->rec_kind == 3) {
            b[0] = (char)('0' + v->count_n % 10); b[1] = 0; tl(100, 58, b, WHITE);
            disc(60, 73, 12, TE_RED);
            ts(144, 56, "COUNT-IN", G4);
            ts(144, 76, "REC: CANCEL", G3);
        } else {
            int m = v->rec_kind % 3;
            disc(28, 72, 18, v->blink ? TE_RED : dimc(ui_knob_col[3]));
            disc(28, 72, 7, BG);
            ts(60, 48, L1[m], WHITE);
            ts(60, 66, L2[m], G4);
            ts(60, 84, L3[m], G3);
        }
    }
    rec_rows(v, 106);
    dials(v, 184, v->toast ? v->toast : v->info, v->toast && v->toast_kind);
}

/* ---------------------------------------------------------------- the layers: 16 tiles as the 16 white keys */
static void layer_title(const ui_view *v)
{
    if (!gfx_visible(0, 0, GFX_W, 40)) return;
    char b[40];
    uint16_t col = v->title_col ? v->title_col : tcol(v);
    int x = tl(4, 4, v->title, col);
    const char *sub = v->toast ? v->toast : v->info ? v->info : v->sub;
    uint16_t sc = v->toast ? (v->toast_kind ? TE_RED : WHITE) : v->info ? WHITE : G3;
    int lw = ws("LOCK") + 8;                             /* (4.0.2, Sam: PUNCH's FADE beside the title, seen locked too;
                                                            the LOCK on the top line only, the line under it whole) */
    int room = 236 - (x + 10) - (v->locked && !v->head_r[0] ? 46 : 0);
    if (ws(sub) > room && !v->locked) room = 236 - (x + 10);
    if (ws(sub) <= room) ts(x + 10, 16, sub, sc);
    else {                                               /* (long: under the title, from the left) */
        cut(b, sub, 29, room > 0 ? room : 0);
        ts(x + 10, 16, b, sc);
    }
    if (v->locked) { rect(236 - lw, 2, lw, 15, WHITE); ts(240 - lw, 2, "LOCK", RGB(0, 0, 0)); }
    if (v->head_r[0]) ts(x + 10, 2, cut(b, v->head_r, 9, 236 - lw - 6 - (x + 10)), G3);
    rect(0, 39, 240, 1, G1);
}
static void tile_mark_cond(int x, int flags, uint16_t fg, int y)
{
    if (flags & TF_FILL) { rect(x + 4, y + 7, 2, 7, fg); rect(x + 4, y + 7, 5, 2, fg); rect(x + 4, y + 10, 4, 2, fg); }
    else if (flags & TF_NOFILL) for (int d = 0; d < 6; d++) { rect(x + 4 + d, y + 7 + d, 2, 2, fg); rect(x + 9 - d, y + 7 + d, 2, 2, fg); }
}
/* (LoVE, Loup) SOUNDS as a list, as an iPod classic's: seven rows of the page's 16 (the key that picks each on the
 * left: its number in the category), the sound playing on a band of the track's colour, shaded top to foot; the favourites a rose dot; a thin
 * bar on the right for where the rows are among the 16 */
static void list_rows(const ui_view *v)
{
    enum { Y0 = 41, RH = 20, NR = 7 };
    int n = 0, cur = -1;
    for (int i = 0; i < 16; i++) if (v->tile[i].style != T_NONE) { n = i + 1; if (v->tile[i].style == T_WHITE) cur = i; }
    int top = cur < 0 ? 0 : cur - NR / 2;
    if (top > n - NR) top = n - NR;
    if (top < 0) top = 0;
    uint16_t col = v->title_col ? v->title_col : tcol(v);
    int lum = 2 * ((col >> 11) << 3) + 5 * (((col >> 5) & 63) << 2) + ((col & 31) << 3);
    uint16_t ink = lum > 1100 ? RGB(0, 0, 0) : WHITE;
    char b[24], k[8];
    for (int r = 0; r < NR; r++) {
        int i = top + r, y = Y0 + r * RH;
        if (i >= n || !gfx_visible(0, y, GFX_W, RH)) continue;
        const ui_tile *t = &v->tile[i];
        int on = t->style == T_WHITE;
        if (on) for (int l = 0; l < RH; l++) rect(0, y + l, 232, 1, gfx_mix(col, l < RH / 2 ? WHITE : RGB(0, 0, 0), l < RH / 2 ? 7 - l : (l - RH / 2) * 3 / 2));
        else rect(10, y + RH - 1, 214, 1, G1);
        *put_u(k, (uint32_t)(v->list_base + i + 1)) = 0;
        ts(6, y + 2, k, on ? ink : G3);
        char nm[24]; int l = 0, dig = 1;                 /* (DX7 names: " -RHODES- ", "VOICE    1": one space; a place with
                                                            nothing, its number only: "--") */
        for (const char *q = t->text; *q && l < 23; q++) if (*q != ' ' || (l && q[1] && q[1] != ' ')) { dig &= *q >= '0' && *q <= '9'; nm[l++] = *q; }
        nm[l] = 0;
        ts(32, y + 2, cut(b, l && !dig ? nm : "--", 23, 176), on ? ink : t->style == T_EMPTY ? G3 : WHITE);
        if (t->flags & TF_DOT) disc(212, y + RH / 2, 3, on ? ink : RGB(255, 79, 176));
        if (on) ts(222, y + 2, ">", ink);
    }
    if (n > NR && gfx_visible(234, Y0, 6, NR * RH)) {
        rect(235, Y0, 3, NR * RH, G1);
        rect(235, Y0 + top * RH * NR / n, 3, NR * NR * RH / n, col);
    }
}
static void tiles(const ui_view *v)
{
    for (int i = 0; i < 16; i++) {
        const ui_tile *t = &v->tile[i];
        int r = i / 4, c = i % 4, x = 2 + c * 60, y = 40 + r * 36 + 2;
        if (!gfx_visible(x, y, 56, 32) || t->style == T_NONE) continue;
        uint16_t col = t->col ? t->col : tcol(v), bg = G1, fg = G3, top = 0;
        int blink_off = (t->flags & TF_BLINK) && !v->blink;
        switch (t->style) {
        case T_ON: bg = col; fg = RGB(0, 0, 0); break;
        case T_WHITE: bg = WHITE; fg = RGB(0, 0, 0); break;
        case T_RED: bg = TE_RED; fg = WHITE; break;
        case T_FRAME: bg = G1; fg = col; top = col; break;
        case T_DIM: bg = G1; fg = G4; break;
        case T_GAUGE: bg = G1; fg = WHITE; break;
        default: bg = G1; fg = G3; break;               /* T_EMPTY */
        }
        if (blink_off) { bg = G1; fg = col; top = col; }
        if (t->flags & TF_BAR) top = t->style == T_ON ? WHITE : col;
        if (t->flags & TF_PLAY) top = WHITE;
        rect(x, y, 56, 32, bg);
        if (t->style == T_GAUGE) rect(x, y, 56 * t->lvl / 100, 32, col);
        if (t->flags & TF_LEVEL) { rect(x + 4, y + 26, 48, 3, G2); rect(x + 4, y + 26, 48 * t->lvl / 100, 3, t->style == T_ON ? RGB(0, 0, 0) : col); }
        if (top) rect(x, y, 56, 3, top);
        char b[24], b2[24], tn[24];
        const char *s = t->text;
        { while (*s == ' ') s++; int l = 0; for (int q = 0; s[q] && l < 23; q++) if (s[q] != ' ' || s[q + 1] != ' ') tn[l++] = s[q]; while (l && tn[l - 1] == ' ') l--; tn[l] = 0; s = tn; }   /* (DX7 names: " -RHODES- ", "VOICE    1": one space) */
        int spc = 0; for (int q = 0; s[q]; q++) spc |= s[q] == ' ';
        int one = ws(s) <= (spc ? 52 : 56);         /* (one line while it fits at the font's own width: Barlow is narrow
                                                            already, and narrowed further it blurs; else on two lines) */
        pend = 0;
        if (one || !s[1]) tsc(x + 28, y + 7 + ((t->flags & TF_LEVEL) ? -3 : 0), cut(b, s, 23, 56), fg);
        else {                                           /* on two lines: at the last space when both halves fit (SOFT
                                                            PAD), else (LoVE: GRANDPIANO, FMRHODES18) at a space - . / or
                                                            a digit near the middle, else at the middle */
            int n = 0; while (s[n]) n++;
            int at = n / 2, skip = 0, best = 1 << 30;
            for (int j = 1; j < n && j < 23; j++) {          /* each place scored: both halves fit first, then a space, a
                                                            - . / or a digit's start, then the nearest the middle */
                int sk = s[j] == ' ', sep = sk || s[j - 1] == '-' || s[j - 1] == '.' || s[j - 1] == '/'
                    || (s[j] >= '0' && s[j] <= '9' && !(s[j - 1] >= '0' && s[j - 1] <= '9'));
                if (s[j - 1] == ' ' || ((uint8_t)s[j] & 0xC0) == 0x80) continue;
                int l; for (l = 0; l < j; l++) b2[l] = s[l]; b2[l] = 0;
                int sc = (tile_fits(b2) && tile_fits(s + j + sk) ? 0 : 1000) + (sk ? 0 : sep ? 10 : 40) + 2 * (j > n / 2 ? j - n / 2 : n / 2 - j);
                if (sc < best) { best = sc; at = j; skip = sk; }
            }
            int k; for (k = 0; k < at && k < 23; k++) b2[k] = s[k]; b2[k] = 0;
            if (!tile_fits(b2) || !tile_fits(s + at + skip)) ui_cut_seen(s);
            tsc(x + 28, y + 2, cut(b, b2, 23, 56), fg); tsc(x + 28, y + 16, cut(b, s + at + skip, 23, 56), fg);
        }
        if (t->flags & TF_DOT) rect(x + 50, y + 5, 3, 3, fg);
        tile_mark_cond(x, t->flags, fg, y - 2);
    }
}
/* FX held: the 27 keys as a keyboard, four rows of four white keys with the black keys between them */
static void punch_tiles(const ui_view *v)
{
    static const uint8_t AFTER[11] = { 0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14 };   /* the white key each black one follows */
    char b[24];
    for (int r = 0; r < 4; r++) {
        int y0 = 40 + r * 36;
        if (!gfx_visible(0, y0, GFX_W, 36)) continue;
        for (int c = 0; c < 4; c++) {
            const ui_tile *t = &v->tile[r * 4 + c];
            int x = 2 + c * 60, on = t->style == T_WHITE, off = t->style == T_EMPTY;   /* (5.28 MUTE: EMPTY, muted) */
            ui_tint(t->col ? t->col : tcol(v));
            rect(x, y0 + 19, 56, 17, on ? WHITE : off ? BG : G1);
            if (!on && !off) rect(x, y0 + 19, 56, 2, dimc(t->col ? t->col : tcol(v)));
            if (off) frame1(x, y0 + 19, 56, 17, G1);
            tsc(x + 28, y0 + 20, cut(b, t->text, 7, 56), on ? RGB(0, 0, 0) : off ? C_DIM : G4);
        }
        for (int i = 0; i < 11; i++) {
            const ui_tile *t = &v->btile[i];
            int w = AFTER[i], x;
            if (w / 4 != r) continue;
            x = w % 4 < 3 ? 60 * (w % 4 + 1) - 26 : 238 - 52;
            int on = t->style == T_WHITE;
            ui_tint(t->col ? t->col : tcol(v));
            if (!on) rect(x, y0, 52, 17, G2);
            rect(x + 1, y0 + 1, 50, 15, on ? WHITE : BG);
            tsc(x + 26, y0 + 1, cut(b, t->text, 6, 50), on ? RGB(0, 0, 0) : t->style == T_EMPTY ? C_DIM : G3);
        }
    }
    ui_tint(tcol(v));
}

/* ---------------------------------------------------------------- SONG: the song, line by line */
static void page_song(const ui_view *v)
{
    layer_title(v);
    if (gfx_visible(0, 40, GFX_W, 144)) {
        char b[24];
        for (int i = 0; i < v->sg_n; i++) {
            const ui_songrow *r = &v->sg[i];
            int y = 44 + i * 27, sel = r->flags & SR_SEL;
            rect(2, y, 236, 24, sel ? G2 : G1);
            if (sel) rect(2, y, 3, 24, WHITE);
            *put_u(b, r->num) = 0; ts(10, y + 4, b, sel ? WHITE : G3);
            *put_u(b, (uint32_t)r->pat + 1u) = 0;
            rect(50, y + 3, 22, 18, r->flags & SR_EMPTY ? G1 : tcol(v)); tsc(61, y + 4, b, r->flags & SR_EMPTY ? G3 : RGB(0, 0, 0));
            char *p = put_u(b, r->bars); const char *u = r->bars == 1 ? " BAR" : " BARS"; while (*u) *p++ = *u++; *p = 0;
            ts(84, y + 4, b, sel ? WHITE : G4);
            if (r->flags & SR_MIX) ts(170, y + 4, "MIX", G3);
            if (r->flags & SR_MUTE) ts(200, y + 4, "OFF", TE_RED);
            if (r->flags & SR_PLAY) { rect(2, y + 22, 236, 2, WHITE); }
        }
        if (!v->sg_n) tsc(120, 100, "EMPTY: KEY 2, THEN PLAY", G3);
    }
    dials(v, 184, 0, 0);
}

/* ---------------------------------------------------------------- the menu (HOME held), SLOOP 2.8.5's */
/* (LoVE, Loup) SAVE: the clips as the editor's session grid (keys: four white a track, the first four black the scenes). A column a track (its name on top), a row a scene; a clip
 * with notes a faint cell with ▶, the one playing full in its track's colour with its loop's progress dark along its foot,
 * the one waiting for the bar framed and blinking. The four scenes on the keys only (ALGORITHM scrolls), each its name and colour;
 * under the grid the keyboard: four white keys a scene, in the tracks' colours, its number under them; the black key after
 * each four's first ▶ that scene. A clip held (to copy it): framed white */
static void tri5(int x, int y, uint16_t c) { for (int i = 0; i < 4; i++) rect(x + i, y + i, 1, 9 - 2 * i, c); }
/* (LoVE, Loup 2026-12-21) a scene's colour, chosen in the editor (web/src/live.js SCN_COL, same order) */
static const uint16_t SCN_COL[9] = { 0, RGB(255, 79, 176), RGB(255, 64, 64), RGB(255, 150, 40), RGB(255, 220, 60), RGB(90, 220, 110), RGB(60, 210, 230), RGB(61, 140, 255), RGB(235, 235, 235) };
#ifndef LN_ROWS
#define LN_ROWS 6                                  /* (Loup 2026-12-21: 6 scenes a screen) */
#endif
static void tsn(int x, int y, const char *s, int w, uint16_t c) { char b[24]; ts(x, y, cut(b, s, 6, w), c); }   /* (a name: narrowed only when it must, cut() keeps the pending width) */
static void page_launch(const ui_view *v)
{
    enum { X0 = LN_ROWS == 4 ? 56 : 64, CW = LN_ROWS == 4 ? 46 : 44, KY = 184, ROWS = LN_ROWS, RH = ROWS == 4 ? 31 : 20, Y0 = ROWS == 4 ? 60 : 62 };
    layer_title(v);
    char b[8];
    if (gfx_visible(0, 40, GFX_W, 18)) {
        for (int t = 0; t < 4; t++) tsc(X0 + t * CW + CW / 2 - 1, 40, v->kind[t] ? v->kind[t] : "", t == v->trk ? litc(v->col[t]) : v->col[t]);
        for (int i = 0; i < SEQ_NPAT; i++)               /* (where the four on the keys are among the 16: lit; a scene with clips: grey) */
            rect(4 + i * 3, 45, 2, 9, i >= v->ln_top && i < v->ln_top + 4 ? C_HI : v->tile[i].trks & 15 ? G3 : G1);
    }
    /* (LoVE 2026-12-21, Loup: "moins de scènes, nommées") the scenes around the four on the keys, each its number, colour
     * and name, each clip its name (ALGORITHM scrolls) */
    int w0 = ROWS == 4 ? v->ln_top : v->ln_top < 1 ? 0 : v->ln_top - 1 > SEQ_NPAT - ROWS ? SEQ_NPAT - ROWS : v->ln_top - 1;
    for (int r = w0; r < w0 + ROWS && r < SEQ_NPAT; r++) {
        int y = Y0 + (r - w0) * RH, in = r >= v->ln_top && r < v->ln_top + 4;
        if (!gfx_visible(0, y, GFX_W, RH)) continue;
        const ui_tile *t = &v->tile[r];
        const uint8_t *sn = v->ln_scn ? v->ln_scn[r] : 0;
        int ask = (t->flags & TF_BLINK) && t->style == T_FRAME, q = 0, named = sn && sn[0];
        for (int j = 0; j < 4; j++) q |= v->ln_next[j] == r;
        uint16_t nc = ask ? (v->blink ? WHITE : G3) : !in ? G3 : q && !v->blink ? G3 : C_HI;
        if (t->flags & TF_BAR) rect(0, y + 1, 2, RH - 4, LV_ROSE);   /* (in the chain) */
        char nm[8]; nm[0] = 0; if (named) { for (int i = 0; i < 6; i++) nm[i] = (char)sn[i]; nm[6] = 0; }
        int x = 6, ty = ROWS == 4 ? (named ? y - 1 : y + 6) : y + 1;
        if (sn && sn[6] && sn[6] <= 8) { disc(ROWS == 4 ? 10 : 8, ty + 8, 4, in ? SCN_COL[sn[6]] : gfx_mix(BG, SCN_COL[sn[6]], 10)); x = ROWS == 4 ? 18 : 15; }
        if (ROWS == 4 || !named) { *put_u(b, (uint32_t)r + 1u) = 0; ts(x, ty, b, nc); }
        if (named) { if (ROWS == 4) tsn(6, y + 14, nm, 48, nc); else tsn(x, ty, nm, X0 - 3 - x, nc); }
        for (int j = 0; j < 4; j++) {
            int x = X0 + j * CW, has = (t->trks >> j) & 1, play = (t->trks >> (4 + j)) & 1;
            uint16_t c = v->mute[j] ? G4 : j == v->trk ? litc(v->col[j]) : v->col[j];
            if (!in) c = gfx_mix(BG, c, 14);
            rect(x, y, CW - 2, RH - 2, play ? c : has ? gfx_mix(BG, c, in ? 6 : 10) : in ? G1 : gfx_mix(BG, G1, 16));
            const uint8_t *cn = v->ln_cln ? v->ln_cln + ((size_t)j * SEQ_NPAT + (size_t)r) * 6u : 0;
            if (cn && cn[0]) { char cb[8]; for (int i = 0; i < 6; i++) cb[i] = (char)cn[i]; cb[6] = 0; tsn(x + 4, ROWS == 4 ? y + 6 : y - 1, cb, CW - 8, play ? RGB(0, 0, 0) : has ? c : G3); }
            else if (has || play) tri5(x + 6, y + (RH - 2 - 9) / 2, play ? RGB(0, 0, 0) : c);
            if (play) rect(x, y + RH - (ROWS == 4 ? 6 : 4), (CW - 2) * v->ln_prog[j] / 100, ROWS == 4 ? 3 : 2, gfx_mix(c, RGB(0, 0, 0), 20));
            if (v->ln_next[j] == r && v->blink) { frame1(x, y, CW - 2, RH - 2, c); frame1(x + 1, y + 1, CW - 4, RH - 4, c); }
            if (v->ln_copy / 5 == r && (v->ln_copy % 5 == 0 || v->ln_copy % 5 == j + 1)) { frame1(x, y, CW - 2, RH - 2, WHITE); frame1(x + 1, y + 1, CW - 4, RH - 4, WHITE); }
        }
    }
    if (!gfx_visible(0, KY, GFX_W, GFX_H - KY)) return;
    for (int i = 0; i < 16; i++) {                       /* the white keys: four a track, in its colour, each its scene's number */
        rect(i * 15, KY, 14, 56, G2);
        rect(i * 15, KY + 50, 14, 6, v->col[i / 4]);
        *put_u(b, (uint32_t)(v->ln_top + i % 4) + 1u) = 0; tsc(i * 15 + 7, KY + 33, b, C_HI);
    }
    static const uint8_t AFTER[11] = { 0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14 };
    for (int j = 0; j < 11; j++) {                       /* the black keys */
        int a = AFTER[j], x = a * 15 + 9;
        rect(x - 1, KY, 12, 30, BG); rect(x, KY, 10, 29, G1);
        if (j < 4) tri5(x + 3, KY + 16, WHITE);             /* (the first four: the scenes) */
    }
}
static void page_menu(const ui_view *v)
{
    static const char *const MS[8] = { "PANEL", "AUDIO", "REC", "MIDI", "MIDI 2", "SYNC", "LOAD", "SYSTEM" };   /* (fw/main.c HOME_SEC) */
    int sec = v->dpage % 8;
    char b[24];
    if (gfx_visible(0, 0, GFX_W, 21)) {
        const char *m = v->toast ? v->toast : v->info;
        if (m && m[0]) ts(4, 1, cut(b, m, 29, 232), C_HI);
        else { ts(4, 1, "MENU", C_HI); char *p = b; const char *q = MS[sec]; while (*q) *p++ = *q++; *p++ = ' '; p = put_u(p, (uint32_t)sec + 1u); *p++ = '/'; p = put_u(p, 8u); *p = 0; tsr(236, 1, b, C_GRAY); }
        rect(0, H_HEAD, 240, 1, C_LINE);
    }
    int x = 4;
    for (int i = sec < 2 ? 0 : sec - 2; i < 8; i++) {   /* the sections as tabs: this one lit (5.28: 12, from two before it) */
        int w = ws(MS[i]);
        if (x + w > 236) break;
        if (i == sec) rect(x - 2, H_HEAD + 3, w + 4, 18, C_LINE);
        ts(x, H_HEAD + 4, MS[i], i == sec ? WHITE : C_DIM);
        x += w + 6;
    }
    if (sec == 6) {                                      /* (LoVE) LOAD: where a half's time goes, a bar each (85 %: the guard cuts voices) */
        static const char *const LN[7] = { "DUST", "HALO", "ACID", "PULSE", "MIX FX", "CORE 1", "CORE 2" };
        for (int r = 0; r < 7; r++) {
            int y = H_HEAD + 28 + r * 24 + (r >= 5 ? 12 : 0), pc = v->ld[r];
            if (!gfx_visible(0, y, GFX_W, 20)) continue;
            uint16_t c = r < 4 && v->col[r] ? v->col[r] : C_HI;
            ts(4, y, LN[r], r < 4 ? c : C_GRAY);
            if (r == 6 && pc == 255) { tsr(236, y, "OFF", C_DIM); continue; }
            rect(60, y + 4, 116, 9, scale565(c, 1, 5));
            rect(60, y + 4, (pc > 100 ? 100 : pc) * 116 / 100, 9, c);
            if (r >= 5) rect(60 + 99, y + 1, 1, 15, C_GRAY);
            char *p = put_u(b, (uint32_t)pc);
            if (r == 5) { *p++ = '/'; p = put_u(p, v->ld[7]); }
            *p++ = '%'; *p = 0; tsr(236, y, b, C_HI);
        }
        return;
    }
    for (int r = 0; r < 4; r++) {                        /* KNOB r + 1: its row, the value large */
        const ui_knob *k = &v->knob[r];
        int y = H_HEAD + 25 + r * 48;
        if (!k->label || !k->label[0] || !gfx_visible(0, y, GFX_W, 50)) continue;
        int cur = hot(v, r);
        rect(4, y + 2, 4, 42, cur ? WHITE : tcol(v));
        char kk[3] = { 'K', (char)('1' + r), 0 };
        int xv = ts(14, y, kk, tcol(v));
        ts(xv + 6, y, cut(b, k->label, 22, 236 - xv - 6), cur ? WHITE : C_GRAY);
        if (k->value[0] && wl(k->value) <= 222) tl(14, y + 16, k->value, cur ? WHITE : C_HI);
        else if (k->value[0]) ts(14, y + 24, k->value, cur ? WHITE : C_HI);
        else ts(14, y + 24, "TURN RIGHT", cur ? WHITE : C_DIM);
    }
}

/* ---------------------------------------------------------------- (4.0.1, Sam) SLOOP 3's sequencer screens: NOTES and the
 * DRUMS grid as SLOOP 3.3.8 drew them, with its dials (the rest keeps SLOOP 2.8.5's layout) */
#define TXT    WHITE
#define DIM    gfx_mix(BG, WHITE, 20)
#define PANEL  G1
#define PANEL2 G2
#define LINE   gfx_mix(BG, WHITE, 9)
#define YEL    LV_ROSE
#define FOOT_Y 180
static void fit3(const gfx_font *big, int x, int y, int w, int h, const char *s, uint16_t c, int align)
{
    const gfx_font *f = big;
    int sp = 0;
    if (f == &font_l && gfx_text_w(f, s) > w) f = &font_m;
    if (f == &font_m && gfx_text_w(f, s) > w) f = &font_s;
    if (f == &font_s) while (sp > -2 && (gfx_spacing(sp), gfx_text_w(f, s)) > w) sp--;
    gfx_spacing(sp);
    if (f == &font_s && gfx_text_w(f, s) > w) {           /* (still too wide: the letters condensed, down to 75 %) */
        gfx_spacing(-1);
        for (int c = 92; c >= 62 && (gfx_condense(c), gfx_text_w(f, s)) > w; c -= 4) { }
    }
    char cut[48];
    if (gfx_text_w(f, s) > w) {                           /* (still too wide: cut at its end, never over its neighbours) */
        int n = 0; while (s[n] && n < 47) { cut[n] = s[n]; n++; }
        cut[n] = 0;
        while (n > 1 && gfx_text_w(f, cut) > w) { do n--; while (n > 1 && ((unsigned char)cut[n] & 0xC0) == 0x80); cut[n] = 0; }
        s = cut;
    }
    int tw = gfx_text_w(f, s), tx = align == 0 ? x : align == 1 ? x + (w - tw) / 2 : x + w - tw;
    gfx_text(f, tx, y + (h - f->cap) / 2, s, c);
    gfx_spacing(0); gfx_condense(100);
}
static float sqrt_(float x)                              /* a guess from the exponent, three Newton steps */
{
    if (x <= 0.0f) return 0.0f;
    union { float f; uint32_t u; } r; r.f = x; r.u = (r.u >> 1) + 0x1FC00000u;
    float y = r.f;
    y = 0.5f * (y + x / y); y = 0.5f * (y + x / y); y = 0.5f * (y + x / y);
    return y;
}
static float atan2_(float y, float x)                    /* radians, to about 1e-5 */
{
    float ax = x < 0.0f ? -x : x, ay = y < 0.0f ? -y : y;
    float a = (ax > ay ? ay / (ax + 1e-12f) : ax / (ay + 1e-12f)), s = a * a;
    float r = a * (0.9998660f + s * (-0.3302995f + s * (0.1801410f + s * (-0.0851330f + s * 0.0208351f))));
    if (ay > ax) r = 1.5707963f - r;
    if (x < 0.0f) r = 3.1415927f - r;
    return y < 0.0f ? -r : r;
}
static void dial3(int cx, int cy, int r, int t, int val, uint16_t c, uint16_t needle)
{
    if (!gfx_visible(cx - r - 1, cy - r - 1, 2 * r + 3, 2 * r + 3)) return;
    /* a ring of 270 degrees open at the bottom, lit up to the value: each pixel's distance (the ring, its edges
     * anti-aliased) and its angle (lit or not) */
    float u = (float)val * 0.01f, ro = (float)r, ri = (float)(r - t);
    for (int y = cy - r - 1; y <= cy + r + 1; y++) for (int x = cx - r - 1; x <= cx + r + 1; x++) {
        if (!gfx_visible(x, y, 1, 1)) continue;
        float dx = (float)x + 0.5f - (float)cx, dy = (float)cy - ((float)y + 0.5f), d = sqrt_(dx * dx + dy * dy);
        float cov = d < ri ? d - ri + 1.0f : d > ro ? ro + 1.0f - d : 1.0f;
        if (cov <= 0.0f) continue;
        if (cov > 1.0f) cov = 1.0f;
        float a = atan2_(dy, dx) * 57.29578f;                 /* degrees, from the right, counter-clockwise */
        float pos = (225.0f - (a < -90.0f ? a + 360.0f : a)) / 270.0f;   /* 0 at its start (down left) .. 1 */
        if (pos < 0.0f || pos > 1.0f) continue;               /* the gap at the bottom */
        uint16_t px = pos <= u + 0.004f ? c : gfx_mix(BG, c, 9);
        gfx_fill(x, y, 1, 1, gfx_mix(BG, px, (unsigned)(cov * 32.0f + 0.5f)));
    }
    /* the needle, from the centre */
    float sn, cs; sincos_((225.0f - 270.0f * u) * 0.017453293f, &sn, &cs);
    for (float s = r > 30 ? ri - 9.0f : 0.0f; s < ro - 1.5f; s += 0.5f) {   /* (LoVE: a big dial, a tick only: its value inside) */
        float fx = (float)cx + cs * s, fy = (float)cy - sn * s;
        gfx_fill((int)(fx - 0.5f), (int)(fy - 0.5f), 2, 2, needle);
    }
}
static void footer3(const ui_view *v)
{
    if (!gfx_visible(0, FOOT_Y, GFX_W, GFX_H - FOOT_Y)) return;
    const gfx_font *vf = &font_m;                    /* (one font for the four values: the small one if one needs it) */
    for (int i = 0; i < 4; i++) if (v->knob[i].label && v->knob[i].label[0] && gfx_text_w(&font_m, v->knob[i].value) > 56) vf = &font_s;
    for (int i = 0; i < 4; i++) {
        const ui_knob *k = &v->knob[i];
        int x = i * 60, top = FOOT_Y;
        if (!k->label || !k->label[0]) continue;
        uint16_t kc = tcol(v);
        if (k->dial && k->bar >= 0) dial3(x + 30, top + 12, 12, 4, k->bar, kc, k->hot ? YEL : TXT);
        else if (k->dial) gfx_rframe(x + 18, top, 24, 24, 12, 2, gfx_mix(BG, kc, 12));
        else gfx_rfill(x + 8, top + 9, 44, 5, 2, kc);
        fit3(&font_s, x + 2, top + 24, 56, font_s.cap, k->label, k->hot ? YEL : DIM, 1);
        fit3(vf, x + 2, top + 40 + font_m.cap - vf->cap, 56, vf->cap, k->value, k->hot ? YEL : TXT, 1);   /* (bottoms on one line) */   /* (3.3.6: 2 px up, the battery's line under) */
    }
}

static void info_line3(const char *info, int x, int y, int w, int h)
{
    gfx_fill(x, y, w, h, BG);
    gfx_fill(x, y + h - 2, w, 2, YEL);
    const gfx_font *f = gfx_text_w(&font_m, info) <= w - 4 ? &font_m : &font_s;   /* (the larger letters when they fit) */
    fit3(f, x + 2, y + (h - 2 - f->cap) / 2, w - 4, f->cap, info, TXT, 0);
}

/* (4.0.2, Sam) SLOOP 3's MIX (GLO held): its title, a track a column (mute above, solo below), its dials */
#define CYAN LV_ROSE
static void layer_title3(const ui_view *v)
{
    if (!gfx_visible(0, 0, GFX_W, 46)) return;
    int e = gfx_text(&font_l, 4, 7, v->title, v->title_col ? v->title_col : TXT), x = e + 8, w = 236 - x;
    if (v->info) { info_line3(v->info, x, 4, w, 34); gfx_fill(0, 39, 240, 1, LINE); return; }
    if (!v->sub[0]) { gfx_fill(0, 39, 240, 1, LINE); return; }
    /* the line beside the title: on one line if it fits, else two, cut at its " · " */
    if (gfx_text_w(&font_s, v->sub) <= w) gfx_text(&font_s, x, 8 + font_l.cap - font_s.cap, v->sub, DIM);
    else {
        char a[40], b[40]; int i = 0, j = 0, cut = -1;
        for (int k = 0; v->sub[k]; k++) if (v->sub[k] == ' ' && (unsigned char)v->sub[k + 1] == 0xC2) { cut = k; break; }
        if (cut < 0) {                                        /* (squeezed if it fits so; else left out) */
            int n = 0; while (v->sub[n]) n++;
            if (gfx_text_w(&font_s, v->sub) - 2 * n <= w) fit3(&font_s, x, 8 + font_l.cap - font_s.cap, w, font_s.cap, v->sub, DIM, 0);
            gfx_fill(0, 39, 240, 1, LINE); return;
        }
        for (; i < cut && i < 39; i++) a[i] = v->sub[i];
        a[i] = 0;
        const char *r = v->sub + cut + 4;                     /* past " · " (the dot is two bytes) */
        while (*r == ' ') r++;
        for (; r[j] && j < 39; j++) b[j] = r[j];
        b[j] = 0;
        fit3(&font_s, x, 6, w, font_s.cap, a, DIM, 0);
        fit3(&font_s, x, 23, w, font_s.cap, b, DIM, 0);
    }
    gfx_fill(0, 39, 240, 1, LINE);
}
static void tiles3(const ui_view *v)
{
    int nc = v->cols == 5 ? 5 : 4, pitch = nc == 5 ? 47 : 59, tw = nc == 5 ? 44 : 56;
    for (int i = 0; i < 16; i++) {
        const ui_tile *t = &v->tile[i];
        int x = 3 + (i % nc) * pitch, y = 48 + (i / nc) * 33, w = tw, h = 30;
        if (!gfx_visible(x - 4, y - 4, w + 8, h + 8) || t->style == T_NONE) continue;
        uint16_t c = t->col ? t->col : TXT, fill = PANEL, tc = DIM;
        switch (t->style) {
        case T_ON: fill = c; tc = BG; break;
        case T_DIM: fill = PANEL2; tc = TXT; break;
        case T_FRAME: fill = PANEL; tc = c; break;
        case T_WHITE: fill = TXT; tc = BG; break;
        case T_RED: fill = TE_RED; tc = TXT; break;
        default: break;
        }
        if (t->style == T_GAUGE) {                            /* (3.3.8) a hold, a save: filled from the left */
            int gw = w * (t->lvl > 100 ? 100 : t->lvl) / 100;
            gfx_rfill(x, y, w, h, 4, PANEL2);
            if (gw > 0) gfx_rfill(x, y, gw < 8 ? 8 : gw, h, 4, c);
            gfx_rframe(x, y, w, h, 4, 2, c);
            tc = t->lvl >= 50 ? BG : TXT;
        } else gfx_rfill(x, y, w, h, 4, fill);
        if (t->flags & TF_BAR) gfx_fill(x + 4, y, w - 8, 3, c);
        if (t->style == T_FRAME) gfx_rframe(x, y, w, h, 4, 2, (t->flags & TF_BLINK) && !v->blink ? dimc(c) : c);
        if (t->flags & TF_PLAY) gfx_rframe(x, y, w, h, 4, 2, TXT);
        if (t->flags & TF_LEVEL) {                            /* the track's level, as GLOBAL's faders lying down */
            uint16_t lc = t->style == T_ON ? BG : c;
            gfx_fill(x + 4, y + h - 6, w - 8, 3, t->style == T_ON ? dimc(c) : PANEL2);
            gfx_fill(x + 4, y + h - 6, (w - 8) * (t->lvl > 100 ? 100 : t->lvl) / 100, 3, lc);
        }
        fit3(&font_m, x + 3, y, w - 6, t->flags & TF_LEVEL ? h - 7 : h, t->text, tc, 1);
        uint16_t mk = t->style == T_ON || t->style == T_WHITE ? BG : YEL;
        if (t->flags & TF_DOT) gfx_fill(x + w - 8, y + 4, 4, 4, mk);
        if (t->flags & TF_FILL) gfx_fill(x + 4, y + 4, 4, 4, t->style == T_ON ? BG : CYAN);
        if (t->flags & TF_NOFILL) { gfx_fill(x + 4, y + 4, 4, 4, t->style == T_ON ? BG : CYAN); gfx_fill(x + 9, y + 4, 4, 4, t->style == T_ON ? BG : CYAN); }
    }
}

static void page_drums3(const ui_view *v)
{
    /* every sound of the kit, its 16 steps: the sound the keys write on in its colour, the others dim */
    if (gfx_visible(0, 0, GFX_W, 46)) {
        gfx_text(&font_l, 4, 7, v->drum_sheet ? v->page_name : "PULSE", v->col[v->trk]);
        if (v->pad_names[0]) gfx_text_r(&font_m, 236, 7 + font_l.cap - font_m.cap, v->pad_names[v->drum_sel & 15], TXT);
        gfx_fill(0, 39, 240, 1, LINE);
    }
    for (int r = 0; r < 16; r++) {
        int y = 46 + r * 8;
        if (!gfx_visible(0, y - 3, GFX_W, 11)) continue;
        int sel = r == v->drum_sel;
        if (sel) gfx_fill(0, y - 1, GFX_W, 9, PANEL);
        for (int i = 0; i < 16; i++) {
            int x = 6 + i * 14 + (i / 4) * 2, on = (v->drum_row[r] >> i) & 1;
            uint16_t f = on ? (sel ? v->col[v->trk] : TXT) : (i == v->drum_at ? LINE : PANEL2);
            if (!on && sel) f = PANEL2;
            if (on && sel) {                                 /* (3.3.8) the sound picked: its level a shade, GHOST darkest */
                static const uint8_t SH[4] = { 12, 18, 25, 32 };
                int lv = (int)(v->drum_lvl >> (2 * i)) & 3;
                f = gfx_mix(PANEL2, v->col[v->trk], SH[lv]);
            }
            gfx_fill(x, y, 12, 7, f);
            if (on && sel) { int rt = (int)(v->drum_rat >> (2 * i)) & 3; for (int j = 0; j < rt; j++) gfx_fill(x + 2 + j * 3, y + 5, 2, 2, BG); }   /* its ratchets: notches */
            if (sel && i == v->drum_cur) gfx_rframe(x - 1, y - 1, 14, 9, 1, 1, TXT);   /* (3.3.8) the step picked */
            if (i == v->drum_at && r == 0) gfx_fill(x, y - 3, 12, 2, TXT);   /* the playhead, above the grid */
        }
    }
}
static void page_notes3(const ui_view *v)
{
    /* the whole screen, as DRUMS: the page's name in the track's colour, the track's number beside, then the roll
     * from under the title to the dials; the black keys' rows a shade darker, each C ruled and named */
    uint16_t c = v->col[v->trk];
    if (gfx_visible(0, 0, GFX_W, 46)) {
        fit3(&font_l, 4, 8, 190, font_l.cap, v->page_name, c, 0);
        gfx_rfill(204, 6, 32, 30, 6, c);
        char n[2] = { (char)('1' + v->trk), 0 };
        gfx_text_c(&font_m, 220, 6 + (30 - font_m.cap) / 2, n, BG);
        gfx_fill(0, 39, 240, 1, LINE);
    }
    const int x0 = 30, w = 206, y0 = 45, h = FOOT_Y - 4 - y0;
    if (!gfx_visible(0, y0 - 2, GFX_W, h + 4)) return;
    int lo = v->nr_lo, hi = v->nr_hi > v->nr_lo ? v->nr_hi : v->nr_lo + 1, rows = hi - lo + 1, rh = h / rows;
    if (rh < 3) rh = 3;
    int top = y0 + (h - rh * rows) / 2;
    /* (3.3.8) the lines by the track's DIV: a beat (16T: every 6 steps, 8T: 3), the bars darker; many steps: a bar */
    int cols = v->nr_cols ? v->nr_cols : 16, bar = v->nr_bar ? v->nr_bar : 16, rule = bar % 4 ? bar / 2 : bar / 4;
    if (rule < 1) rule = 1;
    if (cols > 32 || cols / rule > 16) rule = bar;
    for (int n = lo; n <= hi; n++) {
        int y = top + (hi - n) * rh, k = n % 12;
        int black = k == 1 || k == 3 || k == 6 || k == 8 || k == 10;
        gfx_fill(x0, y, w, rh, black ? BG : PANEL);
        if (k == 0) gfx_fill(x0, y + rh - 1, w, 1, LINE);
    }
    if (v->nr_cur < cols) { int cx = x0 + v->nr_cur * w / cols, cw = x0 + (v->nr_cur + 1) * w / cols - cx;
        gfx_fill(cx, top, cw < 2 ? 2 : cw, rh * rows, gfx_mix(PANEL2, TXT, 5)); }
    for (int b = 0; b <= cols; b += rule) gfx_fill(x0 + b * w / cols, top, 1, rh * rows, b % bar ? LINE : DIM);
    /* the names: each C, else the lowest; the edited note's row in white */
    static const char NM[12][3] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    int named = 0, sel_p = -1;
    for (int i = 0; i < v->nr_n && i < UI_NOTES_MAX; i++) if (v->nr[i].flags & NR_SEL) sel_p = v->nr[i].pitch;
    int ys[16], ny = 0;                                   /* (the edited note's name first; no name over another: 3.1.2) */
    for (int pass = 0; pass < 2; pass++) for (int n = lo; n <= hi; n++) {
        if (pass == 0 ? n != sel_p : (n == sel_p || (n % 12 && !(n == lo && !named && hi - lo < 12)))) continue;
        if (n % 12 == 0) named = 1;
        char b[8], *p = b; { const char *q = NM[n % 12]; while (*q) *p++ = *q++; }   /* (the octave below C0: -1, 3.1.4) */
        if (n < 12) { *p++ = '-'; *p++ = '1'; } else p = put_u(p, (uint32_t)(n / 12 - 1));
        *p = 0;
        int y = top + (hi - n) * rh + rh / 2 - font_s.cap / 2;
        if (y < y0) y = y0;
        if (y > top + rows * rh - font_s.cap) y = top + rows * rh - font_s.cap;
        int clash = 0; for (int i = 0; i < ny; i++) if (y - ys[i] < font_s.cap + 2 && ys[i] - y < font_s.cap + 2) clash = 1;
        if (clash || ny >= 16) continue;
        ys[ny++] = y;
        fit3(&font_s, 0, y, 28, font_s.cap, b, n == sel_p ? TXT : DIM, 2);
    }
    for (int i = 0; i < v->nr_n && i < UI_NOTES_MAX; i++) {
        const ui_note *n = &v->nr[i];
        if (n->pitch < lo || n->pitch > hi) continue;
        int x = x0 + n->x * w / 64, nw = n->len * w / 64, y = top + (hi - n->pitch) * rh;
        if (nw < 4) nw = 4;
        if (x + nw > x0 + w) nw = x0 + w - x;
        int bh = rh > 3 ? rh - 1 : rh, by = y;
        if (n->flags & NR_GHOST) gfx_rframe(x, by, nw, bh, 2, 1, c);
        else gfx_rfill(x, by, nw, bh, 2, (n->flags & NR_SOFT) ? gfx_mix(BG, c, 18) : c);
        if (n->flags & NR_ACC) gfx_fill(x + 1, by, nw - 2, bh > 5 ? 3 : 1, TXT);
        if (n->flags & NR_SLIDE) gfx_fill(x + nw, by + bh / 2, 8, 2, TXT);
        if (n->flags & NR_SEL) gfx_rframe(x - 2, by - 2, nw + 4, bh + 4, 3, 2, TXT);
    }
    if (v->nr_play < 64) gfx_fill(x0 + v->nr_play * w / 64, top, 2, rh * rows, GREEN);
}

/* ---------------------------------------------------------------- the big SAVED (3.3.8, Sam: a save you can see) */
static void saved_banner(const ui_view *v)
{
    if (!v->saved || !gfx_visible(4, 2, 232, 50)) return;
    uint16_t c = v->saved == 1 ? GREEN : TE_RED;
    gfx_rfill(4, 2, 232, 50, 6, c);
    if (v->saved == 1) {
        for (int d = -40; d <= 40; d += 8) {
            gfx_line(30 * 16, 27 * 16 + d, 40 * 16, 37 * 16 + d, BG);
            gfx_line(40 * 16, 37 * 16 + d, 58 * 16, 15 * 16 + d, BG);
        }
        tl(136 - wl("SAVED") / 2, 11, "SAVED", BG);
    } else tl(120 - wl("SAVE FAILED") / 2, 11, "SAVE FAILED", WHITE);
}

void ui_draw(const ui_view *v)
{
    gfx_spacing(0); gfx_condense(100);
    if (v->page == UI_SPLASH) { vis_splash_draw(); return; }
    ui_tint(tcol(v));
    gfx_fill(0, 0, GFX_W, GFX_H, BG);
    switch (v->page) {
    case UI_TRACKS: page_tracks(v); break;
    case UI_LAYER: if (v->cols == 5) { layer_title3(v); tiles3(v); footer3(v); } else if (v->cols == 1) { layer_title(v); list_rows(v); dials(v, 184, 0, 0); } else { layer_title(v); tiles(v); dials(v, 184, 0, 0); } break;
    case UI_PUNCH: {                                     /* (5.69) FX > PUNCH, GLO > MUTE: the tabs right of the knobs */
        layer_title(v); punch_tiles(v); dials(v, 184, 0, 0);
        int k = 4; while (k > 0 && !(v->knob[k - 1].label && v->knob[k - 1].label[0])) k--;
        if (k < 3 && v->ntab > 1) draw_tabs(v, 4 + 60 * k, 218);
        break; }
    case UI_DRUMS: page_drums3(v); footer3(v); if ((v->toast || v->info) && gfx_visible(0, 0, GFX_W, 40)) info_line3(v->toast ? v->toast : v->info, 4, 2, 232, 40); break;
    case UI_NOTES: page_notes3(v); footer3(v); if ((v->toast || v->info) && gfx_visible(0, 0, GFX_W, 40)) info_line3(v->toast ? v->toast : v->info, 4, 2, 232, 40); break;
    case UI_REC: page_rec(v); break;
    case UI_SONG: page_song(v); break;
    case UI_LAUNCH: page_launch(v); break;
    case UI_MENU: page_menu(v); break;
    default: page_frame(v); break;
    }
    saved_banner(v);
}
