# -*- coding: utf-8 -*-
"""Repaints the original CGA pictures (4 colors) in 256 colors.

   python tools/vgaart.py           -> TTVGA.DAT + tools/_vga_*.png (previews)

   Method: CGA pictures have only four colors, so shading is done by 'sprinkling dots (dither)'.  So first,
   for each pixel, look at the surroundings (Gaussian) to get how much each of the four colors covers (0..1),
   giving a smoothed brightness, then paint by carrying that brightness into each picture's 'what in which color' rules.
   Edges are pulled back toward the original color so they do not smear.
"""
import os, sys, math, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pal, pics

ROOT = pics.ROOT
W, H = 320, 200


# ---- coverage ratios (undoing dither) ---------------------------------------------------------
def coverage(px, sigma=1.25):
    """coverage ratio of the four colors per pixel (Gaussian blurred)"""
    n = int(sigma * 2.5) + 1
    ker = [math.exp(-(k * k) / (2.0 * sigma * sigma)) for k in range(-n, n + 1)]
    s = sum(ker)
    ker = [k / s for k in ker]
    planes = []
    for c in range(4):
        a = [1.0 if v == c else 0.0 for v in px]
        b = [0.0] * (W * H)
        for y in range(H):
            row = a[y * W:(y + 1) * W]
            for x in range(W):
                t = 0.0
                for k in range(-n, n + 1):
                    xx = x + k
                    if xx < 0:
                        xx = 0
                    elif xx >= W:
                        xx = W - 1
                    t += row[xx] * ker[k + n]
                b[y * W + x] = t
        d = [0.0] * (W * H)
        for x in range(W):
            col = [b[y * W + x] for y in range(H)]
            for y in range(H):
                t = 0.0
                for k in range(-n, n + 1):
                    yy = y + k
                    if yy < 0:
                        yy = 0
                    elif yy >= H:
                        yy = H - 1
                    t += col[yy] * ker[k + n]
                d[y * W + x] = t
        planes.append(d)
    return planes


def blur_plane(a, sigma):
    """blur one layer (0..1) widely with a Gaussian"""
    n = int(sigma * 2.5) + 1
    ker = [math.exp(-(k * k) / (2.0 * sigma * sigma)) for k in range(-n, n + 1)]
    t = sum(ker)
    ker = [k / t for k in ker]
    b = [0.0] * (W * H)
    for y in range(H):
        row = a[y * W:(y + 1) * W]
        base = y * W
        for x in range(W):
            v = 0.0
            for k in range(-n, n + 1):
                xx = x + k
                v += row[0 if xx < 0 else W - 1 if xx >= W else xx] * ker[k + n]
            b[base + x] = v
    d = [0.0] * (W * H)
    for x in range(W):
        col = [b[y * W + x] for y in range(H)]
        for y in range(H):
            v = 0.0
            for k in range(-n, n + 1):
                yy = y + k
                v += col[0 if yy < 0 else H - 1 if yy >= H else yy] * ker[k + n]
            d[y * W + x] = v
    return d


# ---- color pickers ------------------------------------------------------------------
def solid(name, t):
    c = pal.ramp_color(name, t)
    return lambda x, y, f=None: c


def vgrad(name, t0, t1, y0=0, y1=H):
    def f(x, y, cov=None):
        u = min(1.0, max(0.0, (y - y0) / float(y1 - y0)))
        return pal.ramp_color(name, t0 + (t1 - t0) * u)
    return f


def vmix(a, b, y0, y1):
    """a above, b below (smooth transition across y0..y1)"""
    def f(x, y, cov=None):
        u = min(1.0, max(0.0, (y - y0) / float(y1 - y0)))
        u = u * u * (3 - 2 * u)
        ca, cb = a(x, y, cov), b(x, y, cov)
        return tuple(ca[k] + (cb[k] - ca[k]) * u for k in range(3))
    return f


def dmix(dark, light, lo=0.05, hi=0.16, ink=0):
    """dark if color ink is plentiful in the wide surroundings, light if scarce.
       Separates sky from foliage in pictures where the same CGA color is both - looking only at the immediate neighbours,
       light dots between leaves leak into sky, so the widely blurred field (cov[4..7]) decides"""
    def f(x, y, cov=None):
        d = 0.0 if cov is None else cov[4 + ink]
        u = min(1.0, max(0.0, (d - lo) / (hi - lo)))
        u = u * u * (3 - 2 * u)
        ca, cb = light(x, y, cov), dark(x, y, cov)
        return tuple(ca[k] + (cb[k] - ca[k]) * u for k in range(3))
    return f


def rect(inner, outer, x0, y0, x1, y1):
    """inner inside the rectangle, outer outside"""
    def f(x, y, cov=None):
        return inner(x, y, cov) if x0 <= x < x1 and y0 <= y < y1 else outer(x, y, cov)
    return f


# ramps have only 12 steps, so wide gradients band.  Jittering the value slightly per pixel
# so two neighbouring colors mix (ordered dither) makes it look smooth to the eye.
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


# ---- repainting -----------------------------------------------------------------
def sharpness(px):
    """per pixel 'how much to keep its own color' (0 dot pattern -> 1 crisp boundary).
       Decided by how many of the eight neighbours have the same color: dot sprinkling (dither) has few,
       boundaries between areas and wide solid areas have many."""
    out = [0.0] * (W * H)
    for y in range(H):
        for x in range(W):
            i = y * W + x
            v = px[i]
            n = 0
            for dy in (-1, 0, 1):
                yy = min(H - 1, max(0, y + dy))
                for dx in (-1, 0, 1):
                    if dx == 0 and dy == 0:
                        continue
                    xx = min(W - 1, max(0, x + dx))
                    if px[yy * W + xx] == v:
                        n += 1
            out[i] = min(1.0, max(0.0, (n - 3) / 3.0))
    return out


def recolor(px, recipe, sharp=0.45, sigma=1.25, post=None, dither=16.0):
    """recipe: color index 0..3 -> color picker.  post(x, y, original color index, rgb) for touch-ups.
       Result: array of palette indices"""
    cov = coverage(px, sigma)
    wide = [blur_plane([1.0 if v == c else 0.0 for v in px], 3.5) for c in range(4)]  # coverage seen widely
    out = bytearray(W * H)
    cache = {}
    for y in range(H):
        for x in range(W):
            i = y * W + x
            f = [cov[c][i] for c in range(4)]
            cv = f + [wide[0][i], wide[1][i], wide[2][i], wide[3][i]]
            own = px[i]
            f[own] += sharp                      # pull toward its own color to sharpen edges
            s = sum(f)
            r = g = b = 0.0
            for c in range(4):
                if f[c] <= 0.0005:
                    continue
                cc = recipe[c](x, y, cv)
                w = f[c] / s
                r += cc[0] * w
                g += cc[1] * w
                b += cc[2] * w
            if post is not None:
                r, g, b = post(x, y, own, (r, g, b))
            if dither:
                t = (BAYER[y & 3][x & 3] / 15.0 - 0.5) * dither
                r += t
                g += t
                b += t
            key = (int(r) >> 1, int(g) >> 1, int(b) >> 1)
            v = cache.get(key)
            if v is None:
                cache[key] = v = pal.quantize((r, g, b))
            out[i] = v
    return out


# ---- per-picture rules --------------------------------------------------------------
#  CGA colors: 0 black, 1 cyan, 2 red, 3 white (mode 5 palette)
def recipes():
    R = {}

    # BKGR1 winter field (sleigh, snowy mountains, bare trees)
    R['BKGR1'] = {
        0: vmix(solid('night', 0.10), solid('brown', 0.12), 96, 150),     # trees, shadows
        1: vmix(vgrad('sky', 0.25, 0.62, 0, 110), solid('snow', 0.45), 110, 150),
        2: solid('crimson', 0.62),                                        # frame, sleigh
        3: vmix(vgrad('sky', 0.55, 0.92, 0, 110), solid('snow', 0.95), 110, 150),
    }
    # BKGR2 park (trees, flower path, cathedral in the distance)
    #  in this picture cyan = leaves, gray = sky/ground.  Only the light (gray) dots mixed among the leaves
    #  are picked out by the surrounding cyan density, so sky color does not leak.
    R['BKGR2'] = {
        0: solid('brown', 0.12),
        1: vmix(solid('green', 0.52), solid('green', 0.44), 92, 112),        # leaves -> grass below
        2: vmix(solid('orange', 0.62), solid('red', 0.55), 120, 150),        # flowers, brick path
        3: dmix(solid('lime', 0.74),                                         # light spots between leaves
                vmix(vgrad('sky', 0.80, 0.98, 0, 92), solid('lime', 0.74), 92, 112),
                0.30, 0.55, ink=1),
    }
    # BKGR3 horsemen on the steppe (Cossack in front)
    R['BKGR3'] = {
        0: solid('brown', 0.08),
        1: vmix(vgrad('sky', 0.34, 0.74, 0, 92), solid('olive', 0.45), 92, 120),
        2: solid('crimson', 0.58),
        3: vmix(vgrad('sky', 0.70, 0.95, 0, 92), solid('sand', 0.82), 92, 130),
    }
    # BKGR4 space station (above the Earth)
    R['BKGR4'] = {
        0: solid('night', 0.04),
        1: solid('cyanmet', 0.55),
        2: solid('crimson', 0.60),       # red stripes of the frame and border
        3: solid('steel', 0.84),
    }
    # BKGR5 inside the space shuttle (Earth outside the window)
    R['BKGR5'] = {
        0: solid('night', 0.05),
        1: solid('cyanmet', 0.58),
        2: solid('crimson', 0.58),
        3: solid('steel', 0.86),
    }
    # BKGR6 Kremlin / St. Basil's Cathedral
    R['BKGR6'] = {
        0: solid('night', 0.07),
        1: vmix(vgrad('night', 0.34, 0.60, 0, 100), solid('teal', 0.44), 95, 135),
        2: solid('crimson', 0.66),
        3: vmix(vgrad('sky', 0.32, 0.66, 0, 100), solid('sand', 0.88), 95, 140),
    }
    # BKGR7 ice hockey
    R['BKGR7'] = {
        0: solid('night', 0.10),
        1: vmix(solid('steel', 0.45), solid('ice', 0.78), 96, 130),
        2: solid('red', 0.64),
        3: vmix(solid('stone', 0.72), solid('snow', 0.96), 96, 130),
    }
    # BKGR8 ballet stage
    R['BKGR8'] = {
        0: solid('night', 0.06),
        1: vmix(solid('violet', 0.40), solid('sand', 0.55), 120, 160),
        2: solid('crimson', 0.60),
        3: vmix(solid('gold', 0.78), solid('sand', 0.90), 120, 160),
    }
    # BKGR9 stadium (night game)
    R['BKGR9'] = {
        0: solid('night', 0.10),
        1: vmix(vgrad('sky', 0.42, 0.60, 0, 100), solid('lime', 0.45), 105, 150),
        2: solid('red', 0.64),
        3: vmix(vgrad('sky', 0.72, 0.90, 0, 100), solid('stone', 0.88), 105, 150),
    }
    # BKGR0 red brick street and onion domes
    R['BKGR0'] = {
        0: solid('brown', 0.10),
        1: vmix(vgrad('sky', 0.40, 0.72, 0, 70), solid('steel', 0.45), 70, 110),
        2: vmix(solid('crimson', 0.64), solid('brown', 0.45), 110, 170),   # bricks
        3: vmix(vgrad('sky', 0.74, 0.94, 0, 70), solid('sand', 0.80), 70, 120),
    }
    # SLC map of the USSR (level/height select)
    R['SLC'] = {
        0: vmix(solid('steel', 0.30), solid('night', 0.18), 40, 70),
        1: vmix(solid('steel', 0.62), solid('sky', 0.45), 40, 70),
        2: solid('crimson', 0.66),
        3: solid('stone', 0.92),
    }
    # title picture: cathedral in gold, letters redder toward the bottom
    R['TETRIS.TTL'] = {
        0: vgrad('night', 0.14, 0.02, 0, 200),
        1: solid('gold', 0.80),
        2: vmix(vgrad('gold', 0.90, 0.72, 0, 120), vgrad('orange', 0.80, 0.60, 120, 200), 118, 132),
        3: solid('gold', 0.95),
    }
    return R


NAMES = ['BKGR0', 'BKGR1', 'BKGR2', 'BKGR3', 'BKGR4', 'BKGR5', 'BKGR6', 'BKGR7', 'BKGR8', 'BKGR9',
         'SLC', 'TETRIS.TTL']


# ---- writing text with the original font (16 bytes per glyph from DS:7C6C, 8x8) ----------------
def font_glyphs():
    import struct
    d = open(os.path.join(ROOT, 'CT_UNP.EXE'), 'rb').read()
    h = struct.unpack('<14H', d[:28])
    img = d[h[4] * 16:]
    return img[0x0D * 16 + 0x7C6C:]


def draw_text(out, x0, y0, text, col, shadow=None):
    """put text on top of a repainted picture (palette index array)"""
    g = font_glyphs()
    for n, ch in enumerate(text.upper()):
        k = ord(ch) - 0x20
        if k < 0:
            continue
        for row in range(8):
            b = g[k * 16 + row * 2:k * 16 + row * 2 + 2]
            for j in range(8):
                v = (b[j >> 2] >> (6 - 2 * (j & 3))) & 3
                if not v:
                    continue
                x, y = x0 + n * 8 + j, y0 + row
                if 0 <= x < W and 0 <= y < H:
                    out[y * W + x] = col
                    if shadow is not None and x + 1 < W and y + 1 < H:
                        if out[(y + 1) * W + x + 1] != col:
                            out[(y + 1) * W + x + 1] = shadow


WELL = (118, 8, 202, 172)       # the well where pieces fall (10x20 cells, 8x8 pixels): always dark
PANEL = (0, 0, 116, 58)         # SCORE / LINES / NEXT panel
# the original's SCORE/LINES/NEXT lettering differs slightly in color and font per background and is hard to read.
# So the panel area is laid dark and we redraw the lettering ourselves (positions as in the original).
PANEL_LABELS = [(8, 'SCORE'), (20, 'LINES'), (32, 'NEXT')]
LABEL_X = {'BKGR2': 17, 'BKGR6': 17}        # where the lettering starts per picture (8 for the rest)
# colors the original lettering was drawn in (pressed darker within the panel so it does not show through)
LABEL_INK = {'BKGR0': 2, 'BKGR1': 2, 'BKGR2': 2, 'BKGR3': 2, 'BKGR4': 3, 'BKGR5': 3,
             'BKGR6': 2, 'BKGR7': 3, 'BKGR8': 3, 'BKGR9': 3}


def label_pixels(px, name):
    """SCORE/LINES/NEXT letter pixels printed in the original picture"""
    ink = LABEL_INK.get(name)
    if ink is None:
        return set()
    lx = LABEL_X.get(name, 8)
    m = set()
    for y0, t in PANEL_LABELS:
        for y in range(y0 - 1, y0 + 8):
            for x in range(lx - 1, lx + 9 * len(t) + 2):
                if 0 <= x < W and 0 <= y < H and px[y * W + x] == ink:
                    m.add((x, y))
    return m


def paint_labels(out, px, name):
    """keep the background, only the letters in gold (with a one-pixel shadow for legibility)"""
    m = label_pixels(px, name)
    if not m:
        return
    gold = pal.idx('gold', 11)
    halo = set()
    for x, y in m:
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                q = (x + dx, y + dy)
                if q not in m and 0 <= q[0] < W and 0 <= q[1] < H:
                    halo.add(q)
    for x, y in halo:
        out[y * W + x] = pal.darken(out[y * W + x], 6)
    for x, y in m:
        out[y * W + x] = gold


def render(name, R):
    px = pics.load(name)
    r = dict(R[name])
    if name not in ('TETRIS.TTL', 'SLC'):
        r[0] = rect(solid('night', 0.02), r[0], *WELL)
    out = recolor(px, r)
    if name.startswith('BKGR'):                   # background as is, only letters made crisp
        paint_labels(out, px, name)
    if name == 'TETRIS.TTL':                      # figures redrawn in 256 colors
        draw_text(out, 56, 168, 'VGA REMASTER BY IN-HAK MIN', pal.idx('gold', 9), pal.idx('brown', 1))
    return out


def save_png(out, fn):
    from PIL import Image
    im = Image.new('RGB', (W, H))
    ip = im.load()
    for y in range(H):
        for x in range(W):
            ip[x, y] = pal.RGB[out[y * W + x]]
    im.save(fn)


if __name__ == '__main__':
    R = recipes()
    want = sys.argv[1:] or NAMES
    for n in want:
        out = render(n, R)
        save_png(out, os.path.join(ROOT, 'tools', '_vga_%s.png' % n.replace('.', '_')))
        print(n, 'ok')
