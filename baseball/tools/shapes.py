# Collects every shape passed to sprite drawing (114e:4331) + a shape sheet image
#   BBGAME=ball python tools/shapes.py script ticks [script ticks ...]  -> tools/_shapes.txt, _shapes.png
#   arguments (CS-side variables): [8] byte x, [a] row y, [c] pixel x (low two bits = shift), [e] width (pixels), [f] height
#   shape data: segment cs:[6] (=1803) : DI, one row = width/4 bytes (2-bit pixels)
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image, emu
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *

L = image.LOADSEG
CSEG = L + 0x114E
seen = {}
calls = []


def hk(mu, addr, size, ud):
    cs = CSEG * 16
    rd = lambda o: struct.unpack('<H', mu.mem_read(cs + o, 2))[0]
    di = mu.reg_read(UC_X86_REG_DI)
    seg = rd(6)
    x8, ya, xc, we = rd(8), rd(0xA), rd(0xC), rd(0xE)
    w, h = we & 0xFF, we >> 8
    dst = rd(0x69C9), rd(0x69CB)
    key = (seg, di)
    if key not in seen:
        data = bytes(mu.mem_read(seg * 16 + di, (w // 4) * h)) if w and h else b''
        seen[key] = (w, h, data, set())
    seen[key][3].add(dst)
    calls.append((m.ticks, di, x8, ya, xc, w, h, dst))


for k in range(1, len(sys.argv), 2):
    m = emu.Machine(keys=emu.parse_keys(sys.argv[k]))
    m.mu.hook_add(UC_HOOK_CODE, hk, None, CSEG * 16 + 0x4331, CSEG * 16 + 0x4331)
    print(sys.argv[k], m.run(int(sys.argv[k + 1])))
H = image.HERE
with open(os.path.join(H, '_shapes.txt'), 'w') as f:
    for (seg, di), (w, h, data, dsts) in sorted(seen.items()):
        f.write('%04x:%04x w %d h %d dst %s\n' % (seg - L, di, w, h, ' '.join('%04x:%04x' % d for d in sorted(dsts))))
    f.write('\n# calls (tick di x8 ya xc w h dst)\n')
    for c in calls[:400]:
        f.write('%d %04x %04x %04x %04x %d %d %04x:%04x\n' % (c[:7] + c[7]))
print(len(seen), 'shapes')
from PIL import Image, ImageDraw
pal = [(40, 40, 40), (85, 255, 85), (255, 85, 85), (255, 255, 85)]
items = sorted(seen.items())
cellw = 64
cols = 16
rows = (len(items) + cols - 1) // cols
im = Image.new('RGB', (cols * cellw, rows * 72), (0, 0, 60))
d = ImageDraw.Draw(im)
for n, ((seg, di), (w, h, data, dsts)) in enumerate(items):
    ox, oy = (n % cols) * cellw + 2, (n // cols) * 72 + 10
    d.text((ox, oy - 10), '%04x' % di, fill=(200, 200, 200))
    bw = w // 4
    for y in range(min(h, 60)):
        for x in range(min(w, 60)):
            b = data[y * bw + x // 4]
            v = (b >> (6 - 2 * (x & 3))) & 3
            if v:
                im.putpixel((ox + x, oy + y), pal[v])
im = im.resize((im.width * 2, im.height * 2), Image.NEAREST)
im.save(os.path.join(image.ROOT, '_shapes.png'))
