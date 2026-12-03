/* ============================================================================
 *  swcollsn.c  -  충돌 (원래 코드 4BD5..562E)
 * ----------------------------------------------------------------------------
 *  x 목록을 훑어 네모가 겹치는 두 객체를 찾은 뒤, 화면 밖 버퍼 구석에 한쪽
 *  그림을 그리고 다른 쪽을 XOR 로 겹쳐 그려서 점이 하나라도 겹치는지 본다.
 *  땅도 같은 식으로 땅 높이선과 그림이 겹치는지 본다.  모두 찾은 다음에야
 *  결과를 적용하므로 한 프레임 안에서는 순서가 상관없다.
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
 *  원래: 4BD5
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
    for (i = 0; i < nkills; ++i) {  /* 비행기끼리 부딪히면 둘의 속도 평균으로 */
        ob = killobj[i];
        ob->ob_dx = killdx[i];
        ob->ob_dy = killdy[i];
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 4DCC  두 객체가 점 단위로 겹치나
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
 *  원래: 4ED2  땅에 닿았나 (상대 없이 NULL 로 적는다)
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
 *  원래: 4FA8  obp 가 ob 에 (ob 가 NULL 이면 땅에) 부딪혔다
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

    case EXPLOSION:                 /* orient 0 은 뛰어내린 조종사 */
        if (!ob || obp->ob_orient || scoretarg(ttype, ob, 200)) {
            obp->ob_life = 1;
            stopsound(obp);
        }
        return;

    case TARGET:
        if (obp->ob_state != STANDING || ttype == EXPLOSION)
            return;
        if (ttype == SHOT) {        /* 총알은 난이도만큼 여러 번 맞아야 */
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
        if (!ob) {                  /* 땅 */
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
        for (i = 0; i < 8; ++i)     /* 새떼가 흩어진다 */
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

/* 원래: 534F  총알, 폭탄, 날고 있는 비행기가 부딪혔으면 점수 */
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
 *  원래: 53B2  점수 - ob 의 편에 따라 사람 점수에서 빼거나 더한다
 *  (혼자/컴퓨터: 청록 편 것이 부서지면 빼고 자홍 편 것이면 더한다.
 *   네트워크 여럿이: 상대편 사람에게 더한다)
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

/* 원래: 5459 */
void scorepenalty(OBJECTS *ob)
{
    scoreobj(ob, 50);
}

/* 원래: 5470  점수 (아래 글자 줄) */
void dispscore(OBJECTS *ob)
{
    swposcur((ob->ob_clr - 1) * 7 + 2, 24);
    swcolour(ob->ob_clr);
    dispd(ob->ob_score, 6);
}

/* 원래: 54AF  수를 찍고 width 칸까지 빈칸 */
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
 *  원래: 5565  땅에 구덩이 (처음 땅보다 20 넘게, 높이 20 밑으로는 파이지 않는다)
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
