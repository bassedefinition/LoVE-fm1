/* The four pedals DRIVE is fitted on: their nonlinear stages, volts in, volts out (tools/pedals/pedals.py drives them) */
#include <math.h>
#define VT 0.02585
/* nonlinear stages at the high rate, volts in, volts out; the linear networks are applied outside, exactly, in the frequency domain */
/* SD-1: non-inverting op-amp, Rg 4.7k + 47n, Rf (33k + 1M p) // Cf // diodes (1 one way, 2 the other), 1S2473 ~ 1N914 */
void sd1(const double*x,double*y,int n,double fs,double p){
 double h=1/fs,Rg=4700,Cg=47e-9,Rf=33e3+1e6*p,Cf=100e-12,Is=4e-9,N=1.9*VT,vc=0,vf=0;
 for(int i=0;i<n;i++){ double ig=(x[i]-vc)/(Rg+h/Cg); vc+=ig*h/Cg; double v=vf;
  for(int k=0;k<12;k++){ double a=exp(fmin(v/N,60)),b=exp(fmin(-v/(2*N),60)); double f=Cf*(v-vf)/h+v/Rf+Is*(a-1)-Is*(b-1)-ig, d=Cf/h+1/Rf+Is*a/N+Is*b/(2*N),s=f/d; if(s>.05)s=.05; if(s<-.05)s=-.05; v-=s; if(fabs(s)<1e-9)break; }
  vf=v; double o=x[i]+vf; y[i]=o>3.6?3.6:o<-3.6?-3.6:o; } }
/* DS-1's transistor booster: Rc 10k (// the 100k that follows), Re 22, collector rest 5.8 V of 9 */
void boost(const double*x,double*y,int n){ const double I0=.32e-3,Rl=1e4*1e5/1.1e5; double i=I0;
 for(int k=0;k<n;k++){ for(int j=0;j<30;j++){ double e=I0*exp(fmin((x[k]-(i-I0)*22)/VT,8)),f=i-e,d=1+e*22/VT; double s=f/d; i-=s; if(i<0)i=1e-12; if(fabs(s)<1e-10)break; }
  double v=-(i-I0)*Rl; double lo=-5.6; y[k]= v<lo+.5? lo+.5*exp((v-lo-.5)/.5): v; } }
/* op-amp rails, then Rs into C // two diodes to ground */
void hardclip(const double*x,double*y,int n,double fs,double rail,double Rs,double C){ double h=1/fs,Is=4e-9,N=1.9*VT,vo=0;
 for(int i=0;i<n;i++){ double u=x[i]; u=u>rail?rail:u<-rail?-rail:u; double v=vo;
  for(int k=0;k<20;k++){ double a=exp(fmin(fabs(v)/N,60)),b=1/a; double f=C*(v-vo)/h+(v-u)/Rs+(v>=0?1:-1)*Is*(a-b),d=C/h+1/Rs+Is*(a+b)/N,s=f/d; if(s>.05)s=.05;if(s<-.05)s=-.05; v-=s; if(fabs(s)<1e-9)break; }
  vo=v; y[i]=v; } }
