# Disassemble the unpacked loader (DIGGER.BIN):  python tools/da.py SEG:OFF [count]
import sys, struct
from capstone import *
E = open(__import__('os').path.join(__import__('os').path.dirname(__file__), '..', 'DIGGER.BIN'), 'rb').read()
h = struct.unpack('<14H', E[:28]); B = E[h[4] * 16:]
md = Cs(CS_ARCH_X86, CS_MODE_16)
s, o = [int(x, 16) for x in sys.argv[1].split(':')]
n = int(sys.argv[2]) if len(sys.argv) > 2 else 40
base = s * 16
for i in md.disasm(B[base + o:base + o + n * 8], o):
    print('%04X:%04X  %-14s %s %s' % (s, i.address, i.bytes.hex(), i.mnemonic, i.op_str))
    n -= 1
    if n == 0: break
