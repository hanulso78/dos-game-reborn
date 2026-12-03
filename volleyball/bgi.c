/* ============================================================================
 *  bgi.c  -  Borland BGI functions (graphics.lib + CGA driver) called by the original, on cga[]
 * ----------------------------------------------------------------------------
 *  initgraph(CGA, CGAC3) = 320x200 4 colors (0 black, 1 cyan, 2 magenta, 3 light gray).
 *  Like the driver, only the low two bits of the color number are used (setcolor(15) = 3).
 *  Text (default 8x8 font): the CGA driver draws 'A'..'z' with its own built-in font and the rest
 *  with the BIOS ROM font (F000:FA6E), and draws '0' as 'O'.  The text background
 *  is left untouched.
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
    vga_court = 1;                      /* the original calls cleardevice only when drawing the court */
#endif
    cpx = cpy = 0;
}

void setcolor(int c) { curcol = c & 3; }

void setfillstyle(int pattern, int color)
{
    (void)pattern;                      /* the original uses only SOLID_FILL(1) */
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

/* the original only draws radius-1 circles (serve marker).  The pixels the driver plots */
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
    return blank;                       /* int 1Fh upper font: never used by the original */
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
