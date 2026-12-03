# Reference emulator that runs AV.EXE (Arcade Volleyball 1988) with unicorn (8086 real mode)
#   Emulates only as much BIOS/DOS as needed.
import struct, sys, os, zlib
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
EXE = os.path.join(ROOT, 'AV.EXE')

LOADSEG = 0x1000                # load segment (PSP = LOADSEG - 0x10)
PSP = LOADSEG - 0x10
BIOSSEG = 0xF000
MEMTOP = 0xA000


class Exit(Exception):
    pass


class Machine:
    def __init__(self, keys=None, args='', files_dir=ROOT):
        mu = self.mu = Uc(UC_ARCH_X86, UC_MODE_16)
        mu.mem_map(0, 0x110000)
        E = open(EXE, 'rb').read()
        h = struct.unpack('<14H', E[:28])
        hdr = h[4] * 16
        img = bytearray(E[hdr:])
        for i in range(h[3]):
            o, s = struct.unpack('<HH', E[h[12] + 4 * i:h[12] + 4 * i + 4])
            a = s * 16 + o
            v = struct.unpack('<H', img[a:a + 2])[0]
            img[a:a + 2] = struct.pack('<H', (v + LOADSEG) & 0xFFFF)
        mu.mem_write(LOADSEG * 16, bytes(img))
        mu.mem_write(PSP * 16, b'\xcd\x20')
        mu.mem_write(PSP * 16 + 2, struct.pack('<H', MEMTOP))
        # environment: empty environment + program name
        envseg = 0x0800
        env = b'PATH=C:\\\x00COMSPEC=C:\\COMMAND.COM\x00\x00\x01\x00C:\\DLOAD.EXE\x00'
        mu.mem_write(envseg * 16, env)
        mu.mem_write(PSP * 16 + 0x2C, struct.pack('<H', envseg))
        a = args.encode()
        mu.mem_write(PSP * 16 + 0x80, bytes([len(a)]) + a + b'\r')
        for n in range(256):
            mu.mem_write(n * 4, struct.pack('<HH', n * 4, BIOSSEG))
            mu.mem_write(BIOSSEG * 16 + n * 4, bytes([0xCD, n, 0xCF, 0x90]))
        mu.mem_write(0x41A, struct.pack('<HH', 0x1E, 0x1E))
        mu.mem_write(0x413, struct.pack('<H', 640))
        mu.mem_write(0x410, struct.pack('<H', 0x0021))     # equipment: 80x25 color
        mu.mem_write(0x449, bytes([3]))
        mu.mem_write(0x44A, struct.pack('<H', 80))
        mu.mem_write(0x463, struct.pack('<H', 0x3D4))
        mu.mem_write(0x484, bytes([24]))
        mu.mem_write(0xFFFFE, bytes([0xFC]))
        mu.mem_write(0xFFA6E, open(os.path.join(ROOT, 'ROMFONT.BIN'), 'rb').read())   # BIOS 8x8 font
        self.mouse = False
        self.joy = 0xFF              # value returned by port 201h (no joystick)
        mu.reg_write(UC_X86_REG_CS, LOADSEG + h[11])
        mu.reg_write(UC_X86_REG_IP, h[10])
        mu.reg_write(UC_X86_REG_SS, LOADSEG + h[7])
        mu.reg_write(UC_X86_REG_SP, h[8])
        mu.reg_write(UC_X86_REG_DS, PSP)
        mu.reg_write(UC_X86_REG_ES, PSP)
        mu.hook_add(UC_HOOK_INTR, self.on_int)
        mu.hook_add(UC_HOOK_INSN, self.on_in, None, 1, 0, UC_X86_INS_IN)
        mu.hook_add(UC_HOOK_INSN, self.on_out, None, 1, 0, UC_X86_INS_OUT)
        self.keys = list(keys or [])
        self.files_dir = files_dir
        self.handles = {}
        self.ticks = 0
        self.vmode = 3
        self.row = self.col = 0
        self.log = []
        self.port61 = 0
        self.polls = 0
        self.nint = 0
        self.mcb_next = 0
        self.dta = 0
        self.find = []
        self.stop_now = False
        self.on_poll = None
        self.pending = []           # hardware interrupt numbers to deliver
        self.vfiles = {}            # created files (not written to disk)
        self.port60 = 0
        self.port3d9 = 0
        self.bios_pal = 0x30
        self.pit2 = 0
        self.mbtn = 0
        self.mdx = 0

    def joy_in(self):
        return self.joy

    def joy_fire(self):
        pass

    def rb(self, a, n):
        return bytes(self.mu.mem_read(a, n))

    def cstr(self, seg, off, term=0):
        s = b''
        while True:
            c = self.mu.mem_read(seg * 16 + off, 1)[0]
            if c == term:
                return s.decode('latin1')
            s += bytes([c])
            off += 1

    def setcf(self, on):
        f = self.mu.reg_read(UC_X86_REG_EFLAGS)
        self.mu.reg_write(UC_X86_REG_EFLAGS, (f | 1) if on else (f & ~1))

    def setzf(self, on):
        f = self.mu.reg_read(UC_X86_REG_EFLAGS)
        self.mu.reg_write(UC_X86_REG_EFLAGS, (f | 0x40) if on else (f & ~0x40))

    def backtrace(self, n=8):
        r = self.mu.reg_read
        ss = r(UC_X86_REG_SS)
        bp = r(UC_X86_REG_BP)
        out = []
        for i in range(n):
            if bp == 0:
                break
            obp, ip, cs = struct.unpack('<HHH', self.rb(ss * 16 + bp, 6))
            out.append('%04X:%04X' % ((cs - LOADSEG) & 0xFFFF, ip))
            if obp <= bp:
                break
            bp = obp
        return ' <- '.join(out)

    def where(self):
        cs = self.mu.reg_read(UC_X86_REG_CS)
        ip = self.mu.reg_read(UC_X86_REG_IP)
        return '%04X:%04X' % ((cs - LOADSEG) & 0xFFFF, ip)

    # ---- Keyboard ----
    def peek_key(self):
        if not self.keys:
            return None
        n, k = self.keys[0]
        if n > 0:
            self.keys[0] = (n - 1, k)
            return None
        return k

    def block_key(self):
        while self.keys and self.peek_key() is None:
            pass
        if not self.keys:
            raise Exit('keys exhausted (blocking)')
        return self.pop_key()

    def pop_key(self):
        n, k = self.keys.pop(0)
        self.log.append('%s key %04X  bt %s' % (self.where(), k, self.backtrace()))
        return k

    # ---- Delivering interrupts ----
    def vector(self, n):
        mu = self.mu
        cs = mu.reg_read(UC_X86_REG_CS)
        ip = mu.reg_read(UC_X86_REG_IP)
        fl = mu.reg_read(UC_X86_REG_EFLAGS) & 0xFFFF
        ss = mu.reg_read(UC_X86_REG_SS)
        sp = (mu.reg_read(UC_X86_REG_SP) - 6) & 0xFFFF
        mu.mem_write(ss * 16 + sp, struct.pack('<HHH', ip, cs, fl))
        mu.reg_write(UC_X86_REG_SP, sp)
        mu.reg_write(UC_X86_REG_EFLAGS, fl & ~0x0300)
        off, seg = struct.unpack('<HH', mu.mem_read(n * 4, 4))
        mu.reg_write(UC_X86_REG_CS, seg)
        mu.reg_write(UC_X86_REG_IP, off)

    def hooked(self, n):
        off, seg = struct.unpack('<HH', self.mu.mem_read(n * 4, 4))
        return seg != BIOSSEG

    def irq(self, n, port60=None):
        # deliver a hardware interrupt (if called inside a code hook, run delivers it after stopping)
        if port60 is not None:
            self.port60 = port60
        self.pending.append(n)
        self.mu.emu_stop()

    def on_int(self, mu, n, ud):
        cs = mu.reg_read(UC_X86_REG_CS)
        if cs != BIOSSEG and self.hooked(n):
            self.vector(n)
            return
        r = mu.reg_read
        ax = r(UC_X86_REG_AX)
        ah, al = ax >> 8, ax & 0xFF
        self.nint += 1
        if n == 0x10:
            self.int10(ah, al)
        elif n == 0x16:
            if ah in (1, 0x11):
                k = self.peek_key()
                if self.on_poll:
                    self.on_poll(self)
                if k is None:
                    self.setzf(True)
                    self.polls += 1
                    if not self.keys and self.polls > 20000:
                        raise Exit('keys exhausted')
                else:
                    mu.reg_write(UC_X86_REG_AX, k)
                    self.setzf(False)
            elif ah in (0, 0x10):
                if self.on_poll:
                    self.on_poll(self)
                mu.reg_write(UC_X86_REG_AX, self.block_key())
            elif ah == 2:
                mu.reg_write(UC_X86_REG_AX, ax & 0xFF00)
        elif n == 0x1A:
            if ah == 0:
                self.ticks += 1
                mu.reg_write(UC_X86_REG_CX, (self.ticks >> 16) & 0xFFFF)
                mu.reg_write(UC_X86_REG_DX, self.ticks & 0xFFFF)
                mu.reg_write(UC_X86_REG_AX, 0)
        elif n == 0x21:
            self.int21(ah, al)
        elif n == 0x11:
            mu.reg_write(UC_X86_REG_AX, 0x0021)
        elif n == 0x33:
            if self.mouse:
                self.int33(ax)
            else:
                mu.reg_write(UC_X86_REG_AX, 0)
        elif n == 0x12:
            mu.reg_write(UC_X86_REG_AX, 640)
        elif n == 0x20:
            raise Exit(0)
        else:
            self.log.append('%s int %02X ax=%04X' % (self.where(), n, ax))

    def int10(self, ah, al):
        mu = self.mu
        r = mu.reg_read
        if ah == 0x00:
            self.vmode = al & 0x7F
            self.bios_pal = 0x3F if self.vmode == 6 else 0x30
            if not al & 0x80:
                if self.vmode in (2, 3):
                    mu.mem_write(0xB8000, b'\x20\x07' * 0x2000)
                else:
                    mu.mem_write(0xB8000, bytes(0x8000))
            mu.mem_write(0x449, bytes([self.vmode]))
            self.log.append('%s mode %d' % (self.where(), al))
        elif ah == 0x0F:
            mu.reg_write(UC_X86_REG_AX, (80 if self.vmode in (2, 3) else 40) << 8 | self.vmode)
            mu.reg_write(UC_X86_REG_BX, r(UC_X86_REG_BX) & 0xFF)
        elif ah == 0x02:
            dx = r(UC_X86_REG_DX)
            self.row, self.col = dx >> 8, dx & 0xFF
        elif ah == 0x03:
            mu.reg_write(UC_X86_REG_DX, (self.row << 8) | self.col)
            mu.reg_write(UC_X86_REG_CX, 0x0607)
        elif ah == 0x0B:
            bh = r(UC_X86_REG_BX) >> 8
            bl = r(UC_X86_REG_BX) & 0xFF
            if bh == 0:
                self.bios_pal = (self.bios_pal & 0xE0) | (bl & 0x1F)
            else:
                self.bios_pal = (self.bios_pal & 0xDF) | (0x20 if bl & 1 else 0)
            self.port3d9 = self.bios_pal
        elif ah == 0x1A:
            mu.reg_write(UC_X86_REG_AX, 0x001A)
            mu.reg_write(UC_X86_REG_BX, 0x0008)     # VGA color
        elif ah == 0x12:
            if r(UC_X86_REG_BX) & 0xFF == 0x10:
                mu.reg_write(UC_X86_REG_BX, 0x0003)
                mu.reg_write(UC_X86_REG_CX, 0x0009)
        elif ah == 0x08:
            a = 0xB8000 + (self.row * 80 + self.col) * 2
            ch, at = self.rb(a, 2)
            mu.reg_write(UC_X86_REG_AX, at << 8 | ch)
        elif ah in (0x09, 0x0A):
            cx = r(UC_X86_REG_CX)
            bl = r(UC_X86_REG_BX) & 0xFF
            a = 0xB8000 + (self.row * 80 + self.col) * 2
            for i in range(cx):
                if ah == 9:
                    mu.mem_write(a + 2 * i, bytes([al, bl]))
                else:
                    mu.mem_write(a + 2 * i, bytes([al]))
        elif ah == 0x0E:
            if al == 13:
                self.col = 0
            elif al == 10:
                self.row += 1
            elif al == 8:
                self.col = max(0, self.col - 1)
            elif al == 7:
                pass
            else:
                if self.vmode in (2, 3):
                    mu.mem_write(0xB8000 + (self.row * 80 + self.col) * 2, bytes([al]))
                self.col += 1
                if self.col >= 80:
                    self.col = 0
                    self.row += 1
            if self.row >= 25:
                self.row = 24
                if self.vmode in (2, 3):
                    v = self.rb(0xB8000 + 160, 160 * 24)
                    mu.mem_write(0xB8000, v + b'\x20\x07' * 80)
        elif ah in (0x06, 0x07) and al == 0 and self.vmode in (4, 5):
            # clear window (cleardevice of the BGI CGA driver): character cell = 8 rows x 2 bytes
            cx, dx = r(UC_X86_REG_CX), r(UC_X86_REG_DX)
            c0, r0, c1, r1 = cx & 0xFF, cx >> 8, min(dx & 0xFF, 39), min(dx >> 8, 24)
            fill = bytes([((r(UC_X86_REG_BX) >> 8) & 3) * 0x55]) * ((c1 - c0 + 1) * 2)
            for row in range(r0, r1 + 1):
                for ln in range(8):
                    y = row * 8 + ln
                    mu.mem_write(0xB8000 + (y & 1) * 0x2000 + (y >> 1) * 80 + c0 * 2, fill)
        elif ah in (0x06, 0x07, 0x01, 0x05, 0x10, 0x11):
            pass
        else:
            self.log.append('%s int10 ah=%02X al=%02X' % (self.where(), ah, al))

    def path(self, name):
        name = name.replace('/', '\\').split('\\')[-1]
        if ':' in name:
            name = name.split(':')[-1]
        base, dot, ext = name.upper().partition('.')
        return os.path.join(self.files_dir, base[:8] + (dot + ext[:3] if dot else ''))

    def int21(self, ah, al):
        mu = self.mu
        r = mu.reg_read
        ok = True
        if ah == 0x30:
            mu.reg_write(UC_X86_REG_AX, 0x0005)      # DOS 5.0
            mu.reg_write(UC_X86_REG_BX, 0)
            mu.reg_write(UC_X86_REG_CX, 0)
        elif ah == 0x4A:
            bx = r(UC_X86_REG_BX)
            es = r(UC_X86_REG_ES)
            if es + bx > MEMTOP:
                mu.reg_write(UC_X86_REG_BX, MEMTOP - es)
                mu.reg_write(UC_X86_REG_AX, 8)
                ok = False
            else:
                self.mcb_next = es + bx + 1
        elif ah == 0x48:
            bx = r(UC_X86_REG_BX)
            if not self.mcb_next:
                self.mcb_next = 0x9000
            if self.mcb_next + bx > MEMTOP:
                mu.reg_write(UC_X86_REG_BX, MEMTOP - self.mcb_next - 1)
                mu.reg_write(UC_X86_REG_AX, 8)
                ok = False
            else:
                mu.reg_write(UC_X86_REG_AX, self.mcb_next)
                self.log.append('%s alloc %04X paras -> %04X' % (self.where(), bx, self.mcb_next))
                self.mcb_next += bx + 1
        elif ah == 0x49:
            pass
        elif ah == 0x62 or ah == 0x51:
            mu.reg_write(UC_X86_REG_BX, PSP)
        elif ah == 0x33:
            mu.reg_write(UC_X86_REG_DX, 0)
        elif ah == 0x41:
            p = self.path(self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX)))
            self.log.append('%s delete %s' % (self.where(), p))
        elif ah == 0x09:
            s = self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX), ord('$'))
            self.log.append('print ' + repr(s))
        elif ah == 0x02:
            self.log.append('putc %r' % chr(r(UC_X86_REG_DX) & 0xFF))
        elif ah in (0x01, 0x07, 0x08):
            k = self.block_key()
            mu.reg_write(UC_X86_REG_AX, (ah << 8) | (k & 0xFF))
        elif ah == 0x0B:
            k = self.peek_key() is not None
            mu.reg_write(UC_X86_REG_AX, (ah << 8) | (0xFF if k else 0))
        elif ah == 0x19:
            mu.reg_write(UC_X86_REG_AX, r(UC_X86_REG_AX) & 0xFF00 | 2)
        elif ah == 0x0E:
            mu.reg_write(UC_X86_REG_AX, r(UC_X86_REG_AX) & 0xFF00 | 5)
        elif ah == 0x47:
            mu.mem_write(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_SI), b'\0')
        elif ah == 0x1A:
            self.dta = r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX)
        elif ah == 0x2F:
            mu.reg_write(UC_X86_REG_ES, self.dta >> 4)
            mu.reg_write(UC_X86_REG_BX, self.dta & 15)
        elif ah == 0x4E or ah == 0x4F:
            if ah == 0x4E:
                import fnmatch, glob
                pat = self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX)).split('\\')[-1].upper()
                self.find = sorted(f for f in os.listdir(self.files_dir) if fnmatch.fnmatch(f.upper(), pat) and len(f) <= 12)
                self.log.append('find %s -> %d' % (pat, len(self.find)))
            if not self.find:
                mu.reg_write(UC_X86_REG_AX, 18)
                ok = False
            else:
                f = self.find.pop(0)
                sz = os.path.getsize(os.path.join(self.files_dir, f))
                rec = bytes(21) + bytes([0x20]) + struct.pack('<HHI', 0, 0x1000, sz) + f.upper().encode()[:12] + b'\0'
                mu.mem_write(self.dta, rec)
        elif ah == 0x3D or ah == 0x3C or ah == 0x5B:
            name = self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX))
            path = self.path(name)
            if ah == 0x3D and not os.path.isfile(path) and name.upper() not in self.vfiles:
                mu.reg_write(UC_X86_REG_AX, 2)
                ok = False
                self.log.append('%s open fail %s' % (self.where(), name))
            else:
                if ah != 0x3D:
                    data = bytearray()
                    self.vfiles[name.upper()] = data
                elif name.upper() in self.vfiles:
                    data = bytearray(self.vfiles[name.upper()])
                else:
                    data = bytearray(open(path, 'rb').read())
                hnd = 5
                while hnd in self.handles:
                    hnd += 1
                self.handles[hnd] = [data, 0, name, ah != 0x3D, path]
                mu.reg_write(UC_X86_REG_AX, hnd)
                self.log.append('%s open %s mode %02X -> %d (%d bytes)' % (self.where(), name, al, hnd, len(data)))
        elif ah == 0x3F:
            hd = self.handles.get(r(UC_X86_REG_BX))
            n = r(UC_X86_REG_CX)
            if hd is None:
                if r(UC_X86_REG_BX) == 0:
                    mu.reg_write(UC_X86_REG_AX, 0)
                else:
                    mu.reg_write(UC_X86_REG_AX, 6)
                    ok = False
            else:
                d = bytes(hd[0][hd[1]:hd[1] + n])
                mu.mem_write(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX), d)
                hd[1] += len(d)
                mu.reg_write(UC_X86_REG_AX, len(d))
        elif ah == 0x40:
            bx = r(UC_X86_REG_BX)
            hd = self.handles.get(bx)
            n = r(UC_X86_REG_CX)
            d = self.rb(r(UC_X86_REG_DS) * 16 + r(UC_X86_REG_DX), n)
            if hd is not None:
                hd[0][hd[1]:hd[1] + n] = d
                hd[1] += n
                hd[3] = True
            else:
                self.log.append('write %d %r' % (bx, d[:200]))
            mu.reg_write(UC_X86_REG_AX, n)
        elif ah == 0x42:
            hd = self.handles[r(UC_X86_REG_BX)]
            pos = (r(UC_X86_REG_CX) << 16) | r(UC_X86_REG_DX)
            if pos & 0x80000000:
                pos -= 1 << 32
            hd[1] = pos if al == 0 else (hd[1] + pos if al == 1 else len(hd[0]) + pos)
            mu.reg_write(UC_X86_REG_AX, hd[1] & 0xFFFF)
            mu.reg_write(UC_X86_REG_DX, hd[1] >> 16)
        elif ah == 0x3E:
            self.handles.pop(r(UC_X86_REG_BX), None)
        elif ah == 0x44:
            bx = r(UC_X86_REG_BX)
            if al == 0:
                mu.reg_write(UC_X86_REG_DX, 0x80D3 if bx < 5 else 0x0002)
            elif al == 8:
                mu.reg_write(UC_X86_REG_AX, 1)
        elif ah == 0x43:
            p = self.path(self.cstr(r(UC_X86_REG_DS), r(UC_X86_REG_DX)))
            if os.path.exists(p):
                mu.reg_write(UC_X86_REG_CX, 0x20)
            else:
                mu.reg_write(UC_X86_REG_AX, 2)
                ok = False
        elif ah == 0x4C:
            raise Exit(al)
        elif ah == 0x35:
            v = struct.unpack('<HH', self.rb(al * 4, 4))
            mu.reg_write(UC_X86_REG_BX, v[0])
            mu.reg_write(UC_X86_REG_ES, v[1])
        elif ah == 0x25:
            mu.mem_write(al * 4, struct.pack('<HH', r(UC_X86_REG_DX), r(UC_X86_REG_DS)))
            self.log.append('%s setvect %02X -> %04X:%04X' % (self.where(), al, (r(UC_X86_REG_DS) - LOADSEG) & 0xFFFF, r(UC_X86_REG_DX)))
        elif ah == 0x2A:
            mu.reg_write(UC_X86_REG_CX, 1991)
            mu.reg_write(UC_X86_REG_DX, 0x0501)
        elif ah == 0x2C:
            t = self.ticks
            mu.reg_write(UC_X86_REG_CX, 0x0C00)
            mu.reg_write(UC_X86_REG_DX, 0)
        elif ah == 0x36:
            mu.reg_write(UC_X86_REG_AX, 4)
            mu.reg_write(UC_X86_REG_BX, 1000)
            mu.reg_write(UC_X86_REG_CX, 512)
            mu.reg_write(UC_X86_REG_DX, 2000)
        else:
            self.log.append('%s int21 ah=%02X al=%02X' % (self.where(), ah, al))
        self.setcf(not ok)

    def int33(self, ax):
        mu = self.mu
        if ax == 0:
            mu.reg_write(UC_X86_REG_AX, 0xFFFF)
            mu.reg_write(UC_X86_REG_BX, 2)
        elif ax == 3:
            mu.reg_write(UC_X86_REG_BX, self.mbtn)
        elif ax == 0x0B:
            mu.reg_write(UC_X86_REG_CX, self.mdx & 0xFFFF)
            mu.reg_write(UC_X86_REG_DX, 0)
            self.mdx = 0

    def on_in(self, mu, port, size, ud):
        if port == 0x201:
            return self.joy_in()
        if port == 0x61:
            return self.port61
        if port == 0x3DA:
            self.ticks3da = getattr(self, 'ticks3da', 0) + 1
            return 0x09 if self.ticks3da & 1 else 0
        if port == 0x60:
            return self.port60
        return 0xFF

    def on_out(self, mu, port, size, value, ud):
        if port == 0x61:
            self.port61 = value & 0xFF
        elif port == 0x42:
            self.pit2 = ((self.pit2 >> 8) | ((value & 0xFF) << 8)) & 0xFFFF
        elif port == 0x201:
            self.joy_fire()
        elif port == 0x3D9:
            self.port3d9 = value & 0xFF

    def run(self, maxinsn=0):
        mu = self.mu
        try:
            while True:
                cs = mu.reg_read(UC_X86_REG_CS)
                ip = mu.reg_read(UC_X86_REG_IP)
                mu.emu_start(cs * 16 + ip, 0x200000, count=maxinsn)
                if self.pending and not self.stop_now:
                    n = self.pending.pop(0)
                    if self.hooked(n):
                        self.vector(n)
                    continue
                if self.stop_now:
                    return 'stopped'
                return 'count'
        except Exit as e:
            return 'exit %s' % (e.args[0],)

    def stop(self):
        self.stop_now = True
        self.mu.emu_stop()

    def text_screen(self):
        v = self.rb(0xB8000, 4000)
        return '\n'.join(bytes(v[r * 160 + 2 * c] for c in range(80)).decode('cp437').rstrip() for r in range(25))

    def screen_png(self, fn):
        from PIL import Image
        vram = self.rb(0xB8000, 0x8000)
        im = Image.new('RGB', (320, 200))
        px = im.load()
        pal = cga_palette(self.port3d9)
        for y in range(200):
            base = (y & 1) * 0x2000 + (y >> 1) * 80
            for x in range(320):
                b = vram[base + (x >> 2)]
                px[x, y] = pal[(b >> (6 - 2 * (x & 3))) & 3]
        im.resize((640, 400), Image.NEAREST).save(fn)


CGA16 = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170), (170, 85, 0),
         (170, 170, 170), (85, 85, 85), (85, 85, 255), (85, 255, 85), (85, 255, 255), (255, 85, 85),
         (255, 85, 255), (255, 255, 85), (255, 255, 255)]


def cga_palette(v):
    # 3D9: bits 0..3 background color, 4 bright, 5 palette (0 green/red/brown, 1 cyan/magenta/white)
    hi = 8 if v & 0x10 else 0
    if v & 0x20:
        fg = [3 + hi, 5 + hi, 7 + hi]
    else:
        fg = [2 + hi, 4 + hi, 6 + hi]
    return [CGA16[v & 15]] + [CGA16[c] for c in fg]


if __name__ == '__main__':
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 5000000
    m = Machine(keys=[])
    print(m.run(n), m.where(), 'mode', m.vmode)
    print('\n'.join(m.log[-40:]))
    print(m.text_screen())
