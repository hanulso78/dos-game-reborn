# Follow code flow (HHMACK.COM, offset 0100 based = CS:IP)
#   python tools/scan.py   -> function count, code bytes, indirect branches, uncovered ranges
#   - what follows a call to a non-returning function (one whose RET is unreachable) is not treated as code.
#   - tools/roots.txt : entry points found by hand (jump table targets)
import os, sys
from capstone import *
from capstone.x86 import *

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
COM = open(os.path.join(ROOT, 'HHMACK.COM'), 'rb').read()
IMG = bytes(0x100) + COM            # IMG[a] = CS:a
END = len(IMG)
md = Cs(CS_ARCH_X86, CS_MODE_16); md.detail = True

# indirect branch targets (address -> list of targets)
IND = {
    0x0BD4: [0x0BDB, 0x5FFB, 0x0CB6, 0x0D72],     # jmp [0bd9]  (tables 620b / 62b5)
    0x6268: [0x0BDB, 0x5FFB, 0x0CB6, 0x0D72],     # jmp [6daa]  (table 620b)
    0x0A1B: [0x09FA],                             # call bx (joystick calibration message)
    0x0A24: [0x09FF],
}
ISR = (0x0171, 0x01DF)          # keyboard interrupt handler + return to DOS (the platform C replaces them)

EXTRA = []
try:
    for ln in open(os.path.join(HERE, 'roots.txt')):
        ln = ln.split('#')[0].strip()
        if ln:
            EXTRA.append(int(ln.split()[0], 16))
except FileNotFoundError:
    pass

_cache = {}


def dis(a):
    if a not in _cache:
        _cache[a] = next(md.disasm(IMG[a:a + 16], a), None)
    return _cache[a]


def is_jump(i):
    return X86_GRP_JUMP in i.groups or i.mnemonic.startswith('loop') or i.mnemonic == 'jcxz'


def walk(roots, returns):
    """all instructions reachable from roots. returns = set of returning function entries"""
    code = {}; funcs = set(roots); labels = set(); indirect = []; calls = {}
    work = list(roots)
    while work:
        a = work.pop()
        while 0x100 <= a < END and a not in code:
            ins = dis(a)
            if ins is None:
                print('bad at %04x' % a, file=sys.stderr); break
            code[a] = ins
            op = ins.operands
            m = ins.mnemonic
            if m == 'call' and op[0].type == X86_OP_IMM:
                t = op[0].imm & 0xffff; funcs.add(t); work.append(t); calls[a] = t
                if t not in returns:
                    break
            elif m == 'call':
                indirect.append(a)
                for t in IND.get(a, []):
                    funcs.add(t); work.append(t)
            elif is_jump(ins) and op[0].type == X86_OP_IMM:
                t = op[0].imm & 0xffff; labels.add(t); work.append(t)
                if m == 'jmp': break
            elif m in ('jmp', 'ljmp'):
                indirect.append(a)
                for t in IND.get(a, []):
                    labels.add(t); work.append(t)
                break
            elif m in ('ret', 'retf', 'iret'):
                break
            a += ins.size
    return code, funcs, labels, indirect, calls


def reach_ret(entry, code, returns):
    """does a ret get reached from entry (stepping over returning calls)"""
    seen = set(); work = [entry]
    while work:
        a = work.pop()
        if a in seen or a not in code:
            continue
        seen.add(a)
        i = code[a]; m = i.mnemonic; op = i.operands
        if m == 'ret':
            return True
        if m in ('retf', 'iret'):
            continue
        if m == 'call' and op[0].type == X86_OP_IMM:
            if (op[0].imm & 0xffff) in returns:
                work.append(a + i.size)
            continue
        if m == 'call':
            work.append(a + i.size); continue
        if is_jump(i) and op[0].type == X86_OP_IMM:
            work.append(op[0].imm & 0xffff)
            if m != 'jmp':
                work.append(a + i.size)
            continue
        if m in ('jmp', 'ljmp'):
            work.extend(IND.get(a, [])); continue
        work.append(a + i.size)
    return False


roots = [0x100, 0x104] + EXTRA
# grow the set of returning functions to a fixed point
returns = set()
while True:
    code, funcs, labels, indirect, calls = walk(roots, returns)
    nr = {f for f in funcs if reach_ret(f, code, returns)}
    if nr == returns:
        break
    returns = nr
NORETURN = funcs - returns
# the ISR range is not translated
code = {a: i for a, i in code.items() if not (ISR[0] <= a < ISR[1])}
RETSITES = sorted(a + code[a].size for a in calls if calls[a] in returns) + \
           sorted(a + code[a].size for a in IND if a in code and code[a].mnemonic == 'call')

if __name__ == '__main__':
    cov = set()
    for a, i in code.items(): cov.update(range(a, a + i.size))
    gaps = []; a = 0x100
    while a < END:
        if a not in cov:
            s = a
            while a < END and a not in cov: a += 1
            gaps.append((s, a))
        else: a += 1
    print('funcs', len(funcs), 'code bytes', len(cov), 'max', hex(max(code)), 'noreturn',
          ' '.join('%04x' % f for f in sorted(NORETURN)))
    for a in sorted(set(indirect)):
        print('indirect %04x: %s %s' % (a, code[a].mnemonic, code[a].op_str))
    # overlapping instructions (misread spots)
    own = {}
    for a, i in sorted(code.items()):
        for k in range(i.size):
            if a + k in own:
                print('overlap %04x / %04x' % (own[a + k], a))
            own[a + k] = a
    if '-g' in sys.argv:
        for s, e in gaps:
            if s < max(code) + 0x200 and IMG[s:e] != b'\x90' * (e - s):
                print('gap %04x-%04x (%d) %s' % (s, e, e - s, IMG[s:min(e, s + 16)].hex()))
