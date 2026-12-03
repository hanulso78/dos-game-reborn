# -*- coding: utf-8 -*-
"""Per-screen painting rules (Canvas rules from tools/art.py).  Coordinates are 320x200, inclusive.
   CGA values: 0 black, 1 cyan, 2 magenta, 3 white"""

# ---------------------------------------------------------------------------
#  Title: square in front of the warehouse building, cherry tree, logo, credits
# ---------------------------------------------------------------------------
TITLE = [
    # bottom strip (white background) -> navy
    ('map', (0, 96, 319, 199), {3: ('#34507c', '#0a1228')}),
    ('map', [(0, 96), (319, 96), (319, 112), (170, 112), (170, 106), (0, 106)], {3: '#d8bea0', 1: '#d2b898'}),
    # sky and grass (top left)
    ('map', (0, 0, 124, 60), {3: ('#6fa6e0', '#d6e8f6')}),
    ('map', (0, 24, 124, 108), {1: ('#5aa044', '#3c7a30')}),
    # side building wall (top right, cyan/white check) -> both check values the same sand color (so the pattern disappears)
    ('map', (244, 0, 319, 64), {1: ('#e8dcc0', '#d8c8a8'), 3: ('#ece0c6', '#dccdae'), 0: '#5a4a3a',
                                2: ('#e8dcc0', '#d8c8a8')}),
    ('blur', (244, 0, 319, 64), 2, (0,)),
    # front building
    ('map', (124, 0, 243, 62), {1: ('#d4c4a4', '#bca884'), 0: '#3c3028', 3: '#f4ecd8'}),
    # windows
    ('map', (130, 0, 232, 16), {2: ('#5a7cc0', '#8aa8dc'), 3: '#e4eef8', 0: '#1c2434', 1: '#a8c4e8'}),
    ('blur', (130, 0, 232, 16), 1, (0,)),
    # door
    ('map', (160, 22, 195, 56), {0: '#2a1c16', 3: '#e0c890'}),
    # stairs and terrace: the same warm stone color as the building (both check values close colors)
    ('func', lambda cv: terrace(cv, [(100, 46), (245, 46), (245, 76), (200, 98), (100, 102)])),
    # pink floor -> warm stone floor: paint both check values close colors and blur widely
    ('map', (0, 50, 319, 96), {2: '#ccad8e'}),
    ('map', (0, 50, 319, 95), {3: '#d8bea0'}),
    ('map', (244, 55, 319, 130), {1: '#d2b898'}),
    ('map', (0, 96, 319, 132), {2: ('#ccad8e', '#40587e')}),
    ('blur', (0, 60, 319, 134), 2, (0, 1)),
    # brick square (under the tree)
    ('map', (40, 76, 168, 118), {1: '#d4b898', 0: '#7a5e4a'}),
    ('blur', (40, 76, 168, 118), 1, (0,)),
    # side of the stairs (black/cyan check strip): melt the check's black pixels into a mid tone
    ('func', lambda cv: soften_checker(cv, [(96, 50), (125, 50), (178, 96), (178, 104), (160, 104), (96, 70)],
                                       '#b8a488')),
    ('blur', [(96, 50), (125, 50), (178, 96), (178, 104), (160, 104), (96, 70)], 1, (0,)),
    # cherry tree
    ('map', [(33, 18), (48, 13), (75, 9), (100, 3), (126, 10), (126, 32), (118, 46), (112, 64), (100, 80),
             (60, 84), (26, 76), (26, 50)], {2: '#f2a6cc', 1: '#5aa046', 0: '#3a2618'}),
    # bushes
    ('map', [(216, 36), (226, 32), (236, 36), (244, 50), (245, 68), (236, 73), (211, 71), (204, 60), (207, 47)],
     {2: '#e0609c', 1: '#3e8c38', 3: '#fcd8ec', 0: '#1c2c18'}),
    ('blur', [(33, 18), (48, 13), (75, 9), (100, 3), (126, 10), (126, 32), (118, 46), (112, 64), (100, 80),
              (60, 84), (26, 76), (26, 50)], 1, (0, 3)),
    # far right: two windows (inner magenta = things in the room) and boxes on a handcart
    ('func', lambda cv: windows(cv, (282, 30, 319, 54))),
    ('func', lambda cv: cart(cv, (286, 52, 319, 76))),
    # logo: gold letters, red rim, dark shadow / cream text on navy
    ('map', (0, 118, 319, 164), {1: ('#fff0a0', '#e89020'), 2: '#b02838', 0: '#200810'}),
    ('map', (0, 158, 319, 199), {0: '#f0e6c8'}),
    ('func', lambda cv: pavement_fade(cv)),
    ('func', lambda cv: small_text(cv, 200, 172, 'VGA REMASTER', '#f0c050')),
    ('func', lambda cv: small_text(cv, 200 + small_width('VGA REMASTER  '), 172, 'In-Hak Min', '#f0e6c8')),
]

# 7-row-high small font (matches the title credits lines)
SMALL = {
    'V': ['#...#', '#...#', '#...#', '#...#', '.#.#.', '.#.#.', '..#..'],
    'G': ['.###', '#...', '#...', '#.##', '#..#', '#..#', '.###'],
    'A': ['.##.', '#..#', '#..#', '####', '#..#', '#..#', '#..#'],
    'R': ['###.', '#..#', '#..#', '###.', '#.#.', '#..#', '#..#'],
    'E': ['####', '#...', '#...', '###.', '#...', '#...', '####'],
    'M': ['#...#', '##.##', '#.#.#', '#.#.#', '#...#', '#...#', '#...#'],
    'S': ['.###', '#...', '#...', '.##.', '...#', '...#', '###.'],
    'T': ['#####', '..#..', '..#..', '..#..', '..#..', '..#..', '..#..'],
    'I': ['###', '.#.', '.#.', '.#.', '.#.', '.#.', '###'],
    'H': ['#..#', '#..#', '#..#', '####', '#..#', '#..#', '#..#'],
    'n': ['....', '....', '###.', '#..#', '#..#', '#..#', '#..#'],
    'a': ['....', '....', '.###', '#..#', '#..#', '#..#', '.###'],
    'k': ['#...', '#...', '#..#', '#.#.', '##..', '#.#.', '#..#'],
    'i': ['#', '.', '#', '#', '#', '#', '#'],
    '-': ['...', '...', '...', '###', '...', '...', '...'],
    ' ': ['..', '..', '..', '..', '..', '..', '..'],
}


def small_width(text):
    return sum(len(SMALL[c][0]) + 1 for c in text)


def small_text(cv, x, y, text, col):
    import art
    c = art.hexc(col)
    for ch in text:
        g = SMALL[ch]
        for r, row in enumerate(g):
            for k, b in enumerate(row):
                if b == '#' and 0 <= x + k < cv.w and 0 <= y + r < cv.h:
                    cv.c[(y + r) * cv.w + x + k] = c
        x += len(g[0]) + 1


def soften_checker(cv, poly, mid):
    """Black pixels of the check pattern in the region (left/right not black) -> mid tone"""
    import art
    c = art.hexc(mid)
    for x, y in cv.rect(poly):
        i = y * cv.w + x
        if cv.v[i] == 0 and 0 < x < cv.w - 1 and cv.v[i - 1] != 0 and cv.v[i + 1] != 0:
            cv.c[i] = c
            cv.v[i] = 1


def windows(cv, r):
    """Two windows at the far right: cyan/white check is wall, white frame, inner magenta is things in the room, solid cyan is glass"""
    import art
    x0, y0, x1, y1 = r
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            i = y * cv.w + x
            v = cv.v[i]
            l = cv.v[i - 1] if x > 0 else -1
            rr = cv.v[i + 1] if x < cv.w - 1 else -1
            if v in (1, 3) and l in (1, 3) and rr in (1, 3) and l != v and rr != v:
                continue                                # wall check: keep the side wall rule's color
            if v == 3:
                cv.c[i] = art.hexc('#f0ece4')
            elif v == 2:
                cv.c[i] = art.hexc('#8a5a44')
            elif v == 1:
                cv.c[i] = art.hexc('#c8bca6')
            else:
                cv.c[i] = art.hexc('#302824')


def terrace(cv, poly):
    """Stairs and terrace: only white/cyan check pixels get the terrace stone color (midway between the two), solid cyan stays building wall"""
    import art
    mid = art.hexc('#d4c6ac')
    for x, y in cv.rect(poly):
        i = y * cv.w + x
        v = cv.v[i]
        l = cv.v[i - 1] if x > 0 else -1
        r = cv.v[i + 1] if x < cv.w - 1 else -1
        if v in (1, 3) and l in (1, 3) and r in (1, 3) and l != v and r != v:
            cv.c[i] = mid
        elif v in (1, 3) and ((l in (1, 3) and l != v) or (r in (1, 3) and r != v)):
            cv.c[i] = mid                               # edge of the check
        elif v == 0 and ((157 <= x <= 192 and y <= 53) or (166 <= x <= 191 and y <= 59)):
            cv.c[i] = art.hexc('#2a1c16')               # door frame and door interior: same color as the top of the door
        elif v == 0:
            cv.c[i] = art.hexc('#6a5a4a')
        elif v == 2:
            cv.c[i] = art.hexc('#c8a890')
        elif not (124 <= x <= 243 and y <= 61):     # solid pixels outside the building wall: stair edges
            cv.c[i] = mid


def cart(cv, r):
    """Handcart and boxes: floor check (magenta pixels with white left/right, or white pixels inside the check) is floor color, the rest cart/box colors"""
    import art
    x0, y0, x1, y1 = r
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            i = y * cv.w + x
            v = cv.v[i]
            l = cv.v[i - 1] if x > 0 else -1
            rr = cv.v[i + 1] if x < cv.w - 1 else -1
            if (v == 2 and l == 3 and rr == 3) or (v == 3 and l == 2 and rr == 2):
                continue                                # floor check: keep the already blurred floor color
            elif v == 2:
                cv.c[i] = art.hexc('#a8743e')           # box
            elif v == 1:
                cv.c[i] = art.hexc('#8a98a8')           # iron
            elif v == 3:
                cv.c[i] = art.hexc('#e8e2d8')
            else:
                cv.c[i] = art.hexc('#2a2420')


def pavement_fade(cv):
    """Check-shaped magenta pixels (white left/right) at the floor's edge (y 96..140) are floor, not logo rim:
    melt them by mixing with the surrounding navy"""
    import art
    for y in range(96, 141):
        for x in range(1, cv.w - 1):
            i = y * cv.w + x
            if cv.v[i] == 2 and cv.v[i - 1] == 3 and cv.v[i + 1] == 3:
                t = min(1.0, (y - 96) / 30.0)
                cv.c[i] = art.mix(art.mix(art.hexc('#ccad8e'), art.hexc('#34507c'), t), cv.c[i - 1], 0.5)

def couch(cv, poly):
    """Black sofa (magenta dot pattern) -> dark leather"""
    import art
    for x, y in cv.rect(poly):
        i = y * cv.w + x
        v = cv.v[i]
        if v == 0 and 0 < x < cv.w - 1 and cv.v[i - 1] == 3 and cv.v[i + 1] == 3:
            cv.c[i] = cv.c[i + 1]                       # mixed pixels at the sofa edge -> floor
        elif v == 0:
            cv.c[i] = art.mix(art.hexc('#5a3220'), art.hexc('#3a2014'), (y - 136) / 64.0)
        elif v == 2 and 0 < x < cv.w - 1 and cv.v[i - 1] == 0 and cv.v[i + 1] == 0:
            cv.c[i] = art.hexc('#8a5636')
        elif v == 1 and 152 < y <= 180:
            cv.c[i] = art.mix(art.hexc('#5a3220'), art.hexc('#3a2014'), (y - 136) / 64.0)
        elif v == 1 and y > 180:
            cv.c[i] = art.hexc('#2a2226')
        elif v == 1 and y <= 152:
            cv.c[i] = art.hexc('#9a6440')


def lamps(cv, y0, y1):
    """Ceiling lamps: the whole inside of the black ring (rim) becomes a lit lamp, the rim bright metal, the surrounding ceiling a soft glow"""
    import art
    seen = set()
    boxes = []
    for y in range(y0, y1 + 1):
        for x in range(cv.w):
            if cv.v[y * cv.w + x] == 0 and (x, y) not in seen:
                comp = [(x, y)]
                seen.add((x, y))
                st = [(x, y)]
                while st:
                    cx, cy = st.pop()
                    for dx in (-1, 0, 1):
                        for dy in (-1, 0, 1):
                            nx, ny = cx + dx, cy + dy
                            if 0 <= nx < cv.w and y0 <= ny <= y1 and (nx, ny) not in seen                                     and cv.v[ny * cv.w + nx] == 0:
                                seen.add((nx, ny))
                                comp.append((nx, ny))
                                st.append((nx, ny))
                xs = [p[0] for p in comp]; ys = [p[1] for p in comp]
                boxes.append((min(xs), min(ys), max(xs), max(ys), comp))
    rim = art.hexc('#a09888')
    for bx0, by0, bx1, by1, comp in boxes:
        cx = (bx0 + bx1) / 2.0
        rx = max(1.0, (bx1 - bx0) / 2.0)
        cy = (by0 + by1) / 2.0 if by0 > 0 else by1 - 3.0     # distant lamp cut off at the top: based on the visible bottom
        ry = max(1.0, (by1 - by0) / 2.0) if by0 > 0 else 3.0
        for x, y in comp:
            cv.c[y * cv.w + x] = rim
        # inside the ring: per row, the non-black pixels between the first and last black pixel
        for y in range(by0, by1 + 1):
            zs = [x for x in range(bx0, bx1 + 1) if cv.v[y * cv.w + x] == 0]
            if len(zs) < 2:
                continue
            for x in range(zs[0] + 1, zs[-1]):
                i = y * cv.w + x
                if cv.v[i] != 0:
                    d = min(1.0, (((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2) ** 0.5)
                    cv.c[i] = art.mix(art.hexc('#fffcee'), art.hexc('#f4d27c'), d)
        # soft glow on the surrounding ceiling
        for y in range(max(0, by0 - 3), min(25, by1 + 4)):
            for x in range(max(0, bx0 - 6), min(cv.w, bx1 + 7)):
                i = y * cv.w + x
                if cv.v[i] == 3 and not (bx0 <= x <= bx1 and by0 <= y <= by1):
                    dx = max(bx0 - x, x - bx1, 0) / 6.0
                    dy = max(by0 - y, y - by1, 0) / 3.0
                    k = max(0.0, 1.0 - max(dx, dy)) * 0.35
                    if k > 0:
                        cv.c[i] = art.mix(cv.c[i], art.hexc('#fff0c0'), k)


def mural(cv, x0, y0, x1, y1):
    """Lobby mural: cyan/white check = sky, black/white check = rock, white blobs = snow, solid cyan = far mountains, black = outlines"""
    import art
    V = lambda x, y: cv.v[y * cv.w + x] if x0 <= x <= x1 and y0 <= y <= y1 else -1

    def checker(x, y, pair):
        v = V(x, y)
        if v not in pair:
            return False
        for (ax, ay), (bx, by) in (((x - 1, y), (x + 1, y)), ((x, y - 1), (x, y + 1))):
            a, b = V(ax, ay), V(bx, by)
            o = pair[0] if v == pair[1] else pair[1]
            if a == o and (b == o or b == -1) or b == o and a == -1:
                return True
        return False
    cls = {}
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = V(x, y)
            if checker(x, y, (1, 3)):
                cls[(x, y)] = 'sky'
            elif checker(x, y, (0, 3)):
                cls[(x, y)] = 'rock'
            elif v == 3:
                cls[(x, y)] = 'snow'
            elif v == 1:
                cls[(x, y)] = 'far'
            else:
                cls[(x, y)] = 'line'
    # overlapping pixels inside the check (two of the same value): follow the sides if they are sky/rock
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            c = cls[(x, y)]
            if c in ('snow', 'far'):
                l, r = cls.get((x - 1, y)), cls.get((x + 1, y))
                l2, r2 = cls.get((x - 2, y)), cls.get((x + 2, y))
                if 'sky' in (l, r) and 'sky' in (l2, r2, l, r) and (l == 'sky' or r == 'sky'):
                    if (l == 'sky' and (r == 'sky' or r2 == 'sky')) or (r == 'sky' and l2 == 'sky'):
                        cls[(x, y)] = 'sky'
    # small snow/far-mountain blobs (3 pixels or fewer) are check edge pixels: go with the majority around them (sky/rock)
    seen = set()
    for (x, y), c in list(cls.items()):
        if c not in ('snow', 'far') or (x, y) in seen:
            continue
        comp = [(x, y)]
        seen.add((x, y))
        st = [(x, y)]
        while st:
            cx, cy = st.pop()
            for n in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                if n not in seen and cls.get(n) == c:
                    seen.add(n)
                    comp.append(n)
                    st.append(n)
        if len(comp) > 3:
            continue
        cnt = {}
        for cx, cy in comp:
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    k = cls.get((cx + dx, cy + dy))
                    if k in ('sky', 'rock'):
                        cnt[k] = cnt.get(k, 0) + 1
        if cnt:
            k = max(cnt, key=cnt.get)
            for p in comp:
                cls[p] = k
    t = lambda y: (y - y0) / float(y1 - y0)
    for (x, y), c in cls.items():
        i = y * cv.w + x
        if c == 'sky':
            col = art.mix(art.hexc('#4a88d8'), art.hexc('#b4d6f2'), t(y))
        elif c == 'rock':
            col = art.mix(art.hexc('#707a8a'), art.hexc('#5a6272'), t(y))
        elif c == 'snow':
            col = art.mix(art.hexc('#fbfcfe'), art.hexc('#d8e2ee'), t(y))
        elif c == 'far':
            col = art.mix(art.hexc('#7ea4cc'), art.hexc('#5a82b0'), t(y))
        else:
            col = art.hexc('#2a3444')
        cv.c[i] = col


def wall_corner(cv, poly, c0, c1, gx0, gx1):
    """Wallpaper piece: white pixels = wallpaper base (horizontal gradient c0 -> c1, gx0..gx1), black pixels between white ones = wallpaper pattern.
    The sofa outline (connected black pixels) and the side lines next to the floor tiles (magenta) stay as they are"""
    import art
    V = lambda x, y: cv.v[y * cv.w + x] if 0 <= x < cv.w and 0 <= y < cv.h else -1
    for x, y in cv.rect(poly):
        i = y * cv.w + x
        v = cv.v[i]
        if v == 3:
            cv.c[i] = art.mix(art.hexc(c0), art.hexc(c1), (x - gx0) / float(gx1 - gx0))
        elif v == 0 and ((V(x - 1, y) == 3 and V(x + 1, y) == 3) or (V(x, y - 1) == 3 and V(x, y + 1) == 3)):
            cv.c[i] = art.hexc('#9a8a70')


def floor_edge_dots(cv, rects):
    """Row where wall meets floor: wallpaper pixels over the cream floor -> floor color"""
    for r in rects:
        for x, y in cv.rect(r):
            i = y * cv.w + x
            if cv.v[i] == 0 and 0 < x < cv.w - 1 and cv.v[i - 1] == 3 and cv.v[i + 1] == 3                     and cv.v[i + cv.w] != 0:
                cv.c[i] = cv.c[i + 1]


# ---------------------------------------------------------------------------
#  Lobby: three elevator doors (exit / edit / game), marble floor, leather sofa
# ---------------------------------------------------------------------------
PLATE = '#27303e'
LOBBY = [
    # ceiling, lights
    ('map', (0, 0, 319, 26), {3: ('#d8d0c0', '#ece6da'), 0: '#5a5048', 1: '#fff2b0', 2: '#fff2b0'}),
    ('func', lambda cv: lamps(cv, 0, 21)),
    # side wallpaper (black dots on white)
    ('map', (0, 0, 49, 150), {3: ('h', '#b8a88c', '#d4c6aa'), 0: '#9a8a70'}),
    ('map', (268, 0, 319, 150), {3: ('h', '#d4c6aa', '#b8a88c'), 0: '#9a8a70'}),
    # upper part of the back wall
    ('map', (48, 25, 268, 62), {3: '#ece6da', 0: '#3a3430'}),
    # mural: sky, snowy mountains
    ('map', (62, 31, 252, 56), {1: ('#78aee8', '#b8d8f4'), 3: '#f4f6fa', 0: '#2a3444', 2: '#9aa8b8'}),
    ('func', lambda cv: mural(cv, 63, 35, 251, 55)),
    # dark stone wall in the middle (around the doors)
    ('map', (48, 58, 268, 142), {0: '#302a36', 3: '#d8d0c0'}),      # one color (a gradient makes bands)
    # exit door (wood), window (frosted glass)
    # door leaves in one color (a vertical gradient makes bands when reduced to 256 colors), left edge lighter / right darker
    ('map', (56, 73, 88, 141), {1: '#8a5a36', 3: '#d8d0c0', 0: '#2a1a10'}),
    ('map', (57, 75, 58, 139), {1: '#a06e44'}),
    ('map', (85, 75, 86, 139), {1: '#6c4428'}),
    ('map', (59, 76, 83, 97), {3: '#c8dae6', 0: '#90a8b8'}),
    ('blur', (60, 77, 82, 96), 1, ()),
    # elevator doors (steel)
    ('map', (102, 69, 170, 141), {1: ('h', '#c8d0d8', '#98a2ac'), 0: '#40484f', 3: '#e8ecf0'}),
    ('map', (183, 69, 249, 141), {1: ('h', '#c8d0d8', '#98a2ac'), 0: '#40484f', 3: '#e8ecf0'}),
    # call buttons
    ('map', (170, 104, 182, 118), {3: '#c8d0d8', 2: '#e04040', 0: '#303038'}),
    ('map', (254, 104, 267, 118), {3: '#c8d0d8', 2: '#e04040', 0: '#303038'}),
    # signs (text is erased and Korean is drawn over it)
    # signs: magenta text on a white board -> red glowing text on a dark board (inside of the board only)
    ('map', (54, 59, 90, 69), {3: '#2e2a34', 2: '#ff6a50', 0: '#1c1820', 1: '#2e2a34'}),
    ('map', (118, 59, 154, 69), {3: '#2e2a34', 2: '#ff6a50', 0: '#1c1820', 1: '#2e2a34'}),
    ('map', (198, 59, 234, 69), {3: '#2e2a34', 2: '#ff6a50', 0: '#1c1820', 1: '#2e2a34'}),
    # marble floor
    ('map', (0, 140, 319, 199), {2: ('#7c3444', '#9a4656'), 3: ('#e6e0d4', '#f6f2ea'), 0: '#3a2e2e'}),
    # leather sofa: black pixels and only the magenta pixels set between black ones
    # above the sofa's top line (cyan diagonal) is wallpaper: left (22,140)->(0,151), right (297,140)->(319,151)
    ('map', [(0, 138), (47, 138), (47, 140), (22, 140), (0, 153)], {3: ('h', '#b8a88c', '#d4c6aa'), 0: '#9a8a70',
                                                                 1: '#9a6440'}),
    ('map', [(319, 138), (268, 138), (268, 140), (297, 140), (319, 153)], {3: ('h', '#d4c6aa', '#b8a88c'),
                                                                        0: '#9a8a70', 1: '#9a6440'}),
    ('func', lambda cv: couch(cv, [(0, 152), (22, 140), (44, 140), (68, 150), (68, 178), (44, 199), (0, 199)])),
    ('func', lambda cv: couch(cv, [(319, 152), (297, 140), (276, 140), (250, 150), (250, 178), (276, 199),
                                   (319, 199)])),
    # wallpaper reaching down between the sofa and the floor tiles (the dot pattern continues in the original too)
    ('func', lambda cv: wall_corner(cv, [(36, 139), (49, 139), (49, 141), (46, 142), (43, 146), (40, 148), (36, 148)],
                                    '#b8a88c', '#d4c6aa', 0, 49)),
    ('func', lambda cv: wall_corner(cv, [(283, 139), (270, 139), (270, 141), (273, 142), (276, 146), (279, 148),
                                         (283, 148)], '#d4c6aa', '#b8a88c', 268, 319)),
]
LOBBY_LABELS = [(59, 60, '출구', '#f4e6b0', '#101010'), (123, 60, '편집', '#f4e6b0', '#101010'),
                (203, 60, '게임', '#f4e6b0', '#101010')]

# ---------------------------------------------------------------------------
#  Players' room: brick wall, four frames (players 1..4), name tags, menu board, time board
# ---------------------------------------------------------------------------
BOARD = '#22304a'
BOARD_TEXT = '#f2e6c4'
# Four frames: based on player 1's original position (wooden board 32..79 x 13..61, portrait background 41..70 x 22..52)
FRAME_OFS = [(0, 0), (95, 25), (0, 76), (95, 116)]
SHIRTS = ['#d04850', '#3a9a58', '#3a70c8', '#e08a30']
WOOD = '#9a6a3c'
SKY = '#b8d8f0'
PLATES = [(12, 60, 100, 75), (108, 84, 196, 99), (12, 136, 100, 151), (108, 176, 196, 191)]
PLAYERS = [
    # wall: cyan bricks -> red bricks, magenta strip -> steel beam
    ('map', (0, 0, 319, 199), {1: '#b45a3e', 0: '#3a2c28', 2: '#5a6270', 3: '#e0d8c8'}),
    ('func', lambda cv: brick_vary(cv, (0, 0, 319, 199), 1)),
] + [('map', (32 + dx, 13 + dy, 79 + dx, 61 + dy), {2: WOOD, 1: WOOD, 3: '#c89a64'}) for dx, dy in FRAME_OFS] + [
    ('map', (30 + dx, 11 + dy, 81 + dx, 63 + dy), {2: WOOD}) for dx, dy in FRAME_OFS] + [
    ('map', (14 + dx, 44 + dy, 27 + dx, 60 + dy), {2: '#5a3e28'}) for dx, dy in FRAME_OFS] + [
    ('map', (41 + dx, 22 + dy, 70 + dx, 52 + dy), {2: sh, 1: SKY, 0: '#1c2028', 3: '#f4f0e8'})
    for (dx, dy), sh in zip(FRAME_OFS, SHIRTS)] + [
    ('map', r, {3: '#f4ecd6', 0: '#2a2018', 2: '#8a5a30', 1: '#c8b890'}) for r in PLATES] + [
    # menu board and time board
    ('map', (213, 24, 312, 79), {2: BOARD, 3: '#e8e0cc', 0: '#0e1420'}),
    ('map', (213, 108, 312, 164), {2: BOARD, 3: '#e8e0cc', 0: '#0e1420'}),
    ('map', (233, 27, 309, 40), {0: BOARD_TEXT}),
    ('map', (233, 44, 309, 58), {0: BOARD_TEXT}),
    ('map', (233, 61, 309, 74), {0: BOARD_TEXT}),
    ('map', (238, 114, 290, 124), {0: BOARD_TEXT}),
    ('map', (237, 147, 293, 158), {0: BOARD_TEXT}),
]
PLAYERS_LABELS = [(236, 28, '나가기', BOARD_TEXT, '#000000'), (236, 45, '게임 하기', BOARD_TEXT, '#000000'),
                  (236, 62, '취소', BOARD_TEXT, '#000000'), (240, 112, '제한 시간', BOARD_TEXT, '#000000'),
                  (258, 146, '분', BOARD_TEXT, '#000000')]


def brick_vary(cv, r, val, tones=None):
    """A slightly different color for each connected brick (same value) (only pixels painted with tones[0])"""
    import art
    tones = tones or ['#b45a3e', '#a8503a', '#c06444', '#9e4a34', '#b85e40']
    seen = {}
    x0, y0, x1, y1 = r
    k = 0
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            i = y * cv.w + x
            if cv.v[i] != val or i in seen or cv.c[i] != art.hexc(tones[0]):
                continue
            st = [i]; seen[i] = k; comp = [i]
            while st:
                j = st.pop()
                jx, jy = j % cv.w, j // cv.w
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nx, ny = jx + dx, jy + dy
                    if x0 <= nx <= x1 and y0 <= ny <= y1:
                        n = ny * cv.w + nx
                        if n not in seen and cv.v[n] == val and cv.c[n] == art.hexc(tones[0]):
                            seen[n] = k; st.append(n); comp.append(n)
            c = art.hexc(tones[(k * 7 + 2) % len(tones)])
            top = min(j // cv.w for j in comp)
            for j in comp:
                cv.c[j] = art.shade(c, 1.2) if j // cv.w == top else c
            k += 1


# ---------------------------------------------------------------------------
#  Pause screen (P): my scorecard, hall of fame, push/move/time record cards
# ---------------------------------------------------------------------------
CARD = ('#ece0c4', '#ece0c4')
CARD_TEXT = '#3a2a1a'
PAUSE = [
    # background bricks: magenta -> dark purple bricks
    ('map', (0, 0, 319, 199), {2: '#4e3c62', 0: '#1c1628', 1: '#6a5a80', 3: '#8a7aa0'}),
    ('func', lambda cv: brick_vary(cv, (0, 0, 319, 199), 2, ['#4e3c62', '#463858', '#56446a', '#4a3a5e'])),
    # boards (cyan -> cream)
    ('map', (25, 22, 92, 90), {1: CARD, 3: '#fffaf0', 0: '#241a14', 2: '#c04848'}),
    ('map', (125, 12, 295, 81), {1: CARD, 3: '#fffaf0', 0: '#241a14', 2: '#c04848'}),
    ('map', (27, 107, 92, 175), {1: CARD, 3: '#fffaf0', 0: '#241a14', 2: '#c04848'}),
    ('map', (127, 107, 192, 175), {1: CARD, 3: '#fffaf0', 0: '#241a14', 2: '#c04848'}),
    ('map', (223, 107, 289, 175), {1: CARD, 3: '#fffaf0', 0: '#241a14', 2: '#c04848'}),
    # card pictures (sky blue background)
    ('map', (29, 108, 89, 138), {1: ('#9cc8ec', '#d4e8f8'), 2: '#d04850', 3: '#f8f4ec', 0: '#1c1c24'}),
    ('map', (129, 108, 189, 138), {1: ('#9cc8ec', '#d4e8f8'), 2: '#3a70c8', 3: '#f8f4ec', 0: '#1c1c24'}),
    ('map', (225, 108, 287, 138), {1: ('#9cc8ec', '#d4e8f8'), 2: '#e08a30', 3: '#f8f4ec', 0: '#1c1c24'}),
    # erase English text
]
PAUSE_LABELS = [(179, 13, '명예의 전당', CARD_TEXT, None), (154, 66, '저장', CARD_TEXT, None),
                (217, 66, '계속', CARD_TEXT, None), (37, 77, '내 점수', CARD_TEXT, None),
                (48, 137, '밀기', CARD_TEXT, None), (148, 137, '이동', CARD_TEXT, None),
                (248, 137, '시간', CARD_TEXT, None), (73, 148, '나', '#a03030', None), (173, 148, '나', '#a03030', None),
                (28, 161, '최고', '#305a90', None), (128, 161, '최고', '#305a90', None)]

# ---------------------------------------------------------------------------
#  Level select (tournament): 1..99 table.  Fixes cell 49 being wrongly drawn as 46 in the original picture
# ---------------------------------------------------------------------------
PANEL = '#ece0c4'
PANEL_TEXT = '#3a2a1a'
SELECT = [
    ('map', (0, 0, 319, 199), {1: '#b45a3e', 0: '#3a2c28', 2: '#5a6270', 3: '#e0d8c8'}),
    ('func', lambda cv: brick_vary(cv, (0, 0, 319, 199), 1)),
    ('map', (42, 4, 281, 189), {1: PANEL, 3: '#fffaf0', 0: '#2a2018', 2: '#8a6a50'}),
    ('func', lambda cv: fix_49(cv)),
]

# ---------------------------------------------------------------------------
#  Tournament scoreboard: name / levels solved / level / score, buttons start / quit / save
# ---------------------------------------------------------------------------
TOUR = [
    ('map', (0, 0, 319, 199), {1: '#b45a3e', 0: '#3a2c28', 2: '#5a6270', 3: '#e0d8c8'}),
    ('func', lambda cv: brick_vary(cv, (0, 0, 319, 199), 1)),
    ('map', (33, 45, 287, 150), {1: PANEL, 3: '#fffaf0', 0: '#2a2018', 2: '#b8a080'}),
    ('map', (43, 36, 275, 50), {3: '#f8f0dc', 0: '#2a2018', 2: '#8a6a50', 1: PANEL}),
]


def fix_49(cv):
    """In the original level select picture cell 49 is wrongly drawn as '46': copy the 9 from the neighboring cell '59'"""
    for y in range(81, 89):
        for x in range(140, 148):
            cv.v[y * cv.w + x] = cv.v[(y + 11) * cv.w + x + 20]
            cv.c[y * cv.w + x] = cv.c[(y + 11) * cv.w + x + 20]


# ---------------------------------------------------------------------------
#  Editor icon screen: wall / box / goal / save / erase / load / test / exit
# ---------------------------------------------------------------------------
# Icons (56x66): back-screen position and Korean name.  The highlighted icons in icon_dat have the same shape
ICON_POS = {'A': (36, 16), 'B': (92, 34), 'C': (176, 9), 'D': (20, 99), 'E': (76, 105), 'F': (240, 47),
            'G': (228, 109), 'H': (148, 79)}
ICON_NAME = {'A': '벽', 'B': '상자', 'C': '목표', 'D': '저장', 'E': '지우기', 'F': '불러오기', 'G': '시험',
             'H': '나가기'}
ICON_CARD = '#c65a7c'
ICON_CARD_HI = '#f0a030'
ICON_TEXT = '#fff4dc'


# Picture colors per icon.  The original drew faces as a check pattern (two alternating values): a check is grouped into one face with one color.
#  kinds: s0..s3 = single value, dAB = A/B check.  (x0, y0, x1, y1) are coordinates inside the icon (56x66, inclusive), first match wins.
ICON_ART = {
    'A': [((5, 3, 18, 51), {'s3': '#c4603e', 's0': '#dccfb6'}),                       # bricks (white bricks, black joints)
          ((18, 4, 47, 50), {'s1': '#d98c5e', 's0': '#9a5236', 's3': '#f2caa0',       # wall being built: lit face
                             'd02': '#6e3626', 'd01': '#b87050', 'd12': '#8a4a34'})],  # shaded face
    'B': [((2, 4, 49, 53), {'d13': '#e2b47a', 'd12': '#b9814a', 'd01': '#6f4b2d', 'd02': '#8f3f59',
                            's0': '#3a2616', 's3': '#f0d6a8', 's1': '#d4a066'})],            # wooden crate
    'C': [((6, 24, 18, 41), {'s3': '#d6a462', 's0': '#5a3a20', 's1': '#8c9aa8'}),     # stacked goods
          ((33, 23, 46, 41), {'s3': '#d6a462', 's0': '#5a3a20', 's1': '#8c9aa8'}),
          ((6, 7, 45, 43), {'s3': '#f3ead6', 's2': '#b98a5e', 's1': '#8e9cab', 's0': '#3a3028'}),  # warehouse corridor
          ((3, 2, 48, 52), {'s3': '#e6decb', 's0': '#2a2420'})],
    'D': [((41, 2, 49, 53), {'d01': '#5e7384', 's1': '#8aa2b4', 's0': '#26303a', 's2': '#5e7384'}),  # side of the cabinet
          ((3, 2, 49, 53), {'s1': '#a9bccb', 's3': '#f4efe0', 's0': '#26303a'})],      # drawers (steel), papers
    'E': [((9, 2, 44, 25), {'s2': '#d6e9f3', 'd02': '#8fb2c6', 's0': '#2c3642', 's3': '#ffffff'}),  # glass lid
          ((6, 25, 48, 53), {'s3': '#e2e6ec', 's0': '#4a525c', 's1': '#a8dcf2', 's2': '#c85a6a'})],  # chrome body
    'F': [((2, 2, 49, 52), {'s3': '#fbf5e8', 's1': '#f39a3a', 's0': '#3a2418', 's2': '#cf6a34'})],  # goldfish card
    'G': [((5, 11, 47, 46), {'d13': '#e8d8a6', 's1': '#e8d8a6', 's3': '#e8d8a6', 's0': '#2e6a36',
                             's2': '#4e8a4a'})],                                        # maze: sand paths, hedges
    'H': [((3, 2, 7, 53), {'s1': '#9aa8b8', 's0': '#2c3440'}),                         # elevator door frame
          ((44, 2, 49, 53), {'s1': '#9aa8b8', 's0': '#2c3440', 's2': '#9aa8b8'}),
          ((8, 3, 43, 8), {'s3': '#eef2f6', 's1': '#b8c4d0', 's0': '#2c3440'}),
          ((8, 9, 43, 39), {'d02': '#9a6a46', 's2': '#9a6a46', 's0': '#2c2420'}),       # inner wooden wall
          ((8, 40, 43, 46), {'s1': '#c4ccd6', 's3': '#eef2f6', 's0': '#2c3440'}),
          ((8, 47, 43, 53), {'s1': '#8a6a50', 's2': '#6a4e3a', 's3': '#8a6a50', 's0': '#2c3440'})],  # rug
}
ICON_DEFAULT = {'s0': '#1e1a20', 's1': '#9cc8d8', 's2': '#b06080', 's3': '#f4f0e8'}
_icon_cache = {}


def _icon_normal(key):
    """Values of a normal icon (56x66) and card positions (where they differ from the highlighted icons ICON_DAT)"""
    if key in _icon_cache:
        return _icon_cache[key]
    import art, os
    x0, y0 = ICON_POS[key]
    vals = art.screen_values('icons')
    nv = [[vals[(y0 + y) * 320 + x0 + x] if x0 + x < 320 else 0 for x in range(56)] for y in range(66)]
    buf = open(os.path.join(art.ROOT, 'ICON_DAT'), 'rb').read()
    off = 0x59C + 'FHGEDCBA'.index(key) * 0x39C
    hv = []
    for y in range(66):
        hv += art.pixels(buf[off + y * 14:off + (y + 1) * 14])
    card = set((x, y) for y in range(66) for x in range(56) if nv[y][x] == 2 and hv[y * 56 + x] == 1)
    _icon_cache[key] = (nv, card)
    return nv, card


def icon_paint(cv, ox, oy, key, card_col):
    """Paint one icon (on the normal icon screen or a highlighted icon bitmap - both are split by the normal icon values)"""
    import art
    nv, card = _icon_normal(key)
    V = lambda x, y: nv[y][x] if 0 <= x < 56 and 0 <= y < 66 else -1
    cl = {}
    for y in range(66):
        for x in range(56):
            v = nv[y][x]
            l, r, u, d = V(x - 1, y), V(x + 1, y), V(x, y - 1), V(x, y + 1)
            if l == r == u == d and l not in (v, -1):
                cl[(x, y)] = 'd%d%d' % (min(v, l), max(v, l))
            else:
                cl[(x, y)] = 's%d' % v
    # check face edges: if two or more neighbors are the same check and my value is one of that check's values, join that face
    for _ in range(2):
        new = {}
        for (x, y), c in cl.items():
            if c[0] != 's' or (x, y) in card:
                continue
            cnt = {}
            for n in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                k = cl.get(n)
                if k and k[0] == 'd' and str(nv[y][x]) in k[1:] and n not in card:
                    cnt[k] = cnt.get(k, 0) + 1
            if cnt:
                k = max(cnt, key=cnt.get)
                if cnt[k] >= 2:
                    new[(x, y)] = k
        cl.update(new)
    for y in range(63):
        for x in range(52):
            X, Y = ox + x, oy + y
            if not (0 <= X < cv.w and 0 <= Y < cv.h):
                continue
            i = Y * cv.w + X
            if (x, y) in card:
                cv.c[i] = art.hexc(card_col)
                continue
            cls = cl[(x, y)]
            col = None
            for (x0, y0, x1, y1), m in ICON_ART.get(key, []):
                if x0 <= x <= x1 and y0 <= y <= y1 and cls in m:
                    col = m[cls]
                    break
            if col is None:
                if cls[0] == 'd':
                    a, b = int(cls[1]), int(cls[2])
                    col = art.mix(art.hexc(ICON_DEFAULT['s%d' % a]), art.hexc(ICON_DEFAULT['s%d' % b]), 0.5)
                else:
                    col = ICON_DEFAULT[cls]
            cv.c[i] = art.hexc(col)


def icon_rules(ox, oy, key, card, text=ICON_TEXT):
    """One icon (top left ox, oy)"""
    return [('func', lambda cv: icon_paint(cv, ox, oy, key, card))]


ICONS = [
    # background (cyan/white check) -> soft bluish gray, raised border -> steel
    ('map', (0, 0, 319, 199), {1: '#8a9cb8', 3: '#c8d4e4', 0: '#1c2028', 2: '#6a7890'}),
    ('blur', (12, 8, 300, 175), 1, (0, 2)),
    ('map', (0, 175, 319, 199), {1: '#7a8a9a', 3: '#b0bcc8', 0: '#2a3038'}),
    ('map', (300, 0, 319, 199), {1: '#7a8a9a', 3: '#b0bcc8', 0: '#2a3038'}),
] + sum((icon_rules(x, y, k, ICON_CARD) for k, (x, y) in ICON_POS.items()), [])

# ---------------------------------------------------------------------------
#  Inside the elevator: floor button panel (floor = level number), clear / OK
# ---------------------------------------------------------------------------
ELEV = [
    # left door (steel), right wall (dark wood panel)
    ('map', (0, 0, 146, 170), {1: ('h', '#c4ccd4', '#8e98a2'), 0: '#343a42', 3: '#e8ecf0', 2: '#8e98a2'}),
    ('map', (146, 0, 319, 172), {2: '#6a3e28', 0: '#4a2a1a', 1: '#b0b8c0', 3: '#e8ecf0'}),
    ('blur', (147, 0, 319, 170), 1, ()),
    # button panel (metal), buttons (brass), floor display window (red glow)
    ('map', (166, 4, 254, 112), {1: ('#d8dee4', '#a8b0b8'), 0: '#20242a', 3: '#f4f6f8', 2: '#e0b050'}),
    ('map', (198, 8, 226, 20), {2: '#401414'}),
    ('map', (194, 104, 228, 120), {1: '#a8b0b8', 2: '#401414', 0: '#20242a', 3: '#f4f6f8'}),
    # floor
    ('map', (0, 160, 146, 199), {1: '#6a4a38', 2: '#8a6048', 0: '#2a1a14', 3: '#d8c8b0'}),
    ('blur', (0, 170, 146, 199), 1, (0,)),
    ('map', (146, 165, 319, 199), {1: '#b0b8c0', 3: '#d8d0c4', 0: '#2a2420', 2: '#8a6048'}),
]

LABELS = {}                 # the original text is used as is (not replaced with Korean)

SCREENS = {
    'title': (['intro1', 'intro2'], TITLE),
    'lobby': (['lobby11', 'lobby12'], LOBBY),
    'players': (['players1', 'players2'], PLAYERS),
    'select': (['select1', 'select2', 'select3', 'select4'], SELECT),
    'tour': (['tour1', 'tour2'], TOUR),
    'pause': (['pause1', 'pause1a'], PAUSE),
    'icons': (['icons1', 'icons2'], ICONS),
    'elev': (['elev.bin'], ELEV),
}
