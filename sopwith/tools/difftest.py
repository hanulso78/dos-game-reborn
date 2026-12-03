# run the original (emu.py) and the C version (hosttest.exe) on the same recording and compare every frame
#   python tools/difftest.py recording.his frames [game args...]
# stops at the first differing frame and prints the differing fields.  Screen/buffer/ground are compared by CRC;
# if they differ, both sides' memory is saved as test/diff_*.bin.
import sys, os, struct, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu, state

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


POKE = int(os.environ.get('SW_POKE', '0'))


def load_keys(path):
    ks = []
    for ln in open(path):
        p = ln.split()
        if len(p) == 3:
            ks.append((int(p[0]), p[1], int(p[2], 16)))
    return sorted(ks, key=lambda k: k[0])


def host_records(hist, n, args, full=None):
    out = os.path.join(ROOT, 'test', 'host.bin')
    cmd = [os.path.join(ROOT, 'hosttest.exe'), hist, str(n), out] + args
    env = dict(os.environ)
    if full:
        env['SW_FULL'] = str(full)
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, env=env)
    sys.stderr.write(r.stderr)
    d = open(out, 'rb').read()
    recs, p = [], 0
    while p < len(d):
        k = struct.unpack_from('<i', d, p)[0]
        recs.append(struct.unpack_from('<%dI' % k, d, p + 4))
        p += 4 + 4 * k
    return recs


def run(hist, n, args, quiet=False):
    host = host_records(hist, n, args)
    m = emu.Machine(args + ['-v', 'test.his'], {'test.his': open(hist, 'rb').read()})
    if os.environ.get('SW_KEYS'):
        m.keys = load_keys(os.environ['SW_KEYS'])
    frames = []
    mems = {}

    def fr(mm):
        frames.append(state.record(mm))
        k = len(frames)
        if k <= len(host) and list(frames[-1][1]) != list(host[k - 1]) and not mems:
            mems[k] = state.memory(mm)
        if POKE and k == POKE:
            mm.mu.mem_write(emu.DSEG * 16 + 0x25DB, struct.pack('<H', 1))     # numtarg[1] = 1
        if len(frames) >= n:
            mm.stop()
    m.on_frame = fr
    res = m.run()
    if not quiet:
        print('emu: %s, %d frames / host: %d frames' % (res, len(frames), len(host)))
    for i, ((names, rec), h) in enumerate(zip(frames, host)):
        if len(rec) != len(h):
            print('frame %d: record length %d vs %d' % (i + 1, len(rec), len(h)))
            return False
        diffs = [(names[k], rec[k], h[k]) for k in range(len(rec)) if rec[k] != h[k]]
        if diffs:
            print('frame %d (gamecount %d): %d differences' % (i + 1, rec[names.index('gamecount')], len(diffs)))
            for d in diffs[:40]:
                print('   %-24s orig %08X  c %08X' % d)
            if any(d[0].startswith('crc.') for d in diffs) and (i + 1) in mems:
                open(os.path.join(ROOT, 'test', 'diff_orig.bin'), 'wb').write(mems[i + 1])
                host_records(hist, i + 1, args, full=i + 1)
                os.replace(os.path.join(ROOT, 'host_mem.bin'), os.path.join(ROOT, 'test', 'diff_c.bin'))
                print('   memory saved: test/diff_orig.bin, test/diff_c.bin')
            return False
    k = min(len(frames), len(host))
    if len(frames) != len(host):
        print('frame count differs: orig %d, c %d' % (len(frames), len(host)))
        return False
    print('same for %d frames' % k)
    return True


if __name__ == '__main__':
    run(sys.argv[1], int(sys.argv[2]), sys.argv[3:] or ['-c', '-k', '-i'])
