/* ld_edit.c - the loader's picture (level) editor (original 09F2) and cell drawing (0A92, 0BAD..0D38)
 *
 * A level is 15 x 10 cells (row-major), a cell is 20 x 18 dots.
 * Cell (x, y) has its top left at (x*20+4, y*18+16); the 4 dots around it are the dirt border.
 * Cell characters: ' ' dirt, 'H' horizontal tunnel, 'V' vertical tunnel, 'S' round tunnel ("Sphere"),
 *          'C' emerald, 'B' gold bag (up to 7 per level).
 * On the right (x 313) the level numbers 1..8 run vertically; the current level is color 3.
 *
 * Edit (edit = 1): a cross cursor blinks on the cell.
 *   arrows/Home/End/PgUp/PgDn  move cursor
 *   F1 G   gold bag      F2 E  emerald         F5 H  horizontal tunnel
 *   F6 V   vertical tunnel   F8 S  round tunnel    space  erase to dirt
 *   1..8   change level (if current level, cursor to the start position (7,9))
 *   ESC F10 Alt-X  quit.  Returns 1 if anything was changed.
 * View (edit = 0): the level number blinks; up/down and 1..8 flip through levels.
 */
#include <string.h>
#include "dig.h"
#include "ld.h"
#include "bgi.h"

/* Cell (x, y) of level lev (1..8).  150 bytes per level from 0002 of the picture buffer */
#define CELL(pic, lev, x, y)  ((pic)[2 + ((lev) - 1) * 150 + (y) * 15 + (x)])

/* ---- image data (each module's data segment) ---- */

/* 1E67:0002 emerald 20 x 18 (2 = not drawn) */
static const u8 emerald_bmp[18 * 20] = {
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,
    2,2,2,2,0,0,1,1,1,1,1,1,1,0,0,2,2,2,2,2,
    2,2,2,0,0,1,1,1,1,1,1,1,1,1,0,0,2,2,2,2,
    2,2,0,0,1,1,3,1,1,1,1,1,1,1,1,0,0,2,2,2,
    2,2,2,0,0,1,1,3,1,1,1,1,0,1,0,0,2,2,2,2,
    2,2,2,2,0,0,1,1,3,1,1,0,1,0,0,2,2,2,2,2,
    2,2,2,2,2,0,0,1,1,1,0,1,0,0,2,2,2,2,2,2,
    2,2,2,2,2,2,0,0,1,1,1,0,0,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,0,0,1,0,0,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,0,0,0,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
};

/* 1E7D:000A gold bag 20 x 18 (only 0 and 3 are drawn) */
static const u8 bag_bmp[18 * 20] = {
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,0,0,0,0,0,0,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,0,3,3,3,3,0,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,0,3,3,0,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,0,0,3,3,3,3,0,0,2,2,2,2,2,2,
    2,2,2,2,2,0,3,3,3,3,3,3,3,3,0,2,2,2,2,2,
    2,2,2,2,0,3,3,3,3,0,0,3,3,3,3,0,2,2,2,2,
    2,2,2,0,3,3,0,0,0,0,0,0,0,0,3,3,0,2,2,2,
    2,2,0,3,3,0,0,3,3,0,0,3,3,3,3,3,3,0,2,2,
    2,2,0,3,3,0,0,0,0,0,0,0,0,0,0,3,3,0,2,2,
    2,2,0,3,3,3,3,3,3,0,0,3,3,0,0,3,3,0,2,2,
    2,2,0,3,3,0,0,3,3,0,0,3,3,0,0,3,3,0,2,2,
    2,2,0,3,3,3,0,0,0,0,0,0,0,0,3,3,3,0,2,2,
    2,2,2,0,3,3,3,3,3,0,0,3,3,3,3,3,0,2,2,2,
    2,2,2,2,0,0,3,3,3,3,3,3,3,3,0,0,2,2,2,2,
    2,2,2,2,2,2,0,0,0,0,0,0,0,0,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
};

/* 1E94:0002 round tunnel background (getimage, pointer at 1E94:0066) */
static u8 hole_img[100];

/* 1E9A:000A dirt pattern: 4 rows per level, dot colors per row (0 wraps to the row start) */
static const u8 dirt_pat[8 * 4 * 11] = {
    2,2,3,3,3,3,3,3,2,2,0,
    3,2,2,3,3,3,3,2,2,3,0,
    3,3,2,2,3,3,2,2,3,3,0,
    3,3,3,2,2,2,2,3,3,3,0,
    1,1,2,2,1,1,2,2,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    2,2,1,1,2,2,1,1,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    2,2,3,3,2,2,3,3,0,0,0,
    3,2,2,3,3,2,2,3,0,0,0,
    3,3,2,2,3,3,2,2,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
    1,1,3,3,3,3,3,3,1,1,0,
    3,1,1,3,3,3,3,1,1,3,0,
    3,3,1,1,3,3,1,1,3,3,0,
    3,3,3,1,1,1,1,3,3,3,0,
    2,2,3,3,3,3,3,3,2,2,0,
    3,1,1,3,3,3,3,1,1,3,0,
    3,3,2,2,3,3,2,2,3,3,0,
    3,3,3,1,1,1,1,3,3,3,0,
    1,1,2,2,1,1,2,2,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    1,1,2,2,1,1,2,2,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    2,2,3,3,2,2,3,3,0,0,0,
    3,1,1,3,3,1,1,3,0,0,0,
    3,3,1,1,3,3,1,1,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
    3,3,2,2,3,3,2,2,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
    2,2,3,3,2,2,3,3,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
};

/* 1E9A:016A start position of the left border pattern per level (+4) */
static const u8 dirt_x0[8] = { 10, 8, 8, 10, 10, 8, 8, 8 };

/* 1E9A:0172 row within cell -> pattern row (even cell rows / odd cell rows: 18 rows, so offset by two rows) */
static const u8 dirt_row[2][18] = {
    { 0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1 },
    { 2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3 },
};

/* 1E9A:0196, 1E9A:01FA one dirt cell (even/odd rows), pointer at 1E9A:025E */
static u8 dirt_tile[2][100];

/* 1EC0:0006 horizontal tunnel edge (0 dots drawn black) */
static const u8 htun_bmp[18 * 20] = {
    2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,
    0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,
};
static const int htun_rows[3] = { 0, 16, 17 };   /* 1EC0:016E rows to check */
static u8 htun_img[100];                          /* 1EC0:0174 (pointer 1EC0:01D8) */

/* 1EDD:000C vertical tunnel edge */
static const u8 vtun_bmp[18 * 20] = {
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
};
static const int vtun_cols[4] = { 0, 1, 18, 19 };  /* 1EDD:0174 columns to check */
static u8 vtun_img[100];                           /* 1EDD:017C (pointer 1EDD:01E0) */

/* 0A92:0003 level number n (1..8) on the right in color color */
static void ed_levelno(int n, int color)
{
    setcolor(color);
    switch (n) {
    case 1: outtextxy(0x13a, 0x1e, "1"); break;    /* only 1 is one dot to the right */
    case 2: outtextxy(0x139, 0x32, "2"); break;
    case 3: outtextxy(0x139, 0x46, "3"); break;
    case 4: outtextxy(0x139, 0x5a, "4"); break;
    case 5: outtextxy(0x139, 0x6e, "5"); break;
    case 6: outtextxy(0x139, 0x82, "6"); break;
    case 7: outtextxy(0x139, 0x96, "7"); break;
    case 8: outtextxy(0x139, 0xaa, "8"); break;
    }
}

/* 0BAD:0001 emerald at cell (cx, cy) (only the image's middle rows 4..13, columns 2..16 are checked) */
static void ed_emerald(int cx, int cy)
{
    int x = cx * 20 + 4, y = cy * 18 + 16, i, j;

    for (i = 4; i <= 13; i++)
        for (j = 2; j <= 16; j++)
            switch (emerald_bmp[i * 20 + j]) {
            case 0: putpixel(x + j, y + i, 0); break;
            case 3: putpixel(x + j, y + i, 3); break;
            case 1: putpixel(x + j, y + i, 1); break;
            }
}

/* 0BBA:000F gold bag at cell (cx, cy) (drawn straight over whatever was underneath) */
static void ed_bag(int cx, int cy)
{
    int x = cx * 20 + 4, y = cy * 18 + 16, i, j;

    for (i = 0; i <= 17; i++)
        for (j = 0; j <= 19; j++)
            switch (bag_bmp[i * 20 + j]) {
            case 0: putpixel(x + j, y + i, 0); break;
            case 3: putpixel(x + j, y + i, 3); break;
            }
}

/* 0BC6:0002 round tunnel ('S') at cell (cx, cy).  (-1,-1) captures the background */
static void ed_hole(int cx, int cy)
{
    int x, y;

    if (cx == -1 && cy == -1) {
        getimage(1, 1, 0x12, 0x10, hole_img);   /* freshly cleared screen: black 18 x 16 */
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    putimage(x + 1, y + 1, hole_img, COPY_PUT);
    setcolor(0);
    line(x + 1, y, x + 18, y);                  /* cell outline */
    line(x + 1, y + 17, x + 18, y + 17);
    line(x, y + 1, x, y + 16);
    line(x + 19, y + 1, x + 19, y + 16);
    line(x + 4, y - 1, x + 15, y - 1);          /* round upward */
    line(x + 7, y - 2, x + 12, y - 2);
    line(x + 4, y + 18, x + 15, y + 18);        /* downward */
    line(x + 7, y + 19, x + 12, y + 19);
    line(x - 1, y + 3, x - 1, y + 14);          /* to the left */
    line(x - 2, y + 5, x - 2, y + 12);
    line(x - 3, y + 7, x - 3, y + 10);
    line(x + 20, y + 3, x + 20, y + 14);        /* to the right */
    line(x + 21, y + 5, x + 21, y + 12);
    line(x + 22, y + 7, x + 22, y + 10);
}

/* Color of the *si-th dot of pattern row row (back to row start on 0).  Unrolled inside 0BE7 in the original */
static int dirt_px(int row, int *si)
{
    int c;

    if (dirt_pat[row * 11 + *si] == 0)
        *si = 0;
    c = dirt_pat[row * 11 + *si];
    ++*si;
    return c;
}

/* 0BE7:0009 cell (cx, cy) to level lev's dirt (plus border for edge cells).
 * Only cells (0,0) and (0,1) are built by plotting dots and captured; the rest use putimage */
static void ed_dirt(int cx, int cy, int lev)
{
    int base = (lev - 1) * 4, x, y, ph, i, j, si;

    if (cx == 0 && cy == 0) {
        /* the four 4 x 4 border corners (x 0..3 / 304..307, y 12..15 / 196..199) */
        x = 0;
        y = 12;
        for (i = 0; i <= 3; i++) {
            int c;
            si = dirt_x0[lev - 1] - 4;
            for (j = 0; j <= 3; j++) {
                c = dirt_px(base + i, &si);
                putpixel(x + j, y + i, c);
                putpixel(x + j, y + i + 0xb8, c);
            }
            for (j = 0x130; j <= 0x133; j++) {  /* si continues */
                c = dirt_px(base + i, &si);
                putpixel(x + j, y + i, c);
                putpixel(x + j, y + i + 0xb8, c);
            }
        }
    }
    x = cx * 20;
    y = cy * 18;
    ph = y % 4 != 0;                            /* on odd cell rows the pattern is offset by two rows */
    x += 4;
    y += 16;
    if ((cx == 0 && cy == 0) || (cx == 0 && cy == 1)) {
        for (i = 0; i <= 17; i++) {
            si = 0;
            for (j = 0; j <= 19; j++)
                putpixel(x + j, y + i, dirt_px(dirt_row[ph][i] + base, &si));
        }
        getimage(x, y, x + 19, y + 17, dirt_tile[ph]);
    } else
        putimage(x, y, dirt_tile[ph], COPY_PUT);

    if (cy == 0)                                /* top border (y 12..15) */
        for (i = 0; i <= 3; i++) {
            si = 0;
            for (j = 0; j <= 19; j++)
                putpixel(x + j, y + i - 4, dirt_px(dirt_row[ph][i] + base, &si));
        }
    if (cy == 9)                                /* bottom border (y 196..199) */
        for (i = 2; i <= 5; i++) {
            si = 0;
            for (j = 0; j <= 19; j++)
                putpixel(x + j, y + i + 0x10, dirt_px(dirt_row[ph][i] + base, &si));
        }
    if (cx == 0)                                /* left border (x 0..3) */
        for (i = 0; i <= 17; i++) {
            si = dirt_x0[lev - 1] - 4;
            for (j = 0; j <= 3; j++)
                putpixel(x + j - 4, y + i, dirt_px(dirt_row[ph][i] + base, &si));
        }
    if (cx == 14)                               /* right border (x 304..307) */
        for (i = 0; i <= 17; i++) {
            si = 0;
            for (j = 0; j <= 3; j++)
                putpixel(x + j + 0x14, y + i, dirt_px(dirt_row[ph][i] + base, &si));
        }
}

/* 0C41:000C horizontal tunnel ('H') at cell (cx, cy).  (-1,-1) captures the background.
 * If the neighboring cell is a vertical tunnel, that end is left open instead of closed */
static void ed_htunnel(int cx, int cy, const u8 *pic, int lev)
{
    int x, y, k, j;

    if (cx == -1 && cy == -1) {
        getimage(0, 1, 0x13, 0xf, htun_img);    /* black 20 x 15 */
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    putimage(x, y + 1, htun_img, COPY_PUT);
    for (k = 0; k <= 2; k++)                    /* jagged top/bottom edges */
        for (j = 0; j <= 19; j++)
            if (htun_bmp[htun_rows[k] * 20 + j] == 0)
                putpixel(x + j, y + htun_rows[k], 0);
    setcolor(0);
    line(x - 1, y + 2, x - 1, y + 15);          /* round both ends */
    line(x - 2, y + 4, x - 2, y + 13);
    line(x - 3, y + 5, x - 3, y + 12);
    line(x + 20, y + 2, x + 20, y + 15);
    line(x + 21, y + 4, x + 21, y + 13);
    line(x + 22, y + 5, x + 22, y + 12);
    if (cx != 0 && CELL(pic, lev, cx - 1, cy) == 'V') {
        line(x - 1, y + 1, x - 1, y + 15);
        line(x - 2, y + 1, x - 2, y + 15);
    }
    if (cx != 14 && CELL(pic, lev, cx + 1, cy) == 'V') {
        line(x + 20, y + 1, x + 20, y + 15);
        line(x + 21, y + 1, x + 21, y + 15);
    }
}

/* 0C6D:000C vertical tunnel ('V') at cell (cx, cy).  (-1,-1) captures the background.
 * If the cell above/below is a horizontal tunnel, it opens toward it */
static void ed_vtunnel(int cx, int cy, const u8 *pic, int lev)
{
    int x, y, i, k;

    if (cx == -1 && cy == -1) {
        getimage(2, 0, 0x11, 0x11, vtun_img);   /* black 16 x 18 */
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    putimage(x + 2, y, vtun_img, COPY_PUT);
    for (i = 0; i <= 17; i++)                   /* jagged side edges */
        for (k = 0; k <= 3; k++)
            if (vtun_bmp[i * 20 + vtun_cols[k]] == 0)
                putpixel(x + vtun_cols[k], y + i, 0);
    setcolor(0);
    line(x + 4, y - 1, x + 15, y - 1);          /* round top/bottom ends */
    line(x + 7, y - 2, x + 12, y - 2);
    line(x + 4, y + 18, x + 15, y + 18);
    line(x + 7, y + 19, x + 12, y + 19);
    if (cy != 0 && CELL(pic, lev, cx, cy - 1) == 'H') {
        line(x + 2, y - 1, x + 17, y - 1);
        line(x + 2, y - 2, x + 17, y - 2);
    }
    if (cy != 9 && CELL(pic, lev, cx, cy + 1) == 'H') {
        line(x + 2, y + 18, x + 17, y + 18);
        line(x + 2, y + 19, x + 17, y + 19);
    }
}

/* Redraw cell (cx, cy) if it is a tunnel (unrolled four times inside original 0D10) */
static void ed_tunnel(int lev, int cx, int cy, const u8 *pic)
{
    switch (CELL(pic, lev, cx, cy)) {
    case 'H': ed_htunnel(cx, cy, pic, lev); break;
    case 'S': ed_hole(cx, cy); break;
    case 'V': ed_vtunnel(cx, cy, pic, lev); break;
    }
}

/* 0D10:000B redraw cell (cx, cy), and also redraw tunnels in the four surrounding cells (their ends overlap) */
static void ed_redraw(int lev, int cx, int cy, const u8 *pic)
{
    ed_dirt(cx, cy, lev);
    switch (CELL(pic, lev, cx, cy)) {
    case 'B': ed_bag(cx, cy); break;
    case 'C': ed_emerald(cx, cy); break;
    case 'H': ed_htunnel(cx, cy, pic, lev); break;
    case 'V': ed_vtunnel(cx, cy, pic, lev); break;
    case 'S': ed_hole(cx, cy); break;
    }
    if (cy != 0)
        ed_tunnel(lev, cx, cy - 1, pic);
    if (cy != 9)
        ed_tunnel(lev, cx, cy + 1, pic);
    if (cx != 0)
        ed_tunnel(lev, cx - 1, cy, pic);
    if (cx != 14)
        ed_tunnel(lev, cx + 1, cy, pic);
}

/* Redraw this cell and the four surrounding cells (one chunk inside original 09F2, 09F2:064D) */
static void ed_redraw_around(int lev, int cx, int cy, const u8 *pic)
{
    ed_redraw(lev, cx, cy, pic);
    if (cx != 0)
        ed_redraw(lev, cx - 1, cy, pic);
    if (cx != 14)
        ed_redraw(lev, cx + 1, cy, pic);
    if (cy != 0)
        ed_redraw(lev, cx, cy - 1, pic);
    if (cy != 9)
        ed_redraw(lev, cx, cy + 1, pic);
}

/* Until 4 ticks pass (about 0.22 s) or a key is pressed */
static void wait4(long t)
{
    while (biostime0() - t < 4 && !bioskey(1))
        ;
}

/* 0D38:000A blink the cursor once (ends early if a key is pressed).
 * When editing, a cross (dot colors inverted 0 <-> 3) at the cell center is turned on and off;
 * when viewing, the level number is erased in color 0 and rewritten in 3 */
static void ed_cursor(int cx, int cy, int lev, int edit)
{
    int hs[17], vs[16], x, y, i, c;
    long t;

    if (edit == 0) {
        t = biostime0();
        ed_levelno(lev, 0);
        wait4(t);
        t = biostime0();
        ed_levelno(lev, 3);
        wait4(t);
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    t = biostime0();
    for (i = 2; i <= 16; i++) {                 /* horizontal line (center dot from the vertical) */
        if (i == 9)
            continue;
        c = hs[i] = getpixel(x + i, y + 9);
        putpixel(x + i, y + 9, c == 0 ? 3 : 0);
    }
    for (i = 2; i <= 15; i++) {                 /* vertical line */
        c = vs[i] = getpixel(x + 9, y + i);
        putpixel(x + 9, y + i, c == 0 ? 3 : 0);
    }
    ld_ev.cx = cx;
    ld_ev.cy = cy;
    ld_ev.curs = 1;
    wait4(t);
    t = biostime0();
    for (i = 2; i <= 16; i++)
        if (i != 9)
            putpixel(x + i, y + 9, hs[i]);
    for (i = 2; i <= 15; i++)
        putpixel(x + 9, y + i, vs[i]);
    ld_ev.curs = 0;
    wait4(t);
}

/* 09F2:000A picture editor.  edit = 1 to modify, 0 to view only.
 * 1 if a level was changed (main asks whether to clear the score table and saves), otherwise 0 */
struct ld_edview ld_ev;

static int ed_main(int edit, u8 *pic);

int ld_edit(int edit, u8 *pic)
{
    int r;
    ld_ev.pic = pic;
    ld_ev.lev = 1;
    ld_ev.curs = 0;
    ld_ev.active = 1;
    r = ed_main(edit, pic);
    ld_ev.active = 0;
    scr_dirty = 1;
    return r;
}

static int ed_main(int edit, u8 *pic)
{
    char name[13] = "";         /* the original fills it from 13 bytes at DS:0008 (all 0) */
    int lev, newlev, i, x, key, cx, cy, nbags, changed, c;
    u8 *p;

    lev = 0;
    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    /* capture the tunnel backgrounds (black rectangles) from the freshly cleared screen */
    ed_htunnel(-1, -1, pic, lev);
    ed_vtunnel(-1, -1, pic, lev);
    ed_hole(-1, -1);
    memcpy(name, pic + 0x4b2, 12);
    settextstyle(2, 0, 4);
    setcolor(3);
    if (edit == 1)
        outtextxy(0, 0, name);
    else
        outtextxy(0x73, 0, name);
    setcolor(1);
    if (edit == 1)
        outtextxy(0x4b, 0, "F1:Gold F2:Emerald F5:Hor F6:Ver F8:Sphere");
    for (i = 1; i <= 8; i++)
        ed_levelno(i, 1);
    lev = 1;
    changed = 0;
    setvisualpage(0);

    for (;;) {
        /* 0131: draw level lev (dirt -> tunnels -> bags/emeralds) */
        ed_levelno(lev, 3);
        ld_ev.lev = lev;
        cx = 7;
        cy = 9;
        nbags = 0;
        for (i = 0; i <= 9; i++)
            for (x = 0; x <= 14; x++)
                ed_dirt(x, i, lev);
        for (x = 0; x <= 14; x++)
            for (i = 0; i <= 9; i++)
                switch (CELL(pic, lev, x, i)) {
                case 'S': ed_hole(x, i); break;
                case 'V': ed_vtunnel(x, i, pic, lev); break;
                case 'H': ed_htunnel(x, i, pic, lev); break;
                }
        for (x = 14; x >= 0; x--)
            for (i = 0; i <= 9; i++)
                switch (CELL(pic, lev, x, i)) {
                case 'B': nbags++; ed_bag(x, i); break;
                case 'C': ed_emerald(x, i); break;
                }

        /* 025E: keys */
        newlev = 0;
        do {
            while (bioskey(1) == 0)
                ed_cursor(cx, cy, lev, edit);
            ed_cursor(cx, cy, lev, edit);
            key = bioskey(0);
            p = &CELL(pic, lev, cx, cy);
            switch (key) {
            case 0x0000:
            case 0x011b:                        /* ESC */
            case 0x2d00:                        /* Alt-X */
            case 0x4400:                        /* F10 */
                return changed;

            case 0x0231: case 0x0332: case 0x0433: case 0x0534:
            case 0x0635: case 0x0736: case 0x0837: case 0x0938:   /* 1..8 */
                if ((key >> 8) - 1 == lev) {
                    cx = 7;
                    cy = 9;
                    break;
                }
                ed_levelno(lev, 1);
                newlev = (key >> 8) - 1;
                break;

            case 0x4800: case 0x4838:           /* up (view: previous level) */
                if (edit == 0) {
                    if (lev == 1)
                        ld_beep();
                    else {
                        ed_levelno(lev, 1);
                        newlev = lev - 1;
                    }
                } else if (cy != 0)
                    cy--;
                break;
            case 0x5000: case 0x5032:           /* down (view: next level) */
                if (edit == 0) {
                    if (lev == 8)
                        ld_beep();
                    else {
                        ed_levelno(lev, 1);
                        newlev = lev + 1;
                    }
                } else if (cy != 9)
                    cy++;
                break;
            case 0x4d00: case 0x4d36:           /* right */
                if (edit != 0 && cx != 14)
                    cx++;
                break;
            case 0x4b00: case 0x4b34:           /* left */
                if (edit != 0 && cx != 0)
                    cx--;
                break;
            /* the four below move the cursor even in view mode (it is not visible) */
            case 0x4700: case 0x4737: cx = 0; break;    /* Home */
            case 0x4f00: case 0x4f31: cx = 14; break;   /* End */
            case 0x4900: case 0x4939: cy = 0; break;    /* PgUp */
            case 0x5100: case 0x5133: cy = 9; break;    /* PgDn */

            /* Change cell.  If the cell character is not one of ' HVSCB', the original falls
             * through to the next key's handling: space -> bag -> emerald -> H -> V -> S */
            case 0x3920:                        /* space: to dirt */
                if (edit == 0)
                    break;
                c = *p;
                if (c == ' ')
                    break;
                if (c == 'H' || c == 'C' || c == 'S' || c == 'V' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = ' ';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x3b00: case 0x2247: case 0x2267:     /* F1 G g: gold bag */
                if (edit == 0)
                    break;
                if (nbags >= 7) {
                    ld_beep();
                    break;
                }
                nbags++;
                c = *p;
                if (c == 'B') {
                    nbags--;
                    break;
                }
                if (c == ' ' || c == 'C') {     /* over dirt/emerald just draw on top */
                    changed = 1;
                    *p = 'B';
                    ed_bag(cx, cy);
                    break;
                }
                if (c == 'H' || c == 'S' || c == 'V') {
                    changed = 1;
                    *p = 'B';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* unknown character: falls through with nbags incremented (as in the original) */
                /* fall through */
            case 0x3c00: case 0x1245: case 0x1265:     /* F2 E e: emerald */
                if (edit == 0)
                    break;
                c = *p;
                if (c == 'C')
                    break;
                if (c == 'H' || c == 'S' || c == 'V') {
                    changed = 1;
                    *p = 'C';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                if (c == ' ' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'C';
                    ed_redraw(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x3f00: case 0x2348: case 0x2368:     /* F5 H h: horizontal tunnel */
                if (edit == 0)
                    break;
                c = *p;
                if (c == 'H')
                    break;
                if (c == ' ' || c == 'C' || c == 'S' || c == 'V' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'H';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x4000: case 0x2f56: case 0x2f76:     /* F6 V v: vertical tunnel */
                if (edit == 0)
                    break;
                c = *p;
                if (c == 'V')
                    break;
                if (c == ' ' || c == 'C' || c == 'H' || c == 'S' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'V';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x4200: case 0x1f53: case 0x1f73:     /* F8 S s: round tunnel */
                if (edit == 0)
                    break;
                c = *p;
                if (c == ' ' || c == 'C' || c == 'H' || c == 'V' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'S';
                    ed_redraw(lev, cx, cy, pic);    /* surroundings are not redrawn */
                }
                break;
            }
        } while (newlev == 0);
        lev = newlev;
    }
}
