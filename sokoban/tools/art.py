# -*- coding: utf-8 -*-
"""Remaster art rules - paints the original CGA pictures (2 bits) as 256-color RGB (used by tools/mkvga.py)

   Screen pictures (SCREENS) are painted as one 320x200 image combining two or three files, then split back per file.
   A rule is a list of paint operations:
       ('map', rect, {CGA value: color})        color = '#rrggbb' | ('#top', '#bottom') vertical gradient
                                                 | ('h', '#left', '#right') horizontal | function(x, y) -> (r,g,b)
       ('blur', rect, radius, excluded values)   averages painted colors with their surroundings (smooths dithering)
       ('fill', rect, color)                     paint everything
       ('fillv', rect, CGA values, color)        paint only pixels with those values
   A rect is (x0, y0, x1, y1), inclusive.
   English text in the pictures is erased; skbvga.c draws Korean over it at run time.
"""
import os, struct, math
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
E = open(os.path.join(ROOT, 'SKB.EXE'), 'rb').read()
IMG = E[struct.unpack('<H', E[8:10])[0] * 16:]
DS = 0xA39 * 16

CGA = [(0, 0, 0), (85, 255, 255), (255, 85, 255), (255, 255, 255)]


def rle(name):
    d = open(os.path.join(ROOT, name.upper()), 'rb').read()
    out = bytearray(); i = 0
    while True:
        c = d[i]; i += 1
        if c & 0x80:
            out += bytes([d[i]]) * (c & 0x7f); i += 1
        else:
            out += d[i:i + c]; i += c
        if d[i] == 0:
            break
    return bytes(out)


def pixels(buf):
    out = []
    for b in buf:
        out += [(b >> 6) & 3, (b >> 4) & 3, (b >> 2) & 3, b & 3]
    return out


def hexc(h):
    if isinstance(h, tuple):
        return h
    h = h.lstrip('#')
    return tuple(int(h[i:i + 2], 16) for i in (0, 2, 4))


def mix(a, b, t=0.5):
    return tuple(int(round(a[i] * (1 - t) + b[i] * t)) for i in range(3))


def shade(c, f):
    c = hexc(c)
    if f >= 1:
        return tuple(min(255, int(v + (255 - v) * (f - 1))) for v in c)
    return tuple(int(v * f) for v in c)


class Canvas:
    def __init__(self, vals, w, h):
        self.v = vals; self.w = w; self.h = h
        self.c = [CGA[x] for x in vals]

    def spec_color(self, spec, x, y, r):
        if isinstance(r, list):
            r = (min(p[0] for p in r), min(p[1] for p in r), max(p[0] for p in r), max(p[1] for p in r))
        if callable(spec):
            return spec(x, y)
        if isinstance(spec, tuple) and len(spec) == 2 and not isinstance(spec[0], int):
            x0, y0, x1, y1 = r
            t = (y - y0) / max(1, y1 - y0)
            return mix(hexc(spec[0]), hexc(spec[1]), t)
        if isinstance(spec, tuple) and len(spec) == 3 and spec[0] == 'h':
            x0, y0, x1, y1 = r
            t = (x - x0) / max(1, x1 - x0)
            return mix(hexc(spec[1]), hexc(spec[2]), t)
        return hexc(spec)

    def rect(self, r):
        """Pixels of a region: (x0,y0,x1,y1) rectangle or [(x,y), ...] polygon"""
        if isinstance(r, list):
            from PIL import ImageDraw
            m = Image.new('L', (self.w, self.h), 0)
            ImageDraw.Draw(m).polygon(r, fill=255, outline=255)
            mp = m.load()
            xs = [p[0] for p in r]; ys = [p[1] for p in r]
            for y in range(max(0, min(ys)), min(self.h - 1, max(ys)) + 1):
                for x in range(max(0, min(xs)), min(self.w - 1, max(xs)) + 1):
                    if mp[x, y]:
                        yield x, y
            return
        x0, y0, x1, y1 = r
        for y in range(max(0, y0), min(self.h - 1, y1) + 1):
            for x in range(max(0, x0), min(self.w - 1, x1) + 1):
                yield x, y

    def apply(self, rules):
        for rule in rules:
            op = rule[0]
            if op == 'map':
                _, r, m = rule
                for x, y in self.rect(r):
                    v = self.v[y * self.w + x]
                    if v in m:
                        self.c[y * self.w + x] = self.spec_color(m[v], x, y, r)
            elif op == 'fill':
                _, r, col = rule
                for x, y in self.rect(r):
                    self.c[y * self.w + x] = self.spec_color(col, x, y, r)
                    self.v[y * self.w + x] = -1
            elif op == 'fillv':
                _, r, vs, col = rule
                for x, y in self.rect(r):
                    if self.v[y * self.w + x] in vs:
                        self.c[y * self.w + x] = self.spec_color(col, x, y, r)
            elif op == 'blur':
                _, r, rad, keep = rule
                src = list(self.c)
                for x, y in self.rect(r):
                    if self.v[y * self.w + x] in keep:
                        continue
                    acc = [0, 0, 0]; n = 0
                    for yy in range(y - rad, y + rad + 1):
                        for xx in range(x - rad, x + rad + 1):
                            if 0 <= xx < self.w and 0 <= yy < self.h and self.v[yy * self.w + xx] not in keep:
                                p = src[yy * self.w + xx]
                                acc[0] += p[0]; acc[1] += p[1]; acc[2] += p[2]; n += 1
                    if n:
                        self.c[y * self.w + x] = (acc[0] // n, acc[1] // n, acc[2] // n)
            elif op == 'func':
                rule[1](self)

    def image(self):
        im = Image.new('RGB', (self.w, self.h))
        im.putdata(self.c)
        return im


# ---------------------------------------------------------------------------
#  Screen pictures
# ---------------------------------------------------------------------------
import scenes

SCREENS = scenes.SCREENS


def screen_canvas(name):
    parts, rules = SCREENS[name]
    buf = b''.join(rle(p) for p in parts)
    rows = len(buf) // 80
    cv = Canvas(pixels(buf), 320, rows)
    cv.apply(rules)
    return cv, parts


def screen_values(name):
    """Original CGA values of a screen picture (before painting)"""
    parts, rules = SCREENS[name]
    return pixels(b''.join(rle(p) for p in parts))


def screen_images():
    out = []
    for name in SCREENS:
        cv, parts = screen_canvas(name)
        im = cv.image()
        y = 0
        for p in parts:
            n = len(rle(p)) // 80
            out.append(('P', p, n, im.crop((0, y, 320, y + n)), None))
            y += n
    return out


# ---------------------------------------------------------------------------
#  Pictures inside the EXE and data files: four pixels per byte
# ---------------------------------------------------------------------------
import sprites_art


def all_assets():
    return screen_images() + sprites_art.exe_assets() + sprites_art.file_assets()


THEMES = sprites_art.THEMES
