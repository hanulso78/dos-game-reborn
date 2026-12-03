# Memory image: the original BBABIES.EXE (MZ made by IBM BASIC Compiler 1.0, not packed) loaded at LOADSEG
#   Seen as IMG[linear - LOADSEG*16].  Relocated values are all relative to LOADSEG (real segment = LOADSEG + value)
#   Segments: 0000 = compiled BASIC program, 015B = BASIC runtime (IBM), 05FA/0826/082C/0998 = data
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
EXE = 'BBABIES.EXE'
GAME = 'bb'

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
IMG = bytearray(GIMG) + bytearray(0x10000)
RELOC = set(GREL)
GSEG_SYS = GH[11]           # initial CS
CEND = 0x5FA0               # end of code (data from 05FA on)


def w16(a):
    return struct.unpack('<H', IMG[a:a + 2])[0]
