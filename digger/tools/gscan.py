# Follow the code flow of the game (original Digger, a COM the loader unpacks and loads at CS:0100)
#   GAME.BIN = the original image the loader hands to the game (CS:0000..E0FF, meaningful from 0100)
#   code 0100..8E67, data DS = CS+08E7 (CS offset 8E70 = DS:0000)
import re, struct, sys, os
from capstone import *
from capstone.x86 import *
HERE = os.path.dirname(os.path.abspath(__file__))
G = open(os.path.join(HERE, '..', 'GAME.BIN'), 'rb').read()
ORG, CEND = 0x100, 0x8E68
DBASE = 0x8E70
md = Cs(CS_ARCH_X86, CS_MODE_16); md.detail = True
code = {}; funcs = set(); labels = set(); jtabs = {}
def W(a): return G[a] | (G[a + 1] << 8)
def DW(o): return W(DBASE + o)
EXTRA = [int(x, 16) for x in os.environ.get('GROOTS', '').split(',') if x]
roots = [0x100, 0x397, 0xE2F, 0xE48] + EXTRA
# keyboard handler table (DS:0676, 21 entries of 3 bytes: scan code, handler address)
KEYTAB = [(G[DBASE + 0x676 + 3 * k], W(DBASE + 0x677 + 3 * k)) for k in range(0x15)]
roots += [h for sc, h in KEYTAB]
roots += [m.start() for m in re.finditer(rb'\x55\x83\xec.\x8b\xec', G[:CEND], re.S) if m.start() >= ORG]
roots += [m.start() for m in re.finditer(rb'\x55\x8b\xec', G[:CEND]) if m.start() >= ORG]
funcs |= set(roots)
work = list(roots)
while work:
    a = work.pop()
    while ORG <= a < CEND and a not in code:
        ins = next(md.disasm(G[a:a + 16], a), None)
        if ins is None:
            print('bad at %04x' % a, file=sys.stderr); break
        code[a] = ins
        g = ins.groups
        op = ins.operands
        if ins.mnemonic == 'call' and op[0].type == X86_OP_IMM:
            t = op[0].imm & 0xffff; funcs.add(t); work.append(t)
        elif X86_GRP_JUMP in g and op[0].type == X86_OP_IMM:
            t = op[0].imm & 0xffff; labels.add(t); work.append(t)
            if ins.mnemonic == 'jmp': break
        elif ins.mnemonic == 'jmp' and op[0].type == X86_OP_MEM:
            # switch:  mov si,ax / [sub si,lo / jb dflt] / cmp si,n / jae dflt / shl si,1 / jmp cs:[si+tab]
            tab = op[0].mem.disp & 0xffff
            ks = sorted(x for x in code if a - 20 <= x < a)
            if code[ks[-2]].mnemonic == 'cmp' and code[ks[-3]].mnemonic == 'mov' and 'cs:[si' in code[ks[-2]].op_str:
                # value-table switch: si from 4*(n-1) decreasing by 4; if cs:[si+tab-2] == ax go to cs:[si+tab]
                n = code[ks[-3]].operands[1].imm // 4 + 1
                vals = [W(tab - 2 + 4 * k) for k in range(n)]
                tg = [W(tab + 4 * k) for k in range(n)]
                dflt = a + ins.size + 5      # after sub si,4 / jns
                jtabs[a] = ('v', tab, vals, dflt, tg)
                for t in tg + [dflt]: labels.add(t); work.append(t)
                break
            n = lo = 0; dflt = None
            for k in ks:
                i2 = code[k]
                if i2.mnemonic == 'cmp' and i2.op_str.startswith('si,'):
                    n = i2.operands[1].imm
                if i2.mnemonic == 'sub' and i2.op_str.startswith('si,'):
                    lo = i2.operands[1].imm
                if i2.mnemonic == 'jae':
                    dflt = i2.operands[0].imm
            tg = [W(tab + 2 * k) for k in range(n)]
            jtabs[a] = (tab, lo, n, dflt, tg)
            for t in tg: labels.add(t); work.append(t)
            break
        elif ins.mnemonic in ('jmp', 'ljmp'): break
        elif ins.mnemonic in ('ret', 'retf', 'iret'): break
        elif ins.mnemonic == 'int' and op[0].imm == 0x20: break
        a += ins.size


def gaps():
    cov = set()
    for a, i in code.items(): cov.update(range(a, a + i.size))
    for a, j in jtabs.items():
        if j[0] == 'v': cov.update(range(j[1] - 2, j[1] + 4 * len(j[2]) - 2))
        else: cov.update(range(j[0], j[0] + 2 * j[2]))
    out = []; a = ORG
    while a < CEND:
        if a not in cov:
            s = a
            while a < CEND and a not in cov: a += 1
            out.append((s, a))
        else: a += 1
    return cov, out


if __name__ == '__main__':
    cov, gp = gaps()
    print('funcs', len(funcs), 'insns', len(code), 'code bytes', len(cov), 'jtabs', len(jtabs))
    for a, (tab, lo, n, d, tg) in sorted(jtabs.items()):
        if tab == 'v': print('vtab %04x tab %04x n %d vals %s' % (a, lo, len(n), n)); continue
        print('jtab %04x tab %04x lo %d n %d dflt %s' % (a, tab, lo, n, d if d is None else hex(d)))
    for s, e in gp:
        print('gap %04x-%04x (%d) %s' % (s, e, e - s, G[s:min(e, s + 24)].hex()))
