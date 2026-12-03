# Compare per-frame state of the original (arun.py) and the C version (hosttest)
#   python tools/adiff.py emu.bin host.bin [--all]
import sys, struct

REC = 7 + 0xA60 + 0x4000
# DS offsets to compare: initialized game variables + BSS game variables (excluding image pointers, file handles, old vectors)
PTRS = set()
for o in list(range(0x966, 0x986, 2)) + list(range(0x994, 0x9B6, 2)) + [0x9BA, 0x9C2, 0x9DA, 0xA38, 0xA50] \
        + list(range(0x9EE, 0xA0E, 2)) + list(range(0xA18, 0xA38, 2)):
    PTRS.update((o, o + 1))
PTRS.update(range(0xA47, 0xA4B))
CMP = [o for o in list(range(0x9E, 0x250)) + list(range(0x986, 0xA50)) if o not in PTRS]
NAMES = {0x986: 'ball_cnt', 0x988: 'bvx', 0x98A: 'by', 0x98C: 'px0', 0x98E: 'px1', 0x990: 'plastx0',
         0x992: 'plastx1', 0x9B6: 'bvy', 0x9B8: 'ai_state', 0x9BC: 'hitshift', 0x9BE: 'pose0', 0x9C0: 'pose1',
         0x9C4: 'boldy', 0x9C6: 'bx', 0x9C8: 'inL0', 0x9CA: 'inR0', 0x9CC: 'inJ0', 0x9CE: 'inL1', 0x9D0: 'inR1',
         0x9D2: 'inJ1', 0x9D4: 'quit', 0x9D6: 'side', 0x9D8: 'server', 0x9DC: 'hits', 0x9DE: 'touch0',
         0x9E0: 'touch1', 0x9E2: 'rnd', 0x9E4: 'py0', 0x9E6: 'py1', 0x9E8: 'jump0', 0x9EA: 'jump1', 0x9EC: 'byf',
         0xA0E: 'ball_xor', 0xA10: 'score0', 0xA12: 'score1', 0xA14: 'serve_side', 0xA3A: 'boldx',
         0xA3C: 'ball_anim', 0xA3E: 'ai_style', 0xA40: 'bxf', 0xA42: 'joy_max', 0xA44: 'joy_center',
         0xA4B: 'serving', 0xA4D: 'minby', 0x24E: 'sound_on'}


def name(o):
    for b in (o, o - 1):
        if b in NAMES:
            return NAMES[b]
    return 'DS:%04X' % o


def frames(fn):
    d = open(fn, 'rb').read()
    for i in range(0, len(d) - REC + 1, REC):
        yield d[i:i + REC]


def main():
    a, b = sys.argv[1], sys.argv[2]
    showall = '--all' in sys.argv
    n = bad = 0
    for ra, rb in zip(frames(a), frames(b)):
        n += 1
        fa, sa, pa = struct.unpack('<IBH', ra[:7])
        fb, sb, pb = struct.unpack('<IBH', rb[:7])
        da, db = ra[7:7 + 0xA60], rb[7:7 + 0xA60]
        ca, cb = ra[7 + 0xA60:], rb[7 + 0xA60:]
        msgs = []
        if sa != sb or (sa and pa != pb):
            msgs.append('sound emu %d/%d host %d/%d' % (sa, pa, sb, pb))
        dv = sorted(set(name(o) for o in CMP if da[o] != db[o]))
        for nm in dv[:12]:
            o = [k for k, v in NAMES.items() if v == nm]
            if o:
                o = o[0]
                msgs.append('%s emu %d host %d' % (nm, struct.unpack('<h', da[o:o + 2])[0], struct.unpack('<h', db[o:o + 2])[0]))
            else:
                msgs.append(nm)
        cd = [i for i in range(0x4000) if ca[i] != cb[i]]
        if cd:
            i = cd[0]
            y = (i // 0x2000) + 2 * ((i % 0x2000) // 80)
            msgs.append('screen %d bytes, first %04X (y=%d xb=%d) emu %02X host %02X' % (len(cd), i, y, (i % 0x2000) % 80, ca[i], cb[i]))
        if msgs:
            bad += 1
            print('frame %d: ' % fa + '; '.join(msgs))
            if not showall:
                break
    print('%d frames compared, %d differ' % (n, bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
