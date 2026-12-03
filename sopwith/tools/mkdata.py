# SOPWITH2.EXE 의 데이터 세그먼트(초기값)에서 표와 그림을 뽑아 swdata.c 를 만든다.
#   python tools/mkdata.py > swdata.c
# 이름 옆의 16진수는 원래 데이터 세그먼트 오프셋 (코드 세그먼트 것은 "코드").
import struct, sys

E = open('SOPWITH2.EXE', 'rb').read()
D = E[0x9B60:]                      # DS = CS + 09C6h -> 파일 9B60
C = lambda a: E[a - 0x100]          # 코드 세그먼트 (COM 이라 0100 부터)

out = []
def w(s=''): out.append(s)
def words(a, n, signed=True):
    return list(struct.unpack_from('<%d%s' % (n, 'h' if signed else 'H'), D, a))
def fmt(vals, per=12, width=0):
    lines = []
    for i in range(0, len(vals), per):
        lines.append('    ' + ', '.join(('%' + str(width) + 'd') % v if isinstance(v, int) and width else str(v) for v in vals[i:i + per]) + ',')
    return '\n'.join(lines)
def hexbytes(bs, per=16):
    lines = []
    for i in range(0, len(bs), per):
        lines.append('    ' + ','.join('0x%02X' % b for b in bs[i:i + per]) + ',')
    return '\n'.join(lines)
def short_arr(decl, off, n, signed=True, per=12):
    w('%s = {   /* %04X */' % (decl, off))
    w(fmt(words(off, n, signed), per))
    w('};')
def cstr(off):
    s = b''
    while D[off]:
        s += bytes([D[off]]); off += 1
    return '"' + s.decode('latin1').replace('\\', '\\\\').replace('"', '\\"') + '"'

w('/* ============================================================================')
w(' *  swdata.c  -  데이터 세그먼트 초기값 (tools/mkdata.py 가 SOPWITH2.EXE 에서 만든다)')
w(' * ----------------------------------------------------------------------------')
w(' *  손으로 고치지 말 것.  이름 옆의 16진수는 원래 데이터 세그먼트 오프셋이다.')
w(' *  그림: 한 바이트에 점 4개 (왼쪽 점이 높은 비트), 점 = CGA 색 0..3.')
w(' * ========================================================================== */')
w('#include <stddef.h>')
w('#include "sw.h"')
w()
short_arr('const short sintab[16]', 0x7E5, 16)
w('const signed char gravity[16] = {   /* 099F */')
w('    ' + ', '.join(str(b - 256 if b > 127 else b) for b in D[0x99F:0x9AF]) + ',')
w('};')
w('const unsigned char kbdcodes[10] = {   /* 0813 */')
w(hexbytes(D[0x813:0x81D]))
w('};')
short_arr('const unsigned short kbdbits[10]', 0x81D, 10, False)
w('const unsigned char asckeys[2][10] = {   /* 0831 083B */')
w('    { ' + ', '.join("'%s'" % chr(b) for b in D[0x831:0x83B]) + ' },')
w('    { ' + ', '.join("'%s'" % chr(b) for b in D[0x83B:0x845]) + ' },')
w('};')
short_arr('const unsigned short joybits[9]', 0x845, 9, False)
short_arr('const short compminx[4]', 0x7D1, 4)
short_arr('const short compmaxx[4]', 0x7D9, 4)
tofs = words(0x9BB, 7, False)
w('const char *const tunes[7] = {   /* 09BB */')
for t in tofs:
    w('    %s,   /* %04X */' % (cstr(t), t))
w('};')
short_arr('const unsigned short sndrnd[50]', 0x9C9, 50, False, 10)
short_arr('const short noteofs[7]', 0xA2F, 7)
short_arr('const short notefreq[12]', 0xA3D, 12)
w('/* 비행기 번호 -> 판의 출발 자리.  혼자 할 때도 컴퓨터 비행기 2, 3 번 자리를 만들며')
w('   첫 표(2 칸) 끝을 넘어 다음 표를 읽으므로 세 표를 원본처럼 이어 둔다 */')
short_arr('static const short plyrmaps[14]', 0xA57, 14)
w('const short *const plyrmap0 = plyrmaps;       /* 0A57 혼자 */')
w('const short *const plyrmap2 = plyrmaps + 2;   /* 0A5B 컴퓨터와 */')
w('const short *const plyrmap1 = plyrmaps + 6;   /* 0A63 여럿이 */')
short_arr('const short flockx[4]', 0xA73, 4)
short_arr('const short flocky[4]', 0xA7B, 4)
short_arr('const short flockdx[4]', 0xA83, 4)
short_arr('const short birdx[8]', 0xA8B, 8)
short_arr('const short birdy[8]', 0xA9B, 8)
short_arr('const short birddx[8]', 0xAAB, 8)
short_arr('const short birddy[8]', 0xABB, 8)
short_arr('const short oxx[2]', 0xACB, 2)
short_arr('const short oxy[2]', 0xACF, 2)
short_arr('const short cratert[8]', 0xAD3, 8)
w()
w('/* 처음 땅 높이 (0AE3, 3000 바이트).  원본은 가장자리에서 표 앞뒤를 읽기도 하므로')
w('   앞 8 바이트(0ADB)와 뒤 16 바이트(비행기 그림 첫머리)를 같이 둔다 */')
w('static const unsigned char orgroundmem[8 + MAX_X + 16] = {')
w(hexbytes(D[0xAE3 - 8:0xAE3 + 3000 + 16], 20))
w('};')
w('const unsigned char *const orground = orgroundmem + 8;')
w()
def sym(decl, off, dims, comment):
    w('/* %s */' % comment)
    w('const unsigned char %s%s = {   /* %04X */' % (decl, ''.join('[%d]' % d for d in dims), off))
    def rec(o, ds, ind):
        if len(ds) == 1:
            return '\n'.join(ind + l.strip() for l in hexbytes(D[o:o + ds[0]]).split('\n'))
        size = 1
        for d in ds[1:]:
            size *= d
        return '\n'.join(ind + '{\n' + rec(o + i * size, ds[1:], ind + '    ') + '\n' + ind + '},' for i in range(ds[0]))
    w(rec(off, dims, '    '))
    w('};')
sym('swplnsym', 0x169B, [2, 16, 64], '비행기: [뒤집힘][방향 0..15] 16x16')
sym('swhitsym', 0x1E9B, [2, 64], '맞아서 똑바로 떨어지는 비행기')
w('/* 이기고 해 지는 쪽으로 날아가는 비행기 4 장.  원본은 endcount 72 일 때 한 프레임')
w('   다섯째(바로 뒤의 판 정보 바이트)를 그리므로 그것도 붙여 둔다 */')
w('const unsigned char swwinsym[5][64] = {   /* 1F1B */')
for i in range(5):
    w('    {')
    w(hexbytes(D[0x1F1B + 64 * i:0x1F1B + 64 * i + 64]).replace('    ', '        '))
    w('    },')
w('};')
g = words(0x201B, 0x76 // 2)
w('GAMES swgames[1] = { {   /* 201B */')
w('    {' + ', '.join(map(str, g[0:8])) + '},')
w('    {' + ', '.join(map(str, g[8:16])) + '},')
w('    {%d, %d},' % (g[16] & 0xFFFF, g[17] & 0xFFFF))
w('    NULL,')
w('    {' + ', '.join(map(str, g[19:39])) + '},')
w('    {' + ', '.join(map(str, g[39:59])) + '},')
w('} };')
sym('swbmbsym', 0x2091, [8, 16], '폭탄: 8 방향 8x8')
sym('swtrgsym', 0x2111, [4, 64], '표적: [종류] 16x16')
sym('swhtrsym', 0x2211, [64], '부서진 표적')
sym('swexpsym', 0x2251, [8, 16], '파편 8x8 (0 은 조종사)')
sym('swflksym', 0x22D1, [2, 64], '새떼 16x16 날갯짓 두 장')
sym('swbrdsym', 0x2351, [2, 2], '새 4x2')
sym('swoxsym', 0x2355, [2, 64], '소 16x16 [서 있다/쓰러졌다]')
short_arr('const short courseadj[3]', 0x23D5, 3)
w()
w('/* 데이터 세그먼트 앞 512 바이트.  화면 위로 벗어난 파편이나 폭탄은 새 그림을 정하지')
w('   않아서, 그 칸을 전에 쓰던 총알의 색 값(81..83)이나 0 이 그림 주소로 남는다.')
w('   원본은 그 주소(데이터 세그먼트 0..FF)의 바이트를 그림으로 읽어 충돌을 본다 */')
w('const unsigned char dslow[512] = {')
w(hexbytes(D[0:512]))
w('};')
w()
w('/* 코드 0C13: 바이트의 점 4개 중 0 이 아닌 점 자리에 11 을 채운 값 (색 바꾸기, 충돌) */')
w('const unsigned char cgaxor[256] = {')
w(hexbytes(bytes(C(0xC13 + i) for i in range(256))))
w('};')
w('/* 코드 0D12 + 편: 1 은 그대로, 2 는 색 1<->2 (3 은 0).  0, 3 은 쓰지 않는다 */')
w('const unsigned char cgamask[4] = { ' + ', '.join('0x%02X' % C(0xD12 + i) for i in range(4)) + ' };')
w()
w('short maxframes = %d;        /* 07E3 */' % words(0x7E3, 1)[0])
w('short pvalue = %d;           /* 07CD */' % words(0x7CD, 1)[0])
w('const char *commfile = %s;   /* 23DB */' % cstr(words(0x23DB, 1, False)[0]))
w('const char *semafile = %s;   /* 23DD */' % cstr(words(0x23DD, 1, False)[0]))
sys.stdout.reconfigure(encoding='utf-8', newline='\n')
print('\n'.join(out))
