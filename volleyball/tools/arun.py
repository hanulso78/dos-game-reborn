# Run the original AV.EXE in the emulator and dump the state every frame (reference for comparison tests)
#   python tools/arun.py keyfile result.bin [frames] [--png frame,...]
# Key file lines (text after '#' is a comment):
#   <frame> ch <hex>     (scan<<8 | ascii) enters the BIOS keyboard buffer (kbhit/getch/bioskey)
#   <frame> sc <hex>     scan code via interrupt 9 (only once the game has hooked int 9; releases are +80)
#   <frame> joy <hex> <n> port 201h value (bit 4 = button 1) and X axis length (bit 0 = 1 for n reads after writing 201h)
#   <frame> mouse <buttons> <dx>
#   mouse on           mouse present (int 33h)
# frame = number of times the game reached the vertical retrace wait (22BF).  On reaching it, the state is dumped and that frame's keys are fed.
# Blocking reads (getch/bioskey with an empty buffer) pull the next key regardless of frame.
import sys, os, struct
sys.path.insert(0, os.path.dirname(__file__))
from emu import *

DSEG = LOADSEG + 0x86A
VSYNC = 0x22BF
DELAY = 0x3F7A
DSIZE = 0xA60


def load_keys(fn):
    keys, scs, joys, mice, opts = [], [], [], [], set()
    for ln in open(fn, encoding='utf-8'):
        p = ln.split('#')[0].split()
        if not p:
            continue
        if p[0] == 'mouse' and p[1] == 'on':
            opts.add('mouse')
            continue
        f = int(p[0])
        if p[1] == 'ch':
            keys.append((f, int(p[2], 16)))
        elif p[1] == 'sc':
            scs.append((f, int(p[2], 16)))
        elif p[1] == 'joy':
            joys.append((f, int(p[2], 16), int(p[3])))
        elif p[1] == 'mouse':
            mice.append((f, int(p[2]), int(p[3])))
    return keys, scs, joys, mice, opts


class Runner:
    def __init__(self, keyfile, out, maxframes, pngs=()):
        keys, self.scs, self.joys, self.mice, opts = load_keys(keyfile)
        self.m = m = Machine(keys=[])
        m.mouse = 'mouse' in opts
        m.peek_key = self.peek_key
        m.pop_key = self.pop_key
        m.block_key = self.pop_key
        m.joy_in = self.joy_in
        m.joy_fire = self.joy_fire
        self.kq = keys
        self.out = open(out, 'wb')
        self.maxframes = maxframes
        self.pngs = set(pngs)
        self.nframe = 0
        self.scq = []
        self.iret = False
        self.joyv, self.joylen, self.joyt = 0xFF, 0, 0
        for f, v, n in self.joys:           # frame 0 = from the start (value measured at startup)
            if f == 0:
                self.joyv, self.joylen = v, n
        mu = m.mu
        mu.hook_add(UC_HOOK_CODE, self.on_vsync, None, LOADSEG * 16 + VSYNC, LOADSEG * 16 + VSYNC)
        mu.hook_add(UC_HOOK_CODE, self.on_delay, None, LOADSEG * 16 + DELAY, LOADSEG * 16 + DELAY)

    # ---- Keyboard: only keys whose frame has come are visible to kbhit ----
    def peek_key(self):
        if self.kq and self.kq[0][0] <= self.nframe:
            return self.kq[0][1]
        return None

    def pop_key(self):
        if not self.kq:
            raise Exit('keys exhausted')
        return self.kq.pop(0)[1]

    # ---- Joystick: after writing 201h, the X axis one-shot reads 1 for joylen reads ----
    def joy_fire(self):
        self.joyt = self.joylen

    def joy_in(self):
        v = self.joyv & 0xFE
        if self.joyt > 0:
            self.joyt -= 1
            v |= 1
        return v

    def snapshot(self):
        m = self.m
        d = m.rb(DSEG * 16, DSIZE)
        c = m.rb(0xB8000, 0x4000)
        spk = m.port61 & 3
        self.out.write(struct.pack('<IBH', self.nframe, spk, m.pit2) + d + c)
        if self.nframe in self.pngs:
            m.screen_png(os.path.join(ROOT, 'tools', 'emu_%05d.png' % self.nframe))

    def on_delay(self, mu, addr, size, ud):
        # delay(): empty loop that only burns time - skip it (near ret)
        ss = mu.reg_read(UC_X86_REG_SS)
        sp = mu.reg_read(UC_X86_REG_SP)
        ip = struct.unpack('<H', self.m.rb(ss * 16 + sp, 2))[0]
        mu.reg_write(UC_X86_REG_SP, sp + 2)
        mu.reg_write(UC_X86_REG_IP, ip)

    def on_vsync(self, mu, addr, size, ud):
        m = self.m
        if self.scq:
            m.irq(9, self.scq.pop(0))
            return
        if self.iret:
            self.iret = False
            return
        self.nframe += 1
        for f, v, n in self.joys:
            if f == self.nframe:
                self.joyv, self.joylen = v, n
        for f, b, dx in self.mice:
            if f == self.nframe:
                m.mbtn = b
                m.mdx += dx
        self.snapshot()
        if self.nframe >= self.maxframes:
            m.stop()
            return
        self.scq = [k for f, k in self.scs if f == self.nframe and m.hooked(9)]
        if self.scq:
            self.iret = True
            m.irq(9, self.scq.pop(0))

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
    for l in r.m.log[-12:]:
        print(l)
