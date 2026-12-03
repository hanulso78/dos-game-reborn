# 무작위 키 대본: python tools/monkey.py 씨앗 틱수 > 대본.txt
#   두 사람 조종 (W A D X + 왼 Shift / 화살표 + 오른 Shift) 를 무작위로 누르고 뗀다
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
