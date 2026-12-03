/* ============================================================================
 *  swkeys.c  -  keyboard, joystick, key recording/playback (assembly in the original, code 031A..0556,
 *               841E..86AE)
 * ----------------------------------------------------------------------------
 *  With an IBM keyboard the original hooks interrupt 9, reads port 60h directly and collects
 *  "was pressed" bits for 10 keys.  Every frame swgetinput() takes those bits.
 *  A key pressed and released before it could be taken is still reported once.
 *  With a non-IBM keyboard the ASCII character given by the BIOS is looked up in a table.
 *
 *  Recording/playback (-h file / -v file)
 *      file = random seed (word), empty word, then pairs of {gamecount, key bits} words.
 *      Written only when the key value changes (keys pressed in menus are written with gamecount 0).
 *      Pressing a real key during playback stops playback.  Giving both -v and -h
 *      continues recording after playback ends and writes everything to the new file.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include "sw.h"

volatile unsigned short kbdstate;       /* 0806 keys taken last time */
volatile unsigned short kbdlatch1;      /* 0808 keys currently down */
volatile unsigned short kbdlatch2;      /* 080A keys pressed since last time */
static unsigned short joylast;          /* 080C */
static unsigned short joycur;           /* 080E */
static unsigned short joyacc;           /* 0810 */
volatile unsigned char kbdevent;        /* 0812 keyboard interrupt while measuring the joystick */

static unsigned short histkey(unsigned short key);
static volatile int escflag;          /* [not in original] Esc was pressed */

/* [not in original] arrow keys - do the same as the original keys (original keys still work)
 *      Up = ,  nose up         Down = /  nose down
 *      Right = X  faster       Left = Z  slower
 * scan codes 48 50 4D 4B (extended keyboards send E0 first, which is not in the table, so it is skipped) */
static const unsigned char arrowcodes[4] = { 0x48, 0x50, 0x4D, 0x4B };
static const unsigned short arrowbits[4] = { K_FLAPU, K_FLAPD, K_ACCEL, K_DEACC };

static unsigned short arrowkey(unsigned char scan)
{
    int i;

    for (i = 0; i < 4; ++i)
        if (arrowcodes[i] == scan)
            return arrowbits[i];
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: 031A  keyboard interrupt (IBM keyboard) - the platform passes the scan code
 * ------------------------------------------------------------------------- */
void kbdisr(unsigned char code)
{
    unsigned short bits;
    int i;

    kbdevent = 1;
    if (code == 0x01)               /* [not in original] Esc - quit immediately */
        escflag = 1;
    if (code == 0x46)               /* Scroll Lock (Break) */
        ctlbrk1 = ctlbrk2 = 1;      /* original: int 1Bh -> 02FB records the interrupted address */
    for (i = 0; i < 10; ++i)
        if (kbdcodes[i] == (code & 0x7F))
            break;
    if (i < 10)
        bits = kbdbits[i];
    else if ((bits = arrowkey(code & 0x7F)) == 0)
        return;
    if (code & 0x80) {              /* released */
        if (kbdstate & bits)
            kbdlatch2 &= ~bits;
        kbdlatch1 &= ~bits;
    } else {
        kbdlatch1 |= bits;
        kbdlatch2 |= bits;
    }
}

/* original: 0453  from the BIOS keyboard buffer (0 if empty) */
static unsigned short biosgetkey(void)
{
    if (!sys_kbhit())
        return 0;
    return (unsigned short)sys_getkey();
}

/* ---------------------------------------------------------------------------
 *  original: 03C3  key bits (raw BIOS key value when not in a game)
 * ------------------------------------------------------------------------- */
unsigned short swgetinput(void)
{
    unsigned short key;
    int i;

    if (!inplay) {
        key = biosgetkey();
        if ((key & 0xFF) == 0x1B)   /* [not in original] Esc in a menu quits */
            swend(NULL, 0);
        return histkey(key);
    }
    if (escflag)                    /* [not in original] Esc in game (IBM keyboard) */
        swend(NULL, 0);

    if (ibmkeybd) {
        intsoff();
        key = kbdlatch2;
        kbdlatch2 = kbdlatch1;
        kbdstate = key;
        intson();
    } else {
        key = biosgetkey();
        if ((key & 0xFF) == 0x1B)   /* [not in original] Esc in game (other keyboards) */
            swend(NULL, 0);
        if (key) {                  /* original: 0439  look up in the two ASCII tables */
            for (i = 0; i < 10 && asckeys[0][i] != (key & 0xFF); ++i)
                ;
            if (i == 10)
                for (i = 0; i < 10 && asckeys[1][i] != (key & 0xFF); ++i)
                    ;
            if (i < 10)
                key = kbdbits[i];
            else if ((key & 0xFF) == 0 || (key & 0xFF) == 0xE0)
                key = arrowkey(key >> 8);   /* arrows: ASCII 0 (or E0) + scan code */
            else
                key = 0;
        }
        if (ctlbreak())
            key |= K_BREAK;
    }
    if (joystick) {
        joylast = joyacc;
        joyacc = joycur;
        key |= joylast;
    }
    return histkey(key);
}

/* name used in menus */
int swgetc(void)
{
    return swgetinput();
}

/* original: 0524  flush the BIOS keyboard buffer (nothing to do in game with an IBM keyboard) */
void flushkeys(void)
{
    if (inplay && ibmkeybd)
        return;
    while (sys_kbhit())
        sys_getkey();
}

/* ---------------------------------------------------------------------------
 *  original: 0461  joystick (main loop calls it three times per frame)
 *  axis value (PIT ticks) at or below 280h is -, at or above 780h is +.  button 1 = fire, 2 = bomb.
 * ------------------------------------------------------------------------- */
void swjoy(void)
{
    int x, y, idx = 4, b;
    unsigned short bits;

    if (!joystick)
        return;
    x = sys_joyaxis(0);
    y = sys_joyaxis(1);
    if (y <= 0x280)
        idx -= 3;
    else if (y >= 0x780)
        idx += 3;
    if (x <= 0x280)
        idx -= 1;
    else if (x >= 0x780)
        idx += 1;
    bits = joybits[idx];
    b = sys_joybuttons();           /* port 201h: 0 when pressed */
    if (!(b & 0x10))
        bits |= K_SHOT;
    if (!(b & 0x20))
        bits |= K_BOMB;
    joycur = bits;
    joyacc |= bits;
    joyacc &= ~(~bits & joylast);
}

/* ============================================================================
 *  recording / playback
 * ========================================================================== */
#define HISTMAX     (1024L * 1024L)     /* the original grabbed all remaining DOS memory */

static unsigned short *histbuf;         /* 2489 */
static long histpos;                    /* 2495/2497 (in words) */
static long histleft;                   /* 249B/249D (bytes) */
static long histcap;                    /* 248F/2491 recording continues from here after playback ends */
static unsigned short histlast;         /* 2499 */
static int histdirty;                   /* 249F */
static FILE *histfp;                    /* 2493 */

static void histfail(const char *msg)
{
    swputs(msg);
    free(histbuf);
    sys_exit(0);
}

/* original: 8629  advance one slot - 0 if no room left */
static int histadv(void)
{
    histpos += 2;
    histleft -= 4;
    return histleft != 0;
}

/* ---------------------------------------------------------------------------
 *  original: 841E  (takes explseed and replaces it with the recorded seed on playback)
 * ------------------------------------------------------------------------- */
void inithist(void)
{
    FILE *f;
    long size;

    if (!histin && !histout)
        return;
    if ((histbuf = (unsigned short *)calloc(HISTMAX / 2, 2)) == NULL) {
        swputs("Memory allocation error");
        sys_exit(0);
    }
    histpos = 0;
    if (histin) {
        if ((f = fopen(histin, "rb")) == NULL)
            histfail("Unable to open history input file");
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (size + 16 > HISTMAX)
            histfail("Insufficient memory to load history file");
        histleft = size;
        histcap = HISTMAX;
        if (fread(histbuf, 1, size, f) != (size_t)size) {
            fclose(f);
            histfail("Unable to open history input file");
        }
        fclose(f);
        explseed = histbuf[0];
        histadv();
        if (!histout)
            return;
    }
    if ((histfp = fopen(histout, "wb")) == NULL)
        histfail("Unable to open history output file");
    if (!histin) {
        histleft = HISTMAX;
        histbuf[0] = explseed;
        histbuf[1] = (unsigned short)(HISTMAX / 16);
        histadv();
    }
}

/* original: 858D */
static unsigned short histkey(unsigned short key)
{
    if (histin) {
        if (key)
            histin = NULL;          /* pressing a real key stops playback */
        else {
            if ((short)histbuf[histpos] != gamecount)
                return histlast;
            key = histlast = histbuf[histpos + 1];
            if (!histadv()) {
                histin = NULL;
                histleft = histcap - histpos * 2;
            }
            return key;
        }
    }
    if (histout && key != histlast) {
        histbuf[histpos] = (unsigned short)gamecount;
        histbuf[histpos + 1] = key;
        histdirty = 1;
        histlast = key;
        if (!histadv())
            histout = NULL;
    }
    return key;
}

/* original: 8652  write the recording to a file */
void endhist(void)
{
    if (histdirty && histfp)
        fwrite(histbuf, 2, histpos, histfp);
    if (histfp)
        fclose(histfp);
    histfp = NULL;
    free(histbuf);
    histbuf = NULL;
}
