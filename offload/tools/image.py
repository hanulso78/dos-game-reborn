# Memory image: the original OFFROAD.EXE (uncompressed MZ) loaded at LOADSEG
#   Viewed as IMG[linear - LOADSEG*16].  Relocated values are all "relative to LOADSEG" (actual segment = LOADSEG + value)
#   data segment = 0020 (DS:0000-87CF), code segment = 089D (stack is SS=0000 SP=0200 = header space after the PSP)
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
EXE = 'OFFROAD.EXE'
GAME = 'or'

LOADSEG = 0x1000
PSP = LOADSEG - 0x10
DSEG = 0x0020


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
CSEG = 0x089D
CEND = len(GIMG)


def w16(a):
    return struct.unpack('<H', IMG[a:a + 2])[0]
