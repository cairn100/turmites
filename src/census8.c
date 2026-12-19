#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 4096
int main(int argc,char**argv){
 const char*r=argv[1];long S=atol(argv[2]);int n=strlen(r),t[16];
 for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 unsigned char*g=calloc((long)N*N,1);int x=N/2,y=N/2,d=0,mx=0;
 int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};long cp[5]={10000000,50000000,100000000,250000000,500000000};int k=0;int rr[5]={0};
 for(long s=1;s<=S;s++){
  unsigned char*c=&g[(long)y*N+x];d=(d+t[*c])&3;*c=(*c+1)%n;x+=dx[d];y+=dy[d];
  if(x<2||y<2||x>N-3||y>N-3){printf("%s EDGE %ld r %d %d %d %d %d\n",r,s,rr[0],rr[1],rr[2],rr[3],rr[4]);return 0;}
  int a=abs(x-N/2),b=abs(y-N/2);if(a>mx)mx=a;if(b>mx)mx=b;
  if(k<5&&s==cp[k]){rr[k++]=mx;}
 }
 printf("%s DONE r %d %d %d %d %d\n",r,rr[0],rr[1],rr[2],rr[3],rr[4]);}
