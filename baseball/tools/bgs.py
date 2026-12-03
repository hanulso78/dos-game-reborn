# Collect background pictures (RLE unpack): large window (114e:4812, 0c72:SI -> 208x152 @ 0,48) / small window (114e:47b1, DS:SI -> 104x152 @ 216,48)
#   BBGAME=ball python tools/bgs.py script ticks [script ticks ...]
#   -> tools/_bgs.txt (kind SI firsttick count), bg/<kind>_<SI>.png (raw CGA values 0..3, with palette)
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image, emu
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
from PIL import Image

L = image.LOADSEG
CSEG = L + 0x114E
OUT = os.path.join(image.ROOT, 'bg')
os.makedirs(OUT, exist_ok=True)
seen = {}
cur = [None]
PAL = {0: [(0, 0, 0), (85, 255, 85), (255, 85, 85), (255, 255, 85)], 1: [(0, 0, 0), (85, 255, 255), (255, 85, 255), (255, 255, 255)]}


def entry(mu, addr, size, ud):
    cur[0] = (ud, mu.reg_read(UC_X86_REG_SI), mu.reg_read(UC_X86_REG_DS))


def leave(mu, addr, size, ud):
    if not cur[0]:
        return
    kind, si, ds = cur[0]
    cur[0] = None
    key = (kind, si)
    if key in seen:
        seen[key][1] += 1
        return
    seen[key] = [m.ticks, 1]
    x0, w = (0, 208) if kind == 'big' else (216, 104)
    buf = bytes(mu.mem_read((L + 0x20) * 16, 0x4000))
    im = Image.new('P', (w, 152))
    for y in range(152):
        yy = y + 48
        for x in range(w):
            xx = x + x0
            b = buf[(yy & 1) * 0x2000 + (yy >> 1) * 80 + (xx >> 2)]
            im.putpixel((x, y), (b >> (6 - 2 * (xx & 3))) & 3)
    p = PAL[(m.cga_color >> 5) & 1]
    im.putpalette(sum(p, ()) + (0,) * (768 - 12))
    im.save(os.path.join(OUT, '%s_%04x.png' % (kind, si)))


for k in range(1, len(sys.argv), 2):
    m = emu.Machine(keys=emu.parse_keys(sys.argv[k]))
    for kind, a, r in (('big', 0x4812, 0x48F1), ('small', 0x47B1, 0x4811)):
        m.mu.hook_add(UC_HOOK_CODE, entry, kind, CSEG * 16 + a, CSEG * 16 + a)
        m.mu.hook_add(UC_HOOK_CODE, leave, kind, CSEG * 16 + r, CSEG * 16 + r)
    print(sys.argv[k], m.run(int(sys.argv[k + 1])))
with open(os.path.join(image.HERE, '_bgs.txt'), 'w') as f:
    for (kind, si), (t, n) in sorted(seen.items()):
        f.write('%s %04x %d %d\n' % (kind, si, t, n))
print(len(seen), 'backgrounds')
