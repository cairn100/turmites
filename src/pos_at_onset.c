// pos_at_onset RULE ONSETSTEP : ant position (relative to start), visited bbox, and distance to nearest grid edge at that step. Grid 8192.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 8192
static int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};
int main(int c,char**v){const char*r=v[1];long S=atol(v[2]);int n=strlen(r),t[16];for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 unsigned char*g=calloc((size_t)N*N,1);int x=N/2,y=N/2,d=0,x0=x,x1=x,y0=y,y1=y;
 for(long s=1;s<=S;s++){unsigned char*q=&g[(long)y*N+x];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dx[d];y+=dy[d];
  if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
 int m=x;if(N-1-x<m)m=N-1-x;if(y<m)m=y;if(N-1-y<m)m=N-1-y;
 printf("%s step %ld pos (%d,%d) bbox x[%d,%d] y[%d,%d] dist_to_edge %d\n",r,S,x-N/2,y-N/2,x0-N/2,x1-N/2,y0-N/2,y1-N/2,m);return 0;}
