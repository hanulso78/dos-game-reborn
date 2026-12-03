/* ============================================================================
 *  swdisp.c  -  title, tick, post-draw sound, map dots (original code 562E..5A2E)
 * ========================================================================== */
#include <stddef.h>
#include "sw.h"
#include "swtext.h"

static void plnsound(OBJECTS *ob);

/* ---------------------------------------------------------------------------
 *  original: 562E  switch to graphics mode and show the title
 * ------------------------------------------------------------------------- */
void swtitle(void)
{
    savemode = sys_getvideomode();
    sys_videomode(hires ? 6 : 4);
    if (quicktitle)
        return;
    titleflg = 1;
    VGA_MUSIC(1);                   /* remaster: title tune there if AdLib is present */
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
    VGA_TITLE();                    /* the remaster draws a separate Hangul title */
}

/* original: 56FC  stop the title tune */
void swtitlf(void)
{
    if (quicktitle)
        return;
    setsound(0, 0, NULL);
    swsound();
    VGA_MUSIC(0);
    titleflg = 0;
}

/* original: 5725  tick (original uses interrupt 1Ch, 18.2 times per second) */
void swtick(void)
{
    ++counttick;
    ++movetick;
    soundadj();
}

/* ---------------------------------------------------------------------------
 *  original: 5747..57EB  called after drawing an object (ob_drawf) - all sound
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

/* original: 57F2  plane sound */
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
 *  original: 5898  object dots on the bottom map - remembers the color before plotting, restores it on erase
 *  (does not plot over other dots: only when the original color is black or white)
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
