# Find wait loops: backward conditional branches whose body only reads/compares memory (no writes, calls or ports)
#   Only an interrupt can release such loops -> poll points (timer/keyboard IRQs are injected here)
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan, image
from capstone.x86 import *

# functions that may be called inside the loop (short functions that only read key state): found by byte pattern
PURE_PATTERNS = []


def find_pure():
    res = set()
    for f in scan.funcs:
        for pat in PURE_PATTERNS:
            if bytes(scan.IMG[f:f + len(pat)]) == pat:
                res.add(f)
    return res


PURE = find_pure()
# manually added poll points (tools/polls_<game>.txt: "SSSS:OOOO headSSSS:OOOO")
EXTRA = []
_pe = os.path.join(scan.HERE, 'polls_%s.txt' % image.GAME)
if os.path.exists(_pe):
    for ln in open(_pe, encoding='utf-8'):
        ln = ln.split(';')[0].split()
        if len(ln) >= 2:
            a = [int(x, 16) for x in ln[0].split(':')]
            h = [int(x, 16) for x in ln[1].split(':')]
            EXTRA.append((a[0] * 16 + a[1], h[0] * 16 + h[1]))

JCC = {'je', 'jne', 'jl', 'jg', 'jge', 'jle', 'jb', 'jae', 'jns', 'js', 'ja', 'jbe', 'jmp'}
OKM = {'cmp', 'test', 'mov', 'or', 'and', 'nop', 'xor', 'jmp', 'je', 'jne', 'jb', 'jae', 'js', 'jns', 'ja', 'jbe', 'jl', 'jg', 'jge', 'jle'}


def find():
    res = []
    for a, i in sorted(scan.code.items()):
        if i.mnemonic not in JCC or i.operands[0].type != X86_OP_IMM:
            continue
        s = scan.iseg[a]
        t = s * 16 + ((i.operands[0].imm - s * 16) & 0xffff)
        if t > a or a - t > 40:
            continue
        # body: t .. a (in address order; every instruction in between must be known)
        b = t
        ok = True
        reads_mem = False
        while b < a:
            j = scan.code.get(b)
            if j is None:
                ok = False
                break
            if j.mnemonic == 'call' and j.operands[0].type == X86_OP_IMM:
                tt = s * 16 + ((j.operands[0].imm - s * 16) & 0xffff)
                if tt in PURE:
                    reads_mem = True
                    b += j.size
                    continue
            if j.mnemonic not in OKM or j.mnemonic == 'jmp':
                ok = False
                break
            if j.mnemonic in JCC:
                tt = s * 16 + ((j.operands[0].imm - s * 16) & 0xffff)
                if t < tt <= a:          # branch into the body: not a simple loop
                    ok = False
                    break
            for k, op in enumerate(j.operands):
                if op.type == X86_OP_MEM:
                    if k == 0 and j.mnemonic in ('mov', 'or', 'and', 'xor'):
                        ok = False
                    reads_mem = True
            if j.mnemonic == 'mov' and j.operands[0].type == X86_OP_REG and j.reg_name(j.operands[0].reg) in ('sp', 'ss'):
                ok = False
            b += j.size
        if ok and b == a and reads_mem:
            res.append((a, t))
    return res


_p1 = find()
POLLS = (_p1 + [e for e in EXTRA]) if image.GAME == 'ball' else []
if __name__ == '__main__':
    for a, t in POLLS:
        s = scan.iseg[a]
        print('%04x:%04x -> %04x  %s' % (s, a - s * 16, t - s * 16,
              ' ; '.join('%s %s' % (scan.code[x].mnemonic, scan.code[x].op_str) for x in sorted(scan.code) if t <= x <= a and scan.iseg[x] == s)))
