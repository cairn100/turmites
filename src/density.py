import math,glob
# density = cells/r^2 (4.0 = solid square of side 2r). growth exponent of r vs steps over last half.
for f in sorted(glob.glob('out8G_*.txt')):
    R=[l.split() for l in open(f) if 'mx' in l and not l.startswith('EDGE')]
    R=[(int(a[0]),int(a[2]),float(a[6])) for a in R]
    (s1,m1,d1),(s2,m2,d2)=R[len(R)//2],R[-1]
    e=math.log(m2/m1)/math.log(s2/s1)
    d0=R[0][2]
    print(f"{f[6:-4]:9s} r exp(steps)={e:.2f} (0.5=diffusive) density first {d0:.2f} mid {d1:.2f} last {d2:.2f} -> {'solid square' if d2>3.9 else 'sparse/filling' }")
