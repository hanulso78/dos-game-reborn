# Tool to print registers/memory at a specific address in the game
#   python tools/probe.py 0452 [count] [extra keys json]
import sys, os, json
sys.path.insert(0, os.path.dirname(__file__))
from emu import *
GCS = 0x67A1
addrs = [int(a, 16) for a in sys.argv[1].split(',')]
cnt = int(sys.argv[2]) if len(sys.argv) > 2 else 3
ks = json.loads(sys.argv[3]) if len(sys.argv) > 3 else []
m = Machine(keys=[(3000, 0x1C0D), (3000, 0x1C0D), (3000, 0x1C0D)] + [tuple(k) for k in ks])
hits = {}
def code(mu, addr, size, ud):
    off = addr - GCS * 16
    r = mu.reg_read
    regs = ' '.join('%s=%04X' % (n, r(getattr(unicorn.x86_const, 'UC_X86_REG_' + n))) for n in 'AX BX CX DX SI DI BP SP DS ES SS'.split())
    print('%04X: %s' % (off, regs))
    hits[off] = hits.get(off, 0) + 1
    if sum(hits.values()) >= cnt * len(addrs):
        m.stop()
import unicorn
for a in addrs:
    m.mu.hook_add(UC_HOOK_CODE, code, None, GCS * 16 + a, GCS * 16 + a)
print(m.run(400000000))
