/* ============================================================================
 *  swmain.c  -  본체, 전역변수, 명령행 (원래 코드 025F, 86AE)
 * ========================================================================== */
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>
#include "sw.h"
#include "swcomm.h"

/* ---- 전역변수 (원래 데이터 세그먼트의 BSS, 오프셋은 sw.h 에) ------------------ */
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
static OBJECTS objpool[MAX_OBJS];   /* 원본은 BSS 뒤 힙 자리 (0012 가 가리키는 곳) */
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
 *  원래: 025F  본체 - 틱 두 번(약 0.11 초)마다 한 프레임
 * ------------------------------------------------------------------------- */
int swmain(int argc, char **argv)
{
    swinit(argc, argv);
    setjmp(envrestart);             /* 판이 끝나면 swrestart() 가 여기로 */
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
        /* 원본은 여기서 화면 인쇄(PrtSc) 요청을 처리했다 - 이 판은 하지 않는다 */
        swsound();
        sys_present();
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 86AE  "-x" 형식 명령행 (fmt: 글자 + 종류, # 수 * 문자열 & 켜기)
 *  넘겨받는 포인터: # 과 & 는 short *, * 는 const char **
 *  모르는 글자면 쓰는 법을 알리고 끝난다.  처리한 인자 번호를 돌려준다.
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
