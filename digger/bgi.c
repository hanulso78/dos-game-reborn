/* bgi.c - the BGI functions used by the loader, on top of cga[] (see bgi.h) */
#include <string.h>
#include "dig.h"
#include "bgi.h"

static int curcol = 3;
static int fillcol = 1;

static inline void pset(int x, int y, int c)
{
    u8 *p, sh;
    if ((unsigned)x >= 320 || (unsigned)y >= 200)
        return;
    p = &cga[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
    sh = 6 - 2 * (x & 3);
    *p = (*p & ~(3 << sh)) | ((c & 3) << sh);
}

static inline int pget(int x, int y)
{
    if ((unsigned)x >= 320 || (unsigned)y >= 200)
        return 0;
    return (cga[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)] >> (6 - 2 * (x & 3))) & 3;
}

void initgraph_cga(void)
{
    sys_int10_setmode(4);
    sys_out(0x3d9, 0x10);                   /* CGAC0: light green/light red/yellow, black background */
    memset(cga, 0, 0x4000);
    curcol = 3;
    fillcol = 1;
    scr_dirty = 1;
}

void closegraph(void)
{
    sys_int10_setmode(3);
}

void setcolor(int c) { curcol = c & 3; }
int  getcolor(void) { return curcol; }
void setactivepage(int p) { (void)p; }
void setvisualpage(int p) { (void)p; }
void settextstyle(int font, int dir, int size) { (void)font; (void)dir; (void)size; }

void putpixel(int x, int y, int c)
{
    pset(x, y, c);
    scr_dirty = 1;
}

int getpixel(int x, int y)
{
    return pget(x, y);
}

void line(int x1, int y1, int x2, int y2)
{
    int dx = x2 > x1 ? x2 - x1 : x1 - x2, sx = x1 < x2 ? 1 : -1;
    int dy = y2 > y1 ? y2 - y1 : y1 - y2, sy = y1 < y2 ? 1 : -1;
    int err, n;
    if (dx >= dy) {
        err = dx / 2;
        for (n = 0; n <= dx; n++) {
            pset(x1, y1, curcol);
            x1 += sx;
            err -= dy;
            if (err < 0) {
                err += dx;
                y1 += sy;
            }
        }
    } else {
        err = dy / 2;
        for (n = 0; n <= dy; n++) {
            pset(x1, y1, curcol);
            y1 += sy;
            err -= dx;
            if (err < 0) {
                err += dy;
                x1 += sx;
            }
        }
    }
    scr_dirty = 1;
}

void rectangle(int l, int t, int r, int b)
{
    line(l, t, r, t);
    line(r, t, r, b);
    line(r, b, l, b);
    line(l, b, l, t);
}

unsigned imagesize(int l, int t, int r, int b)
{
    return 4 + ((r - l + 1) * 2 + 7) / 8 * (b - t + 1);
}

void getimage(int l, int t, int r, int b, void *buf)
{
    u8 *p = buf;
    int w = r - l + 1, h = b - t + 1, bpr = (w * 2 + 7) / 8, x, y;
    p[0] = (w - 1) & 0xff;
    p[1] = (w - 1) >> 8;
    p[2] = (h - 1) & 0xff;
    p[3] = (h - 1) >> 8;
    p += 4;
    for (y = 0; y < h; y++, p += bpr) {
        memset(p, 0, bpr);
        for (x = 0; x < w; x++)
            p[x >> 2] |= pget(l + x, t + y) << (6 - 2 * (x & 3));
    }
}

void putimage(int l, int t, const void *buf, int op)
{
    const u8 *p = buf;
    int w = (p[0] | p[1] << 8) + 1, h = (p[2] | p[3] << 8) + 1, bpr = (w * 2 + 7) / 8, x, y;
    p += 4;
    for (y = 0; y < h; y++, p += bpr)
        for (x = 0; x < w; x++) {
            int s = (p[x >> 2] >> (6 - 2 * (x & 3))) & 3, d = pget(l + x, t + y);
            switch (op) {
            case XOR_PUT: s ^= d; break;
            case OR_PUT:  s |= d; break;
            case AND_PUT: s &= d; break;
            case NOT_PUT: s = ~s & 3; break;
            }
            pset(l + x, t + y, s);
        }
    scr_dirty = 1;
}

void setfillstyle(int pattern, int color)
{
    (void)pattern;                          /* the loader uses only SOLID_FILL(1) */
    fillcol = color & 3;
}

/* Fill connected dots that are not the border color (by horizontal spans, 4 directions) */
void floodfill(int x, int y, int border)
{
    static short stk[4096][2];
    static u8 done[200][320];
    int sp = 0;
    memset(done, 0, sizeof done);
    stk[sp][0] = x;
    stk[sp][1] = y;
    sp++;
    while (sp > 0) {
        int l, r, i;
        sp--;
        x = stk[sp][0];
        y = stk[sp][1];
        if ((unsigned)y >= 200 || (unsigned)x >= 320 || done[y][x] || pget(x, y) == border)
            continue;
        for (l = x; l > 0 && !done[y][l - 1] && pget(l - 1, y) != border; l--)
            ;
        for (r = x; r < 319 && !done[y][r + 1] && pget(r + 1, y) != border; r++)
            ;
        for (i = l; i <= r; i++) {
            pset(i, y, fillcol);
            done[y][i] = 1;
        }
        for (i = l; i <= r; i++) {
            int d;
            for (d = -1; d <= 1; d += 2) {
                int yy = y + d;
                if ((unsigned)yy < 200 && !done[yy][i] && pget(i, yy) != border && sp < 4096) {
                    stk[sp][0] = i;
                    stk[sp][1] = yy;
                    sp++;
                }
            }
        }
    }
    scr_dirty = 1;
}

void outtextxy(int x, int y, const char *s)
{
    for (; *s; s++) {
        int c = (u8)*s, n, k;
        const signed char *g;
        if (c < 32 || c > 126)
            c = '?';
        g = bgi_font_data + bgi_font_off[c - 32];
        n = g[1];
        for (k = 0; k < n; k++)
            pset(x + g[2 + 2 * k], y + g[3 + 2 * k], curcol);
        x += g[0];
    }
    scr_dirty = 1;
}

int textwidth(const char *s)
{
    int w = 0;
    for (; *s; s++) {
        int c = (u8)*s;
        if (c < 32 || c > 126)
            c = '?';
        w += bgi_font_data[bgi_font_off[c - 32]];
    }
    return w;
}
