# 무작위 키 기록 만들기 (대조 시험용)
#   python tools/mkkeys.py 씨앗 틀수 > test/r1.txt
# 타이틀에서 F1 로 시작, 그 뒤 방향 키를 몇 틀씩 누르고 떼고, 가끔 F1(쏘기)
import sys, random

seed = int(sys.argv[1])
n = int(sys.argv[2])
opts = sys.argv[3:]
two = '2' in opts
rnd = random.Random(seed)
print('# mkkeys.py %s' % ' '.join(sys.argv[1:]))
# lives : 목숨을 늘 3 으로 (50 틀마다)
# levels: 700 틀마다 에메랄드를 모두 없애 판을 넘긴다
# lev=N : 처음 판을 깰 때 판 번호를 N-1 로 (다음 판이 N)
for a in opts:
    if a == 'lives':
        for f in range(100, n, 50):
            print('%d pokew 4FE0 3' % f)
            if two:
                print('%d pokew 4FE8 3' % f)
    if a == 'levels':
        for f in range(700, n, 700):
            print('%d fill 4018 96 0' % f)
    if a == 'bonus':            # 600 틀마다 보너스 모드 (DS:4012.. 를 initbonusmode 처럼)
        for f in range(400, n, 600):
            print('%d pokew 4012 1' % f)
            print('%d pokew 400E C8' % f)
            print('%d pokew 400C 14' % f)
            print('%d pokew 4014 1' % f)
    if a == 'cherry':           # 체리가 나오게 (다 나온 몬스터 수)
        for f in range(300, n, 500):
            print('%d pokew 3C0E 6' % f)
            print('%d pokew 3C10 6' % f)
            print('%d pokew 3C14 0' % f)
            print('%d pokew 3C18 1' % f)
    if a == 'pause':            # 스페이스로 멈췄다 다른 키로 풀기
        for f in range(500, n, 900):
            print('%d 39' % f)             # 멈춤 고리 안의 키는 '틀:빈고리번호'
            print('%d:4 B9' % f)
            print('%d:9 1E' % f)
            print('%d 9E' % (f + 2))
    if a == 'initials':         # 이니셜 기다림 7 번마다 글자 하나 (A..Z 번갈아)
        letters = [0x1E, 0x30, 0x2E, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17, 0x24, 0x25, 0x26, 0x32, 0x31, 0x18]
        for k in range(1, 3000):
            if k % 7 == 0:
                sc = letters[(k // 7) % len(letters)]
                print('i%d %02X' % (k, sc))
                print('i%d %02X' % (k + 2, sc | 0x80))
    if a.startswith('lev='):
        print('300 pokew 4FE2 %X' % (int(a[4:]) - 1))
        print('301 fill 4018 96 0')
print('menu 3000 1C0D')
print('menu 3000 1C0D')
print('menu 3000 1C0D')
f = 10
if two:
    print('%d 3F' % f)              # F5 -> 두 사람
    print('%d BF' % (f + 1))
    f += 5
print('%d 3B' % f)
print('%d BB' % (f + 1))
f += 3
arrows = [0x4B, 0x4D, 0x48, 0x50]
held = None
while f < n:
    f += rnd.randint(1, 12)
    r = rnd.random()
    if r < 0.15:
        print('%d 3B' % f)
        print('%d BB' % (f + rnd.randint(1, 3)))
        continue
    if held is not None and r < 0.8:
        print('%d %02X' % (f, held | 0x80))
        held = None
    k = rnd.choice(arrows)
    print('%d %02X' % (f, k))
    held = k
