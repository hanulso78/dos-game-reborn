/* ============================================================================
 *  swgrph.c  -  drawing (assembly in the original, code 07B3..0D15 and 053C..06AA)
 * ----------------------------------------------------------------------------
 *  The original draws straight into CGA 320x200 4-color screen memory (B800).  4 pixels per byte
 *  (left pixel in the high bits), even lines from 0000, odd lines from 2000.
 *  All sprites are drawn with XOR, so drawing again at the same spot erases them.
 *
 *  The bottom gauges/map are first drawn into the "off-screen buffer" (2604, 8K) inside the data
 *  segment, then moved to the bottom half of the screen.  After that a corner of this buffer is used
 *  as a scratch canvas for collision checks (swcollsn.c).  The buffer's line pitch is 1000h; addresses
 *  are computed as for the screen, but with base 2604-1000 so that only the bottom half falls in the buffer.
 *
 *  This version keeps both memories as arrays and follows the assembly's address arithmetic
 *  (including 16-bit overflow) exactly, because collision results must match the original pixel for pixel.
 *
 *  The original printed text through the BIOS (int 10h).  This imitates how the BIOS prints text
 *  on a graphics screen (8x8 font, XOR if color bit 7 is set).
 * ========================================================================== */
#include <string.h>
#include "sw.h"

unsigned char cgascreen[0x10000];       /* B800 segment (first 16K is the screen) */
unsigned char dsimage[0x10000];         /* data segment imitation - only the buffer area is used */

#define BUFSEG      0x2604              /* data segment offset where the buffer was */

static unsigned char *dispseg = cgascreen;  /* 4622 */
static unsigned short dispoff;              /* 4624 */
static unsigned short interlace = 0x2000;   /* 4626 */
static unsigned char savegrnd[SCR_WDTH];    /* 085F ground drawn last time */

#define SEG(off)    dispseg[(unsigned short)(off)]

/* ---------------------------------------------------------------------------
 *  original: 3AA3 3A81  choose where to draw
 * ------------------------------------------------------------------------- */
void setvscreen(void)
{
    dispseg = cgascreen;
    dispoff = 0;
    interlace = 0x2000;
}

void setvbuffer(void)
{
    dispseg = dsimage;
    dispoff = BUFSEG - 0x1000;
    interlace = 0x1000;
}

/* original: 3B2C */
void clrbuffer(void)
{
    memset(dsimage + BUFSEG, 0, 0x2000);
}

/* original: 3ABF  clear the top half of the screen and move the buffer to the bottom half */
void copybuffer(void)
{
    memset(cgascreen, 0, 0x1000);
    memset(cgascreen + 0x2000, 0, 0x1000);
    memcpy(cgascreen + 0x1000, dsimage + BUFSEG, 0x1000);
    memcpy(cgascreen + 0x3000, dsimage + BUFSEG + 0x1000, 0x1000);
}

/* byte address of pixel (x, y) - y is 0 at the bottom, screen line is 199-y */
static unsigned short pixaddr(int x, int y, int *shift)
{
    unsigned short row = (unsigned short)(199 - y);
    unsigned short off;

    *shift = (3 - (x & 3)) * 2;
    off = (unsigned short)((((unsigned long)(row >> 1) * 320) + (unsigned short)x) >> 2);
    if (row & 1)
        off += interlace;
    return (unsigned short)(off + dispoff);
}

/* ---------------------------------------------------------------------------
 *  original: 0992/0AAF  plot a pixel (XOR if clr bit 7 is set)
 * ------------------------------------------------------------------------- */
void swpntcol(int x, int y, int clr)
{
    int cl;
    unsigned short off = pixaddr(x, y, &cl);
    unsigned char b, al = (unsigned char)clr;

    if (al & 0x80)
        SEG(off) ^= (unsigned char)((al & 0x7F) << cl);
    else {
        b = SEG(off);
        b ^= b & (unsigned char)(3 << cl);
        b |= (unsigned char)((al << cl) | (al >> (8 - cl)));   /* rol */
        SEG(off) = b;
    }
}

/* original: 0A2D/0B0D  plot a pixel and return the previous color */
int swpixel(int x, int y, int clr)
{
    int cl;
    unsigned short off = pixaddr(x, y, &cl);
    unsigned char old, al = (unsigned char)clr;

    old = SEG(off) & (unsigned char)(3 << cl);
    if (al & 0x80)
        SEG(off) ^= (unsigned char)((al & 0x7F) << cl);
    else {
        SEG(off) ^= old;
        SEG(off) |= (unsigned char)((al << cl) | (al >> (8 - cl)));
    }
    return old >> cl;
}

/* ---------------------------------------------------------------------------
 *  original: 0B70  prepare to draw an image: clip at the right/bottom edge
 * ------------------------------------------------------------------------- */
struct symset {
    unsigned short off;         /* di */
    int shift;                  /* cl  (x & 3) * 2 */
    int width;                  /* al  bytes per line */
    int skip;                   /* ah  clipped bytes (negative if not clipped) */
    int height;                 /* bp */
    unsigned short delta;       /* bx  to the next line */
    unsigned short delta2;      /* 085B */
};

static void symsetup(OBJECTS *ob, int x, int y, struct symset *s)
{
    unsigned short row = (unsigned short)(199 - y), avail;
    int w, h;

    s->shift = (x & 3) * 2;
    w = (unsigned char)(ob->ob_symwdt >> 2);
    avail = (unsigned char)(0x50 - ((unsigned short)x >> 2));
    s->skip = (signed char)(unsigned char)(w - avail);
    if (s->skip > 0)
        w = avail;
    s->width = w;
    h = (unsigned short)ob->ob_symhgt;
    if ((unsigned short)h > (unsigned short)(200 - row))
        h = (unsigned short)(200 - row);
    s->height = h;
    s->off = (unsigned short)((((unsigned long)(row >> 1) * 320) + (unsigned short)x) >> 2);
    s->delta2 = (unsigned short)(0x50 - interlace);
    s->delta = interlace;
    if (row & 1) {
        s->off += interlace;
        s->delta = s->delta2;
        s->delta2 = interlace;
    }
    s->off += dispoff;
}

static int ispixel(OBJECTS *ob)
{
    return ob->ob_symhgt == 1 && ob->ob_symwdt == 1;
}

/* if the image address is left as a color value or 0, read the start of the data segment like the original */
static const unsigned char *symdata(const unsigned char *sym)
{
    if ((uintptr_t)sym < 0x100)
        return dslow + (uintptr_t)sym;
    return sym;
}

static void nextline(struct symset *s)
{
    unsigned short t;

    s->off += s->delta;
    t = s->delta;
    s->delta = s->delta2;
    s->delta2 = t;
}

/* ---------------------------------------------------------------------------
 *  original: 0A4A  draw an image with XOR (side 2 swaps colors 1 <-> 2 and clears 3)
 * ------------------------------------------------------------------------- */
void drawsym(OBJECTS *ob, int x, int y, const unsigned char *sym, int clr)
{
    struct symset s;
    unsigned char mask = cgamask[clr & 3], ch, dh, dl;
    int line, i;
    unsigned short di;

    if (ispixel(ob)) {
        swpntcol(x, y, CLRSYM(sym));
        return;
    }
    symsetup(ob, x, y, &s);
    if (!(s.width | ((s.skip & 0xFF) << 8)))    /* original: or ax,ax (width 0 means a dot) */
        return;
    sym = symdata(sym);
    for (line = s.height; line; --line) {       /* if bp is 0, 65536 times - never happens */
        di = s.off;
        ch = 0;
        for (i = 0; i < (s.width ? s.width : 256); ++i) {
            dh = (unsigned char)(*sym >> s.shift);
            dl = (unsigned char)(*sym << (8 - s.shift));
            dh |= ch;
            dh ^= cgaxor[dh] & mask;
            SEG(di) ^= dh;
            ch = dl;
            ++sym;
            ++di;
        }
        if (s.skip >= 0)
            sym += s.skip;
        else if (ch) {
            ch ^= cgaxor[ch] & mask;
            SEG(di) ^= ch;
        }
        nextline(&s);
    }
}

/* ---------------------------------------------------------------------------
 *  original: 09AF  collision check: draw the image with XOR and see if it overlaps existing pixels
 * ------------------------------------------------------------------------- */
int collsym(int x, int y, OBJECTS *ob)
{
    struct symset s;
    const unsigned char *sym = ob->ob_newsym;
    unsigned char ch, dh, dl, hit = 0;
    int line, i;
    unsigned short di;

    if (ispixel(ob))
        return swpixel(x, y, CLRSYM(sym));
    symsetup(ob, x, y, &s);
    sym = symdata(sym);
    for (line = s.height; line; --line) {
        di = s.off;
        ch = 0;
        for (i = 0; i < (s.width ? s.width : 256); ++i) {
            dh = (unsigned char)(*sym >> s.shift);
            dl = (unsigned char)(*sym << (8 - s.shift));
            dh |= ch;
            hit |= cgaxor[dh] & SEG(di);
            SEG(di) ^= dh;
            ch = dl;
            ++sym;
            ++di;
        }
        if (s.skip >= 0)
            sym += s.skip;
        else if (ch) {
            hit |= cgaxor[ch] & SEG(di);
            SEG(di) ^= ch;
        }
        nextline(&s);
    }
    return hit;
}

/* original: 096F  an object onto the collision canvas */
void colldraw(int x, int y, OBJECTS *ob)
{
    drawsym(ob, x, y, ob->ob_newsym, ob->ob_clr);
}

/* original: 093C  clear the collision canvas (bottom corner of the buffer, 48x16) */
void collclear(void)
{
    unsigned short si = (unsigned short)(dispoff + 0x1EF0), di;
    int bank, n;

    for (bank = 0; bank < 2; ++bank) {
        di = si;
        for (n = 0; n < 8; ++n) {
            memset(&SEG(di), 0, 12);    /* inside the buffer, so no overflow */
            di -= 0x50;
        }
        si += interlace;
    }
}

/* ---------------------------------------------------------------------------
 *  original: 07B3  draw objects - erase and redraw only what changed
 * ------------------------------------------------------------------------- */
void swdisp(void)
{
    OBJECTS *ob;

    setvscreen();
    for (ob = objtop; ob; ob = ob->ob_next) {
        if (!(ob->ob_delflg && ob->ob_drawflg && ob->ob_symhgt != 1
              && ob->ob_oldsym == ob->ob_newsym && ob->ob_y == ob->ob_oldy
              && ob->ob_oldx + displx == ob->ob_x)) {
            if (ob->ob_delflg)
                drawsym(ob, ob->ob_oldx, ob->ob_oldy, ob->ob_oldsym, ob->ob_clr);
            if (!ob->ob_drawflg)
                continue;
            if (ob->ob_x < displx || ob->ob_x > disprx) {
                ob->ob_drawflg = 0;
                continue;
            }
            ob->ob_oldx = ob->ob_x - displx;
            ob->ob_oldy = ob->ob_y;
            drawsym(ob, ob->ob_oldx, ob->ob_oldy, ob->ob_newsym, ob->ob_clr);
        }
        if (ob->ob_drawf)
            (*ob->ob_drawf)(ob);
    }
    for (ob = deltop; ob; ob = ob->ob_next)
        if (ob->ob_delflg)
            drawsym(ob, ob->ob_oldx, ob->ob_oldy, ob->ob_oldsym, ob->ob_clr);
    dispgrnd();
    dispinit = 0;
    forcdisp = 0;
}

/* ---------------------------------------------------------------------------
 *  original: 08C2  ground height line, 320 columns (white XOR, joined vertically when the height changes)
 * ------------------------------------------------------------------------- */
static void drawgrnd(const unsigned char *h)
{
    unsigned short dx = interlace, bx = (unsigned short)(interlace - 0x50), t, di;
    const unsigned char *end = h + SCR_WDTH;
    unsigned char al, ah, ch = 0xC0, cl = h[0];

    di = (unsigned short)((unsigned char)((unsigned char)(0xC7 - cl) >> 1) * 0x50);
    if (!(cl & 1)) {                    /* start on an odd line */
        di += dx;
        bx = (unsigned short)-bx;
        dx = (unsigned short)-dx;
        t = dx; dx = bx; bx = t;
    }
    di += dispoff;
    ah = h[0];
    for (;;) {
        al = *h++;
        if (al > ah) {                  /* going up */
            do {
                di += bx;
                bx = (unsigned short)-bx;
                dx = (unsigned short)-dx;
                t = dx; dx = bx; bx = t;
                SEG(di) ^= ch;
                ++ah;
            } while (al != ah);
        } else if (al < ah) {           /* going down */
            do {
                di += dx;
                bx = (unsigned short)-bx;
                dx = (unsigned short)-dx;
                t = dx; dx = bx; bx = t;
                SEG(di) ^= ch;
                --ah;
            } while (al != ah);
        } else
            SEG(di) ^= ch;
        ch >>= 2;
        if (!ch) {
            ++di;
            ch = 0xC0;
            if (h >= end)
                break;
        }
    }
}

/* original: 0887  ground: if the screen moved or the ground changed, erase the old line and draw anew */
void dispgrnd(void)
{
    if (dispinit != 1) {
        if (!dispdx && !forcdisp)
            return;
        drawgrnd(savegrnd);
    }
    memcpy(savegrnd, ground + displx, SCR_WDTH);
    drawgrnd(savegrnd);
}

/* ============================================================================
 *  BIOS text (original: 053C 0556 0571 0687, int 10h AH=0Ah in 3414)
 * ========================================================================== */
static int currow, curcol;
static unsigned char curclr;            /* 0805 */

/* one character at the cursor (graphics screen) */
static void biosglyph(int c, int clr)
{
    const unsigned char *g = sys_font8x8() + (c & 0xFF) * 8;
    unsigned short bits, off;
    int y, x;

    for (y = 0; y < 8; ++y) {
        int py = currow * 8 + y;
        off = (unsigned short)((py >> 1) * 80 + ((py & 1) ? 0x2000 : 0) + curcol * 2);
        bits = 0;
        for (x = 0; x < 8; ++x)
            bits = (unsigned short)((bits << 2) | ((g[y] & (0x80 >> x)) ? (clr & 3) : 0));
        if (clr & 0x80) {
            cgascreen[off] ^= (unsigned char)(bits >> 8);
            cgascreen[off + 1] ^= (unsigned char)bits;
        } else {
            cgascreen[off] = (unsigned char)(bits >> 8);
            cgascreen[off + 1] = (unsigned char)bits;
        }
    }
}

/* scroll up one line (graphics screen, blank area is 0) */
static void biosscroll(void)
{
    int bank;

    for (bank = 0; bank < 0x4000; bank += 0x2000) {
        memmove(cgascreen + bank, cgascreen + bank + 320, 0x2000 - 320 - 192);
        memset(cgascreen + bank + 0x2000 - 192 - 320, 0, 320);
    }
}

/* original: 053C  teletype (AH=0Eh) */
void swputc(int c)
{
    c &= 0xFF;
    if (!sys_graphmode()) {
        sys_textputc(c);
        return;
    }
    switch (c) {
    case '\r':
        curcol = 0;
        return;
    case '\n':
        break;
    case '\b':
        if (curcol)
            --curcol;
        return;
    case 7:
        return;
    default:
        biosglyph(c, curclr);
        if (++curcol < 40)
            return;
        curcol = 0;
        break;
    }
    if (++currow > 24) {
        currow = 24;
        biosscroll();
    }
}

/* original: 0687 */
void swputs(const char *s)
{
    while (*s)
        swputc((unsigned char)*s++);
}

/* original: int 10h AH=0Ah inside 3414  same character n times from the cursor (cursor unchanged) */
void swputnc(int c, int clr, int n)
{
    int col = curcol;

    if (!sys_graphmode())
        return;
    while (n-- > 0 && curcol < 40) {
        biosglyph(c, clr);
        ++curcol;
    }
    curcol = col;
}

/* original: 0556 */
void swposcur(int col, int row)
{
    curcol = col;
    currow = row;
}

/* original: 0571 */
void swcolour(int c)
{
    curclr = (unsigned char)c;
}

/* changing the mode makes the BIOS clear the screen and cursor */
void biosreset(void)
{
    memset(cgascreen, 0, sizeof cgascreen);
    currow = curcol = 0;
}
