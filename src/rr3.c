#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 8192
int main(int argc,char**argv){
 long S=atol(argv[2]);const char*r=argv[1];int n=strlen(r);int t[16];
 for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 unsigned char*g=calloc((long)N*N,1),*v=calloc((long)N*N,1);int x=N/2,y=N/2,d=0;
 int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};long cells=0,nx=1000000;int mx=0;
 for(long s=1;s<=S;s++){
  unsigned char*c=&g[(long)y*N+x];if(!v[(long)y*N+x]){v[(long)y*N+x]=1;cells++;}d=(d+t[*c])&3;*c=(*c+1)%n;x+=dx[d];y+=dy[d];
  if(x<2||y<2||x>N-3||y>N-3){printf("EDGE %ld cells %ld mx %d\n",s,cells,mx);return 0;}
  int a=abs(x-N/2),b=abs(y-N/2);if(a>mx)mx=a;if(b>mx)mx=b;
  if(s==nx){printf("%ld mx %d cells %ld cells/r2 %.2f steps/cell %.2f\n",s,mx,cells,(double)cells/((double)mx*mx),(double)s/cells);nx+=(nx<176000000?176000000-nx:200000);}
 }}
