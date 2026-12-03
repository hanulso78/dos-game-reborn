# Unpack DLOAD.EXE (PKLITE-compressed) with unicorn to produce DIGGER.BIN (MZ).
#   Load it at two segments, unpack both, and the words that differ = relocation entries.
#   python tools/unpklite.py
import struct, os, sys
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
E = open(os.path.join(ROOT, 'DLOAD.EXE'), 'rb').read()
h = struct.unpack('<14H', E[:28])
hdr = h[4] * 16
size = h[2] * 512 - (512 - h[1] if h[1] else 0)
img = E[hdr:size]
print('image', hex(len(img)), 'overlay', len(E) - size, 'minalloc', hex(h[5]), 'maxalloc', hex(h[6]))


def run(loadseg):
    mu = Uc(UC_ARCH_X86, UC_MODE_16)
    mu.mem_map(0, 0x110000)
    mu.mem_write(loadseg * 16, img)
    psp = loadseg - 0x10
    mu.mem_write(psp * 16, b'\xcd\x20')
    mu.mem_write(psp * 16 + 2, struct.pack('<H', 0x9FFF))
    mu.reg_write(UC_X86_REG_CS, loadseg + h[11])
    mu.reg_write(UC_X86_REG_IP, h[10])
    mu.reg_write(UC_X86_REG_SS, loadseg + h[7])
    mu.reg_write(UC_X86_REG_SP, h[8])
    mu.reg_write(UC_X86_REG_DS, psp)
    mu.reg_write(UC_X86_REG_ES, psp)
    st = {'cs': None, 'trans': [], 'stop': None}

    def code(mu, addr, sz, ud):
        cs = mu.reg_read(UC_X86_REG_CS)
        if cs != st['cs']:
            st['trans'].append((cs, mu.reg_read(UC_X86_REG_IP)))
            st['cs'] = cs

    def intr(mu, n, ud):
        st['stop'] = (n, mu.reg_read(UC_X86_REG_AX), mu.reg_read(UC_X86_REG_CS), mu.reg_read(UC_X86_REG_IP))
        mu.emu_stop()
    mu.hook_add(UC_HOOK_CODE, code)
    mu.hook_add(UC_HOOK_INTR, intr)
    mu.emu_start((loadseg + h[11]) * 16 + h[10], 0, count=50_000_000)
    return mu, st


A, B = 0x1000, 0x2000
ma, sa = run(A)
mb, sb = run(B)
print('stop', sa['stop'], 'trans', [(hex(c - A), hex(i)) for c, i in sa['trans']])
# last transfer = original entry point
ecs, eip = sa['trans'][-1]
ecs -= A
NT = len(sa['trans'])
# run again stopping at the original entry point (code before the first int must not touch memory)
def run_to(loadseg, target):
    mu = Uc(UC_ARCH_X86, UC_MODE_16)
    mu.mem_map(0, 0x110000)
    mu.mem_write(loadseg * 16, img)
    psp = loadseg - 0x10
    mu.mem_write(psp * 16, b'\xcd\x20')
    mu.mem_write(psp * 16 + 2, struct.pack('<H', 0x9FFF))
    mu.reg_write(UC_X86_REG_CS, loadseg + h[11])
    mu.reg_write(UC_X86_REG_IP, h[10])
    mu.reg_write(UC_X86_REG_SS, loadseg + h[7])
    mu.reg_write(UC_X86_REG_SP, h[8])
    mu.reg_write(UC_X86_REG_DS, psp)
    mu.reg_write(UC_X86_REG_ES, psp)
    st = {'cs': None, 'n': 0}
    def code(mu, addr, sz, ud):
        cs = mu.reg_read(UC_X86_REG_CS)
        if cs != st['cs']:
            st['cs'] = cs
            st['n'] += 1
            if st['n'] == NT:
                mu.emu_stop()
    mu.hook_add(UC_HOOK_CODE, code)
    mu.emu_start((loadseg + h[11]) * 16 + h[10], 0, count=50_000_000)
    return mu

ma = run_to(A, (ecs, eip))
mb = run_to(B, (ecs, eip))
ss = ma.reg_read(UC_X86_REG_SS) - A
sp = ma.reg_read(UC_X86_REG_SP)
print('entry %04X:%04X  ss:sp %04X:%04X' % (ecs, eip, ss, sp))
N = 0x80000
da = bytes(ma.mem_read(A * 16, N))
db = bytes(mb.mem_read(B * 16, N))
rel = []
end = 0
for i in range(N - 1):
    if da[i] != db[i]:
        end = i
for i in range(0, N - 1):
    wa = da[i] | da[i + 1] << 8
    wb = db[i] | db[i + 1] << 8
    if wa != wb:
        if (wb - wa) & 0xFFFF == B - A:
            rel.append(i)
# end of the unpacked image: last nonzero byte
last = max(i for i in range(N) if da[i])
print('last nonzero', hex(last), 'relocs', len(rel))
# filter out overlapping relocations (i, i+1)
out = []
for r in rel:
    if out and r == out[-1] + 1:
        continue
    out.append(r)
print('relocs', len(out))
body = bytearray(da[:last + 1])
for r in out:
    v = body[r] | body[r + 1] << 8
    v = (v - A) & 0xFFFF
    body[r:r + 2] = struct.pack('<H', v)
hsize = (28 + 4 * len(out) + 15) // 16 * 16
hsize = (hsize + 511) // 512 * 512
total = hsize + len(body)
hd = struct.pack('<14H', 0x5A4D, total % 512, (total + 511) // 512, len(out), hsize // 16,
                 0x1000, 0xFFFF, ss, sp, 0, eip, ecs, 28, 0)
rt = b''.join(struct.pack('<HH', r & 0xF, r >> 4) for r in out)
data = hd + rt
data += b'\0' * (hsize - len(data)) + bytes(body)
open(os.path.join(ROOT, 'DIGGER.BIN'), 'wb').write(data)
print('wrote DIGGER.BIN', len(data))
