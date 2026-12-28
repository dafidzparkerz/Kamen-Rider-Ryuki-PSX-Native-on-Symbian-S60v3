import struct
import os
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../build/game/')
exe=open(R+'SLPS_034.95','rb').read()[2048:]
rud=open(R+'RUDATA.BIN','rb').read()
def tab():
    o=0x12b68-0x10000; t=[]; 
    while 1:
        s,n=struct.unpack_from('<HH',exe,o+4*len(t))
        if s*2048>=len(rud) or (len(t)>3 and s!=t[-1][0]+t[-1][1]): break
        t.append((s,n))
    return t
T=tab()
def data(i): s,n=T[i]; return rud[s*2048:(s+n)*2048]
