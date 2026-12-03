# Reference emulator running the original Space Commanders (Data Products 1983, IBM CGA) in unicorn real mode
#   - CGA screen is the B800 flat memory as is (modes 4/5, 320x200 4 colors)
#   - Clock (same rules as scrt.c of the translated C, deterministic):
#       interrupts are injected only at poll spots (wait loops from tools/polls.py, int 16h spots).
#       At each poll: the game's int 9 (port 60h) if there is a key, otherwise one tick + the game's int 8 (910Hz).
#       When a game handler chains to the BIOS (F000:0020 / F000:0024), int 8 does nothing, int 9 goes to the BIOS keyboard buffer.
import struct, sys, os
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import image
from image import LOADSEG, PSP, ROOT

BIOSSEG = 0xF000
MEMTOP = 0x9FFF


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
        mu.mem_write(0xF000, b'PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0\x01\0C:\\SPACECOM.EXE\0')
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
        mu.mem_write(0xFFA6E, open(os.path.join(ROOT, 'ROMFONT.BIN'), 'rb').read())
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
        self.ticks = 0
        self.log = []
        self.vmode = 3
        self.port60 = 0
        self.port61 = 0
        self.n3da = 0
        self.spk = []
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
        self.bioskeys = []
        self.polled16 = 0
        self.kctrl = self.kshift = self.kalt = 0

    # ---- Ports ----
    def on_out(self, mu, port, size, value, ud):
        if port in (0x61, 0x42, 0x43):
            if port == 0x61:
                self.port61 = value & 0xFF
            self.spk.append((self.ticks, port, value & 0xFF))
        elif port == 0x3D9:
            self.cga_color = value & 0xFF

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

    def hooked(self, n):
        return self.ivt(n)[1] != BIOSSEG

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
        if len(self.bioskeys) < 15:
            self.bioskeys.append((k << 8) | a)

    # ---- Clock / polls (same rules as sc_poll in scrt.c) ----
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
                mu.mem_write(0x450, struct.pack('<H', r(UC_X86_REG_DX)))
            elif ah == 0x03:
                w(UC_X86_REG_DX, struct.unpack('<H', mu.mem_read(0x450, 2))[0])
                w(UC_X86_REG_CX, 0x0607)
            elif ah in (0x09, 0x0A, 0x0E):
                self.gchar(al, r(UC_X86_REG_BX) & 0xFF, 1 if ah == 0x0E else r(UC_X86_REG_CX), ah == 0x0E)
            else:
                self.log.append('int10 ah=%02X al=%02X' % (ah, al))
        elif n == 0x11:
            w(UC_X86_REG_AX, 0x0021)
        elif n == 0x16:
            if ah in (0, 0x10):
                if not self.bioskeys:
                    raise Exit('int16/0 without key')
                w(UC_X86_REG_AX, self.bioskeys.pop(0))
            elif ah in (1, 0x11):
                if self.bioskeys:
                    w(UC_X86_REG_AX, self.bioskeys[0])
                    self.setzf(False)
                else:
                    self.setzf(True)
            elif ah == 2:
                w(UC_X86_REG_AX, (ax & 0xFF00) | (4 if self.kctrl else 0) | (8 if self.kalt else 0) | (2 if self.kshift else 0))
        elif n == 0x09:
            self.bios_key(self.port60)
        elif n == 0x08:
            pass
        elif n == 0x19:
            raise Exit('int 19h')
        elif n == 0x21:
            if ah == 0x4C:
                raise Exit(al)
            self.log.append('int21 ah=%02X' % ah)
        elif n == 0x20:
            raise Exit(0)
        else:
            self.log.append('int %02X ax=%04X at %04X:%04X' % (n, ax, r(UC_X86_REG_CS), r(UC_X86_REG_IP)))

    def gchar(self, ch, attr, count, tty):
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

    # ---- Running ----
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
            mu.hook_add(UC_HOOK_CODE, self.on_poll, (cond, head), L + a, L + a)
        for a in polls.INT16:
            mu.hook_add(UC_HOOK_CODE, self.on_int16, a, L + a, L + a)
        for a, i in scan.code.items():
            if i.mnemonic == 'pushf':
                mu.hook_add(UC_HOOK_CODE, self.on_after_pushf, None, L + a + 1, L + a + 1)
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
            idle = idle + 1 if self.npoll == n0 else 0
            if idle >= 10:
                cs = mu.reg_read(UC_X86_REG_CS)
                ip = mu.reg_read(UC_X86_REG_IP)
                res = 'HANG (no poll in 50M insns) at %04X:%04X' % (cs - LOADSEG, ip)
                break
        if self.trace:
            self.trace.close()
        return res + ' ticks %d polls %d irqs %d' % (self.ticks, self.npoll, self.nirq)

    def on_after_pushf(self, mu, addr, size, ud):
        a = mu.reg_read(UC_X86_REG_SS) * 16 + mu.reg_read(UC_X86_REG_SP)
        v = struct.unpack('<H', mu.mem_read(a, 2))[0]
        mu.mem_write(a, struct.pack('<H', (v & 0x0EC1) | 0x0002))

    def on_int16(self, mu, addr, size, head):
        ah = mu.reg_read(UC_X86_REG_AX) >> 8
        if ah in (0, 0x10):
            if self.bioskeys:
                return
        elif ah in (1, 0x11):
            if self.bioskeys or self.polled16:
                self.polled16 = 0
                return
            self.polled16 = 1
        else:
            return
        self.do_poll(head)

    def on_poll(self, mu, addr, size, ud):
        cond, head = ud
        fl = mu.reg_read(UC_X86_REG_EFLAGS)
        if not cond(fl):
            return
        self.do_poll(head)

    def do_poll(self, head):
        mu = self.mu
        fl = mu.reg_read(UC_X86_REG_EFLAGS)
        if not fl & 0x200:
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
            self.port60 = k
            if self.hooked(9):
                n = 9
            else:
                self.bios_key(k)
        elif self.tpend:
            self.tpend = 0
            if self.hooked(8):
                n = 8
        if not n:
            return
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
    """Script (same form as hosttest.c): 'tick scan-hex' or 'tick +key [hold ticks]' (release after the press), '#' comments"""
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
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 3000
    every = int(sys.argv[2]) if len(sys.argv) > 2 else 1000
    keys = parse_keys(sys.argv[3]) if len(sys.argv) > 3 else []
    m = Machine(keys=keys)
    shots = {t: os.path.join(ROOT, '_e_%05d.png' % t) for t in range(every, n + 1, every)}
    print(m.run(n, shots=shots))
    print('\n'.join(m.log[:100]))
