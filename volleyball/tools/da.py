# AV.EXE disassembly:  python tools/da.py OFF [count]   (OFF = hex relative to CS, CS=0)
import sys, struct, os
from capstone import *
E = open(os.path.join(os.path.dirname(__file__), '..', 'AV.EXE'), 'rb').read()
h = struct.unpack('<14H', E[:28]); B = E[h[4] * 16:]
md = Cs(CS_ARCH_X86, CS_MODE_16)
o = int(sys.argv[1], 16)
n = int(sys.argv[2]) if len(sys.argv) > 2 else 40
for i in md.disasm(B[o:o + n * 8], o):
    print('%04X  %-14s %s %s' % (i.address, i.bytes.hex(), i.mnemonic, i.op_str))
    n -= 1
    if n == 0: break
