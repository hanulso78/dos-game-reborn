# One sheet: the sprites from tools/_sprites.txt (+ chains) in CGA palette 0 -> _sheet.png
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image
from PIL import Image, ImageDraw

D = image.DSEG * 16
def spr(si):
    a = D + si
    nxt, h, w = struct.unpack('<HBB', bytes(image.IMG[a:a + 4]))
    return nxt, h, w, bytes(image.IMG[a + 4:a + 4 + h * w])

ids = set()
for ln in open(os.path.join(image.HERE, '_sprites.txt')):
    ids.add(int(ln.split()[0], 16))
# follow digit chains
for s in list(ids):
    n = spr(s)[0]
    k = 0
    while n and n not in ids and k < 20 and spr(n)[1] < 60 and spr(n)[2] < 20:
        ids.add(n)
        n = spr(n)[0]
        k += 1
ids = sorted(i for i in ids if spr(i)[2] <= 8)
PAL = [(0, 0, 170), (0, 170, 0), (170, 0, 0), (170, 85, 0)]
S = 4
W = Image.new('RGB', (1400, 1100), (40, 40, 40))
dr = ImageDraw.Draw(W)
x = y = 4
rowh = 0
for i in ids:
    nxt, h, w, d = spr(i)
    im = Image.new('RGB', (w * 4, h))
    for yy in range(h):
        for xb in range(w):
            b = d[yy * w + xb]
            for k in range(4):
                im.putpixel((xb * 4 + k, yy), PAL[(b >> (6 - 2 * k)) & 3])
    im = im.resize((w * 4 * S, h * S), Image.NEAREST)
    if x + im.width > 1390:
        x = 4
        y += rowh + 14
        rowh = 0
    W.paste(im, (x, y + 12))
    dr.text((x, y), '%04x' % i, fill=(255, 255, 255))
    x += max(im.width, 30) + 8
    rowh = max(rowh, im.height)
W.crop((0, 0, 1400, y + rowh + 16)).save(os.path.join(image.ROOT, '_sheet.png'))
print(' '.join('%04x' % i for i in ids))
