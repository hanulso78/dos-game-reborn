# Generate a random key log (for comparison tests)
#   python tools/mkkeys.py seed frames > test/r1.txt
# Start from the title with F1, then press and release direction keys for a few frames each, occasionally F1 (fire)
import sys, random

seed = int(sys.argv[1])
n = int(sys.argv[2])
opts = sys.argv[3:]
two = '2' in opts
rnd = random.Random(seed)
print('# mkkeys.py %s' % ' '.join(sys.argv[1:]))
# lives : keep lives at 3 (every 50 frames)
# levels: every 700 frames remove all emeralds to advance the level
# lev=N : when the first level is cleared, set the level number to N-1 (next level is N)
for a in opts:
    if a == 'lives':
        for f in range(100, n, 50):
            print('%d pokew 4FE0 3' % f)
            if two:
                print('%d pokew 4FE8 3' % f)
    if a == 'levels':
        for f in range(700, n, 700):
            print('%d fill 4018 96 0' % f)
    if a == 'bonus':            # bonus mode every 600 frames (DS:4012.. like initbonusmode)
        for f in range(400, n, 600):
            print('%d pokew 4012 1' % f)
            print('%d pokew 400E C8' % f)
            print('%d pokew 400C 14' % f)
            print('%d pokew 4014 1' % f)
    if a == 'cherry':           # make the cherry appear (number of monsters that have come out)
        for f in range(300, n, 500):
            print('%d pokew 3C0E 6' % f)
            print('%d pokew 3C10 6' % f)
            print('%d pokew 3C14 0' % f)
            print('%d pokew 3C18 1' % f)
    if a == 'pause':            # pause with space, release with another key
        for f in range(500, n, 900):
            print('%d 39' % f)             # keys inside the pause loop are 'frame:empty-loop-number'
            print('%d:4 B9' % f)
            print('%d:9 1E' % f)
            print('%d 9E' % (f + 2))
    if a == 'initials':         # one letter every 7 initials waits (alternating A..Z)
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
    print('%d 3F' % f)              # F5 -> two players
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
