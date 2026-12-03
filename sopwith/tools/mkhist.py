# makes key recordings (-v files) for comparison tests
#   python tools/mkhist.py seed frames output.his [kind]
# kind  fly   : takes off, climbs and dives, fires and drops bombs (default)
#       wild  : mashes random keys
#       home  : flies, then returns to base with H
# recording = random seed (word), empty word, {gamecount, key bits} pairs (only when keys change)
import random, struct, sys

K_ACCEL, K_DEACC, K_FLAPU, K_FLAPD, K_FLIP, K_SHOT = 1, 2, 4, 8, 0x10, 0x20
K_BOMB, K_HOME, K_SOUND = 0x100, 0x200, 0x400


def gen(seed, n, kind):
    r = random.Random(seed)
    keys = [0] * n
    f = 1
    if kind != 'wild':
        for k in range(4):                     # takeoff: accelerate four times
            keys[f + 2 * k] = K_ACCEL
        f += 12
    while f < n:
        if kind == 'wild':
            k = 0
            for bit in (K_ACCEL, K_DEACC, K_FLAPU, K_FLAPD, K_FLIP, K_SHOT, K_BOMB, K_HOME):
                if r.random() < 0.12:
                    k |= bit
            if r.random() < 0.01:
                k |= K_SOUND
        else:
            k = 0
            p = r.random()
            if p < 0.25:
                k = K_FLAPU
            elif p < 0.45:
                k = K_FLAPD
            elif p < 0.5:
                k = K_FLIP
            elif p < 0.55:
                k = K_ACCEL
            elif p < 0.58:
                k = K_DEACC
            if r.random() < 0.35:
                k |= K_SHOT
            if r.random() < 0.12:
                k |= K_BOMB
            if kind == 'home' and r.random() < 0.03:
                k = K_HOME
        hold = r.randint(1, 6)
        for i in range(f, min(n, f + hold)):
            keys[i] = k
        f += hold + r.randint(0, 4)
    data = struct.pack('<HH', r.randint(1, 0xFFFF), 0x6000)
    last = 0
    for g in range(n):
        if keys[g] != last:
            data += struct.pack('<HH', g, keys[g])
            last = keys[g]
    return data


if __name__ == '__main__':
    seed, n, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    kind = sys.argv[4] if len(sys.argv) > 4 else 'fly'
    open(out, 'wb').write(gen(seed, n, kind))
