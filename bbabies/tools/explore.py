# Exploration: runs the original roughly (int 1Ch every CHUNK instructions, keys by chunk number) and collects block starts, indirect targets and return points
#   python tools/explore.py chunks [key script: "chunk key" lines]  -> tools/_cover.txt, tools/_dyn.txt
import sys, os, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu
from unicorn import *
from unicorn.x86_const import *
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
md = Cs(CS_ARCH_X86, CS_MODE_16)
m = emu.Machine()
mu = m.mu
L = emu.LOADSEG * 16
N = int(sys.argv[1])
keys = []
if len(sys.argv) > 2:
    for ln in open(sys.argv[2]):
        p = ln.split('#')[0].split()
        if len(p) >= 2:
            keys.append((int(p[0]), p[1]))
blocks = set()
edges = collections.defaultdict(set)     # indirect flow site -> targets
prev = [None]
IND = {}
def hb(mu, addr, size, ud):
    cs = mu.reg_read(UC_X86_REG_CS)
    a = (cs - emu.LOADSEG, addr - cs * 16)
    blocks.add(a)
    p = prev[0]
    if p is not None and p in IND:
        edges[p].add(a)
    # the last instruction of this block
    prev[0] = None
    if L <= addr < L + 0x6000:
        code = bytes(mu.mem_read(addr, size))
        last = None
        for i in md.disasm(code, addr - L):
            last = i
        if last is not None:
            mn = last.mnemonic
            if mn in ('ret', 'retf', 'iret') or (mn in ('jmp', 'call', 'lcall', 'ljmp') and last.op_str.find('ptr') >= 0) \
                    or (mn in ('jmp', 'call') and last.op_str in ('ax', 'bx', 'cx', 'dx', 'si', 'di', 'bp')):
                IND[last.address] = mn + ' ' + last.op_str
                prev[0] = last.address
mu.hook_add(UC_HOOK_BLOCK, hb)
KN = emu.KEYNAMES
for step in range(N):
    for k, n in keys:
        if k == step:
            if n == 'shot':
                m.screen('_x%d.png' % step)
                continue
            sc = KN[n]
            m.bios_key(sc)
            m.bios_key(sc | 0x80)
    cs = mu.reg_read(UC_X86_REG_CS); ip = mu.reg_read(UC_X86_REG_IP)
    try:
        mu.emu_start(cs * 16 + ip, 0xFFFFF, 0, 20000)
    except emu.Exit as e:
        print('exit', e, 'at step', step); break
    except UcError as e:
        print('err', e, '%04X:%04X' % (cs, ip)); break
    prev[0] = None
    m.do_irq(8)
m.screen('_xend.png')
H = os.path.dirname(os.path.abspath(__file__))
open(os.path.join(H, '_cover.txt'), 'w').write('\n'.join('%04x:%04x' % b for b in sorted(blocks) if b[0] < 0x5fa or b[0] == 0x826) + '\n')
with open(os.path.join(H, '_dyn.txt'), 'w') as f:
    for p in sorted(edges):
        f.write('%05x %s -> %s\n' % (p, IND[p], ' '.join('%04x:%04x' % t for t in sorted(edges[p]))))
print(len(blocks), 'blocks', len(edges), 'indirect sites')
print('\n'.join(m.log[-20:]))
