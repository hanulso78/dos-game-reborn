# GAME.BIN (로더가 게임에 건네는 이미지, CS:0000 기준) 에서 데이터 세그먼트 초기값을 뽑아 gdata.c 를 만든다
#   python tools/mkgdata.py
import os
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..'))
# 로더가 풀어 쓰는 깨끗한 게임 이미지 (tools/lzw.py 의 blob0, 0x100 부터) - 그림은 로더가 넣는다
G = bytes(0x100) + open(os.path.join(HERE, 'blob0.bin'), 'rb').read()
DBASE = 0x8E70
D = G[DBASE:0xE200]
imm = [G[a] | G[a + 1] << 8 for a in (0x5EF4, 0x6038, 0x60F6, 0x7940)]
out = ['/* gdata.c - 게임 데이터 세그먼트 초기값 (tools/mkgdata.py 가 로더 안의 게임 이미지에서 만든다, 고치지 말 것) */',
       '#include "dig.h"', '',
       'const unsigned game_ds_size = 0x%X;' % len(D),
       'const u8 game_ds_init[0x%X] = {' % len(D)]
for k in range(0, len(D), 16):
    out.append('    ' + ','.join('0x%02x' % b for b in D[k:k + 16]) + ',')
out.append('};')
out.append('')
out.append('/* 로더가 PIC 의 보너스 점수로 바꾸는 코드 안의 즉치값 (CS:5EF4, 6038, 60F6, 7940) */')
out.append('const u16 game_bonus_imm_init[4] = { %s };' % ', '.join('0x%04x' % v for v in imm))
open(os.path.join(ROOT, 'gdata.c'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
print('gdata.c', len(D), 'bytes, imm', imm)
