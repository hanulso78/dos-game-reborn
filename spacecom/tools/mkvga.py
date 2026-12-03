# -*- coding: utf-8 -*-
"""256색판 자료 만들기 -> scvgatab.c (scvga.c 가 쓴다)

   팔레트 (256)
     0..47   우주 배경 (테마 두 벌: 검정 바탕 = 제목/메뉴/홀수 판, 파랑 바탕 = 짝수 판)
     48..63  배경에 박힌 별 (고정)
     64..255 재질 램프 12 개 x 16 단 (어두움 -> 밝음 -> 반짝임)
   그림
     원판 그림(스프라이트)마다 [팔레트 선택 3][CGA 값 1..3][줄][점] 256색 값.
     팔레트 선택: 0 = CGA 팔레트 0 (초록/빨강/갈색), 1 = 팔레트 1 (청록/자홍/흰색), 2 = 흑백 모드 5.
     원판이 다시 칠한 점(116F)도 CGA 값에 따라 고르므로 모양은 원판 그대로, 색만 새로.
     음영은 그림 자신의 모양으로: 위가 밝고 아래가 어둡고, 윗가장자리 반짝임, 아랫가장자리 그늘.
   배경
     320x200 우주 (성운 + 별), 값 0..63.
"""
import os, sys, struct, math, random
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image

D = image.DSEG * 16

# ---- 재질 램프 -------------------------------------------------------------
MATS = ['RED', 'CRIMSON', 'ORANGE', 'GOLD', 'GREEN', 'LIME', 'TEAL', 'CYAN', 'VIOLET', 'MAGENTA', 'PINK', 'SILVER']
M = {n: k for k, n in enumerate(MATS)}
# (어두운 끝, 가운데, 밝은 끝) RGB
STOPS = {
    'RED':     ((40, 2, 4), (205, 30, 28), (255, 190, 150)),
    'CRIMSON': ((34, 0, 18), (170, 12, 70), (255, 150, 200)),
    'ORANGE':  ((44, 14, 0), (230, 110, 10), (255, 225, 150)),
    'GOLD':    ((40, 26, 0), (215, 165, 30), (255, 250, 200)),
    'GREEN':   ((0, 30, 8), (20, 170, 60), (190, 255, 190)),
    'LIME':    ((16, 34, 0), (130, 210, 20), (235, 255, 170)),
    'TEAL':    ((0, 28, 30), (10, 150, 140), (170, 255, 240)),
    'CYAN':    ((0, 24, 44), (20, 175, 230), (200, 250, 255)),
    'VIOLET':  ((22, 4, 44), (130, 60, 220), (220, 200, 255)),
    'MAGENTA': ((40, 0, 40), (210, 30, 200), (255, 190, 255)),
    'PINK':    ((46, 8, 24), (240, 90, 150), (255, 215, 235)),
    'SILVER':  ((26, 30, 40), (150, 160, 180), (255, 255, 255)),
}


def ramp(name):
    a, b, c = [np.array(x, float) for x in STOPS[name]]
    out = []
    for l in range(16):
        t = l / 15.0
        if t < 0.6:
            u = t / 0.6
            v = a + (b - a) * (u ** 0.9)
        else:
            u = (t - 0.6) / 0.4
            v = b + (c - b) * (u ** 1.3)
        out.append(tuple(int(max(0, min(255, round(x)))) for x in v))
    return out


def mat(name, level):
    return 64 + M[name] * 16 + max(0, min(15, int(level)))


# ---- 우주 배경 -------------------------------------------------------------
def fbm(w, h, seed, octaves=5, base=4):
    rng = np.random.default_rng(seed)
    acc = np.zeros((h, w))
    amp = 1.0
    tot = 0
    for o in range(octaves):
        n = base * (2 ** o)
        g = rng.random((n + 1, n + 1))
        ys = np.linspace(0, n, h, endpoint=False)
        xs = np.linspace(0, n, w, endpoint=False)
        y0 = ys.astype(int); x0 = xs.astype(int)
        fy = ys - y0; fx = xs - x0
        fy = fy * fy * (3 - 2 * fy); fx = fx * fx * (3 - 2 * fx)
        a = g[y0][:, x0]; b = g[y0][:, x0 + 1]; c = g[y0 + 1][:, x0]; d = g[y0 + 1][:, x0 + 1]
        top = a + (b - a) * fx[None, :]
        bot = c + (d - c) * fx[None, :]
        acc += amp * (top + (bot - top) * fy[:, None])
        tot += amp
        amp *= 0.55
    return acc / tot


def backdrop():
    h, w = 200, 320
    n1 = fbm(w, h, 11)
    n2 = fbm(w, h, 29, base=3)
    yy = np.linspace(0, 1, h)[:, None]
    # 성운: 대각선 띠 + 잡음
    xx = np.linspace(0, 1, w)[None, :]
    band = np.exp(-((yy * 0.9 - xx * 0.55 - 0.05) ** 2) / 0.05)
    neb = np.clip((n1 - 0.42) * 2.2, 0, 1) * (0.35 + 0.65 * band) + np.clip((n2 - 0.55) * 1.5, 0, 1) * 0.4
    v = np.clip(0.10 + 0.25 * (1 - yy) * 0.4 + neb * 0.85, 0, 1)
    idx = np.clip((v * 47.99).astype(int), 0, 47).astype(np.uint8)
    rng = random.Random(7)
    for k in range(220):
        x, y = rng.randrange(w), rng.randrange(h)
        b = rng.random()
        idx[y, x] = 48 + int(b * 7.99) + (8 if rng.random() < 0.3 else 0)
    return idx


def bg_theme(which):
    """배경 48 색: which 0 = 검정 바탕, 1 = 파랑 바탕"""
    if which == 0:
        stops = [(0, (2, 2, 8)), (0.35, (10, 8, 30)), (0.6, (40, 14, 60)), (0.8, (70, 30, 90)), (1.0, (120, 70, 140))]
    else:
        stops = [(0, (0, 4, 34)), (0.35, (4, 14, 70)), (0.6, (10, 40, 110)), (0.8, (30, 80, 150)), (1.0, (90, 140, 200))]
    out = []
    for k in range(48):
        t = k / 47.0
        for j in range(len(stops) - 1):
            if stops[j][0] <= t <= stops[j + 1][0]:
                u = (t - stops[j][0]) / (stops[j + 1][0] - stops[j][0])
                a, b = np.array(stops[j][1]), np.array(stops[j + 1][1])
                out.append(tuple(int(x) for x in a + (b - a) * u))
                break
    return out


def star_cols():
    out = []
    for k in range(8):                  # 흰/파란 별 밝기 8 단
        t = 0.3 + 0.7 * k / 7
        out.append((int(170 * t + 40), int(190 * t + 40), int(255 * t)))
    for k in range(8):                  # 노란/붉은 별
        t = 0.3 + 0.7 * k / 7
        out.append((int(255 * t), int(210 * t + 20), int(120 * t + 20)))
    return out


# ---- 원판 그림들 ------------------------------------------------------------
def spr(si):
    a = D + si
    nxt, h, w = struct.unpack('<HBB', bytes(image.IMG[a:a + 4]))
    d = bytes(image.IMG[a + 4:a + 4 + h * w])
    px = np.zeros((h, w * 4), np.uint8)
    for y in range(h):
        for xb in range(w):
            b = d[y * w + xb]
            for k in range(4):
                px[y, xb * 4 + k] = (b >> (6 - 2 * k)) & 3
    return h, w, px


P0 = {1: 'GREEN', 2: 'RED', 3: 'GOLD'}
P1 = {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}
P2 = {1: 'CYAN', 2: 'RED', 3: 'SILVER'}
KINDS = [
    # 이름, 그림들, 팔레트0, 팔레트1, 모양
    ('crab', '0af0 0b54', {1: 'LIME', 2: 'RED', 3: 'GOLD'}, {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}, 'body'),
    ('face', '0bb8 0c1c', {1: 'GREEN', 2: 'RED', 3: 'ORANGE'}, {1: 'TEAL', 2: 'PINK', 3: 'SILVER'}, 'body'),
    ('squid', '0c80 0ce4', {1: 'GREEN', 2: 'RED', 3: 'GOLD'}, {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}, 'body'),
    ('spider', '0d48 0dac', {1: 'LIME', 2: 'CRIMSON', 3: 'GOLD'}, {1: 'TEAL', 2: 'VIOLET', 3: 'SILVER'}, 'body'),
    ('frog', '0e10 0e74', {1: 'LIME', 2: 'RED', 3: 'GOLD'}, {1: 'CYAN', 2: 'PINK', 3: 'SILVER'}, 'body'),
    ('base', '0ed8', {1: 'GREEN', 2: 'CRIMSON', 3: 'ORANGE'}, {1: 'TEAL', 2: 'MAGENTA', 3: 'SILVER'}, 'body'),
    ('ufo', '0f3c 1263', {1: 'LIME', 2: 'RED', 3: 'GOLD'}, {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}, 'body'),
    ('saucer', '0f94 12bb', {1: 'GREEN', 2: 'RED', 3: 'GOLD'}, {1: 'CYAN', 2: 'PINK', 3: 'SILVER'}, 'body'),
    ('bomb', '0fd4 12fb', {1: 'LIME', 2: 'ORANGE', 3: 'GOLD'}, {1: 'CYAN', 2: 'PINK', 3: 'SILVER'}, 'glow'),
    ('missile', '0fe6 130d', {1: 'LIME', 2: 'ORANGE', 3: 'GOLD'}, {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}, 'glow'),
    ('explo', '0ff7 105b', {1: 'ORANGE', 2: 'RED', 3: 'GOLD'}, {1: 'PINK', 2: 'MAGENTA', 3: 'SILVER'}, 'fire'),
    ('ship', '10bf 131e', {1: 'CYAN', 2: 'RED', 3: 'GOLD'}, {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}, 'body'),
    ('digit', '1123 1141 115f 117d 119b 11b9 11d7 11f5 1213 1231', {1: 'LIME', 2: 'RED', 3: 'GOLD'},
     {1: 'CYAN', 2: 'MAGENTA', 3: 'SILVER'}, 'chrome'),
    ('logo', '13c0 1404 1448 147c 14c0 1514 1558 156c', P0, P1, 'chrome'),
    ('credit', '15c0', P0, {1: 'CYAN', 2: 'MAGENTA', 3: 'GOLD'}, 'body'),
    ('title', '165a 16ea 177a 180a 189a 192a 19ba 1a4a 1ada 1b6a', P0, {1: 'CYAN', 2: 'VIOLET', 3: 'SILVER'}, 'chrome'),
]


def hsh(a, b, c):
    x = (a * 73856093) ^ (b * 19349663) ^ (c * 83492791)
    x = (x ^ (x >> 13)) * 0x5bd1e995 & 0xffffffff
    return (x ^ (x >> 15)) & 0xffff


def art_for(h, w, px, style, pals, sid):
    """[3][3][h][w*4] 256색"""
    W = w * 4
    m = px != 0
    out = np.zeros((3, 3, h, W), np.uint8)
    for p in range(3):
        for v in (1, 2, 3):
            name = pals[p][v]
            for y in range(h):
                r = y / max(1, h - 1)
                for x in range(W):
                    if style == 'fire':
                        k = hsh(sid, y, x)
                        lvl = 6 + (k % 10)
                        nm = name if k & 0x100 else pals[p][3 if v != 3 else 1]
                        out[p, v - 1, y, x] = mat(nm, lvl)
                        continue
                    if style == 'chrome':
                        # 크롬: 위 밝음 -> 가운데 어두운 띠 -> 아래 다시 밝음
                        c = 0.5 + 0.5 * math.cos(r * math.pi * 1.6)
                        lvl = 5 + 9 * c
                    elif style == 'glow':
                        lvl = 13 - 3 * r
                    else:
                        lvl = 11.5 - 5.0 * r
                    up = y > 0 and m[y - 1, x]
                    dn = y < h - 1 and m[y + 1, x]
                    lf = x > 0 and m[y, x - 1]
                    rt = x < W - 1 and m[y, x + 1]
                    if not up:
                        lvl += 3
                    if not dn:
                        lvl -= 2.5
                    if not lf:
                        lvl += 1
                    if not rt:
                        lvl -= 1
                    if y > 0 and m[y - 1, x] and px[y - 1, x] != px[y, x] and m[y, x]:
                        lvl += 1.5          # 색 경계 반짝임
                    if p == 2:
                        lvl += 2            # 흑백 모드: 은색을 조금 밝게
                    out[p, v - 1, y, x] = mat(name, round(lvl))
    return out


def main():
    pal = [(0, 0, 0)] * 256
    th0, th1 = bg_theme(0), bg_theme(1)
    for k in range(48):
        pal[k] = th0[k]
    sc = star_cols()
    for k in range(16):
        pal[48 + k] = sc[k]
    for n in MATS:
        for l, c in enumerate(ramp(n)):
            pal[64 + M[n] * 16 + l] = c
    bd = backdrop()

    sprites = []
    for kname, ids, p0, p1, style in KINDS:
        for s in ids.split():
            sprites.append((int(s, 16), kname, (p0, p1, P2), style))
    L = []
    w = L.append
    w('/* scvgatab.c - 256색판 자료 (tools/mkvga.py 가 만든다; 손대지 말 것) */')
    w('#include <stdint.h>')
    w('const uint8_t scv_pal[768] = {')
    w(','.join('%d,%d,%d' % c for c in pal) + '};')
    w('/* 배경 48 색: [0] 검정 바탕, [1] 파랑 바탕 */')
    w('const uint8_t scv_bgpal[2][144] = {{' + ','.join('%d,%d,%d' % c for c in th0) + '},{' +
      ','.join('%d,%d,%d' % c for c in th1) + '}};')
    w('const uint8_t scv_backdrop[64000] = {')
    flat = bd.reshape(-1)
    for k in range(0, 64000, 64):
        w(','.join(str(int(x)) for x in flat[k:k + 64]) + ',')
    w('};')
    # 재질 (글자/기본/별/채움): 팔레트 선택 x CGA 값 -> 램프 첫 색
    fb = [P0, P1, P2]
    w('/* 기본 재질 [팔레트][CGA 값] = 램프 시작 (글자, 꼬리표 없는 점) */')
    w('const uint8_t scv_base[3][4] = {' + ','.join('{0,%s}' % ','.join(str(64 + M[fb[p][v]] * 16) for v in (1, 2, 3))
                                                   for p in range(3)) + '};')
    w('const int scv_nspr = %d;' % len(sprites))
    offs, ws, hs, bases = [], [], [], []
    art = bytearray()
    for sid, (s, kname, pals, style) in enumerate(sprites):
        h, wb, px = spr(s)
        a = art_for(h, wb, px, style, pals, sid)
        offs.append(s)
        ws.append(wb)
        hs.append(h)
        bases.append(len(art))
        art += a.tobytes()
    w('const uint16_t scv_spr_off[] = {%s};' % ','.join('0x%04x' % x for x in offs))
    w('const uint8_t scv_spr_w[] = {%s};' % ','.join(str(x) for x in ws))
    w('const uint8_t scv_spr_h[] = {%s};' % ','.join(str(x) for x in hs))
    w('const uint32_t scv_spr_art[] = {%s};' % ','.join(str(x) for x in bases))
    w('/* 그림마다 [팔레트 3][CGA 값 1..3][줄][점] */')
    w('const uint8_t scv_art[%d] = {' % len(art))
    for k in range(0, len(art), 64):
        w(','.join(str(x) for x in art[k:k + 64]) + ',')
    w('};')
    open(os.path.join(image.ROOT, 'scvgatab.c'), 'w', newline='\n').write('\n'.join(L) + '\n')
    print('scvgatab.c: %d sprites, art %d bytes' % (len(sprites), len(art)))
    # 미리보기
    from PIL import Image
    im = Image.frombytes('P', (320, 200), bytes(bd.reshape(-1)))
    pp = []
    for c in pal:
        pp += list(c)
    im.putpalette(pp)
    im.convert('RGB').resize((640, 400), Image.NEAREST).save(os.path.join(image.ROOT, '_backdrop.png'))
    # 그림 한 장 (팔레트 0 / 1)
    S = 3
    sheet = Image.new('RGB', (1500, 560), (20, 20, 20))
    x = y = 4
    rowh = 0
    for sid, (s, kname, pals, style) in enumerate(sprites):
        h, wb, px = spr(s)
        a = np.frombuffer(bytes(art[bases[sid]:bases[sid] + 9 * h * wb * 4]), np.uint8).reshape(3, 3, h, wb * 4)
        for p in (0, 1):
            img = Image.new('RGB', (wb * 4, h))
            for yy in range(h):
                for xx in range(wb * 4):
                    v = px[yy, xx]
                    img.putpixel((xx, yy), pal[a[p, v - 1, yy, xx]] if v else (0, 0, 20 if p == 0 else 0))
            img = img.resize((wb * 4 * S, h * S), Image.NEAREST)
            if x + img.width > 1490:
                x = 4
                y += rowh + 6
                rowh = 0
            sheet.paste(img, (x, y))
            x += img.width + 4
            rowh = max(rowh, img.height)
    sheet.crop((0, 0, 1500, y + rowh + 4)).save(os.path.join(image.ROOT, '_vgasheet.png'))


if __name__ == '__main__':
    main()
