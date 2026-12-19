import sys,itertools,json
sys.argv=['x','1']
exec(open('ants3.py').read().split('S=int')[0])
S=400000;res={}
for r in itertools.product('LR',repeat=8):
    r=''.join(r)
    if len(set(r))<2 or r[0]=='L':continue
    res[r]=cls(run(r,S)[0],S)
json.dump(res,open('ants8_400000.json','w'))
f=lambda r:r.startswith('RR') and r.count('R')*2>=len(r)
for g in(True,False):
    s=[r for r in res if f(r)==g];print(g,len(s),sum(res[r]=='ballistic' for r in s))
