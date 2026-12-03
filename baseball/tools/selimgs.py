# Collect SELECT pictures: RLE unpack (0000:2357, DS:SI -> B800:DI) and face photos (0000:2607, DS:SI 92x70 -> B800:0)
#   BBGAME=sel python tools/selimgs.py script ticks [script ticks ...]
#   -> sel/<kind>_<SI>.png (whole CGA screen after it finishes, values 0..3) + mask of pixels that picture wrote sel/<..>.mask, tools/_selimgs.txt
import sys, os, struct
os.environ['BBGAME'] = 'sel'
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image, emu
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.x86_const import *
from PIL import Image

L = image.LOADSEG
OUT = os.path.join(image.ROOT, 'sel')
os.makedirs(OUT, exist_ok=True)
cur = [None]
written = set()
seen = {}


def entry(mu, addr, size, ud):
    cur[0] = (ud, mu.reg_read(UC_X86_REG_SI), mu.reg_read(UC_X86_REG_DS) - L, mu.reg_read(UC_X86_REG_DI))
    written.clear()


def wr(mu, access, addr, size, value, ud):
    if cur[0]:
        for k in range(size):
            written.add(addr + k - 0xB8000)


def leave(mu, addr, size, ud):
    if not cur[0]:
        return
    kind, si, ds, di = cur[0]
    cur[0] = None
    key = (kind, si)
    if key in seen:
        return
    seen[key] = (m.ticks, ds, di, m.cga_color)
    v = bytes(mu.mem_read(0xB8000, 0x4000))
    im = Image.new('P', (320, 200))
    mask = bytearray(64000)
    for y in range(200):
        for x in range(320):
            o = (y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)
            im.putpixel((x, y), (v[o] >> (6 - 2 * (x & 3))) & 3)
            if o in written:
                mask[y * 320 + x] = 1
    im.putpalette(sum(emu.cga_rgb(m.cga_mode, m.cga_color), ()) + (0,) * (768 - 12))
    im.save(os.path.join(OUT, '%s_%04x.png' % (kind, si)))
    open(os.path.join(OUT, '%s_%04x.mask' % (kind, si)), 'wb').write(mask)


for k in range(1, len(sys.argv), 2):
    m = emu.Machine(keys=emu.parse_keys(sys.argv[k]))
    for kind, a, r in (('rle', 0x2357, 0x2384), ('face', 0x2607, 0x262B)):
        m.mu.hook_add(UC_HOOK_CODE, entry, kind, L * 16 + a, L * 16 + a)
        m.mu.hook_add(UC_HOOK_CODE, leave, kind, L * 16 + r, L * 16 + r)
    m.mu.hook_add(UC_HOOK_MEM_WRITE, wr, None, 0xB8000, 0xBBFFF)
    print(sys.argv[k], m.run(int(sys.argv[k + 1])))
with open(os.path.join(image.HERE, '_selimgs.txt'), 'w') as f:
    for (kind, si), (t, ds, di, col) in sorted(seen.items()):
        f.write('%s %04x ds %04x di %04x tick %d color %02x\n' % (kind, si, ds, di, t, col))
print(open(os.path.join(image.HERE, '_selimgs.txt')).read())
