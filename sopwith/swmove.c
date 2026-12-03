/* ============================================================================
 *  swmove.c  -  moving objects (original code 0D15..249A)
 * ----------------------------------------------------------------------------
 *  Every frame swmove() walks the object list and calls each one's ob_movef.
 *  ob_movef moves and returns "whether to draw this time"; the drawing side (swdisp)
 *  uses ob_drawflg/ob_delflg to erase the previous image and draw the new one.
 *  The list ordered by x (ob_xnext/ob_xprev) is used for collision checks.
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swcomm.h"

static void interpret(OBJECTS *ob, unsigned short key);
static void nearpln(OBJECTS *ob);
static void refuel(OBJECTS *ob);
static int  refill(short *counter, int max);

/* ---------------------------------------------------------------------------
 *  original: 0D15  move one frame
 * ------------------------------------------------------------------------- */
void swmove(void)
{
    OBJECTS *ob, *obn;

    if (deltop) {                   /* objects removed last frame go to the free list */
        delbot->ob_next = objfree;
        objfree = deltop;
        delbot = deltop = NULL;
    }
    if (++multtick >= maxframes)
        multtick = 0;

    for (ob = objtop; ob; ob = obn) {
        obn = ob->ob_next;
        ob->ob_delflg = ob->ob_drawflg;
        ob->ob_oldsym = ob->ob_newsym;
        ob->ob_drawflg = (*ob->ob_movef)(ob);
        if ((playmode == PLAYMULT || playmode == PLAYASYNCH)
            && ob->ob_index == multbuff[0] && !multtick) {
            if (playmode == PLAYMULT)
                multupdate();
            else
                asynupdate();
        }
    }
    ++gamecount;
}

/* ---------------------------------------------------------------------------
 *  original: 0DED  this station's human plane
 * ------------------------------------------------------------------------- */
int moveplyr(OBJECTS *ob)
{
    int oldx, rc;

    compplane = 0;
    plyrplane = 1;
    currobx = ob->ob_index;
    endstat = endsts[player];
    if (endstat) {
        if (--endcount <= 0) {
            if (playmode != PLAYMULT && !quitflg)
                swrestart();            /* next round (does not return) */
            swend(NULL, 1);
        }
    }

    if (!multtick) {
        if (playmode == PLAYMULT)
            playerkeys = multkeys(ob);
        else if (playmode == PLAYASYNCH)
            playerkeys = asynkeys(ob);
        else {
            playerkeys = swgetinput();
            flushkeys();
        }
        interpret(ob, playerkeys);
    } else {
        ob->ob_flaps = 0;
        ob->ob_bombing = 0;
    }

    if ((ob->ob_state == CRASHED || ob->ob_state == CRASHED_W) && ob->ob_hitcount <= 0) {
        ++ob->ob_crashcnt;
        if (endstat != WINNER
            && (ob->ob_life <= -5000
                || (playmode != PLAYMULT && playmode != PLAYASYNCH && ob->ob_crashcnt >= MAX_CRASH_S))) {
            if (!endstat)
                loser(ob);
        } else {
            initplyr(ob);
            initdisp(1);
            if (endstat == WINNER) {
                if (ctlbreak())
                    swend(NULL, 1);
                winner(ob);
            }
        }
    }

    oldx = ob->ob_x;
    rc = moveplane(ob);
    if (oldx <= 180 || oldx >= 2820)
        dispdx = 0;
    else {
        dispdx = ob->ob_x - oldx;
        displx += dispdx;
        disprx += dispdx;
    }

    if (!ob->ob_athome) {
        setvscreen();
        if (ob->ob_firing)
            dispshots(ob);
        if (ob->ob_bombing)
            dispbombs(ob);
    }
    return rc;
}

/* ---------------------------------------------------------------------------
 *  original: 0FEC  keys into controls
 * ------------------------------------------------------------------------- */
static void interpret(OBJECTS *ob, unsigned short key)
{
    int state;

    ob->ob_flaps = 0;
    ob->ob_firing = 0;
    ob->ob_bombing = 0;
    state = ob->ob_state;
    if (state != FLYING && state != STALLED && state != FALLING
        && state != WAITING && state != STALLED_W)
        return;

    if (state != FALLING) {
        if (endstat) {
            if (endstat == LOSER && plyrplane)
                gohome(ob);
            return;
        }
        if (key & K_BREAK) {
            ob->ob_life = -5000;
            ob->ob_home = 0;
            if (ob->ob_athome) {
                state = ob->ob_state = state >= FINISHED ? CRASHED_W : CRASHED;
                ob->ob_hitcount = 0;
            }
            if (plyrplane)
                quitflg = 1;
        }
        if ((key & K_HOME) && (state == FLYING || state == WAITING))
            ob->ob_home = 1;
    }

    if (key & K_FLAPU) {
        ++ob->ob_flaps;
        ob->ob_home = 0;
    }
    if (key & K_FLAPD) {
        --ob->ob_flaps;
        ob->ob_home = 0;
    }
    if (key & K_FLIP) {
        ob->ob_orient = !ob->ob_orient;
        ob->ob_home = 0;
    }
    if (key & K_DEACC) {
        if (ob->ob_accel)
            --ob->ob_accel;
        ob->ob_home = 0;
    }
    if (key & K_ACCEL) {
        if (ob->ob_accel < 4)
            ++ob->ob_accel;
        ob->ob_home = 0;
    }
    if ((key & K_SHOT) && state < FINISHED)
        ob->ob_firing = 1;
    if ((key & K_BOMB) && state < FINISHED)
        ob->ob_bombing = 1;
    if ((key & K_SOUND) && plyrplane) {
        if (soundflg) {
            setsound(0, 0, NULL);
            swsound();
        }
        soundflg = !soundflg;
    }
    if (ob->ob_home)
        gohome(ob);
}

/* ---------------------------------------------------------------------------
 *  original: 120F  computer plane
 * ------------------------------------------------------------------------- */
int movecomp(OBJECTS *ob)
{
    compplane = 1;
    plyrplane = 0;
    ob->ob_flaps = 0;
    ob->ob_bombing = 0;
    currobx = ob->ob_index;
    endstat = endsts[currobx];
    if (!multtick)
        ob->ob_firing = 0;

    switch (ob->ob_state) {
    case FLYING:
    case STALLED:
        if (endstat)
            gohome(ob);
        else if (!multtick)
            swauto(ob);
        break;
    case CRASHED:
        ob->ob_firing = 0;
        if (ob->ob_hitcount <= 0 && !endstat)
            initcomp(ob);
        break;
    default:
        ob->ob_firing = 0;
        break;
    }
    return moveplane(ob);
}

/* ---------------------------------------------------------------------------
 *  original: 12E9  one plane (human, computer, remote alike)
 * ------------------------------------------------------------------------- */
int moveplane(OBJECTS *ob)
{
    int state, newstate, stalled = 0, nangle, nspeed, update, limit, x, y;

    state = ob->ob_state;
    switch (state) {
    case GHOST:
    case FINISHED:
        return 0;

    case CRASHED:
    case CRASHED_W:
        --ob->ob_hitcount;
        goto symbol;

    case FALLING:
        ob->ob_hitcount -= 2;
        if (ob->ob_dy < 0 && ob->ob_dx) {
            if (ob->ob_orient ^ (ob->ob_dx < 0))
                ob->ob_hitcount -= ob->ob_flaps;
            else
                ob->ob_hitcount += ob->ob_flaps;
        }
        if (ob->ob_hitcount <= 0) {
            if (ob->ob_dy < 0) {
                if (ob->ob_dx < 0)
                    ++ob->ob_dx;
                else if (ob->ob_dx > 0)
                    --ob->ob_dx;
                else
                    ob->ob_orient = !ob->ob_orient;
            }
            if (ob->ob_dy > -10)
                --ob->ob_dy;
            ob->ob_hitcount = 10;
        }
        ob->ob_angle = symangle(ob) * 2;
        if (ob->ob_dy <= 0)
            initsound(ob, S_FALLING);
        goto symbol;

    case STALLED:
    case STALLED_W:
        newstate = state == STALLED ? FLYING : WAITING;
        stalled = ob->ob_angle != 12 || ob->ob_speed < gminspeed;
        if (!stalled)
            state = ob->ob_state = newstate;
        break;

    case FLYING:
    case WAITING:
        stalled = ob->ob_y >= MAX_Y;
        if (stalled) {
            stallpln(ob);
            state = ob->ob_state;
        }
        break;

    default:
        goto symbol;
    }

    /* plane flying or stalled */
    if (goingsun)
        goto symbol;
    if (ob->ob_life <= 0 && !ob->ob_athome && (state == FLYING || state == STALLED)) {
        hitpln(ob);                 /* out of fuel */
        scorepenalty(ob);
        return moveplane(ob);
    }

    nangle = ob->ob_angle;
    nspeed = ob->ob_speed;
    update = ob->ob_flaps;
    if (update) {
        if (ob->ob_orient)
            nangle -= update;
        else
            nangle += update;
        nangle = (nangle + 16) % 16;
    }

    if (!(gamecount & 3)) {
        if (!stalled && nspeed < gminspeed) {
            --nspeed;
            update = 1;
        } else {
            limit = gminspeed + ob->ob_accel + gravity[nangle];
            if (nspeed < limit) {
                ++nspeed;
                update = 1;
            } else if (nspeed > limit) {
                --nspeed;
                update = 1;
            }
        }
    }

    if (update) {
        if (ob->ob_athome) {
            if (ob->ob_accel || ob->ob_flaps)
                nspeed = gminspeed;
            else
                nspeed = 0;
        } else if (nspeed <= 0 && !stalled) {
            stallpln(ob);
            return moveplane(ob);
        }
        ob->ob_speed = nspeed;
        ob->ob_angle = nangle;
        if (stalled) {
            ob->ob_ldy = ob->ob_ldx = 0;
            ob->ob_dx = 0;
            ob->ob_dy = -nspeed;
        } else
            setdxdy(ob, sintab[(nangle + 4) % 16] * nspeed, sintab[nangle % 16] * nspeed);
    }

    if (stalled && !--ob->ob_hitcount) {
        ob->ob_orient = !ob->ob_orient;
        ob->ob_angle = (24 - ob->ob_angle) % 16;
        ob->ob_hitcount = 6;
    }

    if (ob->ob_firing)
        initshot(ob, NULL);
    if (ob->ob_bombing)
        initbomb(ob);

    if (!compplane) {
        if (plyrplane && ob->ob_speed > ob->ob_life % 900) {
            setvscreen();
            dispfuel(ob);
        }
        ob->ob_life -= ob->ob_speed;
    }
    if (ob->ob_speed)
        ob->ob_athome = 0;

symbol:
    if (endstat == WINNER && plyrplane && goingsun)
        ob->ob_newsym = swwinsym[endcount / 18];
    else if (ob->ob_state == FINISHED)
        ob->ob_newsym = NULL;
    else if (ob->ob_state == FALLING && !ob->ob_dx && ob->ob_dy < 0)
        ob->ob_newsym = swhitsym[ob->ob_orient];
    else
        ob->ob_newsym = swplnsym[ob->ob_orient][ob->ob_angle];

    movexy(ob, &x, &y);
    if (x < 0)
        x = ob->ob_x = 0;
    else if (x >= 2984)
        x = ob->ob_x = 2984;

    if (!compplane && (ob->ob_state == FLYING || ob->ob_state == STALLED) && !endsts[player])
        nearpln(ob);

    deletex(ob);
    insertx(ob, ob->ob_xnext);
    if (ob->ob_bdelay)
        --ob->ob_bdelay;

    if (!compplane && ob->ob_athome && ob->ob_state == FLYING)
        refuel(ob);

    if (y < MAX_Y && y >= 0) {
        if (ob->ob_state == FALLING)
            initsmok(ob);
        setvscreen();
        dispmobj(ob);
        return plyrplane || ob->ob_state < FINISHED;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: 1942  remember the nearest enemy (human plane) for each computer plane
 * ------------------------------------------------------------------------- */
static void nearpln(OBJECTS *ob)
{
    OBJECTS *obp, *obt;
    int i, x, clr;

    obp = objtop + 1;               /* planes sit in order at the front of the pool */
    x = ob->ob_x;
    clr = ob->ob_owner->ob_clr;
    for (i = 1; obp->ob_type == PLANE; ++i, ++obp) {
        if (obp->ob_owner->ob_clr == clr)
            continue;
        if (obp->ob_drawf != dispcomp)
            continue;
        if (playmode == PLAYCOMP && (compminx[i] > x || compmaxx[i] < x))
            continue;
        obt = compnear[i];
        if (obt && iabs(x - obp->ob_x) >= iabs(obt->ob_x - obp->ob_x))
            continue;
        compnear[i] = ob;
    }
}

/* ---------------------------------------------------------------------------
 *  original: 1A38  refuel, reload bullets and bombs at home base
 * ------------------------------------------------------------------------- */
static void refuel(OBJECTS *ob)
{
    setvscreen();
    if (refill(&ob->ob_life, 9000))
        dispfuel(ob);
    if (refill(&ob->ob_rounds, 200))
        dispshots(ob);
    if (refill(&ob->ob_bombs, 5))
        dispbombs(ob);
}

/* original: 1AA5 */
static int refill(short *counter, int max)
{
    int rc = 0;

    if (*counter == max)
        return 0;
    if (max < 20) {
        if (!(gamecount % 20)) {
            ++*counter;
            rc = plyrplane;
        }
    } else {
        *counter += max / 100;
        rc = plyrplane;
    }
    if (*counter > max)
        *counter = max;
    return rc;
}

/* ---------------------------------------------------------------------------
 *  original: 1B1D  bullet
 * ------------------------------------------------------------------------- */
int moveshot(OBJECTS *ob)
{
    int x, y;

    deletex(ob);
    if (!--ob->ob_life) {
        deallobj(ob);
        return 0;
    }
    movexy(ob, &x, &y);
    /* the original reads ground[x] before checking the x range - same result */
    if (y >= MAX_Y || x < 0 || x >= MAX_X || ground[x] >= y) {
        deallobj(ob);
        return 0;
    }
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = SYMCLR(0x83);   /* white dot with XOR */
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 1BBE  bomb
 * ------------------------------------------------------------------------- */
int movebomb(OBJECTS *ob)
{
    int x, y;

    deletex(ob);
    if (ob->ob_life < 0) {
        deallobj(ob);
        ob->ob_state = FINISHED;
        setvscreen();
        dispmobj(ob);
        return 0;
    }
    if (!--ob->ob_life) {
        if (ob->ob_dy < 0) {
            if (ob->ob_dx < 0)
                ++ob->ob_dx;
            else if (ob->ob_dx > 0)
                --ob->ob_dx;
        }
        if (ob->ob_dy > -10)
            --ob->ob_dy;
        ob->ob_life = 5;
    }
    if (ob->ob_dy <= 0)
        initsound(ob, S_BOMB);

    movexy(ob, &x, &y);
    if (y < 0 || x < 0 || x >= MAX_X) {
        deallobj(ob);
        stopsound(ob);
        ob->ob_state = FINISHED;
        setvscreen();
        dispmobj(ob);
        return 0;
    }
    if (y >= MAX_Y) {
        insertx(ob, ob->ob_xnext);
        return 0;
    }
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = swbmbsym[symangle(ob)];
    setvscreen();
    dispmobj(ob);
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 1D27  velocity direction -> 8-direction image number
 * ------------------------------------------------------------------------- */
int symangle(OBJECTS *ob)
{
    int dx = ob->ob_dx, dy = ob->ob_dy;

    if (dx == 0) {
        if (dy < 0)
            return 6;
        if (dy > 0)
            return 2;
        return 6;
    }
    if (dx > 0) {
        if (dy < 0)
            return 7;
        if (dy > 0)
            return 1;
        return 0;
    }
    if (dy < 0)
        return 5;
    if (dy > 0)
        return 3;
    return 4;
}

/* ---------------------------------------------------------------------------
 *  original: 1DBE  target (as difficulty rises, fires at planes that come close)
 * ------------------------------------------------------------------------- */
int movetarg(OBJECTS *ob)
{
    OBJECTS *obt = objtop;          /* this station's human plane */
    int r;

    ob->ob_firing = 0;
    if (gamenum && ob->ob_state == STANDING
        && (obt->ob_state == FLYING || obt->ob_state == STALLED)
        && ob->ob_clr != obt->ob_clr
        && (gamenum > 1 || (gamecount & 1))) {
        r = range(ob->ob_x, ob->ob_y, obt->ob_x, obt->ob_y);
        if (r > 0 && r < targrnge) {
            ob->ob_firing = 1;      /* the original stored obt's address */
            initshot(ob, obt);
        }
    }
    if (--ob->ob_hitcount < 0)
        ob->ob_hitcount = 0;
    if (ob->ob_state == STANDING)
        ob->ob_newsym = swtrgsym[ob->ob_orient];
    else
        ob->ob_newsym = swhtrsym;
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 1EAE  debris
 * ------------------------------------------------------------------------- */
int moveexpl(OBJECTS *ob)
{
    int orient = ob->ob_orient, x, y;

    deletex(ob);
    if (ob->ob_life < 0) {
        if (orient)
            stopsound(ob);
        deallobj(ob);
        return 0;
    }
    if (!--ob->ob_life) {
        if (ob->ob_dy < 0) {
            if (ob->ob_dx < 0)
                ++ob->ob_dx;
            else if (ob->ob_dx > 0)
                --ob->ob_dx;
        }
        if (ob->ob_orient ? ob->ob_dy > -10 : ob->ob_dy > -gminspeed)
            --ob->ob_dy;
        ob->ob_life = 3;
    }
    movexy(ob, &x, &y);
    if (x < 0 || x >= MAX_X || ground[x] >= y) {
        if (orient)
            stopsound(ob);
        deallobj(ob);
        return 0;
    }
    ++ob->ob_hitcount;
    if (y >= MAX_Y) {
        insertx(ob, ob->ob_xnext);
        return 0;
    }
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = swexpsym[ob->ob_orient];
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 201C  smoke (tail of a falling plane)
 * ------------------------------------------------------------------------- */
int movesmok(OBJECTS *ob)
{
    int state;

    if (!--ob->ob_life
        || ((state = ob->ob_owner->ob_state) != FALLING && state != CRASHED)) {
        deallobj(ob);
        return 0;
    }
    ob->ob_newsym = SYMCLR(ob->ob_clr + 0x80);
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 2077  flock
 * ------------------------------------------------------------------------- */
int moveflck(OBJECTS *ob)
{
    int x, y;

    deletex(ob);
    if (ob->ob_life == -1) {
        setvscreen();
        dispmobj(ob);
        deallobj(ob);
        return 0;
    }
    if (!--ob->ob_life) {
        ob->ob_orient = !ob->ob_orient;
        ob->ob_life = 5;
    }
    if (ob->ob_x < 370 || ob->ob_x > 2630)
        ob->ob_dx = -ob->ob_dx;
    movexy(ob, &x, &y);
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = swflksym[ob->ob_orient];
    setvscreen();
    dispmobj(ob);
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 2153  bird (from a scattered flock)
 * ------------------------------------------------------------------------- */
int movebird(OBJECTS *ob)
{
    int x, y;

    deletex(ob);
    if (ob->ob_life == -1) {
        deallobj(ob);
        return 0;
    }
    if (ob->ob_life == -2) {
        ob->ob_dy = -ob->ob_dy;
        ob->ob_dx = (gamecount & 7) - 4;
        ob->ob_life = 4;
    } else if (!--ob->ob_life) {
        ob->ob_orient = !ob->ob_orient;
        ob->ob_life = 4;
    }
    movexy(ob, &x, &y);
    if (y >= MAX_Y || x < 0 || x >= MAX_X || ground[x] >= y) {
        ob->ob_y -= ob->ob_dy;      /* bounce back */
        ob->ob_life = -2;
        insertx(ob, ob->ob_xnext);
        return 0;
    }
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = swbrdsym[ob->ob_orient];
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 227D  ox
 * ------------------------------------------------------------------------- */
int moveox(OBJECTS *ob)
{
    ob->ob_newsym = swoxsym[ob->ob_state != STANDING];
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: 22A7  hit the ground
 * ------------------------------------------------------------------------- */
void crashpln(OBJECTS *ob)
{
    if (ob->ob_dx < 0)
        ob->ob_angle = (ob->ob_angle + 2) % 16;
    else
        ob->ob_angle = (ob->ob_angle + 16 - 2) % 16;
    ob->ob_state = ob->ob_state >= WAITING ? CRASHED_W : CRASHED;
    ob->ob_athome = 0;
    ob->ob_speed = 0;
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_dy = ob->ob_dx = 0;
    ob->ob_hitcount = 10;
}

/* original: 233F  got hit */
void hitpln(OBJECTS *ob)
{
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_hitcount = 10;
    ob->ob_state = FALLING;
    ob->ob_athome = 0;
}

/* original: 2378  stall */
void stallpln(OBJECTS *ob)
{
    ob->ob_dx = 0;
    ob->ob_orient = 0;
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_angle = 14;
    ob->ob_speed = 0;
    ob->ob_dy = 0;
    ob->ob_hitcount = 6;
    ob->ob_state = ob->ob_state >= WAITING ? STALLED_W : STALLED;
    ob->ob_athome = 0;
}

/* ---------------------------------------------------------------------------
 *  original: 23E7  insert into the x list (search starts near obp)
 * ------------------------------------------------------------------------- */
void insertx(OBJECTS *ob, OBJECTS *obp)
{
    int x = ob->ob_x;

    if (obp->ob_x > x) {
        do
            obp = obp->ob_xprev;
        while (obp->ob_x > x);
    } else {
        while (obp->ob_x <= x)
            obp = obp->ob_xnext;
        obp = obp->ob_xprev;
    }
    ob->ob_xnext = obp->ob_xnext;
    ob->ob_xprev = obp;
    obp->ob_xnext->ob_xprev = ob;
    obp->ob_xnext = ob;
}

/* original: 246C  remove from the x list */
void deletex(OBJECTS *ob)
{
    ob->ob_xnext->ob_xprev = ob->ob_xprev;
    ob->ob_xprev->ob_xnext = ob->ob_xnext;
}

/* ---------------------------------------------------------------------------
 *  original: 68EE  another station's human plane in multiplayer (unused in this version)
 * ------------------------------------------------------------------------- */
int movemult(OBJECTS *ob)
{
    compplane = 0;
    plyrplane = 0;
    currobx = ob->ob_index;
    endstat = endsts[currobx];
    if (!multtick)
        interpret(ob, playmode == PLAYMULT ? multkeys(ob) : asynkeys(ob));
    else {
        ob->ob_flaps = 0;
        ob->ob_bombing = 0;
    }
    if ((ob->ob_state == CRASHED || ob->ob_state == CRASHED_W)
        && ob->ob_hitcount <= 0 && ob->ob_life > -5000) {
        ++ob->ob_crashcnt;
        initpln(ob);
    }
    return moveplane(ob);
}
