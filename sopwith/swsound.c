/* ============================================================================
 *  swsound.c  -  PC 스피커 소리 (원래 코드 249A..2D52)
 * ----------------------------------------------------------------------------
 *  한 프레임 동안 여러 객체가 setsound(종류, 값, 객체) 로 소리를 청하면 종류 번호가
 *  가장 작은 것(같으면 값이 작은 것) 하나만 남는다.  swsound() 가 프레임 끝에
 *  그것을 스피커에 건다.  음 높이는 PIT 채널 2 의 나눗수다 (클수록 낮다).
 *
 *  떨어지는 폭탄과 비행기는 "소리 슬롯" 을 하나씩 잡아 틱마다 음이 조금씩
 *  미끄러지고(휘파람), 폭발은 슬롯 대신 곡(타이틀 곡과 같은 악보)을 틱마다
 *  한 음씩 넘기며 그 음을 쓴다.
 *
 *  원본은 타이머 인터럽트(1Ch, 초당 18.2번)에서 soundadj() 를 불렀다.
 * ========================================================================== */
#include <stddef.h>
#include <ctype.h>
#include <stdlib.h>
#include "sw.h"
#include "swtext.h"

static struct tone tones[MAX_TONES];    /* 4B48 */
static struct tone *toneact;            /* 4E68 울리는 중 */
static struct tone *tonefree;           /* 4E6A */
static unsigned short soundtick;        /* 4E6C 지난 swsound() 뒤의 틱 */
static short numexpls;                  /* 4E6E 소리 나는 파편 수 */

static short sndtype = 0x7FFF;          /* 09AF 이번 프레임 소리 */
static short sndparm = 0x7FFF;          /* 09B1 */
static OBJECTS *sndobj;                 /* 09B3 */
static unsigned short curtone;          /* 09B5 지금 스피커 나눗수 (0 = 꺼짐) */
static OBJECTS *lastsobj;               /* 09B7 음이 미끄러지는 객체 */
static void (*tickfunc)(void);          /* 09B9 틱마다 */
static unsigned short savetone;         /* 4E92 총소리 깜빡이기 */
static short rndidx;                    /* 0A2D */

/* 곡 진행 - 폭발 소리와 타이틀 곡이 따로 가진다 */
static short explpos, expline;          /* 4E70 4E72 */
static unsigned short expltone;         /* 4E74 */
static short expltick;                  /* 4E76 */
static short exploct;                   /* 4E78 */
static short titleplay;                 /* 4E7A */
static short titlpos, titlline;         /* 4E7C 4E7E */
static unsigned short titltone;         /* 4E80 */
static short titldur;                   /* 4E82 */
static short titloct;                   /* 4E84 */

/* playnote() 의 입출력 */
static const char *const *mustune;      /* 4E86 */
static short musline, muspos;           /* 4E88 4E8A */
static unsigned short mustone;          /* 4E8C 나눗수 */
static short musdur;                    /* 4E8E 틱 */
static short musoct;                    /* 4E90 옥타브 배율 (256 = 기본) */

static void tone(unsigned short freq);
static void adjcont(void);
static void tikshot(void);
static void explnext(void);
static void titlnext(void);
static void playnote(void);
static int  sndrand(int n);

/* ---------------------------------------------------------------------------
 *  원래: 249A  소리 슬롯 목록
 * ------------------------------------------------------------------------- */
void initsndt(void)
{
    struct tone *tn = tones;
    int i;

    for (i = 0; i < MAX_TONES - 1; ++i, ++tn)
        tn->tn_next = tn + 1;
    tn->tn_next = NULL;
    toneact = NULL;
    tonefree = tones;
}

/* ---------------------------------------------------------------------------
 *  원래: 24E6  소리 청하기
 * ------------------------------------------------------------------------- */
void setsound(int type, int parm, OBJECTS *ob)
{
    if (type < sndtype) {
        sndtype = type;
        sndparm = parm;
        sndobj = ob;
    } else if (type == sndtype && parm < sndparm) {
        sndparm = parm;
        sndobj = ob;
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 252D  프레임 끝에 스피커에 건다
 * ------------------------------------------------------------------------- */
void swsound(void)
{
    struct tone *tn;

    intsoff();
    for (tn = toneact; tn; tn = tn->tn_next)
        tn->tn_value += (unsigned short)(tn->tn_change * soundtick);
    soundtick = 0;
    titleplay = 0;

    switch (sndtype) {
    case S_PLANE:
        if (!sndparm)
            tone(0xF000);
        else
            tone((unsigned short)(sndparm * 0x1000 + 0xD000));
        lastsobj = NULL;
        tickfunc = NULL;
        break;
    case S_BOMB:
    case S_FALLING:
        if (sndobj != lastsobj) {
            tickfunc = adjcont;
            lastsobj = sndobj;
            adjcont();
        }
        break;
    case S_HIT:
        tone(sndrand(2) ? 0x9000 : 0xF000);
        lastsobj = NULL;
        tickfunc = NULL;
        break;
    case S_EXPLOSION:
        tone(expltone);
        tickfunc = NULL;
        lastsobj = NULL;
        break;
    case S_SHOT:
        tone(0x1000);
        tickfunc = tikshot;
        lastsobj = NULL;
        break;
    case S_TITLE:
        titlline = titlpos = 0;
        titlnext();
        tickfunc = NULL;
        lastsobj = NULL;
        titleplay = 1;
        break;
    default:                        /* 0, 7FFF: 조용 */
        soundoff();
        lastsobj = NULL;
        tickfunc = NULL;
        break;
    }
    intson();
    sndparm = sndtype = 0x7FFF;
}

/* ---------------------------------------------------------------------------
 *  원래: 26BD  틱마다 (타이머 인터럽트에서)
 * ------------------------------------------------------------------------- */
void soundadj(void)
{
    ++soundtick;
    if (curtone && tickfunc)
        (*tickfunc)();
    if (numexpls && --expltick < 0)     /* 원래: 274F */
        explnext();
    if (titleplay && --titldur < 0)     /* 원래: 27C2 */
        titlnext();
}

/* 원래: 26F4  미끄러지는 음 */
static void adjcont(void)
{
    struct tone *tn = lastsobj->ob_tone;

    /* 슬롯을 방금 놓은 객체면 원본은 데이터 세그먼트 0 번지(0, 0)를 읽는다 */
    if (tn)
        tone((unsigned short)(tn->tn_value + tn->tn_change * soundtick));
    else
        tone(0);
}

/* 원래: 2722  총소리 - 틱마다 켰다 껐다 */
static void tikshot(void)
{
    if (curtone == 0xF000)
        tone(savetone);
    else {
        savetone = curtone;
        tone(0xF000);
    }
}

/* 원래: 276A  폭발 소리의 다음 음 */
static void explnext(void)
{
    musline = expline;
    muspos = explpos;
    mustune = tunes;
    musoct = exploct;
    playnote();
    expline = musline;
    explpos = muspos;
    expltone = mustone;
    intsoff();
    expltick += musdur;
    intson();
    exploct = musoct;
}

/* 원래: 27DD  타이틀 곡의 다음 음 */
static void titlnext(void)
{
    musline = titlline;
    muspos = titlpos;
    mustune = tunes;
    musoct = titloct;
    playnote();
    titlline = musline;
    titlpos = muspos;
    titltone = mustone;
    intsoff();
    titldur += musdur;
    intson();
    titloct = musoct;
    if (!VGA_OPLMUSIC()) {          /* 개선판: 애드립이 곡을 울리면 스피커는 쉰다 */
        soundoff();
        tone(titltone);
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 2842  떨어지는 소리 슬롯 잡기
 * ------------------------------------------------------------------------- */
void initsound(OBJECTS *ob, int type)
{
    struct tone *tn;

    if (ob->ob_tone)
        return;
    if (ob->ob_type == EXPLOSION) {
        intsoff();
        if (++numexpls == 1) {
            expline = explpos = 0;
            explnext();
        }
        ob->ob_tone = TONE_EXPL;
        intson();
        return;
    }
    /* 원래: 28ED  빈 슬롯을 울리는 목록 앞으로 */
    if (!tonefree)
        return;
    tn = tonefree;
    tonefree = tn->tn_next;
    tn->tn_next = toneact;
    tn->tn_prev = NULL;
    if (toneact)
        toneact->tn_prev = tn;
    toneact = tn;

    intsoff();
    switch (type) {
    case S_BOMB:
        tn->tn_value = 0x300;
        tn->tn_change = 8;
        break;
    case S_FALLING:
        tn->tn_value = 0x1200;
        tn->tn_change = -8;
        break;
    }
    ob->ob_tone = tn;
    intson();
}

/* ---------------------------------------------------------------------------
 *  원래: 299E  슬롯 놓기 (2945 를 안에 합쳤다)
 * ------------------------------------------------------------------------- */
void stopsound(OBJECTS *ob)
{
    struct tone *tn = ob->ob_tone;

    if (!tn)
        return;
    intsoff();
    if (ob->ob_type == EXPLOSION)
        --numexpls;
    else {
        if (tn->tn_prev)
            tn->tn_prev->tn_next = tn->tn_next;
        else
            toneact = tn->tn_next;
        if (tn->tn_next)
            tn->tn_next->tn_prev = tn->tn_prev;
        tn->tn_next = tonefree;
        tonefree = tn;
    }
    ob->ob_tone = NULL;
    intson();
}

/* ---------------------------------------------------------------------------
 *  원래: 29E4  스피커 음 (PIT 채널 2)
 * ------------------------------------------------------------------------- */
static void tone(unsigned short freq)
{
    if (!soundflg || curtone == freq)
        return;
    sys_speaker(freq, !curtone);    /* 0 은 65536 (18.2Hz) - 켜진 채 "꺼짐" 으로 남는다 */
    curtone = freq;
    lasttone = freq;
}

/* 원래: 2A77 */
void soundoff(void)
{
    if (curtone) {
        sys_speakeroff();
        curtone = 0;
        lasttone = 0;
    }
}

/* 원래: 2AAC  표에서 꺼내는 난수 */
static int sndrand(int n)
{
    if (rndidx >= 50)
        rndidx = 0;
    return sndrnd[rndidx++] % (unsigned)n;
}

/* ---------------------------------------------------------------------------
 *  원래: 2ADF  악보 한 음 읽기
 *    글자  A..G 음, R 쉼표, + - 반음, > < 옥타브, . 점음표, 숫자 길이(4분음표=4)
 *    / 로 한 음이 끝난다.  줄이 끝나면 다음 줄, 빈 줄이면 처음으로.
 * ------------------------------------------------------------------------- */
static void playnote(void)
{
    static char digits[5];          /* 4EA0 */
    int first = 1, ndigits = 0, adj = 0, dotted = 2, noteidx = 0, c;
    unsigned int octave = 0x100;
    char notech = 0;
    unsigned short freq;

    for (;;) {
        if (!musline && !muspos)
            musoct = 0x100;
        c = toupper((unsigned char)mustune[musline][muspos++]);
        if (!c) {
            ++musline;
            muspos = 0;
            if (!mustune[musline][0])
                musline = 0;
            if (first)
                continue;
            break;
        }
        first = 0;
        if (c == '/')
            break;
        if (isalpha(c)) {
            if (c <= 'G')
                noteidx = noteofs[c - 'A'];
            notech = c;
            continue;
        }
        switch (c) {
        case '>':
            musoct <<= 1;
            break;
        case '<':
            musoct >>= 1;
            break;
        case '+':
            ++adj;
            break;
        case '-':
            --adj;
            break;
        case '.':
            dotted = 3;
            break;
        default:
            if (isdigit(c) && ndigits < 4)
                digits[ndigits++] = c;
            break;
        }
    }
    digits[ndigits] = 0;
    musdur = atoi(digits);
    if (musdur <= 0)
        musdur = 4;
    musdur = ((dotted * 1440) / (musdur * 60)) >> 1;

    if (notech == 'R')
        freq = 32000;
    else {
        noteidx += adj;
        while (noteidx < 0) {
            noteidx += 12;
            octave >>= 1;
        }
        while (noteidx >= 12) {
            noteidx -= 12;
            octave <<= 1;
        }
        /* 원래: 065A  (a*b*c) >> 16 */
        freq = (unsigned short)(((uint64_t)(unsigned short)notefreq[noteidx]
                                 * (unsigned short)musoct * (unsigned short)octave) >> 16);
    }
    /* 원래: 0677  1331000 / freq (32비트 / 16비트) */
    mustone = freq ? (unsigned short)(1331000UL / freq) : 0xFFFF;
}
