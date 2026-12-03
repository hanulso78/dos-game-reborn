# Per-frame state comparison of the original (grun.py) and the port (hosttest)
#   python tools/gdiff.py emu.bin host.bin [number of differences to show]
import sys, struct, re, os

DSIZE, CSIZE = 0x5390, 0x4000
REC = 6 + DSIZE + CSIZE
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')

# Not compared: argv from startup code, sound (the timer interrupt changes it at any time), stack
SKIP_D = [(0x0000, 0x0046), (0x0248, 0x0255), (0x0647, 0x064b), (0x4566, 0x45e4)]
# "Level n" drawn by the loader with BGI (x 216..299, y 0..8)
def cga_skip(a):
    bank = a >> 13
    row = ((a & 0x1fff) // 80) * 2 + bank
    col = (a & 0x1fff) % 80
    return row <= 11 and 54 <= col < 80


def load_names():
    # macro name -> DS offset (from the #defines in the C source)
    names = {}
    for fn in os.listdir(ROOT):
        if not fn.endswith(('.c', '.h')):
            continue
        for ln in open(os.path.join(ROOT, fn), encoding='utf-8'):
            m = re.match(r'#define\s+(\w+)(\([^)]*\))?\s+D[WUBL]\((0x[0-9a-fA-F]+)', ln)
            if m:
                names.setdefault(int(m.group(3), 16), m.group(1))
    return names


def name(names, o):
    best = None
    for k, v in names.items():
        if k <= o and (best is None or k > best[0]):
            best = (k, v)
    if best and o - best[0] < 0x40:
        return '%s+%d' % (best[1], o - best[0]) if o != best[0] else best[1]
    return '?'


def main():
    a = open(sys.argv[1], 'rb').read()
    b = open(sys.argv[2], 'rb').read()
    show = int(sys.argv[3]) if len(sys.argv) > 3 else 30
    if '--sound' in sys.argv:
        del SKIP_D[2:]
        SKIP_D.append((0x0251, 0x0255))
        SKIP_D.append((0x0647, 0x064b))
    names = load_names()
    na, nb = len(a) // REC, len(b) // REC
    skip = bytearray(DSIZE)
    for s, e in SKIP_D:
        for k in range(s, e):
            skip[k] = 1
    cskip = bytes(1 if cga_skip(k) else 0 for k in range(CSIZE))
    n = min(na, nb)
    for f in range(n):
        ra = a[f * REC:(f + 1) * REC]
        rb = b[f * REC:(f + 1) * REC]
        ha = struct.unpack('<IcB', ra[:6])
        hb = struct.unpack('<IcB', rb[:6])
        da, db = ra[6:6 + DSIZE], rb[6:6 + DSIZE]
        ca, cb = ra[6 + DSIZE:], rb[6 + DSIZE:]
        dd = [k for k in range(DSIZE) if da[k] != db[k] and not skip[k]]
        cd = [k for k in range(CSIZE) if ca[k] != cb[k] and not cskip[k]]
        if ha[1] != hb[1] or dd or cd:
            print('frame %d: kind %s/%s  D diffs %d  CGA diffs %d' % (f + 1, ha[1], hb[1], len(dd), len(cd)))
            for k in dd[:show]:
                print('   DS:%04X %-24s emu %02X host %02X' % (k, name(names, k), da[k], db[k]))
            if cd:
                rows = sorted(set(((k & 0x1fff) // 80) * 2 + (k >> 13) for k in cd))
                cols = sorted(set((k & 0x1fff) % 80 for k in cd))
                print('   CGA rows %d..%d cols %d..%d' % (rows[0], rows[-1], cols[0] * 4, cols[-1] * 4 + 3))
            return 1
    print('same for %d frames (emu %d, host %d)' % (n, na, nb))
    return 0


if __name__ == '__main__':
    sys.exit(main())
