# Random key script: python tools/monkey.py seed ticks > script.txt
#   randomly presses and releases both players' controls (W A D X + left Shift / arrows + right Shift)
import random, sys
seed, n = int(sys.argv[1]), int(sys.argv[2])
R = random.Random(seed)
P1 = ['w', 'a', 'd', 'x', 'lshift', 'lshift', 'lshift']
P2 = ['up', 'left', 'right', 'down', 'rshift', 'rshift', 'rshift']
t = 10
print('# monkey seed %d' % seed)
while t < n:
    keys = P1 if R.random() < 0.5 else P2
    k = R.choice(keys)
    hold = R.choice([1, 2, 3, 5, 8, 15, 30])
    print('%d +%s %d' % (t, k, hold))
    t += R.choice([2, 4, 7, 10, 20])
