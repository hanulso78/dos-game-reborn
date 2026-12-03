# makes the SOPWITH2.EXE disassembly listing
#   python tools/mklist.py > listing.asm
# SOPWITH2.EXE is .EXE in name only; it is a COM file with no MZ header (loaded at CS:0100).
# code 0100..9C5F, data segment DS = CS+09C6 (2625h bytes of initial values from file 9B60,
# 25AD..626C is BSS zero-filled at startup).
# label file tools/names.txt :  "c offset name # description"  /  "d offset name [size] # description"
import re, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from scan import *

CN, CC, DN, DS_, DC = {}, {}, {}, {}, {}
for ln in open(os.path.join(os.path.dirname(__file__), 'names.txt'), encoding='utf-8'):
    c = ''
    if '#' in ln: ln, c = ln.split('#', 1)
    p = ln.split()
    if len(p) < 3: continue
    o = int(p[1], 16)
    if p[0] == 'c':
        CN[o] = p[2]; CC[o] = c.strip()
    else:
        DN[o] = p[2]; DS_[o] = int(p[3], 0) if len(p) > 3 else 2; DC[o] = c.strip()
DSEG = E[0x9b60:]
def dstr(v):
    if v in funcs or v in CN or (v > 0 and v < len(DSEG) and DSEG[v - 1] not in (0,)): return None
    if v < len(DSEG) and 32 <= DSEG[v] < 127 or (v < len(DSEG) and DSEG[v] in (10, 13)):
        m = re.match(rb'[ -~\r\n]{3,}\x00', DSEG[v:v + 200])
        if m: return m.group()[:-1].decode().replace('\r', '\\r').replace('\n', '\\n')
    return None
def dname(v):
    if v in DN: return DN[v]
    for o, n in DN.items():
        if o < v < o + DS_[o]: return '%s+%d' % (n, v - o)
    return None
def cname(v):
    return CN.get(v) or ('sub_%04X' % v if v in funcs else 'L_%04X' % v)

out = []
def emit(s): out.append(s)
a = ORG
cov = set()
for x, i in code.items(): cov.update(range(x, x + i.size))
while a < CEND:
    if a in funcs:
        emit('')
        emit(';' + '-' * 76)
        emit('%s:%s' % (cname(a), ('   ; ' + CC[a]) if CC.get(a) else ''))
    elif a in labels:
        emit('%s:' % cname(a))
    if a in code:
        ins = code[a]
        txt = '%s %s' % (ins.mnemonic, ins.op_str)
        cm = []
        op = ins.operands
        if ins.mnemonic in ('call',) or X86_GRP_JUMP in ins.groups:
            if op and op[0].type == X86_OP_IMM:
                t = op[0].imm & 0xffff
                txt = '%s %s' % (ins.mnemonic, cname(t))
        for o in op:
            if o.type == X86_OP_MEM and o.mem.base == 0 and o.mem.index == 0 and o.mem.segment == 0:
                d = o.mem.disp & 0xffff
                n = dname(d)
                if n: txt = txt.replace('[0x%x]' % d, '[%s]' % n)
                if ins.mnemonic == 'lea':
                    s = dstr(d)
                    if s: cm.append('"%s"' % s)
                    elif d in funcs: cm.append('-> %s' % cname(d))
        emit('    %04X  %-40s%s' % (a, txt, ('; ' + ', '.join(cm)) if cm else ''))
        if a in switches:
            vals, dflt, tg, end = switches[a]
            emit('          ; switch: %d cases' % len(vals))
            for v, t in zip(vals, tg):
                emit('          ;   case %d (0x%x) -> %s' % (v if v < 0x8000 else v - 0x10000, v, cname(t)))
            emit('          ;   default -> %s' % cname(dflt))
            a = end
            continue
        a += ins.size
    else:
        s = a
        while a < CEND and a not in code and a not in funcs and a not in labels: a += 1
        blk = E[s - ORG:a - ORG]
        if blk == b'\x90' * len(blk): emit('    %04X  nop' % s)
        else:
            for k in range(0, len(blk), 16):
                emit('    %04X  db %s' % (s + k, ','.join('%02X' % b for b in blk[k:k + 16])))
sys.stdout.reconfigure(encoding='utf-8')
print('\n'.join(l.rstrip() for l in out))
