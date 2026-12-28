import struct
from files import *
def tims(d):
    r=[];i=0
    while 1:
        i=d.find(b'\x10\0\0\0',i)
        if i<0: return r
        if i%4==0 and i+20<len(d):
            f=struct.unpack_from('<I',d,i+4)[0]
            if f in(8,9,2):
                p=i+8; cl=None; ok=1
                if f&8:
                    n,x,y,w,h=struct.unpack_from('<IHHHH',d,p); ok=n==12+w*h*2 and w and h
                    if ok: cl=(p+12,x,y,w,h); p+=n
                if ok and p+12<=len(d):
                    n,x,y,w,h=struct.unpack_from('<IHHHH',d,p)
                    if n==12+w*h*2 and w and h and p+n<=len(d): r.append(dict(at=i,f=f,cl=cl,px=p+12,x=x,y=y,w=w*(4,2,1)[f&3],h=h)); i=p+n-4
        i+=4
def col(v): return ((v&31)*255//31,(v>>5&31)*255//31,(v>>10&31)*255//31)
def pal(d,t,k=0):
    n=16 if t['f']&3==0 else 256; o=t['cl'][0]+k*n*2; m=t['cl'][3]*t['cl'][4]; return [struct.unpack_from('<H',d,o+2*j)[0] if k*n+j<m else 0 for j in range(n)]
def idx(d,t):
    w,h=t['w'],t['h']; b=d[t['px']:]
    if t['f']&3==0: return [ (b[(y*w+x)>>1]>>(4*(x&1)))&15 for y in range(h) for x in range(w)]
    if t['f']&3==1: return list(b[:w*h])
    return None
def img(d,t,k=0):
    from PIL import Image
    im=Image.new('RGB',(t['w'],t['h']))
    if t['f']&3==2: im.putdata([col(v) for v in struct.unpack_from('<%dH'%(t['w']*t['h']),d,t['px'])]); return im
    p=[col(v) if v else (90,0,90) for v in pal(d,t,k)]; im.putdata([p[v] for v in idx(d,t)]); return im
