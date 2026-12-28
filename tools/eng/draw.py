from collections import Counter
from tim import *
import font
PATCH={}
class Pic:
    def __init__(s,i):
        s.i=i; s.d=bytearray(PATCH.get(i) or data(i)); s.t=tims(bytes(s.d))[0]; s.w,s.h=s.t['w'],s.t['h']; s.v=idx(bytes(s.d),s.t); p=pal(bytes(s.d),s.t); s.p=p
        lum=lambda v:(v&31)+(v>>5&31)+(v>>10&31)
        s.bg=Counter(s.v).most_common(1)[0][0]; used=set(s.v); s.white=max(used,key=lambda k:(lum(p[k]),p[k]>>15,s.v.count(k))); s.orig=list(s.v)
    def at(s,x,y): return s.v[y*s.w+x]
    def clear(s,x,y,w,h,c=None):
        c=s.bg if c is None else c
        for b in range(max(0,y),min(s.h,y+h)):
            for a in range(max(0,x),min(s.w,x+w)): s.v[b*s.w+a]=c
    def text(s,x,y,w,txt,al='c',dbl=2,fonts=None,col=None):
        """txt into the width w at x, first row y; every row drawn dbl times. Takes the widest letters that fit"""
        for f,b in fonts or [(font.A,1),(font.A,0),(font.B,0)]:
            r=font.layout(txt,f,b)
            if len(r[0])<=w: break
        else: raise SystemExit('picture %d: %r needs %d of %d'%(s.i,txt,len(r[0]),w))
        n=len(r[0]); a=x if al=='l' else x+w-n if al=='r' else x+(w-n)//2; col=s.white if col is None else col
        for k,row in enumerate(r):
            for d in range(dbl):
                q=y+k*dbl+d
                if 0<=q<s.h:
                    for j,c in enumerate(row):
                        if c: s.v[q*s.w+a+j]=col
        return a,n
    def done(s):
        t=s.t
        if t['f']&3==0:
            for k in range(0,s.w*s.h,2): s.d[t['px']+k//2]=s.v[k]|s.v[k+1]<<4
        else: s.d[t['px']:t['px']+s.w*s.h]=bytes(s.v)
        PATCH[s.i]=bytes(s.d)
