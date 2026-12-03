/* ============================================================================
 *  hanfont.c  -  Hangul text (remaster)
 * ----------------------------------------------------------------------------
 *  HSMALL.FNT  Johab 8/4/4-set Hangul font.  360 glyphs x 32 bytes
 *              (initial 8 sets x20 + medial 4 sets x22 + final 4 sets x28), 12x12 inside a 16x16 box.
 *  ESMALL.FNT  Latin font, 256 chars x 16 bytes (8x16 box, actual ink 5x11).
 *
 *  Hangul strings in the source stay UTF-8; they are decoded UTF-8 -> Unicode -> initial/medial/
 *  final, and three pieces are taken from the Johab font and overlaid (same as the Bongbong Hangul edition).
 *  Glyph height 12, Latin width 6, Hangul width 12.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hanfont.h"

static unsigned char *hfnt;             /* HSMALL.FNT 11520 bytes */
static unsigned char *efnt;             /* ESMALL.FNT  4096 bytes */

/* Johab set selection tables (Johab 5-bit code -> position within set / set number) */
static const unsigned char T_JUNG[32] =
    {0,0,0,1,2,3,4,5,0,0,6,7,8,9,10,11,0,0,12,13,14,15,16,17,0,0,18,19,20,21,0,0};
static const unsigned char T_JONG[32] =
    {0,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,0,17,18,19,20,21,22,23,24,25,26,27,0,0};
static const unsigned char T_CHO_NOBAT[22] =
    {0,0,0,0,0,0,0,0,0,1,3,3,3,1,2,4,4,4,2,1,3,0};
static const unsigned char T_CHO_BAT[22] =
    {0,5,5,5,5,5,5,5,5,6,7,7,7,6,6,7,7,7,6,6,7,5};
static const unsigned char T_JONG_BEOL[22] =
    {0,0,2,0,2,1,2,1,2,3,0,2,1,3,3,1,2,1,3,3,1,1};
/* Unicode order -> Johab 5-bit code */
static const unsigned char T_UJUNG[21] =
    {3,4,5,6,7,10,11,12,13,14,15,18,19,20,21,22,23,26,27,28,29};
static const unsigned char T_UJONG[28] =
    {0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21,22,23,24,25,26,27,28,29};

static unsigned char *loadfile(const char *path, long want)
{
    FILE *f = fopen(path, "rb");
    unsigned char *b;

    if (!f)
        return NULL;
    b = (unsigned char *)malloc((size_t)want);
    if (b && fread(b, 1, (size_t)want, f) != (size_t)want) {
        free(b);
        b = NULL;
    }
    fclose(f);
    return b;
}

int han_load(const char *hangul, const char *latin)
{
    if (!hfnt)
        hfnt = loadfile(hangul, 11520L);
    if (!efnt)
        efnt = loadfile(latin, 4096L);
    return hfnt && efnt;
}

static unsigned hrow(int idx, int r)
{
    const unsigned char *g = hfnt + (long)idx * 32;
    return ((unsigned)g[r * 2] << 8) | g[r * 2 + 1];
}

/* one Unicode Hangul syllable -> 12-row bit pattern (16 bits, left is the high bit) */
static void hanrows(int uni, unsigned *out)
{
    int c = uni - 0xAC00;
    int cho = c / 588 + 1, jung = (c % 588) / 28, jong = c % 28;
    int vj = T_JUNG[T_UJUNG[jung]];
    int vg = jong ? T_JONG[T_UJONG[jong]] : 0;
    int ci = (vg ? T_CHO_BAT : T_CHO_NOBAT)[vj];
    int jb = (cho == 1 || cho == 16) ? 0 : 1;
    int r;

    if (vg)
        jb += 2;
    for (r = 0; r < HAN_H; r++) {
        unsigned v = hrow(ci * 20 + cho, r) | hrow(160 + jb * 22 + vj, r);
        if (vg)
            v |= hrow(248 + T_JONG_BEOL[vj] * 28 + vg, r);
        out[r] = v;
    }
}

/* one UTF-8 character (-1 at end) */
static long utf8next(const unsigned char **pp)
{
    const unsigned char *p = *pp;
    unsigned c = *p;

    if (!c)
        return -1;
    if (c < 0x80) {
        *pp = p + 1;
        return c;
    }
    if ((c & 0xE0) == 0xC0 && p[1]) {
        *pp = p + 2;
        return ((c & 0x1F) << 6) | (p[1] & 0x3F);
    }
    if ((c & 0xF0) == 0xE0 && p[1] && p[2]) {
        *pp = p + 3;
        return ((c & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
    }
    *pp = p + 1;
    return '?';
}

static int ishan(long cp)
{
    return cp >= 0xAC00 && cp <= 0xD7A3;
}

int han_width(const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    long cp;
    int w = 0;

    while ((cp = utf8next(&p)) >= 0)
        w += ishan(cp) ? HAN_W : ASC_W;
    return w;
}

/* draw onto the 8-bit screen (width 320).  scaled up sc times, set pixels only */
void han_draw(unsigned char *buf, int x, int y, const char *s, int clr, int sc)
{
    const unsigned char *p = (const unsigned char *)s;
    unsigned rows[HAN_H];
    long cp;
    int r, b, i, j, w, px, py;

    while ((cp = utf8next(&p)) >= 0) {
        if (ishan(cp) && hfnt) {
            hanrows((int)cp, rows);
            w = HAN_W;
        } else {
            for (r = 0; r < HAN_H; r++)
                rows[r] = efnt ? (unsigned)efnt[(cp & 0xFF) * 16 + r] << 8 : 0;
            w = ASC_W;
        }
        for (r = 0; r < HAN_H; r++)
            for (b = 0; b < 16; b++)
                if (rows[r] & (0x8000u >> b))
                    for (i = 0; i < sc; i++)
                        for (j = 0; j < sc; j++) {
                            px = x + b * sc + j;
                            py = y + r * sc + i;
                            if (px >= 0 && px < 320 && py >= 0 && py < 200)
                                buf[py * 320 + px] = (unsigned char)clr;
                        }
        x += w * sc;
    }
}

/* draw with a shadow (one pixel down-right) underneath */
void han_shadow(unsigned char *buf, int x, int y, const char *s, int clr, int shadow, int sc)
{
    han_draw(buf, x + sc, y + sc, s, shadow, sc);
    han_draw(buf, x, y, s, clr, sc);
}

/* centered */
void han_center(unsigned char *buf, int cx, int y, const char *s, int clr, int shadow, int sc)
{
    int x = cx - han_width(s) * sc / 2;

    if (shadow >= 0)
        han_shadow(buf, x, y, s, clr, shadow, sc);
    else
        han_draw(buf, x, y, s, clr, sc);
}
