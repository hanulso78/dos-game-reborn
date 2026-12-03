# 원본 AV.EXE 를 에뮬레이터로 돌려 틀마다 상태를 뜬다 (대조 시험의 기준)
#   python tools/arun.py 키파일 결과.bin [틀수] [--png 틀번호,...]
# 키파일 줄 ('#' 뒤는 주석):
#   <틀> ch <16진>     BIOS 자판 버퍼에 (스캔<<8 | 아스키) 가 들어온다 (kbhit/getch/bioskey)
#   <틀> sc <16진>     인터럽트 9 로 스캔코드 (게임이 9 번을 걸었을 때만, 뗀 것은 +80)
#   <틀> joy <16진> <n> 포트 201h 값 (비트 4 = 단추1) 과 X 축 길이 (201h 에 쓴 뒤 n 번 읽는 동안 비트 0 = 1)
#   <틀> mouse <단추> <dx>
#   mouse on           쥐 있음 (int 33h)
# 틀 = 게임이 수직 귀선 기다림(22BF)에 닿은 횟수.  닿는 순간 상태를 뜨고 그 틀의 키를 넣는다.
# 막는 읽기(getch/bioskey 에 버퍼가 빔)는 다음 키를 틀과 상관없이 당겨 온다.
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
        for f, v, n in self.joys:           # 틀 0 = 처음부터 (시작할 때 재는 값)
            if f == 0:
                self.joyv, self.joylen = v, n
        mu = m.mu
        mu.hook_add(UC_HOOK_CODE, self.on_vsync, None, LOADSEG * 16 + VSYNC, LOADSEG * 16 + VSYNC)
        mu.hook_add(UC_HOOK_CODE, self.on_delay, None, LOADSEG * 16 + DELAY, LOADSEG * 16 + DELAY)

    # ---- 자판: 틀 번호가 된 키만 kbhit 에 보인다 ----
    def peek_key(self):
        if self.kq and self.kq[0][0] <= self.nframe:
            return self.kq[0][1]
        return None

    def pop_key(self):
        if not self.kq:
            raise Exit('keys exhausted')
        return self.kq.pop(0)[1]

    # ---- 조이스틱: 201h 에 쓰면 X 축 단안정이 joylen 번 읽는 동안 1 ----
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
        # delay(): 시간만 보내는 빈 고리 - 건너뛴다 (near ret)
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
