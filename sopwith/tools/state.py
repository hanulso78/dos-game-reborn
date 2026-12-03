# extracts one set of state from the original (emulator memory) in the same order as dump() in hosttest.c
import struct, zlib

OBJSZ = 0x6A
TOPOBJ, BOTOBJ, SAVEPL = 0x47E0, 0x484A, 0x462E
FNS = {0x5747, 0x5757, 0x577F, 0x57A3, 0x57B3, 0x57C3, 0x57E4, 0x57EB, 0x0DED, 0x120F,
       0x1B1D, 0x1BBE, 0x1DBE, 0x1EAE, 0x201C, 0x2077, 0x2153, 0x227D, 0x68EE, 0x26F4, 0x2722}
PTR_FIELDS = {0x20: 'o', 0x34: 'o', 0x36: 'o', 0x42: 's', 0x44: 'f', 0x46: 'f', 0x48: 'o',
              0x4A: 'o', 0x4E: 's', 0x66: 't', 0x14: 'b'}
NAMES = ['state', 'x', 'y', 'dx', 'dy', 'angle', 'orient', 'speed', 'accel', 'flaps', 'firing',
         'score', 'rounds', 'hitcount', 'updcount', 'life', 'owner', 'symhgt', 'symwdt', 'bombing',
         'bombs', 'clr', 'lx', 'ly', 'ldx', 'ldy', 'next', 'prev', 'index', 'oldx', 'oldy',
         'drawflg', 'delflg', 'oldsym', 'drawf', 'movef', 'xnext', 'xprev', 'crashcnt', 'newsym',
         'bdelay', 'home', 'u54', 'u56', 'u58', 'u5a', 'u5c', 'u5e', 'type', 'u62', 'athome',
         'tone', 'u68']


class State:
    def __init__(self, m):
        self.m = m
        self.objbase = m.w(0x462C)
        self.rec = []
        self.names = []

    def objref(self, v):
        if v == 0:
            return 0
        b = self.objbase
        if b <= v < b + 100 * OBJSZ and (v - b) % OBJSZ == 0:
            return 0x10000 + (v - b) // OBJSZ
        if v == TOPOBJ:
            return 0x20001
        if v == BOTOBJ:
            return 0x20002
        if SAVEPL <= v < SAVEPL + 4 * OBJSZ and (v - SAVEPL) % OBJSZ == 0:
            return 0x30000 + (v - SAVEPL) // OBJSZ
        return 0xDEAD0000

    @staticmethod
    def symref(v):
        if v < 0x100 or 0x169B <= v < 0x23D5:
            return v
        return 0xDEAD0000

    @staticmethod
    def fnref(v):
        return v if v == 0 or v in FNS else 0xDEAD0000

    @staticmethod
    def toneref(v):
        if v in (0, 1):
            return v
        if 0x4B48 <= v < 0x4E68 and (v - 0x4B48) % 8 == 0:
            return 0x50000 + (v - 0x4B48) // 8
        return 0xDEAD0000

    def put(self, name, v):
        self.names.append(name)
        self.rec.append(v & 0xFFFFFFFF)

    def W(self, name, off):
        self.put(name, self.m.w(off))

    def P(self, name, off):
        self.put(name, self.objref(self.m.w(off)))

    def obj(self, name, base):
        raw = struct.unpack('<53H', self.m.ds(base, OBJSZ))
        for i, v in enumerate(raw):
            k = PTR_FIELDS.get(i * 2)
            if k == 'o':
                v = self.objref(v)
            elif k == 's':
                v = self.symref(v)
            elif k == 'f':
                v = self.fnref(v)
            elif k == 't':
                v = self.toneref(v)
            elif k == 'b':
                v = 1 if v else 0
            if NAMES[i][0] == 'u':      # unused slot: uninitialized memory in the original (leftovers of the startup stack)
                v = 0
            self.put('%s.%s' % (name, NAMES[i]), v)


def record(m):
    s = State(m)
    for n, o in [('playmode', 0x25AD), ('gamecount', 0x25E3), ('gamenum', 0x25E7),
                 ('gmaxspeed', 0x25E9), ('gminspeed', 0x25EB), ('targrnge', 0x25ED),
                 ('numtarg0', 0x25D9), ('numtarg1', 0x25DB), ('playerkeys', 0x4604),
                 ('soundflg', 0x4610), ('displx', 0x461C), ('disprx', 0x461E), ('dispdx', 0x4620),
                 ('dispinit', 0x4628)]:
        s.W(n, o)
    for n, o in [('objbot', 0x47D6), ('objtop', 0x47D8), ('objfree', 0x47DA), ('deltop', 0x47DC),
                 ('delbot', 0x47DE)]:
        s.P(n, o)
    for i in range(4):
        s.P('compnear%d' % i, 0x48B4 + 2 * i)
    for i in range(4):
        s.W('endsts%d' % i, 0x48BC + 2 * i)
    for n, o in [('endcount', 0x48C4), ('player', 0x48C6), ('currobx', 0x48C8),
                 ('plyrplane', 0x48CA), ('compplane', 0x48CC), ('goingsun', 0x4B26),
                 ('forcdisp', 0x4B28), ('explseed', 0x4B2E), ('multtick', 0x4B34),
                 ('endstat', 0x4B36), ('maxcrash', 0x4B38), ('quitflg', 0x4B46),
                 ('savescore', 0x4F25), ('nocrashes', 0x4F27)]:
        s.W(n, o)
    s.P('objsmax', 0x07E1)
    for i in range(20):
        s.P('targets%d' % i, 0x25B1 + 2 * i)
    for i in range(100):
        for j, n in enumerate(('clr', 'x', 'y')):
            s.W('mapobj%d.%s' % (i, n), 0x48CE + 6 * i + 2 * j)
    s.W('topobj.x', 0x47E2)
    s.P('topobj.xnext', 0x4828)
    s.P('topobj.next', 0x4814)
    s.W('botobj.x', 0x484C)
    s.P('botobj.xprev', 0x4894)
    s.P('botobj.prev', 0x4880)
    s.W('sndtype', 0x09AF)
    s.W('sndparm', 0x09B1)
    s.P('sndobj', 0x09B3)
    s.W('curtone', 0x09B5)
    s.P('lastsobj', 0x09B7)
    s.put('tickfunc', s.fnref(m.w(0x09B9)))
    s.put('toneact', s.toneref(m.w(0x4E68)))
    s.put('tonefree', s.toneref(m.w(0x4E6A)))
    for n, o in [('numexpls', 0x4E6E), ('explpos', 0x4E70), ('expline', 0x4E72),
                 ('expltone', 0x4E74), ('expltick', 0x4E76), ('exploct', 0x4E78), ('rndidx', 0x0A2D)]:
        s.W(n, o)
    for i in range(100):
        b = 0x4B48 + 8 * i
        s.W('tone%d.value' % i, b)
        s.W('tone%d.change' % i, b + 2)
        s.put('tone%d.next' % i, s.toneref(m.w(b + 4)))
        s.put('tone%d.prev' % i, s.toneref(m.w(b + 6)))
    for n, o in [('correction', 0x5E21), ('homeflg', 0x5E23), ('altadj', 0x5E8F),
                 ('targfirst', 0x5F77), ('targlast', 0x5F79)]:
        s.W(n, o)
    for i in range(3):
        s.W('cdist%d' % i, 0x5F65 + 2 * i)
        s.W('ccrash%d' % i, 0x5F6B + 2 * i)
        s.W('calt%d' % i, 0x5F71 + 2 * i)
    for i in range(4):
        s.obj('savepl%d' % i, SAVEPL + OBJSZ * i)
    for i in range(100):
        s.obj('obj%d' % i, s.objbase + OBJSZ * i)
    s.put('crc.ground', zlib.crc32(m.ds(0x5269, 3000)))
    s.put('crc.screen', zlib.crc32(bytes(m.mu.mem_read(0xB8000, 0x4000))))
    s.put('crc.buffer', zlib.crc32(m.ds(0x2604, 0x2000)))
    s.put('crc.savegrnd', zlib.crc32(m.ds(0x085F, 320)))
    return s.names, s.rec


def memory(m):
    """ground, screen, buffer original bytes (same order as host_mem.bin in hosttest)"""
    return m.ds(0x5269, 3000) + bytes(m.mu.mem_read(0xB8000, 0x4000)) + m.ds(0x2604, 0x2000)
