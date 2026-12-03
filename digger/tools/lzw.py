# LZW decompression of the loader (0744:03A9): 9..14-bit codes, 100h = clear dictionary, 101h = end
#   python tools/lzw.py   -> tools/blob0.bin blob1.bin blob2.bin
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
E = open(os.path.join(HERE, '..', 'DIGGER.BIN'), 'rb').read()
H = struct.unpack('<14H', E[:28])
B = E[H[4] * 16:]


def lzw(src):
    out = bytearray()
    pos = 0
    bitbuf = 0
    bitcnt = 0
    nbits = 9
    maxcode = (1 << nbits) - 1
    nextcode = 0x102
    prefix = {}
    suffix = {}
    first = True
    old = 0
    fin = 0

    def getcode():
        nonlocal pos, bitbuf, bitcnt
        while bitcnt <= 24:
            b = src[pos] if pos < len(src) else 0
            pos += 1
            bitbuf |= b << (24 - bitcnt)
            bitcnt += 8
        c = (bitbuf >> (32 - nbits)) & ((1 << nbits) - 1)
        bitbuf = (bitbuf << nbits) & 0xFFFFFFFF
        bitcnt -= nbits
        return c

    def expand(code):
        s = bytearray()
        n = 0
        while code > 0xFF:
            s.append(suffix[code])
            code = prefix[code]
            n += 1
            if n > 4000:
                raise ValueError('bad code')
        s.append(code)
        return bytes(reversed(s)), code

    while True:
        c = getcode()
        if c == 0x101:
            break
        if first:
            first = False
            old = c
            fin = c
            out.append(c)
            continue
        if c == 0x100:
            first = True
            nbits = 9
            nextcode = 0x102
            maxcode = (1 << nbits) - 1
            continue
        if c >= nextcode:
            s, f = expand(old)
            s = s + bytes([fin])
            f = s[0]
        else:
            s, f = expand(c)
        out += s
        fin = s[0]
        if nextcode <= maxcode:
            prefix[nextcode] = old
            suffix[nextcode] = fin
            nextcode += 1
            if nextcode == maxcode and nbits < 14:
                nbits += 1
                maxcode = (1 << nbits) - 1
        old = c
    return bytes(out), pos


if __name__ == '__main__':
    for k, off in enumerate([0x94, 0x849c, 0x93c4]):
        data, used = lzw(B[0x11af * 16 + off:])
        open(os.path.join(HERE, 'blob%d.bin' % k), 'wb').write(data)
        print('blob%d at 11AF:%04X: %d bytes from %d' % (k, off, len(data), used))
