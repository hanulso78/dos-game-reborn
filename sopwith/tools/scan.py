# follow the code flow: function entry points, code bytes, uncovered ranges
import re, struct, sys
from capstone import *
from capstone.x86 import *
E = open('SOPWITH2.EXE', 'rb').read()
ORG, CEND = 0x100, 0x9c60
def B(a): return E[a - ORG]
md = Cs(CS_ARCH_X86, CS_MODE_16); md.detail = True
code = {}; funcs = set(); labels = set(); switches = {}
SWITCH = 0x99d4
def W(a): return E[a - ORG] | (E[a - ORG + 1] << 8)
def switch_table(a):
    # call SWITCH / dw n / dw value[n] / dw default / dw target[n]
    t = a + 3; n = W(t)
    vals = [W(t + 2 + 2 * k) for k in range(n)]
    dflt = W(t + 2 + 2 * n)
    tg = [W(t + 4 + 2 * n + 2 * k) for k in range(n)]
    return vals, dflt, tg, t + 4 + 4 * n
roots = [0x100, 0x2fb, 0x31a, 0x89c2, 0x8a04, 0x89e1, 0x883b, 0x57c, 0x5a7, 0x5a68, 0x8b73]
roots += [m.start() + ORG for m in re.finditer(rb'\x55\x8b\xec', E[:CEND - ORG])]
for m in re.finditer(rb'\x8d[\x06\x0e\x16\x1e\x26\x2e\x36\x3e](..)', E[:CEND - ORG], re.S):
    w = struct.unpack('<H', m.group(1))[0]
    if w in roots: pass
funcs |= set(roots)
work = list(roots)
while work:
    a = work.pop()
    while ORG <= a < CEND and a not in code:
        ins = next(md.disasm(E[a - ORG:a - ORG + 16], a), None)
        if ins is None: print('bad at %04x' % a, file=sys.stderr); break
        code[a] = ins
        g = ins.groups
        op = ins.operands
        if ins.mnemonic == 'call' and op[0].type == X86_OP_IMM and (op[0].imm & 0xffff) == SWITCH:
            vals, dflt, tg, end = switch_table(a)
            switches[a] = (vals, dflt, tg, end)
            for t in tg + [dflt]: labels.add(t); work.append(t)
            break
        if ins.mnemonic == 'call' and op[0].type == X86_OP_IMM:
            t = op[0].imm & 0xffff; funcs.add(t); work.append(t)
        elif X86_GRP_JUMP in g and op[0].type == X86_OP_IMM:
            t = op[0].imm & 0xffff; labels.add(t); work.append(t)
            if ins.mnemonic == 'jmp': break
        elif ins.mnemonic in ('jmp', 'ljmp'): break
        elif ins.mnemonic in ('ret', 'retf', 'iret'): break
        elif ins.mnemonic == 'int' and op[0].imm == 0x20: break
        a += ins.size
if __name__ == '__main__':
    cov = set()
    for a, i in code.items(): cov.update(range(a, a + i.size))
    for a, sw in switches.items(): cov.update(range(a, sw[3]))
    gaps = []; a = ORG
    while a < CEND:
        if a not in cov:
            s = a
            while a < CEND and a not in cov: a += 1
            gaps.append((s, a))
        else: a += 1
    print('funcs', len(funcs), 'code bytes', len(cov))
    for s, e in gaps:
        print('gap %04x-%04x (%d) %s' % (s, e, e - s, E[s - ORG:min(e, s + 24) - ORG].hex()))
