import itertools
from collections import Counter
def run(rule,steps=300000,w=5000):
    n=len(rule);g={};x=y=0;d=0;dx=[0,1,0,-1];dy=[-1,0,1,0];P=[(0,0)];C=[]
    for t in range(steps):
        c=g.get((x,y),0);d=(d+(1 if rule[c]=='R' else 3))%4
        g[(x,y)]=(c+1)%n;x+=dx[d];y+=dy[d]
        if t%w==w-1:P.append((x,y));C.append(len(g))
    return P,C
def cls(P,C):
    v=[(P[i+1][0]-P[i][0],P[i+1][1]-P[i][1]) for i in range(len(P)-1)]
    last=v[-8:]
    if len(set(last))==1 and max(map(abs,last[0]))>20:return 'highway'
    if C[-1]==C[-20] :return 'saturated'
    r=max(abs(P[-1][0]),abs(P[-1][1]))
    return 'grows-diffusive' if r<0.3*C[-1]**0.5*3 else 'other-growth'
if __name__!="__main__": raise SystemExit
res={}
for L in range(2,9):
    for r in itertools.product('LR',repeat=L):
        r=''.join(r)
        if len(set(r))<2 or r[0]=='L':continue  # mirror symmetry halves work
        res[r]=cls(*run(r,200000 if L>6 else 300000))
print(Counter(res.values()))
for k in ('RL','RLR','RRLL','RRLLLRLLLRRR','LLRR'):print(k,res.get(k))
for c in set(res.values()):print(c,[k for k,v in res.items() if v==c and len(k)<=5])
