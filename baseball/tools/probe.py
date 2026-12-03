# Print registers at code locations: BBGAME=ball python tools/probe.py script ticks SSSS:OOOO[,..] [max]
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image, emu
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
script, nt = sys.argv[1], int(sys.argv[2])
pts = [tuple(int(x, 16) for x in p.split(':')) for p in sys.argv[3].split(',')]
mx = int(sys.argv[4]) if len(sys.argv) > 4 else 20
m = emu.Machine(keys=emu.parse_keys(script))
cnt = {}
RR = [('ax', UC_X86_REG_AX), ('bx', UC_X86_REG_BX), ('cx', UC_X86_REG_CX), ('dx', UC_X86_REG_DX), ('si', UC_X86_REG_SI),
      ('di', UC_X86_REG_DI), ('bp', UC_X86_REG_BP), ('sp', UC_X86_REG_SP), ('ds', UC_X86_REG_DS), ('es', UC_X86_REG_ES)]


def hk(mu, addr, size, ud):
    cnt[ud] = cnt.get(ud, 0) + 1
    if cnt[ud] > mx:
        return
    print('%04x:%04x t%d %s' % (ud[0], ud[1], m.ticks, ' '.join('%s=%04x' % (n, mu.reg_read(r)) for n, r in RR)))


for s, o in pts:
    a = (image.LOADSEG + s) * 16 + o
    m.mu.hook_add(UC_HOOK_CODE, hk, (s, o), a, a)
print(m.run(nt))
print(cnt)
