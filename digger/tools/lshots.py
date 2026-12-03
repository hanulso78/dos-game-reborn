# Collect loader screens: capture the screen every time a key is read (before it is consumed)
#   python tools/lshots.py prefix polls:key-hex ...     -> tools/ls_<prefix>_<n>.png
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from emu import *

pre = sys.argv[1]
keys = [(int(k.split(':')[0]), int(k.split(':')[1], 16)) for k in sys.argv[2:]]


class M(Machine):
    n = 0

    def pop_key(self):
        self.screen_png(os.path.join(ROOT, 'tools', 'ls_%s_%d.png' % (pre, M.n)))
        M.n += 1
        return Machine.pop_key(self)


m = M(keys=keys)
try:
    print(m.run(3000000000), m.where(), 'mode', m.vmode)
except Exception as e:
    print('exit', e)
m.screen_png(os.path.join(ROOT, 'tools', 'ls_%s_end.png' % pre))
print(M.n, 'shots')
