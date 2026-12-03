# -*- coding: utf-8 -*-
"""ALLEYVGA.EXE 256-color sprites - building ALLEY256.SPR

   Usage :  python tools/mkspr256.py            -> ALLEY256.SPR
              python tools/mkspr256.py --sheet file.png   -> also a contact sheet of the painted sprites

   Original sprites are 2 bits per pixel (colors 0..3).  Here, for each sprite,
       - new color per color index (VALUE)   None = original CGA color as is (where the background shows through)
       - top-to-bottom gradient (GRAD)
       - brightened top edge (EDGE)    - depth for black silhouette sprites
       - different colors per line range (ROWS)
       - checkerboard dither turned into the midpoint of the two colors (SMOOTH, on by default)
   are specified, producing a color index (palette 16..255) for each data segment pixel.

   Pixels left in original CGA colors (areas drawn by filling, like walls, sky and fence) are painted with
   each room's color theme (THEME: 8 rooms x 4 height bands x 4 colors = palette 16..143).

   See col256.c for the file layout.
"""
import os, sys, struct

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
E = open(os.path.join(ROOT, 'allycat.exe'), 'rb').read()
D = E[0x200 + 0x100:0x200 + 0x7230]
DS_SIZE = len(D)


def rgb(h):
    """'#RRGGBB' -> 6-bit (r, g, b)"""
    h = h.lstrip('#')
    return tuple(int(h[i:i + 2], 16) * 63 // 255 for i in (0, 2, 4))


def mix(a, b, t=0.5):
    return tuple(int(round(a[i] * (1 - t) + b[i] * t)) for i in range(3))


# ============================================================================
#  Colors replacing the CGA 16 colors (when original colors show outside a theme: flashing background etc.)
# ============================================================================
CGA_REMASTER = ['#000008', '#0c1878', '#1c781c', '#18a0a8', '#a81c18', '#8c2c90', '#a86018', '#b4aca4',
                '#404048', '#5864f0', '#60e864', '#5ce8f0', '#f06058', '#e860e0', '#f0e060', '#fcfcf4']

# ============================================================================
#  Per-room color themes: colors 0..3 by four height bands (top to bottom)
#  room 0 alley, 1 table (fishbowl), 2 inside the fishbowl, 3 bookshelf, 4 cheese, 5 birdcage, 6 dogs, 7 love
#  palette 1 rooms: 1 cyan 2 magenta 3 white / palette 0 rooms (4,5,7): 1 green 2 red 3 brown
# ============================================================================
THEME = {
    0: [('#07060e', '#07060e', '#08070f', '#0a0810'),                  # black
        ('#5e7e8a', '#546f7c', '#4a6068', '#3e5058'),                  # cyan: fence boards, clotheslines
        ('#2a1c48', '#3c2458', '#553068', '#6b3a70'),                  # magenta: dusk sky
        ('#d8d0c8', '#d0c8c0', '#c8c0b8', '#c0b8b0')],                 # white
    1: [('#08060a',) * 4,
        ('#2c8c8c', '#288080', '#247474', '#206868'),
        ('#7a4a5a', '#704454', '#5a3040', '#4a2834'),                  # wallpaper -> floor below
        ('#e8e0d0',) * 4],
    2: [('#02101c', '#021020', '#020c1c', '#020818'),
        ('#2a78b8', '#1f60a0', '#184c88', '#123a70'),                  # water
        ('#a8e0f8', '#90d0f0', '#80c0e8', '#70b0e0'),                  # water surface
        ('#c8f0ff', '#b8e0f0', '#a8d0e8', '#98c0e0')],
    3: [('#08060a',) * 4,
        ('#3c8c78', '#347c6c', '#2c6c60', '#245c50'),
        ('#6c5438', '#644c34', '#4c3824', '#3c2c1c'),                  # study: wooden walls
        ('#ece0c8',) * 4],
    4: [('#08060a',) * 4,
        ('#e8b828', '#e0b020', '#d8a818', '#d0a010'),                  # cheese
        ('#5a2a2a', '#522626', '#3e1c1c', '#341818'),
        ('#a06828', '#986020', '#905818', '#885010')],
    5: [('#08060a',) * 4,
        ('#3c7a44', '#367040', '#30663a', '#2a5c34'),
        ('#6a3a3a', '#623434', '#4a2828', '#402222'),
        ('#b88848', '#b08040', '#a87838', '#a07030')],
    6: [('#08060a',) * 4,
        ('#4a9ca8', '#44909c', '#3e8490', '#387884'),
        ('#7c6a8a', '#746282', '#564868', '#4a3e5a'),
        ('#ece4dc',) * 4],
    7: [('#10040a', '#10040a', '#12050c', '#14060e'),
        ('#5a1a3a', '#6a2044', '#7c284e', '#8c3058'),                  # love room background
        ('#e83858', '#e03050', '#d82848', '#d02040'),                  # heart cells
        ('#f0c060', '#e8b858', '#e0b050', '#d8a848')],
}

# ============================================================================
#  Sprite list
#  (name, [(offset, word count, line count), ...], settings)
#     VALUE {value: color}   GRAD {value: (top, bottom)}   EDGE {value: color}
#     ROWS [(first line, last line, {value: color}), ...]    SMOOTH default True    BYTES byte count instead of words
# ============================================================================
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from spr256spec import SPRITES
from tweens import TWEENS


def quantize(assign, pal, first, count):
    """Reduce the colors in assign to at most count colors, put them in pal[first..], and turn the assign values into color indices"""
    uniq = sorted(set(assign.values()))
    if len(uniq) <= count:
        table = {c: first + i for i, c in enumerate(uniq)}
        for i, c in enumerate(uniq):
            pal[first + i] = c
    else:
        from PIL import Image
        vals = uniq                     # once per color (so rarely used ones like eye colors survive)
        img = Image.new('RGB', (len(vals), 1))
        img.putdata([tuple(v * 4 for v in c) for c in vals])
        q = img.quantize(colors=count, method=Image.Quantize.MEDIANCUT)
        qp = q.getpalette()[:count * 3]
        cand = [tuple(qp[i * 3 + j] // 4 for j in range(3)) for i in range(count)]
        for i, c in enumerate(cand):
            pal[first + i] = c
        table = {}
        for c in uniq:
            table[c] = first + min(range(count), key=lambda i: sum((c[j] - cand[i][j]) ** 2 for j in range(3)))
    for k in assign:
        assign[k] = table[assign[k]]
    return len(uniq)


def colorize(px, cfg, ofs):
    """Paint the pixel value grid px according to cfg (settings from spr256spec) -> color (r,g,b) / None / 'CLEAR'"""
    h, width = len(px), len(px[0])
    value = {k: (rgb(v) if isinstance(v, str) else v) for k, v in cfg.get('VALUE', {}).items()}
    grad = {k: (rgb(a), rgb(b)) for k, (a, b) in cfg.get('GRAD', {}).items()}
    edge = {k: rgb(v) for k, v in cfg.get('EDGE', {}).items()}
    vary = {k: [rgb(c) for c in v] for k, v in cfg.get('VARY', {}).items()}
    rows_cfg = [(a, b, {k: (rgb(v) if isinstance(v, str) else v) for k, v in m.items()})
                for a, b, m in cfg.get('ROWS', [])]
    smooth = cfg.get('SMOOTH', True)

    # BG-value pixels connected to the border are background (original colors as is)
    outside = [[False] * width for _ in range(h)]
    bg = cfg.get('BG', set())
    inner = {k: rgb(v) for k, v in cfg.get('INNER', {}).items()}
    stack = [(x, y) for y in range(h) for x in range(width)
             if (x in (0, width - 1) or y in (0, h - 1)) and px[y][x] in bg]
    while stack:
        x, y = stack.pop()
        if outside[y][x]:
            continue
        outside[y][x] = True
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if 0 <= nx < width and 0 <= ny < h and not outside[ny][nx] and px[ny][nx] in bg:
                stack.append((nx, ny))

    inner_rows = cfg.get('INNER_ROWS')
    if inner_rows:
        inner_rows = (inner_rows[0], rgb(inner_rows[1]))
    outline = cfg.get('OUTLINE')                 # (body value, color): outer pixels next to the body
    clear = cfg.get('CLEAR', False)              # outer pixels are not painted (color index 4)
    if outline:
        ov, oc = outline[0], rgb(outline[1])

    def color_of(x, y):
        v = px[y][x]
        if v in bg:
            if outside[y][x]:
                if outline and any(0 <= nx < width and 0 <= ny < h and px[ny][nx] == ov
                                   for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1))):
                    return oc
                return 'CLEAR' if clear else None
            if inner_rows and y >= inner_rows[0]:
                return inner_rows[1]
            return inner.get(v)
        c = None
        for a, b, m in rows_cfg:
            if a <= y <= b and v in m:
                c = m[v]
        if v in grad:
            t = y / max(1, h - 1)
            c = mix(grad[v][0], grad[v][1], t)
        elif c is None and v in vary:
            k = (ofs // 16 + (x >> 2) * 5 + (y >> 3) * 3) % len(vary[v])
            c = vary[v][k]
        elif c is None and v in value:
            c = value[v]
        if c is not None and v in edge:
            if y == 0 or px[y - 1][x] != v:
                c = edge[v]
        return c

    out = [[color_of(x, y) for x in range(width)] for y in range(h)]
    if smooth:
        for y in range(1, h - 1):
            for x in range(1, width - 1):
                v = px[y][x]
                u = px[y][x - 1]
                if u != v and px[y][x + 1] == u and px[y - 1][x] == u and px[y + 1][x] == u                         and isinstance(out[y][x], tuple) and isinstance(out[y][x - 1], tuple):
                    out[y][x] = mix(out[y][x], out[y][x - 1])
    return out


def build():
    pal = [(0, 0, 0)] * 256
    col = bytearray(DS_SIZE * 4)
    # original CGA colors as is (0..3)
    for o in range(DS_SIZE):
        v = D[o]
        col[o * 4:o * 4 + 4] = bytes(((v >> 6) & 3, (v >> 4) & 3, (v >> 2) & 3, v & 3))
    # theme: 16 + room*16 + band*4 + value
    for r in range(8):
        for v in range(4):
            for b in range(4):
                pal[16 + r * 16 + b * 4 + v] = rgb(THEME[r][v][b])
    assign = {}                         # (offset*4+pixel) -> color (r, g, b)
    clear_px = set()                    # transparent (color index 4: keep the color underneath when drawing)

    used = []
    for name, regions, cfg in SPRITES:
        for (ofs, w, h) in regions:
            bpr = cfg.get('BYTES', 2 * w)       # bytes per line
            width = w * 8
            px = [[(D[ofs + y * bpr + (x >> 2)] >> (6 - 2 * (x & 3))) & 3 for x in range(width)] for y in range(h)]
            out = colorize(px, cfg, ofs)
            for y in range(h):
                for x in range(width):
                    c = out[y][x]
                    if c is None:
                        continue
                    o = ofs + y * bpr + (x >> 2)
                    if o >= DS_SIZE:
                        continue
                    if c == 'CLEAR':
                        clear_px.add(o * 4 + (x & 3))
                    else:
                        assign[o * 4 + (x & 3)] = c
            used.append((name, ofs, w, h, bpr))

    # in-between frame sprites (tools/tweens.py): painted with the same rules as the original sprites
    cfg_by_name = {n: c for n, r, c in SPRITES}
    tween_list = []
    for name, frm, to, cname, rows, mirror in TWEENS:
        variants = [(frm, to, rows)]
        if mirror:
            variants.append((mirror[0], mirror[1], [r[::-1] for r in rows]))
        for f, t, rr in variants:
            px = [[0 if ch == '.' else int(ch) for ch in r] for r in rr]
            out = colorize(px, cfg_by_name[cname], f)
            k = len(tween_list)
            tween_list.append((f, t, len(rr[0]), len(rr)))
            for y in range(len(rr)):
                for x in range(len(rr[0])):
                    if isinstance(out[y][x], tuple):
                        assign[('T', k, y, x)] = out[y][x]
    # sprite colors are reduced to fit palette 144..255 (112 colors)
    n = quantize(assign, pal, 144, 112)
    tpix = [bytearray(w * h) for (f, t, w, h) in tween_list]
    for k, c in assign.items():
        if isinstance(k, tuple):
            ti, y, x = k[1], k[2], k[3]
            tpix[ti][y * tween_list[ti][2] + x] = c
        else:
            col[k] = c
    for k in clear_px:
        col[k] = 4
    remaster = b''.join(bytes(rgb(h)) for h in CGA_REMASTER)
    data = b'ALLEY256' + b''.join(bytes(c) for c in pal) + remaster + bytes(col)
    # extension: "TWEN" count (2) + (from sprite 2, to sprite 2, width 1, height 1, width*height pixels - 0 = transparent)
    data += b'TWEN' + struct.pack('<H', len(tween_list))
    for (f, t, w, h), pixels in zip(tween_list, tpix):
        data += struct.pack('<HHBB', f, t, w, h) + bytes(pixels)
    return data, pal, col, used, n


def sheet(fn, pal, col, used):
    from PIL import Image, ImageDraw
    cw, ch = 200, 140
    cols = 6
    W = Image.new('RGB', (cols * cw, ((len(used) + cols - 1) // cols) * ch), (40, 40, 48))
    dr = ImageDraw.Draw(W)
    for i, (name, ofs, w, h, bpr) in enumerate(used):
        ox, oy = (i % cols) * cw + 4, (i // cols) * ch + 14
        dr.text((ox, oy - 12), '%s %04x' % (name, ofs), fill=(255, 255, 0))
        for y in range(h):
            for x in range(w * 8):
                o = ofs + y * bpr + (x >> 2)
                if o >= DS_SIZE:
                    continue
                c = col[o * 4 + (x & 3)]
                if c < 4:
                    rgbc = [(0, 0, 0), (0, 170, 170), (170, 0, 170), (170, 170, 170)][c]
                else:
                    rgbc = tuple(v * 255 // 63 for v in pal[c])
                dr.rectangle([ox + x * 2, oy + y * 2, ox + x * 2 + 1, oy + y * 2 + 1], fill=rgbc)
    W.save(fn)


if __name__ == '__main__':
    data, pal, col, used, n = build()
    out = os.path.join(ROOT, 'ALLEY256.SPR')
    open(out, 'wb').write(data)
    print('ALLEY256.SPR %d 바이트, 그림 색 %d개' % (len(data), n))
    if '--sheet' in sys.argv:
        sheet(sys.argv[sys.argv.index('--sheet') + 1], pal, col, used)
