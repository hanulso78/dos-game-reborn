# For exploration: runs the original roughly in unicorn to look at interrupt use, vector setup and the screen (int 8 every N instructions)
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu
from unicorn import *
from unicorn.x86_const import *
m = emu.Machine()
mu = m.mu
L = emu.LOADSEG*16
seen = {}
def hint(mu, n, ud):
    ax = mu.reg_read(UC_X86_REG_AX); cs = mu.reg_read(UC_X86_REG_CS); ip = mu.reg_read(UC_X86_REG_IP)
    k = (n, ax >> 8)
    if k not in seen:
        seen[k] = '%04X:%04X ax=%04X' % (cs - emu.LOADSEG, ip, ax)
        print('int %02X ah=%02X at %s' % (n, ax >> 8, seen[k]))
mu.hook_add(UC_HOOK_INTR, hint)
for step in range(int(sys.argv[1])):
    cs = mu.reg_read(UC_X86_REG_CS); ip = mu.reg_read(UC_X86_REG_IP)
    try:
        mu.emu_start(cs*16+ip, 0xFFFFF, 0, 20000)
    except emu.Exit as e:
        print('exit', e); break
    except UcError as e:
        print('err', e, '%04X:%04X' % (cs, ip)); break
    m.ticks += 1
    if step % 50 == 0:
        m.do_irq(8)
    if step in (200, 400, 800, 1600):
        m.screen('_p%d.png' % step)
print('\n'.join(m.log[:60]))
for n in (8, 9, 0x1c, 0x23, 0x24, 0x0):
    print('vec %02X' % n, '%04X:%04X' % m.ivt(n)[::-1])
