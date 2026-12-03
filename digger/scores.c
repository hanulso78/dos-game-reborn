/* scores.c - score, lives, high score table, initials entry  (original CS:5DE0..6A48)
 *
 * Scores are 32-bit: player 1 DS:40C6, player 2 DS:40CA.  Next bonus life DS:40CE / 40D2.
 * High score table: DS:4108 + 4*i (score), DS:4134 + 4*i (3-letter initials), i = 1..10.
 * The loader supplies the table as the text at DS:0046 and reads it back when the game ends
 * (10 entries after "s": initials 3, spaces 2, score 6 digits).
 */
#include "dig.h"
#include "game.h"

#define score1      DL(0x40c6)
#define score2      DL(0x40ca)
#define nextbs1     DL(0x40ce)
#define nextbs2     DL(0x40d2)
#define lastscore   DL(0x40c2)
#define HISC(i)     DL(0x4108 + 4 * (i))
#define HINIT(i)    (0x4134 + 4 * (i))
#define initimeout  DW(0x4160)

/* 5DE0 */
void drawscores(void)
{
    addscore(0);
}

/* 69C3: 6-digit number text -> 32-bit */
static void strtoscore(u16 s, u16 out)
{
    i32 p = 100000;
    i16 k = 0;
    DL(out) = 0;
    while (p > 0) {
        i16 d = digitval(DB(s + k));
        DL(out) += lmul(p, d);
        p /= 10;
        k++;
    }
}

/* 68E5: 32-bit -> 6-digit text (with pad, leading zeros become spaces) */
static void scoretostr(u16 buf, i32 n, i16 pad)
{
    i32 p = 100000;
    i16 started = 0, d;
    char tmp[12];                           /* a temporary slot on the stack in the original */
    strcpy_ds(buf, 0x41bd);
    while (p > 1) {
        d = (i16)(n / p);
        n = n % p;
        utoa16(tmp, d);
        if (d != 0 || started) {
            strcat_dsc(buf, tmp);
            started = 1;
        } else if (pad)
            strcat_ds(buf, 0x41de);
        p /= 10;
    }
    utoa16(tmp, (i16)n);
    strcat_dsc(buf, tmp);
}

/* 5EB1: diskette motor off (the original read and wrote scores on diskette track 39) */
static void motoroff(void)
{
    g_peekseg = 0x40;
    pokeb(0x3f, peekb(0x3f) & 0xf0);
    sys_out(0x3f2, 0x0c);
}

/* 5DED: read the high score table */
void loadscores(void)
{
    i16 i, k, p = 1;
    /* 028F: read from diskette - an empty function in the loader version */
    motoroff();
    for (i = 1; i < 11; i++) {
        for (k = 0; k < 3; k++)
            DB(HINIT(i) + k) = DB(0x46 + p++);
        p += 2;
        for (k = 0; k < 6; k++)
            DB(0x40d6 + k) = DB(0x46 + p++);
        strtoscore(0x40d6, 0x4108 + 4 * i);
    }
    if (DB(0x46) != 's')
        for (i = 0; i < 11; i++) {
            HISC(i) = 0;
            strcpy_ds(HINIT(i), 0x4162);
        }
}

/* 5EEA */
void initscores(void)
{
    score2 = 0;
    score1 = 0;
    lastscore = 0;
    nextbs2 = bonus_imm[0];        /* immediate changed by the loader to the PIC's bonus score (originally 1000) */
    nextbs1 = bonus_imm[0];
}

/* 5F2E: current player's score in color col */
void flashyscore(int col)
{
    if (curplayer() == 0)
        writelong(score1, 0, 0, 6, col);
    else if (score2 < 100000)
        writelong(score2, 236, 0, 6, col);
    else
        writelong(score2, 248, 0, 6, col);
}

/* 5FA1: add score, bonus life */
void addscore(i16 n)
{
    if (curplayer() == 0) {
        score1 += n;
        if (score1 > 999999L)
            score1 = 0;
        writelong(score1, 0, 0, 6, 1);
        if (score1 >= nextbs1) {
            if (getlives(1) < 5) {
                addlife(1);
                drawlives();
            }
            nextbs1 += bonus_imm[1];
        }
    } else {
        score2 += n;
        if (score2 > 999999L)
            score2 = 0;
        if (score2 < 100000)
            writelong(score2, 236, 0, 6, 1);
        else
            writelong(score2, 248, 0, 6, 1);
        if (score2 > nextbs2) {             /* the original also compares with > only for player 2 */
            if (getlives(2) < 5) {
                addlife(2);
                drawlives();
            }
            nextbs2 += bonus_imm[2];
        }
    }
    incpenalty();
    incpenalty();
    incpenalty();
}

/* 62D0 */
void writecurscore(void)
{
    writelong(score1, 0, 0, 6, 3);
    if (nplayers() == 2) {
        if (score2 < 100000)
            writelong(score2, 236, 0, 6, 3);
        else
            writelong(score2, 248, 0, 6, 3);
    }
}

/* 6345 */
void drawlives(void)
{
    i16 i, n;
    n = getlives(1) - 1;
    for (i = 1; i < 5; i++) {
        drawlife(n > 0 ? 0 : 2, i * 20 + 60, 0);
        n--;
    }
    if (nplayers() == 2) {
        n = getlives(2) - 1;
        for (i = 1; i < 5; i++) {
            drawlife(n > 0 ? 1 : 2, 244 - i * 20, 0);
            n--;
        }
    }
}

/* 6407 */
void drawplayers(void)
{
    if (nplayers() == 1) {
        outtext(0x4197, 220, 25, 3);
        outtext(0x419b, 192, 39, 3);
    } else {
        outtext(0x41a4, 220, 25, 3);
        outtext(0x41a8, 184, 39, 3);
    }
}

/* 646E: high score table */
void showtable(void)
{
    i16 i, col = 2;
    outtext(0x41b1, 16, 25, 3);
    for (i = 1; i < 11; i++) {
        strcpy_ds(0x40e0, 0x41bd);
        strcat_ds(0x40e0, HINIT(i));
        strcat_ds(0x40e0, 0x41be);
        scoretostr(0x40d6, HISC(i), 1);
        strcat_ds(0x40e0, 0x40d6);
        outtext(0x40e0, 16, i * 13 + 31, col);
        col = 1;
    }
}

/* 6521: write the high score table (DS:0046) */
static void savescores(void)
{
    i16 i;
    strcpy_ds(0x46, 0x41c1);
    for (i = 1; i < 11; i++) {
        strcpy_ds(0x40e0, 0x41bd);
        strcat_ds(0x40e0, HINIT(i));
        strcat_ds(0x40e0, 0x41be);
        scoretostr(0x40d6, HISC(i), 1);
        strcat_ds(0x40e0, 0x40d6);
        strcat_ds(0x46, 0x40e0);
    }
    /* 02B8: write to diskette - an empty function in the loader version */
    motoroff();
}

/* 66E1: wait while alternating the palette */
void flashywait(i16 n)
{
    i16 i;
    sys_point('i');
    gfx_setretrace(0);
    for (i = 0; i < n; i++) {
        gfx_setpal(1);
        sys_delay_loop(0x13);
        gfx_setpal(0);
        sys_delay_loop(0x13);
    }
}

/* 674D: wait for one initial letter (scan code, 0 if none for a long time) */
static i16 getinitial(i16 x, i16 y)
{
    i16 i, j;
    g_scancode = 0;
    outchar('_', x, y, 3);
    for (j = 0; j < 50; j++) {
        for (i = 0; i < 40; i++) {
            if (!(g_scancode & 0x80) && g_scancode != 0)
                return g_scancode;
            flashywait(15);
        }
        for (i = 0; i < 40; i++) {
            if (!(g_scancode & 0x80) && g_scancode != 0) {
                outchar('_', x, y, 3);
                return g_scancode;
            }
            flashywait(15);
        }
    }
    initimeout = 1;
    return 0;
}

/* 65B5 */
static void getinitials(void)
{
    i16 i, k;
    outtext(0x41c3, 100, 70, 3);
    outtext(0x41ce, 100, 90, 3);
    outtext(0x41d8, 128, 130, 3);
    strcpy_ds(HINIT(0), 0x4162);
    soundoff_();
    sound_setfreq(0x28);
    sound_restoretimer();
    i = 0;
    initimeout = 0;
    while (i < 3) {
        k = 0;
        while (k == 0 && initimeout == 0) {
            k = getinitial(i * 24 + 128, 130);
            if (i != 0 && k == 0x0e)
                i--;
            k = scan2ascii(k);
        }
        if (k != 0) {
            outchar(k, i * 24 + 128, 130, 3);
            DB(HINIT(0) + i) = k;
        }
        i++;
    }
    g_scancode = 0;
    for (k = 0; k < 20; k++)
        flashywait(15);
    sound_settimer();
    gfx_cls(0);
    gfx_setpal(0);
    gfx_setintens(0);
    gfx_setretrace(1);
}

/* 6807: insert a new score into the table */
static void shufflehigh(void)
{
    i16 i, j;
    for (j = 10; j > 1; j--)
        if (lastscore < HISC(j - 1))
            break;
    for (i = 10; i > j; i--) {
        HISC(i) = HISC(i - 1);
        strcpy_ds(HINIT(i), HINIT(i - 1));
    }
    HISC(j) = lastscore;
    strcpy_ds(HINIT(j), HINIT(0));
}

/* 610B: game over */
void endofgame(void)
{
    addscore(0);
    if (curplayer() == 0)
        lastscore = score1;
    else
        lastscore = score2;
    if (lastscore > HISC(10)) {
        gfx_cls(0);
        writecurscore();
        strcpy_ds(0x4fee, 0x4166);
        if (curplayer() == 0)
            strcat_ds(0x4fee, 0x416e);
        else
            strcat_ds(0x4fee, 0x4170);
        outtext(0x4fee, 108, 0, 2);
        outtext(0x4172, 64, 40, 2);
        getinitials();
        shufflehigh();
        savescores();
    } else {
        cleartop();
        outtext(0x4183, 104, 0, 3);
        soundoff_();
        sound_setfreq(0x28);
        sound_restoretimer();
        /* the original's "GAME OVER" flashing loop was nopped out by the loader */
        sound_settimer();
        outtext(0x418d, 104, 0, 3);
        gfx_setretrace(1);
    }
}

/* 689F..68D7: score */
void scorekill(void)    { addscore(250); }
void scoreemerald(void) { addscore(25); }
void scoreoctave(void)  { addscore(250); }
void scoregold(void)    { addscore(500); }
void scorebonus(void)   { addscore(1000); }
