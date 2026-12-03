# Build comparison test scripts: go past the menu, press random keys, and poke so the desired room is entered.
#   python tools/mkscript.py room seconds seed [clear_seconds] > test/room3.txt
#   With room 0 it only plays in the alley.  With clear_seconds, the room counts as cleared at that time.
import random, sys

room = int(sys.argv[1])
secs = float(sys.argv[2])
rnd = random.Random(int(sys.argv[3]))
clear_at = float(sys.argv[4]) if len(sys.argv) > 4 else None
ev = []


def key(t, k, hold):
    ev.append((t, 'down %s' % k))
    ev.append((t + hold, 'up %s' % k))


key(3.0, 'n', 0.1)          # skip the title
key(4.0, 'n', 0.1)          # joystick: no
key(5.0, 'k', 0.1)          # difficulty
key(6.0, 'space', 0.1)      # start
t0 = 7.0
if room:
    for i in range(12):
        ev.append((t0 + 1, 'poke %x %x' % (0x421 + i, room)))
    for i in range(5):
        ev.append((t0 + 1, 'poke %x %x' % (0x42D + i, room)))
    ev.append((t0 + 1.5, 'poke 551 1'))
if clear_at is not None:
    ev.append((clear_at, 'poke 553 1'))

t = t0 + 2
end = t0 + secs
while t < end:
    k = rnd.choice(['left', 'right', 'up', 'down', 'alt', 'left', 'right', 'up', 'pgup', 'home'])
    hold = rnd.uniform(0.05, 1.2)
    key(t, k, hold)
    t += hold + rnd.uniform(0.0, 0.6)
ev.append((end, 'quit'))
ev.sort(key=lambda e: e[0])
for t, s in ev:
    print('%.3f %s' % (t, s))
