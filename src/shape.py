import sys
def run(rule,N,cks):
    g={};x=y=0;d=0;n=len(rule);mx=0;out=[]
    dx=(0,1,0,-1);dy=(1,0,-1,0);ci=0
    turn=[1 if ch=='R' else -1 for ch in rule]
    for t in range(1,N+1):
        c=g.get((x,y),0)
        d=(d+turn[c])%4
        g[(x,y)]=(c+1)%n
        x+=dx[d];y+=dy[d]
        m=max(abs(x),abs(y))
        if m>mx: mx=m
        if t==cks[ci]:
            xs=[p[0] for p in g];ys=[p[1] for p in g]
            out.append((t,mx,len(g),round(len(g)/(mx*mx),2),(min(xs),max(xs),min(ys),max(ys)),round(mx/t**0.5,3)))
            ci+=1
            if ci==len(cks):break
    return out
cks=[250000,1000000,4000000]
for r in sys.argv[1:]:
    for o in run(r,cks[-1],cks): print(r,*o)
