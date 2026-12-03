/* ============================================================================
 *  swdisp.c  -  타이틀, 틱, 그린 뒤의 소리, 지도 점 (원래 코드 562E..5A2E)
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swtext.h"

static void plnsound(OBJECTS *ob);

/* ---------------------------------------------------------------------------
 *  원래: 562E  그림 화면으로 바꾸고 타이틀
 * ------------------------------------------------------------------------- */
void swtitle(void)
{
    savemode = sys_getvideomode();
    sys_videomode(hires ? 6 : 4);
    if (quicktitle)
        return;
    titleflg = 1;
    VGA_MUSIC(1);                   /* 개선판: 애드립이 있으면 타이틀 곡을 거기서 */
    setsound(S_TITLE, 0, NULL);
    swsound();
    swcolour(3);
    swposcur(13, 8);
    swputs("S O P W I T H");
    swposcur(12, 11);
    swcolour(1);
    swputs("BMB ");
    swcolour(3);
    swputs("Compuscience");
    VGA_TITLE();                    /* 개선판은 한글 타이틀을 따로 그린다 */
}

/* 원래: 56FC  타이틀 곡 멈추기 */
void swtitlf(void)
{
    if (quicktitle)
        return;
    setsound(0, 0, NULL);
    swsound();
    VGA_MUSIC(0);
    titleflg = 0;
}

/* 원래: 5725  틱 (원본은 인터럽트 1Ch, 초당 18.2번) */
void swtick(void)
{
    ++counttick;
    ++movetick;
    soundadj();
}

/* ---------------------------------------------------------------------------
 *  원래: 5747..57EB  객체를 그린 뒤 부르는 것 (ob_drawf) - 모두 소리
 * ------------------------------------------------------------------------- */
void dispplyr(OBJECTS *ob)
{
    plnsound(ob);
}

void dispbomb(OBJECTS *ob)
{
    if (ob->ob_dy <= 0)
        setsound(S_BOMB, -ob->ob_y, ob);
}

void dispexpl(OBJECTS *ob)
{
    if (ob->ob_orient)
        setsound(S_EXPLOSION, ob->ob_hitcount, ob);
}

void dispcomp(OBJECTS *ob)
{
    plnsound(ob);
}

void dispmult(OBJECTS *ob)
{
    plnsound(ob);
}

void disptarg(OBJECTS *ob)
{
    if (ob->ob_firing)
        setsound(S_SHOT, 0, ob);
}

void dispflck(OBJECTS *ob)
{
    (void)ob;
}

void dispbird(OBJECTS *ob)
{
    (void)ob;
}

/* 원래: 57F2  비행기 소리 */
static void plnsound(OBJECTS *ob)
{
    if (ob->ob_firing) {
        setsound(S_SHOT, 0, ob);
        return;
    }
    switch (ob->ob_state) {
    case FALLING:
        if (ob->ob_dy >= 0)
            setsound(S_HIT, 0, ob);
        else
            setsound(S_FALLING, ob->ob_y, ob);
        break;
    case FLYING:
        setsound(S_PLANE, -ob->ob_speed, ob);
        break;
    case STALLED:
        setsound(S_HIT, 0, ob);
        break;
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 5898  아래쪽 지도에 객체 점 - 찍기 전 색을 기억했다 지울 때 되돌린다
 *  (다른 점 위에는 찍지 않는다: 원래 색이 검정이나 흰색일 때만)
 * ------------------------------------------------------------------------- */
void dispmobj(OBJECTS *ob)
{
    struct mapobj *mo = &mapobjs[ob->ob_index];
    int oldclr;

    if (mo->mo_clr)
        swpntcol(mo->mo_x, mo->mo_y, mo->mo_clr - 1);
    if (ob->ob_state >= FINISHED) {
        mo->mo_clr = 0;
        return;
    }
    mo->mo_y = (ob->ob_y - ob->ob_symhgt / 2) / 13;
    mo->mo_x = (ob->ob_x + ob->ob_symwdt / 2) / 19 + 152;
    oldclr = swpixel(mo->mo_x, mo->mo_y, ob->ob_owner->ob_clr);
    if (oldclr == 0 || oldclr == 3) {
        mo->mo_clr = oldclr + 1;
        return;
    }
    swpntcol(mo->mo_x, mo->mo_y, oldclr);
    mo->mo_clr = 0;
}
