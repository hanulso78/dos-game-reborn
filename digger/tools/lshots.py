# 로더 화면 모으기: 키를 읽을 때마다 (먹기 전에) 화면을 찍는다
#   python tools/lshots.py 접두 polls:키16진 ...     -> tools/ls_<접두>_<n>.png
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
