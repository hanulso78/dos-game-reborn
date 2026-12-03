# Generate a random key script: python tools/monkey.py seed ticks > script.txt
#   choose machine (1-5) -> two info screens -> title -> game (right=accelerate, left=brake, up=jump, space=shoot,
#   occasionally P pause, Ctrl+R restart, any key on the title)
#   The original takes one key per frame from the BIOS buffer, so 'holding' means queuing the same key several times.
import random, sys

seed, n = int(sys.argv[1]), int(sys.argv[2])
R = random.Random(seed)
out = ['3 +%s' % R.choice('12345'), '8 +%s' % R.choice(['space', 'enter', 'x']), '13 +space', '%d +space' % R.randint(20, 60)]
t = 70
while t < n:
    r = R.random()
    if r < 0.30:
        out.append('%d +up' % t)
    elif r < 0.55:
        out.append('%d +space' % t)
    elif r < 0.75:
        k = R.choice(['right', 'right', 'left'])
        for j in range(R.randint(1, 8)):
            out.append('%d +%s' % (t, k))
            t += R.randint(1, 3)
    elif r < 0.95:
        out.append('%d +%s' % (t, R.choice(['enter', 'a', 'down'])))
    elif r < 0.97:
        out.append('%d +p' % t)
        t += R.randint(5, 40)
        out.append('%d +p' % t)
    elif r < 0.975:
        out.append('%d +ctrl 6' % t)
        out.append('%d +r' % (t + 2))
        t += 4
    else:
        t += R.randint(30, 200)       # hands off
    t += R.randint(1, 12)
print('\n'.join(out))
