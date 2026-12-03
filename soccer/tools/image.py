# Combined memory image: main game (EXEPACK unpacked) + graphics driver (EGAIO.EXE)
#   Accessed as IMG[linear - LOADSEG*16].  The game is loaded at LOADSEG, the driver at DRVSEG.
#   Relocated values are all "relative to LOADSEG" -> real segment = LOADSEG + value (SEG(x))
#   The jump table calling the driver (101a:0d40, 32 jmp far) is pre-filled (same values the game fills in at run time)
#
#   SOCGAME=in  -> IN_UNP.EXE  (OPITCH.BIN, indoor 6-a-side)
#   SOCGAME=out -> OUT_UNP.EXE (IPITCHC.BIN, outdoor 11-a-side)
import os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
GAME = os.environ.get('SOCGAME', 'in')
EXE = {'in': 'IN_UNP.EXE', 'out': 'OUT_UNP.EXE'}[GAME]
DRV = os.environ.get('SOCDRV', 'EGAIO.EXE')

LOADSEG = 0x1000
PSP = LOADSEG - 0x10
DRVSEG = 0x2200             # driver location (int 21h 48h is made to return this)
DRVREL = DRVSEG - LOADSEG
DRVPARAS = 0xA00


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


GH, GIMG, GREL = load_mz(os.path.join(ROOT, EXE))
DH, DIMG, DREL = load_mz(os.path.join(ROOT, DRV))

# game code segments (relocated values): 0080 = data (DS), 03ab = main code, 101a = startup/system code
GSEG_DATA = 0x0080
GSEG_CODE = 0x03AB
GSEG_SYS = GH[11]           # initial CS

IMG = bytearray(DRVREL * 16 + DRVPARAS * 16)
IMG[:len(GIMG)] = GIMG
RELOC = set(GREL)
for r in DREL:
    v = struct.unpack('<H', DIMG[r:r + 2])[0]
    DIMG[r:r + 2] = struct.pack('<H', (v + DRVREL) & 0xFFFF)
    RELOC.add(DRVREL * 16 + r)
IMG[DRVREL * 16:DRVREL * 16 + len(DIMG)] = DIMG

# driver entry table (far pointers at the start of the driver, ending with FFFF:FFFF)
DRV_API = []
k = 0
while True:
    o, s = struct.unpack('<HH', DIMG[k:k + 4])
    k += 4
    if o == 0xFFFF and s == 0xFFFF:
        break
    DRV_API.append((s, o))              # s already has DRVREL added

# fill the game-side jump table: 5 bytes each from 101a:0d40 (ea oo oo ss ss)
JT = GSEG_SYS * 16 + 0x0D40
for n, (s, o) in enumerate(DRV_API):
    a = JT + n * 5
    assert IMG[a] == 0xEA, hex(a)
    IMG[a + 1:a + 5] = struct.pack('<HH', o, s)
    RELOC.add(a + 3)

CEND = len(IMG)


def w16(a):
    return struct.unpack('<H', IMG[a:a + 2])[0]
