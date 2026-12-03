/* ============================================================================
 *  swinit.c  -  initial setup, round restart, gauges, creating objects (original code 2F82..4BD5)
 * ========================================================================== */
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <setjmp.h>
#include "sw.h"
#include "swcomm.h"
#include "swtext.h"

extern jmp_buf envrestart;

/* dots on the map (radar) - original 48CE, 6 bytes each */
struct mapobj mapobjs[MAX_OBJS];

static void getseed(void);
static void initskill(void);
static void clrprmpt(void);
static void getjoy(void);
static void getmode(void);
static void dispmap(void);
static void initmapobj(void);
static void dispgge(int x, int cury, int maxy, int clr);
static int  aimdist(int x, int y, int ax, int ay);

/* ---------------------------------------------------------------------------
 *  original: 2F82  once at startup
 * ------------------------------------------------------------------------- */
void swinit(int argc, char **argv)
{
    short rflag = 0, sflag = 0, cflag = 0, mflag = 0, aflag = 0, kflag = 0;
    const char *devname = "              ";
    int modes, keys;

    getflags(&argc, &argv, "f*n*r&t#w&y#d*q&e&g#s&c&m&a&j&k&i&h*v*p#",
             &commfile, &semafile, &rflag, &tvalue, &hires, &maxframes, &devname,
             &soundflg, &statflg, &gamenum, &sflag, &cflag, &mflag, &aflag,
             &joystick, &kflag, &ibmkeybd, &histout, &histin, &pvalue);
    soundflg = !soundflg;

    modes = sflag + cflag + mflag + aflag;
    if (modes > 1) {
        swputs("\r\nOnly one mode: -s -c -m -a  may be specified\r\n");
        sys_exit(1);
    }
    keys = kflag + joystick;
    if (keys > 1) {
        swputs("\r\nOnly one of -j and -k may be specified\r\n");
        sys_exit(1);
    }
    if (modes && keys)
        quicktitle = 1;

    getseed();
    inithist();                     /* when replaying with -v, the seed comes from the recording */
    initsndt();
    intsoff();
    sys_starttimer();               /* original: interrupts 1Bh (Ctrl-Break), 1Ch (tick) */
    swtitle();
    intson();

    if (modes)
        playmode = sflag ? PLAYSINGLE : cflag ? PLAYCOMP : mflag ? PLAYMULT : PLAYASYNCH;
    else
        getmode();
    if (!keys)
        getjoy();

    if (playmode == PLAYMULT || playmode == PLAYASYNCH) {
        maxcrash = MAX_CRASH_M;
        if (playmode == PLAYMULT)
            initmult(rflag, devname);
        else
            initasyn();
        initgrnd();
        initlists();
        if (playmode == PLAYMULT)
            createmult();
        else
            createasyn();
        inittarg();
        if (currgame->gm_specf)
            (*currgame->gm_specf)();
        initdisp(0);
        if (maxframes == -1)
            maxframes = 1;
    } else {
        if (maxframes == -1)
            maxframes = 1;
        maxcrash = MAX_CRASH_S;
        currgame = &swgames[0];
        clrprmpt();
        initgrnd();
        initlists();
        initplyr(NULL);
        initcomp(NULL);
        initcomp(NULL);
        initcomp(NULL);
        inittarg();
        if (currgame->gm_specf)
            (*currgame->gm_specf)();
        initdisp(0);
    }
    initflck();
    initoxen();
    initskill();

    intsoff();
    sys_hookkbd();                  /* original: interrupts 5 (print screen), 9 (keyboard) */
    inplay = 1;
    intson();
}

/* original: 3253  random seed from the PIT counter */
static void getseed(void)
{
    while (!explseed)
        explseed = sys_readpit();
}

/* ---------------------------------------------------------------------------
 *  original: 32A3  round over - if won, count remaining lives as score and raise the difficulty
 * ------------------------------------------------------------------------- */
void swrestart(void)
{
    OBJECTS *ob;
    int inc, tick;

    if (endsts[player] == WINNER) {
        ob = &objects[player];
        inc = 0;
        while (ob->ob_crashcnt++ < maxcrash) {
            ob->ob_score += inc += 25;
            setvscreen();
            dispcrash(ob);
            dispscore(ob);
            intsoff();
            tick = 5;
            counttick = 0;
            intson();
            while (counttick < tick)
                sys_idle();
        }
        if (gamenum <= 5)
            ++gamenum;
        savescore = ob->ob_score;
    } else {
        gamenum = 0;
        savescore = 0;
    }
    initsndt();
    initgrnd();
    initlists();
    initplyr(NULL);
    initcomp(NULL);
    initcomp(NULL);
    initcomp(NULL);
    inittarg();
    if (currgame->gm_specf)
        (*currgame->gm_specf)();
    initdisp(0);
    initflck();
    initoxen();
    initskill();
    longjmp(envrestart, 1);
}

/* original: 33C3  difficulty */
static void initskill(void)
{
    gmaxspeed = gamenum + 8;
    gminspeed = gamenum + 4;
    targrnge = 100;
    if (gamenum < 6)
        targrnge -= (6 - gamenum) * 10;
    targrnge *= targrnge;
}

/* original: 3414  clear the four bottom text lines (40 blanks each via BIOS) */
static void clrprmpt(void)
{
    int i;

    for (i = 0; i < 4; ++i) {
        swposcur(0, 20 + i);
        swputnc(' ', 0, 40);
    }
    swposcur(0, 20);
}

/* original: 3471  choose joystick/keyboard */
static void getjoy(void)
{
    char c;

    clrprmpt();
    VGA_MENU(2);
    swputs("Key: 1 - Joystick with IBM Keyboard\r\n");
    swputs("     2 - Joystick with non-IBM Keyboard\r\n");
    swputs("     3 - IBM Keyboard only\r\n");
    swputs("     4 - Non-IBM keyboard only\r\n");
    for (;;) {
        if (ctlbreak())
            swend(NULL, 0);
        c = swgetc() & 0xFF;
        if (c >= '1' && c <= '4') {
            joystick = c <= '2';
            ibmkeybd = c == '1' || c == '3';
            return;
        }
    }
}

/* ---------------------------------------------------------------------------
 *  original: 352D  choose play mode
 *  In the boot disk edition (data 0010 nonzero) the original did not show M and A.
 *  This version did not port communications, so it takes that path (NETPLAY in swcomm.h).
 * ------------------------------------------------------------------------- */
static void getmode(void)
{
    clrprmpt();
    VGA_MENU(1);
    swputs("Key: S - single player\r\n");
    swputs("     C - single player against computer\r\n");
    if (NETPLAY) {
        swputs("     M - multiple players on network\r\n");
        swputs("     A - 2 players on asynchronous line");
    }
    for (;;) {
        if (ctlbreak())
            swend(NULL, 0);
        switch (toupper(swgetc() & 0xFF)) {
        case 'S':
            playmode = PLAYSINGLE;
            return;
        case 'M':
            if (NETPLAY) {
                playmode = PLAYMULT;
                return;
            }
            break;
        case 'C':
            playmode = PLAYCOMP;
            return;
        case 'A':
            if (NETPLAY) {
                playmode = PLAYASYNCH;
                return;
            }
            break;
        }
    }
}

/* original: 35F4  round number (network only) */
int getgame(void)
{
    int n;

    clrprmpt();
    swputs("         Key a game number");
    for (;;) {
        if (ctlbreak())
            swend(NULL, 0);
        n = (swgetc() & 0xFF) - '0';
        if (n >= 0 && n <= 7)
            return n;
    }
}

/* original: 3647 */
int ctlbreak(void)
{
    return ctlbrk1 || ctlbrk2;
}

/* original: 3674 */
void initgrnd(void)
{
    memcpy(ground, orground, MAX_X);
}

/* ---------------------------------------------------------------------------
 *  original: 368F  prepare the screen (on reset, leave the off-screen buffer alone and only copy it again)
 * ------------------------------------------------------------------------- */
void initdisp(int reset)
{
    OBJECTS *ob;

    if (!reset) {
        VGA_GAMESTART();
        clrbuffer();
        setvbuffer();
        dispmap();
        swtitlf();
        nocrashes = 0;
    }
    copybuffer();
    setvscreen();
    initmapobj();
    dispscores();
    ob = &objects[player];
    if (nocrashes) {
        swposcur(16, 24);
        swcolour(ob->ob_clr);
        swputs("\x02");             /* out of lives: a smiley face instead of the gauges */
    } else {
        dispfuel(ob);
        dispbombs(ob);
        dispshots(ob);
        dispcrash(ob);
    }
    dispinit = 1;
}

/* original: 372E */
void dispscores(void)
{
    if (savescore) {
        objects[0].ob_score = savescore;
        savescore = 0;
    }
    dispscore(&objects[0]);
    if ((playmode == PLAYMULT || playmode == PLAYASYNCH) && multbuff[0] > 1)
        dispscore(&objects[1]);
}

/* original: 378F 37B5 37DE 3803  four gauge bars */
void dispcrash(OBJECTS *ob)
{
    dispgge(0x7F, maxcrash - ob->ob_crashcnt, maxcrash, ob->ob_clr);
}

void dispfuel(OBJECTS *ob)
{
    dispgge(0x84, ob->ob_life >> 4, 562, ob->ob_clr);
}

void dispbombs(OBJECTS *ob)
{
    dispgge(0x89, ob->ob_bombs, 5, 3 - ob->ob_clr);
}

void dispshots(OBJECTS *ob)
{
    dispgge(0x8E, ob->ob_rounds, 200, 3);
}

/* original: 3821  vertical bar 10 pixels tall */
static void dispgge(int x, int cury, int maxy, int clr)
{
    int y;

    if (nocrashes)
        return;
    cury = cury * 10 / maxy - 1;
    if (cury > 9)
        cury = 9;
    for (y = 0; y <= cury; ++y)
        swpntcol(x, y, clr);
    for (; y <= 9; ++y)
        swpntcol(x, y, 0);
}

/* ---------------------------------------------------------------------------
 *  original: 3898  bottom map: 19 ground columns per dot, height divided by 13
 * ------------------------------------------------------------------------- */
static void dispmap(void)
{
    int x, y, dx, maxh, sx;

    dx = 0;
    sx = 152;
    maxh = 15;
    for (y = 0; y <= maxh; ++y)
        swpntcol(sx, y, 3);
    maxh = 0;
    y = 0;
    for (x = 0; x < MAX_X; ++x) {
        if (ground[x] > maxh)
            maxh = ground[x];
        if (++dx == 19) {
            maxh /= 13;
            if (maxh == y)
                swpntcol(sx, maxh, 3);
            else if (maxh > y) {
                for (++y; y <= maxh; ++y)
                    swpntcol(sx, y, 3);
            } else {
                for (--y; y >= maxh; --y)
                    swpntcol(sx, y, 3);
            }
            y = maxh;
            swpntcol(sx, 0, 3);
            ++sx;
            maxh = dx = 0;
        }
    }
    maxh = 15;
    for (y = 0; y <= maxh; ++y)
        swpntcol(sx, y, 3);
    for (x = 0; x < SCR_WDTH; ++x)
        swpntcol(x, 18, 3);
}

/* original: 3A00  clear draw flags and put targets on the map */
static void initmapobj(void)
{
    struct mapobj *mo = mapobjs;
    OBJECTS *ob = objects;
    int i;

    for (i = 0; i < MAX_OBJS; ++i, ++mo, ++ob) {
        ob->ob_delflg = ob->ob_drawflg = 0;
        mo->mo_clr = 0;
    }
    for (i = 0; i < MAX_TARG; ++i)
        if ((ob = targets[i]) != NULL && ob->ob_state != FINISHED)
            dispmobj(ob);
}

/* ---------------------------------------------------------------------------
 *  original: 3B46  object list
 * ------------------------------------------------------------------------- */
void initlists(void)
{
    OBJECTS *ob;
    int i;

    topobj.ob_xnext = topobj.ob_next = &botobj;
    botobj.ob_xprev = botobj.ob_prev = &topobj;
    topobj.ob_x = -32767;
    botobj.ob_x = 32767;
    delbot = deltop = NULL;
    objtop = objbot = NULL;
    objfree = ob = objects;
    for (i = 0; i < MAX_OBJS; ++i, ++ob) {
        ob->ob_next = ob + 1;
        ob->ob_index = i;
    }
    (ob - 1)->ob_next = NULL;
}

/* ---------------------------------------------------------------------------
 *  original: 3BCE  computer plane (if obp is given, relaunch that plane)
 * ------------------------------------------------------------------------- */
void initcomp(OBJECTS *obp)
{
    OBJECTS *ob = initpln(obp);

    if (!obp) {
        ob->ob_drawf = dispcomp;
        ob->ob_movef = movecomp;
        ob->ob_clr = 2;
        if (playmode == PLAYMULT || playmode == PLAYASYNCH)
            ob->ob_owner = ob->ob_index == 1 ? ob : ob - 2;
        else
            ob->ob_owner = &objects[1];
        memcpy(&savepl[ob->ob_index], ob, sizeof(OBJECTS));
    }
    if (playmode == PLAYSINGLE) {   /* in single play it only occupies the slot */
        ob->ob_state = FINISHED;
        deletex(ob);
    }
}

/* original: 3C87  human plane */
void initplyr(OBJECTS *obp)
{
    OBJECTS *ob = initpln(obp);

    if (!obp) {
        ob->ob_drawf = dispplyr;
        ob->ob_movef = moveplyr;
        ob->ob_clr = ob->ob_index % 2 + 1;
        ob->ob_owner = ob;
        memcpy(&savepl[ob->ob_index], ob, sizeof(OBJECTS));
        goingsun = 0;
        endcount = 0;
    }
    displx = ob->ob_x - 152;
    disprx = displx + SCR_WDTH - 1;
    flushkeys();
}

/* ---------------------------------------------------------------------------
 *  original: 3D26  common to planes (placed on the home base)
 * ------------------------------------------------------------------------- */
OBJECTS *initpln(OBJECTS *obp)
{
    OBJECTS *ob;
    int n = 0, x, maxx, height;

    ob = obp ? obp : allocobj();
    switch (playmode) {
    case PLAYSINGLE:
        n = plyrmap0[ob->ob_index];
        break;
    case PLAYMULT:
    case PLAYASYNCH:
        n = plyrmap1[ob->ob_index];
        break;
    case PLAYCOMP:
        n = plyrmap2[ob->ob_index];
        break;
    }
    ob->ob_type = PLANE;
    ob->ob_x = currgame->gm_x[n];
    maxx = ob->ob_x + 20;
    height = 0;
    for (x = ob->ob_x; x <= maxx; ++x)
        if (ground[x] > height)
            height = ground[x];
    ob->ob_y = height + 13;
    ob->ob_bdelay = 0;
    ob->ob_hitcount = 0;
    ob->ob_accel = 0;
    ob->ob_flaps = 0;
    ob->ob_speed = 0;
    ob->ob_ly = ob->ob_lx = 0;
    setdxdy(ob, 0, 0);
    ob->ob_orient = currgame->gm_orient[n];
    ob->ob_angle = ob->ob_orient ? 8 : 0;
    ob->ob_home = 0;
    ob->ob_bombing = 0;
    ob->ob_firing = 0;
    ob->ob_symhgt = ob->ob_symwdt = 16;
    ob->ob_athome = 1;
    if (!obp || ob->ob_state == CRASHED || ob->ob_state == CRASHED_W) {
        ob->ob_rounds = 200;
        ob->ob_bombs = 5;
        ob->ob_life = 9000;
    }
    if (!obp) {
        compnear[ob->ob_index] = NULL;
        endsts[ob->ob_index] = 0;
        ob->ob_crashcnt = 0;
        ob->ob_updcount = 0;
        ob->ob_score = 0;
        insertx(ob, &topobj);
    } else {
        deletex(ob);
        insertx(ob, ob->ob_xnext);
    }
    if ((playmode == PLAYMULT || playmode == PLAYASYNCH) && ob->ob_crashcnt >= maxcrash) {
        ob->ob_state = WAITING;
        if (ob->ob_index == player)
            nocrashes = 1;
    } else
        ob->ob_state = FLYING;
    return ob;
}

/* ---------------------------------------------------------------------------
 *  original: 3FA5  bullet (if targ is given, a target fires at that plane)
 * ------------------------------------------------------------------------- */
void initshot(OBJECTS *obp, OBJECTS *targ)
{
    OBJECTS *ob;
    int nspeed, nangle, x, y, dx, dy, r;

    if (!targ && !compplane && !obp->ob_rounds)
        return;
    if ((ob = allocobj()) == NULL)
        return;
    --obp->ob_rounds;
    nspeed = gamenum + 10;
    if (targ) {
        x = targ->ob_x + (targ->ob_dx << 2);
        y = targ->ob_y + (targ->ob_dy << 2);
        dx = x - obp->ob_x;
        dy = y - obp->ob_y;
        if ((r = aimdist(x, y, obp->ob_x, obp->ob_y)) < 1) {
            deallobj(ob);
            return;
        }
        ob->ob_dx = nspeed * dx / r;
        ob->ob_dy = nspeed * dy / r;
        ob->ob_ldy = ob->ob_ldx = 0;
    } else {
        nspeed += obp->ob_speed;
        nangle = obp->ob_angle;
        setdxdy(ob, sintab[(nangle + 4) % 16] * nspeed, sintab[nangle % 16] * nspeed);
    }
    ob->ob_type = SHOT;
    ob->ob_x = obp->ob_x + 8;
    ob->ob_y = obp->ob_y - 8;
    ob->ob_lx = obp->ob_lx;
    ob->ob_ly = obp->ob_ly;
    ob->ob_life = 10;
    ob->ob_owner = obp;
    ob->ob_clr = obp->ob_clr;
    ob->ob_symwdt = ob->ob_symhgt = 1;
    ob->ob_drawf = NULL;
    ob->ob_movef = moveshot;
    ob->ob_speed = 0;
    insertx(ob, obp);
}

/* original: 4191  rough distance (-1 if over 100 horizontally or vertically) */
static int aimdist(int x, int y, int ax, int ay)
{
    int dx, dy, t;

    dy = iabs(y - ay);
    dx = iabs(x - ax);
    if (dx > 100 || dy > 100)
        return -1;
    if (dx < dy) {
        t = dx;
        dx = dy;
        dy = t;
    }
    return (dx * 7 + (dy << 2)) >> 3;
}

/* ---------------------------------------------------------------------------
 *  original: 4205  bomb
 * ------------------------------------------------------------------------- */
void initbomb(OBJECTS *obp)
{
    OBJECTS *ob;
    int angle;

    if ((!compplane && !obp->ob_bombs) || obp->ob_bdelay)
        return;
    if ((ob = allocobj()) == NULL)
        return;
    --obp->ob_bombs;
    obp->ob_bdelay = 10;
    ob->ob_type = BOMB;
    ob->ob_state = FALLING;
    ob->ob_dx = obp->ob_dx;
    ob->ob_dy = obp->ob_dy;
    if (obp->ob_orient)
        angle = (obp->ob_angle + 4) % 16;
    else
        angle = (obp->ob_angle + 12) % 16;
    ob->ob_x = obp->ob_x + ((sintab[(angle + 4) % 16] * 10) >> 8) + 4;
    ob->ob_y = obp->ob_y + ((sintab[angle % 16] * 10) >> 8) - 4;
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_ly = ob->ob_lx = 0;
    ob->ob_life = 5;
    ob->ob_owner = obp;
    ob->ob_clr = obp->ob_clr;
    ob->ob_symwdt = ob->ob_symhgt = 8;
    ob->ob_drawf = dispbomb;
    ob->ob_movef = movebomb;
    insertx(ob, obp);
}

/* ---------------------------------------------------------------------------
 *  original: 4384  20 targets - level the ground where each stands
 * ------------------------------------------------------------------------- */
void inittarg(void)
{
    OBJECTS *ob;
    const short *px = currgame->gm_xtarg, *pt = currgame->gm_ttarg;
    int i, x, maxx, minh, maxh, h;

    if ((playmode == PLAYMULT || playmode == PLAYASYNCH) && multbuff[0] != 1) {
        numtarg[1] = numtarg[0] = 10;
    } else {
        numtarg[0] = 0;
        numtarg[1] = 17;
    }
    for (i = 0; i < MAX_TARG; ++i, ++px, ++pt) {
        ob = targets[i] = allocobj();
        ob->ob_x = *px;
        maxx = ob->ob_x + 15;
        minh = 999;
        maxh = 0;
        for (x = *px; x <= maxx; ++x) {
            if (ground[x] > maxh)
                maxh = ground[x];
            if (ground[x] < minh)
                minh = ground[x];
        }
        h = (maxh + minh) >> 1;
        while ((ob->ob_y = h + 16) >= MAX_Y)
            --h;
        for (x = *px; x <= maxx; ++x)
            ground[x] = h;
        ob->ob_hitcount = 0;
        ob->ob_angle = 0;
        ob->ob_ldy = ob->ob_ldx = 0;
        ob->ob_ly = ob->ob_lx = 0;
        ob->ob_dy = ob->ob_dx = 0;
        ob->ob_type = TARGET;
        ob->ob_state = STANDING;
        ob->ob_orient = *pt;
        ob->ob_life = i;
        if ((playmode == PLAYMULT || playmode == PLAYASYNCH) && multbuff[0] != 1)
            ob->ob_owner = &objects[i >= 10];
        else                        /* only 7, 8, 9 are on the human side */
            ob->ob_owner = &objects[(i >= 10 || i <= 6) ? 1 : 0];
        ob->ob_clr = ob->ob_owner->ob_clr;
        ob->ob_symwdt = ob->ob_symhgt = 16;
        ob->ob_drawf = disptarg;
        ob->ob_movef = movetarg;
        insertx(ob, &topobj);
    }
}

/* ---------------------------------------------------------------------------
 *  original: 45E4  explode - several debris pieces (a plane has one pilot bail out)
 * ------------------------------------------------------------------------- */
void initexpl(OBJECTS *obp)
{
    OBJECTS *ob;
    int x, y, dx, dy, clr, type, inc, speed, pilot, i, orient;
    unsigned short r;

    x = obp->ob_x + (obp->ob_symwdt >> 1);
    y = obp->ob_y + (obp->ob_symhgt >> 1);
    dx = obp->ob_dx;
    dy = obp->ob_dy;
    clr = obp->ob_clr;
    type = obp->ob_type;
    if (type == TARGET && obp->ob_orient == 2) {    /* fuel tanks explode big */
        inc = 1;
        speed = gmaxspeed;
    } else {
        inc = type == PLANE ? 6 : 2;
        speed = gminspeed >> 1;
    }
    pilot = type == PLANE && obp->ob_state == FLYING;

    for (i = 1; i <= 15; i += inc) {
        if ((ob = allocobj()) == NULL)
            return;
        ob->ob_type = EXPLOSION;
        setdxdy(ob, sintab[(i + 4) % 16] * speed, sintab[i % 16] * speed);
        ob->ob_dx += dx;
        ob->ob_dy += dy;
        ob->ob_y = ob->ob_dy + y;
        ob->ob_x = ob->ob_dx + x;
        r = (unsigned short)((unsigned)ob->ob_x * (unsigned)ob->ob_y * explseed * 0x1D43u);
        ob->ob_life = 3;
        ob->ob_orient = orient = (unsigned short)(i * r) >> 13;
        if (pilot && (orient == 0 || orient == 7)) {
            ob->ob_orient = orient = 0;
            pilot = 0;
            ob->ob_dx = dx;
            ob->ob_dy = -gminspeed;
        }
        ob->ob_speed = 0;
        ob->ob_hitcount = 0;
        ob->ob_ly = ob->ob_lx = 0;
        ob->ob_owner = obp;
        ob->ob_clr = clr;
        ob->ob_symwdt = ob->ob_symhgt = 8;
        ob->ob_drawf = dispexpl;
        ob->ob_movef = moveexpl;
        if (orient)
            initsound(ob, S_EXPLOSION);
        insertx(ob, obp);
    }
}

/* original: 484D  smoke (not put in the x list - does not collide) */
void initsmok(OBJECTS *obp)
{
    OBJECTS *ob;

    if ((ob = allocobj()) == NULL)
        return;
    ob->ob_type = SMOKE;
    ob->ob_x = obp->ob_x + 8;
    ob->ob_y = obp->ob_y - 8;
    ob->ob_dx = obp->ob_dx;
    ob->ob_dy = obp->ob_dy;
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_ly = ob->ob_lx = 0;
    ob->ob_life = 10;
    ob->ob_owner = obp;
    ob->ob_symwdt = ob->ob_symhgt = 1;
    ob->ob_drawf = NULL;
    ob->ob_movef = movesmok;
    ob->ob_clr = obp->ob_clr;
}

/* original: 4901  four flocks (each leads one bird) */
void initflck(void)
{
    OBJECTS *ob;
    int i, j;

    for (i = 0; i < 4; ++i) {
        if ((ob = allocobj()) == NULL)
            return;
        ob->ob_type = FLOCK;
        ob->ob_state = FLYING;
        ob->ob_x = flockx[i];
        ob->ob_y = flocky[i];
        ob->ob_dx = flockdx[i];
        ob->ob_ldy = ob->ob_ldx = 0;
        ob->ob_ly = ob->ob_lx = 0;
        ob->ob_dy = 0;
        ob->ob_orient = 0;
        ob->ob_life = 5;
        ob->ob_owner = ob;
        ob->ob_symwdt = ob->ob_symhgt = 16;
        ob->ob_drawf = dispflck;
        ob->ob_movef = moveflck;
        ob->ob_clr = 1;
        insertx(ob, &topobj);
        for (j = 0; j < 1; ++j)
            initbird(ob, 1);
    }
}

/* original: 4A10  bird (ob_state is left untouched - as in the original) */
void initbird(OBJECTS *obp, int i)
{
    OBJECTS *ob;

    if ((ob = allocobj()) == NULL)
        return;
    ob->ob_type = BIRD;
    ob->ob_x = obp->ob_x + birdx[i];
    ob->ob_y = obp->ob_y - birdy[i];
    ob->ob_dx = birddx[i];
    ob->ob_dy = birddy[i];
    ob->ob_ldy = ob->ob_ldx = 0;
    ob->ob_ly = ob->ob_lx = 0;
    ob->ob_orient = 0;
    ob->ob_life = 4;
    ob->ob_owner = obp;
    ob->ob_symhgt = 2;
    ob->ob_symwdt = 4;
    ob->ob_drawf = dispbird;
    ob->ob_movef = movebird;
    ob->ob_clr = obp->ob_clr;
    insertx(ob, obp);
}

/* original: 4AFC  two oxen */
void initoxen(void)
{
    OBJECTS *ob;
    int i;

    for (i = 0; i < 2; ++i) {
        if ((ob = allocobj()) == NULL)
            return;
        ob->ob_type = OX;
        ob->ob_state = STANDING;
        ob->ob_x = oxx[i];
        ob->ob_y = oxy[i];
        ob->ob_dy = ob->ob_dx = 0;
        ob->ob_ldy = ob->ob_ldx = 0;
        ob->ob_ly = ob->ob_lx = 0;
        ob->ob_orient = 0;
        ob->ob_owner = ob;
        ob->ob_symhgt = ob->ob_symwdt = 16;
        ob->ob_drawf = NULL;
        ob->ob_movef = moveox;
        ob->ob_clr = 1;
        insertx(ob, &topobj);
    }
}
