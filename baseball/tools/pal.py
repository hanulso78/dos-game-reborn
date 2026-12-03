# 256-color build palette (shared by BALL/SELECT): color ramps per material.  Index via P.idx('grass', k)
#   0 = black.  F0..FF are only used as 'uniform region' markers inside sprite pictures (bbvga.c replaces them with side colors)
#   -> the actual palette slots F0..FF are used for background colors such as sky/scoreboard.


def lerp(a, b, t):
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


def ramp3(c0, c1, c2, n):
    """dark c0 -> middle c1 -> light c2, n slots"""
    out = []
    for k in range(n):
        t = k / (n - 1) if n > 1 else 0
        out.append(lerp(c0, c1, t * 2) if t < 0.5 else lerp(c1, c2, (t - 0.5) * 2))
    return out


RAMPS = [
    # name, slot count, dark / middle / light
    ('grass', 24, (22, 52, 18), (70, 128, 40), (170, 214, 92)),
    ('dirt', 16, (60, 38, 22), (150, 102, 60), (226, 190, 140)),
    ('asphalt', 16, (26, 28, 34), (78, 80, 88), (160, 160, 166)),
    ('chalk', 8, (170, 168, 156), (224, 222, 210), (255, 255, 248)),
    ('rubber', 8, (6, 6, 8), (34, 34, 38), (110, 110, 118)),
    ('wood', 16, (52, 22, 16), (150, 62, 42), (236, 150, 104)),
    ('sky', 8, (66, 120, 214), (120, 170, 240), (206, 230, 255)),
    ('skin0', 4, (178, 120, 88), (238, 186, 150), (255, 226, 200)),     # fair
    ('skin1', 4, (150, 92, 58), (214, 150, 104), (246, 196, 150)),      # tanned
    ('skin2', 4, (96, 56, 32), (160, 104, 64), (212, 156, 108)),        # brown
    ('skin3', 4, (52, 30, 20), (104, 64, 42), (162, 112, 80)),          # dark
    ('hair0', 4, (12, 10, 12), (40, 34, 36), (96, 86, 90)),             # black
    ('hair1', 4, (48, 26, 12), (104, 62, 30), (170, 116, 64)),          # brown
    ('hair2', 4, (150, 106, 36), (222, 180, 84), (255, 238, 160)),      # blond
    ('hair3', 4, (110, 34, 14), (190, 82, 36), (240, 140, 82)),         # red
    ('teamA', 8, (14, 30, 96), (40, 90, 200), (160, 200, 255)),         # one side, batting/fielding (blue)
    ('teamB', 8, (96, 10, 14), (206, 36, 40), (255, 150, 130)),         # other side (red)
    ('jeans', 8, (22, 30, 58), (54, 76, 128), (130, 156, 206)),
    ('white', 8, (120, 124, 132), (206, 208, 212), (255, 255, 255)),
    ('bat', 8, (86, 50, 20), (184, 128, 64), (250, 222, 160)),
    ('ball', 4, (170, 166, 150), (230, 228, 216), (255, 255, 252)),
    ('stitch', 2, (170, 30, 30), (200, 40, 40), (240, 70, 60)),
    ('glove', 8, (58, 28, 12), (140, 78, 32), (224, 158, 90)),
    ('bush', 8, (10, 34, 12), (36, 86, 32), (98, 150, 64)),
    ('tuft', 8, (96, 130, 40), (170, 196, 70), (236, 240, 150)),
    ('ui', 8, (8, 12, 10), (22, 30, 26), (48, 60, 54)),                 # scoreboard blackboard
    ('led', 6, (150, 90, 10), (250, 190, 40), (255, 248, 190)),         # scoreboard text
    ('red', 6, (110, 16, 16), (210, 40, 36), (255, 130, 110)),          # sign red
    ('stone', 6, (80, 80, 84), (150, 150, 150), (220, 220, 214)),       # birdbath stone
    ('water', 4, (30, 80, 160), (70, 140, 220), (170, 220, 255)),
    ('shade', 8, (0, 0, 0), (20, 22, 26), (46, 48, 54)),                # shadow/darkness
]


# SELECT (team selection) screen palette: brick buildings, title logo, face photos
RAMPS_SEL = [
    ('brick', 12, (70, 22, 14), (158, 62, 38), (226, 132, 96)),
    ('mortar', 4, (96, 90, 84), (150, 144, 136), (196, 190, 180)),
    ('paint', 10, (60, 8, 10), (150, 22, 26), (236, 96, 86)),        # red paint on window frames/railings
    ('wood', 12, (54, 30, 14), (140, 88, 44), (222, 176, 118)),      # doors, stairs, awnings
    ('glass', 8, (8, 14, 30), (34, 58, 96), (150, 190, 226)),        # window glass (sky reflection)
    ('lamp', 6, (120, 80, 20), (220, 170, 70), (255, 240, 180)),     # lit windows
    ('green', 10, (8, 44, 18), (36, 128, 52), (150, 224, 130)),      # green clothes, flower pots
    ('skin0', 4, (178, 120, 88), (238, 186, 150), (255, 226, 200)),
    ('skin1', 4, (150, 92, 58), (214, 150, 104), (246, 196, 150)),
    ('skin2', 4, (96, 56, 32), (160, 104, 64), (212, 156, 108)),
    ('skin3', 4, (52, 30, 20), (104, 64, 42), (162, 112, 80)),
    ('hair0', 4, (12, 10, 12), (40, 34, 36), (96, 86, 90)),
    ('hair1', 4, (48, 26, 12), (104, 62, 30), (170, 116, 64)),
    ('hair2', 4, (150, 106, 36), (222, 180, 84), (255, 238, 160)),
    ('denim', 6, (20, 30, 60), (50, 76, 130), (130, 160, 210)),
    ('shirt', 6, (120, 20, 30), (220, 60, 60), (255, 170, 150)),
    ('gold', 12, (110, 50, 6), (230, 150, 30), (255, 250, 190)),     # title BASEBALL
    ('bronze', 8, (30, 12, 4), (100, 50, 20), (170, 100, 50)),       # title 3-D side faces
    ('ruby', 10, (70, 4, 10), (200, 20, 34), (255, 150, 150)),       # title Street Sports
    ('night', 10, (2, 2, 10), (14, 18, 52), (44, 60, 120)),          # sky behind the title
    ('sky', 8, (66, 120, 214), (120, 170, 240), (206, 230, 255)),
    ('bgA', 8, (16, 60, 90), (40, 130, 170), (150, 220, 240)),       # behind faces (teal)
    ('bgB', 8, (90, 36, 10), (200, 110, 40), (255, 210, 140)),       # behind faces (sunset)
    ('brass', 8, (60, 40, 10), (170, 120, 40), (255, 230, 150)),     # photo frame
    ('silver', 8, (60, 62, 70), (150, 152, 160), (240, 242, 250)),   # coin, computer
    ('grass', 8, (22, 52, 18), (70, 128, 40), (170, 214, 92)),
    ('asphalt', 6, (26, 28, 34), (78, 80, 88), (160, 160, 166)),
    ('dirt', 6, (60, 38, 22), (150, 102, 60), (226, 190, 140)),
    ('white', 6, (120, 124, 132), (206, 208, 212), (255, 255, 255)),
    ('text', 6, (120, 90, 20), (230, 190, 60), (255, 250, 200)),     # text (BIOS text uses fallback colors)
    ('shade', 6, (0, 0, 0), (20, 22, 26), (46, 48, 54)),
]


class Palette:
    def __init__(self, ramps=None):
        self.rgb = [(0, 0, 0)]
        self.base = {}
        for name, n, a, b, c in (ramps or RAMPS):
            self.base[name] = (len(self.rgb), n)
            self.rgb += ramp3(a, b, c, n)
        assert len(self.rgb) <= 240, len(self.rgb)
        while len(self.rgb) < 256:
            self.rgb.append((255, 0, 255))

    def idx(self, name, k):
        b, n = self.base[name]
        k = int(round(k))
        return b + max(0, min(n - 1, k))

    def n(self, name):
        return self.base[name][1]

    def frac(self, name, t):
        """t 0..1 -> slot of that ramp"""
        b, n = self.base[name]
        return b + max(0, min(n - 1, int(t * (n - 1) + 0.5)))

    def flat(self):
        out = []
        for c in self.rgb:
            out += list(c)
        return out


P = Palette()
PS = Palette(RAMPS_SEL)
if __name__ == '__main__':
    print(len([c for c in P.rgb if c != (255, 0, 255)]), 'colours used')
    for k, v in P.base.items():
        print(k, v)
