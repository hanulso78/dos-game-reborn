# -*- coding: utf-8 -*-
"""Redraws the 8x8 piece cells as 256-color gems (the original uses rim+core in four CGA colors).

   Eight cells of 16 bytes each from DS:003F in the original (0 is the eraser, 1..7 the seven pieces).
   Here each cell picks one color ramp and is painted in the order outer rim (dark) - top/left light - core - bottom/right
   shadow - glint.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pal

# color ramps of pieces 1..7 (feel of the original Tetris: sky, gold, purple, grass, red, blue, orange)
TILE_RAMP = ['night', 'ice', 'gold', 'violet', 'lime', 'red', 'sky', 'orange']
WELL_DARK = pal.idx('night', 0)          # empty cell (where a piece was erased)


def gem(ramp):
    """8x8 palette indices"""
    t = bytearray(64)
    for y in range(8):
        for x in range(8):
            if x == 0 or y == 0 or x == 7 or y == 7:        # outer rim
                v = 0.14
            elif x == 1 or y == 1:                          # top/left light
                v = 0.92
            elif x == 6 or y == 6:                          # bottom/right shadow
                v = 0.30
            else:                                           # core: lighter at the top left
                v = 0.72 - 0.10 * ((x - 2) + (y - 2)) / 6.0
            t[y * 8 + x] = pal.idx(ramp, v * (pal.NS - 1))
    t[2 * 8 + 2] = pal.idx(ramp, pal.NS - 1)                # glint
    t[3 * 8 + 2] = pal.idx(ramp, pal.NS - 2)
    return t


def build():
    """8x8 colors of the eight cells (cell 0 is filled with the empty cell color)"""
    out = [bytearray([WELL_DARK] * 64)]
    for k in range(1, 8):
        out.append(gem(TILE_RAMP[k]))
    return out


if __name__ == '__main__':
    from PIL import Image
    ts = build()
    im = Image.new('RGB', (8 * 8 * 4, 8 * 4))
    px = im.load()
    for k, t in enumerate(ts):
        for y in range(8):
            for x in range(8):
                c = pal.RGB[t[y * 8 + x]]
                for dy in range(4):
                    for dx in range(4):
                        px[(k * 8 + x) * 4 + dx, y * 4 + dy] = c
    im.save(os.path.join(os.path.dirname(os.path.abspath(__file__)), '_tiles.png'))
    print('칸 %d 개' % len(ts))
