# Unpacks background pictures (2-D arrays of CGA values 0..3) directly from the EXE data
#   BIG[id] : 208x152 from 0c72:id (screen position 0,48),  SMALL[id]: 104x152 from 0020:id (screen 216,48)
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.environ.setdefault('BBGAME', 'ball')
import image, rle

BIG_IDS = [0x0000, 0x05a4, 0x0a2f, 0x0ea4, 0x1314, 0x1827, 0x1d03, 0x2270, 0x2802, 0x2d23, 0x32e5, 0x3746, 0x3d6a,
           0x4202, 0x483f]
SMALL_IDS = [0xadc0, 0xb374, 0xbac2, 0xbf12]


def load(seg, si, wb, h):
    base = seg * 16
    data = image.IMG[base:base + 0x10000]
    o, _ = rle.decode(data, si, wb, h)
    w = wb * 4
    return [[(o[y * wb + x // 4] >> (6 - 2 * (x & 3))) & 3 for x in range(w)] for y in range(h)]


BIG = {i: load(0x0C72, i, 0x34, 152) for i in BIG_IDS}
SMALL = {i: load(0x0020, i, 0x1A, 152) for i in SMALL_IDS}
