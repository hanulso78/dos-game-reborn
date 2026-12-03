import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from emu import *
n = int(sys.argv[1]) if len(sys.argv) > 1 else 5000000
keys = [(int(k.split(':')[0]), int(k.split(':')[1], 16)) for k in sys.argv[2:]]
m = Machine(keys=keys)
print(m.run(n), m.where(), 'mode', m.vmode)
seen = set()
for l in m.log:
    if 'setvect 1B' in l: continue
    print(l)
m.screen_png(os.path.join(ROOT, 'tools', 'shot.png'))
