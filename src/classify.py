import math,sys
rows=[]
for l in open('t2G.txt'):
    p=l.split()
    if len(p)<3: continue
    d={int(a.split(':')[0]):int(a.split(':')[1]) for a in p[1:] if ":" in a}
    if 1048576000 not in d: continue
    e=math.log(d[1048576000]/d[65536000])/math.log(16)
    e2=math.log(d[65536000]/d[4096000])/math.log(16)
    rows.append((e,e2,p[0],d[1048576000]))
for e,e2,r,R in sorted(rows):
    lab='bounded' if e<0.1 else 'diffusive' if e<0.8 else 'highway-like'
    print(f"{r:8s} exp(4M-64M)={e2:.2f} exp(64M-1G)={e:.2f} r@1G={R} {lab}")
