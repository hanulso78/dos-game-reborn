/* ============================================================================
 *  swend.c  -  끝내기, 판의 끝, 객체 풀 (원래 코드 5A91..5E71)
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swcomm.h"
#include "swtext.h"

static void dispstats(void);

/* ---------------------------------------------------------------------------
 *  원래: 5A91  프로그램 끝 (msg 가 있으면 알리고 1 로 끝난다)
 * ------------------------------------------------------------------------- */
void swend(const char *msg, int update)
{
    const char *closmsg = NULL;

    sys_videomode(savemode);
    setsound(0, 0, NULL);
    swsound();
    if (statflg)
        dispstats();
    if (playmode == PLAYMULT)
        closmsg = multclos(update);
    else if (playmode == PLAYASYNCH)
        closmsg = asynclos();
    intsoff();
    sys_restoreints();              /* 원래: 5A2E  가로챈 인터럽트를 되돌린다 */
    intson();
    endhist();
    swputs("\r\n");
    if (closmsg) {
        swputs(closmsg);
        swputs("\r\n");
    }
    if (msg) {
        swputs(msg);
        swputs("\r\n");
    }
    inplay = 0;
    flushkeys();
    sys_exit((msg || closmsg) ? 1 : 0);
}

/* ---------------------------------------------------------------------------
 *  원래: 5B78  한쪽 표적이 다 부서졌다 - 편마다 이긴 쪽, 진 쪽을 정한다
 * ------------------------------------------------------------------------- */
void endgame(int clr)
{
    OBJECTS *ob;
    int winclr;

    if ((playmode != PLAYMULT && playmode != PLAYASYNCH) || multbuff[0] == 1)
        winclr = 1;
    else if (objtop[1].ob_score == objtop[0].ob_score)
        winclr = 3 - clr;
    else
        winclr = (objtop[1].ob_score > objtop[0].ob_score) + 1;

    for (ob = objtop; ob->ob_type == PLANE; ob = ob->ob_next) {
        if (endsts[ob->ob_index])
            continue;
        if (ob->ob_clr == winclr
            && (ob->ob_crashcnt < 4
                || (ob->ob_crashcnt < 5 && (ob->ob_state == FLYING || ob->ob_state == STALLED))))
            winner(ob);
        else
            loser(ob);
    }
}

/* 원래: 5C68  이겼다 - 이 자리 비행기면 해 지는 쪽으로 날아간다 */
void winner(OBJECTS *ob)
{
    int n = ob->ob_index;

    endsts[n] = WINNER;
    if (n == player) {
        endcount = 72;
        goingsun = 1;
        ob->ob_ldy = ob->ob_ldx = 0;
        ob->ob_dy = ob->ob_dx = 0;
        ob->ob_state = FLYING;
        ob->ob_life = 9000;
        ob->ob_speed = 4;
    }
}

/* 원래: 5CD2  졌다 */
void loser(OBJECTS *ob)
{
    int n = ob->ob_index;

    endsts[n] = LOSER;
    if (n == player) {
        swcolour(0x82);
        swposcur(16, 12);
        swputs("THE END");
        endcount = 20;
    }
}

/* 원래: 5D24  -e 로 켜는 끝 통계 */
static void dispstats(void)
{
    swputs("\r\nEnd of game statictics\r\n\r\n");
    swputs("Objects used: ");
    dispd((int)(objsmax - objtop), 0);      /* 원본은 폭 인자를 빠뜨렸다 */
    swputs("\r\n");
}

/* ---------------------------------------------------------------------------
 *  원래: 5D66  빈 객체 하나를 목록 끝에 붙여 준다
 * ------------------------------------------------------------------------- */
OBJECTS *allocobj(void)
{
    OBJECTS *ob;

    if (!objfree)
        return NULL;
    ob = objfree;
    objfree = ob->ob_next;
    ob->ob_next = NULL;
    ob->ob_prev = objbot;
    if (objbot)
        objbot->ob_next = ob;
    else
        objtop = ob;
    ob->ob_delflg = ob->ob_drawflg = 0;
    ob->ob_tone = NULL;
    VGA_ALLOC(ob);
    if (ob > objsmax)
        objsmax = ob;
    objbot = ob;
    return ob;
}

/* 원래: 5DEC  목록에서 빼서 "지울 목록" 으로 (다음 swmove 에서 빈 목록으로) */
void deallobj(OBJECTS *ob)
{
    if (ob->ob_prev)
        ob->ob_prev->ob_next = ob->ob_next;
    else
        objtop = ob->ob_next;
    if (ob->ob_next)
        ob->ob_next->ob_prev = ob->ob_prev;
    else
        objbot = ob->ob_prev;
    ob->ob_next = NULL;
    if (delbot)
        delbot->ob_next = ob;
    else
        deltop = ob;
    delbot = ob;
}
