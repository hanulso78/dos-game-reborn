/* bags.c - gold bags  (original CS:3B31..48A0)
 *
 * Gold bags 1..7, 28h bytes each from DS:3E9A (slot 0 is unused).
 * For two-player games they are saved whole at DS:3C1A (player 1) and DS:3D5A (player 2).
 */
#include "dig.h"
#include "game.h"

#define B(n, o)       DW(0x3e9a + 0x28 * (n) + (o))
#define B_X(n)        B(n, 0x00)
#define B_Y(n)        B(n, 0x02)
#define B_H(n)        B(n, 0x04)
#define B_V(n)        B(n, 0x06)
#define B_XR(n)       B(n, 0x08)
#define B_YR(n)       B(n, 0x0a)
#define B_DIR(n)      B(n, 0x0c)     /* -1 still, 0/4 pushed, 6 falling */
#define B_WOBBLE(n)   B(n, 0x0e)
#define B_WT(n)       B(n, 0x10)     /* wobble time */
#define B_UNFALLEN(n) B(n, 0x12)
#define B_EXIST(n)    B(n, 0x14)
#define B_GT(n)       B(n, 0x16)     /* frames elapsed since it broke into gold */
#define B_FALLH(n)    B(n, 0x18)     /* cells fallen */

#define pushcount   DW(0x3fda)
#define goldtime    DW(0x3fdc)

/* 3B31 */
void initbags(void)
{
    i16 i, x, y, k;
    pushcount = 0;
    goldtime = 150 - levof10() * 10;
    for (i = 1; i < 8; i++)
        B_EXIST(i) = 0;
    i = 1;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++)
            if (getlevch(x, y, levplan()) == 'B' && i < 8) {
                B_EXIST(i) = 1;
                B_GT(i) = 0;
                B_FALLH(i) = 0;
                B_DIR(i) = -1;
                B_WOBBLE(i) = 0;
                B_WT(i) = 15;
                B_UNFALLEN(i) = 1;
                B_X(i) = x * 20 + 12;
                B_Y(i) = y * 18 + 18;
                B_H(i) = x;
                B_V(i) = y;
                B_XR(i) = 0;
                B_YR(i) = 0;
                i++;
            }
    for (i = 1; i < 8; i++)
        for (k = 0; k < 20; k++) {
            if (curplayer() == 0)
                DW(0x3c1a + 0x28 * i + 2 * k) = DW(0x3e9a + 0x28 * i + 2 * k);
            else
                DW(0x3d5a + 0x28 * i + 2 * k) = DW(0x3e9a + 0x28 * i + 2 * k);
        }
}

/* 3C93: restore and draw the saved gold bags */
void drawbags(void)
{
    i16 i, k;
    for (i = 1; i < 8; i++) {
        for (k = 0; k < 20; k++) {
            if (curplayer() == 0)
                DW(0x3e9a + 0x28 * i + 2 * k) = DW(0x3c1a + 0x28 * i + 2 * k);
            else
                DW(0x3e9a + 0x28 * i + 2 * k) = DW(0x3d5a + 0x28 * i + 2 * k);
        }
        if (B_EXIST(i))
            spr_draw(i, B_X(i), B_Y(i));
    }
}

/* 3D2F: at level end, remove moving gold bags and save the rest */
void cleanupbags(void)
{
    i16 i, k;
    soundfalloff();
    for (i = 1; i < 8; i++) {
        if (((B_H(i) == 7 && B_V(i) == 9) || B_XR(i) != 0 || B_YR(i) != 0 || B_GT(i) != 0 ||
             B_FALLH(i) != 0 || B_WOBBLE(i) != 0) && B_EXIST(i)) {
            B_EXIST(i) = 0;
            spr_erase(i);
        }
        for (k = 0; k < 20; k++) {
            if (curplayer() == 0)
                DW(0x3c1a + 0x28 * i + 2 * k) = DW(0x3e9a + 0x28 * i + 2 * k);
            else
                DW(0x3d5a + 0x28 * i + 2 * k) = DW(0x3e9a + 0x28 * i + 2 * k);
        }
    }
}

/* 4703 */
void removebag(i16 n)
{
    if (B_EXIST(n)) {
        B_EXIST(n) = 0;
        spr_erase(n);
    }
}

/* 4296: gold bag stops (breaks if it fell far) */
static void baghitground(i16 n)
{
    i16 coll, m, i;
    if (B_DIR(n) == 6 && B_FALLH(n) > 1)
        B_GT(n) = 1;
    else
        B_FALLH(n) = 0;
    B_DIR(n) = -1;
    B_WT(n) = 15;
    B_WOBBLE(n) = 0;
    coll = drawgold(n, 0, B_X(n), B_Y(n));
    incpenalty();
    for (m = 2, i = 1; i < 8; i++, m <<= 1)
        if (m & coll)
            removebag(i);
}

/* 4853: gold is eaten (by the digger) or by a monster */
static void getgold(i16 n)
{
    i16 coll = drawgold(n, 6, B_X(n), B_Y(n));
    incpenalty();
    if (coll & 1) {
        scoregold();
        soundgold();
        digresetwait();
    } else
        setmongotgold();
    removebag(n);
}

/* 433B: push/drop a gold bag.  1 if it moved */
i16 bagmove(i16 n, i16 dir)
{
    i16 x = B_X(n), y = B_Y(n), h = B_H(n), v = B_V(n);
    i16 ox = x, oy = y, coll, push = 1;

    if (B_GT(n) != 0) {
        getgold(n);
        return 1;
    }
    if (B_DIR(n) == 6 && (dir == 4 || dir == 0)) {
        coll = drawgold(n, 3, x, y);
        incpenalty();
        if ((coll & 1) && diggery() >= y)
            killdigger(1, n);
        if (coll & 0x3f00)
            squashmonsters(n, coll);
        return 1;
    }
    if ((x == 292 && dir == 0) || (x == 12 && dir == 4) || (y == 180 && dir == 6) || (y == 18 && dir == 2))
        push = 0;
    if (!push)
        return 0;

    switch (dir) {
    case 0:
        x += 4;
        break;
    case 4:
        x -= 4;
        break;
    case 6:
        if (B_UNFALLEN(n)) {
            B_UNFALLEN(n) = 0;
            eatbagland(x, y);
            eatup(x, y + 21);
        } else
            eatbagdown(x, y);
        eatfieldat(x, y, dir);
        killemerald(h, v);
        y += 6;
        break;
    }
    switch (dir) {
    case 6:
        coll = drawgold(n, 3, x, y);
        incpenalty();
        if ((coll & 1) && diggery() >= y)
            killdigger(1, n);
        if (coll & 0x3f00)
            squashmonsters(n, coll);
        break;
    case 0:
    case 4:
        B_WT(n) = 15;
        B_WOBBLE(n) = 0;
        coll = drawgold(n, 0, x, y);
        incpenalty();
        pushcount = 1;
        if ((coll & 0xfe) && !pushbags(dir, coll)) {
            x = ox;
            y = oy;
            drawgold(n, 0, ox, oy);
            incpenalty();
            push = 0;
        }
        if ((coll & 1) || (coll & 0x3f00)) {
            x = ox;
            y = oy;
            drawgold(n, 0, ox, oy);
            incpenalty();
            push = 0;
        }
        break;
    }
    if (push)
        B_DIR(n) = dir;
    else
        B_DIR(n) = reversedir(dir);
    B_X(n) = x;
    B_Y(n) = y;
    B_H(n) = (x - 12) / 20;
    B_V(n) = (y - 18) / 18;
    B_XR(n) = (x - 12) % 20;
    B_YR(n) = (y - 18) % 18;
    return push;
}

/* 3FED: one gold bag */
static void updatebag(i16 n)
{
    i16 x = B_X(n), h = B_H(n), xr = B_XR(n);
    i16 y = B_Y(n), v = B_V(n), yr = B_YR(n);

    switch (B_DIR(n)) {
    case -1:
        if (y < 180 && xr == 0) {
            if (B_WOBBLE(n)) {
                if (B_WT(n) == 0) {
                    B_DIR(n) = 6;
                    soundfall();
                    break;
                }
                B_WT(n)--;
                switch (B_WT(n) % 8) {
                case 0: drawgold(n, 1, x, y); incpenalty(); soundwobble(); break;
                case 2: drawgold(n, 0, x, y); incpenalty(); soundwobble(); break;
                case 4: drawgold(n, 2, x, y); incpenalty(); soundwobble(); break;
                case 6: drawgold(n, 0, x, y); incpenalty(); soundwobble(); break;
                }
            } else if ((getfield(h, v + 1) & 0xfdf) != 0xfdf && !checkdiggerunderbag(h, v + 1))
                B_WOBBLE(n) = 1;
        } else {
            B_WT(n) = 15;
            B_WOBBLE(n) = 0;
        }
        break;
    case 0:
    case 4:
        if (xr == 0 && y < 180) {
            if ((getfield(h, v + 1) & 0xfdf) != 0xfdf) {
                B_DIR(n) = 6;
                B_WT(n) = 0;
                soundfall();
            } else
                baghitground(n);
        }
        if (xr == 0 && y >= 180)
            baghitground(n);
        break;
    case 6:
        if (yr == 0)
            B_FALLH(n)++;
        if (y >= 180)
            baghitground(n);
        else if ((getfield(h, v + 1) & 0xfdf) == 0xfdf && yr == 0)
            baghitground(n);
        mongold_turn(B_H(n));
        break;
    }
    if (B_DIR(n) == -1)
        return;
    if (B_DIR(n) != 6 && pushcount != 0) {
        pushcount--;
        return;
    }
    bagmove(n, B_DIR(n));
}

/* 3E2D: all gold bags */
void dobags(void)
{
    i16 i, softfall = 1, softwob = 1;
    for (i = 1; i < 8; i++) {
        if (!B_EXIST(i))
            continue;
        if (B_GT(i)) {
            if (B_GT(i) == 1) {
                soundbreak();
                drawgold(i, 4, B_X(i), B_Y(i));
                incpenalty();
            }
            if (B_GT(i) == 3) {
                drawgold(i, 5, B_X(i), B_Y(i));
                incpenalty();
            }
            if (B_GT(i) == 5) {
                drawgold(i, 6, B_X(i), B_Y(i));
                incpenalty();
            }
            B_GT(i)++;
            if (B_GT(i) == goldtime)
                removebag(i);
            else if (B_V(i) < 9 && B_GT(i) < goldtime - 10 && !(getfield(B_H(i), B_V(i) + 1) & 0x2000))
                B_GT(i) = goldtime - 10;
        } else
            updatebag(i);
    }
    for (i = 1; i < 8; i++) {
        if (B_DIR(i) == 6 && B_EXIST(i))
            softfall = 0;
        if (B_WOBBLE(i) && B_DIR(i) != 6 && B_EXIST(i))
            softwob = 0;
    }
    if (softfall)
        soundfalloff();
    if (softwob)
        soundwobbleoff();
}

/* 466C: push the hit gold bags toward dir.  1 if all were pushed */
i16 pushbags(i16 dir, i16 bits)
{
    i16 m = 2, i, push = 1;
    for (i = 1; i < 8; i++, m <<= 1)
        if ((bits & m) && !bagmove(i, dir))
            push = 0;
    return push;
}

/* 46B2: gold bag hit vertically (eaten if broken) */
i16 pushudbags(i16 bits)
{
    i16 m = 2, i, push = 1;
    for (i = 1; i < 8; i++, m <<= 1)
        if (bits & m) {
            if (B_GT(i))
                getgold(i);
            else
                push = 0;
        }
    return push;
}

/* 4730 */
i16 bagy(i16 n)
{
    return B_Y(n);
}

/* 4749 */
i16 getbagdir(i16 n)
{
    if (B_EXIST(n))
        return B_DIR(n);
    return -1;
}

/* 4774: bits of existing gold bags */
i16 bagbits(void)
{
    i16 m = 2, i, r = 0;
    for (i = 1; i < 8; i++, m <<= 1)
        if (B_EXIST(i))
            r |= m;
    return r;
}

/* 47B5 */
void removebags(i16 bits)
{
    i16 m = 2, i;
    for (i = 1; i < 8; i++, m <<= 1)
        if (B_EXIST(i) && (bits & m))
            removebag(i);
}

/* 47F8: number of moving gold bags */
i16 getnmovingbags(void)
{
    i16 i, n = 0;
    for (i = 1; i < 8; i++)
        if (B_EXIST(i) && B_GT(i) < 10 && (B_GT(i) != 0 || B_WOBBLE(i)))
            n++;
    return n;
}
