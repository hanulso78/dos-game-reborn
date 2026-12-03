# All AV.DAT images on one sheet (8x)
import struct, os
from PIL import Image
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
d = open(os.path.join(R, 'AV.DAT'), 'rb').read()
PAL = [(0, 0, 0), (0, 170, 170), (170, 0, 170), (170, 170, 170)]
sizes = [0x46, 0x46, 0x1a] + [0x10a, 0x10a, 0x132, 0x132] * 2 + [0xca] + [0x146] * 4 + [0xb6] * 4
o = 0; ims = []
for n in sizes:
    w, h = struct.unpack('<HH', d[o:o + 4]); bw = (w + 4) >> 2
    im = Image.new('RGB', (bw * 4, h + 1), (40, 40, 60))
    for y in range(h + 1):
        for x in range(bw * 4):
            b = d[o + 4 + y * bw + x // 4]
            im.putpixel((x, y), PAL[(b >> (6 - 2 * (x & 3))) & 3])
    ims.append(im); o += n
W = Image.new('RGB', (sum(i.width + 4 for i in ims), 100), (90, 90, 90))
x = 0
for i in ims:
    W.paste(i, (x, 0)); x += i.width + 4
W.resize((W.width * 4, W.height * 4), Image.NEAREST).save(os.path.join(R, 'tools', 'orig_sheet.png'))
