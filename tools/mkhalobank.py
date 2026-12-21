#!/usr/bin/env python3
"""HALO's factory bank (web/src/halobank.js, the editor's FM6 tab puts it in one of your banks; since 2026-12-21 also in the
firmware: data/pads-dx7/LoVE-PADS-5-HALO.syx, the same 4096 bytes, app/love_pads.c by tools/mkpads.py, HALO's FACTORY): 32 DX7 voices from the SynprezFM compilation shipped with Dexed (GPL-3.0),
none of them among app/love_pads.c's 128. Each as loud as FM6's SOFT PAD (its carriers' output levels moved, LEVEL_DB).
    python3 tools/mkhalobank.py <Dexed's builtin_pgm.zip, unzipped> web/src/halobank.js"""
import sys
D=sys.argv[1].rstrip('/')+'/'
PICK=[('20','BASS    1'),('07','TIGHT BASS'),('21','MS-20 BASS'),('26','OSCAR BASS'),('06','*DISCOBASS'),('23','ChopperBas'),
('04','BRASS'),('07','SOLO BRASS'),('32','BRASS  12'),('07','FRENCHHRN1'),
('11','SYN-LEAD 1'),('08','MrLeadBody'),('30','MOOG 8A'),
('13','PROPHET600'),('06','JUPITER'),('29','SYN.BRA. 3'),
('16','BELL 4'),('24','BELLS'),('01','glassbell'),('24','Xylophone3'),('09','Glockensp'),('03','STEEL DRUM'),
('17','*ac.Guit.1'),('14','HARP 1'),('11','Kalimba.3'),('10','KotoSawTo'),
('08','Flute   22'),('08','CLARINET'),('03','Sax med6bc'),('09','Pan Pipe 8'),
('21','Harmonica7'),('23','ACCORDEON')]
# each voice's loudness as found (dB from FM6's SOFT PAD, tests/pad_levels.c's way): its carriers' output levels
# moved by that much (0.75 dB a step), so that all play as loud on the FM-1 (a bank voice has no trim of its own)
LEVEL_DB=[-2.4, 8.1, 0.1, -0.3, 0.6, -1.2, 13.4, 2.1, -2.0, 0.7, -2.8, 3.3, 6.3, 3.3, 9.0, 2.7, 4.4, 8.7, 5.2, -0.5, 8.6, 2.3, 4.0, 3.5, 0.5, 2.5, 3.4, 5.6, 4.1, 4.5, 1.4, 8.1]
LEVEL_DB2={}   # (a second measure: what the first move left)
CAR=[5, 5, 9, 9, 21, 21, 5, 5, 5, 9, 9, 5, 5, 5, 5, 1, 1, 1, 25, 11, 27, 29, 27, 31, 31, 11, 11, 37, 23, 39, 31, 0]   # each algorithm's carriers (engine/fm6.c ALGS), bit n-1 = OPn
out=[];src=[]
for b,n in PICK:
    d=open(D+'SynprezFM_%s.syx'%b,'rb').read()
    for k in range(32):
        v=d[6+128*k:6+128*k+128]
        if bytes(c&127 for c in v[118:128]).decode().strip()==n.strip():
            v=bytearray(v); st=round((LEVEL_DB[len(out)]+LEVEL_DB2.get(len(out),0))/0.75); m=CAR[v[110]&31]
            for op in range(1,7):
                if m>>(op-1)&1: o=(6-op)*17+14; v[o]=max(0,min(99,v[o]-st))
            out.append(bytes(v)); src.append('SynprezFM_%s %d'%(b,k+1)); break
    else: sys.exit('missing '+b+' '+n)
assert len(out)==32
import base64
with open(sys.argv[2],'w') as f:
    f.write("/* (LoVE, Loup 2026-12-19) HALO's factory bank: 32 DX7 voices none of the 128 DX7 pads/keys has, from the SynprezFM\n"
            " * compilation shipped with Dexed (GPL-3.0), as the LIBRES and KEYS banks; made by tools/mkhalobank.py (sources: docs/PADS-DX7.md).\n"
            " * Each as loud as FM6's SOFT PAD (its carriers' levels set by the tool). The FM6 tab puts them in a bank. */\n")
    f.write("const HALO_BANK = { name: 'HALO', vmem: '" + base64.b64encode(b''.join(out)).decode() + "',\n  src: " + repr(src).replace("'", '"') + " };\n")
