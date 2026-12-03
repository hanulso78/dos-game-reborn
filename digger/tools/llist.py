# Loader disassembly listing:  python tools/llist.py > loader.asm
# Labels in tools/lnames.txt: "c SEG:OFF name # description"
import sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from lscan import *

NAMES, CMT = {}, {}
NF = os.path.join(HERE, 'lnames.txt')
if os.path.exists(NF):
    for ln in open(NF, encoding='utf-8'):
        c = ''
        if '#' in ln:
            ln, c = ln.split('#', 1)
        p = ln.split()
        if len(p) >= 3 and p[0] == 'c':
            s, o = p[1].split(':')
            a = int(s, 16) * 16 + int(o, 16)
            NAMES[a] = p[2]
            CMT[a] = c.strip()


def fname(seg, off):
    a = seg * 16 + off
    return NAMES.get(a) or 'f_%04X_%04X' % (seg, off)


def cstr(seg, off, n=60):
    a = seg * 16 + off
    if a >= len(B):
        return None
    m = re.match(rb'[ -~\r\n\t\x80-\xff]{2,}\x00', B[a:a + 300])
    if m and (a == 0 or B[a - 1] == 0 or True):
        s = m.group()[:-1]
        if sum(32 <= c < 127 for c in s) >= len(s) * 0.8:
            return s[:n].decode('cp437').replace('\n', '\\n').replace('\r', '\\r')
    return None


def main():
    out = []
    emit = out.append
    addrs = sorted(code)
    fs = sorted(funcs)
    ds = None
    last_imm = None
    prev_end = None
    for a in addrs:
        seg, ins = code[a]
        if a in funcs:
            emit('')
            emit(';' + '-' * 76)
            emit('%s:   ; %04X:%04X %s' % (fname(seg, ins.address), seg, ins.address, CMT.get(a, '')))
            ds = None
        elif a in labels:
            emit('L_%04X_%04X:' % (seg, ins.address))
        elif prev_end is not None and a != prev_end:
            emit('    ; ...')
        prev_end = a + ins.size
        txt = '%s %s' % (ins.mnemonic, ins.op_str)
        cm = []
        op = ins.operands
        if ins.mnemonic == 'lcall' and len(op) == 2:
            txt = 'lcall %s' % fname(op[0].imm & 0xffff, op[1].imm & 0xffff)
        elif ins.mnemonic == 'call' and op and op[0].type == X86_OP_IMM:
            txt = 'call %s' % fname(seg, op[0].imm & 0xffff)
        elif X86_GRP_JUMP in ins.groups and op and op[0].type == X86_OP_IMM:
            txt = '%s L_%04X_%04X' % (ins.mnemonic, seg, op[0].imm & 0xffff)
        if ins.mnemonic == 'mov' and op[0].type == X86_OP_REG and op[1].type == X86_OP_IMM:
            v = op[1].imm & 0xffff
            if (a + 1) in RELOC or (a + 2) in RELOC:
                last_imm = v
                cm.append('seg')
            elif ds is not None:
                s = cstr(ds, v)
                if s and v > 0x10:
                    cm.append('"%s"' % s)
        if ins.mnemonic == 'mov' and ins.op_str in ('ds, ax', 'ds, bp') and last_imm is not None:
            ds = last_imm
        for o in op:
            if o.type == X86_OP_MEM and o.mem.base == 0 and o.mem.index == 0 and ds is not None and not o.mem.segment:
                pass
        if a in jtabs:
            s2, tab, n, tg = jtabs[a]
            cm.append('switch %d: %s' % (n, ' '.join('%04X' % t for t in tg)))
        emit('    %04X:%04X  %-40s%s' % (seg, ins.address, txt, ('; ' + ', '.join(cm)) if cm else ''))
    sys.stdout.reconfigure(encoding='utf-8')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
