// perturb.c: mid-highway perturbation test. Run RRRLLRRL to ONSET+K*P (on a 16384 grid, centre start), snapshot, then for each
// case set ONE or more cells AHEAD of the ant to a new colour, run POST more steps, report: first step the move differs from the
// unperturbed run (divergence), and whether the last 20000 moves are periodic (period<=3000, nonzero displacement).
// Usage: perturb ONSET P K POST  then cases on stdin: "label dx dy colour [dx dy colour ...]" (offsets from ant position at snapshot)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 8192
static int dxs[4]={0,1,0,-1},dys[4]={-1,0,1,0};
int main(int c,char**v){const char*r="RRRLLRRL";long on=atol(v[1]),P=atol(v[2]),K=atol(v[3]),POST=atol(v[4]);int n=8,t[8];
 for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
 size_t G=(size_t)N*N;unsigned char*g=calloc(G,1),*g0;int x=N/2,y=N/2,d=0;
 for(long s=1;s<=on+K*P+atol(getenv("PH"));s++){unsigned char*q=&g[(long)y*N+x];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dxs[d];y+=dys[d];}
 g0=malloc(G);memcpy(g0,g,G);int x0=x,y0=y,d0=d;fprintf(stderr,"ant x-y=%d\n",x0-y0);
 unsigned char*base=malloc(POST+1),*mv=malloc(POST+1);
 char line[1024];int first=1;
 // case 0 = baseline
 for(;;){
  char lab[64]="base";int np=0,ox[16],oy[16],oc[16];
  if(!first){ if(!fgets(line,sizeof line,stdin))break; char*p=strtok(line," \n");if(!p)break;strcpy(lab,p);
    while((p=strtok(0," \n"))){ox[np]=atoi(p);oy[np]=atoi(strtok(0," \n"));oc[np]=atoi(strtok(0," \n"));np++;} }
  memcpy(g,g0,G);x=x0;y=y0;d=d0;
  for(int i=0;i<np;i++)g[(long)(y0+oy[i])*N+(x0+ox[i])]=oc[i];
  long div=-1;int ex=0;
  for(long s=1;s<=POST;s++){unsigned char*q=&g[(long)y*N+x];d=(d+t[*q])&3;*q=(*q+1)%n;x+=dxs[d];y+=dys[d];mv[s]=d;
    if(first)base[s]=d; else if(div<0&&mv[s]!=base[s])div=s;
    if(x<2||y<2||x>N-3||y>N-3){ex=1;POST=s<POST?s:POST;break;}}
  long S=POST,Wn=20000,per=0;int ddx=0,ddy=0;
  for(long p=1;p<=3000&&!per;p++){long i;for(i=0;i<Wn;i++)if(mv[S-i]!=mv[S-i-p])break;
    if(i==Wn){int a=0,b=0;for(long j=0;j<p;j++){a+=dxs[mv[S-j]];b+=dys[mv[S-j]];}if(a||b){per=p;ddx=a;ddy=b;}}}
  long rec=0;if(per){for(long j=S;j>per;j--)if(mv[j]!=mv[j-per]){rec=j+1;break;}}
  printf("%s diverge %ld period %ld disp (%d,%d) steps %ld rec_from %ld%s\n",lab,div,per,ddx,ddy,S,rec,ex?" WALL":"");fflush(stdout);
  first=0;}
 return 0;}
