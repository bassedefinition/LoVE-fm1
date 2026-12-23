/* DRIVE alone, block by block, on a given signal: the real code of engine/bass303.c, its table open to the fit */
#include BSRC
#include <string.h>
void fm(const float*in,float*out,int n,float drv,int type,const float*par){ static bass303_t b; memset(&b,0,sizeof b);
 if(par) { drv_pedal*d=&DRV[type]; memcpy(d,par,sizeof(float)*NPAR); }
 b.d_type=type; b.drv_amt=drv; drv_set(&b); for(int i=0;i<n;i++)out[i]=in[i]; for(int i=0;i+32<=n;i+=32) drive_block(&b,out+i,32); }
int npar(void){return sizeof(drv_pedal);}
