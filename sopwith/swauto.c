/* ============================================================================
 *  swauto.c  -  컴퓨터 조종사 (원래 코드 5E71..68EE)
 * ----------------------------------------------------------------------------
 *  컴퓨터 비행기는 매 프레임 "지금 방향 / 조금 왼쪽 / 조금 오른쪽" 세 가지로
 *  한 걸음 가 본 뒤, 목표에 가장 가까워지면서 땅이나 표적에 부딪히지 않는
 *  쪽을 고른다.  적이 사정거리 안에 있으면 총알을 10 걸음 날려 보고 맞을
 *  것 같으면 쏜다.  멀리 있는 목표는 먼저 고도를 맞춰 크게 돈다.
 * ========================================================================== */
#include <stddef.h>
#include <string.h>
#include "sw.h"

static short correction;            /* 5E21 목표 가까이서 위치를 1 씩 끌어당겼다 */
static short homeflg;               /* 5E23 기지로 가는 중 */
static OBJECTS tempobj;             /* 5E25 한 걸음 가 보는 비행기 */
static short altadj;                /* 5E8F 16 / 0 - 32 프레임마다 목표 높이를 흔든다 */
static OBJECTS shotobj;             /* 5E91 쏴 보는 총알 */
static OBJECTS targobj;             /* 5EFB 그때의 적 */
static short cdist[3];              /* 5F65 세 방향의 목표까지 거리 */
static short ccrash[3];             /* 5F6B 부딪히나 */
static short calt[3];               /* 5F71 땅 위 높이 */
static short targfirst, targlast;   /* 5F77 5F79 근처 표적 */

static void attack(OBJECTS *obp, OBJECTS *ob);
static void cruise(OBJECTS *ob);
static int  shoot(OBJECTS *obt);
static void aim(OBJECTS *ob, int ax, int ay, OBJECTS *obt, int longway);
static void findtargs(int x);
static int  tsthit(int x, int y, int alt);

/* ---------------------------------------------------------------------------
 *  원래: 5E71
 * ------------------------------------------------------------------------- */
int swauto(OBJECTS *ob)
{
    OBJECTS *obt;

    homeflg = 0;
    if ((obt = compnear[currobx]) != NULL)
        attack(ob, obt);
    else if (!ob->ob_athome)
        cruise(ob);
    compnear[currobx] = NULL;
    return 0;
}

/* 원래: 5ECB  적의 조금 뒤를 노린다 */
static void attack(OBJECTS *obp, OBJECTS *ob)
{
    altadj = (gamecount & 0x1F) < 16 ? 16 : 0;
    if (ob->ob_speed)
        aim(obp, ob->ob_x - ((sintab[(ob->ob_angle + 4) % 16] * 32) >> 8),
            ob->ob_y - ((sintab[ob->ob_angle % 16] * 32) >> 8), ob, 0);
    else
        aim(obp, ob->ob_x, ob->ob_y + 4, ob, 0);
}

/* 원래: 5F94  할 일이 없으면 가운데 하늘을 돈다 */
static void cruise(OBJECTS *ob)
{
    int x;

    altadj = (gamecount & 0x1F) < 16 ? 16 : 0;
    x = savepl[currobx].ob_x;
    x = x < 1000 ? 1000 : x > 2000 ? 2000 : x;
    aim(ob, x + altadj, 150 - (altadj >> 1), NULL, 0);
}

/* ---------------------------------------------------------------------------
 *  원래: 600D  기지로 (사람 비행기도 H 키로 쓴다)
 * ------------------------------------------------------------------------- */
int gohome(OBJECTS *ob)
{
    OBJECTS *obs;

    if (ob->ob_athome)
        return 0;
    obs = &savepl[currobx];
    altadj = (gamecount & 0x1F) < 16 ? 16 : 0;
    if (iabs(ob->ob_x - obs->ob_x) < 16 && iabs(ob->ob_y - obs->ob_y) < 16) {
        if (plyrplane) {
            initplyr(ob);
            initdisp(1);
        } else if (compplane)
            initcomp(ob);
        else
            initpln(ob);
        return 0;
    }
    homeflg = 1;
    aim(ob, obs->ob_x, obs->ob_y, NULL, 0);
    return 0;
}

/* ---------------------------------------------------------------------------
 *  원래: 60E8  지금 쏘면 맞을까 (총알과 적을 10 걸음 같이 움직여 본다)
 * ------------------------------------------------------------------------- */
static int shoot(OBJECTS *obt)
{
    int nspeed, i, r, bx, by, tx, ty;

    memcpy(&shotobj, &tempobj, sizeof(OBJECTS));
    memcpy(&targobj, obt, sizeof(OBJECTS));
    nspeed = shotobj.ob_speed + 10;
    setdxdy(&shotobj, sintab[(shotobj.ob_angle + 4) % 16] * nspeed,
            sintab[shotobj.ob_angle % 16] * nspeed);
    shotobj.ob_x += 8;
    shotobj.ob_y -= 8;
    for (i = 0; i < 10; ++i) {
        movexy(&shotobj, &bx, &by);
        movexy(&targobj, &tx, &ty);
        r = range(bx, by, tx, ty);
        if (r < 0 || r > 125 * 125)
            return 0;
        if (bx >= tx && tx + 16 - 1 >= bx && by <= ty && ty - 16 + 1 <= by)
            return 1;
    }
    return 0;
}

/* 원래: 6223 */
int iabs(int n)
{
    return n < 0 ? -n : n;
}

/* ---------------------------------------------------------------------------
 *  원래: 623B  (ax, ay) 쪽으로 방향과 엔진을 정한다
 * ------------------------------------------------------------------------- */
static void aim(OBJECTS *ob, int ax, int ay, OBJECTS *obt, int longway)
{
    int x, y, dx, dy, nspeed, nangle, i, r, best, a = 0, nx, ny;

    correction = 0;
    if (ob->ob_state == STALLED && ob->ob_angle != 12) {
        ob->ob_flaps = -1;          /* 실속하면 기수를 내린다 */
        return;
    }

    x = ob->ob_x;
    y = ob->ob_y;
    dx = x - ax;
    if (iabs(dx) > 200) {           /* 멀다: 먼저 고도를 바꾸며 방향을 돌린다 */
        if (ob->ob_dx && (ob->ob_dx < 0) == (dx < 0)) {
            if (!ob->ob_hitcount)
                ob->ob_hitcount = (y > 150) + 1;
            aim(ob, x, ob->ob_hitcount == 1 ? y + 25 : y - 25, NULL, 1);
            return;
        }
        ob->ob_hitcount = 0;
        y += 100;
        aim(ob, x + (dx < 0 ? 150 : -150), y <= 150 - altadj ? y : 150 - altadj, NULL, 1);
        return;
    }

    if (!longway)
        ob->ob_hitcount = 0;
    if (ob->ob_speed) {             /* 목표 가까이면 위치를 1 씩 끌어당긴다 */
        dy = y - ay;
        if ((correction = dy && iabs(dy) < 6) != 0) {
            if (dy < 0)
                ++y;
            else
                --y;
            ob->ob_y = y;
        } else if ((correction = dx && iabs(dx) < 6) != 0) {
            if (dx < 0)
                ++x;
            else
                --x;
            ob->ob_x = x;
        }
    }

    findtargs(x);
    memcpy(&tempobj, ob, sizeof(OBJECTS));
    nspeed = tempobj.ob_speed + 1;
    if (nspeed > gmaxspeed)
        nspeed = gmaxspeed;
    else if (nspeed < gminspeed)
        nspeed = gminspeed;
    for (i = 0; i < 3; ++i) {
        nangle = (tempobj.ob_angle + (tempobj.ob_orient ? -courseadj[i] : courseadj[i]) + 16) % 16;
        setdxdy(&tempobj, sintab[(nangle + 4) % 16] * nspeed, sintab[nangle % 16] * nspeed);
        movexy(&tempobj, &nx, &ny);
        cdist[i] = range(nx, ny, ax, ay);
        calt[i] = ny - orground[nx + 8];
        ccrash[i] = tsthit(nx, ny, calt[i]);
        memcpy(&tempobj, ob, sizeof(OBJECTS));
    }

    if (obt && shoot(obt))
        ob->ob_firing = 1;

    best = 0x7FFF;                  /* 사정거리 안에서 가장 가까운 */
    for (i = 0; i < 3; ++i) {
        r = cdist[i];
        if (r >= 0 && r < best && !ccrash[i]) {
            best = r;
            a = i;
        }
    }
    if (best == 0x7FFF) {           /* 밖이면 (거리가 음수) 가장 가까운 */
        best = -32767;
        for (i = 0; i < 3; ++i) {
            r = cdist[i];
            if (r < 0 && r > best && !ccrash[i]) {
                best = r;
                a = i;
            }
        }
    }

    if (ob->ob_speed < gminspeed)
        ob->ob_accel = 4;
    if (best != -32767) {
        if (ob->ob_accel < 4)
            ++ob->ob_accel;
    } else {                        /* 어디로 가도 부딪힌다: 가장 높은 쪽으로 */
        if (ob->ob_accel)
            --ob->ob_accel;
        a = 0;
        r = calt[0];
        if (calt[1] > r) {
            r = calt[1];
            a = 1;
        }
        if (calt[2] > r)
            a = 2;
    }
    ob->ob_flaps = courseadj[a];
    if (!ob->ob_flaps && ob->ob_speed)
        ob->ob_orient = ob->ob_dx < 0;
}

/* 원래: 672D  x 근처에 있는 표적 번호의 범위 */
static void findtargs(int x)
{
    int minx = x - 32 - gmaxspeed, maxx = x + 32 + gmaxspeed, i;

    targfirst = -1;
    targlast = 0;
    for (i = 0; i < MAX_TARG; ++i)
        if (targets[i]->ob_x >= minx) {
            targfirst = i;
            break;
        }
    if (targfirst == -1)
        return;
    while (i < MAX_TARG && targets[i]->ob_x < maxx)
        ++i;
    targlast = i - 1;
}

/* 원래: 67C3  그 높이로 가면 부딪히나 (땅 위 20 아래는 부딪힌다, 50 위는 괜찮다) */
static int tsthit(int x, int y, int alt)
{
    OBJECTS *ob;
    int i, minx, maxx, tx;

    if (alt > 50)
        return 0;
    if (alt < 20)
        return 1;
    minx = x - 32;
    maxx = x + 32;
    for (i = targfirst; i <= targlast; ++i) {
        if (i < 0)                  /* 원본은 targets[-1] (판 정보)을 읽고 넘어간다 */
            continue;
        ob = targets[i];
        tx = ob->ob_x;
        if (tx < minx)
            continue;
        if (tx > maxx)
            return 0;
        if (y <= ob->ob_y + (ob->ob_state == STANDING ? 16 : 8))
            return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 *  원래: 686B  가까우면 거리의 제곱, 멀면 (-) 대강의 거리
 * ------------------------------------------------------------------------- */
int range(int x, int y, int ax, int ay)
{
    int dx, dy, t;

    dy = iabs(y - ay);
    dx = iabs(x - ax);
    if (dx < 125 && dy < 125)
        return dx * dx + dy * dy;
    if (dx < dy) {
        t = dx;
        dx = dy;
        dy = t;
    }
    return -((dx * 7 + (dy << 2)) >> 3);
}
