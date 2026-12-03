# Build a random key script: python tools/monkey.py seed ticks [mono] > script.txt
#   color monitor question (y/n) -> menu (1-5/enter) -> game (directions/fire, occasional pause/quiet/ctrl-c)
import random, sys

seed, n = int(sys.argv[1]), int(sys.argv[2])
mono = len(sys.argv) > 3
R = random.Random(seed)
out = ['500 +%s 5' % ('n' if mono else 'y'), '1500 +enter 5', '2500 +%s 5' % R.choice(['enter', '1', '2', '3', '4', '5'])]
t = 3500
while t < n:
    r = R.random()
    if r < 0.30:
        out.append('%d +space %d' % (t, R.randint(3, 40)))
    elif r < 0.85:
        out.append('%d +%s %d' % (t, R.choice(['left', 'right', 'up', 'down']), R.randint(20, 700)))
    elif r < 0.90:
        out.append('%d +enter 5' % t)
    elif r < 0.93:
        out.append('%d +%s 5' % (t, R.choice('12345')))
    elif r < 0.95:
        out.append('%d +scroll 5' % t)
        t += R.randint(100, 2000)
        out.append('%d +scroll 5' % t)
    elif r < 0.97:
        out.append('%d +q 5' % t)
    elif r < 0.9705:
        out.append('%d +ctrl 30' % t)
        out.append('%d +c 5' % (t + 10))
    else:
        for c in R.sample('abcdefghijklmnopqrstuvwxyz', 3):
            t += R.randint(30, 200)
            out.append('%d +%s 5' % (t, c))
        out.append('%d +enter 5' % (t + 100))
    t += R.randint(20, 400)
print('\n'.join(out))
