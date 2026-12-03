/* ============================================================================
 *  swsound.c  -  PC speaker sound (original code 249A..2D52)
 * ----------------------------------------------------------------------------
 *  When several objects request sounds during a frame with setsound(type, value, object), only the one
 *  with the smallest type number (smallest value on ties) is kept.  swsound() puts it on the
 *  speaker at the end of the frame.  Pitch is the PIT channel 2 divisor (larger is lower).
 *
 *  Falling bombs and planes each grab a "sound slot" whose pitch slides a little
 *  every tick (whistle); explosions instead advance a tune (same score format as the title tune)
 *  by one note per tick and use that note.
 *
 *  The original called soundadj() from the timer interrupt (1Ch, 18.2 times per second).
 * ========================================================================== */
#include <stddef.h>
#include <ctype.h>
#include <stdlib.h>
#include "sw.h"
#include "swtext.h"

static struct tone tones[MAX_TONES];    /* 4B48 */
static struct tone *toneact;            /* 4E68 playing */
static struct tone *tonefree;           /* 4E6A */
static unsigned short soundtick;        /* 4E6C ticks since the last swsound() */
static short numexpls;                  /* 4E6E number of debris pieces making sound */

static short sndtype = 0x7FFF;          /* 09AF this frame's sound */
static short sndparm = 0x7FFF;          /* 09B1 */
static OBJECTS *sndobj;                 /* 09B3 */
static unsigned short curtone;          /* 09B5 current speaker divisor (0 = off) */
static OBJECTS *lastsobj;               /* 09B7 object whose pitch slides */
static void (*tickfunc)(void);          /* 09B9 every tick */
static unsigned short savetone;         /* 4E92 gunfire blinking */
static short rndidx;                    /* 0A2D */

/* tune progress - explosion sound and title tune each keep their own */
static short explpos, expline;          /* 4E70 4E72 */
static unsigned short expltone;         /* 4E74 */
static short expltick;                  /* 4E76 */
static short exploct;                   /* 4E78 */
static short titleplay;                 /* 4E7A */
static short titlpos, titlline;         /* 4E7C 4E7E */
static unsigned short titltone;         /* 4E80 */
static short titldur;                   /* 4E82 */
static short titloct;                   /* 4E84 */

/* playnote() inputs/outputs */
static const char *const *mustune;      /* 4E86 */
static short musline, muspos;           /* 4E88 4E8A */
static unsigned short mustone;          /* 4E8C divisor */
static short musdur;                    /* 4E8E ticks */
static short musoct;                    /* 4E90 octave multiplier (256 = default) */

static void tone(unsigned short freq);
static void adjcont(void);
static void tikshot(void);
static void explnext(void);
static void titlnext(void);
static void playnote(void);
static int  sndrand(int n);

/* ---------------------------------------------------------------------------
 *  original: 249A  sound slot list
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
 *  original: 24E6  request a sound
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
 *  original: 252D  put on the speaker at the end of the frame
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
    default:                        /* 0, 7FFF: silent */
        soundoff();
        lastsobj = NULL;
        tickfunc = NULL;
        break;
    }
    intson();
    sndparm = sndtype = 0x7FFF;
}

/* ---------------------------------------------------------------------------
 *  original: 26BD  every tick (from the timer interrupt)
 * ------------------------------------------------------------------------- */
void soundadj(void)
{
    ++soundtick;
    if (curtone && tickfunc)
        (*tickfunc)();
    if (numexpls && --expltick < 0)     /* original: 274F */
        explnext();
    if (titleplay && --titldur < 0)     /* original: 27C2 */
        titlnext();
}

/* original: 26F4  sliding pitch */
static void adjcont(void)
{
    struct tone *tn = lastsobj->ob_tone;

    /* for an object that just released its slot, the original reads data segment address 0 (0, 0) */
    if (tn)
        tone((unsigned short)(tn->tn_value + tn->tn_change * soundtick));
    else
        tone(0);
}

/* original: 2722  gunfire - on and off every tick */
static void tikshot(void)
{
    if (curtone == 0xF000)
        tone(savetone);
    else {
        savetone = curtone;
        tone(0xF000);
    }
}

/* original: 276A  next note of the explosion sound */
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

/* original: 27DD  next note of the title tune */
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
    if (!VGA_OPLMUSIC()) {          /* remaster: the speaker rests while the AdLib plays the tune */
        soundoff();
        tone(titltone);
    }
}

/* ---------------------------------------------------------------------------
 *  original: 2842  grab a falling-sound slot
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
    /* original: 28ED  move a free slot to the front of the playing list */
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
 *  original: 299E  release a slot (2945 merged in)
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
 *  original: 29E4  speaker tone (PIT channel 2)
 * ------------------------------------------------------------------------- */
static void tone(unsigned short freq)
{
    if (!soundflg || curtone == freq)
        return;
    sys_speaker(freq, !curtone);    /* 0 is 65536 (18.2Hz) - stays on while "off" */
    curtone = freq;
    lasttone = freq;
}

/* original: 2A77 */
void soundoff(void)
{
    if (curtone) {
        sys_speakeroff();
        curtone = 0;
        lasttone = 0;
    }
}

/* original: 2AAC  random number taken from a table */
static int sndrand(int n)
{
    if (rndidx >= 50)
        rndidx = 0;
    return sndrnd[rndidx++] % (unsigned)n;
}

/* ---------------------------------------------------------------------------
 *  original: 2ADF  read one note of the score
 *    chars  A..G notes, R rest, + - semitone, > < octave, . dotted, digits length (quarter note=4)
 *    / ends a note.  At the end of a line go to the next line; an empty line goes back to the start.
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
        /* original: 065A  (a*b*c) >> 16 */
        freq = (unsigned short)(((uint64_t)(unsigned short)notefreq[noteidx]
                                 * (unsigned short)musoct * (unsigned short)octave) >> 16);
    }
    /* original: 0677  1331000 / freq (32-bit / 16-bit) */
    mustone = freq ? (unsigned short)(1331000UL / freq) : 0xFFFF;
}
