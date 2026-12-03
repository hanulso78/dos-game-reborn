# -*- coding: utf-8 -*-
"""Colors of the pictures inside the EXE (sprites, tiles, font) and the data files (icon_dat, lobby_dat, elev.bin)

   Sets the colors of the four pixels of every byte.  For masked sprites only the colors of the picture-side bytes are used
   (skbvga.c masked_colors); opaque copies (font, digits, levels) use the byte colors as is.
   OVER[linear address] = [four pixel RGB] overrides the default colors.
"""
import os, struct, random
from PIL import Image
import art

ROOT = art.ROOT
IMG = art.IMG
hexc = art.hexc
mix = art.mix
shade = art.shade

DEFAULT = ['#101018', '#48c8d8', '#d860b8', '#f4f0e8']
DS = 0xA39 * 16

REGIONS = [(0xA39, 0x9780, 0xDD30), (0x180C, 0, 0xEF70), (0x2703, 0, 0x59E0), (0x2CA1, 0, 0x4B0),
           (0x2CEC, 0, 0xF90)]

OVER = {}


def W(off, seg=DS):
    return struct.unpack('<H', IMG[seg + off:seg + off + 2])[0]


def pix(lin, x):
    """Value of the x-th pixel within the byte at a linear address"""
    return (IMG[lin] >> (6 - 2 * x)) & 3


def paint_sprite(lin, wb, rows, fn):
    """Paints a wb-byte x rows picture starting at lin (values only, no mask) via fn(x, y, v) -> RGB"""
    for y in range(rows):
        for bx in range(wb):
            a = lin + y * wb + bx
            OVER[a] = [hexc(fn(bx * 4 + p, y, pix(a, p))) for p in range(4)]


def sprite_vals(lin, wb, rows):
    return [[pix(lin + y * wb + x // 4, x & 3) for x in range(wb * 4)] for y in range(rows)]


def smooth_fn(vals, base_fn, keep=(0,)):
    """Color function blending checkerboard dithering with its neighbors"""
    rows = len(vals); w = len(vals[0])
    cache = {}

    def f(x, y, v):
        c = hexc(base_fn(x, y, v))
        if v in keep:
            return c
        acc = [0, 0, 0]; n = 0
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                xx, yy = x + dx, y + dy
                if 0 <= xx < w and 0 <= yy < rows and vals[yy][xx] not in keep:
                    cc = hexc(base_fn(xx, yy, vals[yy][xx]))
                    wgt = 2 if (dx, dy) == (0, 0) else 1
                    acc = [acc[i] + cc[i] * wgt for i in range(3)]; n += wgt
        return tuple(a // n for a in acc)
    return f


# ---------------------------------------------------------------------------
#  Level tiles (24x16, 16x12 front face + right/bottom 3D faces), picture plane = mask + 0x60
# ---------------------------------------------------------------------------
BRICKS = ['#b4452e', '#a63c28', '#c05236', '#9c3822', '#b84c30', '#a84430']


def wall_tile(lin):
    vals = sprite_vals(lin, 6, 16)
    # a number for each front-face brick (connected magenta pixels)
    bid = {}
    n = 0
    for y in range(12):
        for x in range(16):
            if vals[y][x] == 2 and (x, y) not in bid:
                st = [(x, y)]
                bid[(x, y)] = n
                while st:
                    cx, cy = st.pop()
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        nx, ny = cx + dx, cy + dy
                        if 0 <= nx < 16 and 0 <= ny < 12 and vals[ny][nx] == 2 and (nx, ny) not in bid:
                            bid[(nx, ny)] = n
                            st.append((nx, ny))
                n += 1
    tops = {}
    for (x, y), b in bid.items():
        tops[b] = min(tops.get(b, 99), y)

    def f(x, y, v):
        front = x < 16 and y < 12
        if front:
            if v == 2:
                b = bid.get((x, y), 0)
                c = hexc(BRICKS[(b * 7 + 3) % len(BRICKS)])
                if y == tops.get(b):
                    c = shade(c, 1.25)
                return c
            if v == 3:
                return '#e8a080'
            return '#3e3230' if v == 0 else '#8a5a48'
        # 3D faces: the right one darker, the bottom one darker still
        side = x >= 16 and y < 12 + (x - 16) // 2 + 1
        if v == 2:
            return '#7a2c1c' if side else '#5c2014'
        if v == 3:
            return '#9a4a34'
        return '#241a18'
    paint_sprite(lin + 0x60, 6, 16, f)


def barrel_tile(lin, body, light, dark, band):
    vals = sprite_vals(lin + 0x60, 6, 16)

    def base(x, y, v):
        k = 1.12 - 0.45 * (x / 23.0) - 0.15 * (y / 15.0)
        if v == 1:
            return shade(body, k)
        if v == 3:
            return shade(light, k)
        if v == 2:
            return shade(band, k)
        return dark
    paint_sprite(lin + 0x60, 6, 16, smooth_fn(vals, base))


def goal_tile(lin):
    def f(x, y, v):
        if v == 0:
            return '#6a4a10'
        t = abs(x - 8) / 8.0 + abs(y - 6) / 6.0
        return mix(hexc('#fff0a0'), hexc('#e0a020'), min(1, t))
    paint_sprite(lin + 0x60, 6, 16, f)


# ---------------------------------------------------------------------------
#  Man (seen from above): magenta = shirt, white = head, black = trousers/shadow, cyan = shoes
# ---------------------------------------------------------------------------
def person(x, y, v):
    if v == 2:
        return shade('#3a78d0', 1.1 - y * 0.03)
    if v == 3:
        return shade('#f0c890', 1.05 - y * 0.02)
    if v == 1:
        return '#c05030'
    return '#2a2430'


def head_helmet(lin, wb, rows):
    """Largest white blob of the top-down man picture (unmasked picture plane, wb bytes per row) = head -> hard hat"""
    W4 = wb * 4

    def val(x, y):
        return pix(lin + y * wb + x // 4, x & 3)
    seen = set()
    best = []
    for y in range(rows):
        for x in range(W4):
            if val(x, y) == 3 and (x, y) not in seen:
                comp = [(x, y)]
                seen.add((x, y))
                st = [(x, y)]
                while st:
                    cx, cy = st.pop()
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        nx, ny = cx + dx, cy + dy
                        if 0 <= nx < W4 and 0 <= ny < rows and (nx, ny) not in seen and val(nx, ny) == 3:
                            seen.add((nx, ny))
                            comp.append((nx, ny))
                            st.append((nx, ny))
                if len(comp) > len(best):
                    best = comp
    if not best:
        return
    xs = [p[0] for p in best]; ys = [p[1] for p in best]
    cx, cy = (min(xs) + max(xs)) / 2.0, (min(ys) + max(ys)) / 2.0
    r = max(1.0, max(max(xs) - min(xs), max(ys) - min(ys)) / 2.0)
    for x, y in best:
        a = lin + y * wb + x // 4
        old = list(OVER.get(a) or [hexc(person(0, 0, pix(a, q))) for q in range(4)])
        d = ((x - cx + r * 0.35) ** 2 + (y - cy + r * 0.35) ** 2) ** 0.5 / (r * 1.4)
        old[x & 3] = mix(hexc('#fff0a0'), hexc('#d09818'), min(1.0, d))
        OVER[a] = old


def level_sprites():
    tiles = [W(0x1787 + 2 * k) for k in range(6)]
    floor, wall, box, goal, boxgoal, flash = [DS + t for t in tiles]
    wall_tile(wall)
    barrel_tile(box, '#b0743c', '#e8b070', '#3a2210', '#8a5028')
    barrel_tile(boxgoal, '#58b050', '#c0f0a0', '#143818', '#2e8030')
    barrel_tile(flash, '#f0d040', '#fff8c0', '#604000', '#c09020')
    goal_tile(goal)
    # man: 4 standing poses, walking/pushing 4 directions x 4
    for k in range(4):
        paint_sprite(DS + W(0x9ca2 + 2 * k) + 0x60, 6, 16, person)
    for base in (0x9caa, 0x9cb2, 0x9cca, 0x9cd2):          # horizontal 32x16
        for k in range(4):
            paint_sprite(DS + W(base + 2 * k) + 0x80, 8, 16, person)
    for base in (0x9cba, 0x9cc2, 0x9cda, 0x9ce2):          # vertical 24x16
        for k in range(4):
            paint_sprite(DS + W(base + 2 * k) + 0x60, 6, 16, person)
    # head (largest white blob) -> yellow hard hat
    for k in range(4):
        head_helmet(DS + W(0x9ca2 + 2 * k) + 0x60, 6, 16)
    for base in (0x9caa, 0x9cb2, 0x9cca, 0x9cd2):
        for k in range(4):
            head_helmet(DS + W(base + 2 * k) + 0x80, 8, 16)
    for base in (0x9cba, 0x9cc2, 0x9cda, 0x9ce2):
        for k in range(4):
            head_helmet(DS + W(base + 2 * k) + 0x60, 6, 16)
    # box pushed horizontally (32x16, 5 pictures shifted 2 pixels each): shift the plain box picture's colors by the same amount
    bv = sprite_vals(box + 0x60, 6, 16)
    bm = sprite_vals(box, 6, 16)
    for k in range(5):
        a = DS + W(0x9cea + 2 * k)
        fv = sprite_vals(a + 0x80, 8, 16)
        sh = min(range(9), key=lambda d: sum(1 for y in range(16) for x in range(24)
                                              if bm[y][x] == 0 and fv[y][x + d] != bv[y][x]))

        def f(x, y, v, sh=sh):
            bx = x - sh
            if 0 <= bx < 24 and bv[y][bx] == v:
                return '#%02x%02x%02x' % tuple(OVER[box + 0x60 + y * 6 + bx // 4][bx & 3])
            return '#3a2210'
        paint_sprite(a + 0x80, 8, 16, f)


# ---------------------------------------------------------------------------
#  Status line (2CA1:00E6 62x9 + 2CA1:0314 18x9) and digit font (2CA1, 2x9)
#  Original text (moves: pushes: time:) on a light cream strip
# ---------------------------------------------------------------------------
BAR_TOP = '#6a5030'


def bar_bg(x, y):
    return mix(hexc('#fbf4e2'), hexc('#e2d2ae'), y / 8.0)


def status_bar():
    seg = 0x2CA1 * 16

    def f_at(ox):
        def f(x, y, v):
            if v == 0:
                return '#2e2016'
            if v == 2:
                return '#b06030'
            return bar_bg(x + ox, y)
        return f
    paint_sprite(seg + 0xE6, 62, 9, f_at(0))
    paint_sprite(seg + 0x314, 18, 9, f_at(248))
    # digits 0..9 (black text on white -> dark brown text on cream), ':' too
    for d in range(10):
        a = seg + W(8 + 2 * d, seg)
        paint_sprite(a, 2, 9, lambda x, y, v: '#2e2016' if v == 0 else bar_bg(x, y))
    paint_sprite(seg + 0x3B6, 2, 9, lambda x, y, v: '#2e2016' if v == 0 else bar_bg(x, y))


# ---------------------------------------------------------------------------
#  Man in the title and lobby, elevator doors, players' room highlight frame, number cells
# ---------------------------------------------------------------------------
def person_big(x, y, v):
    """Large man seen from the side/back (title, lobby, elevator): magenta shirt, white head and arms, black trousers"""
    if v == 2:
        return '#3a78d0'
    if v == 3:
        return '#f0c890'
    if v == 1:
        return '#c8946a'                                # cyan = skin shading (face, arms)
    return '#24202c'


HELMET = ['#f8d860', '#f0c030', '#d8a020']


def helmet(y, rows):
    """Hard hat: lighter at the top"""
    return mix(hexc('#fae070'), hexc('#d8a018'), y / max(1, rows - 1))


def with_hair(frame_rows, hair_rows):
    """Large man colors with a yellow hard hat: white pixels in the top hair_rows rows of a frame frame_rows rows high"""
    def f(x, y, v):
        if v == 3 and y % frame_rows < hair_rows:
            return helmet(y % frame_rows, hair_rows)
        return person_big(x, y, v)
    return f


def helmet_blob(lin, w, rows, buf=None, target=None):
    """In a picture laid out per row as M0[w] I0[w] M1[w] I1[w], turns the white blob (hard hat) connected to the topmost white pixel
    yellow.  Does not spread below rows rows.  With buf/target it works on file data (lin = position in the file)"""
    src = IMG if buf is None else buf
    tgt = OVER if target is None else target
    bpr = 4 * w
    W4 = 8 * w                                          # pixels per row (I0 + I1)

    def addr(x, y):
        half, xx = divmod(x, 4 * w)
        return lin + y * bpr + (2 * half + 1) * w + xx // 4, xx & 3

    def val(x, y):
        a, p = addr(x, y)
        return (src[a] >> (6 - 2 * p)) & 3
    top = None
    for y in range(rows):
        if any(val(x, y) == 3 for x in range(W4)):
            top = y
            break
    if top is None:
        return
    seen = set((x, top) for x in range(W4) if val(x, top) == 3)
    st = list(seen)
    while st:
        x, y = st.pop()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if 0 <= nx < W4 and top <= ny < top + rows and (nx, ny) not in seen and val(nx, ny) == 3:
                seen.add((nx, ny))
                st.append((nx, ny))
    ys = [y for x, y in seen]
    y0, y1 = min(ys), max(ys)
    for x, y in seen:
        a, p = addr(x, y)
        old = tgt.get(a) or [hexc(person_big(0, 0, (src[a] >> (6 - 2 * q)) & 3)) for q in range(4)]
        old = list(old)
        t = (y - y0) / max(1, y1 - y0)
        old[p] = mix(hexc('#fae070'), hexc('#d8a018'), t)
        tgt[a] = old


def helmet_ellipse(lin, w, top_rows=4, buf=None, target=None, max_rows=99):
    """Large man frame laid out per row as M0[w] I0[w] M1[w] I1[w]: the white pixel width of the top top_rows rows defines the
    round top (ellipse) of the hard hat, and only white pixels inside it turn yellow (white pixels of the face/neck below stay skin color)"""
    src = IMG if buf is None else buf
    tgt = OVER if target is None else target
    bpr = 4 * w
    W4 = 8 * w

    def addr(x, y):
        half, xx = divmod(x, 4 * w)
        return lin + y * bpr + (2 * half + 1) * w + xx // 4, xx & 3

    def val(x, y):
        a, p = addr(x, y)
        return (src[a] >> (6 - 2 * p)) & 3
    top = None
    for y in range(20):
        if any(val(x, y) == 3 for x in range(W4)):
            top = y
            break
    if top is None:
        return
    xs = [x for y in range(top, top + top_rows) for x in range(W4) if val(x, y) == 3]
    x0, x1 = min(xs), max(xs)
    cx = (x0 + x1) / 2.0
    rx = (x1 - x0) / 2.0 + 1.0
    ry = rx * 0.62                                      # CGA pixels are tall
    cy = top + ry
    for y in range(top, min(int(cy + ry) + 1, top + max_rows)):
        for x in range(W4):
            if val(x, y) != 3:
                continue
            if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 > 1.05 and y > cy:
                continue
            a, p = addr(x, y)
            old = list(tgt.get(a) or [hexc(person_big(0, 0, (src[a] >> (6 - 2 * q)) & 3)) for q in range(4)])
            old[p] = mix(hexc('#fae070'), hexc('#d8a018'), (y - top) / max(1.0, 2 * ry))
            tgt[a] = old


def face_lips(lin, w, face_rows, buf=None, target=None):
    """Magenta pixels inside a front-facing face (face_rows rows from the topmost white pixel) are lips, not shirt"""
    src = IMG if buf is None else buf
    tgt = OVER if target is None else target
    bpr = 4 * w

    def addr(x, y):
        half, xx = divmod(x, 4 * w)
        return lin + y * bpr + (2 * half + 1) * w + xx // 4, xx & 3
    top = None
    for y in range(20):
        for x in range(8 * w):
            a, p = addr(x, y)
            if (src[a] >> (6 - 2 * p)) & 3 == 3:
                top = y
                break
        if top is not None:
            break
    if top is None:
        return
    for y in range(top, top + face_rows):
        for x in range(8 * w):
            a, p = addr(x, y)
            if (src[a] >> (6 - 2 * p)) & 3 == 2:
                old = list(tgt.get(a) or [hexc(person_big(0, 0, (src[a] >> (6 - 2 * q)) & 3)) for q in range(4)])
                old[p] = hexc('#b8705a')
                tgt[a] = old


def paint_range(lin, n, fn, wb=4):
    """Treats n bytes from lin as a picture wb bytes wide and applies fn(x, y, v)"""
    rows = (n + wb - 1) // wb
    for y in range(rows):
        for bx in range(wb):
            a = lin + y * wb + bx
            if a < lin + n:
                OVER[a] = [hexc(fn(bx * 4 + p, y, pix(a, p))) for p in range(4)]


def people_and_things():
    # title man (DS:D3C0..DC58, 4 bytes x 25 rows, mask + 0x64)
    # the top of the head is at row 0~2 depending on the frame (mask 100 + picture 100 bytes): 3 rows from the topmost white pixel row are the hard hat
    for fa in range(DS + 0xD3C0, DS + 0xDC58, 200):
        vals = sprite_vals(fa + 100, 4, 25)
        top = next((y for y in range(25) if 3 in vals[y]), 0)
        paint_range(fa, 100, person_big, 4)
        paint_range(fa + 100, 100, lambda x, y, v, top=top: helmet(y - top, 3) if v == 3 and top <= y < top + 3
                    else person_big(x, y, v), 4)
    # lobby man (2703, per row M0 I0 M1 I1 of 6 bytes each = 24 bytes)
    seg = 0x2703 * 16
    paint_range(seg + 0x30, 0x2790 - 0x30, person_big, 24)
    paint_range(seg + 0x3DC0, 0x59E0 - 0x3DC0, person_big, 24)
    # back view ([2] standing 0x30, [0] choosing a door 0x5D0): the whole white head blob is the hard hat
    for f in (0x30, 0x5D0):
        helmet_blob(seg + f, 6, 12)
    # side view (turning, walking): only the top 5 rows (white pixels below that are the face)
    for f in (0xB70, 0x1110, 0x16B0, 0x1C50, 0x21F0, 0x3DC0, 0x4360, 0x4900, 0x4EA0, 0x5440):
        helmet_ellipse(seg + f, 6, 4, max_rows=5)
    # elevator doors (2703:2790..3DC0, five pictures of 16 bytes x 71 rows)

    def door(x, y, v):
        # door leaves are steel, the inside of an open door (magenta/black check) is the same wood color as the elevator's inner wall
        if v == 1:
            return mix(hexc('#c8d0d8'), hexc('#98a2ac'), (x % 32) / 31.0)
        return {0: '#4a2e1e', 3: '#e8ecf0', 2: '#6a3e28'}[v]
    paint_range(seg + 0x2790, 0x3DC0 - 0x2790, door, 16)
    # elevator (180C): pressed button pictures (0x4A..0xA50), large man (..0xEE00), floor digits (0xEE00..)
    seg1 = 0x180C * 16
    paint_range(seg1 + 0x4A, 0xA50 - 0x4A, person_big, 4)
    if 0: paint_range(seg1 + 0x4A, 0xA50 - 0x4A, lambda x, y, v: {2: '#f8d878', 0: '#20242a', 3: '#fffaf0',
                                                           1: '#c8ced4'}[v], 4)
    paint_range(seg1 + 0xA50, 0xEE00 - 0xA50, person_big, 4)
    # elevator man hard hat: standing upper body (180C:0040, 40 bytes per row), 7 arm-reaching upper bodies (60 bytes per row)
    helmet_blob(seg1 + 0x40, 10, 40)
    for k in range(7):
        helmet_blob(seg1 + W(2 * k, seg1), 15, 40)
    paint_range(seg1 + 0xEE00, 0xEF70 - 0xEE00, lambda x, y, v: {2: '#d04040', 0: '#20242a', 3: '#fffaf0',
                                                                1: '#c8ced4'}[v], 3)
    # players' room highlight frame (2CEC:0240, 12 bytes x 48 rows): gold rim
    seg4 = 0x2CEC * 16
    paint_range(seg4 + 0x240, 12 * 48, lambda x, y, v: {2: '#d8a848', 1: '#b8d8f0',
                                                       0: '#1c2028', 3: '#fffaf0'}[v], 12)
    # resume menu text pictures "Single" (2CEC:00FC, 18x8) / "Tournament" (2CEC:018C, 20x9):
    # cream text on the same navy background as the menu board
    board = {2: '#22304a', 1: '#22304a', 0: '#f2e6c4', 3: '#f2e6c4'}
    paint_range(seg4 + 0xFC, 18 * 8, lambda x, y, v: board[v], 18)
    paint_range(seg4 + 0x18C, 20 * 9, lambda x, y, v: board[v], 20)
    paint_range(seg4 + 0x480, 4, lambda x, y, v: {2: '#2a2018', 0: '#2a2018', 1: '#f4ecd6', 3: '#f4ecd6'}[v], 2)
    paint_range(seg4 + 0x484, 4, lambda x, y, v: '#f4ecd6', 2)
    # menu arrow cell (2CEC:064C, 2x9, magenta) -> gold, white cell (063A) -> cream
    paint_range(seg4 + 0x64C, 18, lambda x, y, v: {2: '#f0b040', 0: '#1c2028', 1: '#f0b040', 3: '#fffaf0'}[v], 2)
    paint_range(seg4 + 0x63A, 18, lambda x, y, v: {3: '#e8e0cc', 0: '#1c2028', 1: '#e8e0cc', 2: '#e8e0cc'}[v], 2)
    # chosen digits (table 2CA1:0490: magenta background) -> gold background
    seg3 = 0x2CA1 * 16
    for d in range(10):
        a = seg3 + W(0x490 + 2 * d, seg3)
        if a + 18 <= seg3 + 0x4B0:
            paint_range(a, 18, lambda x, y, v: {2: '#f0b040', 0: '#2e2016', 3: '#fffaf0', 1: '#f0b040'}[v], 2)
    paint_range(seg3 + 0x20, 18, lambda x, y, v: {2: '#f0b040', 0: '#2e2016', 3: '#fffaf0', 1: '#f0b040'}[v], 2)


def colors_for_bytes(lin0, buf, cols):
    out = []
    for k, b in enumerate(buf):
        o = OVER.get(lin0 + k)
        if o:
            out += o
        else:
            out += [cols[(b >> 6) & 3], cols[(b >> 4) & 3], cols[(b >> 2) & 3], cols[b & 3]]
    im = Image.new('RGB', (4, len(buf)))
    im.putdata(out)
    return im


def exe_assets():
    OVER.clear()
    people_and_things()
    level_sprites()
    status_bar()
    out = []
    base = [hexc(c) for c in DEFAULT]
    for seg, start, end in REGIONS:
        off = seg * 16 + start
        buf = IMG[off:seg * 16 + end]
        out.append(('I', 'exe%04x' % seg, off, colors_for_bytes(off, buf, base), len(buf)))
    return out


FOVER = {}                              # file name -> {offset: [four pixel RGB]}


def paint_bitmap(target, off, buf, wb, rows, rules):
    """Paints the wb x rows picture starting at off in byte string buf by art.Canvas rules into target"""
    vals = []
    for y in range(rows):
        vals += art.pixels(buf[off + y * wb:off + (y + 1) * wb])
    cv = art.Canvas(vals, wb * 4, rows)
    cv.apply(rules)
    for y in range(rows):
        for bx in range(wb):
            target[off + y * wb + bx] = [cv.c[y * wb * 4 + bx * 4 + p] for p in range(4)]


def icon_dat():
    import scenes
    buf = open(os.path.join(ROOT, 'ICON_DAT'), 'rb').read()
    t = FOVER.setdefault('icon_dat', {})
    base = {1: '#8a9cb8', 2: '#8a9cb8', 3: '#c8d4e4', 0: '#1c2028'}      # edge shadow check = background
    # highlighted icons: order F H G E D C B A, card color bright orange
    for k, name in enumerate('FHGEDCBA'):
        rules = [('map', (0, 0, 55, 65), base)] + scenes.icon_rules(0, 0, name, scenes.ICON_CARD_HI)
        paint_bitmap(t, 0x59C + k * 0x39C, buf, 14, 66, rules)
    # dialog box board (14x66)
    paint_bitmap(t, 0, buf, 14, 66, [('map', (0, 0, 55, 65), {2: scenes.ICON_CARD, 1: '#e8dcc4', 3: '#fffaf0',
                                                              0: '#1c2028'})])
    # vertical buttons OK (16x24) / CANCEL (16x40): the chosen one orange, the other cream
    for off, rows, hi in [(0x39C, 24, True), (0x3FC, 24, False), (0x45C, 40, True), (0x4FC, 40, False)]:
        bg = '#f0a030' if hi else '#e8dcc4'
        paint_bitmap(t, off, buf, 4, rows, [('map', (0, 0, 15, rows - 1), {2: bg, 1: '#e8dcc4', 3: '#fffaf0',
                                                                          0: '#1c2028'})])


def lobby_dat():
    """Lobby man walking frames (lobby_dat, read to 58CC and drawn with 4BA5): large man colors"""
    buf = open(os.path.join(ROOT, 'LOBBY_DA'), 'rb').read()
    t = FOVER.setdefault('lobby_dat', {})
    for k in range(len(buf)):
        y, x4 = divmod(k, 24)
        t[k] = [hexc(person_big(x4 * 4 + p, y, (buf[k] >> (6 - 2 * p)) & 3)) for p in range(4)]
    # back view boarding the elevator (1C20..2D00): the whole white blob; front view getting off: only the top 3 rows
    for f in (0x1C20, 0x21C0, 0x2760, 0x2D00):
        helmet_blob(f, 6, 12, buf, t)
    for f in (0x0, 0x5A0, 0xB40, 0x10E0, 0x1680):
        helmet_ellipse(f, 6, 3, buf, t, max_rows=3)
        face_lips(f, 6, 11, buf, t)


def file_assets():
    out = []
    FOVER.clear()
    icon_dat()
    lobby_dat()
    base = [hexc(c) for c in DEFAULT]
    for name, disk in [('icon_dat', 'ICON_DAT'), ('lobby_dat', 'LOBBY_DA')]:
        fn = os.path.join(ROOT, disk)
        if os.path.exists(fn):
            buf = open(fn, 'rb').read()
            over = FOVER.get(name, {})
            cols = []
            for k, b in enumerate(buf):
                o = over.get(k)
                cols += o if o else [base[(b >> 6) & 3], base[(b >> 4) & 3], base[(b >> 2) & 3], base[b & 3]]
            im = Image.new('RGB', (4, len(buf)))
            im.putdata([hexc(c) for c in cols])
            out.append(('F', name, 0, im, len(buf)))
    return out


# ---------------------------------------------------------------------------
#  Scene themes: four colors for uncolored pixels; level scenes get two 16x12 floor patterns (inside/outside)
# ---------------------------------------------------------------------------
def floor_tex():
    random.seed(7)
    out = []
    for y in range(12):
        for x in range(16):
            c = hexc('#5e6672')
            if y == 0 or x == 0:
                c = hexc('#6e7784')
            if y == 11 or x == 15:
                c = hexc('#4a515c')
            k = random.uniform(0.94, 1.05)
            out.append(tuple(min(255, int(v * k)) for v in c))
    return out


def outside_tex():
    out = []
    for y in range(12):
        for x in range(16):
            c = hexc('#121826')
            if (x + y * 3) % 16 == 0:
                c = hexc('#1a2234')
            out.append(c)
    return out


THEMES = {
    # lobby: the original paints the closed elevator doors directly with a value (cyan) -> steel door color
    'lobby': [hexc(c) for c in ['#40484f', '#aab3bc', '#6a3e28', '#e8ecf0']],
    'elev': [hexc(c) for c in ['#20242a', '#b0b8c0', '#6a3e28', '#e8ecf0']],
    'level': [hexc(c) for c in ['#101018', '#5e6672', '#d860b8', '#f4f0e8']] + floor_tex() + outside_tex(),
}
