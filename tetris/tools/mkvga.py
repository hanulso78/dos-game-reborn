# -*- coding: utf-8 -*-
"""Builds TTVGA.DAT, the picture bundle read by the remaster (TETVGA).

   python tools/mkvga.py

   Layout (all little-endian):
     "TTVGA1\0\0"            8 bytes
     u16 picture count
     768                     palette (r, g, b 0..63)
     8 x 64                  piece cell 8x8 colors
     per picture: name 16 bytes + 320x200 color indices 64000  ... compressed (run-length)
"""
import os, sys, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pal, pics, tiles, vgaart

ROOT = pics.ROOT


def pack(data):
    """simple run-length compression: 0x00..0x7F = n+1 literal bytes, 0x80..0xFF = next byte repeated (n-126) times"""
    out = bytearray()
    i = 0
    n = len(data)
    while i < n:
        j = i
        while j + 1 < n and data[j + 1] == data[i] and j - i < 127:
            j += 1
        run = j - i + 1
        if run >= 3:
            out.append(0x80 + run - 3)
            out.append(data[i])
            i += run
        else:
            j = i
            lit = bytearray()
            while j < n and len(lit) < 128:
                r = 1
                while j + r < n and data[j + r] == data[j] and r < 4:
                    r += 1
                if r >= 3:
                    break
                lit.append(data[j])
                j += 1
            out.append(len(lit) - 1)
            out += lit
            i = j
    return bytes(out)


def main():
    R = vgaart.recipes()
    out = bytearray(b'TTVGA1\0\0')
    out += struct.pack('<H', len(vgaart.NAMES))
    for c in pal.PAL:
        out += bytes(c)
    for t in tiles.build():
        out += bytes(t)
    for n in vgaart.NAMES:
        px = vgaart.render(n, R)
        body = pack(bytes(px))
        out += n.encode('ascii').ljust(16, b'\0')
        out += struct.pack('<I', len(body))
        out += body
        print('%-12s %6d -> %6d' % (n, len(px), len(body)))
    open(os.path.join(ROOT, 'TTVGA.DAT'), 'wb').write(bytes(out))
    print('TTVGA.DAT %d 바이트' % len(out))


if __name__ == '__main__':
    main()
