# Helper tool that translates original Digger code (unoptimized 16-bit C compiler) into rough C (modified from sopwith c86dec.py)
#   python tools/gdec.py [function-address ...]  > raw.c
#   This compiler's frame: push bp / sub sp,N / mov bp,sp  -> locals [bp+0..N-1], args [bp+N+4..]
#   Argument cleanup after a call is mov sp,bp (the count is known from the number of pushes)
# The output is "for reading" C mixed with gotos.  A person reads it and rewrites it as structured C.
#   args [bp+4],[bp+6].. -> a0,a1..     locals [bp-N] -> lN (hex)
#   globals [xxxx] -> name from names.txt or g_XXXX
#   E->_NN  : word at +NN from where E points,  E->bNN : byte
import sys, os, re
sys.path.insert(0, os.path.dirname(__file__))
from gscan import *

CN, DN, DS_, FN = {}, {}, {}, {}
for ln in (open(os.path.join(os.path.dirname(__file__), 'gnames.txt'), encoding='utf-8') if os.path.exists(os.path.join(os.path.dirname(__file__), 'gnames.txt')) else []):
    if '#' in ln: ln = ln.split('#', 1)[0]
    p = ln.split()
    if len(p) < 3: continue
    o = int(p[1], 16)
    if p[0] == 'c': CN[o] = p[2]
    elif p[0] == 'd': DN[o] = p[2]; DS_[o] = int(p[3], 0) if len(p) > 3 else 2
    elif p[0] == 'f': FN[o] = p[2]
DSEG = G[DBASE:]
switches = {}
SWITCH = -1

def dstr(v):
    if v in funcs or v in CN: return None
    if v > 0 and v < len(DSEG) and DSEG[v - 1] != 0: return None
    if v < len(DSEG):
        m = re.match(rb'[ -~\r\n]{2,}\x00', DSEG[v:v + 300])
        if m:
            return '"' + m.group()[:-1].decode().replace('\\', '\\\\').replace('"', '\\"').replace('\r', '\\r').replace('\n', '\\n') + '"'
    return None

def gname(v):
    if v in DN: return DN[v]
    for o, n in DN.items():
        if o < v < o + DS_[o]: return '%s[+%d]' % (n, v - o)
    return 'g_%04X' % v

def fname(v):
    return CN.get(v) or ('sub_%04X' % v)

sorted_funcs = sorted(funcs)

REG16 = ['ax', 'bx', 'cx', 'dx', 'si', 'di', 'es']
R8 = {'al': ('ax', 0), 'ah': ('ax', 8), 'bl': ('bx', 0), 'bh': ('bx', 8),
      'cl': ('cx', 0), 'ch': ('cx', 8), 'dl': ('dx', 0), 'dh': ('dx', 8)}

def isconst(e):
    return re.fullmatch(r'-?(0x[0-9a-fA-F]+|\d+)', e) is not None
def cval(e): return int(e, 0)
def paren(e):
    if re.fullmatch(r'[\w\.\->\[\]&*]+', e) or isconst(e) or (e.startswith('(') and e.endswith(')') and balanced(e[1:-1])): return e
    return '(' + e + ')'
def balanced(s):
    d = 0
    for c in s:
        if c == '(': d += 1
        elif c == ')':
            d -= 1
            if d < 0: return False
    return d == 0
def hexs(v):
    v &= 0xffff
    if v >= 0x8000: return str(v - 0x10000)
    return str(v) if v < 10 else '0x%x' % v

class Func:
    def __init__(self, start):
        self.start = start
        k = sorted_funcs.index(start)
        self.end = sorted_funcs[k + 1] if k + 1 < len(sorted_funcs) else CEND
        self.ins = [code[a] for a in sorted(code) if start <= a < self.end]
        self.addrs = [i.address for i in self.ins]
        self.nargs = 0
        self.out = []
        self.frame = None
        i0 = self.ins
        if len(i0) >= 3 and i0[0].mnemonic == 'push' and i0[0].op_str == 'bp':
            if i0[1].mnemonic == 'sub' and i0[1].op_str.startswith('sp,') and i0[2].op_str == 'bp, sp':
                self.frame = i0[1].operands[1].imm
            elif i0[1].op_str == 'bp, sp':
                self.frame = 0

def opstr(fn, o, ins, st, size=None):
    """Operand as a C expression"""
    if o.type == X86_OP_REG:
        r = ins.reg_name(o.reg)
        if r in R8:
            base, sh = R8[r]
            e = st.get(base, base)
            if isconst(e):
                return hexs((cval(e) >> sh) & 0xff)
            return '%s' % r if e == base else ('LO(%s)' % e if sh == 0 else 'HI(%s)' % e)
        if r == 'bp': return 'BP'
        if r == 'sp': return 'SP'
        return st.get(r, r)
    if o.type == X86_OP_IMM:
        return hexs(o.imm)
    if o.type == X86_OP_MEM:
        return memstr(fn, o, ins, st)
    return '?'

def memstr(fn, o, ins, st, addr_only=False):
    m = o.mem
    base = ins.reg_name(m.base) if m.base else None
    idx = ins.reg_name(m.index) if m.index else None
    seg = ins.reg_name(m.segment) if m.segment else None
    disp = m.disp
    byte = o.size == 1
    if base == 'bp' and idx is None and fn.frame is not None:
        if disp >= fn.frame + 4:
            n = (disp - fn.frame - 4) // 2
            fn.nargs = max(fn.nargs, n + 1)
            v = 'a%d' % n + ('' if (disp - fn.frame) % 2 == 0 else '_hi')
        elif disp >= fn.frame:
            v = 'BPSAVE%d' % (disp - fn.frame)
        else:
            v = 'l%x' % disp
        if addr_only: return '&' + v
        return ('LOB(%s)' % v) if byte else v
    if base == 'bp' and idx:
        v = '(%s + BPOFF(%d))' % (st.get(idx, idx), disp)
        return v if addr_only else ('*' + v)
    if base is None and idx is None:
        d = disp & 0xffff
        if seg == 'cs':
            v = 'CS_%04X' % d
        elif seg == 'es':
            v = 'ES:%s' % hexs(d)
        else:
            v = gname(d)
        if addr_only: return '&' + v
        return ('BYTE(%s)' % v) if byte else v
    # pointer + displacement
    parts = []
    if base: parts.append(st.get(base, base))
    if idx: parts.append(st.get(idx, idx))
    pe = ' + '.join(paren(p) for p in parts)
    segp = '' if not seg or seg == 'ds' else seg + ':'
    if addr_only:
        return pe + (' + ' + hexs(disp) if disp else '')
    if len(parts) == 1 and not segp:
        mm = re.fullmatch(r'&(\w+) \+ \((.*) << 1\)', parts[0])
        if mm and not byte and disp % 2 == 0 and balanced(mm.group(2)):
            return '%s[%s]' % (mm.group(1), mm.group(2) + ('' if not disp else ' + %d' % (disp // 2)))
        mm = re.fullmatch(r'&(\w+) \+ (.*)', parts[0])
        if mm and byte and balanced(mm.group(2)):
            return '%s[%s]' % (mm.group(1), mm.group(2) + ('' if not disp else ' + %d' % disp))
        mm = re.fullmatch(r'&(\w+)', parts[0])
        if mm and not byte and disp % 2 == 0 and disp < 0x100:
            return '%s[%d]' % (mm.group(1), disp // 2)
        p = paren(parts[0])
        if byte:
            return '%s->b%02X' % (p, disp & 0xffff) if disp else '*(char*)%s' % p
        if disp in FN: return '%s->%s' % (p, FN[disp])
        return '%s->_%02X' % (p, disp & 0xffff) if disp else '*%s' % p
    e = pe + (' + ' + hexs(disp) if disp else '')
    return '%s%s[%s]' % (segp, 'BYTE' if byte else 'WORD', e)

R16SET = ('ax', 'bx', 'cx', 'dx', 'si', 'di')
def r16(name):
    if name in R8: return R8[name][0]
    if name in ('eax', 'ax'): return 'ax'
    return name if name in R16SET else None

def liveness(fn):
    idx = {a: j for j, a in enumerate(fn.addrs)}
    n = len(fn.ins)
    use = []; dfn = []; succ = []
    for j, i in enumerate(fn.ins):
        a = i.address; mn = i.mnemonic; ops = i.operands
        u = set(); d = set()
        if mn == 'call':
            if ops[0].type != X86_OP_IMM:
                rr, ww = i.regs_access()
                u = {r16(i.reg_name(x)) for x in rr} - {None}
            d = set(R16SET)
            if a in switches:
                sw = switches[a]
                succ.append([idx[t] for t in sw[2] + [sw[1]] if t in idx]); use.append(u); dfn.append(d); continue
        elif mn == 'ret':
            u = {'ax', 'dx'}
        elif a in jtabs:
            j = jtabs[a]
            tg = list(j[4]) + ([j[3]] if j[3] else [])
            succ.append([idx[t] for t in tg if t in idx]); use.append({'ax', 'si'}); dfn.append(set()); continue
        else:
            try:
                rr, ww = i.regs_access()
            except Exception:
                rr, ww = [], []
            u = {r16(i.reg_name(x)) for x in rr} - {None}
            d = {r16(i.reg_name(x)) for x in ww} - {None}
            # writing an 8-bit register preserves the other half, so it also counts as a read
            for x in ww:
                if i.reg_name(x) in R8: u.add(R8[i.reg_name(x)][0])
            if mn in ('xor', 'sub') and len(ops) == 2 and ops[0].type == X86_OP_REG and ops[1].type == X86_OP_REG and ops[0].reg == ops[1].reg and i.reg_name(ops[0].reg) not in R8:
                u.discard(r16(i.reg_name(ops[0].reg)))
        sc = []
        if X86_GRP_JUMP in i.groups:
            if ops and ops[0].type == X86_OP_IMM and (ops[0].imm & 0xffff) in idx:
                sc.append(idx[ops[0].imm & 0xffff])
            if mn != 'jmp' and j + 1 < n: sc.append(j + 1)
        elif mn in ('ret', 'retf', 'iret'):
            pass
        elif j + 1 < n:
            sc.append(j + 1)
        use.append(u); dfn.append(d); succ.append(sc)
    lin = [set() for _ in range(n)]; lout = [set() for _ in range(n)]
    ch = True
    while ch:
        ch = False
        for j in range(n - 1, -1, -1):
            o = set()
            for t in succ[j]: o |= lin[t]
            nl = use[j] | (o - dfn[j])
            if o != lout[j] or nl != lin[j]:
                lout[j] = o; lin[j] = nl; ch = True
    return lin, lout

def decompile(start):
    fn = Func(start)
    LIN, LOUT = liveness(fn)
    labs = set()
    for i in fn.ins:
        if (X86_GRP_JUMP in i.groups) and i.operands and i.operands[0].type == X86_OP_IMM:
            labs.add(i.operands[0].imm & 0xffff)
        if i.address in jtabs:
            j = jtabs[i.address]
            labs.update(j[4])
            if j[3]: labs.add(j[3])
    out = fn.out
    st = {}          # register -> expression
    stack = []       # pushed expressions
    flags = None     # (kind, a, b)
    def setreg(r, e):
        st[r] = e
    def flush_all(live=None):
        # block end: spill live registers holding expressions into variables
        for r in list(st):
            e = st[r]
            if e != r and (live is None or r in live):
                out.append('    %s = %s;' % (r, e))
        st.clear()
    def kill_mem():
        # before a memory write: spill registers whose expressions read memory into variables
        for r in list(st):
            e = st[r]
            if e != r and not isconst(e) and not e.startswith('&') and not re.fullmatch(r'a\d+|l[0-9a-f]+', e) is None:
                pass
        live = LOUT[k]
        for r in list(st):
            e = st[r]
            if e == r or isconst(e) or e.startswith('&') or e.startswith('"'): continue
            if r not in live: continue
            out.append('    %s = %s;' % (r, e)); st[r] = r
    def jcc_cond(mn):
        if mn == 'jcxz': return 'cx == 0'
        if flags is None: return '?%s' % mn
        kind, a, b = flags
        if kind == 'cmp':
            ops = {'je': '==', 'jne': '!=', 'jl': '<', 'jge': '>=', 'jg': '>', 'jle': '<=',
                   'jb': '<u', 'jae': '>=u', 'ja': '>u', 'jbe': '<=u'}
            op = ops.get(mn)
            if op is None: return '?%s(%s,%s)' % (mn, a, b)
            if op.endswith('u'):
                return '(unsigned)%s %s (unsigned)%s' % (paren(a), op[:-1], paren(b))
            return '%s %s %s' % (paren(a), op, paren(b))
        if kind == 'test':
            e = '%s & %s' % (paren(a), paren(b)) if a != b else a
            pa = paren(a)
            if mn == 'je': return '!(%s)' % e if a != b else '%s == 0' % pa
            if mn == 'jne': return '%s' % e if a != b else '%s != 0' % pa
            if mn == 'jl' or mn == 'js': return '%s < 0' % pa
            if mn == 'jge' or mn == 'jns': return '%s >= 0' % pa
            if mn == 'jg': return '%s > 0' % pa
            if mn == 'jle': return '%s <= 0' % pa
            return '?%s(%s)' % (mn, e)
        if kind == 'res':
            if mn == 'je': return '(%s) == 0' % a
            if mn == 'jne': return '(%s) != 0' % a
            if mn in ('jl', 'js'): return '(%s) < 0' % a
            if mn in ('jge', 'jns'): return '(%s) >= 0' % a
            if mn == 'jg': return '(%s) > 0' % a
            if mn == 'jle': return '(%s) <= 0' % a
            return '?%s(%s)' % (mn, a)
        return '?'
    n = len(fn.ins)
    k = 0
    skip = [0]
    while k < n:
        if skip[0]:
            skip[0] = 0; k += 1; continue
        i = fn.ins[k]
        a = i.address
        if a in labs:
            flush_all(LIN[k]); flags = None
            out.append('L_%04X:' % a)
        mn = i.mnemonic
        ops = i.operands
        cm = ''
        def O(j, s=None): return opstr(fn, ops[j], i, st)
        def dst_is_reg(j): return ops[j].type == X86_OP_REG
        def write(j, e):
            o = ops[j]
            if o.type == X86_OP_REG:
                r = i.reg_name(o.reg)
                if r in R8 and not isconst(e) and k + 1 < n:
                    nx = fn.ins[k + 1]
                    base, sh = R8[r]
                    if sh == 0 and ((nx.mnemonic == 'and' and nx.op_str == base + ', 0xff') or
                                    (nx.mnemonic == 'xor' and nx.op_str == base[0] + 'h, ' + base[0] + 'h') or
                                    (nx.mnemonic == 'mov' and nx.op_str == base[0] + 'h, 0')):
                        st[base] = '(uint8_t)%s' % paren(e); skip[0] = 1; return
                    if sh == 0 and base == 'ax' and nx.mnemonic == 'cwde':
                        st[base] = '(int8_t)%s' % paren(e); skip[0] = 1; return
                if r in R8:
                    base, sh = R8[r]
                    cur = st.get(base, base)
                    if isconst(cur) and isconst(e):
                        v = cval(cur) & 0xffff
                        v = (v & ~(0xff << sh)) | ((cval(e) & 0xff) << sh)
                        st[base] = hexs(v)
                    else:
                        if cur != base: out.append('    %s = %s;' % (base, cur))
                        out.append('    %s = %s;' % (r, e)); st[base] = base
                    return
                if r in ('sp',):
                    out.append('    SP = %s;' % e); return
                st[r] = e
            else:
                d = memstr(fn, o, i, st)
                kill_mem()
                d = memstr(fn, o, i, st)
                out.append('    %s = %s;' % (d, e))
        # prologue/epilogue omitted
        if a == fn.start and mn == 'push' and ops[0].type == X86_OP_REG and i.reg_name(ops[0].reg) == 'bp':
            k += 1; continue
        if mn == 'mov' and i.op_str == 'bp, sp': k += 1; continue
        if k == 1 and mn == 'sub' and i.op_str.startswith('sp,') and fn.frame:
            out.append('    /* locals %d bytes */' % ops[1].imm); k += 1; continue
        if mn == 'mov' and i.op_str == 'sp, bp': k += 1; stack.clear(); continue
        if mn == 'add' and i.op_str.startswith('sp,') and fn.frame and k + 2 < n and fn.ins[k + 1].op_str == 'bp' and fn.ins[k + 2].mnemonic == 'ret': k += 1; continue
        if mn == 'pop' and i.op_str == 'bp' and k + 1 < n and fn.ins[k + 1].mnemonic == 'ret': k += 1; continue
        if a in jtabs:
            j = jtabs[a]
            flush_all(LIN[k])
            if j[0] == 'v':
                out.append('    switch (ax) {   /* value table */')
                for v, t in zip(j[2], j[4]):
                    out.append('    case %s: goto L_%04X;' % (hexs(v), t))
                out.append('    default: goto L_%04X;' % j[3])
            else:
                tab, lo, nn, d, tg = j
                out.append('    switch (si) {   /* si = (value - %d) * 2 */' % lo)
                for kk, t in enumerate(tg):
                    out.append('    case %d: goto L_%04X;' % (lo + kk, t))
                out.append('    default: goto L_%04X;' % d if d else '    }')
            out.append('    }')
            st.clear(); flags = None; k += 1; continue
        if mn == 'mov':
            src = O(1)
            write(0, src)
        elif mn == 'lea':
            e = memstr(fn, ops[1], i, st, addr_only=True)
            m = ops[1].mem
            if not m.base and not m.index:
                d = m.disp & 0xffff
                s = dstr(d)
                if d in funcs or d in CN: e = fname(d)
                elif s: e = s
            write(0, e)
        elif mn in ('add', 'sub', 'and', 'or', 'xor', 'adc', 'sbb'):
            x = O(0); y = O(1)
            if mn in ('or', 'and') and ops[0].type == X86_OP_REG and ops[1].type == X86_OP_REG and ops[0].reg == ops[1].reg:
                flags = ('test', x, x)
            elif mn == 'xor' and ops[0].type == X86_OP_REG and ops[1].type == X86_OP_REG and ops[0].reg == ops[1].reg:
                write(0, '0'); flags = ('res', '0', None)
            else:
                opc = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^', 'adc': '+CARRY+', 'sbb': '-BORROW-'}[mn]
                if isconst(x) and isconst(y) and mn in ('add', 'sub', 'and', 'or', 'xor'):
                    v = eval('%d %s %d' % (cval(x), opc, cval(y))) & 0xffff
                    e = hexs(v)
                else:
                    e = '%s %s %s' % (paren(x), opc, paren(y))
                if ops[0].type == X86_OP_MEM:
                    d = memstr(fn, ops[0], i, st)
                    kill_mem(); d = memstr(fn, ops[0], i, st)
                    out.append('    %s %s= %s;' % (d, opc if len(opc) == 1 else '?', y))
                    flags = ('res', d, None)
                else:
                    write(0, e)
                    flags = ('res', O(0) if ops[0].type == X86_OP_REG else e, None)
        elif mn in ('inc', 'dec'):
            if ops[0].type == X86_OP_MEM:
                d = memstr(fn, ops[0], i, st)
                kill_mem(); d = memstr(fn, ops[0], i, st)
                out.append('    %s%s;' % (('(%s)' % d) if d.startswith('*') else d, '++' if mn == 'inc' else '--'))
                flags = ('res', d, None)
            else:
                x = O(0)
                e = hexs(cval(x) + (1 if mn == 'inc' else -1)) if isconst(x) else '%s %s 1' % (paren(x), '+' if mn == 'inc' else '-')
                write(0, e); flags = ('res', e, None)
        elif mn in ('neg', 'not'):
            x = O(0)
            e = ('-' if mn == 'neg' else '~') + paren(x)
            if ops[0].type == X86_OP_MEM:
                kill_mem(); out.append('    %s = %s;' % (x, e))
            else: write(0, e)
            flags = ('res', e, None)
        elif mn in ('shl', 'sal', 'shr', 'sar', 'rol', 'ror', 'rcl', 'rcr'):
            x = O(0); y = O(1)
            opc = {'shl': '<<', 'sal': '<<', 'shr': '>>u', 'sar': '>>', 'rol': 'ROL', 'ror': 'ROR', 'rcl': 'RCL', 'rcr': 'RCR'}[mn]
            if opc == '<<' and y == '1' and re.fullmatch(r'\(?(.*) << (\d+)\)?', x):
                mm = re.fullmatch(r'\((.*) << (\d+)\)', x) or re.fullmatch(r'(.*) << (\d+)', x)
                e = '%s << %d' % (mm.group(1), int(mm.group(2)) + 1)
            elif opc == '>>u':
                e = '(unsigned)%s >> %s' % (paren(x), y)
            else:
                e = '%s %s %s' % (paren(x), opc, y)
            if ops[0].type == X86_OP_MEM:
                kill_mem(); out.append('    %s = %s;' % (x, e))
            else: write(0, e)
            flags = ('res', e, None)
        elif mn == 'cmp':
            flags = ('cmp', O(0), O(1))
        elif mn == 'test':
            flags = ('test', O(0), O(1))
        elif mn == 'push':
            x = O(0)
            if ops[0].type == X86_OP_REG and x == i.reg_name(ops[0].reg) and x in REG16:
                pass
            stack.append(x)
        elif mn == 'pop':
            r = i.reg_name(ops[0].reg) if ops[0].type == X86_OP_REG else None
            e = stack.pop() if stack else 'POP()'
            if r: st[r] = e
            else: out.append('    %s = %s;' % (O(0), e))
        elif mn == 'call':
            if ops[0].type == X86_OP_IMM and (ops[0].imm & 0xffff) == SWITCH:
                vals, dflt, tg, end = switches[a]
                sv = stack.pop() if stack else '?'
                out.append('    switch (%s) {' % sv)
                for v, t in zip(vals, tg):
                    out.append('    case %s: goto L_%04X;' % (hexs(v), t))
                out.append('    default: goto L_%04X;' % dflt)
                out.append('    }')
                st.clear(); flags = None
                k += 1; continue
            if ops[0].type == X86_OP_IMM:
                t = ops[0].imm & 0xffff
                fe = fname(t)
            else:
                fe = '(*%s)' % O(0)
            # argument count: from the following add sp, N  or mov sp, bp (then everything pushed)
            nb = 0
            if k + 1 < n and fn.ins[k + 1].mnemonic == 'add' and fn.ins[k + 1].op_str.startswith('sp,'):
                nb = fn.ins[k + 1].operands[1].imm
            elif k + 1 < n and fn.ins[k + 1].op_str == 'sp, bp':
                nb = 2 * len(stack)
            na = nb // 2
            args = []
            for _ in range(na):
                args.append(stack.pop() if stack else '?')
            # is the result used?
            j = k + 1 + (1 if nb else 0)
            uses = False
            if j < n:
                nx = fn.ins[j]
                s = nx.op_str
                if nx.mnemonic in ('mov', 'push', 'or', 'cmp', 'test', 'add', 'sub', 'and', 'xor') and re.search(r'\b(ax|al)\b', s) and not re.match(r'(ax|al),', s):
                    uses = True
                if nx.mnemonic in ('or', 'cmp', 'test', 'and') and re.match(r'(ax|al)\b', s): uses = True
                if nx.mnemonic in ('cwde', 'cdq', 'neg', 'not', 'xchg', 'shl', 'shr', 'sar', 'imul', 'idiv', 'mul', 'div'): uses = True
            kkk = k + (1 if nb else 0)
            uses = 'ax' in LOUT[kkk]
            kill_mem()
            ce = '%s(%s)' % (fe, ', '.join(args))
            for r in ('ax', 'bx', 'cx', 'dx', 'si', 'di'):
                if st.get(r, r) != r and r != 'si' and r != 'di': pass
            st.clear()
            if uses:
                fn.ntmp = getattr(fn, 'ntmp', 0) + 1
                tv = 'r%d' % fn.ntmp
                out.append('    %s = %s;' % (tv, ce))
                st['ax'] = tv
            else:
                out.append('    %s;' % ce)
            flags = None
            k += 1
            if nb: k += 1
            continue
        elif mn == 'cwde':   # cbw in 16-bit mode
            st['ax'] = '(int)(char)%s' % paren(st.get('ax', 'ax') if True else 'al')
            x = st.get('ax')
        elif mn == 'cdq':    # cwd
            st['dx'] = 'SIGN(%s)' % st.get('ax', 'ax')
        elif mn in ('imul', 'mul') and len(ops) == 1:
            x = O(0)
            if ops[0].size == 1:
                st['ax'] = '%s * %s' % (paren('LO(%s)' % st.get('ax', 'ax')), paren(x))
            else:
                e = '%s * %s' % (paren(st.get('ax', 'ax')), paren(x))
                st['ax'] = e if mn == 'imul' else 'UMUL(%s,%s)' % (st.get('ax', 'ax'), x)
                st['dx'] = 'HIMUL(%s)' % e
        elif mn in ('idiv', 'div') and len(ops) == 1:
            x = O(0)
            num = st.get('ax', 'ax')
            q = '%s / %s' % (paren(num), paren(x))
            r = '%s %% %s' % (paren(num), paren(x))
            if mn == 'div': q = 'UDIV(%s:%s,%s)' % (st.get('dx', 'dx'), num, x); r = 'UMOD(%s:%s,%s)' % (st.get('dx', 'dx'), num, x)
            st['ax'] = q; st['dx'] = r
        elif mn == 'xchg':
            x = O(0); y = O(1)
            if ops[0].type == X86_OP_REG and ops[1].type == X86_OP_REG:
                r0, r1 = i.reg_name(ops[0].reg), i.reg_name(ops[1].reg)
                st[r0], st[r1] = y, x
            else:
                out.append('    XCHG(%s, %s);' % (x, y)); kill_mem()
        elif X86_GRP_JUMP in i.groups:
            t = ops[0].imm & 0xffff if ops[0].type == X86_OP_IMM else None
            if t is None and mn != "jmp": t = 0xdead
            if mn == 'jmp':
                flush_all(LOUT[k])
                out.append('    goto L_%04X;' % t if t is not None else '    goto *%s;' % O(0))
            else:
                c = jcc_cond(mn)
                # the condition uses register expressions, so build it before flush
                flush_all(LOUT[k])
                out.append('    if (%s) goto L_%04X;' % (c, t))
                # after flush, registers keep their variable names
            flags = flags
        elif mn == 'ret':
            ax = st.get('ax')
            out.append('    return%s;' % ((' ' + ax) if ax and ax != 'ax' else ' ax' if ax else ''))
            st.clear()
        elif mn in ('cld', 'std', 'cli', 'sti', 'nop'):
            out.append('    /* %s */' % mn) if mn in ('cli', 'sti') else None
        else:
            flush_all(LIN[k])
            out.append('    ASM("%s %s");' % (mn, i.op_str))
        k += 1
    hdr = '%s(%s)' % (fname(start), ', '.join('a%d' % j for j in range(fn.nargs)))
    return '/* %04X */\n%s\n{\n%s\n}\n' % (start, hdr, '\n'.join(fn.out))

if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    lst = [int(x, 16) for x in sys.argv[1:]] or sorted_funcs
    if len(sys.argv) == 3 and sys.argv[1] == 'range':
        pass
    for f in lst:
        print(decompile(f))
