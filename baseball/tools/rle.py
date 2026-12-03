# Background RLE unpack (same rules as 114e:4812 / 47b1): top two bits 11 = repeat the next byte (low 6 bits) times
#   row width wb bytes, h rows.  Returns the unpacked bytes and the start offset of the next picture.
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def decode(data, si, wb, h):
    out = bytearray()
    for row in range(h):
        cx = wb
        while cx > 0:
            b = data[si]; si += 1
            if b & 0xC0 == 0xC0:
                n = b & 0x3F
                v = data[si]; si += 1
                while True:
                    out.append(v); cx -= 1; n = (n - 1) & 0xFF
                    if n == 0:
                        break
                cx += 1
            else:
                out.append(b)
            cx -= 1
    return out, si


if __name__ == '__main__':
    import image
    base = 0x0C72 * 16
    data = image.IMG[base:base + 0x10000]
    si = 0
    while si < 0xB910:
        try:
            o, n = decode(data, si, 0x34, 152)
        except IndexError:
            break
        print('big %04x -> %04x (%d bytes)' % (si, n, n - si))
        si = n
