# Recursive function discovery + call graph
import sys, struct, os
from capstone import *
E = open(os.path.join(os.path.dirname(__file__), '..', 'AV.EXE'), 'rb').read()
h = struct.unpack('<14H', E[:28]); B = E[h[4] * 16:]
md = Cs(CS_ARCH_X86, CS_MODE_16); md.detail = False
funcs = {}
todo = [0x1a5]
while todo:
    f = todo.pop()
    if f in funcs: continue
    seen = set(); work = [f]; calls = set(); end = f; ncall_ind = 0
    while work:
        a = work.pop()
        while a not in seen and a < len(B):
            ins = next(md.disasm(B[a:a+16], a), None)
            if ins is None: break
            seen.add(a); end = max(end, a + ins.size)
            m = ins.mnemonic; op = ins.op_str
            if m == 'call':
                if op.startswith('0x'): calls.add(int(op, 16))
                else: ncall_ind += 1
            if m.startswith('j') or m in ('loop','jcxz','loope','loopne'):
                if op.startswith('0x'):
                    work.append(int(op, 16))
                if m == 'jmp': break
            if m in ('ret', 'retf', 'iret'): break
            a += ins.size
    funcs[f] = (end, sorted(calls), ncall_ind)
    todo.extend(calls)
for f in sorted(funcs):
    e, c, n = funcs[f]
    print('%04X-%04X  %5d  ind=%d  -> %s' % (f, e, e - f, n, ' '.join('%04X' % x for x in c)))
