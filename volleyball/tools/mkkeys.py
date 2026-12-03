# 무작위 시험 키파일:  python tools/mkkeys.py 씨앗 종류 > test/xx.txt
#   종류: kk (키보드 둘), kc (키보드 대 컴퓨터), jc (조이스틱 대 컴퓨터), mc (쥐 대 컴퓨터),
#         def (키 바꾸기 + 소리 끄기 + 조이스틱 맞추기 뒤 키보드 둘)
import sys, random

seed, kind = int(sys.argv[1]), sys.argv[2]
R = random.Random(seed)
out = []
f = 10


def ch(v, gap=4):
    global f
    out.append('%d ch %04x' % (f, v))
    f += gap


DOWN, UP, ENTER = 0x0332, 0x0338, 0x1c0d
keys = [0x2c, 0x2e, 0x2d, 0x4f, 0x51, 0x50]     # PL1 왼/오/뛰, PL2 왼/오/뛰
if kind == 'mc':
    out.append('mouse on')
if kind == 'jc':
    out.append('0 joy ff 400')          # 시작할 때 가운데 = 400
if kind == 'def':
    # 소리 끄기 (줄 3)
    ch(DOWN); ch(DOWN); ch(DOWN); ch(ENTER)
    # Define Keys (줄 4): 새 키 여섯
    ch(DOWN); ch(ENTER)
    keys = [0x1e, 0x20, 0x11, 0x24, 0x26, 0x17]  # A D W J L I
    for k, a in zip(keys, b'adwjli'):
        ch(k << 8 | a, 2)
    # Set Joystick (줄 5)
    ch(DOWN); ch(ENTER); ch(0x3920, 3)
    out.append('%d joy f0 300' % (f - 3))
    ch(UP); ch(UP); ch(UP); ch(UP); ch(UP); ch(ENTER)
elif kind in ('kc', 'jc', 'mc'):
    # PL2 = 컴퓨터 (마지막), PL1 = 조이스틱/쥐
    ch(DOWN); ch(DOWN)
    n = {'kc': 0, 'jc': 0, 'mc': 0}[kind]
    ch(ENTER); ch(ENTER)
    if kind == 'mc':
        ch(ENTER)
    ch(UP)
    if kind == 'jc':
        ch(ENTER)
    elif kind == 'mc':
        ch(ENTER); ch(ENTER)
    ch(UP); ch(ENTER)
else:
    ch(ENTER)
end = 20000 if kind != 'def' else 12000
g = f + 5
held = set()
while g < end:
    g += R.randint(1, 12)
    if kind == 'jc':
        v = 0xff if R.random() < 0.6 else 0xef
        out.append('%d joy %02x %d' % (g, v, R.choice([100, 900, 2000, 32000])))
        continue
    if kind == 'mc':
        out.append('%d mouse %d %d' % (g, R.randint(0, 1), R.randint(-20, 20)))
        continue
    pl = [0, 1] if kind in ('kk', 'def') else [0]
    k = keys[3 * R.choice(pl) + R.randint(0, 2)]
    if k in held and R.random() < 0.7:
        out.append('%d sc %02x' % (g, k | 0x80))
        held.discard(k)
    else:
        out.append('%d sc %02x' % (g, k))
        held.add(k)
if R.random() < 0.5:
    out.append('%d sc 01' % (end - 100))
    out.append('%d sc 81' % (end - 99))
print('\n'.join(out))
