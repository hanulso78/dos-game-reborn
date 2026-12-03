/* monster.c - 몬스터 (노빈, 호빈)  (원본 CS:2BC1..3B31)
 *
 * 몬스터 6 마리, DS:3B1C 부터 28h 바이트씩.
 * 칸: 가로 15 칸(20 점), 세로 10 칸(18 줄). x = h*20+12, y = v*18+18.
 */
#include "dig.h"
#include "game.h"

#define M(n, o)     DW(0x3b1c + 0x28 * (n) + (o))
#define M_FLAG(n)   M(n, 0x00)     /* 있음 */
#define M_X(n)      M(n, 0x02)
#define M_Y(n)      M(n, 0x04)
#define M_H(n)      M(n, 0x06)
#define M_V(n)      M(n, 0x08)
#define M_XR(n)     M(n, 0x0a)
#define M_YR(n)     M(n, 0x0c)
#define M_DIR(n)    M(n, 0x0e)
#define M_HDIR(n)   M(n, 0x10)     /* 그릴 때 쓰는 좌우 방향 */
#define M_T(n)      M(n, 0x12)     /* 쉬는 틀 수 */
#define M_ALIVE(n)  M(n, 0x14)
#define M_NOB(n)    M(n, 0x16)     /* 1 노빈, 0 호빈 */
#define M_HNT(n)    M(n, 0x18)     /* 호빈이 된 뒤 흐른 틀 / 노빈이 호빈으로 바뀔 때까지 */
#define M_DEATH(n)  M(n, 0x1a)     /* 1 금자루에 깔림, 4 사라지는 중 */
#define M_BAG(n)    M(n, 0x1c)
#define M_DTIME(n)  M(n, 0x1e)
#define M_STIME(n)  M(n, 0x20)     /* 나온 뒤 멈춰 있는 틀 */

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

/* 3815: 몬스터가 dir 쪽으로 갈 수 있는가 (파인 굴이 있는가) */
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

/* 3767: 부딪힌 몬스터마다 일의 양을 센다 */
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

/* 3795: 같은 방향으로 가다 부딪힌 몬스터는 돌려세운다 */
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

/* 2E75: 몬스터 하나 움직이기 */
static void monai(int n)
{
    i16 ox = M_X(n), oy = M_Y(n);
    i16 p1, p2, p3, p4, t, dir, coll, push;

    if (M_XR(n) == 0 && M_YR(n) == 0) {
        /* 호빈이 된 지 오래면 노빈으로 */
        if (M_HNT(n) > (levof10() << 1) + 30 && M_NOB(n) == 0) {
            M_HNT(n) = 0;
            M_NOB(n) = 1;
        }
        /* 디거 쪽으로 가는 차례 */
        if (abs16(diggery() - M_Y(n)) > abs16(diggerx() - M_X(n))) {
            if (diggery() < M_Y(n)) { p1 = 2; p4 = 6; } else { p1 = 6; p4 = 2; }
            if (diggerx() < M_X(n)) { p2 = 4; p3 = 0; } else { p2 = 0; p3 = 4; }
        } else {
            if (diggerx() < M_X(n)) { p1 = 4; p4 = 0; } else { p1 = 0; p4 = 4; }
            if (diggery() < M_Y(n)) { p2 = 2; p3 = 6; } else { p2 = 6; p3 = 2; }
        }
        /* 보너스 때는 달아난다 */
        if (bonusmode()) {
            t = p1; p1 = p4; p4 = t;
            t = p2; p2 = p3; p3 = t;
        }
        /* 되돌아가는 것은 맨 나중에 */
        dir = reversedir(M_DIR(n));
        if (dir == p1) { p1 = p2; p2 = p3; p3 = p4; p4 = dir; }
        if (dir == p2) { p2 = p3; p3 = p4; p4 = dir; }
        if (dir == p3) { p3 = p4; p4 = dir; }
        /* 쉬운 판에서는 가끔 엉뚱한 쪽으로 */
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
        /* 호빈은 흙을 파며 곧장 간다 */
        if (M_NOB(n) == 0)
            dir = p1;
        if (M_DIR(n) != dir)
            M_T(n)++;
        M_DIR(n) = dir;
    }

    /* 가장자리에서는 멈춘다 */
    if ((M_X(n) == 292 && M_DIR(n) == 0) || (M_X(n) == 12 && M_DIR(n) == 4) ||
        (M_Y(n) == 180 && M_DIR(n) == 6) || (M_Y(n) == 18 && M_DIR(n) == 2))
        M_DIR(n) = -1;
    if (M_DIR(n) == 4 || M_DIR(n) == 0)
        M_HDIR(n) = M_DIR(n);

    /* 움직이기 (호빈은 흙을 판다) */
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

    /* 호빈은 지나가며 에메랄드를 먹는다 */
    if (M_NOB(n) == 0)
        hitemerald((M_X(n) - 12) / 20, (M_Y(n) - 18) / 18, (M_X(n) - 12) % 20, (M_Y(n) - 18) % 18, M_DIR(n));

    /* 디거가 죽었으면 움직이지 않는다 */
    if (!digalive()) {
        M_X(n) = ox;
        M_Y(n) = oy;
    }
    /* 나온 뒤 잠깐 멈춤 */
    if (M_STIME(n) != 0) {
        M_STIME(n)--;
        M_X(n) = ox;
        M_Y(n) = oy;
    }
    /* 노빈이 호빈으로 바뀔 때를 센다 */
    if (M_NOB(n) == 0 && M_HNT(n) < 100)
        M_HNT(n)++;

    push = 1;
    coll = drawmon(n, M_NOB(n), M_HDIR(n), M_X(n), M_Y(n));
    incpenalty();

    /* 몬스터끼리 부딪힘 */
    if (coll & 0x3f00) {
        M_T(n)++;
        checkcoll(n, coll);
        countcoll(coll);
    }

    /* 금자루에 부딪힘 */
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

    /* 노빈이 부딪혀 꼼짝 못하면 호빈이 되어 간다 */
    if (M_NOB(n) == 1 && (coll & 0x3f00) && digalive())
        M_HNT(n)++;

    /* 못 가면 제자리 */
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

    /* 디거에 닿음 */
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

/* 3682: 금자루에 깔린 몬스터 */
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

/* 2C90: 몬스터 모두 */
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

/* 3962: 떨어지는 금자루 밑의 같은 칸에서 위로 가던 몬스터는 아래로 */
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

/* 39E7: 떨어지는 금자루 bag 에 깔린 몬스터 */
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

/* 3A40: 부딪힌 몬스터를 모두 죽이고 수를 돌려준다 */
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

/* 3AA5: 아직 남은 몬스터 수 */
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

/* 3AEF: 너무 빨리 돌아간 틀이면 몬스터를 쉬게 한다 (0 번은 빼고) */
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
