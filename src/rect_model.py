#!/usr/bin/env python3
"""rect_model.py: escape_model.predict generalised to an NX x NY grid (rectangular-grid test, luna_nick's ask)."""
import sys
def predict(pathfile,P,disp,on,NX,NY,off=(0,0)):
    L=[tuple(map(int,l.split())) for l in open(pathfile)]; p0,path=L[0],L[1:]
    sx,sy=NX//2+off[0]+p0[0],NY//2+off[1]+p0[1]
    hit=lambda p,j:(lambda x,y:x<2 or y<2 or x>NX-3 or y>NY-3)(sx+p[0]+j*disp[0],sy+p[1]+j*disp[1])
    a,b=0,100000
    while a<b:
        m=(a+b)//2
        if any(hit(p,m) for p in path): b=m
        else: a=m+1
    for i,p in enumerate(path):
        if hit(p,a): return on+a*P+i+1
if __name__=="__main__":
    # sanity: square 8192 centre must reproduce 35357215
    print("square check",predict("hw_RRRLLRRL.txt",118,(1,1),34895127,8192,8192))
    for NX,NY in [(8192,4096),(4096,8192),(6000,8192),(8192,5000),(5000,7000)]:
        print(NX,NY,predict("hw_RRRLLRRL.txt",118,(1,1),34895127,NX,NY))
