from tim import *
from collections import Counter
def seg(i,gap=7):
    d=data(i); t=tims(d)[0]; w,h=t['w'],t['h']; v=idx(d,t); bg=Counter(v).most_common(1)[0][0]; o=[]
    rows=[any(v[y*w+x]!=bg for x in range(w)) for y in range(h)]
    y=0
    while y<h:
        if not rows[y]: y+=1; continue
        a=y
        while y<h and rows[y]: y+=1
        cols=[x for x in range(w) if any(v[yy*w+x]!=bg for yy in range(a,y))]; r=[]
        for x in cols:
            if r and x-r[-1][1]<=gap: r[-1][1]=x
            else: r.append([x,x])
        o.append(((a,y-1),r))
    return bg,o
if __name__=='__main__':
    import sys
    for i in (207,257,259,260,261,262,370,371,391):
        b,o=seg(i,9); print(i,'bg',b); [print('   ',*q) for q in o]
    for i in (197,208,210,214,224,226,228,244,249,250,252,253,266,270,374,375,395,396,456,481,483,484,486,488,351): 
        b,o=seg(i,14); print(i,'bg',b,' '.join('%d-%d:%s'%(q[0][0],q[0][1],','.join('%d-%d'%tuple(r) for r in q[1])) for q in o))
    same=lambda a,b:data(a)==data(b); print([ (a,b,same(a,b)) for a,b in((249,255),(250,256),(214,216),(214,248),(351,360))])
