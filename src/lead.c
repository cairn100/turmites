// lead.c: run to onset, then follow the highway 3 periods; print per-period x,y min/max relative to the position at onset.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 16384
int main(int c,char**v){const char*r=v[1];long on=atol(v[2]),P=atol(v[3]);int n=strlen(r),t[16];for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 static int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};unsigned char*g=calloc((size_t)N*N,1);int x=N/2,y=N/2,d=0,x0=0,y0=0;
 long fy=0;int mnx=1e9,mxx=-1e9,mny=1e9,mxy=-1e9;
 for(long s=1;s<=on+3*P;s++){unsigned char*q=&g[(long)y*N+x];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dx[d];y+=dy[d];
  if(s==on){x0=x;y0=y;} if(s>on){int a=x-x0,b=y-y0; if(s-on<=P&&b==8&&!fy){fy=s-on;printf("first y=8 at step %ld of period 1\n",fy);} if(a<mnx)mnx=a;if(a>mxx)mxx=a;if(b<mny)mny=b;if(b>mxy)mxy=b;}
  if(s>on&&(s-on)%P==0){printf("period %ld: pos (%d,%d) x[%d,%d] y[%d,%d]\n",(s-on)/P,x-x0,y-y0,mnx,mxx,mny,mxy);mnx=1e9;mxx=-1e9;mny=1e9;mxy=-1e9;}}
}
