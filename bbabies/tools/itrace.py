# Per-instruction trace comparison: the emulator's first N instructions vs hosttrc.exe (-DBBTRACE, TRACEN=N) -> first differing line
#   python tools/itrace.py N [script] [maxticks]
import sys, os, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu
from unicorn import *
from unicorn.x86_const import *
N = int(sys.argv[1])
script = sys.argv[2] if len(sys.argv) > 2 else None
maxt = sys.argv[3] if len(sys.argv) > 3 else '400'
R = emu.ROOT
subprocess.run([os.path.join(R, 'hosttrc.exe'), script or os.path.join(R, 'test', 'empty.txt'), maxt, '-'],
               env=dict(os.environ, TRACEN=str(N)), cwd=R, capture_output=True)
m = emu.Machine(keys=emu.parse_keys(script) if script else [])
out = open(os.path.join(R, '_trace_emu.txt'), 'w')
cnt = [0]
last = [None]
import scan
CODE = set(a + emu.LOADSEG * 16 for a in scan.code)
def hk(mu, addr, size, ud):
    if addr not in CODE:
        return
    if addr == last[0] and scan.code[addr - emu.LOADSEG * 16].mnemonic.startswith('rep'):
        return
    last[0] = addr
    if cnt[0] >= N:
        mu.emu_stop()
        m.stopped = True
        return
    cnt[0] += 1
    r = mu.reg_read
    out.write('%05X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X\n' % (
        addr - emu.LOADSEG * 16, r(UC_X86_REG_AX), r(UC_X86_REG_BX), r(UC_X86_REG_CX), r(UC_X86_REG_DX),
        r(UC_X86_REG_SI), r(UC_X86_REG_DI), r(UC_X86_REG_BP), r(UC_X86_REG_SP), r(UC_X86_REG_DS),
        r(UC_X86_REG_ES), r(UC_X86_REG_SS)))
print(m.run(int(maxt), code_hook=hk))
out.close()
a = open(os.path.join(R, '_trace_emu.txt')).read().split('\n')
b = open(os.path.join(R, '_trace_host.txt')).read().split('\n')
for k, (x, y) in enumerate(zip(a, b)):
    if x != y:
        print('first diff at insn %d' % k)
        for j in range(max(0, k - 6), k):
            print('   ', a[j])
        print(' emu ', x)
        print(' host', y)
        break
else:
    print('same for %d insns' % min(len(a), len(b)))
