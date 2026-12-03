# Disassembly listing of the game (original Digger):  python tools/glist.py > game.asm
# Labels in tools/gnames.txt :  "c offset name # description"  /  "d offset name [size] # description"   (d = DS offset)
import re, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from gscan import *

CN, CC, DN, DS_, DC = {}, {}, {}, {}, {}
NF = os.path.join(os.path.dirname(__file__), 'gnames.txt')
if os.path.exists(NF):
    for ln in open(NF, encoding='utf-8'):
        c = ''
        if '#' in ln: ln, c = ln.split('#', 1)
        p = ln.split()
        if len(p) < 3: continue
        o = int(p[1], 16)
        if p[0] == 'c':
            CN[o] = p[2]; CC[o] = c.strip()
        else:
            DN[o] = p[2]; DS_[o] = int(p[3], 0) if len(p) > 3 else 2; DC[o] = c.strip()
DSEG = G[DBASE:]


def dstr(v):
    if v >= len(DSEG) or (v > 0 and DSEG[v - 1] != 0): return None
    m = re.match(rb'[ -~\r\n]{2,}\x00', DSEG[v:v + 200])
    if m: return m.group()[:-1].decode().replace('\r', '\\r').replace('\n', '\\n')
    return None


def dname(v):
    if v in DN: return DN[v]
    for o, n in DN.items():
        if o < v < o + DS_[o]: return '%s+%d' % (n, v - o)
    return None


def cname(v):
    return CN.get(v) or ('sub_%04X' % v if v in funcs else 'L_%04X' % v)


def main():
    out = []
    emit = out.append
    cov, _ = gaps()
    tabs = {}
    for a, j in jtabs.items():
        if j[0] == 'v':
            tabs[j[1] - 2] = (a, j)
        else:
            tabs[j[0]] = (a, j)
    a = ORG
    while a < CEND:
        if a in funcs:
            emit('')
            emit(';' + '-' * 76)
            emit('%s:%s' % (cname(a), ('   ; ' + CC[a]) if CC.get(a) else ''))
        elif a in labels:
            emit('%s:' % cname(a))
        if a in tabs:
            ja, j = tabs[a]
            if j[0] == 'v':
                tab, vals, d, tg = j[1], j[2], j[3], j[4]
                emit('          ; value table (switch at %04X)' % ja)
                for v, t in zip(vals, tg):
                    emit('          ;   case %d -> %s' % (v if v < 0x8000 else v - 0x10000, cname(t)))
                a = tab - 2 + 4 * len(vals)
            else:
                tab, lo, n, d, tg = j
                emit('          ; jump table (switch at %04X, values %d..%d, default %s)' % (ja, lo, lo + n - 1, cname(d) if d else '?'))
                for k, t in enumerate(tg):
                    emit('          ;   case %d -> %s' % (lo + k, cname(t)))
                a = tab + 2 * n
            continue
        if a in code:
            ins = code[a]
            txt = '%s %s' % (ins.mnemonic, ins.op_str)
            cm = []
            op = ins.operands
            if ins.mnemonic == 'call' or X86_GRP_JUMP in ins.groups:
                if op and op[0].type == X86_OP_IMM:
                    t = op[0].imm & 0xffff
                    txt = '%s %s' % (ins.mnemonic, cname(t))
            for o in op:
                if o.type == X86_OP_MEM and o.mem.segment == 0 and o.mem.base == 0 and o.mem.index == 0:
                    d = o.mem.disp & 0xffff
                    n = dname(d)
                    if n: txt = txt.replace('[0x%x]' % d, '[%s]' % n)
                if o.type == X86_OP_MEM and o.mem.segment == 0 and o.mem.base != 0 and o.mem.disp > 0x20:
                    d = o.mem.disp & 0xffff
                    n = dname(d)
                    if n: cm.append(n)
                if o.type == X86_OP_IMM and ins.mnemonic == 'mov' and o.imm > 0x100:
                    s = dstr(o.imm & 0xffff)
                    if s: cm.append('"%s"' % s)
                    n = dname(o.imm & 0xffff)
                    if n: cm.append('&' + n)
            emit('    %04X  %-44s%s' % (a, txt, ('; ' + ', '.join(cm)) if cm else ''))
            a += ins.size
        else:
            s = a
            while a < CEND and a not in code and a not in funcs and a not in labels and a not in tabs: a += 1
            blk = G[s:a]
            for k in range(0, len(blk), 16):
                emit('    %04X  db %s' % (s + k, ', '.join('%02X' % x for x in blk[k:k + 16])))
    sys.stdout.reconfigure(encoding='utf-8')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
