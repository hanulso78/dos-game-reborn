# -*- coding: utf-8 -*-
"""Makes SKBVGA.DAT - the remaster's 256-color picture data

   python tools/mkvga.py [--sheet folder]      -> SKBVGA.DAT  (--sheet: also writes the painted pictures as PNG)

   Original pictures have 2 bits per pixel (CGA colors 0..3).  Here each picture gets its "desired RGB"
   (rules in tools/art.py), the RGB of all pictures is gathered and reduced to 240 colors (16..255) to make the palette,
   then converted to color indices.  0..15 are the CGA 16 colors as is (uncolored pixels and the text screen).

   See the skbvga.c header for the file layout.
"""
import os, sys, struct, warnings
warnings.filterwarnings('ignore', category=DeprecationWarning)
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.abspath(os.path.join(HERE, '..'))
import art

CGA16 = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170), (170, 85, 0),
         (170, 170, 170), (85, 85, 85), (85, 85, 255), (85, 255, 85), (85, 255, 255), (255, 85, 85),
         (255, 85, 255), (255, 255, 85), (255, 255, 255)]


def build():
    assets = art.all_assets()          # [(type, name, value, RGB picture (PIL), byte count or None)]
    # palette: gather all RGB in one picture and reduce
    total = sum(im.width * im.height for _, _, _, im, _ in assets)
    W = 1024
    H = (total + W - 1) // W
    big = Image.new('RGB', (W, H))
    px = big.load()
    k = 0
    for _, _, _, im, _ in assets:
        for p in im.getdata():
            px[k % W, k // W] = p
            k += 1
    q = big.quantize(colors=240, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    qp = (q.getpalette() + [0] * 720)[:240 * 3]
    used = sorted(set(q.getdata()))                 # indices actually used (may not be contiguous)
    pal = CGA16 + [tuple(qp[i * 3:i * 3 + 3]) if i in used else (0, 0, 0) for i in range(240)]
    cands = [16 + i for i in used]
    cache = {}

    def idx(rgb):
        if rgb in cache:
            return cache[rgb]
        best, bd = 16, 1 << 30
        for i in cands:
            c = pal[i]
            d = (c[0] - rgb[0]) ** 2 * 3 + (c[1] - rgb[1]) ** 2 * 4 + (c[2] - rgb[2]) ** 2 * 2
            if d < bd:
                best, bd = i, d
        cache[rgb] = best
        return best

    out = bytearray(b'SKBVGA1\0')
    for c in pal:
        out += bytes(v * 63 // 255 for v in c)
    for kind, name, val, im, nbytes in assets:
        data = bytes(idx(p) for p in im.getdata())
        out += kind.encode() + name.encode().ljust(12, b'\0') + struct.pack('<II', val, len(data)) + data
    for name, cols in art.THEMES.items():
        data = bytes(idx(c) for c in cols)
        out += b'T' + name.encode().ljust(12, b'\0') + struct.pack('<II', 0, len(data)) + data
    open(os.path.join(ROOT, 'SKBVGA.DAT'), 'wb').write(out)
    print('SKBVGA.DAT', len(out), 'bytes,', len(assets), 'assets')
    return pal, assets, idx


if __name__ == '__main__':
    pal, assets, idx = build()
    if '--sheet' in sys.argv:
        d = sys.argv[sys.argv.index('--sheet') + 1]
        os.makedirs(d, exist_ok=True)
        for kind, name, val, im, nb in assets:
            if kind == 'P':
                q = Image.new('RGB', im.size)
                q.putdata([pal[idx(p)] for p in im.getdata()])
                q.resize((im.width * 2, im.height * 2), Image.NEAREST).save(os.path.join(d, 'P_%s.png' % name))
