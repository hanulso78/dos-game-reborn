# Render frames of a .bin (arun/hosttest) as images:  python tools/shot.py result.png a.bin:frame [b.bin:frame ...]
# Several are placed side by side; with two, a third panel shows the differing pixels in red.
import sys
from PIL import Image

REC = 7 + 0xA60 + 0x4000
PAL = [(0, 0, 0), (0, 170, 170), (170, 0, 170), (170, 170, 170)]


def cga(fn, n):
    with open(fn, 'rb') as f:
        f.seek((n - 1) * REC + 7 + 0xA60)
        return f.read(0x4000)


def pix(c, x, y):
    return (c[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)] >> (6 - 2 * (x & 3))) & 3


def render(c):
    im = Image.new('RGB', (320, 200))
    p = im.load()
    for y in range(200):
        for x in range(320):
            p[x, y] = PAL[pix(c, x, y)]
    return im


out = sys.argv[1]
cs = []
for a in sys.argv[2:]:
    fn, n = a.rsplit(':', 1)
    cs.append(cga(fn, int(n)))
ims = [render(c) for c in cs]
if len(cs) == 2:
    d = Image.new('RGB', (320, 200))
    p = d.load()
    for y in range(200):
        for x in range(320):
            a, b = pix(cs[0], x, y), pix(cs[1], x, y)
            p[x, y] = (255, 0, 0) if a != b else tuple(v // 3 for v in PAL[a])
    ims.append(d)
W = Image.new('RGB', (322 * len(ims), 200), (60, 60, 60))
for i, im in enumerate(ims):
    W.paste(im, (i * 322, 0))
W.resize((W.width * 2, W.height * 2), Image.NEAREST).save(out)
