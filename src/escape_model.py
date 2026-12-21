#!/usr/bin/env python3
"""escape_model.py: predict the wall-escape step of an off-centre start from ONE highway period (hwpath.c output) + onset.
Model: after onset the ant repeats a P-step path displaced by disp each period; escape = first step whose cell is outside the
grid (N=8192, wall at x<2,y<2,x>N-3,y>N-3). Needs only: onset, P, onset position, one period path. Checked 21 Dec: 8/8 exact."""
import sys
def predict(pathfile,P,disp,on,off,N=8192):
    L=[tuple(map(int,l.split())) for l in open(pathfile)]; p0,path=L[0],L[1:]; c=N//2
    sx,sy=c+off[0]+p0[0],c+off[1]+p0[1]
    hit=lambda p,j:(lambda x,y:x<2 or y<2 or x>N-3 or y>N-3)(sx+p[0]+j*disp[0],sy+p[1]+j*disp[1])
    a,b=0,100000
    while a<b:
        m=(a+b)//2
        if any(hit(p,m) for p in path): b=m
        else: a=m+1
    for i,p in enumerate(path):
        if hit(p,a): return on+a*P+i+1
