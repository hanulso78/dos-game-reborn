# Annotated listing of the game code (0x1A5..0x2474) -> game.asm
import struct, re, os
from capstone import *
R = os.path.join(os.path.dirname(__file__), '..')
E = open(os.path.join(R, 'AV.EXE'), 'rb').read(); h = struct.unpack('<14H', E[:28]); B = E[h[4]*16:]
DS = 0x86A0
def dstr(o):
    s = B[DS+o:DS+o+40].split(b'\0')[0]
    if len(s) >= 2 and all(32 <= c < 127 for c in s): return repr(s.decode())
    return None
FAR = {}
for ln in open(os.path.join(R, 'tools', 'names.txt')) if os.path.exists(os.path.join(R, 'tools', 'names.txt')) else []:
    p = ln.split()
    if len(p) >= 2: FAR[int(p[0], 16)] = p[1]
md = Cs(CS_ARCH_X86, CS_MODE_16)
out = []
lo, hi = 0x1a5, 0x2461
TABLES = [(0x1A48, 6), (0x1D41, 6), (0x2203, 3), (0x2236, 3)]   # switch jump tables (word count)
targets = set()
ins = []
a = lo
for t, n in TABLES + [(hi, 0)]:
    ins += list(md.disasm(B[a:t], a))
    for k in range(n):
        v = struct.unpack('<H', B[t + 2 * k:t + 2 * k + 2])[0]
        targets.add(v)
        ins.append(type('D', (), {'address': t + 2 * k, 'bytes': B[t + 2 * k:t + 2 * k + 2], 'mnemonic': 'dw', 'op_str': '0x%04x' % v, 'size': 2})())
    a = t + 2 * n
for i in ins:
    if (i.mnemonic.startswith('j') or i.mnemonic in ('call', 'loop')) and i.op_str.startswith('0x'):
        targets.add(int(i.op_str, 16))
for i in ins:
    if i.address in FAR: out.append('\n; ===== %s' % FAR[i.address])
    elif i.address in targets: out.append('L%04X:' % i.address)
    c = ''
    for m in re.finditer(r'0x([0-9a-f]+)', i.op_str):
        v = int(m.group(1), 16)
        s = dstr(v)
        if s and v > 0x80: c += ' ; ' + s
    op = i.op_str
    if i.mnemonic == 'lcall':
        t = int(op.split(',')[1], 16); op = FAR.get(t, op)
    elif i.mnemonic == 'call' and op.startswith('0x'):
        op = FAR.get(int(op, 16), op)
    out.append('%04X  %-14s %-6s %s%s' % (i.address, i.bytes.hex(), i.mnemonic, op, c))
open(os.path.join(R, 'game.asm'), 'w').write('\n'.join(out) + '\n')
print(len(ins))
