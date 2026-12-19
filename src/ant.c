#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 8192
int main(int argc,char**argv){
 long S=atol(argv[2]);const char*r=argv[1];int n=strlen(r);int t[16];
 for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 unsigned char*g=calloc(N*N,1);int x=N/2,y=N/2,d=0;
 int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};long mk[4]={S/8,S/4,S/2,S};int mi=0;
 int mx=0;
 for(long s=1;s<=S;s++){
  unsigned char*c=&g[(long)y*N+x];d=(d+t[*c])&3;*c=(*c+1)%n;x+=dx[d];y+=dy[d];
  if(x<2||y<2||x>N-3||y>N-3){printf("%s EDGE %ld\n",r,s);return 0;}
  if(s==mk[mi]){int a=abs(x-N/2),b=abs(y-N/2);printf("%s %ld %d\n",r,s,a>b?a:b);mi++;}
 }}
