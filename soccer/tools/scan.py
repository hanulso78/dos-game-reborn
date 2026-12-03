# Code scan: collects function entries, instructions, switch jump tables (combined game + driver image, image.py)
#   code[linear] = capstone instruction (address = segment*16+offset, relative to LOADSEG)
#   funcs[function linear] = that function's CS (segment value relative to LOADSEG)
import struct, os, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from capstone.x86 import *

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import image
from image import IMG, RELOC, ROOT, w16, GAME

md = Cs(CS_ARCH_X86, CS_MODE_16)
md.detail = True

# code areas (linear, relative to LOADSEG): calls leaving them are logged as problems
DS = image.GSEG_DATA
CODE_RANGES = [(image.GSEG_CODE * 16, image.GSEG_SYS * 16 + 0x2000),
               (image.DRVREL * 16, image.DRVREL * 16 + len(image.DIMG))]


def in_code(a):
    return any(s <= a < e for s, e in CODE_RANGES)


def dis1(a):
    for i in md.disasm(bytes(IMG[a:a + 16]), a):
        return i
    return None


code = {}
iseg = {}
# functions followed by argument bytes after the call (linear -> byte count): driver function 5 (text output, 4-byte far pointer)
INLINE = {image.GSEG_SYS * 16 + 0x0D40 + 5 * 5: 4}
RETSITE = {}                # call address -> return address (arguments skipped)
funcs = {}
jtabs = {}                  # indirect jmp address -> [target linear ...]
ncalls = {}                 # indirect near call address -> [target linear ...]
problems = []
pending = []

# hints given by hand (tools/roots_<game>.txt): function entries, indirect jump/call targets
#   func SSSS:OOOO           function entry
#   jtab SSSS:OOOO n TAB     jmp [reg+TAB] at SSSS:OOOO (DS table, n entries)
#   jlist SSSS:OOOO T1 T2..  indirect jmp targets (offsets in the same segment)
#   clist SSSS:OOOO T1 T2..  indirect near call targets
MANUAL_J = {}
MANUAL_C = {}
ROOTS = []


def parse_roots():
    for fn in ('roots.txt', 'roots_%s.txt' % GAME):
        p = os.path.join(HERE, fn)
        if not os.path.exists(p):
            continue
        for ln in open(p, encoding='utf-8'):
            ln = ln.split(';')[0].split()
            if not ln:
                continue
            s, o = [int(x, 16) for x in ln[1].split(':')]
            a = s * 16 + o
            if ln[0] == 'func':
                ROOTS.append((s, o))
            elif ln[0] == 'jlist':
                MANUAL_J[a] = [s * 16 + int(x, 16) for x in ln[2:]]
            elif ln[0] == 'clist':
                MANUAL_C[a] = [s * 16 + int(x, 16) for x in ln[2:]]
            elif ln[0] == 'jtab':
                n = int(ln[2], 0)
                tab = int(ln[3], 16)
                tseg = int(ln[4], 16) if len(ln) > 4 else DS
                MANUAL_J[a] = [s * 16 + w16(tseg * 16 + tab + 2 * k) for k in range(n)]
            elif ln[0] == 'ctab':
                n = int(ln[2], 0)
                tab = int(ln[3], 16)
                tseg = int(ln[4], 16) if len(ln) > 4 else DS
                MANUAL_C[a] = [s * 16 + w16(tseg * 16 + tab + 2 * k) for k in range(n)]


parse_roots()


def add_func(seg, off, why=''):
    a = seg * 16 + off
    if not in_code(a):
        problems.append('func outside code %04x:%04x %s' % (seg, off, why))
        return
    if a not in funcs:
        funcs[a] = seg
        pending.append((a, seg))


def walk(start, seg):
    work = [start]
    while work:
        a = work.pop()
        while True:
            if a in code:
                if iseg[a] != seg:
                    problems.append('code at %05x seen with two segs %04x %04x' % (a, iseg[a], seg))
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
            if m == 'lcall' and i.operands[0].type == X86_OP_IMM:
                o = w16(a + 1)
                s = w16(a + 3)
                if (a + 3) in RELOC:
                    add_func(s, o, 'lcall at %04x:%04x' % (seg, off))
                else:
                    problems.append('lcall without reloc at %04x:%04x' % (seg, off))
                k = INLINE.get(s * 16 + o, 0)
                if k:
                    RETSITE[a] = nxt + k
                    nxt += k
            elif m == 'call' and i.operands[0].type == X86_OP_IMM:
                t = (i.operands[0].imm - seg * 16) & 0xffff
                add_func(seg, t, 'near call at %04x:%04x' % (seg, off))
                k = INLINE.get(seg * 16 + t, 0)
                if k:
                    RETSITE[a] = nxt + k
                    nxt += k
            elif m == 'call':
                if a in MANUAL_C:
                    for t in MANUAL_C[a]:
                        add_func(seg, t - seg * 16, 'ncall list')
                    ncalls[a] = MANUAL_C[a]
                else:
                    IND_SITES.append(a)
            elif m == 'lcall':
                IND_SITES.append(a)
            if m in ('ret', 'retf', 'iret', 'hlt'):
                break
            if m == 'jmp' or m == 'ljmp':
                op = i.operands[0]
                if m == 'jmp' and op.type == X86_OP_IMM:
                    a = seg * 16 + ((op.imm - seg * 16) & 0xffff)
                    continue
                if m == 'ljmp' and op.type == X86_OP_IMM:
                    if (a + 3) in RELOC:
                        add_func(w16(a + 3), w16(a + 1), 'ljmp at %04x:%04x' % (seg, off))
                    else:
                        problems.append('ljmp without reloc at %04x:%04x' % (seg, off))
                    break
                if a in MANUAL_J:
                    jtabs[a] = MANUAL_J[a]
                    work.extend(MANUAL_J[a])
                    break
                IND_SITES.append(a)
                break
            if m.startswith('j') or m.startswith('loop') or m == 'jcxz':
                work.append(seg * 16 + ((i.operands[0].imm - seg * 16) & 0xffff))
            a = nxt


# entry point
add_func(image.GSEG_SYS, image.GH[10], 'entry')
for s, o in ROOTS:
    add_func(s, o, 'roots')
# block starts actually executed in the emulator (tools/cover.py): indirect branch targets (used only as labels)
LABEL_ROOTS = set()
_cv = os.path.join(HERE, '_cover_%s.txt' % GAME)
if os.path.exists(_cv):
    for ln in open(_cv).read().split():
        s_, o_ = [int(x, 16) for x in ln.split(':')]
        a_ = s_ * 16 + o_
        LABEL_ROOTS.add(a_)
        if a_ not in code and in_code(a_):
            pending.append((a_, s_))
IND_SITES = []          # indirect branches with unknown target lists (go through the full dispatch)
# the 32 driver APIs (entered through the jump table, but some overlap, so all of them)
for s, o in image.DRV_API:
    add_func(s, o, 'drv api')

while pending:
    a, seg = pending.pop()
    walk(a, seg)

# places where instructions overlap (data read as code, or two flows with different alignment)
OVERLAPS = []
_prev = None
for _a in sorted(code):
    if _prev is not None and _prev + code[_prev].size > _a:
        OVERLAPS.append((_prev, _a))
    _prev = _a

if __name__ == '__main__':
    print('funcs', len(funcs), 'insns', len(code), 'jtabs', len(jtabs), 'indirect', len(IND_SITES))
    for x, y in OVERLAPS:
        print('overlap %04x:%04x / %04x:%04x' % (iseg[x], x - iseg[x] * 16, iseg[y], y - iseg[y] * 16))
    seen = set()
    for p in problems:
        if p not in seen:
            print(p)
            seen.add(p)
