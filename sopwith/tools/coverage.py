# summarize what happened in a comparison test record (test/host.bin)
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import difftest, emu, state

def names():
    m = emu.Machine(['-c', '-k', '-i', '-v', 't'], {'t': open(os.path.join(difftest.ROOT, 'test', 't1.his'), 'rb').read()})
    out = []
    def fr(mm):
        out.append(state.record(mm)[0]); mm.stop()
    m.on_frame = fr
    m.run()
    return out[0]

N = names()
ix = {n: i for i, n in enumerate(N)}
d = open(os.path.join(difftest.ROOT, 'test', 'host.bin'), 'rb').read()
p = 0
ev = {}
prev = None
def s16(v): return v - 0x10000 if v & 0x8000 else v
while p < len(d):
    k = struct.unpack_from('<i', d, p)[0]
    r = struct.unpack_from('<%dI' % k, d, p + 4)
    p += 4 + 4 * k
    if prev:
        if r[ix['numtarg1']] < prev[ix['numtarg1']]: ev['target destroyed'] = ev.get('target destroyed', 0) + 1
        if r[ix['gamenum']] != prev[ix['gamenum']]: ev['gamenum change'] = ev.get('gamenum change', 0) + 1
        if r[ix['goingsun']] and not prev[ix['goingsun']]: ev['win'] = ev.get('win', 0) + 1
        if s16(r[ix['gamecount']]) < s16(prev[ix['gamecount']]): pass
        for i in range(100):
            t = r[ix['obj%d.type' % i]]; st = r[ix['obj%d.state' % i]]; pst = prev[ix['obj%d.state' % i]]
            if t == 9 and st == 0x5B and pst == 6: ev['ox killed'] = ev.get('ox killed', 0) + 1
            if t == 7 and st == 0x5B and pst == 1: ev['flock hit'] = ev.get('flock hit', 0) + 1
            if t == 1 and st == 5 and pst != 5: ev['plane hit (idx %d)' % i] = ev.get('plane hit (idx %d)' % i, 0) + 1
            if t == 1 and st == 4 and pst != 4: ev['plane crash (idx %d)' % i] = ev.get('plane crash (idx %d)' % i, 0) + 1
        if r[ix['endsts0']] and not prev[ix['endsts0']]: ev['player end %d' % r[ix['endsts0']]] = ev.get('player end %d' % r[ix['endsts0']], 0) + 1
    prev = r
print('score', s16(prev[ix['obj0.score']]), 'gamenum', prev[ix['gamenum']], 'numtarg1', prev[ix['numtarg1']])
for k in sorted(ev): print('  %-24s %d' % (k, ev[k]))
