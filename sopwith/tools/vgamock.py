# VGA remaster look mockup: runs the original in the emulator for a few frames and draws that state in 256 colors
#   python tools/vgamock.py recording.his frame output.png
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu
from PIL import Image

E = open(os.path.join(emu.ROOT, 'SOPWITH2.EXE'), 'rb').read()
D = E[0x9B60:]


def sprite(off, w, h):
    bpr = w // 4
    return [[(D[off + y * bpr + x // 4] >> (6 - 2 * (x % 4))) & 3 for x in range(w)] for y in range(h)]


def lerp(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))


# what CGA colors 1,2,3 become per side
TEAM = {
    1: {1: (150, 160, 80), 2: (80, 60, 30), 3: (250, 240, 210)},      # human: olive body, brown markings, cream
    2: {1: (220, 50, 40), 2: (250, 210, 60), 3: (40, 30, 30)},        # enemy: red body, yellow markings, black
}
TARG = {
    1: {1: (170, 160, 120), 2: (90, 110, 50), 3: (240, 235, 220)},
    2: {1: (180, 120, 100), 2: (190, 40, 30), 3: (60, 50, 50)},
}


def put_sprite(img, spr, sx, sy, cmap, outline=None):
    h = len(spr)
    w = len(spr[0])
    px = img.load()
    if outline:
        for y in range(h):
            for x in range(w):
                if spr[y][x]:
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        X, Y = sx + x + dx, sy + y + dy
                        xx, yy = x + dx, y + dy
                        if 0 <= X < 320 and 0 <= Y < 200 and not (0 <= xx < w and 0 <= yy < h and spr[yy][xx]):
                            px[X, Y] = outline
    for y in range(h):
        for x in range(w):
            c = spr[y][x]
            if c and 0 <= sx + x < 320 and 0 <= sy + y < 200:
                px[sx + x, sy + y] = cmap[c]


def render(m):
    img = Image.new('RGB', (320, 200))
    px = img.load()
    top, hor = (50, 100, 180), (190, 220, 245)
    for y in range(181):
        c = lerp(top, hor, y / 180)
        for x in range(320):
            px[x, y] = c
    displx = m.sw(0x461C)
    import math
    for x in range(320):                      # distant mountains (scroll at 0.35x)
        wx = (displx * 0.35 + x)
        h = 70 + 18 * math.sin(wx / 37.0) + 9 * math.sin(wx / 13.0 + 1) + 5 * math.sin(wx / 5.3)
        for r in range(int(199 - h), 181):
            px[x, r] = lerp(px[x, r], (120, 150, 190), 0.55)
    for cx, cy, cw in ((40, 30, 36), (170, 55, 28), (260, 22, 44), (330, 60, 30)):   # clouds (0.2x)
        ox = int(cx - displx * 0.2) % 400 - 40
        for yy in range(-6, 7):
            for xx in range(-cw, cw + 1):
                if (xx / cw) ** 2 + (yy / 6.5) ** 2 < 1 and 0 <= ox + xx < 320:
                    px[ox + xx, cy + yy] = lerp(px[ox + xx, cy + yy], (255, 255, 255), 0.6 if yy < 2 else 0.45)
    ground = m.ds(0x5269, 3000)
    for x in range(320):
        h = ground[displx + x]
        r0 = 199 - h
        for r in range(max(0, r0), 181):
            d = r - r0
            if d < 2:
                c = (90, 170, 60)
            elif d < 5:
                c = (60, 130, 45)
            else:
                c = lerp((120, 90, 55), (70, 50, 35), min(1, (d - 5) / 60))
            px[x, r] = c
    objs = m.w(0x462C)
    ob = m.w(0x47D8)
    while ob:
        st, x, y = m.sw(ob), m.sw(ob + 2), m.sw(ob + 4)
        typ = m.sw(ob + 0x60)
        sym = m.w(ob + 0x4E)
        clr = m.sw(ob + 0x2A)
        hgt, wdt = m.sw(ob + 0x22), m.sw(ob + 0x24)
        drawn = m.sw(ob + 0x3E)
        if drawn and displx <= x <= displx + 319:
            sx, sy = x - displx, 199 - y
            if hgt == 1 and wdt == 1:
                c = (255, 240, 120) if typ == 3 else (120, 120, 120)
                if 0 <= sx < 320 and 0 <= sy < 200:
                    px[sx, sy] = c
            elif sym >= 0x100:
                spr = sprite(sym, wdt, hgt)
                if typ in (1, 2, 5):
                    put_sprite(img, spr, sx, sy, TEAM.get(clr, TEAM[1]), (25, 25, 20))
                elif typ == 4:
                    put_sprite(img, spr, sx, sy, TARG.get(clr, TARG[1]), (30, 30, 30))
                elif typ == 9:
                    put_sprite(img, spr, sx, sy, {1: (240, 240, 240), 2: (140, 90, 50), 3: (250, 250, 250)}, (30, 20, 10))
                else:
                    put_sprite(img, spr, sx, sy, {1: (30, 30, 30), 2: (30, 30, 30), 3: (30, 30, 35)})
        ob = m.w(ob + 0x34)
    for y in range(181, 200):
        c = lerp((50, 55, 65), (25, 28, 35), (y - 181) / 18)
        for x in range(320):
            px[x, y] = c
    return img


if __name__ == '__main__':
    hist, fr, out = sys.argv[1], int(sys.argv[2]), sys.argv[3]
    m = emu.Machine(['-c', '-k', '-i', '-q', '-v', 't'], {'t': open(hist, 'rb').read()})
    shots = []
    cnt = [0]

    def f(mm):
        cnt[0] += 1
        if cnt[0] in (fr, fr + 40, fr + 80):
            shots.append(render(mm))
        if cnt[0] >= fr + 80:
            mm.stop()
    m.on_frame = f
    m.run()
    W = Image.new('RGB', (322 * len(shots), 200))
    for i, s in enumerate(shots):
        W.paste(s, (i * 322, 0))
    W.resize((W.width * 2, W.height * 2), Image.NEAREST).save(out)
