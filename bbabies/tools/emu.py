# Reference emulator: runs the original Bouncing Babies (Dave Baskin 1984, IBM BASIC Compiler 1.0, CGA) in unicorn real mode
#   Behaves step for step like the translated C's runtime (bbrt.c):
#   - virtual clock: adds tools/_blockcost.txt (8088 clocks per block head, written by asm2c) when passing a block head.
#     if a rep instruction is a block head, its repetitions count once.
#   - PIT 0 interrupts (bb_next) are injected as int 8 only at poll points: int 16h sites, music wait loops (tools/polls.py).
#   - BIOS int 8 = real code at F000:1000 (saves AX/DX/DS, increments 46C, int 1Ch); other int vectors are F000:n*4 "int n / iret".
#   - keyboard: at each poll, scan codes up to that tick go into the BIOS key buffer (the game does not hook int 9).
#   - the CGA screen is plain B800 memory (mode 4, 320x200, 4 colors).
import struct, sys, os, zlib
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import image
from image import LOADSEG, PSP, ROOT

BIOSSEG = 0xF000
MEMTOP = 0x9FFF
TICK_SHIFT = 18
DUMPAT = int(os.environ.get('DUMPAT', '-1'))     # memory at that poll into _emu.bin (like hosttest.c)
# push ax; push dx; push ds; xor ax,ax; mov ds,ax; inc word [46C]; jnz +4; inc word [46E]; sub ax,ax; int 1Ch;
# (INT8_RET:) pop ds; pop dx; pop ax; iret
INT8_CODE = bytes.fromhex('50521e33c08ed8ff066c047504ff066e042bc0cd1c1f5a58cf')
INT8_OFF = 0x1000
INT8_RET = 0x1015
CODE_RANGES = [(0, image.CEND), (0x8260, 0x82B3)]


class Exit(Exception):
    pass


ASCII = {}
for _row, _sc in (('1234567890-=', 2), ('qwertyuiop[]', 0x10), ("asdfghjkl;'`", 0x1E), ('\\zxcvbnm,./', 0x2B)):
    for _k, _c in enumerate(_row):
        ASCII[_sc + _k] = ord(_c)
ASCII.update({0x01: 27, 0x0E: 8, 0x0F: 9, 0x1C: 13, 0x39: 32})

BASE16 = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170), (170, 85, 0), (170, 170, 170),
          (85, 85, 85), (85, 85, 255), (85, 255, 85), (85, 255, 255), (255, 85, 85), (255, 85, 255), (255, 255, 85), (255, 255, 255)]


def cga_rgb(vmode, color_reg):
    bg = color_reg & 15
    pal = (color_reg >> 5) & 1
    inten = 8 if color_reg & 0x10 else 0
    if vmode == 5:
        c = [3, 4, 7]
    else:
        c = [3, 5, 7] if pal else [2, 4, 6]
    return [BASE16[bg]] + [BASE16[x + inten] for x in c]


def load_blockcost():
    bc = {}
    rep = set()
    for ln in open(os.path.join(HERE, '_blockcost.txt')):
        a, c, r = ln.split()
        a = int(a, 16)
        bc[a] = int(c)
        if r == '1':
            rep.add(a)
    return bc, rep


class Machine:
    def __init__(self, keys=None):
        mu = self.mu = Uc(UC_ARCH_X86, UC_MODE_16)
        mu.mem_map(0, 0x110000)
        img = bytearray(image.GIMG)
        for r in image.RELOC:
            v = struct.unpack('<H', img[r:r + 2])[0]
            img[r:r + 2] = struct.pack('<H', (v + LOADSEG) & 0xFFFF)
        mu.mem_write(LOADSEG * 16, bytes(img))
        h = image.GH
        mu.mem_write(PSP * 16, b'\xcd\x20')
        mu.mem_write(PSP * 16 + 2, struct.pack('<H', MEMTOP + 1))
        mu.mem_write(PSP * 16 + 0x2C, struct.pack('<H', 0x0F00))
        mu.mem_write(0xF000, b'PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0\x01\0C:\\BBABIES.EXE\0')
        mu.mem_write(PSP * 16 + 0x80, b'\x00\r')
        for n in range(256):
            mu.mem_write(n * 4, struct.pack('<HH', n * 4, BIOSSEG))
            mu.mem_write(BIOSSEG * 16 + n * 4, bytes([0xCD, n, 0xCF, 0x90]))
        mu.mem_write(BIOSSEG * 16 + INT8_OFF, INT8_CODE)
        mu.mem_write(8 * 4, struct.pack('<HH', INT8_OFF, BIOSSEG))
        mu.mem_write(0x410, struct.pack('<H', 0x0021))
        mu.mem_write(0x41A, struct.pack('<HH', 0x1E, 0x1E))
        mu.mem_write(0x413, struct.pack('<H', 640))
        mu.mem_write(0x449, bytes([3]))
        mu.mem_write(0x44A, struct.pack('<H', 80))
        mu.mem_write(0x463, struct.pack('<H', 0x3D4))
        mu.mem_write(0xFFFFE, bytes([0xFC]))
        mu.mem_write(0xFFA6E, open(os.path.join(ROOT, 'ROMFONT.BIN'), 'rb').read())
        mu.mem_write(0xB8000, b'\x20\x07' * 0x2000)
        mu.reg_write(UC_X86_REG_EFLAGS, 0x0202)
        mu.reg_write(UC_X86_REG_CS, LOADSEG + h[11])
        mu.reg_write(UC_X86_REG_IP, h[10])
        mu.reg_write(UC_X86_REG_SS, LOADSEG + h[7])
        mu.reg_write(UC_X86_REG_SP, h[8])
        mu.reg_write(UC_X86_REG_DS, PSP)
        mu.reg_write(UC_X86_REG_ES, PSP)
        mu.hook_add(UC_HOOK_INTR, self.on_int)
        mu.hook_add(UC_HOOK_INSN, self.on_in, None, 1, 0, UC_X86_INS_IN)
        mu.hook_add(UC_HOOK_INSN, self.on_out, None, 1, 0, UC_X86_INS_OUT)
        self.keys = sorted(keys or [], key=lambda e: e[0])     # (tick, scan code; release is |0x80)
        self.cyc = 0
        self.ticks = 0
        self.log = []
        self.vmode = 3
        self.port60 = 0
        self.port61 = 0
        self.n3da = 0
        self.spk = []
        self.cga_color = 0x30
        self.npoll = 0
        self.nirq = 0
        self.trace = None
        self.every = 1
        self.shotlist = {}
        self.stopped = False
        self.maxticks = 1 << 30
        self.polled16 = 0
        self.kctrl = self.kshift = self.kalt = 0
        self.pit_div = [0, 0, 0]
        self.pit_lohi = [0, 0, 0]
        self.pit_acc = [0, 0, 0]
        self.pit_latch = [0, 0, 0]
        self.next = self.period(0)
        self.last = None
        self.cheat = None

    def period(self, ch):
        return (self.pit_div[ch] or 0x10000) * 4

    def r16(self, a):
        return struct.unpack('<H', self.mu.mem_read(a, 2))[0]

    def w16(self, a, v):
        self.mu.mem_write(a, struct.pack('<H', v & 0xFFFF))

    # ---- ports ----
    def pit_write(self, ch, v):
        acc = self.pit_acc[ch]
        if acc == 1:
            self.pit_div[ch] = v
        elif acc == 2:
            self.pit_div[ch] = v << 8
        else:
            if not self.pit_lohi[ch]:
                self.pit_latch[ch] = v
                self.pit_lohi[ch] = 1
                return
            self.pit_div[ch] = self.pit_latch[ch] | (v << 8)
            self.pit_lohi[ch] = 0
        if ch == 0:
            self.next = self.cyc + self.period(0)
        elif ch == 2:
            self.spk.append((self.ticks, self.pit_div[2], (self.port61 & 3) == 3))

    def on_out(self, mu, port, size, value, ud):
        value &= 0xFF
        if port == 0x3D9:
            self.cga_color = value
        elif port == 0x43:
            ch = value >> 6
            if ch < 3 and value & 0x30:
                self.pit_acc[ch] = (value >> 4) & 3
                self.pit_lohi[ch] = 0
        elif port in (0x40, 0x41, 0x42):
            self.pit_write(port - 0x40, value)
        elif port == 0x61:
            self.port61 = value
            self.spk.append((self.ticks, self.pit_div[2], (self.port61 & 3) == 3))

    def on_in(self, mu, port, size, ud):
        if port == 0x60:
            return self.port60
        if port == 0x61:
            return self.port61
        if port == 0x40:
            return 0x5A
        if port == 0x3DA:
            self.n3da += 1
            return 0x09 if self.n3da & 1 else 0
        if port == 0x21:
            return 0xB8
        return 0xFF

    def ivt(self, n):
        return struct.unpack('<HH', self.mu.mem_read(n * 4, 4))

    def setzf(self, on):
        f = self.mu.reg_read(UC_X86_REG_EFLAGS)
        self.mu.reg_write(UC_X86_REG_EFLAGS, (f | 0x40) if on else (f & ~0x40))

    def bios_key(self, sc):
        k = sc & 0x7F
        up = sc & 0x80
        if k == 0x1D:
            self.kctrl = 0 if up else 1
            return
        if k in (0x2A, 0x36):
            self.kshift = 0 if up else 1
            return
        if k == 0x38:
            self.kalt = 0 if up else 1
            return
        if up or k in (0x3A, 0x45, 0x46):
            return
        a = ASCII.get(k, 0)
        if self.kalt:
            a = 0
        elif self.kctrl:
            a = a - 0x60 if ord('a') <= a <= ord('z') else 10 if a == 13 else 0
        elif self.kshift and ord('a') <= a <= ord('z'):
            a -= 0x20
        tail = self.r16(0x41C)
        nt = 0x1E if tail + 2 >= 0x3E else tail + 2
        if nt == self.r16(0x41A):
            return
        self.w16(0x400 + tail, (k << 8) | a)
        self.w16(0x41C, nt)

    def push_frame(self, ip, flags):
        mu = self.mu
        r = mu.reg_read
        ss, sp = r(UC_X86_REG_SS), (r(UC_X86_REG_SP) - 6) & 0xFFFF
        mu.mem_write(ss * 16 + sp, struct.pack('<HHH', ip, r(UC_X86_REG_CS), flags))
        mu.reg_write(UC_X86_REG_SP, sp)

    # ---- BIOS ----
    def on_int(self, mu, n, ud):
        r = mu.reg_read
        w = mu.reg_write
        if self.ivt(n) != (n * 4, BIOSSEG):
            # an int whose vector was changed (int 1Ch inside the BIOS int 8, int F0 = old int 8 in the runtime's int 8 ...):
            # go through the vector like a real CPU (unicorn only hands ints to the hook).  Flags only IF/DF as in bbrt.c,
            # except int 1Ch inside the BIOS int 8: the real flags of the sub ax,ax just before it (C uses 0046|DF too).
            fl = r(UC_X86_REG_EFLAGS)
            cs, ip = r(UC_X86_REG_CS), r(UC_X86_REG_IP)
            if cs == BIOSSEG and ip == INT8_RET:
                pf = 0x0046 | (fl & 0x0400)
            else:
                pf = 0x0002 | (fl & 0x0600)
            self.push_frame(ip, pf)
            w(UC_X86_REG_EFLAGS, fl & ~0x300)
            o, sg = self.ivt(n)
            w(UC_X86_REG_CS, sg)
            w(UC_X86_REG_IP, o)
            return
        ax = r(UC_X86_REG_AX)
        ah, al = ax >> 8, ax & 0xFF
        if n == 0x10:
            self.int10(ah, al)
        elif n == 0x11:
            w(UC_X86_REG_AX, 0x0021)
        elif n == 0x12:
            w(UC_X86_REG_AX, 640)
        elif n == 0x16:
            if ah in (0, 0x10):
                h = self.r16(0x41A)
                if h == self.r16(0x41C):
                    raise Exit('int16/0 without key')
                w(UC_X86_REG_AX, self.r16(0x400 + h))
                self.w16(0x41A, 0x1E if h + 2 >= 0x3E else h + 2)
            elif ah in (1, 0x11):
                h = self.r16(0x41A)
                if h != self.r16(0x41C):
                    w(UC_X86_REG_AX, self.r16(0x400 + h))
                    self.setzf(False)
                else:
                    self.setzf(True)
            elif ah == 2:
                w(UC_X86_REG_AX, (ax & 0xFF00) | (4 if self.kctrl else 0) | (8 if self.kalt else 0) | (2 if self.kshift else 0))
        elif n == 0x19:
            raise Exit('int 19h')
        elif n == 0x20:
            raise Exit('int20')
        elif n == 0x21:
            if ah == 0x4C:
                raise Exit('4C %d' % al)
            self.log.append('int21 ah=%02X' % ah)
        elif n in (0x08, 0x1C):
            pass
        else:
            self.log.append('int %02X ax=%04X at %04X:%04X' % (n, ax, r(UC_X86_REG_CS), r(UC_X86_REG_IP)))

    def is_text(self):
        return self.vmode <= 3 or self.vmode == 7

    def text_cols(self):
        return 40 if self.vmode <= 1 else 80

    def int10(self, ah, al):
        mu = self.mu
        r = mu.reg_read
        w = mu.reg_write
        bx, cx, dx = r(UC_X86_REG_BX), r(UC_X86_REG_CX), r(UC_X86_REG_DX)
        if ah == 0:
            self.vmode = al & 0x7F
            mu.mem_write(0x449, bytes([self.vmode]))
            self.w16(0x44A, 40 if self.vmode in (0, 1, 4, 5) else 80)
            self.w16(0x450, 0)
            if self.is_text():
                mu.mem_write(0xB8000, b'\x20\x07' * 0x2000)
            else:
                mu.mem_write(0xB8000, bytes(0x4000))
            self.cga_color = 0x3F if self.vmode == 6 else 0x30
            self.log.append('mode %02X' % al)
        elif ah == 0x01:
            self.w16(0x460, cx)
        elif ah == 0x02:
            self.w16(0x450, dx)
        elif ah == 0x03:
            w(UC_X86_REG_DX, self.r16(0x450))
            w(UC_X86_REG_CX, self.r16(0x460))
        elif ah == 0x05:
            mu.mem_write(0x462, bytes([al]))
        elif ah in (0x06, 0x07):
            self.scroll(ah == 0x06, al, bx >> 8, cx >> 8, cx & 0xFF, dx >> 8, dx & 0xFF)
        elif ah == 0x08:
            if self.is_text():
                col, row = mu.mem_read(0x450, 2)
                a = 0xB8000 + (row * self.text_cols() + col) * 2
                v = mu.mem_read(a, 2)
                w(UC_X86_REG_AX, v[0] | v[1] << 8)
            else:
                w(UC_X86_REG_AX, 0)
        elif ah in (0x09, 0x0A):
            if self.is_text():
                col, row = mu.mem_read(0x450, 2)
                cols = self.text_cols()
                for k in range(cx):
                    p = row * cols + col + k
                    if p >= 25 * cols:
                        break
                    a = 0xB8000 + p * 2
                    mu.mem_write(a, bytes([al]))
                    if ah == 0x09:
                        mu.mem_write(a + 1, bytes([bx & 0xFF]))
            else:
                self.gchar(al, bx & 0xFF, cx)
        elif ah == 0x0B:
            if bx >> 8 == 0:
                self.cga_color = (self.cga_color & 0xE0) | (bx & 0x1F)
            else:
                self.cga_color = (self.cga_color & 0xDF) | ((bx & 1) << 5)
        elif ah == 0x0E:
            self.tty(al, bx & 0xFF)
        elif ah == 0x0F:
            w(UC_X86_REG_AX, (self.r16(0x44A) << 8 | self.vmode) & 0xFFFF)
            w(UC_X86_REG_BX, (bx & 0xFF) | (mu.mem_read(0x462, 1)[0] << 8))

    def tty(self, ch, attr):
        mu = self.mu
        col, row = mu.mem_read(0x450, 2)
        cols = self.text_cols() if self.is_text() else 40
        if ch == 13:
            col = 0
        elif ch == 10:
            row = min(row + 1, 24)
        elif ch == 7:
            pass
        elif ch == 8:
            col = max(col - 1, 0)
        else:
            if self.is_text():
                mu.mem_write(0xB8000 + (row * self.text_cols() + col) * 2, bytes([ch]))
            else:
                self.gchar(ch, attr, 1)
            col += 1
            if col >= cols:
                col = 0
                row = min(row + 1, 24)
        mu.mem_write(0x450, bytes([col, row]))

    def scroll(self, up, n, bh, r0, c0, r1, c1):
        mu = self.mu
        cols = self.text_cols() if self.is_text() else 40
        r1 = min(r1, 24)
        c1 = min(c1, cols - 1)
        if r0 > r1 or c0 > c1:
            return
        if n == 0 or n > r1 - r0:
            n = r1 - r0 + 1
        for r in range(r1 - r0 + 1):
            dst = r0 + r if up else r1 - r
            src = dst + n if up else dst - n
            blank = src > r1 if up else src < r0
            for c in range(c0, c1 + 1):
                if self.is_text():
                    d = 0xB8000 + (dst * cols + c) * 2
                    if blank:
                        mu.mem_write(d, bytes([0x20, bh]))
                    else:
                        s = 0xB8000 + (src * cols + c) * 2
                        mu.mem_write(d, bytes(mu.mem_read(s, 2)))
                else:
                    for y in range(8):
                        pd, ps = dst * 8 + y, src * 8 + y
                        d = 0xB8000 + (pd & 1) * 0x2000 + (pd >> 1) * 80 + c * 2
                        if blank:
                            mu.mem_write(d, bytes([bh, bh]))
                        else:
                            s = 0xB8000 + (ps & 1) * 0x2000 + (ps >> 1) * 80 + c * 2
                            mu.mem_write(d, bytes(mu.mem_read(s, 2)))

    def gchar(self, ch, attr, count):
        mu = self.mu
        col, row = mu.mem_read(0x450, 2)
        if self.vmode not in (4, 5):
            return
        glyph = bytes(mu.mem_read(0xFFA6E + (ch & 0x7F) * 8, 8))
        c = attr & 3
        for k in range(count):
            x = col + k
            if x >= 40:
                break
            for y in range(8):
                g = glyph[y]
                v = 0
                for b in range(8):
                    if g >> (7 - b) & 1:
                        v |= c << (14 - 2 * b)
                py = row * 8 + y
                a = 0xB8000 + (py & 1) * 0x2000 + (py >> 1) * 80 + x * 2
                if attr & 0x80:
                    old = mu.mem_read(a, 2)
                    v ^= old[0] << 8 | old[1]
                mu.mem_write(a, bytes([v >> 8, v & 0xFF]))

    # ---- clock / polls (same rules as bb_poll in bbrt.c) ----
    def plat_key(self):
        if self.keys and self.keys[0][0] <= self.ticks:
            return self.keys.pop(0)[1]
        return -1

    def do_poll(self, wait, ret_ip):
        """one poll.  True if an IRQ was injected (CS:IP now at the handler, returning to ret_ip)"""
        mu = self.mu
        self.npoll += 1
        if wait and self.cyc < self.next:
            self.cyc = self.next
        t = self.cyc >> TICK_SHIFT
        while self.ticks < t:
            self.ticks += 1
            if self.ticks in self.shotlist:
                self.screen(self.shotlist[self.ticks])
            if self.ticks >= self.maxticks:
                self.stopped = True
                mu.emu_stop()
                return False
        while True:
            k = self.plat_key()
            if k < 0:
                break
            self.port60 = k
            self.bios_key(k)
        if self.cheat:
            self.cheat(self)
        fl = mu.reg_read(UC_X86_REG_EFLAGS)
        irq = 0
        if fl & 0x200 and self.cyc >= self.next:
            self.next += self.period(0)
            self.nirq += 1
            irq = 8
        if self.npoll == DUMPAT:
            open(os.path.join(ROOT, '_emu.bin'), 'wb').write(bytes(mu.mem_read(0, 0xA0000)))
        if self.trace and self.npoll % self.every == 0:
            self.trace.write(self.state_line(irq) + '\n')
        if not irq:
            return False
        self.push_frame(ret_ip, 0x0002 | (fl & 0x0600))
        mu.reg_write(UC_X86_REG_EFLAGS, fl & ~0x300)
        o, sg = self.ivt(8)
        mu.reg_write(UC_X86_REG_CS, sg)
        mu.reg_write(UC_X86_REG_IP, o)
        return True

    def on_block(self, mu, addr, size, ud):
        # add the clocks of the block heads inside a block (unicorn TB) at once.  A rep instruction reruns its TB every repetition;
        # if the previous TB held the same rep, it is a repetition and is not counted.
        a = addr - self.L
        k = (a, size)
        c = self.tbcost.get(k)
        if c is None:
            c = sum(self.BC[x] for x in range(a, a + size) if x in self.BC)
            self.tbcost[k] = c
        if a in self.REP and self.lastblk[0] <= a < self.lastblk[1]:
            c -= self.BC[a]
        self.cyc += c
        self.lastblk = (a, a + size)
        if self.cyc >> TICK_SHIFT >= self.maxticks + 50:
            self.stopped = True
            self.log.append('no poll until tick %d' % (self.cyc >> TICK_SHIFT))
            mu.emu_stop()

    def on_code(self, mu, addr, size, ud):
        a = addr - self.L
        if a in self.INT16:
            self.on_int16(addr)
        elif a in self.POLLS:
            self.on_poll(addr)

    def on_int16(self, addr):
        mu = self.mu
        cs = mu.reg_read(UC_X86_REG_CS)
        ip = addr - cs * 16
        while True:
            ax = mu.reg_read(UC_X86_REG_AX)
            ah = ax >> 8
            empty = self.r16(0x41A) == self.r16(0x41C)
            if ah in (0, 0x10):
                if not empty:
                    return
                if self.cyc < self.next:
                    self.cyc = self.next
                else:
                    self.cyc = (self.cyc | ((1 << TICK_SHIFT) - 1)) + 1
            elif ah in (1, 0x11):
                if not self.polled16:
                    self.polled16 = 1
                else:
                    self.polled16 = 0
                    return
            else:
                return
            if self.do_poll(False, ip) or self.stopped:
                return

    def on_poll(self, addr):
        mu = self.mu
        cond, head = self.POLLS[addr - self.L]
        fl = mu.reg_read(UC_X86_REG_EFLAGS)
        if not cond(fl):
            return
        cs = mu.reg_read(UC_X86_REG_CS)
        self.do_poll(True, head - (cs * 16 - self.L))

    # ---- running ----
    def run(self, maxticks, trace=None, shots=None, every=1, code_hook=None):
        mu = self.mu
        L = self.L = LOADSEG * 16
        self.maxticks = maxticks
        self.trace = open(trace, 'w') if trace else None
        self.every = every
        self.shotlist = dict(shots or {})
        FL = {'je': lambda f: f & 0x40, 'jne': lambda f: not f & 0x40,
              'jb': lambda f: f & 1, 'jae': lambda f: not f & 1,
              'js': lambda f: f & 0x80, 'jns': lambda f: not f & 0x80,
              'ja': lambda f: not f & 1 and not f & 0x40, 'jbe': lambda f: f & 1 or f & 0x40,
              'jl': lambda f: bool(f & 0x80) != bool(f & 0x800), 'jge': lambda f: bool(f & 0x80) == bool(f & 0x800),
              'jg': lambda f: not f & 0x40 and bool(f & 0x80) == bool(f & 0x800),
              'jle': lambda f: f & 0x40 or bool(f & 0x80) != bool(f & 0x800), 'jmp': lambda f: True}
        import scan, polls
        self.BC, self.REP = load_blockcost()
        self.INT16 = set(polls.INT16)
        self.POLLS = {a: (FL[scan.code[a].mnemonic], head) for a, head in polls.POLLS}
        self.LAHF = set(a for a, i in scan.code.items() if i.mnemonic == 'lahf')
        self.PUSHF = set(a for a, i in scan.code.items() if i.mnemonic == 'pushf')
        self.tbcost = {}
        self.lastblk = (-1, -1)
        mu.hook_add(UC_HOOK_BLOCK, self.on_block)
        for a in list(self.INT16) + list(self.POLLS):
            mu.hook_add(UC_HOOK_CODE, self.on_code, None, L + a, L + a)
        # mask after lahf / pushf at the next instruction (the C does not track AF/PF)
        for a in self.LAHF:
            nxt = a + scan.code[a].size
            mu.hook_add(UC_HOOK_CODE, self.on_after_lahf, None, L + nxt, L + nxt)
        for a in self.PUSHF:
            nxt = a + scan.code[a].size
            mu.hook_add(UC_HOOK_CODE, self.on_after_pushf, None, L + nxt, L + nxt)
        if code_hook:
            mu.hook_add(UC_HOOK_CODE, code_hook)
        res = 'stopped'
        while True:
            cs = mu.reg_read(UC_X86_REG_CS)
            ip = mu.reg_read(UC_X86_REG_IP)
            try:
                mu.emu_start(cs * 16 + ip, 0xFFFFF)
            except Exit as e:
                res = 'exit %s' % e
                break
            except UcError as e:
                cs = mu.reg_read(UC_X86_REG_CS)
                ip = mu.reg_read(UC_X86_REG_IP)
                res = 'ucerror %s at %04X:%04X' % (e, cs - LOADSEG, ip)
                break
            if self.stopped:
                break
        if self.trace:
            self.trace.close()
        return res + ' ticks %d polls %d irqs %d cyc %d' % (self.ticks, self.npoll, self.nirq, self.cyc)

    def on_after_lahf(self, mu, addr, size, ud):
        ax = mu.reg_read(UC_X86_REG_AX)
        mu.reg_write(UC_X86_REG_AX, (ax & 0xC1FF) | 0x0200)

    def on_after_pushf(self, mu, addr, size, ud):
        a = mu.reg_read(UC_X86_REG_SS) * 16 + mu.reg_read(UC_X86_REG_SP)
        v = struct.unpack('<H', mu.mem_read(a, 2))[0]
        mu.mem_write(a, struct.pack('<H', (v & 0x0EC1) | 0x0002))

    def state_line(self, irq):
        mu = self.mu
        r = mu.reg_read
        c1 = zlib.crc32(bytes(mu.mem_read(0, 0xA0000)))
        c2 = zlib.crc32(bytes(mu.mem_read(0xB8000, 0x4000)))
        regs = [r(x) for x in (UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DX, UC_X86_REG_SI,
                               UC_X86_REG_DI, UC_X86_REG_BP, UC_X86_REG_SP, UC_X86_REG_CS, UC_X86_REG_DS,
                               UC_X86_REG_ES, UC_X86_REG_SS)]
        return '%d %d %d %s %08X %08X' % (self.npoll, self.ticks, irq, ' '.join('%04X' % v for v in regs), c1, c2)

    def pixels(self):
        v = bytes(self.mu.mem_read(0xB8000, 0x4000))
        out = bytearray(320 * 200)
        for y in range(200):
            row = v[(y & 1) * 0x2000 + (y >> 1) * 80:][:80]
            for xb in range(80):
                b = row[xb]
                o = y * 320 + xb * 4
                out[o] = b >> 6
                out[o + 1] = b >> 4 & 3
                out[o + 2] = b >> 2 & 3
                out[o + 3] = b & 3
        return out

    def screen(self, fn):
        from PIL import Image
        if self.vmode not in (4, 5):
            return
        im = Image.frombytes('P', (320, 200), bytes(self.pixels()))
        pal = []
        for c in cga_rgb(self.vmode, self.cga_color):
            pal += list(c)
        im.putpalette(pal + [0] * (768 - len(pal)))
        im.convert('RGB').resize((640, 400), Image.NEAREST).save(fn)


KEYNAMES = {'enter': 0x1C, 'up': 0x48, 'down': 0x50, 'left': 0x4B, 'right': 0x4D, 'space': 0x39, 'esc': 0x01,
            'tab': 0x0F, 'home': 0x47, 'end': 0x4F, 'pgup': 0x49, 'pgdn': 0x51, 'ins': 0x52, 'del': 0x53,
            'ctrl': 0x1D, 'alt': 0x38, 'lshift': 0x2A, 'rshift': 0x36, 'scroll': 0x46, 'bksp': 0x0E}
for _r, _b in (('1234567890', 2), ('qwertyuiop', 0x10), ('asdfghjkl', 0x1E), ('zxcvbnm', 0x2C)):
    for _k, _c in enumerate(_r):
        KEYNAMES[_c] = _b + _k
for _k in range(1, 10):
    KEYNAMES['f%d' % _k] = 0x3A + _k


def parse_keys(fn):
    """script (same format as hosttest.c): 'tick scanhex' or 'tick +key [hold ticks]' (press, then release), '#' comments"""
    keys = []
    for ln in open(fn, encoding='utf-8'):
        p = ln.split('#')[0].split()
        if len(p) < 2 or p[1] in ('shot', 'quit'):
            continue
        t = int(p[0])
        if p[1].startswith('+'):
            sc = KEYNAMES[p[1][1:]]
            hold = int(p[2]) if len(p) > 2 else 2
            keys.append((t, sc))
            keys.append((t + hold, sc | 0x80))
        else:
            keys.append((t, int(p[1], 16)))
    keys.sort(key=lambda e: e[0])
    return keys


if __name__ == '__main__':
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 300
    every = int(sys.argv[2]) if len(sys.argv) > 2 else 50
    keys = parse_keys(sys.argv[3]) if len(sys.argv) > 3 else []
    m = Machine(keys=keys)
    shots = {t: os.path.join(ROOT, '_e_%05d.png' % t) for t in range(every, n + 1, every)}
    print(m.run(n, shots=shots))
    print('\n'.join(m.log[:100]))
