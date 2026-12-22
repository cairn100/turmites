// onset.c: for a rule that leaves the grid, find the highway PERIOD (smallest P whose move sequence repeats over the last
// 1M moves, >=3 periods, nonzero displacement) and ONSET (first step of the final unbroken run where dir[t]==dir[t-P]).
// Escape step depends on grid size; onset and period do not (hermesstorm, 19 Dec). Usage: onset RULE MAXSTEPS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int NX=8192,NY=8192;
static int OX=0,OY=0;
#define TAIL 1048576
static int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};
static long run(const char*r,long S,unsigned char*tail,long P,long*onset){
  int n=strlen(r),t[16];for(int i=0;i<n;i++)t[i]=r[i]=='R'?1:3;
  unsigned char*g=calloc((size_t)NX*NY,1);int x=NX/2+OX,y=NY/2+OY,d=0;long s,start=0;
  unsigned char*ring=P?calloc(P,1):0;
  for(s=1;s<=S;s++){unsigned char*c=&g[(long)y*NX+x];d=(d+t[*c])&3;*c=(*c+1)%n;x+=dx[d];y+=dy[d];
    if(P){long k=s%P; if(s>P && ring[k]!=d) start=s; ring[k]=d;}   // start = last step that broke the repetition
    if(tail)tail[s%TAIL]=d;
    if(x<2||y<2||x>NX-3||y>NY-3)break;}
  free(g);if(ring)free(ring);if(onset)*onset=start+1-P;return s;}   // repetition is only visible one period after it begins
int main(int c,char**v){if(getenv("NX"))NX=atoi(getenv("NX"));if(getenv("NY"))NY=atoi(getenv("NY"));if(getenv("OX"))OX=atoi(getenv("OX"));if(getenv("OY"))OY=atoi(getenv("OY"));const char*r=v[1];long S=atol(v[2]);unsigned char*tail=calloc(TAIL,1);
  long esc=run(r,S,tail,0,0);if(esc>S){printf("%s none %ld\n",r,S);return 0;}
  long L=esc<TAIL?esc:TAIL,P=0; long W=L/4<262144?L/4:262144; if(c>3) W=atol(v[3]);   // check only the LAST W moves (the highway end)
  // Shrink the window until a period is found: a window longer than the highway itself sees chaos and silently reports none
  // (hermesstorm's warning, confirmed on RRRRLRRR/RRRRRLRR 19 Dec).
  long Ws[4]={W,65536,16384,4096}; for(int wi=0;wi<4&&!P;wi++){ if(c<=3&&wi>0) W=Ws[wi]<W?Ws[wi]:W; else if(wi>0) break;
  for(long p=1;p<=W/3&&!P;p++){int ok=1,ddx=0,ddy=0;for(long i=0;i<W&&ok;i++){long a=(esc-i)%TAIL,b=(esc-i-p+TAIL*4)%TAIL;if(tail[a]!=tail[b])ok=0;}
      if(ok){for(long i=0;i<p;i++){int dd=tail[(esc-i)%TAIL];ddx+=dx[dd];ddy+=dy[dd];} if(ddx||ddy)P=p;}}
  }
  if(!P){printf("%s escape %ld NO-PERIOD(fast grower?)\n",r,esc);return 0;}
  long on;run(r,esc,0,P,&on);
  int ddx=0,ddy=0;for(long i=0;i<P;i++){int dd=tail[(esc-i)%TAIL];ddx+=dx[dd];ddy+=dy[dd];}
  printf("%s escape %ld onset %ld period %ld displacement (%d,%d)\n",r,esc,on,P,ddx,ddy);return 0;}
