/* main.c - game main: title, one level, switching players  (original CS:8001..8E68)
 */
#include "dig.h"
#include "game.h"

/* 8001: level character (level designs 1..8, 150 bytes each from DS:4B0E) */
i16 getlevch(i16 x, i16 y, i16 lev)
{
    if ((u16)(lev - 1) < 8)
        return DB(0x4b0e + 150 * (lev - 1) + y * 15 + x);
    return lev;
}

/* 80F5 */
i16 digitval(i16 c)
{
    if (c >= '1' && c <= '9')
        return c - '0';
    return 0;
}

/* 8155: scan code -> character */
i16 scan2ascii(i16 sc)
{
    static const char tab[] =
        "1234567890\0\0\0\0"                 /* 02..0F */
        "QWERTYUIOP\0\0\0\0"                 /* 10..1D */
        "ASDFGHJKL\0\0\0\0\0"                /* 1E..2B */
        "ZXCVBNM\0.\0\0\0\0 ";               /* 2C..39 */
    if ((u16)(sc - 2) < 0x38)
        return (u8)tab[sc - 2];
    return 0;
}

/* 8A32 */
void incpenalty(void)
{
    g_frametime++;
}

/* 8A3B: clear the top line */
void cleartop(void)
{
    outtext(0x506e, 0, 0, 3);
    outtext(0x5089, 308, 0, 3);
}

/* 8ABD / 8A8D / 8A65 */
i16 getlevel(void)
{
    return PL_LEVEL(g_curplayer);
}

i16 levof10(void)
{
    if (PL_LEVEL(g_curplayer) > 10)
        return 10;
    return PL_LEVEL(g_curplayer);
}

i16 levplan(void)
{
    i16 l = getlevel();
    if (l > 8)
        l = l % 4 + 5;
    return l;
}

/* 8AF0 / 8B0C */
i16 getlives(i16 p)
{
    if (p == 1)
        return PL_LIVES(0);
    return PL_LIVES(1);
}

void addlife(i16 p)
{
    if (p == 1)
        PL_LIVES(0)++;
    else
        PL_LIVES(1)++;
    soundlife();
}

/* 8B2A / 8B45 / 8B4D */
void setdead(i16 v)   { PL_DEAD(g_curplayer) = v; }
i16 curplayer(void)   { return g_curplayer; }
i16 nplayers(void)    { return g_nplayers; }

/* 8984: one player / two players */
static void toggleplayers(void)
{
    if (g_nplayers == 1)
        g_nplayers = 2;
    else
        g_nplayers = 1;
}

/* 89A4: level setup */
static void initlevel(void)
{
    PL_DONE(g_curplayer) = 0;
    makefield();
    makeemfield();
    initbags();
    g_newlevel = 1;
}

/* 89CD: redraw the level */
static void drawscreen(void)
{
    createsprites();
    drawstatics();
    drawbags();
    drawemeralds();
    initdigger();
    initmonsters();
}

/* 89E4: continue after death */
static void initchars(void)
{
    initsprites();
    initdigger();
    initmonsters();
}

/* 89F2: level cleared? (all emeralds eaten or all monsters killed) */
static void testlevdone(void)
{
    if ((countem() == 0 || monleft() == 0) && digalive())
        PL_DONE(g_curplayer) = 1;
    else
        PL_DONE(g_curplayer) = 0;
}

/* 8BE0 / 8BEE: halt if the copy protection check fails */
static void hang(void)
{
    for (;;)
        sys_idle();
}

/* 026C: copy protection check (cracked, always 45h) */
static i16 protcheck(void)
{
    return 0x45;
}

/* 8B55: every frame: loader slowdown, space = pause */
static void checkpause(void)
{
    u8 k;
    sys_point('g');
    k = ld_int66(g_scancode);
    if (k == 0x39 || k == 0xb9) {
        soundpauseon();
        sound_setfreq_on(0x28);
        soundoff_();
        cleartop();
        outtext(0x508b, 80, 0, 1);
        for (;;) {                          /* sys_idle at every loop head (8B93, 8BA5) */
            sys_idle();
            if (g_scancode != 0x39)
                break;
        }
        for (;;) {
            sys_idle();
            if (!(g_scancode & 0x80))
                break;
        }
        cleartop();
        writecurscore();
        addscore(0);
        drawlives();
        sys_delay(200);
        g_scancode = 0;
    } else
        soundpauseoff();
}

/* 86F1: one life */
static void game(void)
{
    i16 t;
    if (g_protect != 0x45)
        hang();
    if (g_newlevel) {
        g_newlevel = 0;
        drawscreen();
        if (g_flashplyr) {
            g_flashplyr = 0;
            strcpy_ds(0x4fee, 0x5059);
            strcat_ds(0x4fee, g_curplayer == 0 ? 0x5061 : 0x5063);
            cleartop();
            for (t = 0; t < 15; t++) {
                outtext(0x4fee, 108, 0, 1);
                flashyscore(1);
                sys_delay(20);
                outtext(0x4fee, 108, 0, 2);
                flashyscore(2);
                sys_delay(20);
                outtext(0x4fee, 108, 0, 3);
                flashyscore(3);
                sys_delay(20);
            }
            writecurscore();
            addscore(0);
        }
    } else
        initchars();
    g_scancode = 0;
    outtext(0x5065, 108, 0, 3);
    drawscores();
    drawlives();
    music(1);
    readdir();
    while (PL_DEAD(g_curplayer) == 0 && PL_DONE(g_curplayer) == 0) {
        g_frametime = 0;
        dodigger();
        monsterupdate();
        dobags();
        if (g_frametime < 8)
            for (t = (8 - g_frametime) * 5; t > 0; t--)
                sys_delay(1);
        if (g_frametime > 8)
            incmont(g_frametime - 8);
        checkpause();
        testlevdone();
        sys_frame();
    }
    erasedigger();
    musicoff();
    t = 20;
    /* the original keeps the remaining frame count and the empty loop count in the same variable */
    while (getnmovingbags() != 0 || t != 0) {
        if (t != 0)
            t--;
        g_frametime = 0;
        dobags();
        dodigger();
        monsterupdate();
        sys_point('d');
        if (g_frametime < 8)
            for (t = (8 - g_frametime) * 5; t > 0; t--)
                sys_delay(1);
        sys_frame();
    }
    soundstop();
    clearfire();
    erasebonus();
    cleanupbags();
    savefield();
    erasemonsters();
    if (PL_DONE(g_curplayer))
        soundlevdone();
    if (countem() == 0) {
        if (++PL_LEVEL(g_curplayer) > 1000)
            PL_LEVEL(g_curplayer) = 1000;
        initlevel();
    }
    if (PL_DEAD(g_curplayer)) {
        PL_LIVES(g_curplayer)--;
        drawlives();
        if (PL_LIVES(g_curplayer) == 0)
            endofgame();
    }
    if (PL_DONE(g_curplayer)) {
        if (++PL_LEVEL(g_curplayer) > 1000)
            PL_LEVEL(g_curplayer) = 1000;
        initlevel();
    }
}

/* 82A6: one step of the title screen's demo animation */
static void titlestep(i16 t, i16 *x)
{
    if (t == 0) {
        i16 y;
        for (y = 54; y < 174; y += 12)
            outtext(0x5024, 164, y, 0);
    }
    if (t == 50) {
        spr_draw(8, 292, 63);
        *x = 292;
    }
    if (t > 50 && t <= 77) {
        *x -= 4;
        drawmon(0, 1, 4, *x, 63);
    }
    if (t > 77)
        drawmon(0, 1, 0, 184, 63);
    if (t == 83)
        outtext(0x5031, 216, 64, 2);
    if (t == 90) {
        spr_draw(9, 292, 82);
        drawmon(1, 0, 4, 292, 82);
        *x = 292;
    }
    if (t > 90 && t <= 117) {
        *x -= 4;
        drawmon(1, 0, 4, *x, 82);
    }
    if (t > 117)
        drawmon(1, 0, 0, 184, 82);
    if (t == 123)
        outtext(0x5038, 216, 83, 2);
    if (t == 130) {
        spr_draw(0, 292, 101);
        drawdigger(4, 292, 101, 1);
        *x = 292;
    }
    if (t > 130 && t <= 157) {
        *x -= 4;
        drawdigger(4, *x, 101, 1);
    }
    if (t > 157)
        drawdigger(0, 184, 101, 1);
    if (t == 163)
        outtext(0x503f, 216, 102, 2);
    if (t == 178) {
        spr_draw(1, 184, 120);
        drawgold(1, 0, 184, 120);
    }
    if (t == 183)
        outtext(0x5046, 216, 121, 2);
    if (t == 198)
        drawemerald(184, 141);
    if (t == 203)
        outtext(0x504b, 216, 140, 2);
    if (t == 218)
        drawbonus(184, 158);
    if (t == 223)
        outtext(0x5053, 216, 159, 2);
}

/* 82A6: main body */
void game_main(void)
{
    i16 i, start, t, x = 0;
    gfx_setretrace(0);
    gfx_init();
    gfx_setretrace(1);
    gfx_setpal(0);
    gfx_setbg(0);
    kbd_install();
    detectjoy();
    g_protect = 0;
    for (i = 0; i < 10; i++) {
        g_protect = protcheck();
        if (g_protect == 0x45)
            break;
    }
    if (g_protect != 0x45)
        hang();
    loadscores();
    soundinit();
    g_nplayers = 1;
    for (;;) {
        soundstop();
        spr_setorder(0x4fbe);
        createsprites();
        detectjoy();
        gfx_cls(0);
        gfx_videooff();
        drawtitle();
        ld_int63();
        outtext(0x5018, 100, 0, 3);        /* PIC name inserted by the loader ("BABY DIGGER" etc.) */
        drawplayers();
        showtable();
        gfx_videoon();
        start = 0;
        g_esckey = 0;
        t = 0;
        while (!start) {
            start = checkstart();
            if (g_esckey) {
                toggleplayers();
                drawplayers();
                g_scancode = 0;
                g_esckey = 0;
            }
            titlestep(t, &x);
            if (++t > 250)
                t = 0;
            for (i = 0; i < 45; i++) {
                sys_delay(1);
                if (g_scancode != 0 && !(g_scancode & 0x80))
                    break;
            }
            sys_frame();
        }
        PL_LEVEL(0) = 1;
        PL_LIVES(0) = 3;
        if (g_nplayers == 2) {
            PL_LEVEL(1) = 1;
            PL_LIVES(1) = 3;
        } else
            PL_LIVES(1) = 0;
        gfx_cls(0);
        g_curplayer = 0;
        initlevel();
        g_curplayer = 1;
        initlevel();
        initscores();
        g_newlevel = 1;
        if (g_nplayers == 2)
            g_flashplyr = 1;
        g_curplayer = 0;
        while (PL_LIVES(0) != 0 || PL_LIVES(1) != 0) {
            PL_DEAD(g_curplayer) = 0;
            while (PL_DEAD(g_curplayer) == 0 && PL_LIVES(g_curplayer) != 0) {
                initsprites();
                game();
            }
            if (g_curplayer == 0) {
                if (PL_LIVES(1) != 0) {
                    g_curplayer = 1;
                    g_newlevel = 1;
                    g_flashplyr = 1;
                }
            } else {
                if (PL_LIVES(0) != 0) {
                    g_curplayer = 0;
                    g_newlevel = 1;
                    g_flashplyr = 1;
                }
            }
        }
    }
}

/* ---------------- small library ---------------- */

/* 8D2D / 8DF4: text line inside DS */
void strcpy_ds(u16 d, u16 s)
{
    u8 c;
    do {
        c = DB(s++);
        DB(d++) = c;
    } while (c);
}

void strcat_ds(u16 d, u16 s)
{
    while (DB(d))
        d++;
    strcpy_ds(d, s);
}

void strcat_dsc(u16 d, const char *s)
{
    while (DB(d))
        d++;
    do
        DB(d++) = *s;
    while (*s++);
}

/* 8D4C: unsigned 16-bit to a decimal text line */
void utoa16(char *buf, i16 n)
{
    char t[8];
    int k = 0, j = 0;
    u16 v = (u16)n;
    do {
        t[k++] = '0' + v % 10;
        v /= 10;
    } while (v);
    while (k)
        buf[j++] = t[--k];
    buf[j] = 0;
}

/* 8BFC: the original's 32-bit multiply (bit 31 of the result is discarded) */
i32 lmul(i32 a, i32 b)
{
    u32 ua = a < 0 ? -(u32)a : (u32)a;
    u32 ub = b < 0 ? -(u32)b : (u32)b;
    u32 r;
    if (a == 0)
        return 0;
    if (b == 0)
        return 0;
    r = (ua * ub) & 0x7fffffffu;
    if ((a ^ b) < 0)
        r = -r;
    return (i32)r;
}
