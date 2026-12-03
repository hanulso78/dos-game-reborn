# Per-instruction trace comparison from poll number FROM on: emulator vs hosttrc.exe (-DBBTRACE, TRACEFROM=FROM, TRACEN=N)
#   python tools/itrace2.py FROM N script maxticks   -> first differing instruction
import sys, os, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu
from unicorn import *
from unicorn.x86_const import *
FROM, N = int(sys.argv[1]), int(sys.argv[2])
script, maxt = sys.argv[3], sys.argv[4]
R = emu.ROOT
p = subprocess.run([os.path.join(R, 'hosttrc.exe'), script, maxt, '-'],
                   env=dict(os.environ, TRACEN=str(N), TRACEFROM=str(FROM)), cwd=R, capture_output=True, text=True)
print('host:', p.stdout.strip()[-200:])
m = emu.Machine(keys=emu.parse_keys(script))
out = open(os.path.join(R, '_trace_emu.txt'), 'w')
cnt = [0]
last = [None]
import scan
L = emu.LOADSEG * 16
CODE = set(a + L for a in scan.code)


def hk(mu, addr, size, ud):
    if addr not in CODE:
        return
    if addr == last[0] and scan.code[addr - L].mnemonic.startswith('rep'):
        return
    last[0] = addr
    if cnt[0] >= N:
        mu.emu_stop()
        m.stopped = True
        return
    cnt[0] += 1
    r = mu.reg_read
    out.write('%05X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X\n' % (
        addr - L, r(UC_X86_REG_AX), r(UC_X86_REG_BX), r(UC_X86_REG_CX), r(UC_X86_REG_DX),
        r(UC_X86_REG_SI), r(UC_X86_REG_DI), r(UC_X86_REG_BP), r(UC_X86_REG_SP), r(UC_X86_REG_DS),
        r(UC_X86_REG_ES), r(UC_X86_REG_SS)))


added = [False]


def at_poll(mm):
    # install the instruction hook at poll FROM (run fast before that).  hosttrc also logs from the end of bb_poll at poll FROM.
    if not added[0] and mm.npoll >= FROM:
        added[0] = True
        mm.mu.hook_add(UC_HOOK_CODE, hk)
        mm.mu.ctl_flush_tb()


m.cheat = at_poll
print(m.run(int(maxt)))
out.close()
a = open(os.path.join(R, '_trace_emu.txt')).read().split('\n')
b = open(os.path.join(R, '_trace_host.txt')).read().split('\n')
print('emu %d lines, host %d lines' % (len(a), len(b)))
if a and b and a[0][:5] != b[0][:5] and len(a) > 1 and a[1][:5] == b[0][:5]:
    a = a[1:]
for k, (x, y) in enumerate(zip(a, b)):
    if x != y:
        print('first diff at insn %d' % k)
        for j in range(max(0, k - 8), k):
            print('   ', a[j])
        print(' emu ', x)
        print(' host', y)
        break
else:
    print('same for %d insns' % min(len(a), len(b)))
