# View the loader data segment:  python tools/lds.py SEG OFF LEN [w|s]
#   w = 16-bit words, s = zero-terminated strings, otherwise hex+ascii
import sys, os, struct
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
HERE = os.path.dirname(os.path.abspath(__file__))
E = open(os.path.join(HERE, '..', 'DIGGER.BIN'), 'rb').read()
h = struct.unpack('<14H', E[:28])
B = E[h[4] * 16:]
seg, off, n = int(sys.argv[1], 16), int(sys.argv[2], 16), int(sys.argv[3], 16)
mode = sys.argv[4] if len(sys.argv) > 4 else 'x'
a = seg * 16 + off
d = B[a:a + n]
if mode == 'w':
    for i in range(0, n, 16):
        print('%04X: ' % (off + i) + ' '.join('%04X' % struct.unpack('<H', d[j:j + 2])[0] for j in range(i, min(i + 16, n - 1), 2)))
elif mode == 's':
    i = 0
    while i < n:
        j = d.find(b'\0', i)
        if j < 0:
            j = n
        print('%04X: %r' % (off + i, d[i:j].decode('cp866')))
        i = j + 1
else:
    for i in range(0, n, 16):
        c = d[i:i + 16]
        print('%04X: %-48s %s' % (off + i, c.hex(' '), ''.join(chr(x) if 32 <= x < 127 else '.' for x in c)))
