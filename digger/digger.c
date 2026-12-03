/* digger.c - digger, bullet, bonus, emeralds  (original CS:48A0..5B3F)
 */
#include "dig.h"
#include "game.h"

#define digx        DW(0x3fde)
#define digy        DW(0x3fe0)
#define digh        DW(0x3fe2)
#define digv        DW(0x3fe4)
#define digrx       DW(0x3fe6)
#define digry       DW(0x3fe8)
#define digmdir     DW(0x3fea)     /* moving direction (-1 stopped) */
#define digkeydir   DW(0x3fec)     /* direction pressed */
#define digddir     DW(0x3fee)     /* facing direction (image, bullet) */
#define digwait     DW(0x3ff0)     /* frames resting after pushing a gold bag */
#define digalive_   DW(0x3ff2)
#define digvisible  DW(0x3ff4)
#define notfiring   DW(0x3ff6)
#define rechargetime DW(0x3ff8)
#define firex       DW(0x3ffa)
#define firey       DW(0x3ffc)
#define firedir     DW(0x3ffe)
#define expsn       DW(0x4000)     /* bullet explosion stage */
#define deathstage  DW(0x4002)
#define deathbag    DW(0x4004)
#define deathani    DW(0x4006)
#define deathtime   DW(0x4008)
#define bonusflash  DW(0x400c)
#define bonustime   DW(0x400e)
#define bonusvisible DW(0x4010)
#define bonusmode_  DW(0x4012)
#define eatmsc      DW(0x4014)     /* score multiplier for monsters eaten during bonus */
#define emocttime   DW(0x4016)
#define EMFIELD(i)  DB(0x4018 + (i)) /* emeralds (per-player bits per cell) */
#define emmask      DW(0x40ae)

/* 48A0 */
void initdigger(void)
{
    digv = 9;
    digkeydir = 4;
    digmdir = 4;
    digh = 7;
    digx = digh * 20 + 12;
    digy = digv * 18 + 18;
    digvisible = 1;
    deathstage = 1;
    digalive_ = 1;
    DW(0x400a) = 0;
    digwait = 0;
    digry = 0;
    digrx = 0;
    digddir = 0;
    spr_draw(0, digx, digy);
    notfiring = 1;
    emocttime = 0;
    bonusmode_ = 0;
    bonusvisible = 0;
    g_firelatch = 0;
    expsn = 0;
    rechargetime = 0;
}

/* 4926 */
void erasedigger(void)
{
    spr_erase(0);
    digvisible = 0;
}

/* 56A6: screen byte (x in dots, y in rows) */
static i16 getpix(i16 x, i16 y)
{
    u16 a = (y & 0xfe) * 0x28;
    if (y & 1)
        a += 0x2000;
    a += (x >> 1) >> 1;
    g_peekseg = 0xb800;
    return peekb(a);
}

/* 4A3E: bullet */
static void updatefire(void)
{
    i16 pix = 0, coll, m, i;
    if (notfiring) {
        if (rechargetime) {
            rechargetime--;
            return;
        }
        if (!getfirepflag())
            return;
        if (!digalive())
            return;
        rechargetime = levof10() * 3 + 60;
        notfiring = 0;
        switch (digddir) {
        case 0: firex = digx + 8; firey = digy + 4; break;
        case 4: firex = digx;     firey = digy + 4; break;
        case 2: firex = digx + 4; firey = digy;     break;
        case 6: firex = digx + 4; firey = digy + 8; break;
        }
        firedir = digddir;
        spr_draw(15, firex, firey);
        soundfire();
        return;
    }
    switch (firedir) {
    case 0:
        firex += 8;
        pix = getpix(firex, firey + 4);
        pix |= getpix(firex + 4, firey + 4);
        break;
    case 4:
        firex -= 8;
        pix = getpix(firex, firey + 4);
        pix |= getpix(firex + 4, firey + 4);
        break;
    case 2:
        firey -= 7;
        pix = getpix(firex + 4, firey) & 0xc0;
        for (i = 1; i < 7; i++)
            pix |= getpix(firex + 4, firey + i) & 0xc0;
        break;
    case 6:
        firey += 7;
        pix = getpix(firex, firey) & 3;
        for (i = 1; i < 7; i++)
            pix |= getpix(firex, firey + i) & 3;
        break;
    }
    coll = drawfire(firex, firey, 0);
    incpenalty();
    if (coll & 0x3f00)
        for (m = 0x100, i = 0; i < 6; i++, m <<= 1)
            if (coll & m) {
                killmon(i);
                scorekill();
                expsn = 1;
            }
    if (coll & 0x40fe)
        expsn = 1;
    switch (firedir) {
    case 0:
        if (firex > 296)
            expsn = 1;
        else if (pix && !coll) {
            expsn = 1;
            firex -= 8;
            drawfire(firex, firey, 0);
        }
        break;
    case 4:
        if (firex < 16)
            expsn = 1;
        else if (pix && !coll) {
            expsn = 1;
            firex += 8;
            drawfire(firex, firey, 0);
        }
        break;
    case 2:
        if (firey < 21)
            expsn = 1;
        else if (pix && !coll) {
            expsn = 1;
            firey += 7;
            drawfire(firex, firey, 0);
        }
        break;
    case 6:
        if (firey > 183)
            expsn = 1;
        else if (pix && !coll) {
            expsn = 1;
            firey -= 7;
            drawfire(firex, firey, 0);
        }
        break;
    }
}

/* 4EE3 */
void clearfire(void)
{
    if (notfiring)
        return;
    notfiring = 1;
    spr_erase(15);
    soundfireoff();
}

/* 4E66 */
static void drawexplosion(void)
{
    switch (expsn) {
    case 1:
        soundexplode();
        drawfire(firex, firey, 1);
        incpenalty();
        expsn = 2;
        break;
    case 2:
        drawfire(firex, firey, 2);
        incpenalty();
        expsn = 3;
        break;
    case 3:
        drawfire(firex, firey, 3);
        incpenalty();
        expsn = 4;
        break;
    default:
        clearfire();
        expsn = 0;
        break;
    }
}

/* 4F07: move the digger */
static void updatedigger(void)
{
    i16 dir, ox, oy, coll, push, n;
    readdir();
    dir = getdir();
    switch (dir) {
    case 0: digkeydir = 0; break;
    case 2: digkeydir = 2; break;
    case 4: digkeydir = 4; break;
    case 6: digkeydir = 6; break;
    default: digkeydir = -1; break;
    }
    if (digrx == 0 && (digkeydir == 2 || digkeydir == 6))
        digddir = digmdir = digkeydir;
    if (digry == 0 && (digkeydir == 4 || digkeydir == 0))
        digddir = digmdir = digkeydir;
    if (dir == -1)
        digmdir = -1;
    else
        digmdir = digddir;
    if ((digx == 292 && digmdir == 0) || (digx == 12 && digmdir == 4) ||
        (digy == 180 && digmdir == 6) || (digy == 18 && digmdir == 2))
        digmdir = -1;
    ox = digx;
    oy = digy;
    if (digmdir != -1)
        eatfieldat(digx, digy, digmdir);
    switch (digmdir) {
    case 0: eatright(digx, digy); digx += 4; break;
    case 4: eatleft(digx, digy);  digx -= 4; break;
    case 2: eatup(digx, digy);    digy -= 3; break;
    case 6: eatdown(digx, digy);  digy += 3; break;
    }
    if (hitemerald((digx - 12) / 20, (digy - 18) / 18, (digx - 12) % 20, (digy - 18) % 18, digmdir)) {
        scoreemerald();
        soundem();
        soundemerald(emocttime);
        emocttime = 9;
    }
    coll = drawdigger(digddir, digx, digy, notfiring && !rechargetime);
    incpenalty();
    if ((coll & 0xfe) & bagbits()) {
        /* The original's push is not initialized for up/down, but the stack value there is never 0 */
        push = 1;
        if (digmdir == 0 || digmdir == 4) {
            push = pushbags(digmdir, coll);
            digwait++;
        } else if (!pushudbags(coll))
            push = 0;
        if (!push) {
            digx = ox;
            digy = oy;
            drawdigger(digmdir, digx, digy, notfiring && !rechargetime);
            incpenalty();
            digddir = reversedir(digmdir);
        }
    }
    if ((coll & 0x3f00) && bonusmode())
        for (n = killmonsters(coll); n != 0; n--) {
            soundeatm();
            scoreeatm();
        }
    if (coll & 0x4000) {
        scorebonus();
        initbonusmode();
    }
    digh = (digx - 12) / 20;
    digrx = (digx - 12) % 20;
    digv = (digy - 18) / 18;
    digry = (digy - 18) % 18;
}

/* 5218: digger death animation */
static void diggerdie(void)
{
    i16 coll;
    switch (deathstage) {
    case 1:                                 /* crushed by a gold bag */
        if (bagy(deathbag) + 6 > digy)
            digy = bagy(deathbag) + 6;
        drawdigger(15, digx, digy, 0);
        incpenalty();
        if (getbagdir(deathbag) == -1) {
            soundddie();
            deathtime = 5;
            deathstage = 2;
            deathani = 0;
            digy -= 6;
        }
        break;
    case 2:
        if (deathtime) {
            deathtime--;
            break;
        }
        switch (deathani) {
        case 0:
            music(2);
            coll = drawdigger(14, digx, digy, 0);
            incpenalty();
            if (coll & 0x3f00)
                killmonsters(coll);
            deathani = 1;
            deathtime = 2;
            break;
        case 1:
            drawdigger(13, digx, digy, 0);
            incpenalty();
            deathtime = 2;
            deathani = 2;
            break;
        case 2:
            drawdigger(12, digx, digy, 0);
            incpenalty();
            deathani = 3;
            deathtime = 2;
            break;
        case 3:
            drawdigger(11, digx, digy, 0);
            incpenalty();
            deathani = 4;
            deathtime = 2;
            break;
        case 4:
            drawdigger(10, digx, digy, 0);
            incpenalty();
            deathstage = 4;
            deathtime = g_musicon ? 60 : 10;
            break;
        }
        break;
    case 3:                                 /* caught by a monster */
        deathstage = 5;
        deathani = 0;
        deathtime = 0;
        break;
    case 4:
        if (deathtime)
            deathtime--;
        else
            setdead(1);
        break;
    case 5:                                 /* bounce up */
        switch (deathani) {
        case 0:
            drawdigger(15, digx, digy - 3, 0);
            incpenalty();
            deathani = 1;
            soundddie();
            break;
        case 1:
            drawdigger(15, digx, digy - 5, 0);
            incpenalty();
            deathani = 2;
            break;
        case 2:
            drawdigger(15, digx, digy - 6, 0);
            incpenalty();
            deathani = 3;
            break;
        case 3:
            drawdigger(15, digx, digy - 6, 0);
            incpenalty();
            deathani = 4;
            break;
        case 4:
            drawdigger(15, digx, digy - 5, 0);
            incpenalty();
            deathani = 5;
            break;
        case 5:
            drawdigger(15, digx, digy - 3, 0);
            incpenalty();
            deathani = 6;
            break;
        case 6:
            drawdigger(15, digx, digy, 0);
            musicoff();
            incpenalty();
            deathtime = 5;
            deathani = 0;
            deathstage = 2;
            break;
        }
        break;
    }
}

/* 4939: digger (every frame) */
void dodigger(void)
{
    if (expsn)
        drawexplosion();
    else
        updatefire();
    if (digvisible) {
        if (digalive_) {
            if (digwait) {
                drawdigger(digmdir, digx, digy, notfiring && !rechargetime);
                incpenalty();
                digwait--;
            } else
                updatedigger();
        } else
            diggerdie();
    }
    if (bonusmode_ && digalive_) {
        if (bonustime) {
            bonustime--;
            if (bonusflash || bonustime < 20) {
                bonusflash--;
                if (bonustime & 1) {
                    ld_intf1();             /* the original had xor ax,ax replaced with int f1 here */
                    gfx_setintens(0);
                    soundbonus();
                } else {
                    gfx_setintens(1);
                    soundbonus();
                }
                if (bonusflash == 0) {
                    music(0);
                    soundbonusoff();
                    gfx_setintens(1);
                }
            }
        } else {
            endbonusmode();
            soundbonusoff();
            music(1);
        }
    }
    if (bonusmode_ && !digalive_) {
        endbonusmode();
        soundbonusoff();
        music(1);
    }
    if (emocttime > 0)
        emocttime--;
}

/* 5510 */
void createbonus(void)
{
    bonusvisible = 1;
    drawbonus(292, 18);
}

/* 5528 */
void initbonusmode(void)
{
    bonusmode_ = 1;
    erasebonus();
    gfx_setintens(1);
    bonustime = 250 - levof10() * 20;
    bonusflash = 20;
    eatmsc = 1;
}

/* 5562 */
void endbonusmode(void)
{
    bonusmode_ = 0;
    gfx_setintens(0);
}

/* 5575 */
void erasebonus(void)
{
    if (bonusvisible) {
        bonusvisible = 0;
        spr_erase(14);
    }
    gfx_setintens(0);
}

/* 5598: score for monsters eaten during bonus (200, 400, 800 ...) */
void scoreeatm(void)
{
    addscore(eatmsc * 200);
    eatmsc <<= 1;
}

/* 55B5 */
i16 bonusmode(void)
{
    return bonusmode_;
}

/* 55BD */
i16 reversedir(i16 d)
{
    switch (d) {
    case 0: return 4;
    case 4: return 0;
    case 2: return 6;
    case 6: return 2;
    }
    return d;
}

/* 5602: is the digger moving vertically at (h,v) or the cell above */
i16 checkdiggerunderbag(i16 h, i16 v)
{
    if (digmdir == 2 || digmdir == 6)
        if ((digx - 12) / 20 == h && ((digy - 18) / 18 == v || (digy - 18) / 18 + 1 == v))
            return 1;
    return 0;
}

i16 diggerx(void) { return digx; }     /* 5650 */
i16 diggery(void) { return digy; }     /* 5658 */
i16 digalive(void) { return digalive_; }  /* 5660 */

/* 5668 */
void killdigger(i16 stage, i16 bag)
{
    if (deathstage == 2 || deathstage == 4 || deathstage == 3)
        return;
    musicoff();
    digalive_ = 0;
    deathstage = stage;
    deathbag = bag;
}

/* 569B */
void digresetwait(void)
{
    digwait = 0;
}

/* 56E8: emerald positions (level character 'C') */
void makeemfield(void)
{
    i16 x, y;
    emmask = curplayer() == 0 ? 1 : 2;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++)
            if (getlevch(x, y, levplan()) == 'C')
                EMFIELD(y * 15 + x) |= emmask;
            else
                EMFIELD(y * 15 + x) &= ~emmask;
}

/* 5777 */
void drawemeralds(void)
{
    i16 x, y;
    emmask = curplayer() == 0 ? 1 : 2;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++)
            if (EMFIELD(y * 15 + x) & emmask)
                drawemerald(x * 20 + 12, y * 18 + 21);
}

/* 57F1: passing over an emerald.  1 if eaten */
i16 hitemerald(i16 x, i16 y, i16 rx, i16 ry, i16 dir)
{
    i16 hit = 0, r;
    switch (dir) {
    case 0:
        if (rx != 0)
            x++;
        r = rx;
        if (!(EMFIELD(y * 15 + x) & emmask))
            return 0;
        if (r == 8) { drawemerald(x * 20 + 12, y * 18 + 21); incpenalty(); }
        if (r == 12) {
            eraseemerald(x * 20 + 12, y * 18 + 21);
            incpenalty();
            hit = 1;
            EMFIELD(y * 15 + x) &= ~emmask;
        }
        break;
    case 4:
        if (!(EMFIELD(y * 15 + x) & emmask))
            return 0;
        if (rx == 16) { drawemerald(x * 20 + 12, y * 18 + 21); incpenalty(); }
        if (rx == 12) {
            eraseemerald(x * 20 + 12, y * 18 + 21);
            incpenalty();
            hit = 1;
            EMFIELD(y * 15 + x) &= ~emmask;
        }
        break;
    case 2:
        if (!(EMFIELD(y * 15 + x) & emmask))
            return 0;
        if (ry == 12) { drawemerald(x * 20 + 12, y * 18 + 21); incpenalty(); }
        if (ry == 9) {
            eraseemerald(x * 20 + 12, y * 18 + 21);
            incpenalty();
            hit = 1;
            EMFIELD(y * 15 + x) &= ~emmask;
        }
        break;
    case 6:
        if (ry != 0)
            y++;
        if (!(EMFIELD(y * 15 + x) & emmask))
            return 0;
        if (ry == 6) { drawemerald(x * 20 + 12, y * 18 + 21); incpenalty(); }
        if (ry == 9) {
            eraseemerald(x * 20 + 12, y * 18 + 21);
            incpenalty();
            hit = 1;
            EMFIELD(y * 15 + x) &= ~emmask;
        }
        break;
    }
    return hit;
}

/* 5A94: number of emeralds left */
i16 countem(void)
{
    i16 x, y, n = 0;
    for (x = 0; x < 15; x++)
        for (y = 0; y < 10; y++)
            if (EMFIELD(y * 15 + x) & emmask)
                n++;
    return n;
}

/* 5AE0: emeralds under a falling gold bag */
void killemerald(i16 x, i16 y)
{
    if (EMFIELD((y + 1) * 15 + x) & emmask) {
        EMFIELD((y + 1) * 15 + x) &= ~emmask;
        eraseemerald(x * 20 + 12, (y + 1) * 18 + 21);
    }
}
