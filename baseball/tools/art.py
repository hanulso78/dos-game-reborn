# 그림 도구 공용: 결정적 잡음, 거리, 가장자리 명암
import math


def h2(x, y, s=0):
    """정수 (x, y, s) -> 0..1 (결정적)"""
    n = (x * 374761393 + y * 668265263 + s * 1442695041) & 0xFFFFFFFF
    n = ((n ^ (n >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((n ^ (n >> 16)) & 0xFFFF) / 65536.0


def vnoise(x, y, s=0):
    xi, yi = math.floor(x), math.floor(y)
    fx, fy = x - xi, y - yi
    fx = fx * fx * (3 - 2 * fx)
    fy = fy * fy * (3 - 2 * fy)
    a = h2(xi, yi, s)
    b = h2(xi + 1, yi, s)
    c = h2(xi, yi + 1, s)
    d = h2(xi + 1, yi + 1, s)
    return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy


def fbm(x, y, s=0, oct=3):
    t, amp, tot = 0.0, 1.0, 0.0
    for k in range(oct):
        t += amp * vnoise(x, y, s + k * 17)
        tot += amp
        x *= 2.03
        y *= 2.03
        amp *= 0.5
    return t / tot


def dist_map(mask, w, h, maxd=8):
    """mask[y][x] 참인 점마다 바깥(거짓)까지 거리 (체스판 거리, 최대 maxd)"""
    INF = maxd
    d = [[(INF if mask[y][x] else 0) for x in range(w)] for y in range(h)]
    for y in range(h):
        for x in range(w):
            if d[y][x]:
                v = d[y][x]
                if x > 0:
                    v = min(v, d[y][x - 1] + 1)
                if y > 0:
                    v = min(v, d[y - 1][x] + 1)
                    if x > 0:
                        v = min(v, d[y - 1][x - 1] + 1)
                    if x < w - 1:
                        v = min(v, d[y - 1][x + 1] + 1)
                else:
                    v = min(v, 1)
                if x == 0:
                    v = min(v, 1)
                d[y][x] = v
    for y in range(h - 1, -1, -1):
        for x in range(w - 1, -1, -1):
            if d[y][x]:
                v = d[y][x]
                if x < w - 1:
                    v = min(v, d[y][x + 1] + 1)
                else:
                    v = min(v, 1)
                if y < h - 1:
                    v = min(v, d[y + 1][x] + 1)
                    if x < w - 1:
                        v = min(v, d[y + 1][x + 1] + 1)
                    if x > 0:
                        v = min(v, d[y + 1][x - 1] + 1)
                else:
                    v = min(v, 1)
                d[y][x] = v
    return d


def edge_light(mask, x, y, w, h):
    """빛은 왼쪽 위에서: 왼/위 가장자리 +1, 오른/아래 가장자리 -1, 둘 다면 0"""
    def out(xx, yy):
        return not (0 <= xx < w and 0 <= yy < h and mask[yy][xx])
    lt = out(x - 1, y) or out(x, y - 1)
    rb = out(x + 1, y) or out(x, y + 1)
    return (1 if lt else 0) - (1 if rb else 0)


BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def dith(k, x, y):
    """실수 칸 k 를 4x4 바이어 떨림으로 정수 칸 (부드러운 그러데이션)"""
    return math.floor(k + (BAYER[y & 3][x & 3] + 0.5) / 16.0)
