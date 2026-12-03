# Extract the original game images (CGA 2-bit images inside DS) as PNG (for reference)
#   python tools/origsprites.py  -> tools/orig_sprites.png
import os
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
G = open(os.path.join(HERE, '..', 'GAME.BIN'), 'rb').read()
D = G[0x8E70:]
PAL = [(0, 0, 0), (0, 170, 0), (170, 0, 0), (170, 85, 0)]      # palette 0 dark colors

# (name, image, mask, width bytes, height)
SPR = []
def add(name, img, mask, w, h):
    SPR.append((name, img, mask, w, h))

for k, a in enumerate([0x18d6, 0x198c, 0x1a06, 0x1a80, 0x1afa, 0x1b74, 0x1bee]):
    add('bag%d' % k, a, a + 0x3d, 4, 15)
for k, a in enumerate([0x1dd0, 0x1e4a, 0x1ec4]):
    add('nob%d' % k, a, a + 0x3d, 4, 15)
add('nobdie', 0x1f3e, 0x1f7b, 4, 15)
for k, a in enumerate([0x1ff4, 0x20aa, 0x2160]):
    add('hobR%d' % k, a, a + 0x3d, 4, 15)
add('hobRdie', 0x2216, 0x2253, 4, 15)
for k, a in enumerate([0x22cc, 0x2382, 0x2438]):
    add('hobL%d' % k, a, a + 0x3d, 4, 15)
add('hobLdie', 0x24ee, 0x2527, 4, 14)
for k, a in enumerate([0x2c58, 0x2cd2, 0x2d4c, 0x2dc6, 0x2e40, 0x2eba]):
    add('digR%d' % k, a, a + 0x3d, 4, 15)
for k, a in enumerate([0x2f34, 0x2fae, 0x3028, 0x30a2, 0x311c, 0x3196]):
    add('digL%d' % k, a, a + 0x3d, 4, 15)
for k, a in enumerate([0x3210, 0x328a, 0x3340, 0x33ba, 0x3434, 0x34ea]):
    add('digU%d' % k, a, a + 0x3d, 4, 15)
for k, a in enumerate([0x3564, 0x35de, 0x3658, 0x36d2, 0x374c, 0x37c6]):
    add('digD%d' % k, a, a + 0x3d, 4, 15)
for k, a in enumerate([0x3840, 0x38ba, 0x3934, 0x39ae, 0x3a28, 0x3aa2]):
    add('digX%d' % k, a, a + 0x3d, 4, 15)
add('bonus', 0x2aec, 0x2b29, 4, 15)
for k, a in enumerate([0x2a2a, 0x2a56, 0x2a74, 0x2a92, 0x2ab0, 0x2ace]):
    add('fire%d' % k, a, a + 0xf, 2, 7)
add('emerald', 0x16e4, 0x170d, 4, 10)
add('emeraldX', 0x175e, 0x1787, 4, 10)
for k, a in enumerate([0x17b0, 0x1812, 0x1874]):
    add('life%d' % k, a, a + 0x31, 4, 12)
add('eatR', 0x2706, 0x272b, 2, 18)
add('eatL', 0x2750, 0x2775, 2, 18)
add('eatU', 0x279a, 0x27bf, 6, 6)
add('eatD', 0x27e4, 0x2809, 6, 6)
add('eatBD', 0x282e, 0x285f, 6, 8)
add('eatBL', 0x2890, 0x28b5, 6, 6)
for k, a in enumerate([0x28da, 0x2904, 0x292e, 0x2958, 0x2982, 0x29ac, 0x29d6, 0x2a00]):
    add('back%d' % (k + 1), a, a + 0x15, 5, 4)


def decode(a, w, h):
    px = []
    for y in range(h):
        row = []
        for xb in range(w):
            b = D[a + y * w + xb]
            for k in range(4):
                row.append((b >> (6 - 2 * k)) & 3)
        px.append(row)
    return px


if __name__ == '__main__':
    S = 6
    cols = 8
    cell = (20 * S + 10, 22 * S + 14)
    rows = (len(SPR) + cols - 1) // cols
    W = Image.new('RGB', (cols * cell[0], rows * cell[1]), (60, 60, 90))
    dr = ImageDraw.Draw(W)
    for i, (name, img, mask, w, h) in enumerate(SPR):
        cx, cy = (i % cols) * cell[0], (i // cols) * cell[1]
        p = decode(img, w, h)
        m = decode(mask, w, h)
        for y in range(h):
            for x in range(w * 4):
                if m[y][x] == 3 and p[y][x] == 0:
                    continue            # transparent
                c = PAL[p[y][x]]
                dr.rectangle([cx + x * S, cy + y * S, cx + x * S + S - 1, cy + y * S + S - 1], fill=c)
        dr.text((cx, cy + h * S + 2), name, fill=(255, 255, 255))
    W.save(os.path.join(HERE, 'orig_sprites.png'))
    # font
    F = Image.new('RGB', (40 * 14 * 3, 2 * 16 * 3), (60, 60, 90))
    dr = ImageDraw.Draw(F)
    chars = [chr(c) for c in range(ord('A'), ord('Z') + 1)] + [chr(c) for c in range(ord('0'), ord('9') + 1)] + ['.', '_', ' ']
    for i, c in enumerate(chars):
        g = 0x6b6 + i * 0x27
        w, h = D[g], D[g + 1]
        p = decode(g + 2, w, h)
        for y in range(h):
            for x in range(w * 4):
                if p[y][x]:
                    dr.rectangle([(i % 20) * 42 + x * 3, (i // 20) * 48 + y * 3, (i % 20) * 42 + x * 3 + 2, (i // 20) * 48 + y * 3 + 2], fill=(255, 255, 255))
    F.save(os.path.join(HERE, 'orig_font.png'))
    print(len(SPR), 'sprites')
