import sys,struct
from capstone import *
d=open('orig/BBABIES.EXE','rb').read()[2048:]
md=Cs(CS_ARCH_X86,CS_MODE_16)
seg=int(sys.argv[1],16); off=int(sys.argv[2],16); n=int(sys.argv[3])
base=seg*16
for i in md.disasm(d[base+off:base+off+n*6],off):
    print('%04x:%04x  %-20s %s %s'%(seg,i.address,i.bytes.hex(),i.mnemonic,i.op_str)); n-=1
    if n==0: break
