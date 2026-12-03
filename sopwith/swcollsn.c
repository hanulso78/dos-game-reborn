/* ============================================================================
 *  swcollsn.c  -  collisions (original code 4BD5..562E)
 * ----------------------------------------------------------------------------
 *  Walks the x list to find two objects whose rectangles overlap, then draws one
 *  image in a corner of the off-screen buffer and XORs the other over it to see if even one pixel overlaps.
 *  The ground is checked the same way, overlapping the ground height line with the image.  Results
 *  are applied only after all are found, so order within a frame does not matter.
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swcomm.h"

static OBJECTS *collsa[MAX_COLL], *collsb[MAX_COLL];   /* 4F29 50B9 */
static short ncolls;                                    /* 5249 */
static short killdx[MAX_PLYR], killdy[MAX_PLYR];        /* 524B 5253 */
static OBJECTS *killobj[MAX_PLYR];                      /* 525B */
static short nkills;                                    /* 5263 */
static short collsdx = 2, collsdy = 1;                  /* 5265 5267 */

static void colltest(OBJECTS *ob1, OBJECTS *ob2);
static void grndcoll(OBJECTS *ob);
static void tstcrash(OBJECTS *obp, OBJECTS *ob);
static int  scoretarg(int ttype, OBJECTS *ob, int score);
static void crater(OBJECTS *ob);

/* ---------------------------------------------------------------------------
 *  original: 4BD5
 * ------------------------------------------------------------------------- */
void swcollsn(void)
{
    OBJECTS *ob, *obp;
    int rx, ty, by, type, i;

    ncolls = 0;
    nkills = 0;
    collsdx = 2;
    collsdy = 1;
    if (gamecount & 1) {
        collsdx = -collsdx;
        collsdy = -collsdy;
    }
    setvbuffer();

    for (ob = topobj.ob_xnext; ob != &botobj; ob = ob->ob_xnext) {
        rx = ob->ob_x + ob->ob_symwdt - 1;
        ty = ob->ob_y;
        by = ob->ob_y - ob->ob_symhgt + 1;
        for (obp = ob->ob_xnext; obp != &botobj && obp->ob_x <= rx; obp = obp->ob_xnext)
            if (obp->ob_y >= by && obp->ob_y - obp->ob_symhgt + 1 <= ty)
                colltest(ob, obp);

        type = ob->ob_type;
        if ((type == PLANE && ob->ob_state != FINISHED && ob->ob_state != GHOST
             && (unsigned short)ob->ob_y < (unsigned short)(ground[ob->ob_x + 8] + 24))
            || (type == BOMB
                && (unsigned short)ob->ob_y < (unsigned short)(ground[ob->ob_x + 4] + 12)))
            grndcoll(ob);
    }

    for (i = 0; i < ncolls; ++i)
        tstcrash(collsa[i], collsb[i]);
    for (i = 0; i < nkills; ++i) {  /* planes colliding with each other get the average of both velocities */
        ob = killobj[i];
        ob->ob_dx = killdx[i];
        ob->ob_dy = killdy[i];
    }
}

/* ---------------------------------------------------------------------------
 *  original: 4DCC  do two objects overlap at pixel level?
 * ------------------------------------------------------------------------- */
static void colltest(OBJECTS *ob1, OBJECTS *ob2)
{
    int t1 = ob1->ob_type, t2 = ob2->ob_type;
    OBJECTS *t;

    if ((t1 == PLANE && ob1->ob_state >= FINISHED)
        || (t2 == PLANE && ob2->ob_state >= FINISHED)
        || (t1 == EXPLOSION && t2 == EXPLOSION))
        return;
    if (ob1->ob_y < ob2->ob_y) {
        t = ob1;
        ob1 = ob2;
        ob2 = t;
    }
    colldraw(15, 15, ob1);
    if (collsym(ob2->ob_x - ob1->ob_x + 15, ob2->ob_y - ob1->ob_y + 15, ob2)
        && ncolls < MAX_COLL - 1) {
        collsa[ncolls] = ob1;
        collsb[ncolls++] = ob2;
        collsa[ncolls] = ob2;
        collsb[ncolls++] = ob1;
    }
    collclear();
}

/* ---------------------------------------------------------------------------
 *  original: 4ED2  touched the ground? (recorded with NULL as the other party)
 * ------------------------------------------------------------------------- */
static void grndcoll(OBJECTS *ob)
{
    int hit = 0, x, maxx, h;

    colldraw(15, 15, ob);
    maxx = ob->ob_x + ob->ob_symwdt - 1;
    for (x = ob->ob_x; x <= maxx; ++x) {
        if ((h = ground[x] - ob->ob_y + 15) > 15) {
            hit = 1;
            break;
        }
        if (h >= 0 && (hit = swpixel(x - ob->ob_x + 15, h, 0x80)) != 0)
            break;
    }
    collclear();
    if (hit && ncolls < MAX_COLL) {
        collsa[ncolls] = ob;
        collsb[ncolls++] = NULL;
    }
}

/* ---------------------------------------------------------------------------
 *  original: 4FA8  obp hit ob (the ground if ob is NULL)
 * ------------------------------------------------------------------------- */
static void tstcrash(OBJECTS *obp, OBJECTS *ob)
{
    int ttype = ob ? ob->ob_type : 0, state, i;

    if ((ttype == BIRD || ttype == FLOCK) && obp->ob_type != PLANE)
        return;

    switch (obp->ob_type) {
    case BOMB:
        initexpl(obp);
        obp->ob_life = -1;
        if (!ob)
            crater(obp);
        stopsound(obp);
        return;

    case SHOT:
        obp->ob_life = 1;
        return;

    case EXPLOSION:                 /* orient 0 is a bailed-out pilot */
        if (!ob || obp->ob_orient || scoretarg(ttype, ob, 200)) {
            obp->ob_life = 1;
            stopsound(obp);
        }
        return;

    case TARGET:
        if (obp->ob_state != STANDING || ttype == EXPLOSION)
            return;
        if (ttype == SHOT) {        /* bullets need to hit as many times as the difficulty */
            obp->ob_hitcount += 10;
            if (obp->ob_hitcount < (gamenum + 1) * 10)
                return;
        }
        obp->ob_state = FINISHED;
        initexpl(obp);
        setvscreen();
        dispmobj(obp);
        setvbuffer();
        scoreobj(obp, obp->ob_orient == 2 ? 200 : 100);
        if (!--numtarg[obp->ob_clr - 1])
            endgame(obp->ob_clr);
        return;

    case PLANE:
        state = obp->ob_state;
        if (state == CRASHED || state == CRASHED_W)
            return;
        if (endsts[obp->ob_index] == WINNER)
            return;
        if (ttype == BIRD && obp->ob_athome)
            return;
        if (!ob) {                  /* ground */
            if (state == FALLING) {
                stopsound(obp);
                initexpl(obp);
                crater(obp);
            } else if (state < FINISHED) {
                scorepenalty(obp);
                initexpl(obp);
                crater(obp);
            }
            crashpln(obp);
            return;
        }
        if (state == FALLING || state >= FINISHED)
            return;
        if (ttype != SHOT) {
            initexpl(obp);
            if (ttype == PLANE) {
                killdx[nkills] = ((obp->ob_dx + ob->ob_dx) >> 1) + (collsdx = -collsdx);
                killdy[nkills] = ((obp->ob_dy + ob->ob_dy) >> 1) + (collsdy = -collsdy);
                killobj[nkills++] = obp;
            }
        }
        hitpln(obp);
        scorepenalty(obp);
        return;

    case BIRD:
        obp->ob_life = scoretarg(ttype, ob, 25) ? -1 : -2;
        return;

    case FLOCK:
        if (ttype == FLOCK || ttype == BIRD || obp->ob_state != FLYING)
            return;
        for (i = 0; i < 8; ++i)     /* the flock scatters */
            initbird(obp, i);
        obp->ob_life = -1;
        obp->ob_state = FINISHED;
        return;

    case OX:
        if (obp->ob_state != STANDING || ttype == EXPLOSION)
            return;
        scoretarg(ttype, ob, 200);
        obp->ob_state = FINISHED;
        return;
    }
}

/* original: 534F  score if a bullet, bomb or flying plane hit something */
static int scoretarg(int ttype, OBJECTS *ob, int score)
{
    if (ttype == SHOT || ttype == BOMB
        || (ttype == PLANE
            && (ob->ob_state == FLYING || (ob->ob_state == FALLING && ob->ob_hitcount == 10))
            && !ob->ob_athome)) {
        scoreobj(ob, score);
        return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: 53B2  score - subtract from or add to the human score depending on ob's side
 *  (single/computer: subtract if a cyan-side thing is destroyed, add if magenta-side.
 *   network multiplayer: add to the opposing human)
 * ------------------------------------------------------------------------- */
void scoreobj(OBJECTS *ob, int score)
{
    OBJECTS *obs;

    if ((playmode == PLAYMULT || playmode == PLAYASYNCH) && multbuff[0] != 1) {
        obs = &objects[2 - ob->ob_clr];
        obs->ob_score += score;
        dispscore(obs);
    } else {
        if (ob->ob_clr == 1)
            objects[0].ob_score -= score;
        else
            objects[0].ob_score += score;
        dispscore(&objects[0]);
    }
}

/* original: 5459 */
void scorepenalty(OBJECTS *ob)
{
    scoreobj(ob, 50);
}

/* original: 5470  score (bottom text line) */
void dispscore(OBJECTS *ob)
{
    swposcur((ob->ob_clr - 1) * 7 + 2, 24);
    swcolour(ob->ob_clr);
    dispd(ob->ob_score, 6);
}

/* original: 54AF  print a number, pad with blanks up to width */
void dispd(int n, int width)
{
    int count = 0, first = 1, d, t;

    if (n < 0) {
        n = (short)-n;
        swputc('-');
        ++count;
    }
    for (d = 10000; d > 1; d /= 10) {
        if ((t = n / d) != 0 || !first) {
            first = 0;
            swputc(t + '0');
            ++count;
        }
        n %= d;
    }
    swputc(n + '0');
    ++count;
    while (++count <= width)
        swputc(' ');
}

/* ---------------------------------------------------------------------------
 *  original: 5565  crater in the ground (not more than 20 below the initial ground, never below height 20)
 * ------------------------------------------------------------------------- */
static void crater(OBJECTS *ob)
{
    int i, x, maxx, minh, h;

    x = ob->ob_x + (ob->ob_symwdt - 8) / 2;
    maxx = x + 7;
    for (i = 0; x <= maxx; ++x, ++i) {
        minh = orground[x] - 20;
        if (minh < 20)
            minh = 20;
        h = ground[x] - cratert[i] + 1;
        if (h <= minh)
            h = minh + 1;
        ground[x] = h - 1;
    }
    forcdisp = 1;
}
