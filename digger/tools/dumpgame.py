# Dump memory at the moment the loader unpacks and runs the game (original Digger COM), saved as GAME.BIN / GAMEPSP.BIN
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from emu import *
import json
ks = json.loads(sys.argv[1]) if len(sys.argv) > 1 else [[3000, 0x1C0D], [3000, 0x1C0D], [3000, 0x1C0D]]
out = sys.argv[2] if len(sys.argv) > 2 else 'GAME.BIN'
m = Machine(keys=[tuple(k) for k in ks])
st = {}
def code(mu, addr, size, ud):
    cs = mu.reg_read(UC_X86_REG_CS)
    if cs == 0x67A1 and 'hit' not in st:
        st['hit'] = (cs, mu.reg_read(UC_X86_REG_IP))
        st['regs'] = {n: mu.reg_read(getattr(unicorn.x86_const, 'UC_X86_REG_' + n)) for n in 'AX BX CX DX SI DI BP SP DS ES SS'.split()}
        st['mem'] = m.rb(0, 0xA0000)
        m.stop()
import unicorn
m.mu.hook_add(UC_HOOK_CODE, code, None, 0x67A10, 0x67A10 + 0x10000)
print(m.run(300000000))
print(st['hit'], {k: '%04X' % v for k, v in st['regs'].items()})
mem = st['mem']
open(os.path.join(ROOT, out), 'wb').write(mem[0x67A10:0x67A10 + 0xE200])
print([l for l in m.log if 'open' in l])
