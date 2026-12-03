# 로더의 그림/글 자료를 lddata.c 로 (원본은 LZW 로 눌러 EXE 안에 둔다: tools/lzw.py)
#   ld_splash_cga  11AF:849C 를 푼 CGA 화면 16200 바이트 (고양이, "Digger's loader and editor")
#   ld_splash_vga  2245:0000 의 320x200 256색(회색 64 단계) 사진 - VGA 에서만 보인다
#   ld_helptext    11AF:93C4 를 푼 도움말 (영어 + CP866 러시아어)
#   python tools/mkldata.py
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lzw import lzw, B, HERE

ROOT = os.path.abspath(os.path.join(HERE, '..'))
cga, _ = lzw(B[0x11af * 16 + 0x849c:])
hlp, _ = lzw(B[0x11af * 16 + 0x93c4:])
vga = B[0x2245 * 16:0x2245 * 16 + 64000]
assert len(cga) == 16200 and len(vga) == 64000


def arr(name, data, typ='u8'):
    out = ['const %s %s[%d] = {' % (typ, name, len(data))]
    for k in range(0, len(data), 24):
        out.append('    ' + ','.join('%d' % b for b in data[k:k + 24]) + ',')
    out.append('};')
    return out


L = ['/* lddata.c - 로더 자료 (tools/mkldata.py 가 DIGGER.BIN 에서 만든다, 고치지 말 것) */', '#include "dig.h"', '']
L += arr('ld_splash_cga', cga)
L += ['']
L += arr('ld_splash_vga', vga)
L += ['']
h = hlp.split(b'\0')[0]
L += arr('ld_helptext', h + b'\0')
open(os.path.join(ROOT, 'lddata.c'), 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
print('lddata.c: cga %d, vga %d, help %d' % (len(cga), len(vga), len(h)))
