#!/usr/bin/env python3
"""ACID's DRIVE against the four pedals it is fitted on: SD-1, DS-1, DS-2 (mode II), MT-2.
   python3 tools/pedals/pedals.py    (numpy, scipy; ~15 s)
The circuits: published values (electrosmash.com DS-1; electricdruid.net MT-2, OD-1/SD-1; generalguitargadgets.com SD-1 list), the
diodes solved at 16 times the rate, the networks applied exactly. DS-2: the DS-1's stages and its measured curve
(guitarpedalsvisualized.wordpress.com), its schematic not had. The MT-2's two post peaks: their height is a guess (15 dB).
Prints a pedal, a DRIVE: the gap a third of octave from 200 Hz up (the FM-1 less the pedal, levels matched), then a sine's
harmonics, the pedal | the FM-1 (dB)."""
import sys, os, re, subprocess, tempfile
import numpy as np, ctypes as C
from multiprocessing import Pool
from scipy.signal import resample_poly
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); HERE=ROOT+'/tools/pedals'; B=ROOT+'/build/pedals'
os.makedirs(B,exist_ok=True)
def build():
    s=open(ROOT+'/engine/bass303.c').read().replace('static const drv_pedal DRV','static drv_pedal DRV'); open(B+'/bass.c','w').write(s)
    cc=['gcc','-O2','-shared','-fPIC']; subprocess.run(cc+[HERE+'/circuits.c','-o',B+'/circuits.so','-lm'],check=True)
    subprocess.run(cc+['-DHOST','-I'+ROOT+'/engine','-I'+ROOT+'/core','-I'+B,'-DNPAR=15','-DBSRC="bass.c"',HERE+'/drive.c','-o',B+'/drive.so','-lm'],check=True)
if __name__=='__main__': build()
L=C.CDLL(B+'/circuits.so'); d=C.c_double; P=lambda a:a.ctypes.data_as(C.POINTER(d))
FS=44100; OS=16; HI=FS*OS; S=0.25          # volts per unit of the 303
def lin(x,H):
    n=len(x); m=1<<int(np.ceil(np.log2(n+HI//8))); X=np.fft.rfft(x,m); s=2j*np.pi*np.fft.rfftfreq(m,1/HI); s[0]=1e-3j; return np.fft.irfft(X*H(s),m)[:n]
hp=lambda f:(lambda s:s/(s+2*np.pi*f)); lp=lambda f:(lambda s:1/(1+s/(2*np.pi*f)))
def pk(f,db,Q):
    w=2*np.pi*f;A=10**(db/40); return lambda s:(s*s+s*w*A/Q+w*w)/(s*s+s*w/(A*Q)+w*w)
def nl(f,x,*a):
    x=np.ascontiguousarray(x); y=np.empty_like(x); f(P(x),P(y),len(x),*a); return y
par=lambda a,b:a*b/(a+b)
def sd1(x,p):
    x=lin(x,lambda s:hp(7)(s)); y=nl(L.sd1,x,d(HI),d(p))
    def T(s):
        Zt=470+1/(s*27e-9); Ra=Rb=1e4; k=(1/Ra+1/Rb); r=(k*Zt)/(1+k*Zt)  # w=v*r
        v=(1/1e4)/(1/1e4+s*18e-9+(1-r)/Ra); return v*(1+1e4*(1-r)/Rb)
    return lin(y,T)
def booster(x): return nl(L.boost,x)
def tone1(s,m=.5):
    g=1/6800; A0=np.zeros(s.shape+(3,3),complex); b=np.zeros(s.shape+(3,),complex); a1=1/(2e4*m); a2=1/(2e4*(1-m)); sl=s*.1e-6; sh=s*22e-9
    A0[...,0,0]=g+sl+a1;A0[...,0,2]=-a1;A0[...,1,1]=sh+g+a2;A0[...,1,2]=-a2;A0[...,2,0]=-a1;A0[...,2,1]=-a2;A0[...,2,2]=a1+a2+1e-5
    b[...,0]=g;b[...,1]=sh; return np.linalg.solve(A0,b[...,None])[...,2,0]
def ds1(x,p,tone=True):
    y=booster(lin(x,hp(33))); G=lambda s:hp(23)(s)*(1+par(1e5*p+1,1/(s*1e-10))/(4700+1e5*(1-p)+1/(s*.47e-6)))
    y=nl(L.hardclip,lin(y,G),d(HI),d(3.7),d(2200.),d(1e-8)); return lin(y,tone1) if tone else y
def ds2(x,p):                                 # measured: 6 dB/oct under 200 Hz, +10 dB at 900 Hz, -10 dB at 2.5 kHz, less treble
    y=booster(lin(x,hp(100))); G=lambda s:hp(100)(s)*(1+par(1e5*p+1,1/(s*1e-10))/(4700+1e5*(1-p)+1/(s*.47e-6)))
    y=nl(L.hardclip,lin(y,G),d(HI),d(3.7),d(2200.),d(1e-8)); return lin(y,lambda s:pk(900,10,1.6)(s)*pk(2500,-10,2)(s)*lp(5000)(s))
def mt2(x,p):
    def pre(s):
        w=2*np.pi*1000;R=3500.;Lr=R*2.8/w;Cr=1/(w*w*Lr); return hp(106)(s)*(1+par(220e3,1/(s*1e-10))/(R+s*Lr+1/(s*Cr)))*.5*lp(340)(s)
    G=lambda s:hp(48)(s)*(1+par(250e3*p+1e3,1/(s*47e-12))/1e3)
    y=np.clip(lin(x,pre),-4,4); y=nl(L.hardclip,lin(y,G),d(HI),d(4.),d(2200.),d(1e-9))
    return lin(y,lambda s:pk(4898,15,2.2)(s)*pk(105,15,1.5)(s)*(1+s/(2*np.pi*6300))/(1+s/(2*np.pi*2000)))
PED=[sd1,ds1,ds2,mt2]
def run(t,x,p):
    X=resample_poly(np.asarray(x,float)*S,OS,1); return resample_poly(PED[t](X,p),1,OS)[:len(x)]
FS=44100; FC=200*2**(np.arange(0,19)/3); FC=FC[FC<13000]
fp=C.POINTER(C.c_float)
class FM:
    def __init__(s,so): s.L=C.CDLL(so)
    def __call__(s,x,t,n,par=None):
        x=np.asarray(x,'<f4').copy(); x=x[:len(x)//32*32]; y=np.empty_like(x); q=None if par is None else np.asarray(par,'<f4').ctypes.data_as(fp)
        s.L.fm(x.ctypes.data_as(fp),y.ctypes.data_as(fp),len(x),C.c_float(n),t,q); return y.astype(float)
def bands(x):
    X=np.abs(np.fft.rfft(x))**2; f=np.fft.rfftfreq(len(x),1/FS); return np.array([10*np.log10(X[(f>=c/2**(1/6))&(f<c*2**(1/6))].sum()/len(x)**2*2+1e-13) for c in FC])
def line():                                  # two bars of a sawtooth line, a resonant filter falling, accents
    N=[33,33,45,33,0,36,33,48,33,0,43,33,45,45,40,31]*2; n=5012; o=[]; K=np.arange(1,120)[:,None]
    for i,m in enumerate(N):
        f0=440*2**((m-69)/12); t=np.arange(n)/FS; fc=(700+2600*(i%5==0))*np.exp(-t/.09)+350; g=np.where(t<.057,1,np.exp(-(t-.057)/.004))*(.35 if i%5==0 else .16)*(m>0)
        k=f0*K; o.append(g*(np.sin(2*np.pi*k*t)/K*(k<18000)/np.sqrt((1-(k/fc)**2)**2+(k/fc*.12)**2)).sum(0))
    y=np.concatenate(o); return y*.6/abs(y).max()
def sine(f,a,T=.5): return a*np.sin(2*np.pi*f*np.arange(int(FS*T))/FS)
def harm(y,f,K=12):
    n=FS//4; y=y[-n:]*np.hanning(n); X=np.abs(np.fft.rfft(y)); return np.array([X[int(round(k*f*n/FS))-2:int(round(k*f*n/FS))+3].max() if k*f<16000 else 0 for k in range(1,K+1)])/n*4
f=FM(B+'/drive.so'); N=['OD','DS','TURBO','METAL']; x=line()
def go(t):
    o=[]
    for p in(.35,.7,1):
        r=run(t,x,p); y=f(x,t,p); D=bands(y)-bands(r); D-=D.mean(); o.append('%s %.2f rms %.1f '%(N[t],p,D.std())+' '.join('%+3.0f'%v for v in D))
    for s in(220,880):
        for a in(.05,.4):
            h=harm(run(t,sine(s,a),.7),s);g=harm(f(sine(s,a),t,.7),s); o.append('  %d %.2f ref '%(s,a)+' '.join('%3.0f'%v for v in 20*np.log10(h/h[0]+1e-3))+' | fm '+' '.join('%3.0f'%v for v in 20*np.log10(g/g[0]+1e-3)))
    return '\n'.join(o)
if __name__=='__main__':
    print('bands',[int(c) for c in FC],'peak',abs(x).max())
    with Pool(4) as P: print('\n'.join(P.map(go,range(4))))
