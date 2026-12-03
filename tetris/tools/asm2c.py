# -*- coding: utf-8 -*-
"""Translates the CTETRIS.EXE code segment to C (mechanical, behaves identically to the original instruction by instruction)

   python tools/asm2c.py            -> ttcode.c, ttcode.h, ttvars.h

   - Registers are global variables (cpu.h), memory is a 1MB flat array M[] (plain real-mode addresses).
   - Segment values are translated by adding the load segment LOADSEG (following the relocation table).
   - call pushes the return address onto the stack like the original and calls a C function -> even stack memory matches the original.
   - Flags are computed only where used (flow analysis within functions + flags used at call sites).
     cmp/test and the like used only by the immediately following conditional branch are folded straight into a condition.
   - int / in / out call platform functions (int10() ...).
   - Functions listed in OVERRIDE are not translated (hand-written C replaces them: sound, joystick).
   - Names from tools/names.txt are used as function names.
"""
import sys, os, struct, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan
from capstone import *
from capstone.x86 import *

IMG = scan.IMG
E = scan.E
code = scan.code
funcs = sorted(scan.funcs)

# ---- relocation: locations of segment values inside the code segment --------------------------------------
h = struct.unpack('<14H', E[:28])
CB = scan.CB                # image offset where the code segment starts
RELOC = set()
for i in range(h[3]):
    o, sg = struct.unpack('<HH', E[h[12] + 4 * i:h[12] + 4 * i + 4])
    a = sg * 16 + o - CB
    if 0 <= a < scan.CEND:
        RELOC.add(a)

OVERRIDE = set()
DSEGV = 0x000D              # data segment (original value)
SNAMES = {}                 # segment value -> {offset: variable name}.  0A39 = DS, 0 = code (CS), -1 = absolute 0 (BIOS)
SNOTES = {}                 # (segment, offset) -> description
DNAMES = SNAMES.setdefault(DSEGV, {})
HOOK = set()                # remaster hooks: VGA_ENTER on entry, VGA_LEAVE on exit
names = {}
NOTES = {}                  # function address -> description
# segment names (the x of SEG(x))
SEGNAMES = {0x0815: 'SEG_CODE', 0x000D: 'SEG_DATA', 0x0005: 'SEG_CMDL'}
for ln in open(os.path.join(os.path.dirname(__file__), 'names.txt'), encoding='utf-8') if os.path.exists(
        os.path.join(os.path.dirname(__file__), 'names.txt')) else []:
    ln, _, note = ln.partition(';')
    ln = ln.strip()
    note = note.strip()
    if not ln or ln.startswith('#'):
        continue
    p = ln.split()
    if len(p) >= 2 and p[0][0] not in 'dcs':
        names[int(p[0], 16)] = p[1]
        NOTES[int(p[0], 16)] = note
    if len(p) >= 2 and p[0][0] in 'dcs':
        if p[0][0] == 's':
            sg, off = p[0][1:].split(':')[0], p[0].split(':')[1]
            sg, off = int(sg, 16), int(off, 16)
        else:
            sg, off = (DSEGV if p[0][0] == 'd' else 0), int(p[0][1:], 16)
        SNAMES.setdefault(sg, {})[off] = p[1]
        SNOTES[(sg, off)] = note
    if len(p) >= 3 and p[2] == 'override':
        OVERRIDE.add(int(p[0], 16))
    if len(p) >= 3 and p[2] == 'hook':
        HOOK.add(int(p[0], 16))


def fname(a):
    return names.get(a, 'f_%04x' % a)


# appended after instructions only in the remaster (when vga_fast is on at run time): shortening the original's long waits
#   (the PC comparison test build never turns vga_fast on, so comparison with the original still matches)
VGA_PATCH = {}

# inserted right before/after touching 0040:xxxx (BIOS data area)
PRE = {
    0x0434: 'bios_sync(0x046C);',   # 0040:006C clock (machine speed measurement)
    0x0446: 'bios_sync(0x046C);',
    0x13E6: 'bios_sync(0x041A);',   # 0040:041A keyboard buffer head
    0x1403: 'bios_sync(0x0417);',   # 0040:0017 keyboard state (NumLock)
    0x1AD5: 'bios_sync(0x041A);',
    0x1AEB: 'bios_sync(0x041A);',
    0x1CF0: 'bios_sync(0x0487);',   # 0040:0087 EGA info
    0x1E97: 'VGA_TEXT_SAVE();',     # save the color table before text is drawn with AND/OR
}
POST = {
    0x023B: 'bios_kbflags();',  # NumLock off
    0x140B: 'bios_kbflags();',  # NumLock on
    # the idle loop of the machine speed measurement (042E): in C it takes no time at all, giving 0 ticks and a division by 0.
    # Count one iteration as 8 ticks so it yields the same value as a 4.77MHz PC (3000).
    0x0443: 'bios_spin(8);',
    0x1E9A: 'VGA_TEXT();',      # right after one text row (8 pixels) is drawn - record the color table
}

FLAGS = ('C', 'Z', 'S', 'O')
R16 = {'ax': 'AX', 'bx': 'BX', 'cx': 'CX', 'dx': 'DX', 'si': 'SI', 'di': 'DI', 'bp': 'BP', 'sp': 'SP',
       'cs': 'CS_', 'ds': 'DS_', 'es': 'ES_', 'ss': 'SS_'}
R8 = {'al': 'AL', 'ah': 'AH', 'bl': 'BL', 'bh': 'BH', 'cl': 'CL', 'ch': 'CH', 'dl': 'DL', 'dh': 'DH'}

JCC = {'je', 'jne', 'jl', 'jg', 'jge', 'jle', 'jb', 'jae', 'jns', 'js', 'ja', 'jbe'}
JCC_USES = {'je': 'Z', 'jne': 'Z', 'jl': 'SO', 'jge': 'SO', 'jg': 'ZSO', 'jle': 'ZSO', 'jb': 'C', 'jae': 'C',
            'jns': 'S', 'js': 'S', 'ja': 'CZ', 'jbe': 'CZ'}


MEMOP = lambda i: any(o.type == X86_OP_MEM for o in i.operands)


def icost(i):
    """estimated clocks this instruction takes on an 8088 (4.77MHz).  rep string instructions vary by length, so
       they are not counted here; the helpers in cpu.h add them while executing."""
    m = i.mnemonic
    mem = MEMOP(i)
    w = 2 if (i.operands and i.operands[0].size == 2) else 1
    if m.startswith('rep'):
        return 9
    if m in ('mov', 'lea'):
        return (14 + 4 * (w - 1)) if mem else 4
    if m == 'push':
        return 15
    if m == 'pop':
        return 12
    if m == 'xchg':
        return 4
    if m in ('add', 'sub', 'adc', 'and', 'or', 'xor', 'cmp', 'test'):
        return (24 if i.operands[0].type == X86_OP_MEM else 13) if mem else 3
    if m in ('inc', 'dec'):
        return 23 if mem else 3
    if m in ('neg', 'not'):
        return 24 if mem else 3
    if m in ('shl', 'shr', 'rcl', 'rcr'):
        if len(i.operands) > 1 and i.operands[1].type != X86_OP_IMM:
            return 24
        return 23 if mem else 2
    if m == 'mul':
        return (133 if w == 2 else 77) + (16 if mem else 0)
    if m == 'div':
        return (160 if w == 2 else 90) + (16 if mem else 0)
    if m == 'call':
        return 23
    if m == 'ret':
        return 20
    if m == 'retf':
        return 34
    if m == 'jmp':
        return 15
    if m in JCC:
        return 12
    if m.startswith('loop'):
        return 17
    if m == 'jcxz':
        return 14
    if m == 'int':
        return 71
    if m in ('in', 'out'):
        return 10
    if m in ('movsb',):
        return 18
    if m in ('movsw',):
        return 26
    if m == 'stosb':
        return 11
    if m == 'stosw':
        return 15
    if m == 'lodsb':
        return 12
    if m == 'lodsw':
        return 16
    return 4


def succs(a):
    """next instructions in the function's flow (calls are stepped over)"""
    i = code[a]
    m = i.mnemonic
    nxt = a + i.size
    if m in ('ret', 'retf', 'iret'):
        return []
    if m == 'jmp':
        if i.operands[0].type == X86_OP_IMM:
            return [i.operands[0].imm & 0xffff]
        return list(scan.JUMPTAB.get(a, []))
    if m in JCC or m.startswith('loop') or m == 'jcxz':
        return [nxt, i.operands[0].imm & 0xffff]
    return [nxt]


def flag_defs_uses(i):
    """(flags defined, flags used)"""
    m = i.mnemonic
    if m in ('add', 'sub', 'cmp', 'neg', 'adc'):
        return set('CZSO'), (set('C') if m == 'adc' else set())
    if m in ('and', 'or', 'xor', 'test'):
        return set('CZSO'), set()
    if m in ('inc', 'dec'):
        return set('ZSO'), set()
    if m in ('shl', 'shr'):
        return set('CZSO'), set()
    if m in ('rcr', 'rcl'):
        return set('CO'), set('C')
    if m in ('clc', 'stc'):
        return set('C'), set()
    if m in ('mul',):
        return set('CO'), set()
    if m in ('div',):
        return set(), set()
    if m in ('repe scasb', 'repne scasb'):
        return set(), set()          # unchanged if CX=0 -> treated as not defined (conservative)
    if m in JCC:
        return set(), set(JCC_USES[m])
    if m in ('loopne', 'loopnz', 'loope', 'loopz'):
        return set(), set('Z')
    return set(), set()


# ---- collect instructions per function -----------------------------------------------------------------
def body(f):
    seen = set()
    work = [f]
    while work:
        a = work.pop()
        if a in seen or a not in code:
            continue
        seen.add(a)
        work.extend(succs(a))
    return sorted(seen)


BODIES = {f: body(f) for f in funcs}

# ---- flag liveness analysis ------------------------------------------------------------------
ret_uses = {f: set() for f in funcs}
entry_uses = {f: set() for f in funcs}


def liveness(f):
    ins = BODIES[f]
    live_in = {a: set() for a in ins}
    live_out = {a: set() for a in ins}
    changed = True
    while changed:
        changed = False
        for a in reversed(ins):
            i = code[a]
            if i.mnemonic in ('ret', 'retf'):
                out = set(ret_uses[f])
            else:
                out = set()
                for s in succs(a):
                    if s in live_in:
                        out |= live_in[s]
            d, u = flag_defs_uses(i)
            if i.mnemonic == 'call' and i.operands[0].type == X86_OP_IMM:
                u = set(entry_uses.get(i.operands[0].imm & 0xffff, set()))
            inn = (out - d) | u
            if i.mnemonic == 'int':
                inn = out - set('CZ')    # the platform sets CF, ZF
            if out != live_out[a] or inn != live_in[a]:
                live_out[a] = out
                live_in[a] = inn
                changed = True
    return live_in, live_out


LIVE = {}      # entry_uses: flags that must already be set on function entry
for it in range(20):
    changed = False
    for f in funcs:
        LIVE[f] = liveness(f)
    for f in funcs:
        li, lo = LIVE[f]
        # flags used right on entry (set by the caller) -> the call uses those flags too
        if f in li and not li[f] <= entry_uses[f]:
            entry_uses[f] |= li[f]
            changed = True
        for a in BODIES[f]:
            i = code[a]
            if i.mnemonic == 'call' and i.operands[0].type == X86_OP_IMM:
                t = i.operands[0].imm & 0xffff
                need = lo[a]
                if t in ret_uses and not need <= ret_uses[t]:
                    ret_uses[t] |= need
                    changed = True
    if not changed:
        break


# ---- operands ----------------------------------------------------------------------
def has_reloc(i, off_in_ins):
    return (i.address + off_in_ins) in RELOC


def imm_text(i, v, size):
    # a relocated immediate is a segment
    for k in range(i.size - 1):
        if (i.address + k) in RELOC:
            return 'SEG(%s)' % SEGNAMES.get(v & 0xffff, '0x%x' % (v & 0xffff))
    if size == 1:
        return '0x%x' % (v & 0xff)
    return '0x%x' % (v & 0xffff)


# estimate of segment register values during translation (used only for naming: None if unknown)
SEGV = {}


def var_name(seg, off):
    if seg is None:
        return None
    return SYM.get((seg, off))


def mem_addr(i, op):
    """(segment expression, offset expression)"""
    mm = op.mem
    parts = []
    base = i.reg_name(mm.base) if mm.base else None
    index = i.reg_name(mm.index) if mm.index else None
    if base:
        parts.append(R16[base])
    if index:
        parts.append(R16[index])
    if mm.disp or not parts:
        d = mm.disp & 0xffff
        segname = i.reg_name(mm.segment) if mm.segment else ('ss' if base == 'bp' else 'ds')
        nm = var_name(SEGV.get(segname), d)
        if not nm and parts:                            # array element: name + 1, + 2
            for k in (1, 2):
                b = var_name(SEGV.get(segname), (d - k) & 0xffff)
                if b:
                    nm = '%s + %d' % (b, k)
                    break
        parts.append(nm or '0x%x' % d)
    off = ' + '.join(parts)
    if len(parts) > 1:
        off = '(uint16_t)(%s)' % off
    if mm.segment:
        seg = R16[i.reg_name(mm.segment)]
    elif base == 'bp':
        seg = 'SS_'
    else:
        seg = 'DS_'
    return seg, off


def rd(i, op):
    if op.type == X86_OP_REG:
        r = i.reg_name(op.reg)
        return R16.get(r) or R8[r]
    if op.type == X86_OP_IMM:
        return imm_text(i, op.imm, op.size)
    seg, off = mem_addr(i, op)
    return '%s(%s, %s)' % ('RB' if op.size == 1 else 'RW', seg, off)


def wr(i, op, val):
    if op.type == X86_OP_REG:
        r = i.reg_name(op.reg)
        return '%s = %s;' % (R16.get(r) or R8[r], val)
    seg, off = mem_addr(i, op)
    return '%s(%s, %s, %s);' % ('WB' if op.size == 1 else 'WW', seg, off, val)


def cast(sz):
    return 'uint8_t' if sz == 1 else 'uint16_t'


def scast(sz):
    return 'int8_t' if sz == 1 else 'int16_t'


def signbit(sz):
    return 7 if sz == 1 else 15


# ---- translating one instruction ------------------------------------------------------------------
class Tr:
    def __init__(self, f):
        self.f = f
        self.li, self.lo = LIVE[f]
        self.out = []
        self.fold = {}           # jcc address -> condition expression (folded from the preceding instruction)
        self.skipflags = set()   # instructions whose flag computation is folded away

    def emit(self, s):
        self.out.append(s)

    def flags_code(self, a, live, kind, sz, A, B, R):
        """A, B: C expressions (temporaries) holding the original values, R: result (wide int)"""
        sb = signbit(sz)
        mask = '0xff' if sz == 1 else '0xffff'
        c = []
        if 'Z' in live:
            c.append('ZF = ((%s & %s) == 0);' % (R, mask))
        if 'S' in live:
            c.append('SF = ((%s >> %d) & 1);' % (R, sb))
        if 'C' in live:
            if kind in ('add', 'adc'):
                c.append('CF = (%s > %s);' % (R, mask))
            elif kind in ('sub', 'cmp'):
                c.append('CF = (%s < %s);' % (A, B))
            elif kind in ('and', 'or', 'xor', 'test'):
                c.append('CF = 0;')
            elif kind == 'neg':
                c.append('CF = (%s != 0);' % A)
        if 'O' in live:
            if kind in ('add', 'adc', 'inc'):
                c.append('OF = (((%s ^ %s) & (%s ^ %s)) >> %d) & 1;' % (A, R, B, R, sb))
            elif kind in ('sub', 'cmp', 'dec'):
                c.append('OF = (((%s ^ %s) & (%s ^ %s)) >> %d) & 1;' % (A, B, A, R, sb))
            elif kind in ('and', 'or', 'xor', 'test'):
                c.append('OF = 0;')
            elif kind == 'neg':
                c.append('OF = (%s == %s);' % (A, '0x80' if sz == 1 else '0x8000'))
        return c

    def cond_expr(self, jcc, kind, sz, A, B, R):
        """jcc condition as one expression (if it can be folded), otherwise None"""
        st = scast(sz)
        ut = cast(sz)
        if kind == 'cmp':
            return {'je': '%s == %s' % (A, B), 'jne': '%s != %s' % (A, B),
                    'jl': '(%s)%s < (%s)%s' % (st, A, st, B), 'jge': '(%s)%s >= (%s)%s' % (st, A, st, B),
                    'jg': '(%s)%s > (%s)%s' % (st, A, st, B), 'jle': '(%s)%s <= (%s)%s' % (st, A, st, B),
                    'jb': '%s < %s' % (A, B), 'jae': '%s >= %s' % (A, B),
                    'ja': '%s > %s' % (A, B), 'jbe': '%s <= %s' % (A, B),
                    'js': '(%s)(%s - %s) < 0' % (st, A, B), 'jns': '(%s)(%s - %s) >= 0' % (st, A, B)}.get(jcc)
        if kind in ('test', 'and', 'or', 'xor'):
            v = R
            return {'je': '(%s)%s == 0' % (ut, v), 'jne': '(%s)%s != 0' % (ut, v),
                    'js': '(%s)%s < 0' % (st, v), 'jns': '(%s)%s >= 0' % (st, v),
                    'jl': '(%s)%s < 0' % (st, v), 'jge': '(%s)%s >= 0' % (st, v),
                    'jg': '(%s)%s > 0' % (st, v), 'jle': '(%s)%s <= 0' % (st, v)}.get(jcc)
        if kind in ('inc', 'dec', 'add', 'sub', 'shl', 'shr', 'neg'):
            if jcc in ('je', 'jne', 'js', 'jns'):
                v = R
                return {'je': '(%s)%s == 0' % (ut, v), 'jne': '(%s)%s != 0' % (ut, v),
                        'js': '(%s)%s < 0' % (st, v), 'jns': '(%s)%s >= 0' % (st, v)}[jcc]
        return None

    def alu(self, a, i):
        m = i.mnemonic
        ops = i.operands
        dst = ops[0]
        sz = dst.size
        ct = cast(sz)
        defs = flag_defs_uses(i)[0]
        live = self.lo[a] & defs
        # if only the immediately following conditional branch uses these flags, fold into a condition
        nxt = a + i.size
        j = code.get(nxt)
        fold = (j is not None and j.mnemonic in JCC and nxt in BODIES_SET[self.f]
                and not (self.lo[nxt] & defs) and nxt not in scan.labels and nxt not in scan.funcs)
        A0 = rd(i, dst)
        if m in ('cmp', 'test'):
            B0 = rd(i, ops[1])
            if fold:
                ce = (self.cond_expr(j.mnemonic, 'cmp', sz, A0, B0, None) if m == 'cmp' else
                      self.cond_expr(j.mnemonic, 'test', sz, None, None, '(%s & %s)' % (A0, B0)))
                if ce:
                    self.fold[nxt] = ce
                    return
            if not live:
                return
            self.emit('{ %s a_ = %s, b_ = %s; unsigned r_ = %s;' % (
                ct, A0, B0, '(unsigned)a_ - b_' if m == 'cmp' else '(unsigned)(a_ & b_)'))
            for c in self.flags_code(a, live, m, sz, 'a_', 'b_', 'r_'):
                self.emit('  ' + c)
            self.emit('}')
            return
        if m in ('inc', 'dec', 'neg'):
            B0 = '1'
            opx = {'inc': '(unsigned)a_ + 1', 'dec': '(unsigned)a_ - 1', 'neg': '0u - a_'}[m]
            if dst.type == X86_OP_REG:
                short = {'inc': '%s++;' % A0, 'dec': '%s--;' % A0, 'neg': '%s = (%s)(0u - %s);' % (A0, ct, A0)}[m]
            else:
                short = wr(i, dst, '(%s)(%s)' % (ct, {'inc': A0 + ' + 1', 'dec': A0 + ' - 1', 'neg': '0u - ' + A0}[m]))
        else:
            B0 = rd(i, ops[1])
            opx = {'add': '(unsigned)a_ + b_', 'sub': '(unsigned)a_ - b_', 'adc': '(unsigned)a_ + b_ + CF',
                   'and': '(unsigned)(a_ & b_)', 'or': '(unsigned)(a_ | b_)', 'xor': '(unsigned)(a_ ^ b_)'}[m]
            same = (dst.type == X86_OP_REG and ops[1].type == X86_OP_REG and ops[0].reg == ops[1].reg)
            if m in ('xor', 'sub') and same:
                self.emit('%s = 0;' % A0)
                if live:
                    self.emit(' '.join(c for c in ['CF = 0;' if 'C' in live else '', 'ZF = 1;' if 'Z' in live else '',
                                                   'SF = 0;' if 'S' in live else '', 'OF = 0;' if 'O' in live else ''] if c))
                return
            sop = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^'}.get(m)
            if sop is None:
                short = None
            elif dst.type == X86_OP_REG:
                short = '%s %s= %s;' % (A0, sop, B0)
            else:
                short = wr(i, dst, '(%s)(%s %s %s)' % (ct, A0, sop, B0))
        if short and not live:
            self.emit(short)
            return
        if short and fold and dst.type == X86_OP_REG:
            ce = self.cond_expr(j.mnemonic, m, sz, None, None, A0)
            if ce:
                self.emit(short)
                self.fold[nxt] = ce
                return
        self.emit('{ %s a_ = %s, b_ = %s; unsigned r_ = %s;' % (ct, A0, B0, opx))
        self.emit('  ' + wr(i, dst, '(%s)r_' % ct))
        kind = m
        for c in self.flags_code(a, live, kind, sz, 'a_', 'b_', 'r_'):
            self.emit('  ' + c)
        self.emit('}')

    def shift(self, a, i):
        m = i.mnemonic
        dst, cnt = i.operands
        sz = dst.size
        ct = cast(sz)
        A0 = rd(i, dst)
        live = self.lo[a]
        if cnt.type == X86_OP_IMM and cnt.imm == 1:
            n = '1'
        else:
            n = rd(i, cnt)
        op = '<<' if m == 'shl' else '>>'
        if not live:
            if dst.type == X86_OP_REG:
                self.emit('%s %s= %s;' % (A0, op, n))
            else:
                self.emit(wr(i, dst, '(%s)(%s %s %s)' % (ct, A0, op, n)))
            return
        self.emit('{ %s a_ = %s; unsigned n_ = %s;' % (ct, A0, n))
        self.emit('  if (n_) { unsigned r_ = (unsigned)a_ %s n_;' % op)
        self.emit('    ' + wr(i, dst, '(%s)r_' % ct))
        sb = signbit(sz)
        if 'C' in live:
            if m == 'shl':
                self.emit('    CF = n_ <= %d ? (a_ >> (%d - n_)) & 1 : 0;' % (sb + 1, sb + 1))
            else:
                self.emit('    CF = (a_ >> (n_ - 1)) & 1;')
        if 'Z' in live:
            self.emit('    ZF = ((%s)r_ == 0);' % ct)
        if 'S' in live:
            self.emit('    SF = (r_ >> %d) & 1;' % sb)
        if 'O' in live:
            if m == 'shl':
                self.emit('    OF = ((r_ >> %d) & 1) ^ CF;' % sb)
            else:
                self.emit('    OF = (a_ >> %d) & 1;' % sb)
        self.emit('  }')
        self.emit('}')

    def jcc_cond(self, a, m):
        if a in self.fold:
            return self.fold[a]
        return {'je': 'ZF', 'jne': '!ZF', 'jl': 'SF != OF', 'jge': 'SF == OF', 'jg': '!ZF && SF == OF',
                'jle': 'ZF || SF != OF', 'jb': 'CF', 'jae': '!CF', 'jns': '!SF', 'js': 'SF',
                'ja': '!CF && !ZF', 'jbe': 'CF || ZF'}[m]

    def strop(self, a, i):
        m = i.mnemonic
        rep = m.startswith('rep')
        base = m.split()[-1]
        seg_src = 'DS_'
        # segment override (source side of movs/lods)
        for op in i.operands:
            if op.type == X86_OP_MEM and op.mem.segment and i.reg_name(op.mem.segment) != 'es':
                seg_src = R16[i.reg_name(op.mem.segment)]
        w = 2 if base.endswith('w') else 1
        one = {
            'movsb': 'MOVSB(%s);' % seg_src,
            'movsw': 'MOVSW(%s);' % seg_src,
            'stosb': 'STOSB();',
            'stosw': 'STOSW();',
            'lodsb': 'LODSB(%s);' % seg_src,
            'lodsw': 'LODSW(%s);' % seg_src,
        }
        if base in one:
            if rep:
                if base == 'movsb' and True:
                    self.emit('rep_movsb(%s);' % seg_src)
                elif base == 'movsw':
                    self.emit('rep_movsw(%s);' % seg_src)
                elif base == 'stosb':
                    self.emit('rep_stosb();')
                elif base == 'stosw':
                    self.emit('rep_stosw();')
                else:
                    self.emit('while (CX) { %s CX--; }' % one[base])
            else:
                self.emit(one[base])
            return
        if base == 'scasb':
            cond = 'ZF' if m.startswith('repe') else '!ZF'
            live = self.lo[a]
            self.emit('while (CX) { uint8_t b_ = RB(ES_, DI); unsigned r_ = (unsigned)AL - b_;'
                      ' DI += DF ? -1 : 1; CX--;')
            self.emit('  ZF = ((uint8_t)r_ == 0); CF = (AL < b_); SF = (r_ >> 7) & 1;'
                      ' OF = (((AL ^ b_) & (AL ^ r_)) >> 7) & 1;')
            self.emit('  if (!(%s)) break; }' % cond)
            return
        raise Exception('strop %s' % m)

    def ins(self, a, i):
        m = i.mnemonic
        ops = i.operands
        if m == 'mov':
            src = rd(i, ops[1])
            if (ops[0].type == X86_OP_REG and i.reg_name(ops[0].reg) in ('si', 'di', 'dx') and
                    ops[1].type == X86_OP_IMM and not src.startswith('SEG(')):
                src = var_name(SEGV.get('es' if i.reg_name(ops[0].reg) == 'di' else 'ds'), ops[1].imm & 0xffff) or src
            self.emit(wr(i, ops[0], src))
            if ops[0].type == X86_OP_MEM and ops[0].mem.disp == 0x41c and not ops[0].mem.base:
                self.emit('kbd_flush_hook();')
        elif m == 'lea':
            seg, off = mem_addr(i, ops[1])
            self.emit('%s = %s;' % (R16[i.reg_name(ops[0].reg)], off))
        elif m == 'lds':
            seg, off = mem_addr(i, ops[1])
            self.emit('{ uint16_t o_ = RW(%s, %s), s_ = RW(%s, (uint16_t)(%s + 2)); %s = o_; DS_ = s_; }' % (
                seg, off, seg, off, R16[i.reg_name(ops[0].reg)]))
        elif m == 'xchg':
            A0, B0 = rd(i, ops[0]), rd(i, ops[1])
            self.emit('{ uint16_t t_ = %s; %s %s }' % (A0, wr(i, ops[0], B0), wr(i, ops[1], 't_')))
        elif m == 'push':
            self.emit('PUSH(%s);' % rd(i, ops[0]))
        elif m == 'pop':
            if ops[0].type == X86_OP_REG:
                self.emit('%s = POP();' % R16[i.reg_name(ops[0].reg)])
            else:
                self.emit('{ uint16_t t_ = POP(); %s }' % wr(i, ops[0], 't_'))
        elif m in ('add', 'sub', 'adc', 'and', 'or', 'xor', 'cmp', 'test', 'inc', 'dec', 'neg'):
            self.alu(a, i)
        elif m in ('shl', 'shr'):
            self.shift(a, i)
        elif m == 'mul':
            s = rd(i, ops[0])
            if ops[0].size == 1:
                self.emit('AX = (uint16_t)(AL * %s);' % s)
                if self.lo[a] & set('CO'):
                    self.emit('CF = OF = (AH != 0);')
            else:
                self.emit('{ uint32_t p_ = (uint32_t)AX * %s; AX = (uint16_t)p_; DX = (uint16_t)(p_ >> 16); }' % s)
                if self.lo[a] & set('CO'):
                    self.emit('CF = OF = (DX != 0);')
        elif m == 'div':
            s = rd(i, ops[0])
            if ops[0].size == 1:
                self.emit('{ uint8_t d_ = %s; uint16_t n_ = AX; if (!d_ || n_ / d_ > 0xff) div_error(0x%04x);'
                          ' AL = (uint8_t)(n_ / d_); AH = (uint8_t)(n_ %% d_); }' % (s, a))
            else:
                self.emit('{ uint16_t d_ = %s; uint32_t n_ = ((uint32_t)DX << 16) | AX;'
                          ' if (!d_ || n_ / d_ > 0xffff) div_error(0x%04x);'
                          ' AX = (uint16_t)(n_ / d_); DX = (uint16_t)(n_ %% d_); }' % (s, a))
        elif m == 'cwde':   # cbw in 16-bit
            self.emit('AX = (uint16_t)(int16_t)(int8_t)AL;')
        elif m == 'not':
            self.emit(wr(i, ops[0], '(%s)~%s' % (cast(ops[0].size), rd(i, ops[0]))))
        elif m in ('rcr', 'rcl'):
            sz = ops[0].size
            ct = cast(sz)
            n = rd(i, ops[1]) if len(ops) > 1 else '1'
            self.emit('{ uint16_t v_ = %s; unsigned n_ = (%s) %% %d;' % (rd(i, ops[0]), n, sz * 8 + 1))
            if m == 'rcr':
                self.emit('  while (n_--) { int c_ = v_ & 1; v_ = (%s)((v_ >> 1) | (CF << %d)); CF = c_; }'
                          % (ct, sz * 8 - 1))
            else:
                self.emit('  while (n_--) { int c_ = (v_ >> %d) & 1; v_ = (%s)((v_ << 1) | CF); CF = c_; }'
                          % (sz * 8 - 1, ct))
            self.emit('  ' + wr(i, ops[0], '(%s)v_' % ct))
            self.emit('}')
        elif m == 'clc':
            self.emit('CF = 0;')
        elif m == 'stc':
            self.emit('CF = 1;')
        elif m == 'std':
            self.emit('DF = 1;')
        elif m == 'cld':
            self.emit('DF = 0;')
        elif m == 'nop':
            self.emit('/* nop */')
        elif m in ('cli', 'sti'):
            self.emit('/* %s */' % m)
        elif m.startswith('rep') or m in ('lodsb', 'lodsw', 'stosb', 'stosw', 'movsb', 'movsw'):
            self.strop(a, i)
        elif m == 'int':
            self.emit('int%02x();' % ops[0].imm)
        elif m == 'in':
            port = rd(i, ops[1])
            self.emit('%s = port_in(%s);' % (rd(i, ops[0]), port))
        elif m == 'out':
            port = rd(i, ops[0])
            self.emit('port_out(%s, %s);' % (port, rd(i, ops[1])))
        elif m == 'call':
            t = ops[0].imm & 0xffff
            self.emit('PUSH(0x%04x); %s();' % (a + i.size, fname(t)))
        elif m == 'ret':
            n = ops[0].imm if ops else 0
            if self.f in HOOK:
                self.emit('VGA_LEAVE(0x%04x); SP += %d; return;' % (self.f, 2 + n))
            else:
                self.emit('SP += %d; return;' % (2 + n))
        elif m == 'retf':
            self.emit('far_return(); return;')
        elif m == 'jmp' and ops[0].type != X86_OP_IMM:
            seg, off = mem_addr(i, ops[0])
            self.emit('switch (RW(%s, %s)) {' % (seg, off))
            for t in sorted(set(scan.JUMPTAB[a])):
                self.emit('    case 0x%04x: goto L%04x;' % (t, t))
            self.emit('    default: jump_error(0x%04x);' % a)
            self.emit('}')
        elif m == 'jmp':
            t = ops[0].imm & 0xffff
            self.emit('goto L%04x;' % t)
        elif m in JCC:
            t = ops[0].imm & 0xffff
            self.emit('if (%s) goto L%04x;' % (self.jcc_cond(a, m), t))
        elif m == 'loop' and (ops[0].imm & 0xffff) == a:
            self.emit('delay_loop(CX); CX = 0;')
        elif m == 'loop':
            self.emit('if (--CX) goto L%04x;' % (ops[0].imm & 0xffff))
        elif m == 'loopne':
            self.emit('if (--CX && !ZF) goto L%04x;' % (ops[0].imm & 0xffff))
        elif m == 'jcxz':
            self.emit('if (CX == 0) goto L%04x;' % (ops[0].imm & 0xffff))
        else:
            raise Exception('%04x %s %s' % (a, m, i.op_str))

    @staticmethod
    def track(i, st):
        """segment register value estimate (only for naming): st = {'seg': {ds, es, cs, ss}, 'rc': {register: constant}, 'stk': [...]}"""
        m = i.mnemonic
        ops = i.operands
        seg, rc, stk = st['seg'], st['rc'], st['stk']
        reg = lambda o: i.reg_name(o.reg) if o.type == X86_OP_REG else None
        SR = ('ds', 'es', 'cs', 'ss')
        if m == 'mov' and ops[0].type == X86_OP_REG:
            d, sr = reg(ops[0]), ops[1]
            if sr.type == X86_OP_IMM and any((i.address + k) in RELOC for k in range(i.size)):
                val = sr.imm & 0xffff
            elif sr.type == X86_OP_IMM and sr.imm == 0:
                val = -1
            elif sr.type == X86_OP_REG:
                val = seg.get(reg(sr)) if reg(sr) in SR else rc.get(reg(sr))
            else:
                val = None
            if d in SR:
                seg[d] = val
            else:
                rc[d] = val
                for big, lo, hi in (('ax', 'al', 'ah'), ('bx', 'bl', 'bh'), ('cx', 'cl', 'ch'), ('dx', 'dl', 'dh')):
                    if d in (lo, hi):
                        rc.pop(big, None)
            return
        if m == 'push':
            r = reg(ops[0])
            stk.append((seg.get(r) if r in SR else rc.get(r)) if r else None)
            return
        if m == 'pop' and ops[0].type == X86_OP_REG:
            r = reg(ops[0])
            v = stk.pop() if stk else None
            if r in SR:
                seg[r] = v
            else:
                rc[r] = v
            return
        if m in ('xor', 'sub') and len(ops) == 2 and reg(ops[0]) and reg(ops[0]) == reg(ops[1]):
            rc[reg(ops[0])] = -1                        # 0 (when used as absolute segment 0)
            return
        if m in ('lds', 'les'):
            seg['ds' if m == 'lds' else 'es'] = None
        if m in ('pushf', 'pusha'):
            stk.append(None)
            return
        if m == 'popf':
            if stk:
                stk.pop()
            return
        try:
            _, w = i.regs_access()
            for r in w:
                n = i.reg_name(r)
                if n in ('ds', 'es'):
                    seg[n] = None
                rc.pop(n, None)
                for big, lo, hi in (('ax', 'al', 'ah'), ('bx', 'bl', 'bh'), ('cx', 'cl', 'ch'), ('dx', 'dl', 'dh')):
                    if n in (lo, hi):
                        rc.pop(big, None)
        except Exception:
            pass

    def seg_flow(self):
        """segment state on entry to each instruction, following control flow within the function (unknown where paths disagree)"""
        f = self.f
        body = BODIES_SET[f]

        def merge(x, y):
            if x is None:
                return y
            z = {'seg': {k: (x['seg'].get(k) if x['seg'].get(k) == y['seg'].get(k) else None)
                         for k in set(x['seg']) | set(y['seg'])},
                 'rc': {k: x['rc'][k] for k in x['rc'] if k in y['rc'] and x['rc'][k] == y['rc'][k]},
                 'stk': ([u if u == v else None for u, v in zip(x['stk'], y['stk'])]
                         if len(x['stk']) == len(y['stk']) else [None] * min(len(x['stk']), len(y['stk'])))}
            return z

        def copy(x):
            return {'seg': dict(x['seg']), 'rc': dict(x['rc']), 'stk': list(x['stk'])}
        st_in = {f: {'seg': dict(ENTRY.get(f) or {'ds': DSEGV, 'es': DSEGV, 'cs': 0x0815, 'ss': None}),
                     'rc': {}, 'stk': []}}
        work = [f]
        n = 0
        while work and n < 200000:
            n += 1
            a = work.pop()
            i = code[a]
            st = copy(st_in[a])
            self.track(i, st)
            m = i.mnemonic
            succ = []
            if m in ('ret', 'retf', 'iret'):
                pass
            elif m == 'jmp':
                succ.append(i.operands[0].imm & 0xffff)
            else:
                if m in JCC or m.startswith('loop') or m == 'jcxz':
                    succ.append(i.operands[0].imm & 0xffff)
                succ.append(a + i.size)
            for t in succ:
                if t not in body:
                    continue
                new = merge(st_in.get(t), st) if t in st_in else copy(st)
                if new != st_in.get(t):
                    st_in[t] = new
                    work.append(t)
        return st_in

    def run(self):
        f = self.f
        flow = self.seg_flow()
        ins = BODIES[f]
        targets = set()
        for a in ins:
            i = code[a]
            if i.mnemonic == 'jmp' and i.operands[0].type != X86_OP_IMM:
                targets.update(scan.JUMPTAB.get(a, []))
            elif i.mnemonic == 'jmp' or i.mnemonic in JCC or i.mnemonic.startswith('loop') or i.mnemonic == 'jcxz':
                targets.add(i.operands[0].imm & 0xffff)
        # at every branch point (block head), write that block's clock total
        starts = set([f]) | (targets & set(ins))
        for a in ins:
            i = code[a]
            if i.mnemonic in ('jmp', 'ret', 'retf', 'iret', 'call') or i.mnemonic in JCC or                     i.mnemonic.startswith('loop') or i.mnemonic == 'jcxz' or i.mnemonic == 'int':
                nxt = a + i.size
                if nxt in BODIES_SET[f]:
                    starts.add(nxt)
        blockcost = {}
        for a in ins:
            if a in starts:
                t = 0
                b = a
                while b in code and b in BODIES_SET[f]:
                    t += icost(code[b])
                    nb = b + code[b].size
                    if nb in starts or nb not in BODIES_SET[f]:
                        break
                    b = nb
                blockcost[a] = t
        lines = []
        prev = None
        for a in ins:
            i = code[a]
            # after flow breaks, if the next instruction does not follow on (a detached piece), goto from before it
            if prev is not None and prev != a and code[prev_a].mnemonic not in ('jmp', 'ret', 'retf'):
                lines.append('    goto L%04x;' % a)
                targets.add(a)
            self.out = []
            SEGV.clear()
            SEGV.update((flow.get(a) or {'seg': {}})['seg'])
            if a in blockcost:
                self.emit('CYC(%d);' % blockcost[a])
            if a in PRE:
                self.emit(PRE[a])
            self.ins(a, i)
            if a in POST:
                self.emit(POST[a])
            if a in VGA_PATCH:
                self.out.append('VGA_FAST(%s)' % VGA_PATCH[a])
            txt = '%s %s' % (i.mnemonic, i.op_str)
            lab = 'L%04x:' % a if a in targets or a == f else None
            if lab:
                lines.append((a, lab))
            for k, s in enumerate(self.out):
                if k == len(self.out) - 1:
                    lines.append('    %-60s /* %04x %s */' % (s, a, txt) if len(s) < 60 else '    %s  /* %04x %s */' % (s, a, txt))
                else:
                    lines.append('    ' + s)
            if not self.out:
                lines.append('    %-60s /* %04x %s */' % ('', a, txt))
            prev = a + i.size
            prev_a = a
        # keep only labels that are used
        used = set()
        for ln in lines:
            if isinstance(ln, str):
                for mm in re.finditer(r'goto (L[0-9a-f]{4})', ln):
                    used.add(mm.group(1))
        res = []
        for ln in lines:
            if isinstance(ln, tuple):
                if ln[1][:-1] in used:
                    res.append(ln[1])
            else:
                res.append(ln)
        return res


BODIES_SET = {f: set(b) for f, b in BODIES.items()}
ENTRY = {}                  # function -> segment state on entry (merged from the states at all call sites)


def compute_entry():
    """propagate the callers' DS/ES to the callee's start state (until nothing changes)"""
    for _ in range(10):
        calls = {}
        for f in funcs:
            if f in OVERRIDE:
                continue
            flow = Tr(f).seg_flow()
            for a, st in flow.items():
                i = code[a]
                if i.mnemonic == 'call' and i.operands[0].type == X86_OP_IMM:
                    t = i.operands[0].imm & 0xffff
                    cur = {k: st['seg'].get(k) for k in ('ds', 'es', 'cs', 'ss')}
                    # ignoring unknown sites (None), if the known ones agree, that value, otherwise 'X' (unknown)
                    if t in calls:
                        calls[t] = {k: (cur[k] if calls[t][k] is None else calls[t][k] if cur[k] is None or
                                        cur[k] == calls[t][k] else 'X') for k in cur}
                    else:
                        calls[t] = cur
        new = {t: {k: (None if x == 'X' else x) for k, x in v.items()} for t, v in calls.items()}
        if new == ENTRY:
            break
        ENTRY.clear()
        ENTRY.update(new)

# ---- variable name table (skbvars.h) ------------------------------------------------------------
#  a segment prefix is added when the same name exists in several segments or clashes with a C name
SEGTAG = {DSEGV: '', 0x0815: 'cs_', -1: 'bios_'}
SYM = {}


def build_syms():
    reserved = set(names.values()) | set(SEGNAMES.values()) | {
        'M', 'COL', 'LIN', 'SEG', 'RB', 'RW', 'WB', 'WW', 'PUSH', 'POP', 'AX', 'BX', 'CX', 'DX', 'SI', 'DI', 'BP',
        'SP', 'CS_', 'DS_', 'ES_', 'SS_', 'AL', 'AH', 'BL', 'BH', 'CL', 'CH', 'DL', 'DH', 'CF', 'ZF', 'SF', 'OF',
        'DF', 'DSEG', 'CSEG', 'int', 'char', 'short', 'long', 'unsigned', 'signed', 'void', 'if', 'else', 'goto',
        'while', 'for', 'do', 'return', 'break', 'continue', 'switch', 'case', 'default', 'time', 'delay'}
    count = {}
    for sg, tbl in SNAMES.items():
        for off, nm in tbl.items():
            count[nm] = count.get(nm, 0) + 1
    used = set()
    for sg in sorted(SNAMES):
        for off, nm in sorted(SNAMES[sg].items()):
            sym = nm
            if count[nm] > 1 or nm in reserved or sym in used:
                sym = SEGTAG.get(sg, 's%04x_' % sg) + nm
            while sym in used or sym in reserved:
                sym += '_'
            used.add(sym)
            SYM[(sg, off)] = sym


build_syms()


def write_vars():
    o = ['/* ttvars.h - generated by tools/asm2c.py from names.txt (do not edit)',
         ' *  names of original variables and tables = offset within that segment.  Use like RB(DS_, player_pos). */',
         '#ifndef TTVARS_H', '#define TTVARS_H', '', '/* segments (the x of SEG(x)) */']
    for v, nm in sorted(SEGNAMES.items()):
        o.append('#define %-28s 0x%04x' % (nm, v))
    title = {DSEGV: 'data segment 000D (DS)', 0x0815: 'code segment (CS)', -1: 'BIOS data area (absolute segment 0, 0000:04xx)'}
    for sg in sorted(SNAMES, key=lambda g: (g != DSEGV, g)):
        o.append('')
        o.append('/* %s */' % title.get(sg, 'segment %04X (%s)' % (sg, SEGNAMES.get(sg, '?'))))
        for off in sorted(SNAMES[sg]):
            note = SNOTES.get((sg, off), '')
            o.append('#define %-28s 0x%04x%s' % (SYM[(sg, off)], off, ('   /* %s */' % note.replace('*/', '* /'))
                                                     if note else ''))
    o.append('')
    o.append('#endif')
    open('ttvars.h', 'w', encoding='utf-8').write('\n'.join(o) + '\n')


def main():
    out = ['/* ttcode.c - CTETRIS.EXE code segment translated by tools/asm2c.py (do not edit) */',
           '#include "cpu.h"', '#include "ttcode.h"', '#include "ttvars.h"', '']
    write_vars()
    compute_entry()
    hdr = ['/* ttcode.h - generated by tools/asm2c.py */', '#ifndef TTCODE_H', '#define TTCODE_H']
    for f in funcs:
        hdr.append('void %s(void);%s' % (fname(f), '   /* hand-written C */' if f in OVERRIDE else ''))
    hdr.append('#endif')
    for f in funcs:
        if f in OVERRIDE:
            continue
        tr = Tr(f)
        # run once first to collect folding info (jcc comes after, so one pass is enough)
        lines = tr.run()
        uses = ''.join(sorted(ret_uses[f]))
        out.append('/* %04x %s%s%s */' % (f, fname(f), (': ' + NOTES[f]) if NOTES.get(f) else '',
                                          ('  (returned flags: ' + uses + ')') if uses else ''))
        out.append('void %s(void)' % fname(f))
        out.append('{')
        out.append('    FTRACE(0x%04x);' % f)
        if f in HOOK:
            out.append('    VGA_ENTER(0x%04x);' % f)
        out.extend(lines)
        out.append('}')
        out.append('')
    open('ttcode.c', 'w', encoding='utf-8').write('\n'.join(out) + '\n')
    open('ttcode.h', 'w', encoding='utf-8').write('\n'.join(hdr) + '\n')
    print('functions', len(funcs), 'lines', len(out))


if __name__ == '__main__':
    main()
