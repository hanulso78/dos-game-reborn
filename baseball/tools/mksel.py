# -*- coding: utf-8 -*-
"""256-color pictures for the SELECT (team selection) screens: title, neighborhood buildings, face photos (called by mkvga.py)

   Source pictures are sel/<kind>_<SI>.png (CGA values) extracted by tools/selimgs.py with the emulator, plus .mask (pixels that picture wrote).
   Returns: [(kind 2=RLE/3=face, DS>>8, SI, x0, y0, w, h, pixels)]
"""
import os, sys, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from art import h2, fbm, dist_map, edge_light, dith
from pal import PS as P
import comps
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SEL = os.path.join(HERE, '..', 'sel')


def load(name):
    im = Image.open(os.path.join(SEL, name + '.png'))
    px = im.load()
    a = [[px[x, y] for x in range(320)] for y in range(200)]
    m = open(os.path.join(SEL, name + '.mask'), 'rb').read()
    mask = [[m[y * 320 + x] for x in range(320)] for y in range(200)]
    return a, mask


def bbox(mask):
    ys = [y for y in range(200) if any(mask[y])]
    xs = [x for x in range(320) if any(mask[y][x] for y in ys)]
    return min(xs), min(ys), max(xs), max(ys)


# ---------------------------------------------------------------------------- title
def title_art(a, mask):
    out = [[0] * 320 for _ in range(200)]
    m = {v: [[1 if a[y][x] == v else 0 for x in range(320)] for y in range(200)] for v in (1, 2, 3)}
    # top/bottom of each letter blob (basis of the vertical gradient)
    span = {}
    for v in (1, 2, 3):
        for vv, pts, bb in comps.components(m[v], (1,)):
            for x, y in pts:
                span[(x, y)] = bb
    for y in range(200):
        for x in range(320):
            v = a[y][x]
            if v == 0:
                # night sky + soft glow behind the logo + stars
                t = y / 200.0
                glow = max(0.0, 1.0 - math.hypot((x - 160) / 170.0, (y - 120) / 90.0))
                k = 1.5 + t * 3 + glow * 4
                c = P.idx('night', dith(k, x, y))
                if h2(x, y, 71) < 0.004 and y < 150:
                    c = P.idx('white', 3 + h2(x, y, 72) * 3)
            else:
                bb = span.get((x, y), (x, y, x, y))
                t = (y - bb[1]) / max(1.0, bb[3] - bb[1])
                el = edge_light(m[v], x, y, 320, 200)
                if v == 1:          # BASEBALL face, EPYX, (c) : gold
                    c = P.idx('gold', 10.5 - t * 7 + el * 1.5 + (1 if (x + y) % 11 == 0 and t < 0.3 else 0))
                elif v == 2:        # Street Sports : ruby
                    c = P.idx('ruby', 8 - t * 5 + el * 2)
                else:               # 3-D side faces
                    c = P.idx('bronze', 5 - t * 3 + el)
            out[y][x] = c
    # credits: only on CGA black pixels (original screen layout unchanged) - BIOS 8x8 font, silver
    font = open(os.path.join(HERE, '..', 'ROMFONT.BIN'), 'rb').read()
    text = 'VGA REMASTER BY IN-HAK MIN'
    tx, ty = (320 - len(text) * 8) // 2, 173
    for n, ch in enumerate(text):
        for yy in range(8):
            row = font[ord(ch) * 8 + yy]
            for xx in range(8):
                x, y = tx + n * 8 + xx, ty + yy
                if row >> (7 - xx) & 1 and a[y][x] == 0:
                    out[y][x] = P.idx('silver', 7 - yy * 0.6)
    return out


# ---------------------------------------------------------------------------- neighborhood buildings (drawn in two parts behind the title)
def street_art(a, mask):
    out = [[0] * 320 for _ in range(200)]
    comp_of = {}
    info = {}
    for v, pts, bb in comps.components(a, (0, 1, 2, 3)):
        cid = len(info)
        info[cid] = (v, len(pts), bb)
        for x, y in pts:
            comp_of[(x, y)] = cid
    def cinfo(x, y):
        return info[comp_of[(x, y)]]
    def is_brick(x, y):
        if not (0 <= x < 320 and 0 <= y < 200) or a[y][x] != 3:
            return False
        v, n, bb = cinfo(x, y)
        return n <= 40 and bb[3] - bb[1] <= 4 and bb[2] - bb[0] <= 12
    for y in range(200):
        for x in range(320):
            if not mask[y][x]:
                continue
            v = a[y][x]
            cv, n, bb = cinfo(x, y)
            if v == 3:
                if is_brick(x, y):
                    cid = comp_of[(x, y)]
                    k = 5 + (h2(cid, 0, 81) - 0.5) * 5 + (fbm(x / 3.0, y / 2.0, 82) - 0.5) * 2
                    if y == bb[1]:
                        k += 1.5
                    elif y == bb[3]:
                        k -= 1.5
                    c = P.idx('brick', k)
                else:
                    el = edge_light([[1 if a[yy][xx] == 3 else 0 for xx in range(max(0, x - 1), min(320, x + 2))]
                                     for yy in range(max(0, y - 1), min(200, y + 2))], 1 if x > 0 else 0, 1 if y > 0 else 0,
                                    min(320, x + 2) - max(0, x - 1), min(200, y + 2) - max(0, y - 1))
                    grain = (fbm(x / 1.2, y / 7.0, 83) - 0.5) * 3
                    c = P.idx('wood', 6 + el * 2 + grain)
            elif v == 0:
                horiz = is_brick(x - 1, y) and is_brick(x + 1, y)
                vert = is_brick(x, y - 1) and is_brick(x, y + 1)
                around = sum(1 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)) if is_brick(x + dx, y + dy))
                if horiz or vert or around >= 2:
                    c = P.idx('mortar', 1 + h2(x, y, 84) * 2)
                elif y >= 184:                                                   # sidewalk
                    c = P.idx('asphalt', 1 + h2(x, y, 87) * 2 + (1 if (x // 16 + (y // 8)) % 2 == 0 else 0))
                elif y >= 70 and n <= 300 and (bb[3] - bb[1]) < 36:              # kids' clothes/hair
                    sh = ('denim', 'shirt', 'hair0', 'denim')[int(h2(comp_of[(x, y)], 0, 88) * 4)]
                    c = P.idx(sh, 2 + (1 if (x + y) % 4 == 0 else 0))
                elif n >= 60 and (bb[2] - bb[0]) >= 8 and (bb[3] - bb[1]) >= 5:
                    # glass: sky reflection at the top, diagonal light streaks
                    t = (y - bb[1]) / max(1.0, bb[3] - bb[1])
                    k = 4 - t * 3.5
                    if ((x - bb[0]) + (y - bb[1]) * 2) % 17 < 2:
                        k += 3
                    c = P.idx('glass', k)
                else:
                    c = P.idx('shade', 1)
            elif v == 2:
                if y >= 70 and n <= 400 and bb[3] - bb[1] < 36:                 # kids' faces/arms (railings are long)
                    sk = ('skin0', 'skin1', 'skin2', 'skin3')[int(h2(comp_of[(x, y)], 0, 86) * 4)]
                    el = edge_light([[1 if (0 <= xx < 320 and 0 <= yy < 200 and a[yy][xx] == 2) else 0
                                      for xx in range(x - 1, x + 2)] for yy in range(y - 1, y + 2)], 1, 1, 3, 3)
                    c = P.idx(sk, 2 + el)
                else:
                    el = edge_light([[1 if (0 <= xx < 320 and 0 <= yy < 200 and a[yy][xx] == 2) else 0
                                      for xx in range(x - 1, x + 2)] for yy in range(y - 1, y + 2)], 1, 1, 3, 3)
                    c = P.idx('paint', 5 + el * 2.5 - (y % 200) / 200.0)
            else:
                el = edge_light([[1 if (0 <= xx < 320 and 0 <= yy < 200 and a[yy][xx] == 1) else 0
                                  for xx in range(x - 1, x + 2)] for yy in range(y - 1, y + 2)], 1, 1, 3, 3)
                c = P.idx('green', 5 + el * 2.5 + (h2(x, y, 85) - 0.5) * 1.5)
            out[y][x] = c
    return out


# ---------------------------------------------------------------------------- face photos (92x70, top left of screen)
# DS 0392 holds the 16 kids (in SI order), 09e2 holds stadium previews/computer/coin/host kid
FACE_SKIN = {}
for _i, _s in enumerate(['skin0', 'skin1', 'skin1', 'skin2', 'skin0', 'skin0', 'skin2', 'skin3',
                         'skin1', 'skin0', 'skin0', 'skin1', 'skin1', 'skin2', 'skin0', 'skin2']):
    FACE_SKIN[_i] = _s


def face_art(a, mask, kind, skin='skin0'):
    x0, y0, x1, y1 = bbox(mask)
    w, h = x1 - x0 + 1, y1 - y0 + 1
    sub = [[a[y0 + y][x0 + x] for x in range(w)] for y in range(h)]
    out = [[0] * w for _ in range(h)]
    # frame: from the outer border inward until the first different color ends (5 pixels in)
    border = [[1 if min(x, y, w - 1 - x, h - 1 - y) <= 7 else 0 for x in range(w)] for y in range(h)]
    # backdrop: components touching the edge just inside the frame (6 pixels)
    bgc = set()
    cs = comps.components(sub, (0, 1, 2, 3))
    cid = {}
    for n, (v, pts, bb) in enumerate(cs):
        for x, y in pts:
            cid[(x, y)] = n
        if kind == 'kid' and v in (1, 3) and any(min(x, y, w - 1 - x, h - 1 - y) == 8 for x, y in pts) and len(pts) > 120:
            bgc.add(n)
    masks = {v: [[1 if sub[y][x] == v else 0 for x in range(w)] for y in range(h)] for v in range(4)}
    dskin = dist_map(masks[2], w, h, 6)
    # small blobs inside the face: if most of the perimeter is skin, black = eyes/eyebrows/nostrils, brown = teeth
    feature = {}
    for n, (v, pts, bb) in enumerate(cs):
        if v not in (0, 3) or len(pts) > 24:
            continue
        ps = set(pts)
        rim = [(x + dx, y + dy) for x, y in pts for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
               if (x + dx, y + dy) not in ps and 0 <= x + dx < w and 0 <= y + dy < h]
        if rim and sum(1 for x, y in rim if sub[y][x] == 2) >= len(rim) * 0.7:
            feature[n] = ('eye' if v == 0 else 'teeth', bb)
    for y in range(h):
        for x in range(w):
            v = sub[y][x]
            el = edge_light(masks[v], x, y, w, h)
            if kind != 'anim' and border[y][x] and kind != 'coin':
                d = min(x, y, w - 1 - x, h - 1 - y)
                if d <= 3:          # gold frame (left/top lighter)
                    c = P.idx('brass', {0: 5, 1: 7, 2: 4, 3: 2}[d] + (1 if (x < 5 or y < 5) else -1))
                else:               # inner black mat: thin gold line at the inner edge
                    c = P.idx('brass', 3) if d == 7 and (x + y) % 2 == 0 and False else P.idx('shade', 1 + (d == 4))
            elif kind == 'kid':
                n = cid[(x, y)]
                if n in bgc:            # photo studio backdrop: soft light, bright center, dark edges
                    r = math.hypot((x - w * 0.45) / (w * 0.6), (y - h * 0.35) / (h * 0.7))
                    c = P.idx('bgA' if v == 1 else 'bgB', dith(5.2 - r * 3.2, x, y))
                elif v == 2:
                    k = 1 + min(dskin[y][x], 4) * 0.45 + el * 0.8 - (x / float(w)) * 0.8
                    c = P.idx(skin, k)
                elif n in feature:
                    kindf, bb = feature[n]
                    if kindf == 'teeth':
                        c = P.idx('white', 5 - (y - bb[1]))                   # teeth: lighter at the top
                    elif (x, y) == (bb[0] + (bb[2] - bb[0]) // 2, bb[1]) and bb[2] - bb[0] >= 2 and bb[1] < h * 0.5:
                        c = P.idx('white', 5)                                 # eye glint
                    else:
                        c = P.idx('hair1', 0)                                 # pupils/eyebrows: dark brown
                elif v == 0:
                    if y < h * 0.55:
                        c = P.idx('hair0', 1 + el + (h2(x, y // 2, 92) < 0.3))
                    else:
                        c = P.idx('shade', 2 + el)
                elif v == 3:
                    c = P.idx('hair2' if y < h * 0.6 else 'wood', 1.5 + el + (h2(x, y // 2, 93) < 0.3)) if y < h * 0.6 else P.idx('shirt', 3 + el * 1.5)
                else:
                    if y < h * 0.55:
                        c = P.idx('glass', 5 + el)                    # green sunglasses -> mirrored lenses
                    else:
                        c = P.idx('green', 5 + el * 2)
            elif kind == 'field1' or kind == 'field2':
                if v == 1:
                    c = P.idx('grass', 4 + (fbm(x / 5.0, y / 4.0, 94) - 0.5) * 4) if kind == 'field1' else P.idx('asphalt', 2 + h2(x, y, 95) * 2)
                elif v == 2:
                    c = P.idx('dirt', 3 + el) if kind == 'field1' else P.idx('shirt', 4)
                elif v == 3:
                    c = P.idx('white', 5)
                else:
                    c = P.idx('asphalt', 1 + h2(x, y, 96) * 2) if kind == 'field2' else P.idx('shade', 1)
            elif kind == 'computer':
                if v == 1:
                    c = P.idx('bgA', 5 - y / float(h) * 3)
                elif v == 3:
                    c = P.idx('silver', 5 + el * 2)
                elif v == 0:
                    t = (y - 10) / 40.0
                    c = P.idx('glass', 2 + t * 2 + (2 if (x + y) % 13 == 0 else 0))
                else:
                    c = P.idx('silver', 2)
            elif kind == 'coin':
                cx, cy = w / 2.0, h / 2.0
                r = math.hypot((x - cx) / (w / 2.0), (y - cy) / (h / 2.0))
                if v == 0:
                    c = P.idx('night', 1)
                elif v == 3:
                    c = P.idx('silver', 6 - r * 3 + el * 1.5 - (x - cx) / w)
                else:
                    c = P.idx('silver', 2 + el)
            else:                   # host kid animation (anim)
                if v == 2:
                    c = P.idx(skin, 1 + min(dskin[y][x], 4) * 0.45 + el * 0.8)
                elif v == 3:
                    c = P.idx('hair2', 1.5 + el) if y < h * 0.3 else P.idx('shirt', 3 + el * 1.5 + ((y % 4) == 0))
                elif v == 1:
                    c = P.idx('denim', 3 + el * 1.5)
                else:
                    c = P.idx('night', 0)
            out[y][x] = c
    return x0, y0, w, h, out


def faces():
    lines = [l.split() for l in open(os.path.join(HERE, '_selimgs.txt')) if l.startswith('face')]
    kids = sorted(int(l[1], 16) for l in lines if l[3] == '0392')
    res = []
    for l in lines:
        si, ds = int(l[1], 16), int(l[3], 16)
        name = 'face_%04x' % si
        a, mask = load(name)
        if ds == 0x0392:
            kind, skin = 'kid', FACE_SKIN[kids.index(si)]
        else:
            kind = {0x002e: 'field1', 0x067c: 'field2', 0x1318: 'computer', 0x1966: 'coin', 0x1fb4: 'coin'}.get(si, None)
            skin = 'skin0'
            if kind is None:
                x0, y0, x1, y1 = bbox(mask)
                # photo with a border = kid (a few in 09e2), otherwise host kid animation
                kind = 'kid' if a[y0 + 2][x0 + 2] != 0 else 'anim'
        x0, y0, w, h, px = face_art(a, mask, kind, skin)
        res.append((3, ds >> 8, si, x0, y0, w, h, px))
    return res


def sel_arts():
    res = []
    a, mask = load('rle_8492')
    t = title_art(a, mask)
    res.append((2, 0x09, 0x8492, 0, 0, 320, 200, t))
    for name, si in (('rle_c132', 0xc132), ('rle_9f92', 0x9f92)):
        a, mask = load(name)
        x0, y0, x1, y1 = bbox(mask)
        s = street_art(a, mask)
        res.append((2, 0x09, si, 0, y0, 320, y1 - y0 + 1, [row[:] for row in s[y0:y1 + 1]]))
    res += faces()
    return res


if __name__ == '__main__':
    arts = sel_arts()
    flat = P.flat()
    W = Image.new('P', (320 * 2, 200 * 2))
    W.putpalette(flat)
    for n, (kind, f, si, x0, y0, w, h, px) in enumerate(arts[:3]):
        im = Image.new('P', (w, h))
        im.putdata(sum(px, []))
        W.paste(im, ((n % 2) * 320 + x0, (n // 2) * 200 + y0))
    W.convert('RGB').resize((1280, 800), Image.NEAREST).save(os.path.join(HERE, '..', '_vga_sel.png'))
    fs = arts[3:]
    W = Image.new('P', (96 * 10, 74 * 4))
    W.putpalette(flat)
    for n, (kind, f, si, x0, y0, w, h, px) in enumerate(fs):
        im = Image.new('P', (w, h))
        im.putdata(sum(px, []))
        W.paste(im, ((n % 10) * 96, (n // 10) * 74))
    W.convert('RGB').resize((W.width * 2, W.height * 2), Image.NEAREST).save(os.path.join(HERE, '..', '_vga_faces.png'))
    print(len(arts), 'arts')
