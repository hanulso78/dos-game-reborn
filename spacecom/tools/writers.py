# Collect addresses of instructions that write to the CGA screen (B800) (emu) -> screen
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu, image, scan
from unicorn import UC_HOOK_MEM_WRITE
from unicorn.x86_const import *

L = image.LOADSEG * 16
cnt = collections.Counter()
for fn in sys.argv[1:]:
    m = emu.Machine(keys=emu.parse_keys(fn))
    def h(mu, access, addr, size, value, ud):
        cs, ip = mu.reg_read(UC_X86_REG_CS), mu.reg_read(UC_X86_REG_IP)
        cnt[(cs - image.LOADSEG, ip)] += 1
    m.mu.hook_add(UC_HOOK_MEM_WRITE, h, None, 0xB8000, 0xBBFFF)
    print(fn, m.run(int(os.environ.get('N', '60000'))))
for (s, o), n in sorted(cnt.items()):
    i = scan.code.get(s * 16 + o)
    print('%04x:%04x %8d  %s' % (s, o, n, ('%s %s' % (i.mnemonic, i.op_str)) if i else '?'))
