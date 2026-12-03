# Reads the original shape table (6e10) and font table (726f) + shows them on one sheet
#   python tools/shapes.py  -> tools/shapes.png (numbered shape collection)
#   shape: [width (bytes), height] + height x width bytes (CGA 2bpp, first row is the bottom)
import os, struct
HERE = os.path.dirname(os.path.abspath(__file__))
IMG = bytes(0x100) + open(os.path.join(HERE, '..', 'HHMACK.COM'), 'rb').read()
PAL = [(0, 0, 0), (85, 255, 255), (255, 85, 255), (255, 255, 255)]


def w(a):
    return struct.unpack('<H', IMG[a:a + 2])[0]


def shape_at(p):
    """-> (width in pixels, height, pixels[y][x] (top is 0))"""
    bw, h = IMG[p], IMG[p + 1]
    rows = []
    for r in range(h):
        row = []
        for b in IMG[p + 2 + r * bw:p + 2 + (r + 1) * bw]:
            row += [(b >> 6) & 3, (b >> 4) & 3, (b >> 2) & 3, b & 3]
        rows.append(row)
    rows.reverse()
    return bw * 4, h, rows


NSHAPE = 128
SHAPES = [w(0x6E10 + 2 * i) for i in range(NSHAPE)]


def glyph(i):
    p = w(0x726F + 2 * i)
    h = IMG[p + 1]
    rows = []
    for r in range(h):
        b0, b1 = IMG[p + 2 + 2 * r], IMG[p + 3 + 2 * r]
        rows.append([(b0 >> 6) & 3, (b0 >> 4) & 3, (b0 >> 2) & 3, b0 & 3, (b1 >> 6) & 3, (b1 >> 4) & 3,
                     (b1 >> 2) & 3, b1 & 3])
    rows.reverse()
    return 8, h, rows


if __name__ == '__main__':
    from PIL import Image, ImageDraw
    seen = {}
    cells = []
    for i, p in enumerate(SHAPES):
        if p in seen:
            continue
        seen[p] = i
        cells.append(('%d' % i, shape_at(p)))
    for i in range(64):
        cells.append(('g%d' % i, glyph(i)))
    S = 3
    W = 1400
    x = y = 4
    rowh = 0
    pos = []
    for name, (sw, sh, px) in cells:
        cw = max(sw * S, 30) + 6
        if x + cw > W:
            x = 4; y += rowh + 14; rowh = 0
        pos.append((x, y))
        x += cw
        rowh = max(rowh, sh * S)
    im = Image.new('RGB', (W, y + rowh + 20), (40, 40, 60))
    d = ImageDraw.Draw(im)
    for (name, (sw, sh, px)), (x, y) in zip(cells, pos):
        d.text((x, y), name, fill=(255, 255, 0))
        for yy in range(sh):
            for xx in range(sw):
                c = px[yy][xx]
                d.rectangle([x + xx * S, y + 11 + yy * S, x + xx * S + S - 1, y + 11 + yy * S + S - 1],
                            fill=PAL[c] if c else (20, 20, 30))
    im.save(os.path.join(HERE, 'shapes.png'))
    print(len(cells), 'cells')
