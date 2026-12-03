# Memory image: the original EXE (uncompressed MZ) as loaded at LOADSEG
#   Accessed as IMG[linear - LOADSEG*16].  Relocated values are all "relative to LOADSEG" (real segment = LOADSEG + value)
#
#   BBGAME=ball -> BALL.EXE   (main game)
#   BBGAME=sel  -> SELECT.EXE (team/player selection)
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
GAME = os.environ.get('BBGAME', 'ball')
EXE = {'ball': 'BALL.EXE', 'sel': 'SELECT.EXE'}[GAME]

LOADSEG = 0x1000
PSP = LOADSEG - 0x10


def load_mz(fn):
    d = open(fn, 'rb').read()
    h = struct.unpack('<14H', d[:28])
    size = (h[2] - 1) * 512 + h[1] if h[1] else h[2] * 512
    img = bytearray(d[h[4] * 16:size])
    rel = []
    for i in range(h[3]):
        o, s = struct.unpack('<HH', d[h[12] + 4 * i:h[12] + 4 * i + 4])
        rel.append(s * 16 + o)
    return h, img, rel


GH, GIMG, GREL = load_mz(os.path.join(ROOT, 'orig', EXE))
IMG = bytearray(GIMG) + bytearray(16)
RELOC = set(GREL)
GSEG_SYS = GH[11]           # initial CS
CEND = len(GIMG)


def w16(a):
    return struct.unpack('<H', IMG[a:a + 2])[0]
