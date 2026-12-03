# Random key script: start with space at the title, then left/right/1/2/3 at random
#   python tools/monkey.py seed ticks > script.txt
import sys, random
seed, n = int(sys.argv[1]), int(sys.argv[2])
r = random.Random(seed)
print('# monkey seed %d' % seed)
print('%d +space' % r.randint(60, 120))
t = 140
while t < n:
    t += r.choice([1, 2, 3, 5, 8, 13, 20])
    k = r.choice(['left', 'right', 'left', 'right', '1', '2', '3', 'space'])
    print('%d +%s %d' % (t, k, r.choice([1, 2, 3, 6])))
