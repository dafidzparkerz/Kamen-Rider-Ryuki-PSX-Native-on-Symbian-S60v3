# ovl.py <folder with the disc's files>: takes the programs of the tasks out of RUDATA.BIN: file 23 + number of the task, see the table at 0x80012b68 (first sector, sectors)
import sys,struct
D=sys.argv[1]; e=open(D+'/SLPS_034.95','rb').read()[2048:]; r=open(D+'/RUDATA.BIN','rb')
for k in(0,3,4,5,7,9):
    s,n=struct.unpack_from('<HH',e,0x2b68+4*(23+k)); r.seek(s*2048); open(D+'/ov%d.bin'%k,'wb').write(r.read(n*2048))
