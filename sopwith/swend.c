/* ============================================================================
 *  swend.c  -  quitting, end of round, object pool (original code 5A91..5E71)
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swcomm.h"
#include "swtext.h"

static void dispstats(void);

/* ---------------------------------------------------------------------------
 *  original: 5A91  program exit (reports msg if given and exits with 1)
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
    sys_restoreints();              /* original: 5A2E  restore hooked interrupts */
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
 *  original: 5B78  all targets of one side destroyed - decide winner and loser per side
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

/* original: 5C68  won - if it is this station's plane, fly into the sunset */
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

/* original: 5CD2  lost */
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

/* original: 5D24  end statistics enabled with -e */
static void dispstats(void)
{
    swputs("\r\nEnd of game statictics\r\n\r\n");
    swputs("Objects used: ");
    dispd((int)(objsmax - objtop), 0);      /* original left out the width argument */
    swputs("\r\n");
}

/* ---------------------------------------------------------------------------
 *  original: 5D66  attach one free object to the end of the list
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

/* original: 5DEC  remove from the list into the "delete list" (to the free list at the next swmove) */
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
