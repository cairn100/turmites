// hwpath.c: run to onset; print position at onset then the (x,y) offsets for the next P steps. Usage: hwpath RULE ONSET P
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 16384
int main(int c,char**v){const char*r=v[1];long on=atol(v[2]),P=atol(v[3]);int n=strlen(r),t[16];for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 static int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};unsigned char*g=calloc((size_t)N*N,1);int x=N/2,y=N/2,d=0,x0=0,y0=0;
 for(long s=1;s<=on+P;s++){unsigned char*q=&g[(long)y*N+x];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dx[d];y+=dy[d];
  if(s==on){x0=x;y0=y;printf("%d %d\n",x0-N/2,y0-N/2);}
  if(s>on)printf("%d %d\n",x-x0,y-y0);}}
