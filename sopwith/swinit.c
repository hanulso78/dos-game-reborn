/* ============================================================================
 *  swinit.c  -  처음 준비, 판 다시 시작, 계기판, 객체 만들기 (원래 코드 2F82..4BD5)
 * ========================================================================== */
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <setjmp.h>
#include "sw.h"
#include "swcomm.h"
#include "swtext.h"

extern jmp_buf envrestart;

/* 지도(레이더) 위의 점 - 원래 48CE, 6 바이트씩 */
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
 *  원래: 2F82  처음 한 번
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
    inithist();                     /* -v 로 재생하면 씨앗을 기록에서 가져온다 */
    initsndt();
    intsoff();
    sys_starttimer();               /* 원본: 인터럽트 1Bh(Ctrl-Break), 1Ch(틱) */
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
    sys_hookkbd();                  /* 원본: 인터럽트 5(화면 인쇄), 9(자판) */
    inplay = 1;
    intson();
}

/* 원래: 3253  PIT 카운터로 난수 씨앗 */
static void getseed(void)
{
    while (!explseed)
        explseed = sys_readpit();
}

/* ---------------------------------------------------------------------------
 *  원래: 32A3  판이 끝났다 - 이겼으면 남은 목숨을 점수로 세고 난이도를 올린다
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

/* 원래: 33C3  난이도 */
static void initskill(void)
{
    gmaxspeed = gamenum + 8;
    gminspeed = gamenum + 4;
    targrnge = 100;
    if (gamenum < 6)
        targrnge -= (6 - gamenum) * 10;
    targrnge *= targrnge;
}

/* 원래: 3414  아래쪽 글자 줄 네 개 지우기 (BIOS 로 빈칸 40개씩) */
static void clrprmpt(void)
{
    int i;

    for (i = 0; i < 4; ++i) {
        swposcur(0, 20 + i);
        swputnc(' ', 0, 40);
    }
    swposcur(0, 20);
}

/* 원래: 3471  조이스틱/자판 고르기 */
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
 *  원래: 352D  놀이 방식 고르기
 *  원본은 부팅 디스크 판(데이터 0010 이 0 이 아님)이면 M, A 를 보이지 않았다.
 *  이 판은 통신을 옮기지 않았으므로 그 길을 탄다 (swcomm.h 의 NETPLAY).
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

/* 원래: 35F4  판 번호 (네트워크에서만) */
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

/* 원래: 3647 */
int ctlbreak(void)
{
    return ctlbrk1 || ctlbrk2;
}

/* 원래: 3674 */
void initgrnd(void)
{
    memcpy(ground, orground, MAX_X);
}

/* ---------------------------------------------------------------------------
 *  원래: 368F  화면 준비 (reset 이면 화면 밖 버퍼는 그대로 두고 다시 옮기기만)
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
        swputs("\x02");             /* 목숨을 다 썼으면 계기판 대신 웃는 얼굴 */
    } else {
        dispfuel(ob);
        dispbombs(ob);
        dispshots(ob);
        dispcrash(ob);
    }
    dispinit = 1;
}

/* 원래: 372E */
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

/* 원래: 378F 37B5 37DE 3803  계기판 막대 넷 */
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

/* 원래: 3821  높이 10 점짜리 세로 막대 */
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
 *  원래: 3898  아래쪽 지도: 땅 19 칸을 한 점으로, 높이는 13 으로 나눠서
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

/* 원래: 3A00  그리기 표시 지우고 표적을 지도에 */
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
 *  원래: 3B46  객체 목록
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
 *  원래: 3BCE  컴퓨터 비행기 (obp 가 있으면 그 비행기를 다시 띄운다)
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
    if (playmode == PLAYSINGLE) {   /* 혼자 할 때는 자리만 차지한다 */
        ob->ob_state = FINISHED;
        deletex(ob);
    }
}

/* 원래: 3C87  사람 비행기 */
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
 *  원래: 3D26  비행기 공통 (기지 위에 세운다)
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
 *  원래: 3FA5  총알 (targ 가 있으면 표적이 그 비행기를 노리고 쏜다)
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

/* 원래: 4191  대강의 거리 (가로세로 100 을 넘으면 -1) */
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
 *  원래: 4205  폭탄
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
 *  원래: 4384  표적 20 개 - 서 있는 자리의 땅을 평평하게 고른다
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
        else                        /* 7, 8, 9 번만 사람 편 */
            ob->ob_owner = &objects[(i >= 10 || i <= 6) ? 1 : 0];
        ob->ob_clr = ob->ob_owner->ob_clr;
        ob->ob_symwdt = ob->ob_symhgt = 16;
        ob->ob_drawf = disptarg;
        ob->ob_movef = movetarg;
        insertx(ob, &topobj);
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 45E4  터지기 - 파편 여러 개 (비행기는 조종사 하나가 뛰어내린다)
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
    if (type == TARGET && obp->ob_orient == 2) {    /* 연료 탱크는 크게 */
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

/* 원래: 484D  연기 (x 목록에는 넣지 않는다 - 부딪히지 않는다) */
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

/* 원래: 4901  새떼 넷 (저마다 새 한 마리를 거느린다) */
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

/* 원래: 4A10  새 (ob_state 는 건드리지 않는다 - 원본 그대로) */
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

/* 원래: 4AFC  소 두 마리 */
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
