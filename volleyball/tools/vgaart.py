# VGA 256색 판 그림 만들기 -> vgadata.c (+ tools/vga_sheet.png 미리 보기)
#   python tools/vgaart.py
# 원본 AV.DAT 의 CGA 그림 모양을 그대로 따라가되 색을 새로 입힌다:
#   선수: 청록/자홍 디더 = 원작자가 넣은 명암 -> 부드러운 입체 명암, 눈 흰자, 입 속, 주황 다리, 테두리
#   공:   회색 가죽 + 검은 솔기 -> 흰 가죽 구(球) 명암 + 파란 솔기
#   그물 기둥, 바닷가 배경 (하늘, 해, 구름, 바다, 모래), 위 띠
import os, struct, math, random
import numpy as np
from PIL import Image

R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
dat = open(os.path.join(R, 'AV.DAT'), 'rb').read()
SIZES = [('edgeL', 0x46), ('edgeR', 0x46), ('edgeTB', 0x1a),
         ('p2_0', 0x10a), ('p2_1', 0x10a), ('p2_2', 0x132), ('p2_3', 0x132),
         ('p1_0', 0x10a), ('p1_1', 0x10a), ('p1_2', 0x132), ('p1_3', 0x132),
         ('net', 0xca)] + [('big%d' % i, 0x146) for i in range(4)] + [('ball%d' % i, 0xb6) for i in range(4)]
ORIG = {}
o = 0
for nm, n in SIZES:
    w, h = struct.unpack('<HH', dat[o:o + 4])
    bw = (w + 4) >> 2
    a = np.zeros((h + 1, w + 1), np.uint8)
    for y in range(h + 1):
        for x in range(w + 1):
            b = dat[o + 4 + y * bw + x // 4]
            a[y, x] = (b >> (6 - 2 * (x & 3))) & 3
    ORIG[nm] = a
    o += n

TRANS = (255, 0, 255)       # 투명 자리 (나중에 번호 0)


def clamp(v, lo=0, hi=255):
    return max(lo, min(hi, int(round(v))))


def mix(c1, c2, t):
    return tuple(clamp(a + (b - a) * t) for a, b in zip(c1, c2))


def ramp(stops, t):
    t = min(1, max(0, t))
    for i in range(len(stops) - 1):
        t0, c0 = stops[i]
        t1, c1 = stops[i + 1]
        if t <= t1:
            return mix(c0, c1, (t - t0) / (t1 - t0) if t1 > t0 else 0)
    return stops[-1][1]


def flood_outside(mask_open):
    """mask_open 이 True 인 칸을 따라 가장자리에서 닿는 곳"""
    h, w = mask_open.shape
    out = np.zeros_like(mask_open)
    st = [(y, x) for y in range(h) for x in (0, w - 1)] + [(y, x) for x in range(w) for y in (0, h - 1)]
    while st:
        y, x = st.pop()
        if 0 <= y < h and 0 <= x < w and mask_open[y, x] and not out[y, x]:
            out[y, x] = True
            st += [(y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)]
    return out


def components(mask):
    h, w = mask.shape
    lab = np.zeros((h, w), int)
    n = 0
    for y in range(h):
        for x in range(w):
            if mask[y, x] and not lab[y, x]:
                n += 1
                st = [(y, x)]
                while st:
                    cy, cx = st.pop()
                    if 0 <= cy < h and 0 <= cx < w and mask[cy, cx] and not lab[cy, cx]:
                        lab[cy, cx] = n
                        st += [(cy + 1, cx), (cy - 1, cx), (cy, cx + 1), (cy, cx - 1)]
    return lab, n


def blur(a, r):
    k = 2 * r + 1
    p = np.pad(a.astype(float), r, mode='edge')
    out = np.zeros(a.shape)
    for dy in range(k):
        for dx in range(k):
            out += p[dy:dy + a.shape[0], dx:dx + a.shape[1]]
    return out / (k * k)


def dist_in(mask):
    """마스크 안에서 가장자리까지 거리 (4 방향 BFS)"""
    h, w = mask.shape
    d = np.full((h, w), 999, int)
    q = []
    for y in range(h):
        for x in range(w):
            if mask[y, x] and (y == 0 or x == 0 or y == h - 1 or x == w - 1 or
                               not mask[y - 1, x] or not mask[y + 1, x] or not mask[y, x - 1] or not mask[y, x + 1]):
                d[y, x] = 1
                q.append((y, x))
    i = 0
    while i < len(q):
        y, x = q[i]
        i += 1
        for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
            if 0 <= ny < h and 0 <= nx < w and mask[ny, nx] and d[ny, nx] > d[y, x] + 1:
                d[ny, nx] = d[y, x] + 1
                q.append((ny, nx))
    d[~mask] = 0
    return d


BODY = [  # (어둠, 몸, 밝음, 반짝)
    [(0, (10, 40, 90)), (0.35, (20, 110, 170)), (0.7, (60, 190, 220)), (1, (190, 250, 255))],   # 왼쪽: 청록
    [(0, (70, 10, 60)), (0.35, (160, 30, 120)), (0.7, (230, 90, 170)), (1, (255, 205, 235))],   # 오른쪽: 자홍
]
OUTLINE = [(5, 18, 45), (40, 5, 30)]


def make_player(a, side, blink=False):
    h, w = a.shape
    col = a > 0
    outside = flood_outside(a == 0)
    holes = (a == 0) & ~outside                     # 몸 안의 검은 곳: 입 속, 눈동자
    gray = a == 3
    lab, n = components(gray)
    body = (a == 1) | (a == 2)
    body_rows = np.where(body.any(axis=1))[0]
    bot = body_rows.max()
    legs = np.zeros_like(gray)
    eye = np.zeros_like(gray)
    for i in range(1, n + 1):
        ys, xs = np.where(lab == i)
        if ys.mean() > bot - 3:
            legs[lab == i] = True
        else:
            eye[lab == i] = True
    solid = body | holes | eye                       # 몸 전체 (명암 바탕)
    cyan = blur((a == 1).astype(float), 2)
    mag = blur((a == 2).astype(float), 2)
    lightfrac = cyan / np.maximum(cyan + mag, 1e-6)
    d = dist_in(solid)
    dmax = max(1, d.max())
    ys, xs = np.where(solid)
    cy, cx = ys.mean(), xs.mean()
    # 눈 감은 그림: 눈(흰자+눈동자) 자리를 몸 색 눈꺼풀로 덮고 가운데 아래에 감은 선
    lid = np.zeros_like(eye)
    if blink and eye.any():
        # 가장 큰 흰자 덩어리만 진짜 눈 (주둥이 끝의 작은 흰 점은 그대로 둔다)
        elab, en = components(eye)
        big_ = max(range(1, en + 1), key=lambda k: (elab == k).sum())
        eye1 = elab == big_
        eys, exs = np.where(eye1)
        y0, y1, x0, x1 = eys.min(), eys.max(), exs.min(), exs.max()
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if eye1[y, x] or holes[y, x]:
                    lid[y, x] = True
        lidline = (y0 + y1 + 1) // 2 + 1
    img = Image.new('RGB', (w + 2, h + 2), TRANS)
    px = img.load()
    for y in range(h):
        for x in range(w):
            c = None
            if lid[y, x]:
                ex = np.where(lid[y])[0]
                edge = x == ex.min() or x == ex.max()
                if y == lidline or (y == lidline - 1 and edge):
                    c = OUTLINE[side]
                else:
                    c = ramp(BODY[side], 0.62 - 0.15 * (y - lidline) / 4)
            elif body[y, x]:
                t = 0.30 + 0.45 * lightfrac[y, x] + 0.25 * min(1, d[y, x] / dmax * 1.6)
                t -= 0.12 * ((x - cx) / w * (1 if side == 0 else -1)) + 0.25 * (y - cy) / h
                c = ramp(BODY[side], t)
                # 반짝이는 점 (왼쪽 위)
                hx, hy = cx + (-0.22 if side == 0 else 0.22) * w, cy - 0.28 * h
                if (x - hx) ** 2 + (y - hy) ** 2 < 5:
                    c = mix(c, (255, 255, 255), 0.55)
            elif eye[y, x]:
                c = (245, 245, 250) if y > 0 else (220, 220, 230)
            elif holes[y, x]:
                # 입 속 / 눈동자: 눈 곁이면 까맣게, 아니면 짙은 빨강
                near_eye = eye[max(0, y - 2):y + 3, max(0, x - 2):x + 3].any()
                c = (15, 10, 20) if near_eye else ramp([(0, (60, 0, 15)), (1, (150, 20, 40))], (y - cy) / h + 0.5)
            elif legs[y, x]:
                c = (255, 170, 40) if not legs[min(h - 1, y + 1), x] else (230, 130, 20)
            if c:
                px[x + 1, y + 1] = c
    # 테두리
    full = np.zeros((h + 2, w + 2), bool)
    full[1:-1, 1:-1] = solid | legs
    for y in range(h + 2):
        for x in range(w + 2):
            if not full[y, x]:
                nb = full[max(0, y - 1):y + 2, max(0, x - 1):x + 2]
                if nb.any() and (full[max(0, y - 1):y + 2, x].any() or full[y, max(0, x - 1):x + 2].any()):
                    px[x, y] = OUTLINE[side] if not (legs[min(h - 1, max(0, y - 1)), min(w - 1, max(0, x - 1))]) else (90, 40, 0)
    return img, -1, -1


def _rot(axis, ang):
    x, y, z = axis
    n = math.sqrt(x * x + y * y + z * z)
    x, y, z = x / n, y / n, z / n
    c, s_ = math.cos(ang), math.sin(ang)
    C = 1 - c
    return np.array([[c + x * x * C, x * y * C - z * s_, x * z * C + y * s_],
                     [y * x * C + z * s_, c + y * y * C, y * z * C - x * s_],
                     [z * x * C - y * s_, z * y * C + x * s_, c + z * z * C]])


def ball_pattern(q):
    """배구공 무늬: 정육면체 여섯 면에 세 줄씩 (면마다 줄 방향이 X->Z, Y->X, Z->Y 로 돈다).
       돌려주는 값: (솔기까지 거리, 가운데 줄인가)"""
    ax = [abs(v) for v in q]
    i = max(range(3), key=lambda k: ax[k])
    j = (i + 2) % 3                                 # 이 면에서 줄을 가르는 축
    other = [k for k in range(3) if k != i]
    edge = min(ax[i] - ax[k] for k in other)        # 면 경계까지
    u = q[j] / ax[i]                                # -1..1
    strip = min(abs(u - 1 / 3.0), abs(u + 1 / 3.0))
    return min(edge * 1.4, strip * ax[i]), abs(u) < 1 / 3.0


def make_ball(a, frame=0):
    """공: 원본 그림 자리에 꼭 맞는 매끈한 타원 + 3D 로 계산한 배구공 무늬.
       도는 축은 (1,1,1) - 무늬가 120 도마다 같아서 네 장면 x 30 도 = 한 바퀴처럼 이어진다."""
    h, w = a.shape
    ys, xs = np.where(a > 0)
    x0, x1, y0, y1 = xs.min(), xs.max() + 1, ys.min(), ys.max() + 1
    cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    rx, ry = (x1 - x0) / 2, (y1 - y0) / 2
    R = _rot((1, 1, 1), -frame * math.radians(30)) @ _rot((1, 0, 0), math.radians(25)) @ _rot((0, 1, 0), math.radians(-20))
    SS = 4
    img = Image.new('RGB', (w + 2, h + 2), TRANS)
    px = img.load()
    cov = np.zeros((h + 2, w + 2))
    for y in range(-1, h + 1):
        for x in range(-1, w + 1):
            n = 0
            for sy in range(SS):
                for sx in range(SS):
                    if ((x + (sx + .5) / SS - cx) / rx) ** 2 + ((y + (sy + .5) / SS - cy) / ry) ** 2 <= 1:
                        n += 1
            cov[y + 1, x + 1] = n / SS / SS
    inside = cov >= 0.4
    for y in range(h + 2):
        for x in range(w + 2):
            if not inside[y, x]:
                continue
            ring = cov[y, x] < 0.999 or not (inside[y - 1, x] and inside[y + 1, x] and inside[y, x - 1] and inside[y, x + 1])
            ox_, oy_ = x - 1, y - 1
            nx, ny = (ox_ + 0.5 - cx) / rx, (oy_ + 0.5 - cy) / ry
            nz = math.sqrt(max(0, 1 - nx * nx - ny * ny))
            lit = max(0, -0.45 * nx - 0.55 * ny + 0.70 * nz)
            spec = lit ** 12
            if ring:
                px[x, y] = (40, 45, 80) if cov[y, x] > 0.7 else (70, 78, 120)
                continue
            # 픽셀 안 3x3 표본으로 솔기 덮임 정도
            seam_n, mid_n = 0, 0
            for sy in range(3):
                for sx in range(3):
                    tx = (ox_ + (sx + .5) / 3 - cx) / rx
                    ty = (oy_ + (sy + .5) / 3 - cy) / ry
                    tz = math.sqrt(max(0, 1 - tx * tx - ty * ty))
                    q = R @ np.array([tx, -ty, tz])
                    d, mid = ball_pattern(q)
                    if d < 0.045:
                        seam_n += 1
                    if mid:
                        mid_n += 1
            base = ramp([(0, (120, 125, 150)), (0.55, (215, 215, 225)), (1, (255, 252, 240))], lit)
            if mid_n >= 5:                          # 가운데 줄: 옅은 노랑
                base = ramp([(0, (140, 120, 60)), (0.55, (235, 210, 110)), (1, (255, 245, 180))], lit)
            base = mix(base, (255, 255, 255), spec)
            if seam_n >= 3:
                c = ramp([(0, (20, 40, 110)), (1, (70, 110, 210))], lit)
                if seam_n < 6:
                    c = mix(c, base, 0.35)
            else:
                c = base
            px[x, y] = c
    return img, -1, -1


def make_net():
    h = 98
    img = Image.new('RGB', (6, h + 4), TRANS)
    px = img.load()
    for y in range(h + 4):
        for x in range(6):
            t = [0.25, 0.6, 0.95, 0.8, 0.5, 0.25][x]
            c = ramp([(0, (60, 60, 75)), (0.6, (170, 175, 190)), (1, (245, 245, 255))], t)
            if y < 4:                       # 꼭대기 머리
                c = ramp([(0, (140, 20, 20)), (1, (255, 110, 90))], t)
            elif 14 <= y < 18 or 30 <= y < 34:
                c = mix(c, (230, 60, 50), 0.6)
            px[x, y] = c
    return img, -1, -4


SUN_X, HORIZON = 62, 128
CLOUDS = ((200, 40, 1.0, 28), (265, 70, 0.7, 40), (120, 90, 0.6, 52), (30, 100, 0.5, 68))   # x, y, 크기, 한 점 옮길 틀 수


def sky_at(y):
    return ramp([(0, (40, 70, 160)), (0.55, (110, 150, 220)), (0.85, (235, 185, 180)), (1, (250, 212, 170))],
                (y - 11) / (HORIZON - 11))


def shore_at(x):                        # 물가 선: 물결 모양으로 들쭉날쭉
    return 150 + 2.2 * math.sin(x / 23.0) + 1.3 * math.sin(x / 8.5 + 1.0)


def make_cloud(cx, cy, s):
    """구름 하나 (하늘 색 위에 흰색 80%).  하늘은 가로로 같은 색이라 옆으로 옮겨도 맞는다"""
    pts = {}
    for (dx, dy, r) in ((0, 0, 10), (12, 2, 8), (-11, 3, 7), (5, -5, 7), (22, 5, 5), (-20, 6, 4)):
        ox, oy, rr = cx + dx * s * 1.4, cy + dy * s, r * s * 1.3
        for y in range(int(oy - rr), int(oy + rr) + 1):
            for x in range(int(ox - rr * 1.4), int(ox + rr * 1.4) + 1):
                if 11 <= y < HORIZON:
                    d = math.hypot((x - ox) / 1.4, y - oy)
                    if d < rr:
                        shade = 0.85 + 0.15 * (oy - y) / rr
                        c = mix(pts.get((x, y), sky_at(y)), tuple(clamp(250 * shade) for _ in range(3)), 0.8)
                        pts[(x, y)] = c
    x0 = min(x for x, y in pts); y0 = min(y for x, y in pts)
    x1 = max(x for x, y in pts); y1 = max(y for x, y in pts)
    img = Image.new('RGB', (x1 - x0 + 1, y1 - y0 + 1), TRANS)
    for (x, y), c in pts.items():
        img.putpixel((x - x0, y - y0), c)
    return img, x0 - int(cx), y0 - int(cy)


def make_background():
    random.seed(1988)
    W, H = 320, 200
    img = Image.new('RGB', (W, H))
    px = img.load()
    horizon = HORIZON

    for y in range(H):
        for x in range(W):
            sh = shore_at(x)
            if y < 11:                      # 위 띠
                c = ramp([(0, (18, 16, 40)), (1, (36, 30, 70))], y / 10)
            elif y < horizon:               # 하늘: 수평선 쪽은 옅은 노을
                c = ramp([(0, (40, 70, 160)), (0.55, (110, 150, 220)), (0.85, (235, 185, 180)), (1, (250, 212, 170))],
                         (y - 11) / (horizon - 11))
            elif y < sh - 1:                # 바다: 노을이 비친 먼 바다 -> 짙은 파랑 -> 옥빛 얕은 물
                t = (y - horizon) / (sh - 1 - horizon)
                c = ramp([(0, (205, 180, 185)), (0.10, (140, 145, 185)), (0.30, (70, 110, 170)),
                          (0.55, (45, 115, 170)), (0.80, (55, 160, 180)), (1, (105, 200, 195))], t)
                # 물결 빛: 짧은 가로 줄, 위쪽은 노을빛, 아래는 하얗게
                if (x + 3 * y) % 9 < 3 and random.random() < 0.18 * (1 - 0.5 * t):
                    c = mix(c, mix((255, 205, 175), (225, 245, 250), t), 0.30)
            elif y < sh + 1:                # 파도 거품
                c = mix((110, 200, 195), (245, 248, 240), 0.55 + 0.45 * random.random())
            elif y < sh + 6:                # 젖은 모래 -> 마른 모래
                t = (y - sh - 1) / 5
                c = ramp([(0, (190, 170, 135)), (1, (245, 220, 158))], t)
                if random.random() < 0.06:
                    c = mix(c, (250, 250, 240), 0.5)
            else:                           # 모래
                t = (y - 150) / (H - 150)
                c = ramp([(0, (248, 223, 160)), (1, (218, 175, 110))], t)
                n = random.random()
                if n < 0.07:
                    c = mix(c, (180, 135, 80), 0.4)
                elif n < 0.12:
                    c = mix(c, (255, 250, 222), 0.45)
            px[x, y] = c
    # 수평선: 옅은 빛 한 줄
    for x in range(W):
        px[x, horizon] = mix(px[x, horizon], (255, 225, 200), 0.5)
    # 해: 부드러운 가장자리의 원판 + 빛을 더하는(스크린) 두 겹 햇무리 - 파랑과 섞여 회색이 되지 않게
    sx, sy = SUN_X, 58

    def screen(c, l, t):
        return tuple(clamp(255 - (255 - v) * (1 - t * w_ / 255.0)) for v, w_ in zip(c, l))
    for y in range(11, horizon):
        for x in range(W):
            d = math.hypot(x - sx, (y - sy) * 1.2)
            c = px[x, y]
            g = 0.62 * math.exp(-max(0.0, d - 11) / 7.5) + 0.22 * math.exp(-d / 38.0)
            c = screen(c, (255, 222, 160), min(1.0, g))
            if d < 12.5:
                disk = ramp([(0, (255, 252, 232)), (0.6, (255, 246, 200)), (1, (255, 232, 160))], d / 12.5)
                edge = min(1.0, max(0.0, 12.5 - d))    # 가장자리 한 점은 반쯤
                c = mix(c, disk, edge)
            px[x, y] = c
    # 해 아래 금빛 길 (바탕).  수평선 가까이는 좁고 밝게, 가까운 물일수록 넓고 옅게.
    # 가로 줄 결을 살리려고 한 줄 걸러 조금 약하게.  반짝이는 조각은 vga.c 가 그린다.
    for y in range(horizon + 1, 152):
        k = (y - horizon) / 22.0
        half = 2.5 + 11.0 * k
        for x in range(max(0, int(SUN_X - 3 * half)), min(W, int(SUN_X + 3 * half) + 1)):
            if y >= shore_at(x) - 1:
                continue
            d = (x - SUN_X) / half
            a = 0.50 * math.exp(-d * d) * (1.0 - 0.45 * k) * (0.75 if y % 2 else 1.0)
            px[x, y] = mix(px[x, y], (255, 205, 140), a)
    for x in range(SUN_X - 9, SUN_X + 10):         # 수평선에 해가 닿는 자리
        px[x, horizon] = mix(px[x, horizon], (255, 240, 200), 0.8 * (1 - abs(x - SUN_X) / 10))
    # 구름은 vga.c 가 움직이며 그린다 (make_cloud)
    # 경기장 테두리 밖은 어둡게, 테두리 선
    for y in range(11, H):
        for x in list(range(0, 3)) + list(range(313, 320)):
            px[x, y] = mix(px[x, y], (0, 0, 0), 0.6)
    return img


# ---- 모으기 ----
sprites = {}
for side, pre in ((0, 'p1'), (1, 'p2')):
    for p in range(4):
        sprites['%s_%d' % (pre, p)] = make_player(ORIG['%s_%d' % (pre, p)], side)
        sprites['%sb%d' % (pre, p)] = make_player(ORIG['%s_%d' % (pre, p)], side, True)
for i in range(4):
    sprites['ball%d' % i] = make_ball(ORIG['ball%d' % i], i)
sprites['net'] = make_net()
for i, (cx, cy, sc, sp) in enumerate(CLOUDS):
    sprites['cloud%d' % i] = make_cloud(cx, cy, sc)
bg = make_background()

# 모든 색을 한 팔레트로 (0 = 검정/투명, 240.. = 글자/막대 용)
RESERVED = [(255, 238, 150), (20, 18, 40), (255, 255, 255), (60, 30, 0),
            (255, 190, 60), (250, 160, 40), (240, 130, 30), (225, 105, 20),
            (210, 90, 10), (230, 230, 240), (120, 120, 140), (130, 220, 255)]
allpix = [bg]
for nm, (im, ox, oy) in sprites.items():
    allpix.append(im)
tot_w = sum(i.width for i in allpix)
big = Image.new('RGB', (tot_w, max(i.height for i in allpix)), (0, 0, 0))
x = 0
for i in allpix:
    big.paste(i, (x, 0))
    x += i.width
# 그림자 색도 팔레트에 들어가게: 배경을 어둡게 한 것도 넣는다
dark = bg.point(lambda v: int(v * 0.55))
# 바다 반짝임 색도 (vga_glint/glint2/spark 가 가까운 색을 찾을 수 있게)
sea = bg.crop((0, HORIZON, 320, 152))
glints = [Image.blend(sea, Image.new('RGB', sea.size, c), a) for c, a in
          (((255, 240, 190), 0.85), ((255, 215, 140), 0.55), ((240, 252, 255), 0.7))]
sky = bg.crop((0, 11, 320, HORIZON))           # 하늘·햇무리에 색을 넉넉히 (띠 무늬 줄이기)
big2 = Image.new('RGB', (big.width + dark.width + 320 + 320 * 3, max(big.height, 3 * sea.height)))
for k in range(3):
    big2.paste(sky, (big.width + dark.width + 320 + 320 * k, 0))
big2.paste(big, (0, 0))
big2.paste(dark, (big.width, 0))
for k, g in enumerate(glints):
    big2.paste(g, (big.width + dark.width, k * sea.height))
# 햇빛 받은 구름 색 (vga_cloudlit): 구름 그림을 금빛으로 밝힌 것도 팔레트에
cx_ = 0
for i in range(len(CLOUDS)):
    cim = sprites['cloud%d' % i][0]
    lit_ = Image.new('RGB', cim.size)
    lit_.putdata([c if c == TRANS else mix(c, (255, 238, 195), 0.45) for c in cim.get_flattened_data()])
    lit2 = Image.new('RGB', (big2.width, big2.height + cim.height))
    lit2.paste(big2, (0, 0))
    lit2.paste(lit_, (cx_, big2.height))
    big2 = lit2
    cx_ += cim.width
arr = np.array(big2).reshape(-1, 3)
mask = ~((arr[:, 0] == 255) & (arr[:, 1] == 0) & (arr[:, 2] == 255))
src = Image.fromarray(arr[mask].reshape(1, -1, 3).astype(np.uint8))
q = src.quantize(colors=238, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
qp = q.getpalette()[:238 * 3]
pal = [(0, 0, 0)] + [tuple(qp[i * 3:i * 3 + 3]) for i in range(238)]
pal += [(0, 0, 0)] * (240 - len(pal))
pal += RESERVED
pal += [(0, 0, 0)] * (256 - len(pal))
P = np.array(pal[1:239], float)


def nearest(c):
    d = ((P - np.array(c, float)) ** 2).sum(1)
    return 1 + int(d.argmin())


cache = {}


def idx(c):
    if c not in cache:
        cache[c] = nearest(c)
    return cache[c]


BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def dither_bg(img):
    """하늘(y 11..127)만 약한 4x4 격자 디더 (+-4): 이웃 색끼리만 섞여 띠 무늬가 흐려진다"""
    out = bytearray()
    data = list(img.get_flattened_data())
    for y in range(200):
        for x in range(320):
            c = data[y * 320 + x]
            if 11 <= y < HORIZON:
                t = (BAYER[y & 3][x & 3] - 7.5) / 16 * 8
                c = tuple(clamp(v + t) for v in c)
            out.append(idx(c))
    return bytes(out)


bgi = dither_bg(bg)
shade = bytes([0] + [idx(tuple(int(v * 0.55) for v in pal[i])) if 1 <= i < 239 else i for i in range(1, 256)])
# 바다 반짝임: 해 빛 (금빛 진하게 / 옅게), 물결 반짝 (흰빛)
glint = bytes([0] + [idx(mix(pal[i], (255, 240, 190), 0.85)) if 1 <= i < 239 else i for i in range(1, 256)])
glint2 = bytes([0] + [idx(mix(pal[i], (255, 215, 140), 0.55)) if 1 <= i < 239 else i for i in range(1, 256)])
cloudlit = bytes([0] + [idx(mix(pal[i], (255, 238, 195), 0.45)) if 1 <= i < 239 else i for i in range(1, 256)])
spark = bytes([0] + [idx(mix(pal[i], (240, 252, 255), 0.7)) if 1 <= i < 239 else i for i in range(1, 256)])


def cspr(name, im, ox, oy):
    d = bytes(0 if c == TRANS else idx(c) for c in im.get_flattened_data())
    return name, im.width, im.height, ox, oy, d


out = ['/* vgadata.c - tools/vgaart.py 가 만든 VGA 256색 판 그림 (손대지 말 것) */', '#include "vga.h"', '']


def carr(name, data, typ='u8'):
    s = ['const %s %s[%d] = {' % (typ, name, len(data))]
    for i in range(0, len(data), 24):
        s.append('    ' + ','.join(str(b) for b in data[i:i + 24]) + ',')
    s.append('};')
    return s


out += carr('vga_pal', bytes(v >> 2 for c in pal for v in c))
out += carr('vga_bg', bgi)
out += carr('vga_shade', shade)
out += carr('vga_glint', glint)
out += carr('vga_glint2', glint2)
out += carr('vga_spark', spark)
out += carr('vga_cloudlit', cloudlit)
out += carr('vga_wave', bytes(idx(c) for c in ((95, 195, 195), (130, 210, 205), (245, 248, 240), (205, 225, 220), (195, 172, 135), (215, 190, 145))))
out += carr('vga_shore', bytes(int(round(shore_at(x))) for x in range(320)))
out.append('const short vga_cloud[%d][3] = {' % len(CLOUDS))
for cx, cy, sc, sp in CLOUDS:
    out.append('    { %d, %d, %d },' % (cx, cy, sp))
out.append('};')
spr = [cspr('p1_%d' % i, *sprites['p1_%d' % i]) for i in range(4)] + \
      [cspr('p2_%d' % i, *sprites['p2_%d' % i]) for i in range(4)] + \
      [cspr('ball%d' % i, *sprites['ball%d' % i]) for i in range(4)] + [cspr('net', *sprites['net'])] +       [cspr('p1b%d' % i, *sprites['p1b%d' % i]) for i in range(4)] +       [cspr('p2b%d' % i, *sprites['p2b%d' % i]) for i in range(4)] + \
      [cspr('cloud%d' % i, *sprites['cloud%d' % i]) for i in range(len(CLOUDS))]
for nm, w, h, ox, oy, d in spr:
    out += carr('px_' + nm, d)
out.append('const vspr vga_spr[%d] = {' % len(spr))
for nm, w, h, ox, oy, d in spr:
    out.append('    { %d, %d, %d, %d, px_%s },' % (w, h, ox, oy, nm))
out.append('};')
open(os.path.join(R, 'vgadata.c'), 'w', encoding='utf-8').write('\n'.join(out) + '\n')

# 미리 보기
sheet = Image.new('RGB', (320, 200))
sheet.putdata([pal[i] for i in bgi])


def paste(nm, x, y):
    for n, w, h, ox, oy, d in spr:
        if n == nm:
            for j in range(h):
                for i in range(w):
                    if d[j * w + i] and 0 <= x + ox + i < 320 and 0 <= y + oy + j < 200:
                        sheet.putpixel((x + ox + i, y + oy + j), pal[d[j * w + i]])


for i, (cx, cy, sc, sp) in enumerate(CLOUDS):
    paste('cloud%d' % i, cx, cy)
paste('p1_0', 64, 173)
paste('p1_2', 20, 140)
paste('p2_1', 226, 173)
paste('p2_3', 260, 135)
paste('ball0', 100, 60)
paste('ball1', 130, 60)
paste('ball2', 190, 90)
paste('net', 158, 103)
sheet.resize((960, 600), Image.NEAREST).save(os.path.join(R, 'tools', 'vga_sheet.png'))
print('vgadata.c', len(spr), 'sprites,', len(set(bgi)), 'bg colors')
