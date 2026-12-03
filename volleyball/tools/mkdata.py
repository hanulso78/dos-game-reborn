# avdata.c 만들기: 원본 DS 의 처음 값(0000..02B7), BGI CGA 드라이버 안 글꼴, BIOS ROM 글꼴
#   python tools/mkdata.py
import os, struct
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
E = open(os.path.join(R, 'AV.EXE'), 'rb').read()
h = struct.unpack('<14H', E[:28])
B = E[h[4] * 16:]
DS = 0x86A0
DRVFONT = 0x2F09            # 드라이버 CS(이미지 2510) + 09F9 : 'A'..'z' 가 c*8 자리
rom = open(os.path.join(R, 'ROMFONT.BIN'), 'rb').read()


def arr(data, per=16, ind='    '):
    out = []
    for i in range(0, len(data), per):
        out.append(ind + ', '.join('0x%02X' % b for b in data[i:i + per]) + ',')
    return '\n'.join(out)


o = ['/* avdata.c - tools/mkdata.py 가 AV.EXE 와 ROMFONT.BIN 에서 만든 것 (손대지 말 것) */',
     '#include "av.h"', '',
     '/* 원본 DS 0000..02B7: 조작 키, 메뉴 글자, 소리, 그물/뛰기 표 */',
     'const u8 ds_init[0x2B8] = {', arr(B[DS:DS + 0x2B8]), '};', '',
     '/* BGI CGA 드라이버 안의 글꼴 (A..z).  나머지 글자는 ROM 글꼴, \'0\' 은 \'O\' 로 그린다 */',
     'const u8 drv_font[0x7B - 0x41][8] = {']
for c in range(0x41, 0x7B):
    g = B[DRVFONT + c * 8:DRVFONT + c * 8 + 8]
    o.append('    { ' + ', '.join('0x%02X' % b for b in g) + ' },  /* %r */' % chr(c))
o += ['};', '', '/* BIOS ROM 8x8 글꼴 F000:FA6E (DOSBox 에서 뜬 것) */', 'const u8 rom_font[128][8] = {']
for c in range(128):
    g = rom[c * 8:c * 8 + 8]
    o.append('    { ' + ', '.join('0x%02X' % b for b in g) + ' },' + ('  /* %r */' % chr(c) if 32 <= c < 127 and c not in (0x2a, 0x2f, 0x5c) else ''))
o += ['};', '']
open(os.path.join(R, 'avdata.c'), 'w', encoding='utf-8').write('\n'.join(o))
print('avdata.c')
