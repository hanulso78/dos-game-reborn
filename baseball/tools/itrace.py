# Per-instruction trace comparison: makes the emulator-side log (_trace_emu.txt) and compares it with hosttest -DBBTRACE's _trace_host.txt
#   BBGAME=ball python tools/itrace.py script ticks [instructions]
import sys, os, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image, emu
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *

script, nt = sys.argv[1], int(sys.argv[2])
N = int(sys.argv[3]) if len(sys.argv) > 3 else 2000000
R = image.ROOT
env = dict(os.environ, TRACEN=str(N))
r = subprocess.run([os.path.join(R, 'hosttrc.exe'), image.GAME, script, str(nt), '-'], cwd=R, capture_output=True, text=True, env=env)
print('host:', r.stdout.strip()[-300:])
m = emu.Machine(keys=emu.parse_keys(script))
out = open(os.path.join(R, '_trace_emu.txt'), 'w')
cnt = [0]
last = [-1]
L = image.LOADSEG * 16
RR = [UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DX, UC_X86_REG_SI, UC_X86_REG_DI, UC_X86_REG_BP,
      UC_X86_REG_SP, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS]


def hk(mu, addr, size, ud):
    if cnt[0] >= N or addr == last[0]:
        return
    vals = [mu.reg_read(x) for x in RR]
    if last[0] >= 0 and addr == last[0] + 1 and image.IMG[last[0] - L] == 0x9F:
        vals[0] = (vals[0] & 0xC1FF) | 0x0200          # lahf mask (emu.py's hook runs after this)
    last[0] = addr
    cnt[0] += 1
    out.write('%05X %s\n' % (addr - L, ' '.join('%04X' % v for v in vals)))


import scan
m.mu.hook_add(UC_HOOK_CODE, hk, None, L, L + image.CEND)
print('emu:', m.run(nt))
out.close()
A = open(os.path.join(R, '_trace_emu.txt')).read().splitlines()
B = open(os.path.join(R, '_trace_host.txt')).read().splitlines()
for k, (x, y) in enumerate(zip(A, B)):
    if x != y:
        print('FIRST DIFF at insn %d' % (k + 1))
        for j in range(max(0, k - 6), min(k + 3, len(A), len(B))):
            print(' emu ', A[j])
            print(' host', B[j])
        sys.exit(1)
print('same for %d insns' % min(len(A), len(B)))
