// ant_inf RULE STEPS [REPORT_EVERY]: Langton-type turmite on an UNBOUNDED grid (256x256 tiles allocated on demand, hashed).
// Prints bbox and tile count at each report; at each report also tests whether the last W moves are periodic (highway check).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define TB 8
#define TS (1<<TB)
#define HB 22
typedef struct T{int64_t k;unsigned char c[TS*TS];struct T*nx;}T;
static T*H[1<<HB];static long ntile=0;
static T*tile(int tx,int ty){int64_t k=((int64_t)tx<<32)^(uint32_t)ty;uint64_t h=(uint64_t)k*0x9E3779B97F4A7C15ULL>>(64-HB);
 for(T*t=H[h];t;t=t->nx)if(t->k==k)return t;T*t=calloc(1,sizeof(T));if(!t){fprintf(stderr,"oom at %ld tiles\n",ntile);exit(2);}t->k=k;t->nx=H[h];H[h]=t;ntile++;return t;}
static int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};
#define W (1<<16)
static unsigned char mv[W];
static long period(long s){ // smallest p<=W/4 with mv periodic over last W moves (needs s>=W)
 if(s<W)return 0;for(long p=1;p<=W/4;p++){long i;for(i=0;i<W-p-1;i++)if(mv[(s-1-i)&(W-1)]!=mv[(s-1-i-p)&(W-1)])break;if(i==W-p-1)return p;}return 0;}
int main(int c,char**v){const char*r=v[1];long S=atol(v[2]),R=c>3?atol(v[3]):100000000,P=c>4?atol(v[4]):0,start=0;unsigned char*ring=P?calloc(P,1):0;int ex0=0,ex1=0,ey0=0,ey1=0;int n=strlen(r),t[16];for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 int x=0,y=0,d=0,x0=0,x1=0,y0=0,y1=0,tx=0,ty=0;T*cur=tile(0,0);
 for(long s=1;s<=S;s++){
  unsigned char*q=&cur->c[((y&(TS-1))<<TB)|(x&(TS-1))];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dx[d];y+=dy[d];mv[s&(W-1)]=d;if(x<ex0)ex0=x;if(x>ex1)ex1=x;if(y<ey0)ey0=y;if(y>ey1)ey1=y;if(P){long k=s%P;if(s>P&&ring[k]!=d)start=s;ring[k]=d;}
  if((x>>TB)!=tx||(y>>TB)!=ty){tx=x>>TB;ty=y>>TB;cur=tile(tx,ty);
   if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
  if(P&&s==S){printf("%s ONSET %ld (period %ld) exact bbox x[%d,%d] y[%d,%d] = %dx%d\n",r,start+1-P,P,ex0,ex1,ey0,ey1,ex1-ex0+1,ey1-ey0+1);return 0;}
  if(s%R==0){long p=period(s);printf("%s %ld bbox %dx%d tiles %ld pos (%d,%d) period %ld\n",r,s,x1-x0+1,y1-y0+1,ntile,x,y,p);fflush(stdout);
   if(p){printf("HIGHWAY by step %ld (period %ld)\n",s,p);return 0;}}}
 return 0;}
