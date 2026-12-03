# Makes bbvgatab.c: palette, night-sky backdrop and the call-site -> kind table for the 256-color remaster (bbvga.c)
#   python tools/mkvga.py
import os, random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))

# ---- what each game-code runtime call draws (found with BBVSTAT=file hostvga.exe ...) ----
K_NONE, K_SCENE, K_CLEAR, K_FIRE, K_BABY, K_MAN, K_TEXT, K_DIGIT, K_TITLE, K_ERASE = range(10)
KINDS = {
    K_CLEAR: [0x0000, 0x001a, 0x002b, 0x0033, 0x0e9a, 0x0f66, 0x10bc, 0x116e],
    K_FIRE: [0x0a5a],
    K_BABY: [0x05a1, 0x05c3, 0x05e5, 0x0607, 0x064f, 0x0671, 0x0693, 0x06b5, 0x0bec, 0x0c30, 0x0c52, 0x09c6,
             0x012f, 0x033c, 0x035c, 0x037c],
    K_MAN: [0x010e, 0x01d5, 0x082a, 0x084a, 0x086a, 0x088a, 0x08aa, 0x08ca, 0x0c8f, 0x0caf, 0x0e52, 0x0e72, 0x0e92],
    K_TEXT: [0x0069, 0x008b, 0x0098, 0x00a0, 0x00bd, 0x00da, 0x016c, 0x01b1, 0x0996, 0x0a05],   # labels
    K_DIGIT: [0x017e, 0x09a8, 0x0a16],                  # wave number, score
    K_TITLE: [0x004c],
    K_ERASE: [0x02fa, 0x031c, 0x03a4, 0x03c4, 0x03e4, 0x0416, 0x0438, 0x045a, 0x047c, 0x049e, 0x0ce5, 0x0d02,
              0x0d1f, 0x0d3c, 0x0d59, 0x0dd1, 0x0df3],
}
kind = [K_NONE] * 0x15B0
for a in range(0x118a, 0x1352):          # building, ground, ambulance (drawn once at start)
    kind[a] = K_SCENE
for k, lst in KINDS.items():
    for a in lst:
        kind[a] = k

# ---- palette ----
pal = [(0, 0, 0)] * 256


def lerp(c0, c1, t):
    return tuple(int(round(a + (b - a) * t)) for a, b in zip(c0, c1))


def multi(stops, t):
    for i in range(len(stops) - 1):
        t0, c0 = stops[i]
        t1, c1 = stops[i + 1]
        if t <= t1:
            return lerp(c0, c1, (t - t0) / (t1 - t0) if t1 > t0 else 0)
    return stops[-1][1]


# backdrop 0..63
SKY, NSKY = 0, 40
SKYLINE, LIT, STAR, ROOM = 40, 44, 48, 52
SKY_STOPS = [(0.0, (6, 8, 26)), (0.45, (22, 20, 58)), (0.75, (58, 32, 72)), (0.92, (110, 48, 52)), (1.0, (150, 66, 36))]
for i in range(NSKY):
    pal[SKY + i] = multi(SKY_STOPS, i / (NSKY - 1))
for i in range(4):
    pal[SKYLINE + i] = lerp((12, 10, 22), (30, 24, 42), i / 3)
    pal[LIT + i] = lerp((70, 52, 22), (140, 108, 46), i / 3)
    pal[STAR + i] = lerp((60, 60, 84), (215, 215, 240), i / 3)
for i in range(12):
    pal[ROOM + i] = multi([(0, (24, 8, 6)), (0.6, (96, 34, 8)), (1, (170, 72, 12))], i / 11)

# object ramps (8 levels, dark -> bright), from 64
RAMPS = [
    ('BRICK', [(0, (58, 14, 12)), (1, (196, 78, 54))]),
    ('TRIM', [(0, (80, 80, 92)), (1, (228, 228, 234))]),
    ('SKIN', [(0, (140, 80, 52)), (1, (255, 220, 188))]),
    ('DIAPER', [(0, (50, 96, 190)), (1, (180, 222, 255))]),
    ('HELMET', [(0, (100, 10, 10)), (0.7, (230, 40, 30)), (1, (255, 150, 110))]),
    ('COAT', [(0, (100, 76, 22)), (1, (240, 206, 96))]),
    ('PANTS', [(0, (18, 22, 56)), (1, (80, 100, 180))]),
    ('CANVAS', [(0, (120, 110, 92)), (1, (244, 238, 218))]),
    ('AMBW', [(0, (140, 146, 158)), (1, (255, 255, 255))]),
    ('CROSS', [(0, (130, 0, 10)), (1, (255, 50, 46))]),
    ('TIRE', [(0, (12, 12, 16)), (1, (120, 120, 132))]),
    ('ROAD', [(0, (36, 36, 44)), (1, (160, 160, 172))]),
    ('TEXT', [(0, (110, 130, 190)), (1, (255, 255, 255))]),
    ('GOLD', [(0, (150, 84, 10)), (1, (255, 238, 128))]),
    ('TITLE', [(0, (220, 30, 130)), (0.5, (255, 70, 90)), (1, (255, 186, 60))]),
    ('INK', [(0, (6, 4, 10)), (1, (64, 52, 64))]),
    ('GC', [(0, (0, 96, 110)), (1, (110, 255, 255))]),
    ('GM', [(0, (110, 0, 110)), (1, (255, 120, 255))]),
]
base = 64
ramp_at = []
for name, stops in RAMPS:
    ramp_at.append(base)
    for i in range(8):
        pal[base + i] = multi(stops, i / 7)
    base += 8
FIRE = base                                 # 16 levels, the palette flickers in bbvga.c
for i in range(16):
    pal[FIRE + i] = multi([(0, (80, 8, 0)), (0.3, (200, 36, 0)), (0.6, (255, 128, 0)), (0.85, (255, 214, 90)),
                           (1, (255, 252, 214))], i / 15)
base += 16
assert base <= 256

# ---- backdrop 320x200: night sky, distant skyline, stars, glowing rooms behind the windows ----
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]
bd = bytearray(64000)
for y in range(200):
    f = y / 196 * (NSKY - 1)
    for x in range(320):
        lv = int(f + (BAYER[y & 3][x & 3] + 0.5) / 16)
        bd[y * 320 + x] = SKY + min(NSKY - 1, lv)
rnd = random.Random(1984)
x = 30
while x < 282:
    w = rnd.randint(14, 30)
    top = rnd.randint(128, 166)
    shade = rnd.randint(0, 3)
    for yy in range(top, 197):
        for xx in range(x, min(x + w, 282)):
            bd[yy * 320 + xx] = SKYLINE + shade
    for yy in range(top + 4, 192, 7):
        for xx in range(x + 3, min(x + w, 282) - 3, 6):
            if rnd.random() < 0.28:
                l = LIT + rnd.randint(0, 3)
                for dy in range(2):
                    for dx in range(2):
                        bd[(yy + dy) * 320 + xx + dx] = l
    x += w + rnd.randint(0, 6)
for i in range(90):
    sx, sy = rnd.randint(26, 318), rnd.randint(10, 120)
    if bd[sy * 320 + sx] < SKYLINE:
        bd[sy * 320 + sx] = STAR + min(3, int(rnd.random() ** 2 * 4))
for y in range(21, 197):
    for x in range(0, 21):
        f = ((y - 20) % 30) / 29
        bd[y * 320 + x] = ROOM + int(f * 11 + 0.5)


def carr(name, typ, data, per=24):
    s = 'const %s %s[%d] = {\n' % (typ, name, len(data))
    for i in range(0, len(data), per):
        s += '    ' + ', '.join(str(v) for v in data[i:i + per]) + ',\n'
    return s + '};\n'


out = ['/* bbvgatab.c - made by tools/mkvga.py: palette, backdrop and kind table of the 256-color remaster */',
       '#include <stdint.h>', '']
out.append(carr('bbv_pal', 'uint8_t', [c for rgb in pal for c in rgb]))
out.append(carr('bbv_ramp', 'uint8_t', ramp_at + [FIRE]))
out.append(carr('bbv_kind', 'uint8_t', kind, 48))
out.append(carr('bbv_backdrop', 'uint8_t', bd, 40))
open(os.path.join(ROOT, 'bbvgatab.c'), 'w', newline='\n').write('\n'.join(out))
print('bbvgatab.c: %d palette entries' % base)
