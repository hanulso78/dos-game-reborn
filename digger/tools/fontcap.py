# Capture the loader's BGI SMALL font (size 4) glyph by glyph -> tools/bgifont.txt, ../bgifont.c
#   Runs the loader in the emulator up to the first menu (after the font is set by settextstyle(2,0,4)),
#   then calls outtextxy(0000:41A6) directly to draw one glyph at a time and reads the dots from CGA memory.
import sys, os, struct
sys.path.insert(0, os.path.dirname(__file__))
from emu import *

STUB = 0x9800           # return point (hlt)
SBUF = 0x9810           # string


class M(Machine):
    def pop_key(self):
        self.stop()
        return Machine.pop_key(self)


m = M(keys=[(3000, 0x1C0D)])
print(m.run(300000000), m.where())
mu = m.mu
mu.mem_write(STUB * 16, b'\xf4')
ss = mu.reg_read(UC_X86_REG_SS)
sp0 = (mu.reg_read(UC_X86_REG_SP) - 0x200) & 0xFFFE


def out(x, y, s):
    mu.mem_write(0xB8000, bytes(0x4000))
    mu.mem_write(SBUF * 16, s.encode('latin1') + b'\0')
    sp = sp0
    for w in (SBUF, 0, y, x, STUB, 0):          # far char*, y, x, return point
        sp -= 2
        mu.mem_write(ss * 16 + sp, struct.pack('<H', w))
    mu.reg_write(UC_X86_REG_SP, sp)
    mu.reg_write(UC_X86_REG_CS, LOADSEG)
    mu.reg_write(UC_X86_REG_IP, 0x41A6)
    mu.emu_start(LOADSEG * 16 + 0x41A6, STUB * 16)
    v = m.rb(0xB8000, 0x4000)
    pts = set()
    for yy in range(200):
        base = (yy & 1) * 0x2000 + (yy >> 1) * 80
        for xx in range(320):
            if (v[base + (xx >> 2)] >> (6 - 2 * (xx & 3))) & 3:
                pts.add((xx, yy))
    return pts


X0, Y0 = 40, 40
glyph = {}
for c in range(32, 127):
    p = out(X0, Y0, chr(c))
    glyph[c] = {(x - X0, y - Y0) for x, y in p}
adv = {}
for c in range(32, 127):
    if not glyph[c]:
        continue
    pp = {(x - X0, y - Y0) for x, y in out(X0, Y0, chr(c) * 2)}
    for a in range(1, 30):
        if pp == glyph[c] | {(x + a, y) for x, y in glyph[c]}:
            adv[c] = a
            break
    else:
        print('no adv', chr(c))
# space: difference between "A A" and "AA"
pa = {(x - X0, y - Y0) for x, y in out(X0, Y0, 'A A')}
mx = max(x for x, y in pa)
adv[32] = mx - max(x for x, y in glyph[65]) - adv[65]
# check: does a long string equal the sum of the per-glyph advances
for test in ("Main Menu Digger's Loader version 2.9b <Enter>", "(full) 1.5 XT ~!@#$%^&*_+{}|:? ABCDEFGHIJKLMNOPQRSTUVWXYZ",
             "abcdefghijklmnopqrstuvwxyz 0123456789 []\/=-;,.`'\""):
    got = {(x - X0, y - Y0) for x, y in out(X0 - 30, Y0, test)}
    exp = set()
    cx = -30
    for ch in test:
        exp |= {(x + cx, y) for x, y in glyph[ord(ch)]}
        cx += adv[ord(ch)]
    print('string check', got == exp, len(got ^ exp), cx)
ys = [y for c in glyph for x, y in glyph[c]]
xs = [x for c in glyph for x, y in glyph[c]]
print('y range', min(ys), max(ys), 'x range', min(xs), max(xs))
with open(os.path.join(ROOT, 'bgifont.c'), 'w', encoding='utf-8') as f:
    f.write('/* The loader\'s BGI SMALL font, size 4 (captured from the emulator by tools/fontcap.py) */\n')
    f.write('/* Per glyph: width (advance to next glyph), dot count, dots (dx, dy) - (x, y) is the outtextxy reference point */\n')
    f.write('#include "bgi.h"\n\nconst signed char bgi_font_data[] = {\n')
    offs = []
    pos = 0
    for c in range(32, 127):
        pts = sorted(glyph[c], key=lambda p: (p[1], p[0]))
        offs.append(pos)
        row = [adv.get(c, 0), len(pts)] + [v for p in pts for v in p]
        pos += len(row)
        f.write('    ' + ', '.join(str(v) for v in row) + ',  /* %r */\n' % chr(c))
    f.write('};\nconst unsigned short bgi_font_off[95] = {\n')
    for i in range(0, 95, 12):
        f.write('    ' + ', '.join(str(o) for o in offs[i:i + 12]) + ',\n')
    f.write('};\n')
print('written')
if '--dbg' in sys.argv:
    s = "(full) 1.5 XT ~!@#$%^&*_+{}|:? ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    for n in range(1, len(s) + 1):
        got = {(x - X0, y - Y0) for x, y in out(X0 - 30, Y0, s[:n])}
        exp = set(); cx = -30
        for ch in s[:n]:
            exp |= {(x + cx, y) for x, y in glyph[ord(ch)]}
            cx += adv[ord(ch)]
        if got != exp:
            print('diverge at', n, repr(s[n-1]), 'adv', adv[ord(s[n-1])], 'prev', repr(s[n-2]), adv[ord(s[n-2])])
            print(sorted(got - exp)[:20]); print(sorted(exp - got)[:20])
            break
