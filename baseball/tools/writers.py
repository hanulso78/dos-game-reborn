# Collect instructions that write the CGA screen (B800): which code draws what on screen
#   BBGAME=ball python tools/writers.py script ticks
import sys, os
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image, emu
from unicorn import UC_HOOK_MEM_WRITE
from unicorn.x86_const import *

script, nt = sys.argv[1], int(sys.argv[2])
m = emu.Machine(keys=emu.parse_keys(script))
C = Counter()
L = image.LOADSEG * 16


def hw(mu, access, addr, size, value, ud):
    cs = mu.reg_read(UC_X86_REG_CS)
    ip = mu.reg_read(UC_X86_REG_IP)
    C[(cs - image.LOADSEG, ip)] += size


lo, hi = [int(x, 16) for x in os.environ.get("WR", "B8000-BBFFF").split("-")]
m.mu.hook_add(UC_HOOK_MEM_WRITE, hw, None, lo, hi)
print(m.run(nt))
for (s, o), n in sorted(C.items()):
    print('%04x:%04x %8d' % (s & 0xFFFF, o, n))
