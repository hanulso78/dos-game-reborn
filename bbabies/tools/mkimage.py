# The original EXE as loaded at LOADSEG (relocations applied) as a C array: bbimg.c
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image

img = bytearray(image.GIMG)
for r in image.RELOC:
    v = struct.unpack('<H', img[r:r + 2])[0]
    img[r:r + 2] = struct.pack('<H', (v + image.LOADSEG) & 0xFFFF)
n = len(img)
while n and img[n - 1] == 0:
    n -= 1
h = image.GH
out = ['/* bbimg.c - %s as loaded at LOADSEG (%04X) (made by tools/mkimage.py) */' % (image.EXE, image.LOADSEG),
       '#include <stdint.h>',
       'const uint32_t bb_img_len = %d;' % n,
       '/* CS IP SS SP (relative to LOADSEG), minimum allocation (paragraphs), image size (paragraphs) */',
       'const uint16_t bb_img_regs[6] = {0x%04x, 0x%04x, 0x%04x, 0x%04x, 0x%04x, 0x%04x};' % (
           h[11], h[10], h[7], h[8], h[5], (len(image.GIMG) + 15) // 16),
       'const uint8_t bb_img[%d] = {' % n]
for k in range(0, n, 32):
    out.append(','.join(str(b) for b in img[k:min(k + 32, n)]) + ',')
out.append('};')
open(os.path.join(image.ROOT, 'bbimg.c'), 'w', newline='\n').write('\n'.join(out) + '\n')
print('bbimg.c %d bytes' % n)
