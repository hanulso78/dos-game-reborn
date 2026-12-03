# Code scan: collects function entry points, instructions and inline jump tables (from the image.py image)
#   code[linear address] = capstone instruction (address = segment*16+offset relative to LOADSEG; all code is in segment 0000)
#   funcs[function linear address] = that function's CS
#
#   0F54 is a jump-table function of the form "call 0F54 / dw target, target, ...": it picks the AL-th word
#   of the table after the return address and rets there.  So what follows call 0F54 is a table, not code, and the
#   table runs up to the smallest target address (the first target's code follows the table).
import struct, os, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from capstone.x86 import *

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import image
from image import IMG, RELOC, ROOT, w16, GAME

md = Cs(CS_ARCH_X86, CS_MODE_16)
md.detail = True

DS = 0
CODE_RANGES = [(0, image.CEND), (0x8260, 0x82B3)]   # 0826:0000 = startup code (moves the data to 0998, then enters the runtime)
SWITCH_FN = -1
# functions with an inline argument: n bytes after the call are data (the callee skips them with pop si / lodsb cs:[si] / push si)
INLINE = {0x15B0 + 0x105D: 1}
# functions with an inline string (015B:3836 = print text): characters after the call, the last one has its top bit set
INLINE_STR = {0x15B0 + 0x3836}
# functions that do not return (END = 015B:11AB): what follows the call is not code
NORET = {0x15B0 + 0x11AB}


def in_code(a):
    return any(s <= a < e for s, e in CODE_RANGES)


def dis1(a):
    for i in md.disasm(bytes(IMG[a:a + 16]), a):
        return i
    return None


code = {}
iseg = {}
RETSITE = {}
funcs = {}
jtabs = {}                  # indirect jmp address -> [target linear ...]
ncalls = {}                 # indirect near call address -> [target linear ...]
swtabs = {}                 # call 0F54 address -> [target linear ...]
problems = []
pending = []
IND_SITES = []

MANUAL_J = {}
MANUAL_C = {}
ROOTS = []
LABELS = []                 # places reached by ret etc. (dispatch targets)


def parse_roots():
    p = os.path.join(HERE, 'roots.txt')
    if not os.path.exists(p):
        return
    for ln in open(p, encoding='utf-8'):
        ln = ln.split(';')[0].split()
        if not ln:
            continue
        s, o = [int(x, 16) for x in ln[1].split(':')]
        a = s * 16 + o
        if ln[0] == 'func':
            ROOTS.append((s, o))
        elif ln[0] == 'label':
            LABELS.append(a)
        elif ln[0] == 'jlist':
            MANUAL_J[a] = [s * 16 + int(x, 16) for x in ln[2:]]
        elif ln[0] == 'clist':
            MANUAL_C[a] = [s * 16 + int(x, 16) for x in ln[2:]]


parse_roots()


def add_func(seg, off, why=''):
    a = seg * 16 + off
    if not in_code(a):
        problems.append('func outside code %04x:%04x %s' % (seg, off, why))
        return
    if a not in funcs:
        funcs[a] = seg
        pending.append((a, seg))


def switch_table(a):
    """the table after call 0F54 (a)"""
    t0 = a + 3
    tg = []
    lo = 0x10000
    p = t0
    while p < lo and len(tg) < 64:
        v = w16(p)
        if not in_code(v) or v <= t0:
            break
        tg.append(v)
        lo = min(lo, v)
        p += 2
    return tg


def walk(start, seg):
    work = [start]
    while work:
        a = work.pop()
        while True:
            if a in code:
                break
            i = dis1(a)
            if i is None:
                problems.append('bad insn at %04x:%04x' % (seg, a - seg * 16))
                break
            code[a] = i
            iseg[a] = seg
            m = i.mnemonic
            nxt = a + i.size
            off = a - seg * 16
            if m == 'call' and i.operands[0].type == X86_OP_IMM:
                t = (i.operands[0].imm - seg * 16) & 0xffff
                add_func(seg, t, 'near call at %04x:%04x' % (seg, off))
                if seg * 16 + t in INLINE:
                    RETSITE[a] = nxt + INLINE[seg * 16 + t]
                    a = RETSITE[a]
                    continue
                if seg * 16 + t in INLINE_STR:
                    e = nxt
                    while not IMG[e] & 0x80:
                        e += 1
                    RETSITE[a] = e + 1
                    a = RETSITE[a]
                    continue
                if t == SWITCH_FN:
                    tg = switch_table(a)
                    swtabs[a] = tg
                    work.extend(tg)
                    break
            elif m == 'call':
                if a in MANUAL_C:
                    for t in MANUAL_C[a]:
                        add_func(seg, t - seg * 16, 'ncall list')
                    ncalls[a] = MANUAL_C[a]
                else:
                    IND_SITES.append(a)
            elif m == 'lcall' and i.operands[0].type == X86_OP_IMM and (a + 3) in RELOC:
                add_func(w16(a + 3), w16(a + 1), 'far call at %04x:%04x' % (seg, off))
                if w16(a + 3) * 16 + w16(a + 1) in NORET:
                    break
            elif m == 'lcall':
                IND_SITES.append(a)
            if m in ('ret', 'retf', 'iret', 'hlt'):
                break
            if m == 'int' and i.operands[0].imm in (0x19, 0x20):
                break
            if m == 'jmp' or m == 'ljmp':
                op = i.operands[0]
                if m == 'jmp' and op.type == X86_OP_IMM:
                    a = seg * 16 + ((op.imm - seg * 16) & 0xffff)
                    continue
                if m == 'ljmp' and op.type == X86_OP_IMM and (a + 3) in RELOC:
                    seg = w16(a + 3)
                    a = seg * 16 + w16(a + 1)
                    continue
                if a in MANUAL_J:
                    jtabs[a] = MANUAL_J[a]
                    work.extend(MANUAL_J[a])
                    break
                IND_SITES.append(a)
                break
            if m.startswith('j') or m.startswith('loop') or m == 'jcxz':
                work.append(seg * 16 + ((i.operands[0].imm - seg * 16) & 0xffff))
            a = nxt


# entry points (interrupt handlers and indirect flow targets come from _cover.txt: block heads collected by running the original with tools/explore.py)
add_func(image.GSEG_SYS, image.GH[10], 'entry')
for s, o in ROOTS:
    add_func(s, o, 'roots')
LABEL_ROOTS = set(LABELS)
for a_ in LABELS:
    pending.append((a_, 0))
_cv = os.path.join(HERE, '_cover.txt')
if os.path.exists(_cv):
    for ln in open(_cv).read().split():
        s_, o_ = [int(x, 16) for x in ln.split(':')]
        a_ = s_ * 16 + o_
        if in_code(a_):
            LABEL_ROOTS.add(a_)
            if a_ not in code:
                pending.append((a_, s_))

while pending:
    a, seg = pending.pop()
    walk(a, seg)

OVERLAPS = []
_prev = None
for _a in sorted(code):
    if _prev is not None and _prev + code[_prev].size > _a:
        OVERLAPS.append((_prev, _a))
    _prev = _a

if __name__ == '__main__':
    print('funcs', len(funcs), 'insns', len(code), 'switches', len(swtabs), 'indirect', len(IND_SITES))
    for a, t in sorted(swtabs.items()):
        print('switch %04x: %s' % (a, ' '.join('%04x' % x for x in t)))
    for a in IND_SITES:
        print('indirect %04x: %s %s' % (a, code[a].mnemonic, code[a].op_str))
    for x, y in OVERLAPS:
        print('overlap %04x / %04x' % (x, y))
    cov = set()
    for a, i in code.items():
        cov.update(range(a, a + i.size))
    for a, t in swtabs.items():
        cov.update(range(a + 3, a + 3 + 2 * len(t)))
    a = 0
    while a < image.CEND:
        if a not in cov:
            s = a
            while a < image.CEND and a not in cov:
                a += 1
            if a - s > 1:
                print('gap %04x-%04x (%d) %s' % (s, a, a - s, bytes(IMG[s:min(a, s + 20)]).hex()))
        else:
            a += 1
    seen = set()
    for p in problems:
        if p not in seen:
            print(p)
            seen.add(p)
