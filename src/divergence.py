import sys
def run(rule,N):
    g={};x=y=0;d=0;n=len(rule);pos=[];mx=0
    dx=(0,1,0,-1);dy=(1,0,-1,0)
    for t in range(N):
        c=g.get((x,y),0)
        d=(d+(1 if rule[c]=='R' else -1))%4
        g[(x,y)]=(c+1)%n
        x+=dx[d];y+=dy[d];pos.append((x,y))
    return pos,g
N=int(sys.argv[1])
groups=[a.split(',') for a in sys.argv[2:]]
for grp in groups:
    rs=[run(r,N) for r in grp]
    for i in range(1,len(grp)):
        p0,g0=rs[0];p1,g1=rs[i]
        fd=next((t for t in range(N) if p0[t]!=p1[t]),None)
        mc0=max(g0.values());mc1=max(g1.values())
        print(grp[0],'vs',grp[i],'first divergence:',fd,'| max state used:',mc0,mc1,'| states seen',sorted(set(g0.values())),sorted(set(g1.values())))
