# reference emulator that runs SOPWITH2.EXE on unicorn (8086 real mode)
#   - BIOS/DOS are imitated only as much as needed (int 10h text, int 16h empty keyboard, int 21h files/memory).
#   - timer ticks (interrupt 1Ch) are injected only where the game waits for a tick.  The C version's test
#     backend (tools/hosttest.c) follows the same rule, so the same input (-v recording) gives the same state.
#   - state is captured at the top of the main loop (0x027C: right after round setup and at the end of every frame).
#
#   python tools/emu.py recording.his frames [args...]      (test: prints a state summary)
import struct, sys, os, zlib
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')
COM = os.path.join(ROOT, 'SOPWITH2.EXE')
FONT = open(os.path.join(ROOT, 'test', 'font.bin'), 'rb').read()

PSP = 0x1000
DSEG = PSP + 0x9C6
BIOSSEG = 0xF000
HEAPSEG = 0x3000                        # memory for the recording file (int 21h 48h)
HEAPMAX = 0x6000

A_WAIT = 0x0283                         # main loop: wait for movetick < 2
A_FRAME = 0x027C                        # top of the main loop (right after round setup and at the end of every frame)
A_RWAIT = 0x3325                        # swrestart: wait for counttick < tick
A_EXIT = 0x9872                         # exit


class Exit(Exception):
    pass


class Machine:
    def __init__(self, args, files=None):
        mu = self.mu = Uc(UC_ARCH_X86, UC_MODE_16)
        mu.mem_map(0, 0x110000)
        img = open(COM, 'rb').read()
        mu.mem_write(PSP * 16 + 0x100, img)
        mu.mem_write(PSP * 16, b'\xcd\x20')
        mu.mem_write(PSP * 16 + 2, struct.pack('<H', 0xA000))
        tail = (' ' + ' '.join(args)).encode()
        mu.mem_write(PSP * 16 + 0x80, bytes([len(tail)]) + tail + b'\r')
        # interrupt vectors -> "int n; iret" at F000:n*4
        for n in range(256):
            mu.mem_write(n * 4, struct.pack('<HH', n * 4, BIOSSEG))
            mu.mem_write(BIOSSEG * 16 + n * 4, bytes([0xCD, n, 0xCF, 0x90]))
        mu.reg_write(UC_X86_REG_CS, PSP)
        mu.reg_write(UC_X86_REG_DS, PSP)
        mu.reg_write(UC_X86_REG_ES, PSP)
        mu.reg_write(UC_X86_REG_SS, PSP)
        mu.reg_write(UC_X86_REG_SP, 0xFFFE)
        mu.reg_write(UC_X86_REG_IP, 0x100)
        mu.hook_add(UC_HOOK_INTR, self.on_int)
        mu.hook_add(UC_HOOK_INSN, self.on_in, None, 1, 0, UC_X86_INS_IN)
        mu.hook_add(UC_HOOK_INSN, self.on_out, None, 1, 0, UC_X86_INS_OUT)
        for a in (A_WAIT, A_FRAME, A_RWAIT):
            mu.hook_add(UC_HOOK_CODE, self.on_code, None, PSP * 16 + a, PSP * 16 + a)
        self.files = files or {}
        self.handles = {}
        self.graph = False
        self.row = self.col = 0
        self.port61 = 0
        self.pit_mode = 0
        self.tone = 0
        self.frames = []
        self.on_frame = None
        self.pending = None
        self.text = []
        self.nframe = 0                 # number of frames captured
        self.keys = []                  # (frame, 'down'/'up'/'bios', value) - injected after the frame is captured
        self.kp = 0
        self.port60 = 0
        self.biosq = []

    # ---- memory ------------------------------------------------------------------
    def ds(self, off, n):
        return bytes(self.mu.mem_read(DSEG * 16 + off, n))

    def w(self, off):
        return struct.unpack('<H', self.ds(off, 2))[0]

    def sw(self, off):
        return struct.unpack('<h', self.ds(off, 2))[0]

    def cstr(self, seg, off):
        s = b''
        while True:
            c = self.mu.mem_read(seg * 16 + off, 1)[0]
            if not c:
                return s.decode('latin1')
            s += bytes([c])
            off += 1

    # ---- interrupt injection ---------------------------------------------------------
    def vector(self, n, ret_ip=None):
        mu = self.mu
        cs = mu.reg_read(UC_X86_REG_CS)
        ip = mu.reg_read(UC_X86_REG_IP) if ret_ip is None else ret_ip
        fl = mu.reg_read(UC_X86_REG_EFLAGS) & 0xFFFF
        ss = mu.reg_read(UC_X86_REG_SS)
        sp = (mu.reg_read(UC_X86_REG_SP) - 6) & 0xFFFF
        mu.mem_write(ss * 16 + sp, struct.pack('<HHH', ip, cs, fl))
        mu.reg_write(UC_X86_REG_SP, sp)
        mu.reg_write(UC_X86_REG_EFLAGS, fl & ~0x0300)       # clear IF, TF
        off, seg = struct.unpack('<HH', mu.mem_read(n * 4, 4))
        mu.reg_write(UC_X86_REG_CS, seg)
        mu.reg_write(UC_X86_REG_IP, off)

    def hooked(self, n):
        off, seg = struct.unpack('<HH', self.mu.mem_read(n * 4, 4))
        return seg != BIOSSEG

    def on_code(self, mu, addr, size, ud):
        a = addr - PSP * 16
        if a == A_FRAME:
            self.nframe += 1
            self.capture()
        elif a == A_WAIT:
            # if keys remain for this frame, one at a time (keyboard interrupt only if the game hooked it)
            while self.kp < len(self.keys) and self.keys[self.kp][0] <= self.nframe:
                f, kind, v = self.keys[self.kp]
                self.kp += 1
                if kind == 'bios':
                    self.biosq.append(v)
                elif self.hooked(9):
                    self.port60 = v | (0x80 if kind == 'up' else 0)
                    self.pending = 9
                    self.mu.emu_stop()
                    return
            if self.sw(0x25E5) < 2:
                self.tick()
        elif a == A_RWAIT:
            bp = mu.reg_read(UC_X86_REG_BP)
            ss = mu.reg_read(UC_X86_REG_SS)
            lim = struct.unpack('<h', mu.mem_read(ss * 16 + ((bp - 4) & 0xFFFF), 2))[0]
            if self.sw(0x25E1) < lim:
                self.tick()

    def tick(self):
        if self.hooked(0x1C):
            self.pending = 0x1C
            self.mu.emu_stop()

    # ---- BIOS / DOS ---------------------------------------------------------------
    def on_int(self, mu, n, ud):
        cs = mu.reg_read(UC_X86_REG_CS)
        if cs != BIOSSEG and self.hooked(n):
            self.vector(n)
            return
        r = mu.reg_read
        ax = r(UC_X86_REG_AX)
        ah, al = ax >> 8, ax & 0xFF
        if n == 0x10:
            self.int10(ah, al)
        elif n == 0x16:
            if ah == 1:
                if self.biosq:
                    mu.reg_write(UC_X86_REG_AX, self.biosq[0])
                    mu.reg_write(UC_X86_REG_EFLAGS, r(UC_X86_REG_EFLAGS) & ~0x40)
                else:
                    mu.reg_write(UC_X86_REG_EFLAGS, r(UC_X86_REG_EFLAGS) | 0x40)   # ZF: no key
            elif ah == 0:
                mu.reg_write(UC_X86_REG_AX, self.biosq.pop(0) if self.biosq else 0)
        elif n == 0x21:
            self.int21(ah, al)
        elif n == 0x20:
            raise Exit(0)
        # nothing to do for the others (1Ch, 1Bh, 5 ...)

    def setcf(self, on):
        f = self.mu.reg_read(UC_X86_REG_EFLAGS)
        self.mu.reg_write(UC_X86_REG_EFLAGS, (f | 1) if on else (f & ~1))

    def int10(self, ah, al):
        mu = self.mu
        if ah == 0x0F:
            mu.reg_write(UC_X86_REG_AX, 0x5003)
            mu.reg_write(UC_X86_REG_BX, 0)
        elif ah == 0x00:
            self.graph = al in (4, 5, 6)
            mu.mem_write(0xB8000, bytes(0x4000))
            self.row = self.col = 0
        elif ah == 0x02:
            dx = mu.reg_read(UC_X86_REG_DX)
            self.row, self.col = dx >> 8, dx & 0xFF
        elif ah == 0x0E:
            self.teletype(al, mu.reg_read(UC_X86_REG_BX) & 0xFF)
        elif ah == 0x0A:
            cx = mu.reg_read(UC_X86_REG_CX)
            bl = mu.reg_read(UC_X86_REG_BX) & 0xFF
            col = self.col
            for _ in range(cx):
                if self.col >= 40:
                    break
                self.glyph(al, bl)
                self.col += 1
            self.col = col

    def glyph(self, c, clr):
        g = FONT[c * 8:c * 8 + 8]
        for y in range(8):
            py = self.row * 8 + y
            off = (py >> 1) * 80 + (0x2000 if py & 1 else 0) + self.col * 2
            bits = 0
            for x in range(8):
                bits = (bits << 2) | ((clr & 3) if g[y] & (0x80 >> x) else 0)
            a = 0xB8000 + off
            if clr & 0x80:
                old = self.mu.mem_read(a, 2)
                self.mu.mem_write(a, bytes([old[0] ^ (bits >> 8), old[1] ^ (bits & 0xFF)]))
            else:
                self.mu.mem_write(a, bytes([bits >> 8, bits & 0xFF]))

    def teletype(self, c, clr):
        if not self.graph:
            self.text.append(chr(c))
            return
        if c == 13:
            self.col = 0
            return
        if c == 8:
            if self.col:
                self.col -= 1
            return
        if c == 7:
            return
        if c != 10:
            self.glyph(c, clr)
            self.col += 1
            if self.col < 40:
                return
            self.col = 0
        self.row += 1
        if self.row > 24:
            self.row = 24
            for bank in (0, 0x2000):
                m = self.mu.mem_read(0xB8000 + bank, 8000)
                self.mu.mem_write(0xB8000 + bank, bytes(m[320:8000]) + bytes(320))

    def int21(self, ah, al):
        mu = self.mu
        r = mu.reg_read
        ok = True
        if ah == 0x4A:
            pass
        elif ah == 0x48:
            bx = r(UC_X86_REG_BX)
            if bx > HEAPMAX:
                mu.reg_write(UC_X86_REG_AX, 8)
                mu.reg_write(UC_X86_REG_BX, HEAPMAX)
                ok = False
            else:
                mu.reg_write(UC_X86_REG_AX, HEAPSEG)
        elif ah == 0x49:
            pass
        elif ah == 0x3D:
            name = self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
            data = self.files.get(name.lower())
            if data is None:
                mu.reg_write(UC_X86_REG_AX, 2)
                ok = False
            else:
                h = 5 + len(self.handles)
                self.handles[h] = [bytearray(data), 0, name]
                mu.reg_write(UC_X86_REG_AX, h)
        elif ah == 0x3C:
            name = self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
            h = 5 + len(self.handles)
            self.handles[h] = [bytearray(), 0, name]
            mu.reg_write(UC_X86_REG_AX, h)
        elif ah == 0x42:
            h = self.handles[r(UC_X86_REG_BX)]
            pos = (r(UC_X86_REG_CX) << 16) | r(UC_X86_REG_DX)
            h[1] = pos if al == 0 else (h[1] + pos if al == 1 else len(h[0]) + pos)
            mu.reg_write(UC_X86_REG_AX, h[1] & 0xFFFF)
            mu.reg_write(UC_X86_REG_DX, h[1] >> 16)
        elif ah == 0x3F:
            h = self.handles[r(UC_X86_REG_BX)]
            n = r(UC_X86_REG_CX)
            d = bytes(h[0][h[1]:h[1] + n])
            mu.mem_write(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX), d)
            h[1] += len(d)
            mu.reg_write(UC_X86_REG_AX, len(d))
        elif ah == 0x40:
            h = self.handles.get(r(UC_X86_REG_BX))
            n = r(UC_X86_REG_CX)
            if h is not None:
                d = bytes(mu.mem_read(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX), n))
                h[0][h[1]:h[1] + n] = d
                h[1] += n
            else:
                self.text.append(bytes(mu.mem_read(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX), n)).decode('latin1'))
            mu.reg_write(UC_X86_REG_AX, n)
        elif ah == 0x3E:
            pass
        elif ah == 0x09:
            pass
        elif ah == 0x4C:
            raise Exit(al)
        elif ah in (0x25, 0x35):
            pass
        else:
            print('int 21h AH=%02X ?' % ah, file=sys.stderr)
        self.setcf(not ok)

    # ---- ports -------------------------------------------------------------------------
    def on_in(self, mu, port, size, ud):
        if port == 0x60:
            return self.port60
        if port == 0x61:
            return self.port61
        if port == 0x40:
            return 0x5A                 # getseed: anything nonzero will do (the recording replaces the seed)
        if port == 0x201:
            return 0xF0
        return 0xFF

    def on_out(self, mu, port, size, value, ud):
        if port == 0x61:
            self.port61 = value & 0xFF
        elif port == 0x42:
            if self.pit_mode:
                self.tone = (self.tone & 0xFF) | ((value & 0xFF) << 8)
            else:
                self.tone = (self.tone & 0xFF00) | (value & 0xFF)
            self.pit_mode ^= 1
        elif port == 0x43:
            self.pit_mode = 0

    # ---- execution ---------------------------------------------------------------------
    def capture(self):
        if self.on_frame:
            self.on_frame(self)

    def run(self, maxframes=None):
        mu = self.mu
        self.maxframes = maxframes
        try:
            while True:
                cs = mu.reg_read(UC_X86_REG_CS)
                ip = mu.reg_read(UC_X86_REG_IP)
                mu.emu_start(cs * 16 + ip, 0x200000)
                if self.pending is not None:
                    n = self.pending
                    self.pending = None
                    self.vector(n)
                    continue
                if getattr(self, 'stop_now', False):
                    return 'stopped'
                cs = mu.reg_read(UC_X86_REG_CS)
                ip = mu.reg_read(UC_X86_REG_IP)
                raise RuntimeError('emu stopped at %04X:%04X' % (cs, ip))
        except Exit as e:
            return 'exit %s' % e.args[0]

    def stop(self):
        self.stop_now = True
        self.mu.emu_stop()


if __name__ == '__main__':
    hist = sys.argv[1]
    nframes = int(sys.argv[2])
    extra = sys.argv[3:] or ['-c', '-k', '-i']
    m = Machine(extra + ['-v', 'test.his'], {'test.his': open(hist, 'rb').read()})
    cnt = [0]

    def fr(mm):
        cnt[0] += 1
        objs = mm.w(0x462C)
        x = mm.sw(objs + 2)
        y = mm.sw(objs + 4)
        print('frame %d gamecount %d plane x=%d y=%d state=%d score=%d' % (
            cnt[0], mm.sw(0x25E3), x, y, mm.sw(objs), mm.sw(objs + 0x16)))
        if cnt[0] >= nframes:
            mm.stop()
    m.on_frame = fr
    print(m.run())
    print(''.join(m.text))
