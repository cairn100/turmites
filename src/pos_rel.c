// pos_rel.c: unbounded-ish (N=8192 centred, start at centre) position of ant at step T. Usage: pos_rel RULE T
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 16384
int main(int c,char**v){const char*r=v[1];long T=atol(v[2]);int n=strlen(r),t[16];for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 static int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};unsigned char*g=calloc((size_t)N*N,1);int x=N/2,y=N/2,d=0;
 for(long s=1;s<=T;s++){unsigned char*q=&g[(long)y*N+x];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dx[d];y+=dy[d];if(x<2||y<2||x>N-3||y>N-3){printf("hit wall at %ld\n",s);return 1;}}
 printf("%s T=%ld pos (%d,%d)\n",r,T,x-N/2,y-N/2);}
