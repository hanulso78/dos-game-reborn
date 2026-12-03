/* ============================================================================
 *  bgi.c  -  원본이 부르는 Borland BGI (graphics.lib + CGA 드라이버) 함수를 cga[] 위에
 * ----------------------------------------------------------------------------
 *  initgraph(CGA, CGAC3) = 320x200 4 색 (0 검정, 1 청록, 2 자홍, 3 밝은 회색).
 *  색 번호는 드라이버처럼 아래 두 비트만 쓴다 (setcolor(15) = 3).
 *  글자(기본 8x8 글꼴): CGA 드라이버는 'A'..'z' 를 자기 안의 글꼴로, 나머지는
 *  BIOS ROM 글꼴(F000:FA6E)로 그리고, '0' 은 'O' 로 바꿔 그린다.  글자 바탕은
 *  건드리지 않는다.
 * ========================================================================== */
#include <string.h>
#include "av.h"

static int curcol = 3, fillcol = 3, cpx, cpy;

static void pset(int x, int y, int c)
{
    u8 *p, sh;
    if ((unsigned)x >= 320 || (unsigned)y >= 200)
        return;
    p = &cga[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
    TAG(p - cga, TG_UI);
    sh = 6 - 2 * (x & 3);
    *p = (u8)((*p & ~(3 << sh)) | ((c & 3) << sh));
}

int bgi_init(void)
{
    sys_setmode(4);
    memset(cga, 0, 0x8000);
#ifdef AVVGA
    memset(cgatag, 0, sizeof cgatag);
    vga_court = 0;
#endif
    curcol = 3;
    fillcol = 3;
    cpx = cpy = 0;
    return 0;
}

void closegraph(void)
{
    sys_setmode(3);
}

void cleardevice(void)
{
    int y;
    for (y = 0; y < 200; y++) {
        memset(&cga[(y & 1) * 0x2000 + (y >> 1) * 80], 0, 80);
#ifdef AVVGA
        memset(&cgatag[(y & 1) * 0x2000 + (y >> 1) * 80], TG_NONE, 80);
#endif
    }
#ifdef AVVGA
    vga_court = 1;                      /* 원본은 cleardevice 를 코트 그릴 때만 부른다 */
#endif
    cpx = cpy = 0;
}

void setcolor(int c) { curcol = c & 3; }

void setfillstyle(int pattern, int color)
{
    (void)pattern;                      /* 원본은 SOLID_FILL(1) 만 쓴다 */
    fillcol = color & 3;
}

void bar(int l, int t, int r, int b)
{
    int x, y;
    for (y = t; y <= b; y++)
        for (x = l; x <= r; x++)
            pset(x, y, fillcol);
}

static void hline(int x1, int x2, int y)
{
    for (; x1 <= x2; x1++)
        pset(x1, y, curcol);
}

static void vline(int x, int y1, int y2)
{
    for (; y1 <= y2; y1++)
        pset(x, y1, curcol);
}

void rectangle(int l, int t, int r, int b)
{
    hline(l, r, t);
    hline(l, r, b);
    vline(l, t, b);
    vline(r, t, b);
}

/* 원본은 반지름 1 동그라미만 그린다 (서브권 표시).  드라이버가 찍은 점들 */
void circle(int x, int y, int r)
{
    (void)r;
    pset(x, y - 1, curcol);
    pset(x - 1, y, curcol);
    pset(x + 1, y, curcol);
    pset(x, y + 1, curcol);
}

unsigned imagesize(int l, int t, int r, int b)
{
    return 4 + ((r - l + 4) >> 2) * (b - t + 1) + 2;
}

void getimage(int l, int t, int r, int b, void *buf)
{
    u8 *p = buf;
    int x, y, bw = (r - l + 4) >> 2;
    *(u16 *)p = (u16)(r - l);
    *(u16 *)(p + 2) = (u16)(b - t);
    p += 4;
    for (y = t; y <= b; y++) {
        memset(p, 0, bw);
        for (x = l; x < l + bw * 4; x++) {
            int c = (cga[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)] >> (6 - 2 * (x & 3))) & 3;
            p[(x - l) >> 2] |= (u8)(c << (6 - 2 * ((x - l) & 3)));
        }
        p += bw;
    }
}

static const u8 *glyph(u8 c)
{
    static const u8 blank[8];
    if (c == '0')
        c = 'O';
    if (c >= 0x41 && c < 0x7b)
        return drv_font[c - 0x41];
    if (c < 0x80)
        return rom_font[c];
    return blank;                       /* int 1Fh 윗 글꼴: 원본에서 쓸 일이 없다 */
}

void outtextxy(int x, int y, const char *s)
{
    int i, j;
    for (; *s; s++, x += 8) {
        const u8 *g = glyph((u8)*s);
        for (j = 0; j < 8; j++)
            for (i = 0; i < 8; i++)
                if (g[j] & (0x80 >> i))
                    pset(x + i, y + j, curcol);
    }
}

void outtext(const char *s)
{
    outtextxy(cpx, cpy, s);
    cpx += 8 * (int)strlen(s);
}
