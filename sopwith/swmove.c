/* ============================================================================
 *  swmove.c  -  객체 움직이기 (원래 코드 0D15..249A)
 * ----------------------------------------------------------------------------
 *  매 프레임 swmove() 가 객체 목록을 돌며 각자의 ob_movef 를 부른다.
 *  ob_movef 는 움직인 뒤 "이번에 그릴지" 를 돌려주고, 그리는 쪽(swdisp)은
 *  ob_drawflg/ob_delflg 로 지난번 그림을 지우고 새 그림을 그린다.
 *  x 순으로 늘어선 목록(ob_xnext/ob_xprev)은 충돌 검사에 쓴다.
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swcomm.h"

static void interpret(OBJECTS *ob, unsigned short key);
static void nearpln(OBJECTS *ob);
static void refuel(OBJECTS *ob);
static int  refill(short *counter, int max);

/* ---------------------------------------------------------------------------
 *  원래: 0D15  한 프레임 움직이기
 * ------------------------------------------------------------------------- */
void swmove(void)
{
    OBJECTS *ob, *obn;

    if (deltop) {                   /* 지난 프레임에 지운 객체를 빈 목록으로 */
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
 *  원래: 0DED  이 자리 사람의 비행기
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
                swrestart();            /* 다음 판 (돌아오지 않는다) */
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
 *  원래: 0FEC  키를 조종으로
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
 *  원래: 120F  컴퓨터 비행기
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
 *  원래: 12E9  비행기 한 대 (사람, 컴퓨터, 원격 모두)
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

    /* 날고 있거나 실속한 비행기 */
    if (goingsun)
        goto symbol;
    if (ob->ob_life <= 0 && !ob->ob_athome && (state == FLYING || state == STALLED)) {
        hitpln(ob);                 /* 연료가 떨어졌다 */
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
 *  원래: 1942  컴퓨터 비행기마다 가장 가까운 적(사람 비행기)을 기억해 둔다
 * ------------------------------------------------------------------------- */
static void nearpln(OBJECTS *ob)
{
    OBJECTS *obp, *obt;
    int i, x, clr;

    obp = objtop + 1;               /* 비행기는 풀 앞쪽에 차례로 있다 */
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
 *  원래: 1A38  기지에서 연료, 총알, 폭탄 채우기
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

/* 원래: 1AA5 */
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
 *  원래: 1B1D  총알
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
    /* 원본은 x 범위를 보기 전에 ground[x] 부터 읽는다 - 결과는 같다 */
    if (y >= MAX_Y || x < 0 || x >= MAX_X || ground[x] >= y) {
        deallobj(ob);
        return 0;
    }
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = SYMCLR(0x83);   /* 흰 점을 XOR 로 */
    return 1;
}

/* ---------------------------------------------------------------------------
 *  원래: 1BBE  폭탄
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
 *  원래: 1D27  속도 방향 -> 8방향 그림 번호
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
 *  원래: 1DBE  표적 (난이도가 오르면 가까이 온 비행기를 쏜다)
 * ------------------------------------------------------------------------- */
int movetarg(OBJECTS *ob)
{
    OBJECTS *obt = objtop;          /* 이 자리 사람의 비행기 */
    int r;

    ob->ob_firing = 0;
    if (gamenum && ob->ob_state == STANDING
        && (obt->ob_state == FLYING || obt->ob_state == STALLED)
        && ob->ob_clr != obt->ob_clr
        && (gamenum > 1 || (gamecount & 1))) {
        r = range(ob->ob_x, ob->ob_y, obt->ob_x, obt->ob_y);
        if (r > 0 && r < targrnge) {
            ob->ob_firing = 1;      /* 원본은 obt 의 주소를 넣었다 */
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
 *  원래: 1EAE  파편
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
 *  원래: 201C  연기 (떨어지는 비행기 꼬리)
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
 *  원래: 2077  새떼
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
 *  원래: 2153  새 (새떼가 흩어진 것)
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
        ob->ob_y -= ob->ob_dy;      /* 되튄다 */
        ob->ob_life = -2;
        insertx(ob, ob->ob_xnext);
        return 0;
    }
    insertx(ob, ob->ob_xnext);
    ob->ob_newsym = swbrdsym[ob->ob_orient];
    return 1;
}

/* ---------------------------------------------------------------------------
 *  원래: 227D  소
 * ------------------------------------------------------------------------- */
int moveox(OBJECTS *ob)
{
    ob->ob_newsym = swoxsym[ob->ob_state != STANDING];
    return 1;
}

/* ---------------------------------------------------------------------------
 *  원래: 22A7  땅에 부딪혔다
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

/* 원래: 233F  맞았다 */
void hitpln(OBJECTS *ob)
{
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_hitcount = 10;
    ob->ob_state = FALLING;
    ob->ob_athome = 0;
}

/* 원래: 2378  실속 */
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
 *  원래: 23E7  x 목록에 끼우기 (obp 근처부터 찾는다)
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

/* 원래: 246C  x 목록에서 빼기 */
void deletex(OBJECTS *ob)
{
    ob->ob_xnext->ob_xprev = ob->ob_xprev;
    ob->ob_xprev->ob_xnext = ob->ob_xnext;
}

/* ---------------------------------------------------------------------------
 *  원래: 68EE  여럿이 할 때 다른 자리 사람의 비행기 (이 판에서는 쓰이지 않는다)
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
