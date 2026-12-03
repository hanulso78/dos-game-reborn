# -*- coding: utf-8 -*-
"""Colors KOREA.PTN (256 mono 16x16 glyphs) to make KOREA256.SPR.

   Usage :  python mkspr256.py [KOREA.PTN] [KOREA256.SPR] [--preview folder]

   KOREA256.SPR layout (66,312 bytes)
       0..7        "KOR256S" + 0
       8..775      palette 256 colors x (R,G,B)  VGA DAC values 0..63
       776..       256 glyphs x 16x16 = 256 bytes each, one pixel = palette index

   Only palette 0..127 is used in the images; 128..255 is filled in reverse with the
   inverse colors (63-value) (palette[255-i] = 63 - palette[i]).  So XORing screen bytes
   with 0xFF as the original did gives the inverted color, and XORing once more restores it
   (editor cursor, TURBO item flash).

   --preview draws the menu/game/editor screens as PNG from the screen strings
   in ../data.c (needs PIL).
"""
import os, re, struct, sys

# ---------------------------------------------------------------- palette ---
PAL = [(0, 0, 0)] * 256          # 0..255 RGB 0..255

def setc(i, rgb):
    PAL[i] = tuple(max(0, min(255, int(round(v)))) for v in rgb)

# 0..15 grays
for i in range(16):
    setc(i, (i * 17, i * 17, i * 17))

# 16 + hue*12 + brightness (0 dark..11 bright)
HUES = [(230, 30, 40),    # 0 red
        (250, 130, 20),   # 1 orange
        (250, 220, 30),   # 2 yellow
        (40, 200, 60),    # 3 green
        (30, 200, 220),   # 4 sky blue
        (40, 90, 240),    # 5 blue
        (150, 60, 230),   # 6 purple
        (240, 60, 190)]   # 7 pink
RED, ORANGE, YELLOW, GREEN, CYAN, BLUE, PURPLE, PINK = range(8)

for h, base in enumerate(HUES):
    for s in range(12):
        t = s / 11.0
        if t < 0.5:
            k = 0.12 + t / 0.5 * 0.88
            rgb = [c * k for c in base]
        else:
            k = (t - 0.5) / 0.5 * 0.85
            rgb = [c + (255 - c) * k for c in base]
        setc(16 + h * 12 + s, rgb)

def H(h, s):
    return 16 + h * 12 + max(0, min(11, s))

BOARD_BG, BOARD_GRID, BOARD_DOT = 112, 113, 114
SKIN, SKIN_DARK, HAIR = 115, 116, 117
PANEL_BG, PATTERN_A, PATTERN_B = 118, 119, 120
GOLD_DARK, GOLD, GOLD_LIGHT = 121, 122, 123
STEEL_DARK, STEEL, STEEL_LIGHT = 124, 125, 126
WHITE_WARM = 127

setc(BOARD_BG,    (6, 10, 34))
setc(BOARD_GRID,  (16, 24, 64))
setc(BOARD_DOT,   (70, 90, 160))
setc(SKIN,        (252, 204, 150))
setc(SKIN_DARK,   (200, 140, 96))
setc(HAIR,        (90, 50, 20))
setc(PANEL_BG,    (10, 6, 30))
setc(PATTERN_A,   (44, 26, 96))
setc(PATTERN_B,   (22, 14, 58))
setc(GOLD_DARK,   (150, 86, 10))
setc(GOLD,        (230, 170, 30))
setc(GOLD_LIGHT,  (255, 236, 140))
setc(STEEL_DARK,  (36, 56, 100))
setc(STEEL,       (90, 132, 190))
setc(STEEL_LIGHT, (180, 220, 255))
setc(WHITE_WARM,  (255, 248, 232))

for i in range(128):                       # inverse-color mirror
    PAL[255 - i] = tuple(255 - v for v in PAL[i])

# ---------------------------------------------------------------- font ------
def load_ptn(path):
    d = open(path, 'rb').read()
    glyphs = []
    for c in range(256):
        m = []
        for r in range(16):
            w = d[c * 32 + r * 2] | d[c * 32 + r * 2 + 1] << 8
            # on screen the low byte is on the left, and bit 7 of each byte is leftmost
            bits = [(w >> (7 - b)) & 1 for b in range(8)] + \
                   [(w >> (15 - b)) & 1 for b in range(8)]
            m.append(bits)
        glyphs.append(m)
    return glyphs

def on(m, x, y):
    return 0 <= x < 16 and 0 <= y < 16 and m[y][x]

def neighbors_on(m, x, y):
    return sum(on(m, x + dx, y + dy) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))

def new():
    return [[0] * 16 for _ in range(16)]

def fill(bg):
    return [[bg] * 16 for _ in range(16)]

# ---------------------------------------------------------------- coloring --
def gem(m, hue, lift=0):
    """Blocks: glass bricks
       - the body is translucent glass, bright at the top and darker toward the bottom (the original pattern shows through faintly)
       - two light streaks, one thick and one thin, running diagonally from top left to bottom right
       - inside the bottom right, light gathers and it brightens again (refraction in the glass)
       - border: top/left glows white, bottom/right breaks off dark"""
    g = new()
    for y in range(16):
        for x in range(16):
            d = x + y
            s = 7 - y // 5 + lift                      # body brighter at the top
            s += 1 if m[y][x] else 0                   # original pattern only one step
            if 5 <= d <= 8:                            # thick light streak
                s = 10 + (1 if d in (6, 7) else 0)
            elif d == 11:                              # thin light streak
                s = max(s, 9)
            elif d >= 22:                              # inner light at bottom right
                s += 2
            g[y][x] = H(hue, s)
    for i in range(16):                                # border
        g[i][0] = g[0][i] = H(hue, 11)
        g[i][1] = g[1][i] = H(hue, 9 + lift)
        g[i][15] = g[15][i] = H(hue, 2)
        g[i][14] = g[14][i] = H(hue, 4)
    g[0][0] = g[0][1] = g[1][0] = 15                   # corner highlight
    g[15][0] = g[0][15] = H(hue, 7)
    g[14][1] = g[1][14] = H(hue, 6)
    return g

def sprite(m, hue, bg, lift=0, outline=True):
    """Small picture: bright at the top, darker toward the bottom, dark rim around it"""
    g = fill(bg)
    for y in range(16):
        for x in range(16):
            if m[y][x]:
                g[y][x] = H(hue, 11 - y * 5 // 15 + lift)
            elif outline and neighbors_on(m, x, y):
                g[y][x] = H(hue, 2)
    return g

def text(m, hue_top, hue_bottom, bg=PANEL_BG):
    """Text: vertical gradient + shadow at the bottom right"""
    g = fill(bg)
    for y in range(16):
        for x in range(16):
            if m[y][x]:
                hue = hue_top if y < 8 else hue_bottom
                g[y][x] = H(hue, 11 - y * 6 // 15)
            elif on(m, x - 1, y - 1):
                g[y][x] = H(hue_bottom, 1)
    return g

def person(m):
    """Person cell: gold frame, sky-blue background, skin-colored face/arms, red top, blue pants"""
    g = new()
    for y in range(16):
        for x in range(16):
            frame = x < 2 or x > 13 or y < 2 or y > 13
            if frame:
                if m[y][x]:
                    g[y][x] = GOLD_LIGHT if x + y < 15 else (GOLD if x + y < 20 else GOLD_DARK)
                else:
                    g[y][x] = GOLD_DARK
            elif m[y][x]:
                if y <= 5:
                    g[y][x] = SKIN
                elif y <= 9 and 6 <= x <= 9:
                    g[y][x] = H(RED, 7)
                elif y >= 10:
                    g[y][x] = H(BLUE, 7)
                else:
                    g[y][x] = SKIN_DARK
            else:
                g[y][x] = H(CYAN, 2 + (13 - y) // 5)
    return g

def board_empty(m):
    g = fill(BOARD_BG)
    for i in range(16):
        g[0][i] = g[i][0] = BOARD_GRID
    for y in range(16):
        for x in range(16):
            if m[y][x]:
                g[y][x] = BOARD_DOT
    return g

def ornament(m):
    """Board surround decoration: thick lines gold, patterns steel"""
    g = fill(PATTERN_B)
    for y in range(16):
        for x in range(16):
            if m[y][x]:
                n = neighbors_on(m, x, y)
                if n >= 3:
                    g[y][x] = GOLD_LIGHT if y < 5 else (GOLD if y < 11 else GOLD_DARK)
                else:
                    g[y][x] = STEEL_LIGHT if (x + y) % 4 < 2 else STEEL
            else:
                g[y][x] = STEEL_DARK if neighbors_on(m, x, y) >= 2 else PATTERN_B
    return g

# ---- Game board / preview window border (straight gold pillars instead of the original chain pattern) ----
OUTLINE = 1
TUBE = [OUTLINE, GOLD_DARK, GOLD, GOLD_LIGHT, GOLD_LIGHT, GOLD, GOLD, GOLD,
        GOLD, GOLD, GOLD, GOLD_DARK, GOLD_DARK, H(ORANGE, 3), H(ORANGE, 2), OUTLINE]

def rail_vertical():
    """Vertical pillar: cylinder shading across, a seam every cell (16)"""
    g = new()
    for y in range(16):
        for x in range(16):
            g[y][x] = TUBE[x]
    for x in range(1, 15):
        g[15][x] = H(ORANGE, 2)                        # seam shadow
        g[0][x] = GOLD_LIGHT if 2 <= x <= 10 else g[0][x]
    return g

def rail_horizontal():
    """Horizontal base: cylinder shading vertically, a seam every cell"""
    g = new()
    for y in range(16):
        for x in range(16):
            g[y][x] = TUBE[y]
    for y in range(1, 15):
        g[y][15] = H(ORANGE, 2)
        g[y][0] = GOLD_LIGHT if 2 <= y <= 10 else g[y][0]
    return g

def rail_corner():
    """Corner block: top/left bright, bottom/right dark, a nail in the middle"""
    g = new()
    for y in range(16):
        for x in range(16):
            if x in (0, 15) or y in (0, 15):
                v = OUTLINE
            elif x <= 2 or y <= 2:
                v = GOLD_LIGHT if x + y < 16 else GOLD
            elif x >= 13 or y >= 13:
                v = H(ORANGE, 2) if x + y > 14 else GOLD_DARK
            else:
                v = GOLD
            g[y][x] = v
    for x, y, v in ((7, 6, GOLD_LIGHT), (6, 7, GOLD_LIGHT), (7, 7, 15),
                    (8, 8, GOLD_DARK), (8, 7, GOLD_DARK), (7, 8, GOLD_DARK)):
        g[y][x] = v
    return g

def rail_cap():
    """Pillar top: vertical pillar + a cap rounding off the top"""
    g = rail_vertical()
    for x in range(16):
        g[0][x] = OUTLINE
        g[1][x] = OUTLINE if x in (0, 15) else GOLD_LIGHT
    g[0][0] = g[0][15] = g[1][0] = g[1][15] = PATTERN_B
    return g

def rail_shadow(left):
    """Band outside the pillar: calm steel-colored shade, bright on the side touching the pillar"""
    g = new()
    ramp = [PATTERN_B, PATTERN_B, PATTERN_B, PATTERN_B, PATTERN_A, PATTERN_A,
            STEEL_DARK, STEEL_DARK, STEEL_DARK, STEEL_DARK, STEEL, STEEL,
            STEEL, STEEL_LIGHT, STEEL, OUTLINE]
    for y in range(16):
        for x in range(16):
            g[y][x] = ramp[x] if left else ramp[15 - x]
    return g

def frame_glyphs():
    """Glyph number -> border picture.  (used in: data.c game/editor screens)
         u p..q..r s t v    game board:  u/v outer band, p pillar top, q pillar, r/t bottom corners, s base
         w x / y z / { | }  preview window: top corners, side pillars, bottom corners/base"""
    vert, horiz, corner = rail_vertical(), rail_horizontal(), rail_corner()
    return {
        ord('p'): rail_cap(), ord('q'): vert, ord('r'): corner, ord('s'): horiz,
        ord('t'): corner, ord('u'): rail_shadow(True), ord('v'): rail_shadow(False),
        ord('w'): corner, ord('x'): corner, ord('y'): vert, ord('z'): vert,
        ord('{'): corner, ord('|'): horiz, ord('}'): corner,
    }

def box_line(m):
    """Double border of the scoreboard/NEXT window.  The original has a dotted line of every other
       pixel on the outside, which looks messy in 256 colors, so it is removed (isolated pixels with no neighbors)"""
    m = [[m[y][x] and neighbors_on(m, x, y) > 0 for x in range(16)] for y in range(16)]
    g = fill(PANEL_BG)
    for y in range(16):
        for x in range(16):
            if m[y][x]:
                g[y][x] = GOLD_LIGHT if (x + y) % 6 < 2 else GOLD
            elif on(m, x - 1, y) or on(m, x, y - 1):
                g[y][x] = GOLD_DARK if neighbors_on(m, x, y) >= 2 else PANEL_BG
    return g

FLAG_TILES = [[0xD0 + i for i in range(9)],             # order placed on the stage 1 map (9x4)
              [0xD9 + i for i in range(9)],
              [0xE2 + i for i in range(9)],
              [0xEB + i for i in range(9)]]
TAEGUK_BOX = (47, 15, 97, 49)                             # pixel box covered by the taegeuk (x0,y0,x1,y1)
                                                          # tiles cols 3..5 x rows 1..2, plus one line above and below

def flag_all(glyphs):
    """Joins the 36 Taegukgi tiles into one sheet (144x64) and colors them all at once.
       Coloring each tile separately can't see neighbor pixels at tile edges, so white/blue dots get mixed in.
         - white background, black trigrams and border
         - inside the taegeuk box, areas connected by white pixels to the box edge = outside the circle (white)
         - inside the circle: original checkerboard = red, black = blue.  Isolated pixels take the surrounding color"""
    W, Hh = 144, 64
    M = [[0] * W for _ in range(Hh)]
    for r, row in enumerate(FLAG_TILES):
        for c, code in enumerate(row):
            for y in range(16):
                for x in range(16):
                    M[r * 16 + y][c * 16 + x] = glyphs[code][y][x]

    x0, y0, x1, y1 = TAEGUK_BOX
    outside = set()
    stack = [(x, y) for x in range(x0, x1) for y in (y0, y1 - 1)] +             [(x, y) for y in range(y0, y1) for x in (x0, x1 - 1)]
    while stack:
        x, y = stack.pop()
        if not (x0 <= x < x1 and y0 <= y < y1) or (x, y) in outside or not M[y][x]:
            continue
        outside.add((x, y))
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]

    def at(x, y):
        return M[y][x] if 0 <= x < W and 0 <= y < Hh else 1

    color = {}                                            # inside the circle: 'R' or 'B'
    for y in range(y0, y1):
        for x in range(x0, x1):
            if (x, y) in outside:
                continue
            v = M[y][x]
            diff = sum(1 for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)) if at(x + dx, y + dy) != v)
            color[(x, y)] = 'R' if diff >= 3 else ('B' if not v else '?')
    for _ in range(2):                                    # clean up isolated pixels: 5x5 majority vote
        nxt = {}
        for (x, y), cl in color.items():
            n = {'R': 0, 'B': 0}
            for dx in range(-2, 3):
                for dy in range(-2, 3):
                    k = color.get((x + dx, y + dy))
                    if k in n and (dx or dy):
                        n[k] += 1
            if n['R'] > n['B']:
                nxt[(x, y)] = 'R'
            elif n['B'] > n['R']:
                nxt[(x, y)] = 'B'
            else:
                nxt[(x, y)] = cl if cl != '?' else 'R'
        color = nxt

    out = {}
    for r, row in enumerate(FLAG_TILES):
        for c, code in enumerate(row):
            g = new()
            for y in range(16):
                for x in range(16):
                    X, Y = c * 16 + x, r * 16 + y
                    cl = color.get((X, Y))
                    if cl == 'R':
                        g[y][x] = H(RED, 5)
                    elif cl == 'B':
                        g[y][x] = H(BLUE, 4)
                    elif M[Y][X]:
                        g[y][x] = WHITE_WARM if (X + Y) % 8 else 15
                    else:
                        g[y][x] = 1
            out[code] = g
    return out

DROP_CX, DROP_CY, DROP_R = 7.5, 8.0, 6.3                  # circle shared by water drop/bubble

def drop_disk():
    """Circle within 16x16 (True = inside)"""
    return [[((x + 0.5 - DROP_CX) ** 2 + (y + 0.5 - DROP_CY) ** 2) ** 0.5 <= DROP_R
             for x in range(16)] for y in range(16)]

def water_drop():
    """Water drop: a round, transparent drop.
       Light comes in from the top left giving a white highlight, the bottom-right edge is dark,
       and inside the bottom is a bright reflection where light gathers"""
    g = fill(PANEL_BG)
    disk = drop_disk()
    for y in range(16):
        for x in range(16):
            if not disk[y][x]:
                continue
            px, py = x + 0.5, y + 0.5
            dd = ((px - DROP_CX) ** 2 + (py - DROP_CY) ** 2) ** 0.5
            light = ((px - 5.5) ** 2 + (py - 6.0) ** 2) ** 0.5
            sh = 10 - light * 0.55                         # brighter toward the light, smoothly
            if DROP_R - dd < 1.2:                          # edge
                sh = 5 if (px + py > DROP_CX + DROP_CY) else 8
            g[y][x] = H(CYAN, int(round(max(sh, 4))))
    for x, y in ((4, 4), (5, 4), (4, 5), (3, 5), (3, 6)):  # highlight
        g[y][x] = 15
    for x, y in ((9, 12), (10, 11), (11, 10)):             # reflection inside the bottom
        g[y][x] = H(CYAN, 11)
    return g

def water_bubble():
    """Empty water drop (bubble): only the edge of the same circle as the filled drop is drawn as a rim,
       the inside shows faintly just inside the rim, white reflection at the top left"""
    g = fill(PANEL_BG)
    disk = drop_disk()
    def inside(x, y):
        return 0 <= x < 16 and 0 <= y < 16 and disk[y][x]
    ring = [[disk[y][x] and not all(inside(x + dx, y + dy)
             for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
             for x in range(16)] for y in range(16)]
    for y in range(16):
        for x in range(16):
            if ring[y][x]:
                g[y][x] = H(CYAN, 9 if (x < DROP_CX and y < DROP_CY) else 6)
            elif disk[y][x] and any(ring[y + dy][x + dx]
                                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                g[y][x] = H(BLUE, 2)                       # faintly shows just inside the rim
    for x, y in ((4, 4), (5, 4), (4, 5), (3, 5), (3, 6)):  # reflection at the same place as the water drop
        g[y][x] = 15
    return g

def build(glyphs):
    spr = [fill(PANEL_BG) for _ in range(256)]

    def put(c, g):
        spr[c] = g

    put(0x00, board_empty(glyphs[0x00]))

    block_hue = [None, RED, ORANGE, YELLOW, GREEN, CYAN, BLUE, PURPLE]
    for k in range(1, 8):
        put(k, gem(glyphs[k], block_hue[k], lift=1))            # falling block
        put(0x60 + k, gem(glyphs[0x60 + k], block_hue[k]))       # settled block

    for c, hue in ((0x68, PINK), (0x69, GREEN), (0x6A, CYAN), (0x6B, BLUE), (0x6C, PURPLE)):
        put(c, gem(glyphs[c], hue, lift=-1))
    g = gem(glyphs[0x6D], ORANGE, lift=-2)
    put(0x6D, g)
    put(0x6E, gem(glyphs[0x6E], YELLOW, lift=-1))               # item brick

    # Rainbow bricks for the title logo (0x97..0x9E, empty in the original).
    # Same shape as the logo letter 'e' (0x65), only the color differs - menu.c draws them per letter
    for i, hue in enumerate((RED, ORANGE, YELLOW, GREEN, CYAN, BLUE, PURPLE, PINK)):
        put(0x97 + i, gem(glyphs[0x65], hue, lift=1))

    put(0x6F, person(glyphs[0x6F]))
    for c in range(0xB0, 0xD0):
        put(c, person(glyphs[c]))

    item_hue = [ORANGE, YELLOW, RED, CYAN, YELLOW]
    for i in range(5):
        put(0x08 + i, sprite(glyphs[0x08 + i], item_hue[i], BOARD_BG))
        put(0x0D + i, sprite(glyphs[0x0D + i], item_hue[i], BOARD_BG, lift=2))
        put(0x90 + i, sprite(glyphs[0x90 + i], item_hue[i], PANEL_BG))
    put(0x95, sprite(glyphs[0x95], CYAN, PANEL_BG))
    put(0x96, sprite(glyphs[0x96], PINK, PANEL_BG))
    put(0x2F, sprite(glyphs[0x2F], PINK, BOARD_BG))

    flash = [(YELLOW, 11), (YELLOW, 9), (YELLOW, 7), (ORANGE, 7),
             (ORANGE, 5), (RED, 6), (RED, 4), (PINK, 3)]
    for i, (hue, s) in enumerate(flash):
        g = fill(BOARD_BG)
        m = glyphs[0x12 + i]
        for y in range(16):
            for x in range(16):
                if m[y][x]:
                    g[y][x] = H(hue, s + (1 if x + y < 14 else 0))
        put(0x12 + i, g)

    for c in (0x1A, 0x95):                                        # laser
        m = glyphs[c]
        g = fill(BOARD_BG if c == 0x1A else PANEL_BG)
        rows = [y for y in range(16) if any(m[y])]
        for y in rows:
            for x in range(16):
                g[y][x] = H(CYAN, 11 if m[y][x] else 6)
        if rows:
            for x in range(16):
                if rows[0] > 0:
                    g[rows[0] - 1][x] = H(CYAN, 3)
                if rows[-1] < 15:
                    g[rows[-1] + 1][x] = H(CYAN, 3)
        put(c, g)

    for c in range(0x1B, 0x20):                                   # explosion
        m = glyphs[c]
        g = fill(BOARD_BG)
        for y in range(16):
            for x in range(16):
                r = abs(x - 7.5) + abs(y - 7.5)
                if m[y][x]:
                    g[y][x] = H(YELLOW, 11) if r < 5 else (H(ORANGE, 8) if r < 10 else H(RED, 7))
                elif r < (c - 0x1A) * 3:
                    g[y][x] = H(RED, 3)
        put(c, g)

    for c in range(0x22, 0x28):                                   # sparkle
        put(c, sprite(glyphs[c], PINK, BOARD_BG, lift=1))
    for c in range(0x28, 0x2D):                                   # rocket ring
        put(c, sprite(glyphs[c], ORANGE, BOARD_BG, lift=1))
    put(0x2D, text(glyphs[0x2D], YELLOW, ORANGE))
    put(0x2E, text(glyphs[0x2E], YELLOW, ORANGE))

    put(0x21, [[(PATTERN_A if (x + y) % 8 < 4 else PATTERN_B) if glyphs[0x21][y][x]
                else PANEL_BG for x in range(16)] for y in range(16)])

    for c in list(range(0x30, 0x3A)):
        put(c, text(glyphs[c], CYAN, BLUE))
    for c in (0x3A, 0x3B):
        put(c, text(glyphs[c], YELLOW, ORANGE))
    for c in range(0x41, 0x5B):
        put(c, text(glyphs[c], YELLOW, ORANGE))

    for c, g in frame_glyphs().items():                         # game board/preview window border
        put(c, g)
    for c in range(0x80, 0x8B):
        put(c, box_line(glyphs[c]))

    put(0x8B, water_bubble())                                    # lamp off / empty cell on losing a life
    put(0x8C, water_drop())                                      # lamp on / filled cell on losing a life
    put(0x8D, sprite(glyphs[0x8D], RED, PANEL_BG, lift=1))       # life

    for c, g in flag_all(glyphs).items():
        put(c, g)

    rainbow = [RED, ORANGE, YELLOW, GREEN, CYAN, BLUE, PURPLE, PINK]
    put(0xF4, sprite(glyphs[0xF4], PINK, BOARD_BG, lift=1))
    for i, c in enumerate(range(0xF5, 0xFD)):
        put(c, sprite(glyphs[c], rainbow[i], BOARD_BG, lift=1))

    for i, c in enumerate(range(0xFD, 0x100)):                    # menu arrow
        put(c, sprite(glyphs[c], [YELLOW, ORANGE, RED][i], PANEL_BG, lift=1))
    return spr

# ---------------------------------------------------------------- save ------
def save(path, spr):
    with open(path, 'wb') as f:
        f.write(b'KOR256S\0')
        for r, g, b in PAL:
            f.write(bytes((r * 63 // 255, g * 63 // 255, b * 63 // 255)))
        for c in range(256):
            for y in range(16):
                f.write(bytes(spr[c][y]))

# ---------------------------------------------------------------- preview ---
def read_screens(data_c, defines=('KOREAVGA',)):
    """Reads the screen strings from data.c.  #ifdef/#ifndef/#else/#endif and string
       #defines are resolved as when building KOREAVGA.EXE."""
    lines, macros, keep = [], {}, [True]
    for line in open(data_c, encoding='utf-8').read().splitlines():
        t = line.strip()
        if t.startswith('#ifdef') or t.startswith('#ifndef'):
            on = t.split()[1] in defines
            keep.append(keep[-1] and (on if t.startswith('#ifdef') else not on))
            continue
        if t.startswith('#else'):
            keep[-1] = keep[-2] and not keep[-1]
            continue
        if t.startswith('#endif'):
            keep.pop()
            continue
        if not keep[-1]:
            continue
        m = re.match(r'#define\s+(\w+)\s+(".*")', t)
        if m:
            macros[m.group(1)] = m.group(2)
            continue
        lines.append(line)
    src = '\n'.join(lines)

    screens = {}
    for name in ('menu_screen', 'editor_screen', 'play_screen'):
        body = re.search(name + r'\[25\]\[41\] = \{(.*?)\};', src, re.S).group(1)
        rows = []
        for line in body.splitlines():                 # one line = one screen row
            for k, v in macros.items():
                line = re.sub(r'\b%s\b' % k, lambda _m, v=v: v, line)
            lits = re.findall(r'"((?:[^"\\]|\\.)*)"', line.split('/*')[0])
            if not lits:
                continue
            lit = ''.join(lits)                        # concatenated string constants
            out = bytearray()
            i = 0
            while i < len(lit):
                if lit[i] == '\\':
                    if lit[i + 1] in '01234567':
                        out.append(int(lit[i + 1:i + 4], 8)); i += 4
                    else:
                        out.append(ord(lit[i + 1])); i += 2
                else:
                    out.append(ord(lit[i])); i += 1
            rows.append(bytes(out))
        assert len(rows) == 25, (name, len(rows))
        screens[name] = rows
    return screens

def preview(spr, outdir, here):
    from PIL import Image
    screens = read_screens(os.path.join(here, '..', 'data.c'))
    stg = open(os.path.join(here, '..', 'KOREA.STG'), 'rb').read()

    def render(grid, extra=None):
        im = Image.new('RGB', (640, 400))
        px = im.load()
        for cy in range(25):
            for cx in range(40):
                g = spr[grid[cy][cx]]
                for y in range(16):
                    for x in range(16):
                        px[cx * 16 + x, cy * 16 + y] = PAL[g[y][x]]
        if extra:
            extra(px)
        return im.resize((1280, 800), Image.NEAREST)

    def grid_of(rows):
        return [list(r[:40]) for r in rows]

    g = grid_of(screens['menu_screen'])
    g[17][2] = 0xFD
    render(g).save(os.path.join(outdir, 'pv_menu.png'))

    g = grid_of(screens['play_screen'])
    stage = 0
    for r in range(20):
        for c in range(10):
            g[r + 3][c + 11] = stg[stage * 205 + r * 10 + c]
    for r, c, v in ((15, 13, 0x62), (16, 13, 0x62), (16, 14, 0x62), (17, 14, 0x63), (17, 15, 0x63),
                    (16, 15, 0x63), (17, 16, 0x64), (17, 17, 0x64), (17, 18, 0x64), (17, 19, 0x64),
                    (17, 12, 0x61), (16, 12, 0x61), (17, 11, 0x65), (16, 11, 0x66), (15, 11, 0x67),
                    (5, 15, 0x01), (5, 16, 0x01), (5, 17, 0x01), (6, 16, 0x01),
                    (9, 18, 0x0B)):
        g[r][c] = v
    for (r, c, v) in ((6, 2, 0x62), (6, 3, 0x62), (7, 1, 0x62), (7, 2, 0x62),
                      (9, 2, 0x93), (18, 38, 0x8D), (20, 38, 0x8C)):
        g[r][c] = v
    for i, ch in enumerate(b'0012'):
        g[6][35 + i] = ch
    nxt = 1
    def mini(px):
        for i in range(20):
            for j in range(10):
                s = spr[stg[nxt * 205 + i * 10 + j]]
                for y in range(8):
                    for x in range(8):
                        px[16 + j * 8 + x, 208 + i * 8 + y] = PAL[s[y * 2][x * 2]]
    render(g, mini).save(os.path.join(outdir, 'pv_play.png'))

    g = grid_of(screens['editor_screen'])
    for r in range(20):
        for c in range(10):
            g[r + 4][c + 15] = stg[1 * 205 + r * 10 + c]
    render(g).save(os.path.join(outdir, 'pv_editor.png'))

    im = Image.new('RGB', (16 * 20, 16 * 20), (60, 60, 60))
    px = im.load()
    for c in range(256):
        for y in range(16):
            for x in range(16):
                px[(c % 16) * 20 + x, (c // 16) * 20 + y] = PAL[spr[c][y][x]]
    im.resize((640 * 2, 640 * 2), Image.NEAREST).save(os.path.join(outdir, 'pv_sprites.png'))

def main():
    here = os.path.dirname(os.path.abspath(__file__))
    args = sys.argv[1:]
    if '--preview' in args:
        i = args.index('--preview')
        del args[i:i + 2]
    src = args[0] if len(args) > 0 else os.path.join(here, '..', 'KOREA.PTN')
    dst = args[1] if len(args) > 1 else os.path.join(here, '..', 'KOREA256.SPR')
    spr = build(load_ptn(src))
    save(dst, spr)
    print('wrote', dst, os.path.getsize(dst), 'bytes')
    if '--preview' in sys.argv:
        outdir = sys.argv[sys.argv.index('--preview') + 1]
        preview(spr, outdir, here)
        print('preview ->', outdir)

if __name__ == '__main__':
    main()
