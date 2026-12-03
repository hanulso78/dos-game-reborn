# Poll points: waits that only an interrupt (timer 910Hz / keyboard) can release
#   1) backward conditional branches whose body only reads/compares memory (no writes, calls or ports)
#   2) those written by hand in polls.txt ("OOOO headOOOO": when that branch goes back to the head)
#   int 16h is separate (asm2c/emu poll at every int 16h spot: the INT16 rule)
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan, image
from capstone.x86 import *

EXTRA = []
_pe = os.path.join(scan.HERE, 'polls.txt')
if os.path.exists(_pe):
    for ln in open(_pe, encoding='utf-8'):
        ln = ln.split(';')[0].split()
        if len(ln) >= 2:
            EXTRA.append((int(ln[0], 16), int(ln[1], 16)))

JCC = {'je', 'jne', 'jl', 'jg', 'jge', 'jle', 'jb', 'jae', 'jns', 'js', 'ja', 'jbe', 'jmp'}
OKM = {'cmp', 'test', 'mov', 'or', 'and', 'nop', 'xor', 'jmp', 'je', 'jne', 'jb', 'jae', 'js', 'jns', 'ja', 'jbe', 'jl', 'jg', 'jge', 'jle'}


def find():
    res = []
    for a, i in sorted(scan.code.items()):
        if i.mnemonic not in JCC or i.operands[0].type != X86_OP_IMM:
            continue
        t = i.operands[0].imm & 0xffff
        if t > a or a - t > 40:
            continue
        b = t
        ok = True
        reads_mem = False
        while b < a:
            j = scan.code.get(b)
            if j is None or j.mnemonic not in OKM or j.mnemonic == 'jmp':
                ok = False
                break
            if j.mnemonic in JCC:
                tt = j.operands[0].imm & 0xffff
                if t < tt <= a:
                    ok = False
                    break
            for k, op in enumerate(j.operands):
                if op.type == X86_OP_MEM:
                    if k == 0 and j.mnemonic in ('mov', 'or', 'and', 'xor'):
                        ok = False
                    reads_mem = True
            b += j.size
        if ok and b == a and reads_mem:
            res.append((a, t))
    return res


POLLS = find() + EXTRA
INT16 = sorted(a for a, i in scan.code.items() if i.mnemonic == 'int' and i.operands[0].imm == 0x16)
if __name__ == '__main__':
    for a, t in POLLS:
        print('%04x -> %04x  %s' % (a, t, ' ; '.join('%s %s' % (scan.code[x].mnemonic, scan.code[x].op_str)
                                                  for x in sorted(scan.code) if t <= x <= a)))
    print('int16:', ' '.join('%04x' % a for a in INT16))
