/* vga_ui.c - remaster: loader screens (menu, picture list, controls, attributes, messages) in 256 colors
 *
 * The loader draws into cga[] in 4 colors with BGI exactly like the original (identical to the original dot for dot).
 * When shown, the meaning of those 4 colors is read and repainted (CGAC0: 1 light green, 2 light red, 3 yellow):
 *   0 background -> top-to-bottom deep navy-purple gradient, text shadows, soft glow around gold frames,
 *                  reddish glow inside red selection rectangles
 *   1 text       -> green steps (brighter at the top of strokes).  A row that is almost all 1 is a "bar" -> green gradient bar,
 *                  0 (text) on a bar is dark green
 *   2 red        -> red steps; rectangles made of long horizontal lines are taken as selection marks and filled
 *   3 yellow line -> gold
 * Palette: 176..190 are the game text steps (vgadata.c), 192..255 are set here (the editor uses them for dirt).
 */
#include <string.h>
#include "dig.h"
#include "vga.h"

#define BG0      192        /* 192..223 background, 32 steps */
#define BAR0     224        /* 224..231 bar */
#define SEL0     232        /* 232..239 inside selection */
#define SHADOW   248
#define GLOW     249        /* around gold frames */
#define BARTXT   250
#define REDGLOW  251
#define G_(s)    (176 + (s))        /* green 0..4 */
#define R_(s)    (181 + (s))        /* red */
#define Y_(s)    (186 + (s))        /* gold */

static u8 px[200][320];

static void rgb(u8 *pal, int i, int r, int g, int b)
{
    pal[i * 3] = r >> 2;
    pal[i * 3 + 1] = g >> 2;
    pal[i * 3 + 2] = b >> 2;
}

static int lerp(int a, int b, int t, int n)
{
    return a + (b - a) * t / n;
}

void vga_uipalette(u8 *pal)
{
    int i;
    for (i = 0; i < 32; i++)            /* #070a20 -> #1a0c2c */
        rgb(pal, BG0 + i, lerp(7, 26, i, 31), lerp(10, 12, i, 31), lerp(32, 44, i, 31));
    for (i = 0; i < 8; i++)             /* bar: bright green at top -> dark green at bottom */
        rgb(pal, BAR0 + i, lerp(150, 20, i, 7), lerp(240, 110, i, 7), lerp(120, 30, i, 7));
    for (i = 0; i < 8; i++)             /* selection: reddish glow */
        rgb(pal, SEL0 + i, lerp(96, 40, i, 7), lerp(24, 8, i, 7), lerp(40, 30, i, 7));
    rgb(pal, SHADOW, 0, 0, 6);
    rgb(pal, GLOW, 60, 44, 24);
    rgb(pal, BARTXT, 4, 36, 10);
    rgb(pal, REDGLOW, 70, 14, 20);
}

struct rect { int l, t, r, b; };

/* find rectangles made of two long red horizontal lines and two vertical lines */
static int findrects(struct rect *rc, int max)
{
    int n = 0, y, x, y2;
    for (y = 0; y < 200 && n < max; y++)
        for (x = 0; x < 320; x++) {
            int l = x, r;
            if (px[y][x] != 2 || (x > 0 && px[y][x - 1] == 2))
                continue;
            for (r = x; r + 1 < 320 && px[y][r + 1] == 2; r++)
                ;
            x = r;
            if (r - l < 16 || (y > 0 && px[y - 1][l] == 2))
                continue;
            for (y2 = y + 4; y2 < 200; y2++) {
                int k, ok = 1;
                if (px[y2][l] != 2 || px[y2][r] != 2)
                    break;
                for (k = l; k <= r && ok; k++)
                    ok = px[y2][k] == 2;
                if (ok) {
                    if (n < max) {
                        rc[n].l = l; rc[n].t = y; rc[n].r = r; rc[n].b = y2;
                        n++;
                    }
                    break;
                }
            }
        }
    return n;
}

void vga_uiview(u8 *out, int editor)
{
    static u8 barrow[200];
    static signed char bartop[200], barh[200];
    struct rect rc[8];
    int nrc, x, y, i;

    for (y = 0; y < 200; y++) {
        const u8 *src = cga + (y & 1) * 0x2000 + (y >> 1) * 80;
        int n1 = 0;
        for (x = 0; x < 80; x++) {
            u8 b = src[x];
            px[y][x * 4] = b >> 6;
            px[y][x * 4 + 1] = (b >> 4) & 3;
            px[y][x * 4 + 2] = (b >> 2) & 3;
            px[y][x * 4 + 3] = b & 3;
        }
        for (x = 0; x < 320; x++)
            n1 += px[y][x] == 1;
        barrow[y] = !editor && n1 >= 200;
    }
    for (y = 0; y < 200; y++) {         /* top and height of each bar */
        if (barrow[y] && (y == 0 || !barrow[y - 1])) {
            int e = y;
            while (e + 1 < 200 && barrow[e + 1])
                e++;
            for (i = y; i <= e; i++) {
                bartop[i] = y > 127 ? 127 : y;
                barh[i] = e - y + 1 > 127 ? 127 : e - y + 1;
            }
        }
    }
    nrc = editor ? 0 : findrects(rc, 8);

    for (y = 0; y < 200; y++)
        for (x = 0; x < 320; x++) {
            int c = px[y][x];
            int up = y > 0 ? px[y - 1][x] : 0, dn = y < 199 ? px[y + 1][x] : 0;
            int lf = x > 0 ? px[y][x - 1] : 0, rt = x < 319 ? px[y][x + 1] : 0;
            u8 o;
            switch (c) {
            case 1:
                if (barrow[y]) {
                    int t = (y - bartop[y]) * 8 / (barh[y] ? barh[y] : 1);
                    o = BAR0 + (t > 7 ? 7 : t);
                } else
                    o = up != 1 ? G_(4) : dn != 1 ? G_(2) : G_(3);
                break;
            case 2:
                o = (lf == 2 && rt == 2) || (up == 2 && dn == 2) ? R_(3) : up != 2 ? R_(4) : dn != 2 ? R_(1) : R_(3);
                break;
            case 3:
                o = up != 3 && dn != 3 && lf == 3 ? Y_(3) : Y_(4);
                break;
            default:
                if (editor) {
                    o = 0;
                    break;
                }
                if (barrow[y]) {
                    o = BARTXT;
                    break;
                }
                o = BG0 + y * 32 / 200;
                for (i = 0; i < nrc; i++)
                    if (x > rc[i].l && x < rc[i].r && y > rc[i].t && y < rc[i].b) {
                        o = SEL0 + (y - rc[i].t) * 8 / (rc[i].b - rc[i].t + 1);
                        break;
                    }
                if (i < nrc)
                    break;
                if (x > 0 && y > 0 && (px[y - 1][x - 1] == 1 || px[y - 1][x - 1] == 2) && !barrow[y - 1])
                    o = SHADOW;
                else if (up == 3 || dn == 3 || lf == 3 || rt == 3)
                    o = GLOW;
                else if (up == 2 || dn == 2 || lf == 2 || rt == 2)
                    o = REDGLOW;
                break;
            }
            out[y * 320 + x] = o;
        }
}
