# -*- coding: utf-8 -*-
import warnings
warnings.filterwarnings("ignore", category=DeprecationWarning)
"""Build the 256-color art for the remaster (DIGVGA.EXE) -> vgadata.c

   python tools/vgaart.py [--sheet]       (--sheet: overview in tools/vga_sheet.png)

   Original images are 2 bits per dot (CGA colors 0..3) plus a mask bit.  The original shape (which dot is which
   material) is kept, each material gets a 5-step color ramp (darkest..brightest), and
   edges are lit/shaded as if light came from the upper left.  Key images are touched up by hand.

   Palette:  0 black,  1..15 CGA 16 colors (loader screens),
            16..175 images (RGB of all images collected and reduced to 160 colors),
            176..190 text 3 colors x 5 steps,
            192..255 dirt (64 colors built separately per level type, swapped in when the level changes)
"""
import os, sys, math, random, struct
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
G = open(os.path.join(ROOT, 'GAME.BIN'), 'rb').read()
D = G[0x8E70:]

CGA16 = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170), (170, 85, 0),
         (170, 170, 170), (85, 85, 85), (85, 85, 255), (85, 255, 85), (85, 255, 255), (255, 85, 85),
         (255, 85, 255), (255, 255, 85), (255, 255, 255)]


def hexc(s):
    s = s.lstrip('#')
    return tuple(int(s[i:i + 2], 16) for i in (0, 2, 4))


def mix(a, b, t):
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


def ramp(*cols):
    return [hexc(c) for c in cols]


# materials: 0 darkest .. 4 brightest
MAT = {
    'red':    ramp('#3c0606', '#86150f', '#c42c1a', '#ec5634', '#ffa27a'),
    'green':  ramp('#08300c', '#1a7220', '#30aa36', '#62d456', '#b4f68c'),
    'lime':   ramp('#0e3a08', '#2c7c12', '#52b424', '#88dc44', '#d0fa96'),
    'brown':  ramp('#2a1406', '#643810', '#9c5c20', '#c88a3c', '#f0c070'),
    'rubber': ramp('#0c0c10', '#26262c', '#44444c', '#6a6a74', '#9a9aa6'),
    'hub':    ramp('#402006', '#8a5214', '#c8862a', '#eab454', '#fff0a8'),
    'burlap': ramp('#3a2408', '#7a5018', '#b47e30', '#d8aa56', '#f6dc98'),
    'gold':   ramp('#4a2c00', '#946000', '#dca012', '#f8d040', '#fff8b8'),
    'emer':   ramp('#022e10', '#08702c', '#10b048', '#50e67c', '#d2ffe0'),
    'cherry': ramp('#3a0010', '#8c0a22', '#d01c34', '#f45a62', '#ffc0c0'),
    'stone':  ramp('#1c1c22', '#46464e', '#707078', '#9c9ca6', '#d4d4dc'),
    'fire':   ramp('#5a1000', '#c03a00', '#f47c10', '#ffc03c', '#fff4b0'),
    'eye':    ramp('#402000', '#a05a00', '#f0a020', '#ffd860', '#ffffff'),
    'mouth':  ramp('#3a0004', '#8a0e12', '#d82a22', '#ff6448', '#ffb49a'),
}
OUTLINE = hexc('#141018')


def decode(a, w, h):
    return [[(D[a + y * w + xb] >> (6 - 2 * k)) & 3 for xb in range(w) for k in range(4)] for y in range(h)]


def shade_sprite(img, mask, w, h, mats, outline=OUTLINE, black_transparent=False, flat=()):
    """Original image -> RGBA.  mats[v] = material name (v 1..3); None means that value is a black outline"""
    p = decode(img, w, h)
    m = decode(mask, w, h)
    W4 = w * 4
    out = Image.new('RGBA', (W4, h), (0, 0, 0, 0))
    px = out.load()

    def val(x, y):
        if x < 0 or y < 0 or x >= W4 or y >= h:
            return -1
        if m[y][x] == 3 and p[y][x] == 0:
            return -1                   # transparent
        return p[y][x]

    for y in range(h):
        for x in range(W4):
            v = val(x, y)
            if v < 0:
                continue
            if v == 0:
                if black_transparent:
                    continue
                px[x, y] = outline + (255,)
                continue
            mat = MAT[mats[v]]
            if mats[v] in flat:
                px[x, y] = mat[2] + (255,)
                continue
            # light: from the upper left.  Look at the edges of same-material regions
            up, lf, dn, rt = val(x, y - 1), val(x - 1, y), val(x, y + 1), val(x + 1, y)
            s = 2
            if up != v:
                s += 1
            if lf != v:
                s += 1
            if dn != v:
                s -= 1
            if rt != v:
                s -= 1
            # region interiors darken slightly from top to bottom
            if s == 2 and y > h * 0.6:
                s = 2 if (x + y) % 3 else 1
            s = max(0, min(4, s))
            px[x, y] = mat[s] + (255,)
    return out


# ---------------------------------------------------------------------------
#  sprite list: (name, image, mask, width bytes, height, {value: material}, options)
# ---------------------------------------------------------------------------
DIG = {1: 'lime', 2: 'red', 3: 'hub'}
SPRITES = []


def add(name, a, m, w, h, mats, **kw):
    SPRITES.append((name, a, m, w, h, mats, kw))


for k, a in enumerate([0x18d6, 0x198c, 0x1a06, 0x1a80]):
    add('bag%d' % k, a, a + 0x3d, 4, 15, {1: 'burlap', 2: 'burlap', 3: 'burlap'})
for k, a in enumerate([0x1afa, 0x1b74, 0x1bee]):
    add('bag%d' % (k + 4), a, a + 0x3d, 4, 15, {1: 'gold', 2: 'gold', 3: 'gold'})
for k, a in enumerate([0x1dd0, 0x1e4a, 0x1ec4, 0x1f3e]):
    add('nob%d' % k, a, a + 0x3d, 4, 15, {1: 'green', 2: 'red', 3: 'eye'})
for k, a in enumerate([0x1ff4, 0x20aa, 0x2160, 0x2216, 0x22cc, 0x2382, 0x2438]):
    add('hob%d' % k, a, a + 0x3d, 4, 15, {1: 'green', 2: 'mouth', 3: 'eye'})
add('hob7', 0x24ee, 0x2527, 4, 14, {1: 'green', 2: 'mouth', 3: 'eye'})
for base, nm in ((0x2c58, 'R'), (0x2f34, 'L'), (0x3210, 'U'), (0x3564, 'D')):
    addrs = {'R': [0x2c58, 0x2cd2, 0x2d4c, 0x2dc6, 0x2e40, 0x2eba],
             'L': [0x2f34, 0x2fae, 0x3028, 0x30a2, 0x311c, 0x3196],
             'U': [0x3210, 0x328a, 0x3340, 0x33ba, 0x3434, 0x34ea],
             'D': [0x3564, 0x35de, 0x3658, 0x36d2, 0x374c, 0x37c6]}[nm]
    for k, a in enumerate(addrs):
        add('dig%s%d' % (nm, k), a, a + 0x3d, 4, 15, DIG)
for k, a in enumerate([0x3840, 0x38ba, 0x3934, 0x39ae, 0x3a28]):
    add('rip%d' % k, a, a + 0x3d, 4, 15, {1: 'lime', 2: 'stone', 3: 'stone'})
add('rip5', 0x3aa2, 0x3adf, 4, 15, DIG)
add('bonus', 0x2aec, 0x2b29, 4, 15, {1: 'lime', 2: 'cherry', 3: 'cherry'}, black_transparent=True)
for k, a in enumerate([0x2a2a, 0x2a56, 0x2a74, 0x2a92, 0x2ab0, 0x2ace]):
    add('fire%d' % k, a, a + 0xf, 2, 7, {1: 'fire', 2: 'fire', 3: 'fire'})
add('emerald', 0x16e4, 0x170d, 4, 10, {1: 'emer', 2: 'emer', 3: 'emer'})
for k, a in enumerate([0x17b0, 0x1812]):
    add('life%d' % k, a, a + 0x31, 4, 12, DIG)


def emerald_art():
    """Emerald by hand: 16x10, cut facets"""
    rows = [
        "................",
        "....ddddddddd...",
        "...deLLlLLlmmd..",
        "..deLLWLlLlmmmd.",
        ".ddmmmmmmmmmmmdd",
        "..dmmMmmmmmmmd..",
        "...dmMmmmmmmd...",
        "....dmmmmmmd....",
        ".....dmmmmd.....",
        "......dddd......",
    ]
    e = MAT['emer']
    col = {'d': e[0], 'm': e[2], 'M': e[3], 'l': e[3], 'L': e[4], 'W': (255, 255, 255), 'e': e[1]}
    im = Image.new('RGBA', (16, 10), (0, 0, 0, 0))
    px = im.load()
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c != '.':
                px[x, y] = col[c] + (255,)
    return im


def cherry_art():
    rows = [
        "................",
        "..........ggg...",
        ".........g..G...",
        "........g...g...",
        ".......g....g...",
        "......g.....g...",
        ".....g......g...",
        "....g.....rrrr..",
        "..rrrr...rWHrrr.",
        ".rWHrrr..rHrrrrr",
        ".rHrrrrr.rrrrrrs",
        ".rrrrrrr.srrrrss",
        ".srrrrrs..ssssss",
        "..ssssss...ssss.",
        "...ssss.........",
    ]
    c = MAT['cherry']
    g = MAT['lime']
    col = {'r': c[2], 'W': (255, 240, 240), 'H': c[4], 's': c[1], 'g': g[2], 'G': g[3]}
    im = Image.new('RGBA', (16, 15), (0, 0, 0, 0))
    px = im.load()
    for y, r in enumerate(rows):
        for x, ch in enumerate(r):
            if ch != '.':
                px[x, y] = col[ch] + (255,)
    return im


def life_empty():
    return Image.new('RGBA', (16, 12), (0, 0, 0, 0))


def build_sprites():
    out = {}
    for name, a, m, w, h, mats, kw in SPRITES:
        out[name] = shade_sprite(a, m, w, h, mats, **kw)
    out['emerald'] = emerald_art()
    out['bonus'] = cherry_art()
    out['life2'] = life_empty()
    return out


# ---------------------------------------------------------------------------
#  dirt: color variation, depth and small stones based on the original 20x4 pattern
# ---------------------------------------------------------------------------
BACK = [0x28da, 0x2904, 0x292e, 0x2958, 0x2982, 0x29ac, 0x29d6, 0x2a00]
# dirt colors for (values 0, 1, 2, 3) per level type (original: 0 black, 1 green, 2 red, 3 brown)
DIRT = [
    ('#3a2210', '#6a8a2a', '#a8402a', '#9a6428'),   # 1 red waves
    ('#2c1e10', '#4c9a38', '#b44a30', '#8c5a26'),   # 2 green/red
    ('#34200e', '#7a8830', '#b85a2c', '#a86c30'),   # 3 slanted layers
    ('#2a1c0c', '#5aa044', '#9c4c30', '#b07a3c'),   # 4 green sawtooth
    ('#302214', '#6c9040', '#b04438', '#98683a'),   # 5 dotted
    ('#28200e', '#58963a', '#aa3c2c', '#8a6030'),   # 6 checkerboard
    ('#321e12', '#64943a', '#c0503a', '#a0703a'),   # 7
    ('#361c0c', '#708c34', '#b8482e', '#b0783a'),   # 8 red slant
]
TUNNEL = hexc('#0a0706')


# natural dirt per level: (dark, mid, bright, mixed-in soil, stone), strata tilt (degrees), strata spacing
SOIL = [
    (('#2e1a0e', '#6b3f22', '#a0643a', '#8a3a22', '#8c8478'), 0, 34),    # 1 red clay
    (('#2a1c10', '#5e4424', '#8e6c3c', '#5e6a2c', '#7e7a70'), 0, 40),    # 2 mossy soil
    (('#30200f', '#74502a', '#b0844a', '#c09a58', '#9a9080'), -14, 30),  # 3 sandy slanted layers
    (('#261a0c', '#56402a', '#86684a', '#4c5a30', '#6e6e70'), 0, 26),    # 4 dark soil, olive
    (('#2c1c12', '#6a3a2a', '#9c5a3e', '#b86a3a', '#8a7e72'), 6, 44),    # 5 terracotta
    (('#241c10', '#4e4228', '#7c6a44', '#6a7a3c', '#76746a'), 0, 36),    # 6 grass-root soil
    (('#2e1a12', '#704030', '#a86446', '#c07048', '#908478'), -6, 32),   # 7 red sandstone
    (('#34200e', '#7a4a24', '#b27a40', '#8e3e1e', '#8e8478'), 16, 28),   # 8 red slant
]


def _noise(W, H, cell, rng):
    """Continuous value noise (grid cell, smooth interpolation), 0..1"""
    import numpy as np
    gw, gh = max(1, W // cell), max(1, H // cell)
    g = rng.random((gh, gw))
    ys, xs = np.mgrid[0:H, 0:W].astype(float)
    fx, fy = xs / cell, ys / cell
    x0, y0 = np.floor(fx).astype(int), np.floor(fy).astype(int)
    tx, ty = fx - x0, fy - y0
    tx, ty = tx * tx * (3 - 2 * tx), ty * ty * (3 - 2 * ty)
    x0 %= gw; y0 %= gh
    x1, y1 = (x0 + 1) % gw, (y0 + 1) % gh
    a = g[y0, x0] * (1 - tx) + g[y0, x1] * tx
    b = g[y1, x0] * (1 - tx) + g[y1, x1] * tx
    return a * (1 - ty) + b * ty


def _fbm(W, H, cell, octaves, rng, gain=0.5):
    import numpy as np
    out = np.zeros((H, W)); amp = 1.0; tot = 0.0
    for o in range(octaves):
        out += amp * _noise(W, H, max(1, cell >> o), rng)
        tot += amp
        amp *= gain
    return out / tot


def dirt_tile(k, W=320, H=200):
    """Dirt for level type k (0..7): one full-screen image (no tiling).
       large blotches + wavy strata + mixed-in soil + fine grains + pebbles, light from the upper left"""
    import numpy as np
    rng = np.random.default_rng(2000 + k)
    (dark, mid, light, accent, stone), angle, period = SOIL[k]
    dark, mid, light, accent, stone = [np.array(hexc(c), float) for c in (dark, mid, light, accent, stone)]
    ys, xs = np.mgrid[0:H, 0:W].astype(float)
    # strata: tilt, bent by low-frequency noise
    warp = (_fbm(W, H, 64, 3, rng) - 0.5) * period * 1.6
    a = math.radians(angle)
    u = ys * math.cos(a) + xs * math.sin(a) + warp
    strata = 0.5 + 0.5 * np.sin(2 * math.pi * u / period)
    strata = strata ** 1.5
    # large and medium blotches
    big = _fbm(W, H, 80, 4, rng)
    medn = _fbm(W, H, 16, 3, rng)
    v = 0.30 + 0.55 * big + 0.22 * (medn - 0.5) + 0.16 * (strata - 0.5)
    v = np.clip(v, 0, 1)
    # dark -> mid -> bright
    lo = v[..., None] < 0.5
    t1 = (v / 0.5)[..., None]
    t2 = ((v - 0.5) / 0.5)[..., None]
    col = np.where(lo, dark + (mid - dark) * t1, mid + (light - mid) * t2)
    # mixed-in soil (clay/moss/sand clumps)
    acc = _fbm(W, H, 24, 3, rng)
    am = np.clip((acc - 0.58) * 4.0, 0, 1)[..., None] * 0.65
    col = col * (1 - am) + accent * am * (0.75 + 0.5 * v[..., None])
    # fine grains (two dots in size)
    grain = _noise(W, H, 2, rng) - 0.5
    fine = rng.random((H, W)) - 0.5
    col *= (1 + 0.16 * grain + 0.08 * fine)[..., None]
    # dark grains, bright sand grains
    spk = rng.random((H, W))
    col[spk < 0.012] *= 0.55
    col[spk > 0.992] = col[spk > 0.992] * 0.5 + light * 0.75
    # pebbles
    img = np.clip(col, 0, 255)
    n_st = 70 + 10 * (k % 3)
    for _ in range(n_st):
        cx, cy = rng.random() * W, rng.random() * H
        rx, ry = 1.2 + rng.random() * 2.4, 1.0 + rng.random() * 1.6
        shade = stone * (0.8 + 0.4 * rng.random())
        x0, x1 = int(cx - rx - 1), int(cx + rx + 2)
        y0, y1 = int(cy - ry - 1), int(cy + ry + 2)
        for yy in range(y0, y1 + 1):
            for xx in range(x0, x1 + 1):
                dx, dy = (xx - cx) / rx, (yy - cy) / ry
                d = dx * dx + dy * dy
                X, Y = xx % W, yy % H
                if d <= 1.0:
                    lit = 1.0 - 0.45 * (dx + dy) / 1.4        # brighter at upper left
                    img[Y, X] = np.clip(shade * lit, 0, 255)
                elif d <= 1.9 and dx + dy > 0:                # shadow at lower right
                    img[Y, X] *= 0.62
    return Image.fromarray(img.astype('uint8'), 'RGB')


def dirt_palette(im, extra):
    """Dirt image + tunnel/edge colors -> 64-color palette, indexed image"""
    big = Image.new('RGB', (im.width, im.height + 2))
    big.paste(im, (0, 0))
    for i, c in enumerate(extra):
        big.putpixel((i % im.width, im.height + i // im.width), c)
    q = big.quantize(colors=64, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.FLOYDSTEINBERG)
    pal = q.getpalette()[:64 * 3]
    pal += [0] * (64 * 3 - len(pal))
    idx = list(q.getdata())[:im.width * im.height]
    return pal, idx


# ---------------------------------------------------------------------------
#  text 12x13 (original shapes, 5 brightness steps from top to bottom)
# ---------------------------------------------------------------------------
FONT_CHARS = [chr(c) for c in range(ord('A'), ord('Z') + 1)] + [chr(c) for c in range(ord('0'), ord('9') + 1)] + ['.', '_', ' ']
FONT_RAMPS = [
    ramp('#0a4a14', '#1c8a28', '#3cc040', '#86e870', '#d8ffc0'),   # color 1 green
    ramp('#5a0a0a', '#a81c16', '#e8402c', '#ff8a64', '#ffd8c8'),   # color 2 red
    ramp('#6a3a00', '#b87400', '#f0b420', '#ffe060', '#fffcd0'),   # color 3 gold
]


def font_levels():
    """Per character 13 rows x 12 dots, value 0 = none, 1..5 = brightness step+1"""
    out = []
    for i, c in enumerate(FONT_CHARS):
        g = 0x6b6 + i * 0x27
        w, h = D[g], D[g + 1]
        p = decode(g + 2, w, h)
        lv = []
        for y in range(13):
            for x in range(12):
                on = y < h and x < w * 4 and p[y][x] != 0
                if not on:
                    lv.append(0)
                    continue
                # brighter on top, edges emphasized
                up = y > 0 and p[y - 1][x] != 0
                s = 4 - (y * 4) // 13
                if not up:
                    s = min(4, s + 1)
                lv.append(1 + max(0, min(4, s)))
        out.append(lv)
    return out


# ---------------------------------------------------------------------------
#  title background 320x200
# ---------------------------------------------------------------------------
def title_bg():
    im = Image.new('RGB', (320, 200), (0, 0, 0))
    px = im.load()
    # unpack the original RLE to get the frame and text positions
    si, out = 0xdac, bytearray()
    while len(out) < 0x4000:
        a = D[si]
        if a != 0xfe:
            out.append(a)
            si += 1
        else:
            n = D[si + 1] or 256
            v = D[si + 2]
            si += 3
            for _ in range(n):
                if len(out) < 0x4000:
                    out.append(v)

    def cp(x, y):
        b = out[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)]
        return (b >> (6 - 2 * (x & 3))) & 3

    # panel interior: deep navy down to deep purple
    for y in range(200):
        for x in range(320):
            t = y / 200
            px[x, y] = mix(hexc('#06081a'), hexc('#140820'), t)
    # two panels (original frame positions: y 18..180, x 0..160, 160..319)
    red = MAT['red']
    for y in range(200):
        for x in range(320):
            v = cp(x, y)
            if y < 185 and v == 2:
                # frame: raised, brighter in the middle
                px[x, y] = red[3]
    # one more pass of edge shading on the frame
    for y in range(1, 199):
        for x in range(1, 319):
            if y < 185 and cp(x, y) == 2:
                if cp(x - 1, y) != 2 or cp(x, y - 1) != 2:
                    px[x, y] = red[4]
                elif cp(x + 1, y) != 2 or cp(x, y + 1) != 2:
                    px[x, y] = red[1]
    # soft glow inside the panels
    for y in range(20, 180):
        for x in range(4, 316):
            if cp(x, y) == 0:
                cx = 80 if x < 162 else 240
                d = math.hypot((x - cx) / 90, (y - 95) / 110)
                g = max(0.0, 1 - d)
                px[x, y] = mix(px[x, y], hexc('#1c2a48'), g * 0.55)
    # bottom row left: the original copyright text, smoothly scaled to 70%, in gold
    gold = FONT_RAMPS[2]
    cov = Image.new('L', (320, 15), 0)
    cpx = cov.load()
    for y in range(185, 200):
        for x in range(320):
            if cp(x, y):
                cpx[x, y - 185] = 255
    cov = cov.crop((10, 0, 312, 15))
    sw, sh = round(cov.width * 0.7), round(cov.height * 0.7)
    cov = cov.resize((sw, sh), Image.LANCZOS)
    cpx = cov.load()
    ox, oy = 6, 185
    for y in range(sh):
        s = 4 - y * 4 // sh
        col = gold[max(1, min(4, s))]
        for x in range(sw):
            a = cpx[x, y] / 255
            if a > 0.08:
                px[ox + x, oy + y] = mix(px[ox + x, oy + y], col, min(1.0, a * 1.25))
    # bottom row right: remaster label (two lines of 5x7 text)
    credit(px, ['VGA REMASTER', 'IN-HAK MIN'], 316, 183)
    return im


CREDIT_FONT = {
    'A': ['01110', '10001', '10001', '11111', '10001', '10001', '10001'],
    'E': ['11111', '10000', '10000', '11110', '10000', '10000', '11111'],
    'G': ['01110', '10001', '10000', '10111', '10001', '10001', '01111'],
    'H': ['10001', '10001', '10001', '11111', '10001', '10001', '10001'],
    'I': ['01110', '00100', '00100', '00100', '00100', '00100', '01110'],
    'K': ['10001', '10010', '10100', '11000', '10100', '10010', '10001'],
    'M': ['10001', '11011', '10101', '10101', '10001', '10001', '10001'],
    'N': ['10001', '11001', '10101', '10011', '10001', '10001', '10001'],
    'R': ['11110', '10001', '10001', '11110', '10100', '10010', '10001'],
    'S': ['01111', '10000', '10000', '01110', '00001', '00001', '11110'],
    'T': ['11111', '00100', '00100', '00100', '00100', '00100', '00100'],
    'V': ['10001', '10001', '10001', '10001', '10001', '01010', '00100'],
    '-': ['00000', '00000', '00000', '01110', '00000', '00000', '00000'],
    ' ': ['00000'] * 7,
}


def credit(px, lines, right, top):
    """Right-aligned 5x7 text, silver vertical gradient with a one-dot shadow"""
    silver = ramp('#3a4a66', '#6f86a8', '#a8bcd8', '#d8e4f4', '#ffffff')
    for n, s in enumerate(lines):
        w = len(s) * 6 - 1
        x0 = right - w
        y0 = top + n * 9
        for k, ch in enumerate(s):
            g = CREDIT_FONT[ch]
            for y in range(7):
                for x in range(5):
                    if g[y][x] == '1':
                        px[x0 + k * 6 + x + 1, y0 + y + 1] = (0, 0, 0)
            for y in range(7):
                for x in range(5):
                    if g[y][x] == '1':
                        px[x0 + k * 6 + x, y0 + y] = silver[4 - y * 4 // 7]


# ---------------------------------------------------------------------------
#  assembly
# ---------------------------------------------------------------------------
def quantize_art(images):
    total = sum(im.width * im.height for im in images)
    W = 512
    H = (total + W - 1) // W
    big = Image.new('RGB', (W, H), (0, 0, 0))
    k = 0
    bpx = big.load()
    for im in images:
        for p in im.convert('RGBA').getdata():
            if p[3]:
                bpx[k % W, k // W] = p[:3]
            k += 1
    q = big.quantize(colors=160, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = q.getpalette()[:160 * 3]
    pal += [0] * (160 * 3 - len(pal))
    return q, pal


def nearest(pal, c):
    best, bi = None, 0
    for i in range(len(pal) // 3):
        d = sum((pal[i * 3 + j] - c[j]) ** 2 for j in range(3))
        if best is None or d < best:
            best, bi = d, i
    return bi


def main():
    sprites = build_sprites()
    title = title_bg()
    arts = list(sprites.values()) + [title]
    _, apal = quantize_art(arts)
    cache = {}

    def idx(c):
        if c not in cache:
            cache[c] = 16 + nearest(apal, c)
        return cache[c]

    pal = [0] * 768
    for i, c in enumerate(CGA16):
        pal[i * 3:i * 3 + 3] = [v >> 2 for v in c]
    for i in range(160):
        pal[(16 + i) * 3:(16 + i) * 3 + 3] = [apal[i * 3 + j] >> 2 for j in range(3)]
    for r in range(3):
        for s in range(5):
            pal[(176 + r * 5 + s) * 3:(176 + r * 5 + s) * 3 + 3] = [v >> 2 for v in FONT_RAMPS[r][s]]

    L = []
    L.append('/* vgadata.c - remaster 256-color art (generated by tools/vgaart.py, do not edit) */')
    L.append('#include "vga.h"')
    L.append('')
    L.append('const u8 vga_basepal[768] = {')
    for i in range(0, 768, 24):
        L.append('    ' + ','.join(str(v) for v in pal[i:i + 24]) + ',')
    L.append('};')
    # sprites
    names = list(sprites.keys())
    L.append('')
    L.append('/* sprites: 0 = transparent */')
    for n in names:
        im = sprites[n]
        data = [idx(p[:3]) if p[3] else 0 for p in im.getdata()]
        L.append('static const u8 spr_%s[%d] = {%s};' % (n, len(data), ','.join(str(v) for v in data)))
    L.append('')
    L.append('const struct vgasprite vga_sprites[%d] = {' % len(names))
    for n in names:
        im = sprites[n]
        L.append('    { "%s", %d, %d, spr_%s },' % (n, im.width, im.height, n))
    L.append('};')
    L.append('const int vga_nsprites = %d;' % len(names))
    # original image address -> sprite index
    L.append('')
    L.append('/* original image DS offset -> vga_sprites index */')
    L.append('const struct vgamap vga_imgmap[] = {')
    for name, a, m, w, h, mats, kw in SPRITES:
        L.append('    { 0x%04x, %d },' % (a, names.index(name)))
    L.append('    { 0x1874, %d },' % names.index('life2'))
    L.append('    { 0, -1 }')
    L.append('};')
    # dirt
    L.append('')
    L.append('/* dirt: 8 level types, one 320x200 screen each (no tiling, 192 + index), 64-color palette */')
    TW, TH = 320, 200
    for k in range(8):
        tile = dirt_tile(k, TW, TH)
        cols = [hexc(c) for c in DIRT[k]]
        # tunnel color and edge shadow color also go into this level's palette
        extra = [TUNNEL, mix(TUNNEL, cols[3], 0.18), mix(TUNNEL, cols[0], 0.5)]
        dpal, didx = dirt_palette(tile, extra)
        L.append('static const u8 dirt%d[%d] = {%s};' % (k, TW * TH, ','.join(str(v) for v in didx)))
        L.append('static const u8 dirtpal%d[192] = {%s};' % (k, ','.join(str(v >> 2) for v in dpal)))
        tn = nearest(dpal, TUNNEL)
        L.append('#define DIRT_TUNNEL%d %d' % (k, tn))
    L.append('const struct vgadirt vga_dirt[8] = {')
    for k in range(8):
        L.append('    { dirt%d, dirtpal%d, DIRT_TUNNEL%d },' % (k, k, k))
    L.append('};')
    # text
    fl = font_levels()
    L.append('')
    L.append('/* text 39 characters x 13 rows x 12 dots: 0 none, 1..5 brightness (color c is 176 + (c-1)*5 + brightness-1) */')
    L.append('const u8 vga_font[%d][156] = {' % len(fl))
    for lv in fl:
        L.append('    {%s},' % ','.join(str(v) for v in lv))
    L.append('};')
    L.append('const char vga_fontchars[] = "%s";' % ''.join(FONT_CHARS))
    # title
    tdata = [idx(p) for p in title.getdata()]
    L.append('')
    L.append('const u8 vga_title[64000] = {')
    for i in range(0, 64000, 64):
        L.append('    ' + ','.join(str(v) for v in tdata[i:i + 64]) + ',')
    L.append('};')
    open(os.path.join(ROOT, 'vgadata.c'), 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    print('vgadata.c: %d sprites' % len(names))

    if '--sheet' in sys.argv:
        S = 6
        cols = 10
        cell = (16 * S + 12, 18 * S + 12)
        rows = (len(names) + cols - 1) // cols
        sheet = Image.new('RGB', (max(cols * cell[0], 4 * 330), rows * cell[1] + 2 * 210 + 10), (60, 60, 90))
        for i, n in enumerate(names):
            im = sprites[n]
            big = im.resize((im.width * S, im.height * S), Image.NEAREST)
            sheet.paste(big, ((i % cols) * cell[0], (i // cols) * cell[1]), big)
        for k in range(8):
            t = dirt_tile(k, TW, TH).crop((0, 0, 160, 100)).resize((320, 200), Image.NEAREST)
            sheet.paste(t, ((k % 4) * 330, rows * cell[1] + (k // 4) * 210))
        sheet.save(os.path.join(HERE, 'vga_sheet.png'))
        title.resize((960, 600), Image.NEAREST).save(os.path.join(HERE, 'vga_title.png'))


if __name__ == '__main__':
    main()
