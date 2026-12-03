/* monster.c - monsters (Nobbin, Hobbin)  (original CS:2BC1..3B31)
 *
 * 6 monsters, 28h bytes each from DS:3B1C.
 * Cells: 15 across (20 dots), 10 down (18 rows).  x = h*20+12, y = v*18+18.
 */
#include "dig.h"
#include "game.h"

#define M(n, o)     DW(0x3b1c + 0x28 * (n) + (o))
#define M_FLAG(n)   M(n, 0x00)     /* present */
#define M_X(n)      M(n, 0x02)
#define M_Y(n)      M(n, 0x04)
#define M_H(n)      M(n, 0x06)
#define M_V(n)      M(n, 0x08)
#define M_XR(n)     M(n, 0x0a)
#define M_YR(n)     M(n, 0x0c)
#define M_DIR(n)    M(n, 0x0e)
#define M_HDIR(n)   M(n, 0x10)     /* left/right direction used for drawing */
#define M_T(n)      M(n, 0x12)     /* frames to rest */
#define M_ALIVE(n)  M(n, 0x14)
#define M_NOB(n)    M(n, 0x16)     /* 1 Nobbin, 0 Hobbin */
#define M_HNT(n)    M(n, 0x18)     /* frames since becoming a Hobbin / until a Nobbin turns into a Hobbin */
#define M_DEATH(n)  M(n, 0x1a)     /* 1 crushed by a gold bag, 4 vanishing */
#define M_BAG(n)    M(n, 0x1c)
#define M_DTIME(n)  M(n, 0x1e)
#define M_STIME(n)  M(n, 0x20)     /* frames standing still after appearing */

#define mongotgold    DW(0x3c0c)
#define nextmonster   DW(0x3c0e)
#define totalmonsters DW(0x3c10)
#define maxmononscr   DW(0x3c12)
#define nextmontime   DW(0x3c14)
#define montime       DW(0x3c16)
#define unbonusflag   DW(0x3c18)

/* 2BC1 */
void initmonsters(void)
{
    int i;
    for (i = 0; i < 6; i++)
        M_FLAG(i) = 0;
    montime = 0x2d - (levof10() << 1);
    nextmonster = 0;
    totalmonsters = levof10() + 5;
    switch (levof10()) {
    case 1:
        maxmononscr = 3;
        break;
    case 2: case 3: case 4: case 5: case 6: case 7:
        maxmononscr = 4;
        break;
    case 8: case 9: case 10:
        maxmononscr = 5;
        break;
    }
    nextmontime = 10;
    unbonusflag = 1;
}

/* 2C58 */
void erasemonsters(void)
{
    int i;
    for (i = 0; i < 6; i++)
        if (M_FLAG(i))
            spr_erase(i + 8);
}

/* 2DD3 */
static void createmonster(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (M_FLAG(i))
            continue;
        M_FLAG(i) = 1;
        M_ALIVE(i) = 1;
        M_T(i) = 0;
        M_NOB(i) = 1;
        M_HNT(i) = 0;
        M_H(i) = 14;
        M_V(i) = 0;
        M_X(i) = 292;
        M_Y(i) = 18;
        M_XR(i) = 0;
        M_YR(i) = 0;
        M_DIR(i) = 4;
        M_HDIR(i) = 4;
        nextmonster++;
        M_STIME(i) = 5;
        nextmontime = montime;
        spr_draw(i + 8, M_X(i), M_Y(i));
        return;
    }
}

/* 3815: can the monster go toward dir (is there a dug tunnel) */
static int fieldclear(i16 dir, i16 x, i16 y)
{
    switch (dir) {
    case 0:
        if (x < 14) {
            if (getfield(x + 1, y) & 0x2000)
                return 0;
            if ((getfield(x + 1, y) & 1) && (getfield(x, y) & 0x10))
                return 0;
            return 1;
        }
        break;
    case 4:
        if (x > 0) {
            if (getfield(x - 1, y) & 0x2000)
                return 0;
            if ((getfield(x - 1, y) & 0x10) && (getfield(x, y) & 1))
                return 0;
            return 1;
        }
        break;
    case 2:
        if (y > 0) {
            if (getfield(x, y - 1) & 0x2000)
                return 0;
            if ((getfield(x, y - 1) & 0x800) && (getfield(x, y) & 0x40))
                return 0;
            return 1;
        }
        break;
    case 6:
        if (y < 9) {
            if (getfield(x, y + 1) & 0x2000)
                return 0;
            if ((getfield(x, y + 1) & 0x40) && (getfield(x, y) & 0x800))
                return 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* 3767: count the work for each collided monster */
static void countcoll(i16 bits)
{
    i16 m = 0x100;
    int i;
    for (i = 0; i < 6; i++) {
        if (bits & m)
            incpenalty();
        m <<= 1;
    }
}

/* 3795: turn around monsters that collided while going the same direction */
static void checkcoll(int n, i16 bits)
{
    i16 m = 0x100;
    int i;
    for (i = 0; i < 6; i++) {
        if ((bits & m) && M_DIR(n) == M_DIR(i) && M_STIME(i) == 0 && M_STIME(n) == 0)
            M_DIR(i) = reversedir(M_DIR(i));
        m <<= 1;
    }
}

/* 2E75: move one monster */
static void monai(int n)
{
    i16 ox = M_X(n), oy = M_Y(n);
    i16 p1, p2, p3, p4, t, dir, coll, push;

    if (M_XR(n) == 0 && M_YR(n) == 0) {
        /* if it has been a Hobbin for long, back to Nobbin */
        if (M_HNT(n) > (levof10() << 1) + 30 && M_NOB(n) == 0) {
            M_HNT(n) = 0;
            M_NOB(n) = 1;
        }
        /* turn to head toward the digger */
        if (abs16(diggery() - M_Y(n)) > abs16(diggerx() - M_X(n))) {
            if (diggery() < M_Y(n)) { p1 = 2; p4 = 6; } else { p1 = 6; p4 = 2; }
            if (diggerx() < M_X(n)) { p2 = 4; p3 = 0; } else { p2 = 0; p3 = 4; }
        } else {
            if (diggerx() < M_X(n)) { p1 = 4; p4 = 0; } else { p1 = 0; p4 = 4; }
            if (diggery() < M_Y(n)) { p2 = 2; p3 = 6; } else { p2 = 6; p3 = 2; }
        }
        /* flee during bonus */
        if (bonusmode()) {
            t = p1; p1 = p4; p4 = t;
            t = p2; p2 = p3; p3 = t;
        }
        /* turning back comes last */
        dir = reversedir(M_DIR(n));
        if (dir == p1) { p1 = p2; p2 = p3; p3 = p4; p4 = dir; }
        if (dir == p2) { p2 = p3; p3 = p4; p4 = dir; }
        if (dir == p3) { p3 = p4; p4 = dir; }
        /* on easy levels occasionally go the wrong way */
        if (randno(levof10() + 5) == 1 && levof10() < 6) {
            t = p1; p1 = p3; p3 = t;
        }
        if (fieldclear(p1, M_H(n), M_V(n)))
            dir = p1;
        else if (fieldclear(p2, M_H(n), M_V(n)))
            dir = p2;
        else if (fieldclear(p3, M_H(n), M_V(n)))
            dir = p3;
        else if (fieldclear(p4, M_H(n), M_V(n)))
            dir = p4;
        /* a Hobbin digs through dirt and goes straight */
        if (M_NOB(n) == 0)
            dir = p1;
        if (M_DIR(n) != dir)
            M_T(n)++;
        M_DIR(n) = dir;
    }

    /* stop at the edge */
    if ((M_X(n) == 292 && M_DIR(n) == 0) || (M_X(n) == 12 && M_DIR(n) == 4) ||
        (M_Y(n) == 180 && M_DIR(n) == 6) || (M_Y(n) == 18 && M_DIR(n) == 2))
        M_DIR(n) = -1;
    if (M_DIR(n) == 4 || M_DIR(n) == 0)
        M_HDIR(n) = M_DIR(n);

    /* move (a Hobbin digs dirt) */
    if (M_NOB(n) == 0)
        eatfieldat(M_X(n), M_Y(n), M_DIR(n));
    switch (M_DIR(n)) {
    case 0:
        if (M_NOB(n) == 0)
            eatright(M_X(n), M_Y(n));
        M_X(n) += 4;
        break;
    case 4:
        if (M_NOB(n) == 0)
            eatleft(M_X(n), M_Y(n));
        M_X(n) -= 4;
        break;
    case 2:
        if (M_NOB(n) == 0)
            eatup(M_X(n), M_Y(n));
        M_Y(n) -= 3;
        break;
    case 6:
        if (M_NOB(n) == 0)
            eatdown(M_X(n), M_Y(n));
        M_Y(n) += 3;
        break;
    }

    /* a Hobbin eats emeralds as it passes */
    if (M_NOB(n) == 0)
        hitemerald((M_X(n) - 12) / 20, (M_Y(n) - 18) / 18, (M_X(n) - 12) % 20, (M_Y(n) - 18) % 18, M_DIR(n));

    /* don't move if the digger is dead */
    if (!digalive()) {
        M_X(n) = ox;
        M_Y(n) = oy;
    }
    /* brief pause after appearing */
    if (M_STIME(n) != 0) {
        M_STIME(n)--;
        M_X(n) = ox;
        M_Y(n) = oy;
    }
    /* count toward a Nobbin turning into a Hobbin */
    if (M_NOB(n) == 0 && M_HNT(n) < 100)
        M_HNT(n)++;

    push = 1;
    coll = drawmon(n, M_NOB(n), M_HDIR(n), M_X(n), M_Y(n));
    incpenalty();

    /* monsters colliding with each other */
    if (coll & 0x3f00) {
        M_T(n)++;
        checkcoll(n, coll);
        countcoll(coll);
    }

    /* hitting a gold bag */
    if ((coll & 0xfe) & bagbits()) {
        M_T(n)++;
        mongotgold = 0;
        if (M_DIR(n) == 4 || M_DIR(n) == 0) {
            push = pushbags(M_DIR(n), coll);
            M_T(n)++;
        } else if (!pushudbags(coll))
            push = 0;
        if (mongotgold)
            M_T(n) = 0;
        if (M_NOB(n) == 0 && M_HNT(n) > 1)
            removebags(coll);
    }

    /* a Nobbin stuck after a collision starts becoming a Hobbin */
    if (M_NOB(n) == 1 && (coll & 0x3f00) && digalive())
        M_HNT(n)++;

    /* if it can't move, stay in place */
    if (!push) {
        M_X(n) = ox;
        M_Y(n) = oy;
        drawmon(n, M_NOB(n), M_HDIR(n), M_X(n), M_Y(n));
        incpenalty();
        if (M_NOB(n) == 1)
            M_HNT(n)++;
        if ((M_DIR(n) == 2 || M_DIR(n) == 6) && M_NOB(n) == 1)
            M_DIR(n) = reversedir(M_DIR(n));
    }

    /* touched the digger */
    if ((coll & 1) && digalive()) {
        if (bonusmode()) {
            killmon(n);
            scoreeatm();
            soundeatm();
        } else
            killdigger(3, 0);
    }

    M_H(n) = (M_X(n) - 12) / 20;
    M_V(n) = (M_Y(n) - 18) / 18;
    M_XR(n) = (M_X(n) - 12) % 20;
    M_YR(n) = (M_Y(n) - 18) % 18;
}

/* 3682: monster crushed by a gold bag */
static void mondie(int n)
{
    switch (M_DEATH(n)) {
    case 1:
        if (bagy(M_BAG(n)) + 6 > M_Y(n))
            M_Y(n) = bagy(M_BAG(n));
        drawmondie(n, M_NOB(n), M_HDIR(n), M_X(n), M_Y(n));
        incpenalty();
        if (getbagdir(M_BAG(n)) == -1) {
            M_DTIME(n) = 1;
            M_DEATH(n) = 4;
        }
        break;
    case 4:
        if (M_DTIME(n) != 0)
            M_DTIME(n)--;
        else {
            killmon(n);
            scorekill();
        }
        break;
    }
}

/* 2C90: all monsters */
void monsterupdate(void)
{
    int i;
    if (nextmontime > 0)
        nextmontime--;
    else {
        if (nextmonster < totalmonsters && nmononscr() < maxmononscr && digalive() && !bonusmode())
            createmonster();
        if (unbonusflag && nextmonster == totalmonsters && nextmontime == 0 && digalive()) {
            unbonusflag = 0;
            createbonus();
        }
    }
    for (i = 0; i < 6; i++) {
        if (M_FLAG(i) == 0)
            continue;
        if (M_HNT(i) > 10 - levof10() && M_NOB(i) == 1) {
            M_HNT(i) = 0;
            M_NOB(i) = 0;
        }
        if (M_ALIVE(i)) {
            if (M_T(i) == 0) {
                monai(i);
                if (M_ALIVE(i) && randno(15 - levof10()) == 0 && M_NOB(i))
                    monai(i);
            } else
                M_T(i)--;
        } else
            mondie(i);
    }
}

/* 3962: a monster moving up in the same cell under a falling gold bag goes down instead */
void mongold_turn(i16 h)
{
    int i;
    for (i = 0; i < 6; i++)
        if (M_H(i) == h && M_DIR(i) == 2)
            M_DIR(i) = 6;
}

/* 39A9 */
void killmon(int n)
{
    if (M_FLAG(n) == 0)
        return;
    M_FLAG(n) = 0;
    M_ALIVE(n) = 0;
    spr_erase(n + 8);
    if (bonusmode())
        totalmonsters++;
}

/* 39E7: monsters crushed by the falling gold bag bag */
void squashmonsters(i16 bag, i16 bits)
{
    i16 m = 0x100;
    int i;
    for (i = 0; i < 6; i++) {
        if ((bits & m) && M_Y(i) >= bagy(bag))
            squashmonster(i, 1, bag);
        m <<= 1;
    }
}

/* 3A40: kill all collided monsters and return the count */
i16 killmonsters(i16 bits)
{
    i16 m = 0x100, c = 0;
    int i;
    for (i = 0; i < 6; i++) {
        if (bits & m) {
            killmon(i);
            c++;
        }
        m <<= 1;
    }
    return c;
}

/* 3A7C */
void squashmonster(int n, i16 death, i16 bag)
{
    M_ALIVE(n) = 0;
    M_DEATH(n) = death;
    M_BAG(n) = bag;
}

/* 3AA5: number of monsters still left */
i16 monleft(void)
{
    return nmononscr() + totalmonsters - nextmonster;
}

/* 3ABB */
i16 nmononscr(void)
{
    i16 c = 0;
    int i;
    for (i = 0; i < 6; i++)
        if (M_FLAG(i))
            c++;
    return c;
}

/* 3AEF: if the frame ran too fast, let the monsters rest (except number 0) */
void incmont(i16 n)
{
    i16 m;
    if (n > 6)
        n = 6;
    for (m = 0; m < n; m++)
        if (m != 0)
            M_T(m)++;
}

/* 3B26 */
void setmongotgold(void)
{
    mongotgold = 1;
}
