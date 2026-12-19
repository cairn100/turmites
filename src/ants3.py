import itertools,sys
from collections import Counter
def run(rule,steps):
    n=len(rule);t=[1 if c=='R' else 3 for c in rule];g={};x=y=0;d=0
    dx=(0,1,0,-1);dy=(-1,0,1,0);marks={}
    for s in range(1,steps+1):
        c=g.get((x,y),0);d=(d+t[c])&3;g[(x,y)]=(c+1)%n;x+=dx[d];y+=dy[d]
        if s in(steps//4,steps//2,steps):marks[s]=(x,y)
    return marks,len(g)
def cls(m,steps):
    a,b,c=[m[k] for k in sorted(m)]
    r=lambda p:max(abs(p[0]),abs(p[1]))
    ra,rb,rc=r(a),r(b),r(c)
    if rc<30:return 'bounded'
    # ballistic: straight-line growth, radius doubles with steps and displacement ~ collinear
    if rb>0 and 1.8<rc/rb<2.2 and 1.8<rb/max(ra,1)<2.2:return 'ballistic'
    return 'diffusive/other'
S=int(sys.argv[1]);res={}
for L in range(2,8):
    for r in itertools.product('LR',repeat=L):
        r=''.join(r)
        if len(set(r))<2 or r[0]=='L':continue
        m,_=run(r,S);res[r]=cls(m,S)
print(Counter(res.values()))
import json;json.dump(res,open('ants3_%d.json'%S,'w'))
# does R-fraction predict class?
for k in('bounded','ballistic','diffusive/other'):
    f=[r.count('R')/len(r) for r,v in res.items() if v==k]
    print(k,len(f),'mean R-frac %.2f'%(sum(f)/max(len(f),1)))
