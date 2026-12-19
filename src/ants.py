import itertools,sys
def run(rule,steps=60000):
    n=len(rule);g={};x=y=0;d=0;dx=[0,1,0,-1];dy=[-1,0,1,0]
    pos=[]
    for t in range(steps):
        c=g.get((x,y),0);r=rule[c]
        d=(d+(1 if r=='R' else 3))%4
        g[(x,y)]=(c+1)%n
        x+=dx[d];y+=dy[d]
        if t%1000==999:pos.append((x,y))
    return pos,len(g)
def classify(pos,cells):
    # highway: displacement keeps growing linearly; bounded: stays near origin
    far=[max(abs(a),abs(b)) for a,b in pos]
    if far[-1]>6*far[len(far)//2]**0.5*10 and far[-1]>1.6*far[len(far)//2]:return 'highway'
    return 'bounded' if far[-1]<=far[len(far)//4]*1.3+5 else 'grows'
res={}
for L in range(2,7):
    for rule in itertools.product('LR',repeat=L):
        rule=''.join(rule)
        if len(set(rule))<2:continue
        pos,cells=run(rule);res[rule]=(classify(pos,cells),max(abs(pos[-1][0]),abs(pos[-1][1])),cells)
from collections import Counter
print(Counter(v[0] for v in res.values()))
for k,v in res.items():
    if v[0]=='highway' and len(k)<=4 or k in('RL','LLRR','LRRRRRLLR'):print(k,v)
print([k for k,v in res.items() if v[0]=='bounded'][:30])
