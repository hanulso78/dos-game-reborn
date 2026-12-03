# -*- coding: utf-8 -*-
"""Builds the 256-color build's pictures -> BBVGA.DAT (read by bbvga.c) + previews (_vga_*.png)

   python tools/mkvga.py

   Splits the original CGA pictures (background RLE, sprites, scoreboard) per pixel into 'materials' and paints each material.
   Pixels with the same CGA value can be painted any color (bbvga.c checks the CGA value tag for a match):
   grass texture, dirt paths, asphalt grain and cracks, tire treads, wood grain, shading on people ...

   F0..FF in sprite pictures are placeholders:
     F0..F5 uniform (side), F6..F9 skin (kid), FA..FD cap/trim (side)
"""
import os, sys, struct, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.environ.setdefault('BBGAME', 'ball')
import image, bgimg, comps
from art import h2, vnoise, fbm, dist_map, edge_light
from pal import P
from PIL import Image

ROOT = image.ROOT
I = image.IMG
S = 0x1803 * 16

# ============================================================================
#  backgrounds
# ============================================================================
LOT = {0x0000, 0x05a4, 0x0a2f, 0x0ea4, 0x1314}
OUT = {0x1827, 0x1d03, 0x2270, 0x2802, 0x2d23}
PARK = {0x32e5, 0x3746, 0x3d6a, 0x4202, 0x483f}

# objects (with in-picture coordinates x0,y0,x1,y1): CGA 0/2/3 pixels inside are that material
OBJ = {
    ('big', 0x0000): [('mound', (60, 34, 146, 58)), ('lid', (84, 115, 114, 131))],
    ('big', 0x05a4): [('tire', (158, 67, 197, 89))],
    ('big', 0x0a2f): [('card', (18, 113, 57, 128))],
    ('big', 0x0ea4): [('tire', (20, 68, 59, 90))],
    ('big', 0x1314): [('sack', (148, 104, 192, 122))],
    ('big', 0x1827): [('puddle', (37, 106, 101, 117))],
    ('big', 0x1d03): [('bush', (118, 75, 161, 103))],
    ('big', 0x2270): [('sign', (26, 84, 67, 118))],
    ('big', 0x2802): [('puddle', (114, 23, 178, 34)), ('stump', (87, 106, 126, 125))],
    ('big', 0x2d23): [('bush', (27, 91, 70, 119)), ('birdbath', (135, 98, 169, 124))],
    ('big', 0x32e5): [('rmat', (148, 108, 191, 122))],
    ('big', 0x3746): [('tire', (20, 68, 59, 90))],
    ('big', 0x3d6a): [('crackline', (46, 69, 142, 84))],
    ('big', 0x4202): [('tire', (158, 67, 197, 89))],
    ('big', 0x483f): [('lid', (99, 34, 127, 47)), ('lid', (84, 115, 112, 128))],
    ('small', 0xadc0): [('bush', (0, 0, 40, 14)), ('bush', (64, 0, 92, 14)), ('fence', (2, 13, 100, 17)),
                        ('bush', (0, 96, 42, 135)), ('bush', (60, 114, 101, 135)), ('mound', (44, 92, 57, 101))],
    ('small', 0xb374): [('hedge', (2, 1, 96, 17)), ('street', (2, 124, 96, 135)), ('lid', (45, 92, 56, 100))],
    ('small', 0xbac2): [('mound', (34, 4, 69, 28)), ('lid', (42, 97, 61, 110))],
    ('small', 0xbf12): [('lid', (43, 10, 58, 22)), ('lid', (43, 98, 58, 110))],
}
SHADOW_CASTERS = {'tire', 'bush', 'sign', 'stump', 'birdbath', 'lid', 'sack', 'card', 'rmat'}


def img_class(kind, bid, field):
    if kind == 'small':
        return 'LOT' if bid in (0xadc0, 0xbac2) else 'PARK'
    if bid in LOT:
        return 'LOT'
    if bid in OUT:
        return 'OUT' if field == 0 else 'PARKOUT'
    return 'PARK'


def grass(sx, sy, k0=0):
    n = fbm(sx / 23.0, sy / 13.0, 1) * 0.6 + fbm(sx / 6.0, sy / 3.5, 2) * 0.4
    col = h2(sx, 0, 5)
    b = h2(sx, (sy + int(col * 5)) // 3, 3)
    k = 9.5 + (n - 0.5) * 16 + (1.5 - sy / 120.0)
    if b < 0.14:
        k -= 3
    elif b > 0.88:
        k += 2.5
    return P.idx('grass', k + k0)


def asphalt(sx, sy, k0=0):
    n = fbm(sx / 31.0, sy / 17.0, 7)
    oil = fbm(sx / 11.0, sy / 7.0, 9)
    g = h2(sx, sy, 8)
    k = 6 + (n - 0.5) * 5
    if oil < 0.28:
        k -= 2
    if g < 0.08:
        k -= 2
    elif g > 0.93:
        k += 3
    return P.idx('asphalt', k + k0)


def dirt(sx, sy, k0=7):
    n = fbm(sx / 5.0, sy / 3.0, 4)
    g = h2(sx, sy, 11)
    k = k0 + (n - 0.5) * 6
    if g < 0.1:
        k -= 3
    elif g > 0.92:
        k += 3
    return P.idx('dirt', k)


def bg_art(kind, bid, field):
    a = bgimg.BIG[bid] if kind == 'big' else bgimg.SMALL[bid]
    h, w = len(a), len(a[0])
    x0 = 0 if kind == 'big' else 216
    cls = img_class(kind, bid, field)
    mat = [[None] * w for _ in range(h)]
    info = [[None] * w for _ in range(h)]
    # frame / black cells at the bottom
    for v, pts, bb in comps.components(a, (0, 3)):
        if len(pts) < 300:
            continue
        for x, y in pts:
            if y >= 136:
                mat[y][x] = 'panel'
            elif min(x, y, w - 1 - x, 135 - y) <= 3 or (v == 0 and min(x, y, w - 1 - x, 135 - y) <= 4):
                mat[y][x] = 'frame'
    for y in range(136, h):
        for x in range(w):
            mat[y][x] = 'panel'
    # objects
    for name, (ox0, oy0, ox1, oy1) in OBJ.get((kind, bid), []):
        for y in range(max(0, oy0), min(h, oy1 + 1)):
            for x in range(max(0, ox0), min(w, ox1 + 1)):
                if mat[y][x] is None and (a[y][x] != 1 or name in ('hedge', 'street', 'fence')):
                    mat[y][x] = name
                    info[y][x] = (ox0, oy0, ox1, oy1)
    # remaining components
    for v, pts, bb in comps.components(a, (0, 2, 3)):
        free = [(x, y) for x, y in pts if mat[y][x] is None]
        if not free:
            continue
        n = len(pts)
        bw, bh = bb[2] - bb[0] + 1, bb[3] - bb[1] + 1
        if cls in ('PARK', 'PARKOUT'):
            if v == 3:
                m = 'weed' if (cls == 'PARKOUT' and 30 <= n <= 60) else 'paint'
            elif v == 2:
                m = 'chalk'
            else:
                m = 'crack'
        else:
            if v == 3 and cls == 'OUT' and 30 <= n <= 60 and bw < 20:
                m = 'tuft'
            else:
                m = {0: 'dirtdark', 2: 'dirtmid', 3: 'dirtlight'}[v]
        for x, y in free:
            mat[y][x] = m
    # grass around dirt paths is worn / object shadows
    path = [[1 if mat[y][x] in ('dirtdark', 'dirtmid', 'dirtlight', 'chalk') else 0 for x in range(w)] for y in range(h)]
    near = dist_map([[not path[y][x] for x in range(w)] for y in range(h)], w, h, 5)
    shade = [[0] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            if mat[y][x] in SHADOW_CASTERS:
                for dx, dy in ((2, 1), (3, 1), (1, 1), (3, 2), (2, 2)):
                    xx, yy = x + dx, y + dy
                    if xx < w and yy < 136 and a[yy][xx] == 1:
                        shade[yy][xx] = 1
    # mask per object (for shading)
    objmask = {}
    for name, bb in OBJ.get((kind, bid), []):
        m = [[1 if mat[y][x] == name and info[y][x] == bb else 0 for x in range(w)] for y in range(h)]
        objmask[bb] = m
    # ground enclosed by objects (tire holes): CGA 1 pixels not reached by a fill from the object box edges
    hole = [[0] * w for _ in range(h)]
    for name, bb in OBJ.get((kind, bid), []):
        if name != 'tire':
            continue
        x0b, y0b, x1b, y1b = bb
        reach = set()
        st = [(x, y) for x in range(x0b, x1b + 1) for y in (y0b, y1b)] + [(x, y) for y in range(y0b, y1b + 1) for x in (x0b, x1b)]
        st = [(x, y) for x, y in st if 0 <= x < w and 0 <= y < h and a[y][x] == 1]
        reach.update(st)
        while st:
            x, y = st.pop()
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                xx, yy = x + dx, y + dy
                if x0b <= xx <= x1b and y0b <= yy <= y1b and (xx, yy) not in reach and a[yy][xx] == 1:
                    reach.add((xx, yy))
                    st.append((xx, yy))
        for y in range(y0b, y1b + 1):
            for x in range(x0b, x1b + 1):
                if 0 <= x < w and 0 <= y < h and a[y][x] == 1 and (x, y) not in reach:
                    hole[y][x] = 1
    out = [[0] * w for _ in range(h)]
    park = cls in ('PARK', 'PARKOUT')
    for y in range(h):
        sy = y + 48
        for x in range(w):
            sx = x + x0
            v = a[y][x]
            m = mat[y][x]
            if m == 'panel':
                c = 0
            elif m == 'frame':
                d = min(x, y, w - 1 - x, 135 - y)
                lt = (x <= 3 or y <= 3)
                if v == 0:
                    c = P.idx('wood', 1)
                else:
                    c = P.idx('wood', {0: 12, 1: 10, 2: 8}.get(d, 6) + (2 if lt else -1) + (h2(sx, sy // 3, 21) - 0.5) * 2)
            elif m is None:        # CGA 1: ground
                if park:
                    c = asphalt(sx, sy, -3 if shade[y][x] else 0)
                else:
                    k0 = -5 if shade[y][x] else 0
                    dd = near[y][x]
                    if dd <= 3 and h2(sx, sy, 31) < (0.85 - dd * 0.22):
                        c = dirt(sx, sy, 9 + dd)
                    else:
                        c = grass(sx, sy, k0)
                    if hole[y][x]:          # inside a tire hole: shade
                        c = grass(sx, sy, -7) if not park else asphalt(sx, sy, -3)
            elif m == 'dirtmid':
                c = dirt(sx, sy, 7)
            elif m == 'dirtdark':
                c = dirt(sx, sy, 2.5)
            elif m == 'dirtlight':
                c = dirt(sx, sy, 12.5)
            elif m == 'tuft':
                c = P.idx('tuft', 2 + (h2(sx, sy, 41) * 4) + (1 if y % 2 else 0))
            elif m == 'weed':
                c = P.idx('grass', 12 + h2(sx, sy, 42) * 8)
            elif m == 'paint':
                wv = h2(sx, sy, 43)
                c = P.idx('chalk', 5 + (fbm(sx / 3.0, sy / 2.0, 44) - 0.5) * 4 - (3 if wv < 0.07 else 0))
            elif m == 'chalk':          # chalk base lines on asphalt (pink/sky blue)
                c = P.idx('red', 4.5 + h2(sx, sy, 45)) if (sx // 9) % 5 else P.idx('sky', 6 + h2(sx, sy, 46))
            elif m == 'crack':
                c = P.idx('asphalt', 0 + h2(sx, sy, 47) * 2)
            elif m == 'crackline':
                c = P.idx('asphalt', 1) if v == 0 else P.idx('asphalt', 11)
            elif m == 'street':
                c = P.idx('asphalt', 2 + h2(sx, sy, 48) * 2) if v == 0 else (P.idx('chalk', 6) if v == 3 else asphalt(sx, sy, -2))
            elif m == 'hedge':
                if v == 0:
                    c = P.idx('bush', 1 + h2(sx, sy, 49) * 2)
                elif v == 2:
                    c = P.idx('red', 3 + h2(sx, sy, 50) * 2) if h2(sx, sy, 51) < 0.4 else P.idx('bush', 5)
                else:
                    c = P.idx('bush', 6)
            elif m == 'fence':          # outfield wooden fence: planks (original alternates 2/3) + base (original black)
                bb = info[y][x]
                top = bb[1]             # 13: two plank-end rows (grass area), 15: planks, 16: base, 17: shadow
                picket = (x % 3 == 0)
                if y == top or y == top + 1:
                    if picket:
                        c = P.idx('wood', 12 if y == top else 10)
                    else:
                        c = grass(sx, sy, -2 if y == top + 1 else 0)
                elif y == top + 2:
                    c = P.idx('wood', 11 + h2(sx, 0, 52) if v == 3 else 7 + h2(sx, 1, 52))
                elif y == top + 3:
                    c = P.idx('wood', 3 + (1 if x % 3 == 0 else 0) + h2(sx, 2, 52))
                else:
                    c = grass(sx, sy, -6)
            else:
                bb = info[y][x]
                om = objmask[bb]
                el = edge_light(om, x, y, w, h)
                cx, cy = (bb[0] + bb[2]) / 2.0, (bb[1] + bb[3]) / 2.0
                rx, ry = max(1.0, (bb[2] - bb[0]) / 2.0), max(1.0, (bb[3] - bb[1]) / 2.0)
                nx, ny = (x - cx) / rx, (y - cy) / ry
                if m == 'mound':
                    lit = 0.5 - nx * 0.35 - ny * 0.45
                    if v == 0:
                        c = dirt(sx, sy, 2 + lit * 3)
                    elif v == 3:
                        c = dirt(sx, sy, 13)
                    else:
                        c = dirt(sx, sy, 5 + lit * 9)
                elif m == 'tire':
                    ang = math.atan2(ny, nx)
                    tread = 1 if (int((ang + 3.2) * 7) % 2) else 0
                    if v == 0:
                        c = P.idx('rubber', 1 + tread + (2 if ny < -0.3 else 0) + el)
                    elif v == 3:
                        c = P.idx('rubber', 5 + (1 if ny < 0 else -1) + el)
                    else:
                        c = grass(sx, sy, -8) if not park else asphalt(sx, sy, -4)
                elif m == 'lid':
                    r = math.hypot(nx, ny)
                    if v == 0:
                        c = P.idx('stone', 1 + (1 if ny < 0 else 0))
                    else:
                        c = P.idx('stone', 4 - r * 2 + el + (1 if nx < -0.2 and ny < -0.2 else 0))
                elif m == 'card':
                    if v == 0:
                        c = P.idx('dirt', 1)
                    else:
                        c = P.idx('bat', 3 + el + (1 if (x + y) % 4 == 0 else 0) - ny)
                elif m == 'sack':
                    if v == 0:
                        c = P.idx('shade', 3)
                    else:
                        c = P.idx('chalk', 3 + el * 2 + ((x - y) % 5 == 0) * -2)
                elif m == 'rmat':
                    c = P.idx('shade', 3) if v == 0 else P.idx('red', 2 + el + h2(sx, sy, 53))
                elif m == 'puddle':         # mud puddle: water color in the middle, wet dirt at the edges
                    r = math.hypot(nx, ny * 1.6)
                    if v == 0 and r < 0.75:
                        c = P.idx('shade', 5 + (1 if h2(sx, sy, 54) < 0.3 else 0))
                        if h2(sx, sy, 55) < 0.05:
                            c = P.idx('sky', 3)
                    else:
                        c = dirt(sx, sy, 1.5 if v == 0 else 4)
                elif m == 'bush':
                    if v == 0:
                        c = P.idx('bush', 1 + h2(sx, sy, 56) * 2 + (1 if ny < -0.4 else 0))
                    else:
                        fl = h2(sx, sy, 57)
                        if fl < 0.05:
                            c = P.idx('red', 4)
                        elif fl < 0.09:
                            c = P.idx('chalk', 7)
                        else:
                            c = P.idx('bush', 4 + el * 1.5 - ny * 1.5 + h2(sx, sy, 58) * 2)
                elif m == 'sign':
                    if v == 2:
                        c = P.idx('red', 2.5 + el - ny * 0.8) if y < bb[1] + 22 else P.idx('wood', 5 + el * 2)
                    elif v == 3:
                        c = P.idx('chalk', 6)
                    else:
                        c = P.idx('wood', 1)
                elif m == 'birdbath':
                    if v == 3:
                        c = P.idx('stone', 3 + el * 1.5 - ny)
                    else:
                        c = P.idx('water', 1 + (1 if h2(sx, sy, 59) < 0.3 else 0)) if y < bb[1] + 6 else P.idx('stone', 0)
                elif m == 'stump':
                    if v == 2:
                        c = P.idx('wood', 6 + el * 2 + (1 if int(math.hypot(nx, ny * 2) * 5) % 2 else 0))
                    else:
                        c = P.idx('wood', 1)
                else:
                    c = P.idx('ui', 4)
            out[y][x] = c
    return out, x0, 48, w, h


# ============================================================================
#  sprites
# ============================================================================
FT = [I[S + 2 * k] | I[S + 2 * k + 1] << 8 for k in range(0x175)]
KIDS = 'Kevin Vic Tina Kitty David Bob Bojo Magic Melissa Brad Julie Radar Kim Dana Ralph Butch'.split()
# per kid: skin color, hair color for CGA black, meaning of CGA yellow
KID = {
    'Kevin': ('skin0', 'hair1', 'shades'), 'Vic': ('skin1', 'hair0', 'blond'), 'Tina': ('skin1', 'hair0', 'shades'),
    'Kitty': ('skin0', 'hair0', 'blond'), 'David': ('skin0', 'hair1', 'mouth'), 'Bob': ('skin0', 'hair1', 'blond'),
    'Bojo': ('skin2', 'hair0', 'band'), 'Magic': ('skin3', 'hair0', 'mouth'), 'Melissa': ('skin1', 'hair1', 'mouth'),
    'Brad': ('skin0', 'hair1', 'blond'), 'Julie': ('skin0', 'hair0', 'ginger'), 'Radar': ('skin1', 'hair0', 'mouth'),
    'Kim': ('skin1', 'hair0', 'mouth'), 'Dana': ('skin2', 'hair0', 'ties'), 'Ralph': ('skin0', 'hair1', 'cap'),
    'Butch': ('skin2', 'hair0', 'mouth'),
}
JER, SKN, CAP = 0xF0, 0xF6, 0xFA


def frame_shape(f):
    """frame record: width, height, header (heads 29..E8 have 4 bytes, gloves/bodies 10 bytes), then the data"""
    r = FT[f]
    w, h = I[S + r], I[S + r + 1]
    return r + (4 if 0x29 <= f <= 0xE8 else 10), w, h


def shape_px(d, w, h):
    bw = w // 4
    return [[(I[S + d + y * bw + x // 4] >> (6 - 2 * (x & 3))) & 3 for x in range(w)] for y in range(h)]


def opening(m, w, h):
    """3x3 opening (only thick parts remain)"""
    er = [[1 if all(0 <= x + dx < w and 0 <= y + dy < h and m[y + dy][x + dx]
                    for dx in (-1, 0, 1) for dy in (-1, 0, 1)) else 0 for x in range(w)] for y in range(h)]
    return [[1 if m[y][x] and any(0 <= x + dx < w and 0 <= y + dy < h and er[y + dy][x + dx]
                                  for dx in (-1, 0, 1) for dy in (-1, 0, 1)) else 0 for x in range(w)] for y in range(h)]


def thin_parts(px, w, h, val, minlen=6):
    m = [[1 if px[y][x] == val else 0 for x in range(w)] for y in range(h)]
    op = opening(m, w, h)
    thin = [[1 if m[y][x] and not op[y][x] else 0 for x in range(w)] for y in range(h)]
    res = [[0] * w for _ in range(h)]
    for v, pts, bb in comps.components(thin, (1,)):
        span = max(bb[2] - bb[0], bb[3] - bb[1])
        if len(pts) >= minlen and span >= minlen:
            for x, y in pts:
                res[y][x] = 1
    return res


# bats the automatic detection misses (horizontal bat against the body / bat with only its tip visible): frame -> box (the yellow inside it)
BAT_RECT = {0xED: (0, 4, 11, 6), 0x15C: (12, 4, 23, 6), 0xF0: (0, 0, 15, 4), 0x15F: (0, 0, 15, 4)}
BAT_BY_DATA = {}


def find_bat(px, w, h):
    """bat: (1) an elongated yellow component as a whole, (2) parts stretching far outside the thick body (largest component of a 3x3 opening, grown by one pixel)"""
    m3 = [[1 if px[y][x] == 3 else 0 for x in range(w)] for y in range(h)]
    bat = [[0] * w for _ in range(h)]
    for v, pts, bb in comps.components(m3, (1,)):
        if len(pts) < 6:
            continue
        mx = sum(p[0] for p in pts) / len(pts)
        my = sum(p[1] for p in pts) / len(pts)
        sxx = sum((p[0] - mx) ** 2 for p in pts) / len(pts)
        syy = sum((p[1] - my) ** 2 for p in pts) / len(pts)
        sxy = sum((p[0] - mx) * (p[1] - my) for p in pts) / len(pts)
        tr, det = sxx + syy, sxx * syy - sxy * sxy
        l1 = tr / 2 + math.sqrt(max(0.0, tr * tr / 4 - det))
        l2 = max(0.05, tr - l1)
        L, W = 4 * math.sqrt(l1), 4 * math.sqrt(l2)
        # a row of a striped shirt has more yellow two rows above and below: not a bat
        stacked = sum(1 for x, y in pts if any(0 <= y + dy < h and px[y + dy][x] == 3 and (x, y + dy) not in pts
                                              for dy in (-3, -2, 2, 3)))
        if L >= 10 and L / W >= 3.0 and my < h * 0.75 and stacked < len(pts) * 0.4:
            for x, y in pts:
                bat[y][x] = 1
    rest = [[1 if m3[y][x] and not bat[y][x] else 0 for x in range(w)] for y in range(h)]
    # striped shirt: black pixels with yellow above and below also join the shirt blob (otherwise thin stripes are taken for a bat)
    body = [[1 if rest[y][x] or (px[y][x] == 1 and 0 < y < h - 1 and px[y - 1][x] == 3 and px[y + 1][x] == 3) else 0
             for x in range(w)] for y in range(h)]
    op = opening(body, w, h)
    cs = comps.components(op, (1,))
    torso = [[0] * w for _ in range(h)]
    for c in cs:                          # thick blobs are all body/shorts
        for x, y in c[1]:
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    if 0 <= x + dx < w and 0 <= y + dy < h:
                        torso[y + dy][x + dx] = 1
    cand = [[1 if rest[y][x] and not torso[y][x] and y < h * 0.72 else 0 for x in range(w)] for y in range(h)]
    for v, pts, bb in comps.components(cand, (1,)):
        span = max(bb[2] - bb[0], bb[3] - bb[1])
        if len(pts) >= 6 and span >= 7:
            for x, y in pts:
                bat[y][x] = 1
    r = BAT_BY_DATA.get(id(px))
    if r:
        for y in range(r[1], min(h, r[3] + 1)):
            for x in range(r[0], min(w, r[2] + 1)):
                if px[y][x] == 3:
                    bat[y][x] = 1
    return bat


def paint_body(px, w, h, skin_fixed=None, has_bat=False):
    """body: 3 uniform (bat/socks/shorts), 2 skin, 1 outline/shoes/shadow"""
    out = [[0] * w for _ in range(h)]
    m3 = [[1 if px[y][x] == 3 else 0 for x in range(w)] for y in range(h)]
    m2 = [[1 if px[y][x] == 2 else 0 for x in range(w)] for y in range(h)]
    # bats only in batting frames (stripes/arms in other frames get mistaken for bats)
    bat = find_bat(px, w, h) if has_bat else [[0] * w for _ in range(h)]
    # row range of the shirt blob
    rows = [sum(1 for x in range(w) if m3[y][x] and not bat[y][x]) for y in range(h)]
    body_rows = [y for y in range(h) if rows[y] >= 3]
    ty0, ty1 = (min(body_rows), max(body_rows)) if body_rows else (0, 0)
    # largest of the shirt blobs = top + shorts
    big = [[0] * w for _ in range(h)]
    cs = [c for c in comps.components(m3, (1,))]
    cs.sort(key=lambda c: -len(c[1]))
    for c in cs[:1]:
        for x, y in c[1]:
            if not bat[y][x]:
                big[y][x] = 1
    bb = cs[0][2] if cs else (0, 0, 0, 0)
    split = bb[1] + int((bb[3] - bb[1] + 1) * 0.66)
    tall = bb[3] - bb[1] >= 11
    for y in range(h):
        for x in range(w):
            v = px[y][x]
            if not v:
                continue
            if v == 3:
                if bat[y][x]:
                    el = edge_light(bat, x, y, w, h)
                    c = P.idx('bat', 4 + el * 2 + (1 if (x + y) % 3 == 0 else 0))
                elif big[y][x] or y < h * 0.7:
                    # shirt and shorts are one outfit as in the original (the split differs per frame, so separate colors flicker)
                    el = edge_light(m3, x, y, w, h)
                    fold = 1 if h2(x // 2, y // 3, 7) < 0.25 else 0
                    c = JER + max(0, min(5, int(round(3 + el * 1.5 - fold))))
                else:
                    c = P.idx('white', 6 + edge_light(m3, x, y, w, h))          # socks
            elif v == 2:
                el = edge_light(m2, x, y, w, h)
                k = 2 + el
                if skin_fixed:
                    c = P.idx(skin_fixed, k)
                else:
                    c = SKN + max(0, min(3, k))
            else:
                # shoes / ground shadow / outline
                run = 0
                xx = x
                while xx < w and px[y][xx] == 1:
                    run += 1
                    xx += 1
                xx = x - 1
                while xx >= 0 and px[y][xx] == 1:
                    run += 1
                    xx -= 1
                if y >= h - 2 and run >= 6:
                    c = P.idx('shade', 4)                                       # ground shadow
                elif y >= h - 5:
                    up = y > 0 and px[y - 1][x] == 1
                    c = P.idx('white', 3) if (not up and h2(x, y, 9) < 0.5) else P.idx('rubber', 2)   # sneakers
                else:
                    near3 = any(0 <= x + dx < w and 0 <= y + dy < h and big[y + dy][x + dx]
                                for dx in (-1, 0, 1) for dy in (-1, 0, 1))
                    c = JER + 0 if near3 else P.idx('hair0', 1)
            out[y][x] = c
    return out


def paint_head(px, w, h, kid):
    skin, hair, yel = KID[kid]
    out = [[0] * w for _ in range(h)]
    m2 = [[1 if px[y][x] == 2 else 0 for x in range(w)] for y in range(h)]
    m1 = [[1 if px[y][x] == 1 else 0 for x in range(w)] for y in range(h)]
    m3 = [[1 if px[y][x] == 3 else 0 for x in range(w)] for y in range(h)]
    for y in range(h):
        for x in range(w):
            v = px[y][x]
            if not v:
                continue
            nb2 = sum(1 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
                      if 0 <= x + dx < w and 0 <= y + dy < h and px[y + dy][x + dx] == 2)
            if v == 2:
                c = SKN + max(0, min(3, 2 + edge_light(m2, x, y, w, h)))
            elif v == 1:
                if nb2 >= 3:
                    c = P.idx('hair0', 0)                                        # eyes/inside of mouth
                else:
                    el = edge_light(m1, x, y, w, h)
                    strand = 1 if h2(x, y // 2, 13) < 0.3 else 0
                    c = P.idx(hair, 1 + el + strand)
            else:
                if nb2 >= 3 or (yel in ('mouth', 'blond', 'ginger', 'cap', 'band', 'ties') and nb2 >= 2 and y > h * 0.55):
                    c = P.idx('red', 4) if yel != 'shades' else P.idx('white', 7)   # mouth
                elif yel == 'shades':
                    c = P.idx('water', 2) if h2(x, y, 14) < 0.7 else P.idx('white', 7)
                elif yel == 'blond':
                    c = P.idx('hair2', 1 + edge_light(m3, x, y, w, h) + (h2(x, y // 2, 15) < 0.3))
                elif yel == 'ginger':
                    c = P.idx('hair3', 1 + edge_light(m3, x, y, w, h) + (h2(x, y // 2, 15) < 0.3))
                elif yel == 'band':
                    c = P.idx('white', 6) if y % 2 else P.idx('red', 3)
                elif yel == 'ties':
                    c = P.idx('red', 4)
                elif yel == 'cap':
                    c = CAP + max(0, min(3, 2 + edge_light(m3, x, y, w, h)))
                else:
                    c = P.idx('white', 7)
            out[y][x] = c
    return out


def paint_glove(px, w, h):
    """small right window: batter seen from above (black = helmet, yellow = shoulders/bat, red = arms)"""
    out = [[0] * w for _ in range(h)]
    bat = thin_parts(px, w, h, 3, 5)
    m1 = [[1 if px[y][x] == 1 else 0 for x in range(w)] for y in range(h)]
    m2 = [[1 if px[y][x] == 2 else 0 for x in range(w)] for y in range(h)]
    m3 = [[1 if px[y][x] == 3 else 0 for x in range(w)] for y in range(h)]
    for y in range(h):
        for x in range(w):
            v = px[y][x]
            if not v:
                continue
            if v == 1:
                el = edge_light(m1, x, y, w, h)
                c = CAP + max(0, min(3, 1 + el))
                if el > 0 and h2(x, y, 3) < 0.5:
                    c = P.idx('white', 7)
            elif v == 2:
                c = SKN + max(0, min(3, 2 + edge_light(m2, x, y, w, h)))
            else:
                if bat[y][x]:
                    c = P.idx('bat', 4 + edge_light(bat, x, y, w, h) * 2)
                else:
                    c = JER + max(0, min(5, 3 + edge_light(m3, x, y, w, h) * 2))
            out[y][x] = c
    return out


def sprite_arts():
    arts = []
    for f in range(1, 0x174):
        d, w, h = frame_shape(f)
        if not w or not h or w > 80 or h > 80:
            continue
        px = shape_px(d, w, h)
        kid = 0xFF
        if f <= 0x28:
            art = paint_glove(px, w, h)
        elif f <= 0xE8:
            kid = (f - 0x29) // 12
            sub = (f - 0x29) % 12
            art = paint_body(px, w, h) if sub == 1 else paint_head(px, w, h, KIDS[kid])
        else:
            if f in BAT_RECT:
                BAT_BY_DATA[id(px)] = BAT_RECT[f]
            art = paint_body(px, w, h, has_bat=(0xE9 <= f <= 0xF2 or 0x158 <= f <= 0x161))
        arts.append((d, w, h, kid, art, px))
    # ball (4x4 pixels): the two shapes the game uses from different places
    for d in (0xC226, 0xC22A):
        w, h = 4, 4
        px = shape_px(d, w, h)
        if d == 0xC22A:     # ball shadow (black in the original too): darker in the middle
            art = [[(P.idx('shade', 2 if 1 <= x <= 2 and 1 <= y <= 2 else 4) if px[y][x] else 0) for x in range(w)] for y in range(h)]
        else:               # ball: lighter at the top left
            art = [[(P.idx('ball', 3 - (x + y) // 3) if px[y][x] else 0) for x in range(w)] for y in range(h)]
        arts.append((d, w, h, 0xFF, art, px))
    return arts


# ============================================================================
#  scoreboard (DS:8190, 320x48, 80 bytes per row)
# ============================================================================
def plank(x, y):
    """one pixel of scoreboard fence planks: each 13-pixel-wide plank has a slightly different color and vertical wood grain"""
    p = x // 13
    grain = fbm(x / 1.5, y / 9.0, 62 + p)
    k = 7 + (h2(p, 0, 63) - 0.5) * 4 + (grain - 0.5) * 5
    if x % 13 == 0:
        k += 2
    return P.idx('wood', k)


def score_art():
    base = 0x200 + 0x8190
    a = [[(I[base + y * 80 + x // 4] >> (6 - 2 * (x & 3))) & 3 for x in range(320)] for y in range(48)]
    out = [[0] * 320 for _ in range(48)]
    # plank boundaries: columns where v0 runs vertically
    for y in range(48):
        for x in range(320):
            v = a[y][x]
            if v == 3 and y < 8:
                c = P.idx('sky', 1 + y * 0.8)                                   # sky
            elif v == 3:
                c = P.idx('chalk', 6 - (1 if h2(x, y, 61) < 0.15 else 0))        # painted letters
            elif v == 2:
                c = plank(x, y)
            elif v == 1:
                c = P.idx('grass', 14 + h2(x, y, 64) * 6)
            else:
                # board or gap: wide horizontal black means board
                run = 0
                xx = x
                while xx < 320 and a[y][xx] == 0 and run < 20:
                    run += 1
                    xx += 1
                xx = x - 1
                while xx >= 0 and a[y][xx] == 0 and run < 20:
                    run += 1
                    xx -= 1
                if run >= 5 and 8 <= y < 44:
                    c = plank(x, y)             # board areas are fence planks too (text background transparent)
                elif y < 8:
                    c = P.idx('sky', 1 + y * 0.8)
                else:
                    c = P.idx('shade', 1)
            out[y][x] = c
    return out


# ============================================================================
#  scenes (fallback colors: pixels the shadow layer missed)
# ============================================================================
def scene(field):
    reg = [[0] * 40 for _ in range(25)]
    for cy in range(25):
        for cx in range(40):
            y, x = cy * 8, cx * 8
            if y < 48:
                r = 1
            elif y >= 184:
                r = 4
            elif x < 208:
                r = 2
            elif x >= 216:
                r = 3
            else:
                r = 0
            reg[cy][cx] = r
    ground = P.idx('asphalt', 6) if field else P.idx('grass', 10)
    col = [[P.idx('wood', 1), P.idx('wood', 3), P.idx('wood', 5), P.idx('wood', 7)] for _ in range(16)]  # 0: posts between panels
    col[1] = [P.idx('ui', 2), P.idx('grass', 16), P.idx('wood', 8), P.idx('led', 4)]      # scoreboard (text = scoreboard yellow)
    col[2] = [P.idx('rubber', 1), ground, P.idx('dirt', 7), P.idx('ball', 3)]
    col[3] = [P.idx('rubber', 1), ground, P.idx('led', 3), P.idx('white', 7)]            # small map: ball track = orange
    col[4] = [0, P.idx('grass', 14), P.idx('red', 4), P.idx('led', 4)]
    return 0, reg, col


def team_luts():
    # team 0 = away (first row, blue), team 1 = home (red).  F0..F5 uniform, F6..F9 skin (default: skin0), FA..FD cap
    lut = []
    for t in ('teamA', 'teamB'):
        row = []
        for k in range(16):
            if k < 6:
                row.append(P.idx(t, k + 1))
            elif k < 10:
                row.append(P.idx('skin0', k - 6))
            elif k < 14:
                row.append(P.idx(t, (k - 10) * 2))
            else:
                row.append(P.idx(t, 4))
        lut.append(row)
    return lut


def skin_luts():
    out = []
    for kid in KIDS:
        s = KID[kid][0]
        out.append([P.idx(s, k) for k in range(4)])
    return out


# ============================================================================
def main():
    import mksel
    from pal import PS
    out = bytearray(b'BBV1')
    out += struct.pack('<H', 2) + bytes(P.flat()) + bytes(PS.flat())
    sel_reg = [[0] * 40 for _ in range(25)]
    sel_col = [[0, PS.idx('green', 6), PS.idx('paint', 6), PS.idx('text', 4)] for _ in range(16)]
    sc = [scene(0), scene(1), (1, sel_reg, sel_col)]
    out += struct.pack('<H', len(sc))
    for p, reg, col in sc:
        out += bytes([p]) + bytes(sum(reg, [])) + bytes(sum(col, []))
    # backgrounds
    bgs = []
    for bid in bgimg.BIG_IDS:
        for field in (0, 1):
            if bid in LOT and field == 1:
                continue
            if bid in PARK and field == 0:
                continue
            bgs.append(('big', bid, field) + bg_art('big', bid, field))
    for bid in bgimg.SMALL_IDS:
        field = 0 if bid in (0xadc0, 0xbac2) else 1
        bgs.append(('small', bid, field) + bg_art('small', bid, field))
    selarts = mksel.sel_arts()
    out += struct.pack('<H', len(bgs) + len(selarts))
    for kind, bid, field, px, x0, y0, w, h in bgs:
        out += struct.pack('<BBHHHHH', 0 if kind == 'big' else 1, field, bid, x0, y0, w, h)
        out += bytes(sum(px, []))
    for kind, field, bid, x0, y0, w, h, px in selarts:       # SELECT: kind 2 RLE / 3 face, field = DS>>8
        out += struct.pack('<BBHHHHH', kind, field, bid, x0, y0, w, h)
        out += bytes(sum(px, []))
    # sprites (in id order)
    sp = sorted(sprite_arts(), key=lambda s: s[0])
    out += struct.pack('<H', len(sp))
    for d, w, h, kid, art, px in sp:
        out += struct.pack('<HBBB', d, w, h, kid) + bytes(sum(art, []))
    # fixed pictures
    stat = [(1, 0, 0x10200 + 0x8190, 80, 48, score_art())]
    out += struct.pack('<H', len(stat))
    for game, layout, lin, bpr, rows, px in stat:
        out += struct.pack('<BBIHH', game, layout, lin, bpr, rows) + bytes(sum(px, []))
    for row in team_luts():
        out += bytes(row)
    for row in skin_luts():
        out += bytes(row)
    open(os.path.join(ROOT, 'BBVGA.DAT'), 'wb').write(out)
    print('BBVGA.DAT %d bytes: %d backgrounds, %d sprites' % (len(out), len(bgs), len(sp)))
    # previews
    flat = P.flat()
    W = Image.new('P', (212 * 4, 156 * 5))
    W.putpalette(flat)
    for n, (kind, bid, field, px, x0, y0, w, h) in enumerate(bgs):
        im = Image.new('P', (w, h))
        im.putdata(sum(px, []))
        W.paste(im, ((n % 4) * 212, (n // 4) * 156))
    W.convert('RGB').resize((W.width * 2, W.height * 2), Image.NEAREST).save(os.path.join(ROOT, '_vga_bgs.png'))
    lut = team_luts()
    cols = 20
    rows = (len(sp) + cols - 1) // cols
    W = Image.new('P', (cols * 44, rows * 48), P.idx('grass', 10))
    W.putpalette(flat)
    for n, (d, w, h, kid, art, px) in enumerate(sp):
        im = Image.new('P', (w, h), P.idx('grass', 10))
        sk = skin_luts()[kid if kid != 0xFF else 0]
        for y in range(h):
            for x in range(w):
                c = art[y][x]
                if px[y][x]:
                    if 0xF6 <= c <= 0xF9:
                        c = sk[c - 0xF6]
                    elif c >= 0xF0:
                        c = lut[n % 2][c - 0xF0]
                    im.putpixel((x, y), c)
        W.paste(im.crop((0, 0, min(w, 44), min(h, 48))), ((n % cols) * 44, (n // cols) * 48))
    W.convert('RGB').resize((W.width * 3, W.height * 3), Image.NEAREST).save(os.path.join(ROOT, '_vga_spr.png'))
    im = Image.new('P', (320, 48))
    im.putpalette(flat)
    im.putdata(sum(score_art(), []))
    im.convert('RGB').resize((960, 144), Image.NEAREST).save(os.path.join(ROOT, '_vga_score.png'))


if __name__ == '__main__':
    main()
