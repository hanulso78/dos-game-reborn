/* field.c - dirt (dug tunnels)  (original CS:6A48..7227)
 *
 * 16 bits per cell (DS:4438, 15 wide x 10 high).  A 1 bit means still dirt.
 *   bits 0..4   five horizontally dug pieces (4 dots each)
 *   bits 6..11  six vertically dug pieces (3 rows each)
 *   bit 13      cell never touched
 * The two players' copies are kept at DS:41E0 and DS:430C.
 */
#include "dig.h"
#include "game.h"

#define FIELD(x, y)   DW(0x4438 + (y) * 0x1e + (x) * 2)
#define FIELD1(x, y)  DW(0x41e0 + (y) * 0x1e + (x) * 2)
#define FIELD2(x, y)  DW(0x430c + (y) * 0x1e + (x) * 2)

/* 6A48 */
void makefield(void)
{
    i16 x, y, c;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++) {
            FIELD(x, y) = -1;
            c = getlevch(x, y, levplan());
            if (c == 'S' || c == 'V')
                FIELD(x, y) &= 0xd03f;
            if (c == 'S' || c == 'H')
                FIELD(x, y) &= 0xdfe0;
            if (curplayer() == 0)
                FIELD1(x, y) = FIELD(x, y);
            else
                FIELD2(x, y) = FIELD(x, y);
        }
}

/* 6C3E: draw dug tunnels */
static void drawfield(void)
{
    i16 x, y, xp, yp;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++) {
            if (FIELD(x, y) & 0x2000)
                continue;
            xp = x * 20 + 12;
            yp = y * 18 + 18;
            if ((FIELD(x, y) & 0xfc0) != 0xfc0) {
                FIELD(x, y) &= 0xd03f;
                eatdown(xp, yp - 15);
                eatdown(xp, yp - 12);
                eatdown(xp, yp - 9);
                eatdown(xp, yp - 6);
                eatdown(xp, yp - 3);
                eatup(xp, yp + 3);
            }
            if ((FIELD(x, y) & 0x1f) != 0x1f) {
                FIELD(x, y) &= 0xdfe0;
                eatright(xp - 16, yp);
                eatright(xp - 12, yp);
                eatright(xp - 8, yp);
                eatright(xp - 4, yp);
                eatleft(xp + 4, yp);
            }
            if (x < 14 && (FIELD(x + 1, y) & 0xfdf) != 0xfdf)
                eatright(xp, yp);
            if (y < 9 && (FIELD(x, y + 1) & 0xfdf) != 0xfdf)
                eatdown(xp, yp);
        }
}

/* 6B31: draw the level background */
void drawstatics(void)
{
    i16 x, y;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++) {
            if (curplayer() == 0)
                FIELD(x, y) = FIELD1(x, y);
            else
                FIELD(x, y) = FIELD2(x, y);
        }
    gfx_setretrace(1);
    gfx_setpal(0);
    gfx_setintens(0);
    drawbackg(levplan());
    drawfield();
}

/* 6BCA */
void savefield(void)
{
    i16 x, y;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++) {
            if (curplayer() == 0)
                FIELD1(x, y) = FIELD(x, y);
            else
                FIELD2(x, y) = FIELD(x, y);
        }
}

/* 6DFE: erase the piece dug from (x,y) toward dir */
void eatfieldat(i16 x, i16 y, i16 dir)
{
    i16 h = (x - 12) / 20, xr = ((x - 12) % 20) / 4;
    i16 v = (y - 18) / 18, yr = ((y - 18) % 18) / 3;
    incpenalty();
    switch (dir) {
    case 0:
        h++;
        if ((u16)xr < 5)
            FIELD(h, v) &= ~(1 << xr);
        if ((FIELD(h, v) & 0x1f) == 0)
            FIELD(h, v) &= 0xdfff;
        break;
    case 4:
        xr--;
        if (xr < 0) {
            xr += 5;
            h--;
        }
        if ((u16)xr < 5)
            FIELD(h, v) &= ~(1 << xr);
        if ((FIELD(h, v) & 0x1f) == 0)
            FIELD(h, v) &= 0xdfff;
        break;
    case 2:
        yr--;
        if (yr < 0) {
            yr += 6;
            v--;
        }
        if ((u16)yr < 6)
            FIELD(h, v) &= ~(0x40 << yr);
        if ((FIELD(h, v) & 0xfc0) == 0)
            FIELD(h, v) &= 0xdfff;
        break;
    case 6:
        v++;
        if ((u16)yr < 6)
            FIELD(h, v) &= ~(0x40 << yr);
        if ((FIELD(h, v) & 0xfc0) == 0)
            FIELD(h, v) &= 0xdfff;
        break;
    }
}

/* 7207 */
i16 getfield(i16 x, i16 y)
{
    return FIELD(x, y);
}
