# simple disassembler: python tools/dis.py offset (hex, CS-relative = COM address) [byte count]
import sys
from capstone import *
IMG = open('SOPWITH2.EXE', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_16)
a = int(sys.argv[1], 16); n = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x100
for ins in md.disasm(IMG[a - 0x100:a - 0x100 + n], a):
    print('%04x  %-14s %s %s' % (ins.address, ins.bytes.hex()[:14], ins.mnemonic, ins.op_str))
