# Read the original picture files (BKGR0..9, SLC, TETRIS.TTL) -> 320x200 array of CGA pixel values (0..3)
#   BKGR/SLC : 2-byte header (width in bytes, rows) + bytes.  If the top two bits are 11,
#              repeat (low 6 bits) times; the next byte is the value (same rule as the original 04B1)
#   TETRIS.TTL : 4-byte header (width 320, rows 200) + 16000 uncompressed bytes
import os

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def unrle(data, n):
    out = bytearray()
    i = 0
    left = n
    while left > 0 and i < len(data):
        b = data[i]
        i += 1
        left -= 1
        if (b & 0xC0) == 0xC0:
            c = b & 0x3F
            v = data[i]
            i += 1
            left -= 1
            out += bytes([v]) * c
        else:
            out.append(b)
    return bytes(out)


def load_raw(name):
    """(16000-byte array, width in bytes) - four pixels per CGA byte"""
    d = open(os.path.join(ROOT, name), 'rb').read()
    if name.upper().endswith('.TTL'):
        return d[4:4 + 16000], 80
    w, h = d[0], d[1]
    body = d[2:]
    if len(body) == w * h:
        return body, w
    return unrle(body, len(body))[:w * h], w


def load(name):
    """320x200 array of pixel values (row-major, values 0..3)"""
    raw, w = load_raw(name)
    px = bytearray(320 * 200)
    for y in range(200):
        row = raw[y * w:(y + 1) * w]
        for x in range(320):
            b = row[x >> 2] if (x >> 2) < len(row) else 0
            px[y * 320 + x] = (b >> (6 - 2 * (x & 3))) & 3
    return px


def save_png(px, fn, pal=((0, 0, 0), (0, 170, 170), (170, 0, 0), (170, 170, 170))):
    from PIL import Image
    im = Image.new('RGB', (320, 200))
    ip = im.load()
    for y in range(200):
        for x in range(320):
            ip[x, y] = pal[px[y * 320 + x]]
    im.save(fn)


if __name__ == '__main__':
    import sys
    for n in sys.argv[1:]:
        px = load(n)
        save_png(px, os.path.join(ROOT, 'tools', '_pic_%s.png' % n.replace('.', '_')))
        print(n, 'ok')
