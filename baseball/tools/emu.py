# Reference emulator running the original Street Sports Baseball (Epyx 1988, IBM CGA) in unicorn real mode
#   BBGAME=ball (BALL.EXE) / sel (SELECT.EXE) -- image.py
#   - CGA screen is the plain B800 memory (mode 4, 320x200 4 colors)
#   - clock (same rules as the translated C's bbrt.c, deterministic):
#       BALL : the int 1Ch handler is injected only at 'poll points' (tools/polls.py: waiting on [abc4]).
#              Keys go to the game's int 9 handler as scan codes (port 60h).
#       SELECT: no hooked interrupts.  int 1Ah reads and int 16h (no key) are the poll points:
#              one tick elapses each time.  Keys via int 16h (scan<<8 | ascii).
import struct, sys, os
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import image
from image import LOADSEG, PSP, ROOT, GAME

BIOSSEG = 0xF000
MEMTOP = 0x9FFF


class Exit(Exception):
    pass


# scan code -> ASCII (value int 16h returns)
ASCII = {}
for _row, _sc in (('1234567890-=', 2), ('qwertyuiop[]', 0x10), ("asdfghjkl;'`", 0x1E), ('\\zxcvbnm,./', 0x2B)):
    for _k, _c in enumerate(_row):
        ASCII[_sc + _k] = ord(_c)
ASCII.update({0x01: 27, 0x0E: 8, 0x0F: 9, 0x1C: 13, 0x39: 32})


def bios_word(sc):
    return (sc << 8) | ASCII.get(sc, 0)


def cga_rgb(mode_reg, color_reg):
    """the four CGA mode 4 colors (from 3D8/3D9 values)"""
    base = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170), (170, 85, 0), (170, 170, 170),
            (85, 85, 85), (85, 85, 255), (85, 255, 85), (85, 255, 255), (255, 85, 85), (255, 85, 255), (255, 255, 85), (255, 255, 255)]
    bg = color_reg & 15
    pal = (color_reg >> 5) & 1
    inten = 8 if color_reg & 0x10 else 0
    if mode_reg & 4:
        c = [3, 4, 7]
    else:
        c = [3, 5, 7] if pal else [2, 4, 6]
    return [base[bg]] + [base[x + inten] for x in c]


class Machine:
    def __init__(self, keys=None):
        mu = self.mu = Uc(UC_ARCH_X86, UC_MODE_16)
        mu.mem_map(0, 0x110000)
        img = bytearray(image.IMG)
        for r in image.RELOC:
            v = struct.unpack('<H', img[r:r + 2])[0]
            img[r:r + 2] = struct.pack('<H', (v + LOADSEG) & 0xFFFF)
        mu.mem_write(LOADSEG * 16, bytes(img))
        h = image.GH
        mu.mem_write(PSP * 16, b'\xcd\x20')
        mu.mem_write(PSP * 16 + 2, struct.pack('<H', MEMTOP + 1))
        mu.mem_write(PSP * 16 + 0x2C, struct.pack('<H', 0x0F00))
        mu.mem_write(0xF000, b'PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0\x01\0C:\\' + image.EXE.encode() + b'\0')
        mu.mem_write(PSP * 16 + 0x80, b'\x00\r')
        for n in range(256):
            mu.mem_write(n * 4, struct.pack('<HH', n * 4, BIOSSEG))
            mu.mem_write(BIOSSEG * 16 + n * 4, bytes([0xCD, n, 0xCF, 0x90]))
        mu.mem_write(0x410, struct.pack('<H', 0x0021))
        mu.mem_write(0x41A, struct.pack('<HH', 0x1E, 0x1E))
        mu.mem_write(0x413, struct.pack('<H', 640))
        mu.mem_write(0x449, bytes([3]))
        mu.mem_write(0x44A, struct.pack('<H', 80))
        mu.mem_write(0x463, struct.pack('<H', 0x3D4))
        mu.mem_write(0xFFFFE, bytes([0xFC]))
        mu.mem_write(0xFFA6E, open(os.path.join(ROOT, 'ROMFONT.BIN'), 'rb').read())   # BIOS 8x8 font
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
        self.handles = {}
        self.ticks = 0
        self.log = []
        self.memfree = LOADSEG + (len(image.GIMG) + 15) // 16 + h[5] + 0x100
        self.vmode = 3
        self.port60 = 0
        self.nint = 0
        self.spk = []
        self.cga_mode = 0x0A
        self.cga_color = 0x30
        self.tpend = 0
        self.kbuf = -1
        self.npoll = 0
        self.nirq = 0
        self.trace = None
        self.every = 1
        self.shotlist = {}
        self.stopped = False
        self.maxticks = 1 << 30
        self.bioskeys = []          # keys to deliver via int 16h (SELECT)
        self.dta = PSP * 16 + 0x80
        self.sel16 = 0
        self.savedir = os.environ.get('BBSAVE') or os.path.join(ROOT, '_emusave')
        os.makedirs(self.savedir, exist_ok=True)
        if os.environ.get('BBGAM'):
            import shutil
            shutil.copy(os.path.join(ROOT, os.environ['BBGAM']), os.path.join(self.savedir, 'BALL.GAM'))

    # ---- ports ----
    def on_out(self, mu, port, size, value, ud):
        if port in (0x61, 0x42, 0x43):
            self.spk.append((self.ticks, port, value & 0xFF))
        elif port == 0x3D8:
            self.cga_mode = value & 0xFF
        elif port == 0x3D9:
            self.cga_color = value & 0xFF

    def on_in(self, mu, port, size, ud):
        if port == 0x60:
            return self.port60
        if port == 0x61:
            return 0
        if port == 0x201:
            return 0xFF
        if port == 0x3DA:
            self.nint += 1
            return 0x09 if self.nint & 1 else 0
        if port == 0x21:
            return 0xB8
        return 0xFF

    def ivt(self, n):
        return struct.unpack('<HH', self.mu.mem_read(n * 4, 4))

    def hooked(self, n):
        return self.ivt(n)[1] != BIOSSEG

    def setcf(self, on):
        f = self.mu.reg_read(UC_X86_REG_EFLAGS)
        self.mu.reg_write(UC_X86_REG_EFLAGS, (f | 1) if on else (f & ~1))

    def setzf(self, on):
        f = self.mu.reg_read(UC_X86_REG_EFLAGS)
        self.mu.reg_write(UC_X86_REG_EFLAGS, (f | 0x40) if on else (f & ~0x40))

    def cstr(self, seg, off):
        s = b''
        while True:
            c = self.mu.mem_read(seg * 16 + off, 1)[0]
            if c == 0:
                return s
            s += bytes([c])
            off += 1

    def path(self, seg, off, save=False):
        s = self.cstr(seg, off).decode('latin1').replace('\\', '/').split('/')[-1].split(':')[-1].strip()
        if save:
            return os.path.join(self.savedir, s.upper())
        for f in os.listdir(os.path.join(ROOT, 'orig')):
            if f.lower() == s.lower():
                return os.path.join(ROOT, 'orig', f)
        return os.path.join(ROOT, 'orig', s.upper())

    # ---- clock / poll (same rules as bbrt.c bb_poll) ----
    def plat_key(self):
        if self.keys and self.keys[0][0] <= self.ticks:
            return self.keys.pop(0)[1]
        return -1

    def tick(self):
        self.ticks += 1
        if self.ticks in self.shotlist:
            self.screen(self.shotlist[self.ticks])
        if self.ticks >= self.maxticks:
            self.stopped = True
            self.mu.emu_stop()

    def sel_poll(self):
        """SELECT: on each int 1Ah / int 16h(no key).  Incoming keys go to the BIOS buffer"""
        self.npoll += 1
        if self.trace and self.npoll % self.every == 0:
            self.trace.write(self.state_line(0) + '\n')
        self.tick()
        while True:
            k = self.plat_key()
            if k < 0:
                break
            if not k & 0x80:
                self.bioskeys.append(bios_word(k))

    def on_int(self, mu, n, ud):
        r = mu.reg_read
        w = mu.reg_write
        ax = r(UC_X86_REG_AX)
        ah, al = ax >> 8, ax & 0xFF
        if n == 0x10:
            if ah == 0:
                self.vmode = al & 0x7F
                mu.mem_write(0x449, bytes([self.vmode]))
                mu.mem_write(0xB8000, bytes(0x4000))
                self.cga_mode = 0x0A if self.vmode in (4, 5) else 0x29
                self.cga_color = 0x30
                self.log.append('mode %02X' % al)
            elif ah == 0x0B:
                bx = r(UC_X86_REG_BX)
                if bx >> 8 == 0:
                    self.cga_color = (self.cga_color & 0xE0) | (bx & 0x1F)
                else:
                    self.cga_color = (self.cga_color & 0xDF) | ((bx & 1) << 5)
            elif ah == 0x0F:
                w(UC_X86_REG_AX, 0x2800 | self.vmode)
                w(UC_X86_REG_BX, 0)
            elif ah == 0x02:
                dx = r(UC_X86_REG_DX)
                mu.mem_write(0x450, struct.pack('<H', dx))
            elif ah == 0x03:
                w(UC_X86_REG_DX, struct.unpack('<H', mu.mem_read(0x450, 2))[0])
                w(UC_X86_REG_CX, 0x0607)
            elif ah in (0x09, 0x0A, 0x0E):
                self.gchar(al, r(UC_X86_REG_BX) & 0xFF, 1 if ah == 0x0E else r(UC_X86_REG_CX), ah == 0x0E)
            elif ah == 0x01:
                pass
            else:
                self.log.append('int10 ah=%02X al=%02X' % (ah, al))
        elif n == 0x11:
            w(UC_X86_REG_AX, 0x0021)
        elif n == 0x16:
            if ah in (0, 0x10):
                while not self.bioskeys:
                    self.sel_poll()
                    if self.stopped:
                        return
                self.sel16 = 0
                w(UC_X86_REG_AX, self.bioskeys.pop(0))
            elif ah in (1, 0x11):
                # tick from the second consecutive 'no key' query (same as bbrt.c)
                if not self.bioskeys:
                    if self.sel16:
                        self.sel_poll()
                    self.sel16 = 1
                if self.bioskeys:
                    w(UC_X86_REG_AX, self.bioskeys[0])
                    self.setzf(False)
                else:
                    self.setzf(True)
            elif ah == 2:
                w(UC_X86_REG_AX, ax & 0xFF00)
        elif n == 0x1A:
            if ah == 0:
                self.sel16 = 0
                self.sel_poll()
                w(UC_X86_REG_CX, self.ticks >> 16)
                w(UC_X86_REG_DX, self.ticks & 0xFFFF)
                w(UC_X86_REG_AX, 0)
        elif n == 0x13:
            self.log.append('int13 ax=%04X cx=%04X' % (ax, r(UC_X86_REG_CX)))
            w(UC_X86_REG_AX, 0)
            self.setcf(False)
        elif n == 0x21:
            self.int21(ah, al)
        elif n == 0x20:
            raise Exit(0)
        elif n == 0x1C or n == 0x08 or n == 0x09:
            pass
        else:
            self.log.append('int %02X ax=%04X at %04X:%04X' % (n, ax, r(UC_X86_REG_CS), r(UC_X86_REG_IP)))

    def gchar(self, ch, attr, count, tty):
        """BIOS text output (graphics mode 4): 8x8 font, color attr&3, XOR if attr&80 (same as bbrt.c gchar)"""
        mu = self.mu
        col, row = mu.mem_read(0x450, 2)
        if tty:
            if ch == 13:
                col = 0
            elif ch == 10:
                row = min(row + 1, 24)
            elif ch == 7:
                pass
            elif ch == 8:
                col = max(col - 1, 0)
            else:
                self.gchar(ch, attr, 1, False)
                col += 1
                if col >= 40:
                    col = 0
                    row = min(row + 1, 24)
            mu.mem_write(0x450, bytes([col, row]))
            return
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

    def int21(self, ah, al):
        mu = self.mu
        r = mu.reg_read
        w = mu.reg_write
        ok = True
        if ah == 0x25:
            mu.mem_write(al * 4, struct.pack('<HH', r(UC_X86_REG_DX), r(UC_X86_REG_DS)))
            self.log.append('setvec %02X -> %04X:%04X' % (al, r(UC_X86_REG_DS), r(UC_X86_REG_DX)))
        elif ah == 0x35:
            o, s = self.ivt(al)
            w(UC_X86_REG_BX, o)
            w(UC_X86_REG_ES, s)
        elif ah == 0x4A:
            pass
        elif ah == 0x48:
            want = r(UC_X86_REG_BX)
            seg = self.memfree + 1
            if seg + want > MEMTOP:
                w(UC_X86_REG_BX, max(0, MEMTOP - seg))
                w(UC_X86_REG_AX, 8)
                ok = False
            else:
                self.memfree += want + 1
                w(UC_X86_REG_AX, seg)
            self.log.append('alloc %04X -> %s' % (want, 'ok' if ok else 'fail'))
        elif ah == 0x49:
            pass
        elif ah in (0x3C, 0x3D, 0x5B):
            p = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX), True)
            try:
                if ah != 0x3D:
                    f = open(p, 'w+b')
                elif al & 3:
                    if not os.path.exists(p):
                        src = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
                        if os.path.exists(src):
                            open(p, 'wb').write(open(src, 'rb').read())
                    f = open(p, 'r+b')
                elif os.path.exists(p):
                    f = open(p, 'rb')
                else:
                    p = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
                    f = open(p, 'rb')
                hnd = 5
                while hnd in self.handles:
                    hnd += 1
                self.handles[hnd] = f
                w(UC_X86_REG_AX, hnd)
                self.log.append('open %s -> %d' % (os.path.basename(p), hnd))
            except OSError:
                self.log.append('open %s failed' % os.path.basename(p))
                w(UC_X86_REG_AX, 2)
                ok = False
        elif ah == 0x3E:
            f = self.handles.pop(r(UC_X86_REG_BX), None)
            if f:
                f.close()
        elif ah == 0x3F:
            hnd, n = r(UC_X86_REG_BX), r(UC_X86_REG_CX)
            a = r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX)
            f = self.handles.get(hnd)
            if f is None:
                w(UC_X86_REG_AX, 0 if hnd == 0 else 6)
                ok = hnd == 0
            else:
                b = f.read(n)
                mu.mem_write(a, b)
                w(UC_X86_REG_AX, len(b))
                self.log.append('read %d got %d' % (n, len(b)))
        elif ah == 0x40:
            hnd, n = r(UC_X86_REG_BX), r(UC_X86_REG_CX)
            f = self.handles.get(hnd)
            data = bytes(mu.mem_read(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX), n))
            if hnd in (1, 2):
                self.log.append('stdout %r' % data)
                w(UC_X86_REG_AX, n)
            elif f is None:
                w(UC_X86_REG_AX, 6)
                ok = False
            else:
                f.write(data)
                f.flush()
                w(UC_X86_REG_AX, n)
                self.log.append('write %d' % n)
        elif ah == 0x42:
            f = self.handles.get(r(UC_X86_REG_BX))
            off = (r(UC_X86_REG_CX) << 16) | r(UC_X86_REG_DX)
            if off & 0x80000000:
                off -= 1 << 32
            f.seek(off, al)
            p = f.tell()
            w(UC_X86_REG_AX, p & 0xFFFF)
            w(UC_X86_REG_DX, p >> 16)
        elif ah == 0x44:
            w(UC_X86_REG_DX, 0x80 if r(UC_X86_REG_BX) < 3 else 0)
        elif ah == 0x09:
            s = b''
            a = r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX)
            while mu.mem_read(a, 1) != b'$' and len(s) < 200:
                s += bytes(mu.mem_read(a, 1))
                a += 1
            self.log.append('print %r' % s)
        elif ah == 0x1A:
            self.dta = r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX)
        elif ah == 0x4E:
            p = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX), True)
            if not os.path.exists(p):
                p = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
            if os.path.exists(p):
                n = os.path.getsize(p)
                name = self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX)).decode('latin1').replace('/', '\\').split('\\')[-1].split(':')[-1].strip().upper()[:12]
                d = bytearray(43)
                d[0x15] = 0x20
                d[0x1A:0x1E] = struct.pack('<I', n)
                d[0x1E:0x1E + len(name)] = name.encode()
                mu.mem_write(self.dta, bytes(d))
                w(UC_X86_REG_AX, 0)
            else:
                w(UC_X86_REG_AX, 2)
                ok = False
        elif ah == 0x43:
            if al == 0:
                p = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX), True)
                if not os.path.exists(p):
                    p = self.path(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
                if os.path.exists(p):
                    w(UC_X86_REG_CX, 0x20)
                else:
                    w(UC_X86_REG_AX, 2)
                    ok = False
        elif ah == 0x4C:
            raise Exit(al)
        elif ah == 0x30:
            w(UC_X86_REG_AX, 0x0003)
        elif ah == 0x19:
            w(UC_X86_REG_AX, (ax_ := r(UC_X86_REG_AX)) & 0xFF00 | 2)
        elif ah == 0x0E:
            w(UC_X86_REG_AX, r(UC_X86_REG_AX) & 0xFF00 | 3)
        else:
            self.log.append('int21 ah=%02X al=%02X' % (ah, al))
        self.setcf(not ok)

    # ---- running ----
    def run(self, maxticks, trace=None, shots=None, every=1, blocks=None):
        from unicorn import UC_HOOK_CODE, UC_HOOK_BLOCK
        mu = self.mu
        L = LOADSEG * 16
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
        for a, head in polls.POLLS:
            cond = FL[scan.code[a].mnemonic]
            seg = scan.iseg[a]
            mu.hook_add(UC_HOOK_CODE, self.on_poll, (cond, (head - seg * 16) & 0xFFFF), L + a, L + a)
        for a, i in scan.code.items():
            if i.mnemonic == 'pushf':
                mu.hook_add(UC_HOOK_CODE, self.on_after_pushf, None, L + a + 1, L + a + 1)
            elif i.mnemonic == 'lahf':
                mu.hook_add(UC_HOOK_CODE, self.on_lahf, None, L + a, L + a)
                mu.hook_add(UC_HOOK_CODE, self.on_after_lahf, None, L + a + 1, L + a + 1)

        def reboot(mu, addr, size, ud):
            raise Exit('reboot')
        mu.hook_add(UC_HOOK_CODE, reboot, None, 0xFFFF0, 0xFFFF0)
        if blocks is not None:
            def hb(mu, addr, size, ud):
                cs = mu.reg_read(UC_X86_REG_CS)
                blocks.add((cs - LOADSEG, addr - cs * 16))
            mu.hook_add(UC_HOOK_BLOCK, hb)
        res = 'stopped'
        idle = 0
        while True:
            cs = mu.reg_read(UC_X86_REG_CS)
            ip = mu.reg_read(UC_X86_REG_IP)
            n0 = self.npoll
            try:
                mu.emu_start(cs * 16 + ip, 0xFFFFF, 0, 5000000)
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
            cs = mu.reg_read(UC_X86_REG_CS)
            ip = mu.reg_read(UC_X86_REG_IP)
            if cs == 0xFFFF:
                res = 'reboot (ctrl-alt-del)'
                break
            idle = idle + 1 if self.npoll == n0 else 0
            if idle >= 10:
                res = 'HANG (no poll in 50M insns) at %04X:%04X' % (cs - LOADSEG, ip)
                break
        if self.trace:
            self.trace.close()
        return res + ' ticks %d polls %d irqs %d' % (self.ticks, self.npoll, self.nirq)

    def on_lahf(self, mu, addr, size, ud):
        self.lahf_at = addr + 1

    def on_after_lahf(self, mu, addr, size, ud):
        if getattr(self, 'lahf_at', None) != addr:
            return
        self.lahf_at = None
        ax = mu.reg_read(UC_X86_REG_AX)
        mu.reg_write(UC_X86_REG_AX, (ax & 0xC1FF) | 0x0200)

    def on_after_pushf(self, mu, addr, size, ud):
        a = mu.reg_read(UC_X86_REG_SS) * 16 + mu.reg_read(UC_X86_REG_SP)
        v = struct.unpack('<H', mu.mem_read(a, 2))[0]
        mu.mem_write(a, struct.pack('<H', (v & 0x0EC1) | 0x0002))

    def on_poll(self, mu, addr, size, ud):
        cond, head = ud
        fl = mu.reg_read(UC_X86_REG_EFLAGS)
        if not cond(fl) or not fl & 0x200:
            return
        self.npoll += 1
        if self.kbuf < 0:
            self.kbuf = self.plat_key()
        if self.kbuf < 0 and not self.tpend:
            self.tpend = 1
            self.tick()
            if self.stopped:
                return
            self.kbuf = self.plat_key()
        irq = 9 if self.kbuf >= 0 else 8 if self.tpend else 0
        if self.trace and self.npoll % self.every == 0:
            self.trace.write(self.state_line(irq) + '\n')
        n = 0
        if self.kbuf >= 0:
            k = self.kbuf
            self.kbuf = -1
            if self.hooked(9):
                self.port60 = k
                n = 9
        elif self.tpend:
            self.tpend = 0
            if self.hooked(8):
                n = 8
            elif self.hooked(0x1C):
                n = 0x1C
        if not n:
            return
        # IRQ: push FLAGS(IF|DF), CS, loop head and go to the handler
        self.nirq += 1
        ss, sp = mu.reg_read(UC_X86_REG_SS), mu.reg_read(UC_X86_REG_SP)
        cs = mu.reg_read(UC_X86_REG_CS)
        sp = (sp - 6) & 0xFFFF
        mu.mem_write(ss * 16 + sp, struct.pack('<HHH', head, cs, (fl & 0x0600) | 0x0002))
        mu.reg_write(UC_X86_REG_SP, sp)
        mu.reg_write(UC_X86_REG_EFLAGS, fl & ~0x300)
        o, sg = self.ivt(n)
        mu.reg_write(UC_X86_REG_CS, sg)
        mu.reg_write(UC_X86_REG_IP, o)

    def state_line(self, irq):
        import zlib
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
        im = Image.frombytes('P', (320, 200), bytes(self.pixels()))
        pal = []
        for c in cga_rgb(self.cga_mode, self.cga_color):
            pal += list(c)
        im.putpalette(pal + [0] * (768 - len(pal)))
        im.convert('RGB').resize((640, 400), Image.NEAREST).save(fn)


KEYNAMES = {'enter': 0x1C, 'up': 0x48, 'down': 0x50, 'left': 0x4B, 'right': 0x4D, 'space': 0x39, 'esc': 0x01,
            'tab': 0x0F, 'home': 0x47, 'end': 0x4F, 'pgup': 0x49, 'pgdn': 0x51, 'ins': 0x52, 'del': 0x53,
            'ctrl': 0x1D, 'alt': 0x38, 'lshift': 0x2A, 'rshift': 0x36}
for _r, _b in (('1234567890', 2), ('qwertyuiop', 0x10), ('asdfghjkl', 0x1E), ('zxcvbnm', 0x2C)):
    for _k, _c in enumerate(_r):
        KEYNAMES[_c] = _b + _k
for _k in range(1, 10):
    KEYNAMES['f%d' % _k] = 0x3A + _k


def keycode(k):
    return KEYNAMES[k]


def parse_keys(fn):
    """script (same format as hosttest.c): 'tick hexscan' or 'tick +key [pressticks]' (release after press), '#' comments"""
    keys = []
    for ln in open(fn, encoding='utf-8'):
        p = ln.split('#')[0].split()
        if len(p) < 2 or p[1] in ('shot', 'quit'):
            continue
        t = int(p[0])
        if p[1].startswith('+'):
            sc = keycode(p[1][1:])
            hold = int(p[2]) if len(p) > 2 else 2
            keys.append((t, sc))
            keys.append((t + hold, sc | 0x80))
        else:
            keys.append((t, int(p[1], 16)))
    keys.sort(key=lambda e: e[0])
    return keys


if __name__ == '__main__':
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 200
    every = int(sys.argv[2]) if len(sys.argv) > 2 else 50
    keys = parse_keys(sys.argv[3]) if len(sys.argv) > 3 else []
    m = Machine(keys=keys)
    shots = {t: os.path.join(ROOT, '_e_%s_%04d.png' % (GAME, t)) for t in range(every, n + 1, every)}
    print(m.run(n, shots=shots))
    print('\n'.join(m.log[:200]))
