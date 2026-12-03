# Sprite log: collects SI and the caller on entry to 11AC (sprite header read) -> tools/_sprites.txt
#   python tools/sprites.py script... (each script run to the end with emu)
import sys, os, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu, image
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *

L = image.LOADSEG * 16
seen = collections.Counter()
for fn in sys.argv[1:]:
    m = emu.Machine(keys=emu.parse_keys(fn))
    def h(mu, addr, size, ud):
        si = mu.reg_read(UC_X86_REG_SI)
        ss, sp = mu.reg_read(UC_X86_REG_SS), mu.reg_read(UC_X86_REG_SP)
        ret = struct.unpack('<H', mu.mem_read(ss * 16 + sp, 2))[0]
        seen[(si, ret)] += 1
    m.mu.hook_add(UC_HOOK_CODE, h, None, L + 0x11AC, L + 0x11AC)
    print(fn, m.run(int(os.environ.get('N', '120000'))))
D = image.DSEG * 16
with open(os.path.join(image.HERE, '_sprites.txt'), 'w') as f:
    for (si, ret), n in sorted(seen.items()):
        a = D + si
        nxt, hh, ww = struct.unpack('<HBB', bytes(image.IMG[a:a + 4]))
        f.write('%04x h=%d w=%d next=%04x from %04x x%d\n' % (si, hh, ww, nxt, ret, n))
print(len(seen))
