# Run the original DLOAD in the emulator and dump state every game frame (the reference for comparison tests)
#   python tools/grun.py keyfile result.bin [frames] [--png frame,... ]
# keyfile lines:  "menu <polls> <bios-key hex>"   loader menu key (int 16h)
#             "<frame> <scancode hex>"        in-game key (interrupt 9, releases are +80)
#             "pic <name>"                     (for the record)
# frame = the moment the game reaches checkpause(8B55), checkstart(5C5E) or the after-death loop(88B2).
# One timer interrupt per frame, plus one each in the waiting loops (732E, 8B93, 8BA5).
import sys, os, struct, zlib
sys.path.insert(0, os.path.dirname(__file__))
from emu import *

GCS = 0x67A1
GDS = GCS + 0x8E7
POINTS = {0x8B55: b'g', 0x5C5E: b't', 0x88B2: b'd', 0x66E1: b'i'}
IDLE = (0x732E, 0x8B93, 0x8BA5)
DSIZE = 0x5390


def load_keys(fn):
    menu, game = [], []
    global POKES, IKEYS, PKEYS
    POKES = []
    PKEYS = []
    IKEYS = []
    for ln in open(fn, encoding='utf-8'):
        p = ln.split('#')[0].split()
        if not p:
            continue
        if p[0] == 'menu':
            menu.append((int(p[1]), int(p[2], 16)))
        elif p[0] == 'pic':
            pass
        elif len(p) >= 4 and p[1] in ('pokew', 'pokeb', 'fill'):
            POKES.append((int(p[0]), p[1], int(p[2], 16), int(p[3], 16), int(p[4], 16) if len(p) > 4 else 0))
        elif ':' in p[0]:
            f, i = p[0].split(':')
            PKEYS.append((int(f), int(i), int(p[1], 16)))
        elif p[0].startswith('i'):
            IKEYS.append((int(p[0][1:]), int(p[1], 16)))
        else:
            game.append((int(p[0]), int(p[1], 16)))
    return menu, game


class Runner:
    def __init__(self, keyfile, out, maxframes, pngs=()):
        menu, self.gkeys = load_keys(keyfile)
        self.m = Machine(keys=menu)
        self.out = open(out, 'wb')
        self.maxframes = maxframes
        self.pngs = set(pngs)
        self.nframe = 0
        self.inframe = False
        self.kq = []
        self.ticked = False
        self.istate = 0
        self.nidle = 0
        self.ikq = []
        self.ni = 0
        mu = self.m.mu
        for a in list(POINTS) + list(IDLE):
            mu.hook_add(UC_HOOK_CODE, self.on_code, None, GCS * 16 + a, GCS * 16 + a)

    def snapshot(self, kind):
        m = self.m
        d = m.rb(GDS * 16, DSIZE)
        c = m.rb(0xB8000, 0x4000)
        self.out.write(struct.pack('<IcB', self.nframe, kind, m.port3d9) + d + c)
        if self.nframe in self.pngs:
            m.screen_png(os.path.join(ROOT, 'tools', 'emu_%05d.png' % self.nframe))

    def on_code(self, mu, addr, size, ud):
        a = addr - GCS * 16
        m = self.m
        if a in IDLE:
            # after returning from the interrupt it hits the same spot again: one tick (+ keys) per loop iteration
            if self.istate == 0:
                self.nidle += 1
                self.ikq = [k for f, i, k in PKEYS if f == self.nframe and i == self.nidle]
                self.istate = 1
            if self.ikq and m.hooked(9):
                m.irq(9, self.ikq.pop(0))
                return
            if self.istate == 1 and m.hooked(8):
                self.istate = 2
                m.irq(8)
                return
            self.istate = 0
            return
        if not self.inframe and POINTS[a] == b'i':
            # initials wait (flashywait): counted separately, only keys are injected
            self.inframe = True
            self.ni += 1
            self.kq = [k for f, k in IKEYS if f == self.ni]
            self.ticked = True
        if not self.inframe:
            self.nframe += 1
            self.nidle = 0
            self.snapshot(POINTS[a])
            if self.nframe >= self.maxframes:
                m.stop()
                return
            self.inframe = True
            for f, kind, off, v, n in POKES:
                if f == self.nframe:
                    base = GDS * 16 + off
                    if kind == 'pokew':
                        m.mu.mem_write(base, struct.pack('<H', v & 0xFFFF))
                    elif kind == 'pokeb':
                        m.mu.mem_write(base, bytes([v & 0xFF]))
                    else:
                        m.mu.mem_write(base, bytes([n & 0xFF]) * v)
            self.kq = [k for f, k in self.gkeys if f == self.nframe]
            self.ticked = False
        if self.kq:
            sc = self.kq.pop(0)
            if m.hooked(9):
                m.irq(9, sc)
                return
        if not self.ticked:
            self.ticked = True
            if m.hooked(8):
                m.irq(8)
                return
        self.inframe = False

    def run(self):
        r = self.m.run()
        self.out.close()
        return r


if __name__ == '__main__':
    kf, out = sys.argv[1], sys.argv[2]
    n = int(sys.argv[3]) if len(sys.argv) > 3 else 1000
    pngs = []
    if '--png' in sys.argv:
        pngs = [int(x) for x in sys.argv[sys.argv.index('--png') + 1].split(',')]
    r = Runner(kf, out, n, pngs)
    print(r.run(), 'frames', r.nframe, r.m.where())
    for l in r.m.log[-10:]:
        if 'setvect 1B' not in l and '62 al=34' not in l:
            print(l)
