# Compare loader screens: emulator PNG (640x400, tools/lshots.py) vs DOSBox BMP (320x200)
#   python tools/lcmp.py emu.png dos.bmp [diff.png]
import sys
from PIL import Image
REF = [(0, 0, 0), (85, 255, 85), (255, 85, 85), (255, 255, 85)]


def idx(im):
    im = im.convert('RGB')
    if im.size == (640, 400):
        im = im.resize((320, 200), Image.NEAREST)
    px = im.load()
    out = [[0] * 320 for _ in range(200)]
    for y in range(200):
        for x in range(320):
            c = px[x, y]
            out[y][x] = min(range(4), key=lambda i: sum((c[k] - REF[i][k]) ** 2 for k in range(3)))
    return out


a, b = idx(Image.open(sys.argv[1])), idx(Image.open(sys.argv[2]))
d = [(x, y) for y in range(200) for x in range(320) if a[y][x] != b[y][x]]
if not d:
    print('same')
else:
    xs = [p[0] for p in d]; ys = [p[1] for p in d]
    print('%d diffs, box x %d..%d y %d..%d' % (len(d), min(xs), max(xs), min(ys), max(ys)))
    if len(sys.argv) > 3:
        im = Image.new('RGB', (960, 200))
        px = im.load()
        for y in range(200):
            for x in range(320):
                px[x, y] = REF[a[y][x]]
                px[x + 320, y] = REF[b[y][x]]
                px[x + 640, y] = (255, 255, 255) if a[y][x] != b[y][x] else (0, 0, 0)
        im.resize((1920, 400), Image.NEAREST).save(sys.argv[3])
