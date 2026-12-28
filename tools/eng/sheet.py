import sys
from tim import *
from PIL import Image,ImageDraw
def sheet(ids,cols,scale,out,lab=26):
    ims=[]
    for i in ids:
        d=data(i); t=tims(d)[0]; ims.append((i,img(d,t)))
    cw=max(m.width for _,m in ims)*scale+lab+4; rows=[ims[k:k+cols] for k in range(0,len(ims),cols)]
    H=sum(max(m.height for _,m in r)*scale+3 for r in rows); o=Image.new('RGB',(cw*cols,H),(60,60,60)); dr=ImageDraw.Draw(o); y=0
    for r in rows:
        for c,(i,m) in enumerate(r): o.paste(m.resize((m.width*scale,m.height*scale),Image.NEAREST),(c*cw+lab,y)); dr.text((c*cw+1,y),str(i),fill=(255,255,0))
        y+=max(m.height for _,m in r)*scale+3
    o.save(out); print(o.size)
def ids(s):
    r=[]
    for p in s.split(','):
        a,_,b=p.partition('-'); r+=range(int(a),int(b or a)+1)
    return r
if __name__=='__main__': sheet(ids(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),sys.argv[4])
