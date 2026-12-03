# Memory image: the original SPACECOM.EXE (uncompressed MZ) loaded at LOADSEG
#   Viewed as IMG[linear - LOADSEG*16].  Relocation values are all "relative to LOADSEG" (real segment = LOADSEG + value)
#   code segment = 0000 (0000-13CF), data/stack segment = 013D
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
EXE = 'SPACECOM.EXE'
GAME = 'sc'

LOADSEG = 0x1000
PSP = LOADSEG - 0x10
DSEG = 0x013D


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
IMG = bytearray(GIMG) + bytearray(0x10000)
RELOC = set(GREL)
GSEG_SYS = GH[11]           # initial CS
CEND = DSEG * 16


def w16(a):
    return struct.unpack('<H', IMG[a:a + 2])[0]
