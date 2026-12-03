/* ============================================================================
 *  swauto.c  -  computer pilot (original code 5E71..68EE)
 * ----------------------------------------------------------------------------
 *  Every frame the computer plane tries one step in three ways, "current direction /
 *  a bit left / a bit right", then picks the one that gets closest to the goal without
 *  hitting the ground or a target.  If an enemy is in range it flies a bullet 10 steps
 *  ahead and fires if it looks like a hit.  For a distant goal it first matches altitude and turns wide.
 * ========================================================================== */
#include <stddef.h>
#include <string.h>
#include "sw.h"

static short correction;            /* 5E21 pulled position by 1 near the goal */
static short homeflg;               /* 5E23 heading home */
static OBJECTS tempobj;             /* 5E25 plane used to try a step */
static short altadj;                /* 5E8F 16 / 0 - wobbles target altitude every 32 frames */
static OBJECTS shotobj;             /* 5E91 bullet used to try a shot */
static OBJECTS targobj;             /* 5EFB the enemy at that time */
static short cdist[3];              /* 5F65 distance to goal for the three directions */
static short ccrash[3];             /* 5F6B would crash */
static short calt[3];               /* 5F71 height above ground */
static short targfirst, targlast;   /* 5F77 5F79 nearby targets */

static void attack(OBJECTS *obp, OBJECTS *ob);
static void cruise(OBJECTS *ob);
static int  shoot(OBJECTS *obt);
static void aim(OBJECTS *ob, int ax, int ay, OBJECTS *obt, int longway);
static void findtargs(int x);
static int  tsthit(int x, int y, int alt);

/* ---------------------------------------------------------------------------
 *  original: 5E71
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

/* original: 5ECB  aim a bit behind the enemy */
static void attack(OBJECTS *obp, OBJECTS *ob)
{
    altadj = (gamecount & 0x1F) < 16 ? 16 : 0;
    if (ob->ob_speed)
        aim(obp, ob->ob_x - ((sintab[(ob->ob_angle + 4) % 16] * 32) >> 8),
            ob->ob_y - ((sintab[ob->ob_angle % 16] * 32) >> 8), ob, 0);
    else
        aim(obp, ob->ob_x, ob->ob_y + 4, ob, 0);
}

/* original: 5F94  circle the middle of the sky when there is nothing to do */
static void cruise(OBJECTS *ob)
{
    int x;

    altadj = (gamecount & 0x1F) < 16 ? 16 : 0;
    x = savepl[currobx].ob_x;
    x = x < 1000 ? 1000 : x > 2000 ? 2000 : x;
    aim(ob, x + altadj, 150 - (altadj >> 1), NULL, 0);
}

/* ---------------------------------------------------------------------------
 *  original: 600D  go home (also used by the human plane with the H key)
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
 *  original: 60E8  would firing now hit? (move bullet and enemy together for 10 steps)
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

/* original: 6223 */
int iabs(int n)
{
    return n < 0 ? -n : n;
}

/* ---------------------------------------------------------------------------
 *  original: 623B  set direction and engine toward (ax, ay)
 * ------------------------------------------------------------------------- */
static void aim(OBJECTS *ob, int ax, int ay, OBJECTS *obt, int longway)
{
    int x, y, dx, dy, nspeed, nangle, i, r, best, a = 0, nx, ny;

    correction = 0;
    if (ob->ob_state == STALLED && ob->ob_angle != 12) {
        ob->ob_flaps = -1;          /* on a stall, nose down */
        return;
    }

    x = ob->ob_x;
    y = ob->ob_y;
    dx = x - ax;
    if (iabs(dx) > 200) {           /* far: first turn while changing altitude */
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
    if (ob->ob_speed) {             /* near the goal, pull position by 1 */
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

    best = 0x7FFF;                  /* closest within range */
    for (i = 0; i < 3; ++i) {
        r = cdist[i];
        if (r >= 0 && r < best && !ccrash[i]) {
            best = r;
            a = i;
        }
    }
    if (best == 0x7FFF) {           /* if outside (negative distance), the closest */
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
    } else {                        /* crashes whichever way: go the highest way */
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

/* original: 672D  range of target indices near x */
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

/* original: 67C3  would going to that height crash? (below 20 above ground crashes, above 50 is fine) */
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
        if (i < 0)                  /* original reads targets[-1] (round data) and moves on */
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
 *  original: 686B  squared distance if near, (-) rough distance if far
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
