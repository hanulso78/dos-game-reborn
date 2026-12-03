# Follow the code flow of the loader (DIGGER.BIN unpacked from DLOAD.EXE, Turbo C huge model)
#   functions = far call targets + interrupt handlers + entry point.  Addresses are seg:off relative to the file image
import struct, sys, os, re
from capstone import *
from capstone.x86 import *

HERE = os.path.dirname(os.path.abspath(__file__))
E = open(os.path.join(HERE, '..', 'DIGGER.BIN'), 'rb').read()
H = struct.unpack('<14H', E[:28])
B = E[H[4] * 16:]
RELOC = set()
for i in range(H[3]):
    o, s = struct.unpack('<HH', E[28 + 4 * i:32 + 4 * i])
    RELOC.add(s * 16 + o)
md = Cs(CS_ARCH_X86, CS_MODE_16)
md.detail = True


def W(a):
    return B[a] | B[a + 1] << 8


code = {}          # linear address -> (seg, ins)
funcs = {}         # linear address -> (seg, off)
labels = set()
jtabs = {}
far_targets = set()
# all far call targets
for a in RELOC:
    if a >= 3 and B[a - 3] == 0x9A:
        off = W(a - 2)
        seg = W(a)
        far_targets.add((seg, off))
roots = set(far_targets)
roots.add((H[11], H[10]))
# interrupt handlers installed by the loader (0630 module, 0744 module)
roots |= {(0x0630, 0x0090), (0x0630, 0x01CE), (0x0630, 0x01F8), (0x0630, 0x01FF), (0x0630, 0x0206), (0x0630, 0x020D),
          (0x0744, 0x06BF), (0x0744, 0x07C0), (0x0744, 0x0809), (0x0744, 0x0885)}
EXTRA = os.environ.get('LROOTS', '')
for x in EXTRA.split(','):
    if x:
        s, o = x.split(':')
        roots.add((int(s, 16), int(o, 16)))

work = list(roots)
for s, o in roots:
    funcs[s * 16 + o] = (s, o)
while work:
    seg, off = work.pop()
    while True:
        a = seg * 16 + off
        if a in code or a >= len(B):
            break
        ins = next(md.disasm(B[a:a + 16], off), None)
        if ins is None:
            break
        code[a] = (seg, ins)
        mn = ins.mnemonic
        op = ins.operands
        if mn == 'call' and op and op[0].type == X86_OP_IMM:
            t = op[0].imm & 0xffff
            funcs.setdefault(seg * 16 + t, (seg, t))
            work.append((seg, t))
        elif mn == 'lcall' and len(op) == 2 and op[0].type == X86_OP_IMM:
            s2, o2 = op[0].imm & 0xffff, op[1].imm & 0xffff
            funcs.setdefault(s2 * 16 + o2, (s2, o2))
            work.append((s2, o2))
        elif X86_GRP_JUMP in ins.groups and op and op[0].type == X86_OP_IMM and mn != 'ljmp':
            t = op[0].imm & 0xffff
            labels.add(seg * 16 + t)
            work.append((seg, t))
            if mn == 'jmp':
                break
        elif mn == 'jmp' and op and op[0].type == X86_OP_MEM:
            # Turbo C switch: jmp cs:[bx+tab]  (preceded by cmp bx,n / ja / shl bx,1)
            m = op[0].mem
            if ins.reg_name(m.segment) == 'cs' and m.base:
                tab = m.disp & 0xffff
                n = None
                back = sorted(x for x in code if a - 16 <= x < a)
                for x in back:
                    i2 = code[x][1]
                    if i2.mnemonic == 'cmp' and len(i2.operands) == 2 and i2.operands[1].type == X86_OP_IMM:
                        n = i2.operands[1].imm + 1
                if n and n < 200:
                    tg = [W(seg * 16 + tab + 2 * k) for k in range(n)]
                    jtabs[a] = (seg, tab, n, tg)
                    for t in tg:
                        labels.add(seg * 16 + t)
                        work.append((seg, t))
            break
        elif mn in ('jmp', 'ljmp', 'ret', 'retf', 'iret'):
            break
        off += ins.size

if __name__ == '__main__':
    segs = {}
    for a, (s, o) in funcs.items():
        segs.setdefault(s, []).append(o)
    nb = sum(i.size for s, i in code.values())
    print('funcs', len(funcs), 'insns', len(code), 'bytes', nb, 'jtabs', len(jtabs))
    for s in sorted(segs):
        print('%04X: %s' % (s, ' '.join('%04X' % o for o in sorted(segs[s]))[:200]))
