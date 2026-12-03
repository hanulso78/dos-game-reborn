/* ============================================================================
 *  swmain.c  -  main, globals, command line (original code 025F, 86AE)
 * ========================================================================== */
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>
#include "sw.h"
#include "swcomm.h"

/* ---- globals (BSS of the original data segment, offsets in sw.h) --------------- */
OBJECTS *objsmax;
short playmode;
GAMES *currgame;
OBJECTS *targets[MAX_TARG];
short numtarg[2];
short savemode;
short titleflg;
volatile short counttick;
short gamecount;
volatile short movetick;
short gamenum;
short gmaxspeed, gminspeed;
short targrnge;
unsigned short playerkeys;
short tvalue;
short hires;
short quicktitle;
unsigned short lasttone;
short soundflg;
short statflg;
short joystick;
short ibmkeybd;
short inplay;
short displx, disprx;
short dispdx;
short dispinit;
static OBJECTS objpool[MAX_OBJS];   /* in the original, the heap area after BSS (pointed to by 0012) */
OBJECTS *objects = objpool;
OBJECTS savepl[MAX_PLYR];
OBJECTS *objbot, *objtop;
OBJECTS *objfree;
OBJECTS *deltop, *delbot;
OBJECTS topobj, botobj;
OBJECTS *compnear[MAX_PLYR];
short endsts[MAX_PLYR];
short endcount;
short player;
short currobx;
short plyrplane;
short compplane;
short goingsun;
short forcdisp;
const char *histin, *histout;
unsigned short explseed;
volatile short ctlbrk1, ctlbrk2;
short multtick;
short endstat;
short maxcrash;
short quitflg;
short savescore;
short nocrashes;
unsigned char ground[MAX_X + 16];

jmp_buf envrestart;                 /* 4B3A */

/* ---------------------------------------------------------------------------
 *  original: 025F  main - one frame every two ticks (about 0.11 s)
 * ------------------------------------------------------------------------- */
int swmain(int argc, char **argv)
{
    swinit(argc, argv);
    setjmp(envrestart);             /* swrestart() comes here when a round ends */
    sys_present();
    for (;;) {
        while (movetick < 2)
            sys_idle();
        movetick = 0;
        swmove();
        swjoy();
        swdisp();
        swjoy();
        swcollsn();
        swjoy();
        /* the original handled print screen (PrtSc) requests here - this version does not */
        swsound();
        sys_present();
    }
}

/* ---------------------------------------------------------------------------
 *  original: 86AE  "-x" style command line (fmt: letter + kind, # number * string & switch)
 *  pointers passed in: # and & are short *, * is const char **
 *  unknown letters print usage and exit.  Returns the index of the processed argument.
 * ------------------------------------------------------------------------- */
int getflags(int *argc, char ***argv, const char *fmt, ...)
{
    const char *s, *p;
    void *ptr = NULL;
    va_list ap;
    int i, k, n, type;

    for (i = 1; i < *argc; ++i) {
        s = (*argv)[i];
        if (*s != '-' || !*++s)
            break;
        do {
            for (p = fmt, n = 0; *p && *p != *s; p += 2)
                ++n;
            ++s;
            if (!*p) {
                swputs("\r\nUsage: sopwith [");
                swputs(fmt);
                swputs("]\r\n");
                sys_exit(0x80);
            }
            type = p[1];
            if (!*s && type != '&') {
                if (i + 1 < *argc)
                    s = (*argv)[++i];
            }
            va_start(ap, fmt);
            for (k = 0; k <= n; ++k)
                ptr = va_arg(ap, void *);
            va_end(ap);
            switch (type) {
            case '#':
                *(short *)ptr = (short)atoi(s);
                break;
            case '*':
                *(const char **)ptr = s;
                break;
            case '&':
                *(short *)ptr = 1;
                break;
            default:
                swputs("\r\nUnknown format ");
                swputc(type);
                swputs(".\r\n");
                break;
            }
        } while (type == '&' && *s);
    }
    return i;
}
