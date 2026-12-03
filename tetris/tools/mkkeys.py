# Build random key scenarios (for regression tests)
#   python tools/mkkeys.py seed count > test/k_rndseed.txt
import random, sys

seed = int(sys.argv[1])
n = int(sys.argv[2]) if len(sys.argv) > 2 else 120
r = random.Random(seed)
# keys used during play (names from tools/keys.py)
PLAY = ['left', 'right', 'enter', 'space', 'down', 'up', 'j', 'l', 'k', 'm', 'i', 's', 'p',
        'f1', 'f2', 'f3', 'f4', 'esc', '1', '2']
out = ['50:enter', '300:enter', '300:enter']          # title -> credits -> level select
for _ in range(n):
    out.append('%d:%s' % (r.choice([8, 12, 20, 30, 45, 70]), r.choice(PLAY)))
print(' '.join(out))
