/* ============================================================================
 *  sys_dos.c  -  도스(djgpp) 플랫폼: 원본이 하드웨어를 만지던 곳
 * ----------------------------------------------------------------------------
 *  틱      원본은 인터럽트 1Ch(초당 18.2번)에 걸었다.  보호 모드에서 인터럽트
 *          8 에 이어 걸어(chain) 같은 빠르기로 swtick() 을 부른다.
 *          PIT 채널 0 은 원판은 BIOS 그대로(모드 3), 개선판은 uclock() 이 모드 2 로
 *          바꾼다 - 조이스틱 재기가 그 값을 쓴다 (sys_joyaxis).
 *  자판    IBM 자판이면 원본처럼 인터럽트 9 를 가로채 포트 60h 를 읽는다.
 *          아니면 BIOS 자판(int 16h)을 쓴다.  Ctrl-Break 는 SIGINT 로 받는다.
 *  화면    원본의 CGA 320x200 4색 메모리(cgascreen[])를 VGA 모드 13h 로 풀어
 *          보여 준다.  색은 BIOS 모드 4 의 기본 팔레트 1 (밝은 청록/자홍/흰색).
 *          -w (640x200 흑백, 모드 6)도 같은 화면으로 보인다.
 *  스피커  PIT 채널 2 와 포트 61h 를 그대로.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <bios.h>
#include <crt0.h>
#include <dos.h>
#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <sys/exceptn.h>
#include <sys/movedata.h>
#include <time.h>

#include "sw.h"
#ifdef SWVGA
#include "swvga.h"
#endif

/* 인터럽트 처리기가 건드리는 메모리를 스왑되지 않게 전부 잠근다 */
int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

static _go32_dpmi_seginfo old_int8, new_int8, old_int9, new_int9;
static int timer_on, kbd_on, graphmode;
static unsigned char font[256 * 8];
#ifndef SWVGA
static unsigned char frame[64000];
static unsigned char shown[0x4000];     /* 마지막으로 보여 준 CGA 메모리 */
#endif
static int shown_valid;

/* ---- 인터럽트 막기 (원래: 5743 5745) --------------------------------------- */
void intsoff(void)
{
    disable();
}

void intson(void)
{
    enable();
}

/* ---- 틱 ------------------------------------------------------------------- */
static void timer_isr(void)
{
    swtick();
}

void sys_starttimer(void)
{
    if (timer_on)
        return;
    _go32_dpmi_get_protected_mode_interrupt_vector(8, &old_int8);
    new_int8.pm_offset = (unsigned long)timer_isr;
    new_int8.pm_selector = _go32_my_cs();
    _go32_dpmi_chain_protected_mode_interrupt_vector(8, &new_int8);
    timer_on = 1;
#ifdef SWVGA
    (void)uclock();                     /* PIT 채널 0 을 모드 2 로 (그림 시각, 음악 시계) */
#endif
}

/* ---- 자판 ------------------------------------------------------------------ */
static void keyboard_isr(void)
{
    unsigned char code = inportb(0x60), v = inportb(0x61);

    outportb(0x61, v | 0x80);           /* XT 자판 확인 */
    outportb(0x61, v);
    kbdisr(code);
    outportb(0x20, 0x20);
}

void sys_hookkbd(void)
{
    if (kbd_on || !ibmkeybd)
        return;
    _go32_dpmi_get_protected_mode_interrupt_vector(9, &old_int9);
    new_int9.pm_offset = (unsigned long)keyboard_isr;
    new_int9.pm_selector = _go32_my_cs();
    _go32_dpmi_allocate_iret_wrapper(&new_int9);
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &new_int9);
    kbd_on = 1;
}

void sys_restoreints(void)
{
    if (kbd_on) {
        _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_int9);
        _go32_dpmi_free_iret_wrapper(&new_int9);
        kbd_on = 0;
    }
    if (timer_on) {
        _go32_dpmi_set_protected_mode_interrupt_vector(8, &old_int8);
        timer_on = 0;
    }
}

static void onbreak(int sig)
{
    (void)sig;
    ctlbrk1 = ctlbrk2 = 1;
    signal(SIGINT, onbreak);
}

/* ---- 화면 ------------------------------------------------------------------ */
static void setpalette(void)
{
#ifdef SWVGA
    static int ready;
    int i;

    if (!ready) {
        vga_init();
        ready = 1;
    }
    outportb(0x3C8, 0);
    for (i = 0; i < 256; ++i) {
        outportb(0x3C9, vpal[i][0]);
        outportb(0x3C9, vpal[i][1]);
        outportb(0x3C9, vpal[i][2]);
    }
#else
    static const unsigned char pal[4][3] = {
        {0x00, 0x00, 0x00}, {0x15, 0x3F, 0x3F}, {0x3F, 0x15, 0x3F}, {0x3F, 0x3F, 0x3F},
    };
    int i;

    outportb(0x3C8, 0);
    for (i = 0; i < 4; ++i) {
        outportb(0x3C9, pal[i][0]);
        outportb(0x3C9, pal[i][1]);
        outportb(0x3C9, pal[i][2]);
    }
#endif
}

void sys_videomode(int mode)
{
    union REGS r;

    if (mode == 4 || mode == 6) {
        r.x.ax = 0x0013;
        int86(0x10, &r, &r);
        setpalette();
        graphmode = 1;
        biosreset();
        shown_valid = 0;
    } else {
        r.x.ax = (unsigned short)(mode & 0xFF);
        int86(0x10, &r, &r);
        graphmode = 0;
    }
}

int sys_getvideomode(void)
{
    union REGS r;

    r.x.ax = 0x0F00;
    int86(0x10, &r, &r);
    return r.h.al;
}

int sys_graphmode(void)
{
    return graphmode;
}

void sys_textputc(int c)
{
    union REGS r;

    r.h.ah = 0x0E;
    r.h.al = (unsigned char)c;
    r.x.bx = 0x0007;
    int86(0x10, &r, &r);
}

const unsigned char *sys_font8x8(void)
{
    return font;
}

#ifndef SWVGA
/* 수직 귀선이 시작될 때까지 */
static void waitretrace(void)
{
    long n = 0;

    while ((inportb(0x3DA) & 8) && ++n < 200000L)
        ;
    n = 0;
    while (!(inportb(0x3DA) & 8) && ++n < 200000L)
        ;
}
#endif

#ifdef SW_TEST
/* ---------------------------------------------------------------------------
 *  시험판 (-DSW_TEST, SOPWTST.EXE / SOPVTST.EXE): SOPTEST.TXT 의 줄대로
 *      <프레임> shot <이름>    화면을 <이름>.BMP 로
 *      <프레임> quit           끝 (걸린 시간을 SOPLOG.TXT 에)
 *  프레임 = sys_present 를 부른 횟수 (판 준비 직후 한 번 + 매 프레임)
 *  키는 -v 기록으로 넣는다.
 * ------------------------------------------------------------------------- */
static FILE *test_file;
static long test_frame, test_next = -1;
static char test_cmd[16], test_arg[64];
static uclock_t test_start;
#ifdef SWVGA
static long test_renders;               /* 개선판: 그린 장 수 */
static double test_cost;
static long rendercost = 8000;          /* 개선판: 한 장 그리는 데 드는 시간 (PIT 단위) */
#endif

static void savebmp(const char *name, const unsigned char *pixels, const unsigned char (*pal)[3], int n)
{
    unsigned char h[54 + 1024];
    char fn[80];
    FILE *f;
    int y, i, hs = 54 + n * 4;

    snprintf(fn, sizeof fn, "%s.bmp", name);
    if ((f = fopen(fn, "wb")) == NULL)
        return;
    memset(h, 0, sizeof h);
    h[0] = 'B'; h[1] = 'M';
    *(unsigned *)(h + 2) = hs + 64000;
    *(unsigned *)(h + 10) = hs;
    *(unsigned *)(h + 14) = 40;
    *(int *)(h + 18) = 320;
    *(int *)(h + 22) = 200;
    *(unsigned short *)(h + 26) = 1;
    *(unsigned short *)(h + 28) = 8;
    *(unsigned *)(h + 34) = 64000;
    *(unsigned *)(h + 46) = n;
    for (i = 0; i < n; ++i) {
        h[54 + i * 4] = (unsigned char)(pal[i][2] * 255 / 63);
        h[55 + i * 4] = (unsigned char)(pal[i][1] * 255 / 63);
        h[56 + i * 4] = (unsigned char)(pal[i][0] * 255 / 63);
    }
    fwrite(h, 1, hs, f);
    for (y = 199; y >= 0; --y)
        fwrite(pixels + y * 320, 1, 320, f);
    fclose(f);
}

static void test_poll(void)
{
#ifndef SWVGA
    static const unsigned char cgapal[4][3] = {
        {0x00, 0x00, 0x00}, {0x15, 0x3F, 0x3F}, {0x3F, 0x15, 0x3F}, {0x3F, 0x3F, 0x3F},
    };
#endif
    char line[128];

    ++test_frame;
    if (!test_file) {
        if ((test_file = fopen("soptest.txt", "r")) == NULL)
            return;
        test_start = uclock();
    }
    for (;;) {
        if (test_next < 0) {
            if (!fgets(line, sizeof line, test_file))
                return;
            test_arg[0] = 0;
            if (sscanf(line, "%ld %15s %63s", &test_next, test_cmd, test_arg) < 2) {
                test_next = -1;
                continue;
            }
        }
        if (test_frame < test_next)
            return;
        test_next = -1;
        if (!strcmp(test_cmd, "shot")) {
#ifdef SWVGA
            vga_render(0.5);
            savebmp(test_arg, vbuf, (const unsigned char (*)[3])vpal, 256);
#else
            savebmp(test_arg, frame, cgapal, 4);
#endif
        } else if (!strcmp(test_cmd, "quit")) {
            FILE *lg = fopen("soplog.txt", "w");
            if (lg) {
                fprintf(lg, "%ld frames in %.2f s\n", test_frame,
                        (double)(uclock() - test_start) / UCLOCKS_PER_SEC);
#ifdef SWVGA
                {
                    extern long music_writes;
                    int music_status(int *which), which, f = music_status(&which);
                    fprintf(lg, "adlib %d, song %d, %ld writes\n", f, which, music_writes);
                    fprintf(lg, "%ld renders (%.1f per frame), %.1f ms each, cost %.1f ms\n",
                            test_renders, (double)test_renders / test_frame,
                            test_renders ? test_cost / test_renders * 1000 / UCLOCKS_PER_SEC : 0,
                            rendercost * 1000.0 / UCLOCKS_PER_SEC);
                }
#endif
                fclose(lg);
            }
            sys_exit(0);
        }
    }
}
#endif

#ifdef SWVGA
/* ---------------------------------------------------------------------------
 *  개선판: 게임 한 프레임이 끝나면 상태를 적어 두고(sys_present), 틱을 기다리는
 *  동안 수직 귀선마다 한 장씩 그린다(sys_idle).  지난 프레임과 이번 프레임
 *  사이를 어디쯤 그릴지는 PIT 카운터로 잰 프레임 안의 시각으로 정한다.
 *
 *  느린 기계(486 등): 한 장 그리는 시간(rendercost, 귀선 기다림 빼고)을 재어
 *  두고, 다음 게임 프레임(틱 두 번째)까지 그만큼 남지 않았으면 그리지 않는다.
 *  그래서 그림이 게임 프레임을 늦추지 않는다 - 느린 기계는 장 수만 줄고
 *  게임 빠르기는 원판 그대로다.  다만 게임 프레임마다 한 장은 꼭 그린다.
 *  그리는 데 틱 반 넘게 걸리면 귀선도 안 기다린다.
 *  PIT 채널 0 은 uclock() 이 모드 2(카운터가 65536 에서 0 으로 한 번)로 둔다.
 * ------------------------------------------------------------------------- */
#define TICKLEN 65536L                  /* 틱 하나 (PIT 단위, 1193182/초) */
#ifndef SW_TEST
static long rendercost = 8000;          /* 한 장 그리는 데 드는 시간 (PIT 단위, 귀선 기다림 빼고) */
#endif

/* 다음 게임 프레임까지 남은 시간 (PIT 단위) */
static long timeleft(void)
{
    unsigned c;
    int t;

    do {
        t = movetick;
        c = sys_readpit();
    } while (t != movetick);
    if (t >= 2)
        return 0;
    return (1 - t) * TICKLEN + (c ? c : TICKLEN);
}

/* 수직 귀선이 시작될 때까지 - 그동안 게임 프레임 때가 되면 그만 */
static void waitretrace_due(void)
{
    long n = 0;

    while ((inportb(0x3DA) & 8) && movetick < 2 && ++n < 200000L)
        ;
    n = 0;
    while (!(inportb(0x3DA) & 8) && movetick < 2 && ++n < 200000L)
        ;
}

static int drawn;                       /* 이번 게임 프레임에 한 장이라도 그렸나 */

void sys_present(void)
{
    vga_capture();
    drawn = 0;
#ifdef SW_TEST
    test_poll();
#endif
}

void sys_idle(void)
{
    uclock_t t0;
    long cost;

    if (graphmode && (!drawn || timeleft() > rendercost)) {
        if (rendercost < TICKLEN / 2)   /* 그리는 데 틱 반 넘게 걸리는 기계는 귀선을 안 기다린다 */
            waitretrace_due();
        /* 한 장도 못 그렸으면 늦더라도 한 장은 (그림이 한 게임 프레임보다 오래 걸리는 기계) */
        if (!drawn || timeleft() > rendercost) {
            t0 = uclock();
            vga_render(1.0 - (double)timeleft() / (2 * TICKLEN));
            dosmemput(vbuf, sizeof vbuf, 0xA0000);
            cost = (long)(uclock() - t0);
            if (cost > rendercost)      /* 늘 때는 곧바로, 줄 때는 천천히 */
                rendercost = cost;
            else
                rendercost -= (rendercost - cost) / 16;
            drawn = 1;
#ifdef SW_TEST
            ++test_renders;
            test_cost += cost;
#endif
        }
    }
    music_poll();
    __dpmi_yield();
}

/* 메뉴에서 키를 기다리는 동안 - 귀선마다 타이틀을 그린다 */
static void menuservice(void)
{
    static int was;
    int now = inportb(0x3DA) & 8;

    if (graphmode && now && !was) {
        vga_render(0);
        dosmemput(vbuf, sizeof vbuf, 0xA0000);
    }
    was = now;
    music_poll();
}
#else
/* CGA 메모리를 한 점 한 바이트로 풀어 A0000 에 (바뀌었을 때만) */
static void present(void)
{
    const unsigned char *src;
    unsigned char *d = frame, b;
    int y, x;

    if (!graphmode)
        return;
    if (shown_valid && !memcmp(shown, cgascreen, sizeof shown))
        return;
    memcpy(shown, cgascreen, sizeof shown);
    shown_valid = 1;
    for (y = 0; y < 200; ++y) {
        src = cgascreen + ((y & 1) ? 0x2000 : 0) + (y >> 1) * 80;
        for (x = 0; x < 80; ++x) {
            b = *src++;
            d[0] = b >> 6;
            d[1] = (b >> 4) & 3;
            d[2] = (b >> 2) & 3;
            d[3] = b & 3;
            d += 4;
        }
    }
    waitretrace();
    dosmemput(frame, sizeof frame, 0xA0000);
}

/* 주 루프: 한 프레임을 다 그렸다 */
void sys_present(void)
{
    present();
#ifdef SW_TEST
    test_poll();
#endif
}

/* 틱을 기다리는 동안 - 바뀐 화면이 있으면 보여 주고 CPU 를 양보한다 */
void sys_idle(void)
{
    present();
    __dpmi_yield();
}

static void menuservice(void)
{
    static int n;

    if (!(++n & 63))
        present();
}
#endif

/* ---- BIOS 자판 ------------------------------------------------------------- */
int sys_kbhit(void)
{
    menuservice();                      /* 메뉴에서 기다리는 동안에도 화면을 */
    return bioskey(1) != 0;
}

int sys_getkey(void)
{
    return bioskey(0);
}

/* ---- 스피커 (원래: 29E4 2A77) ------------------------------------------------ */
void sys_speaker(unsigned short divisor, int start)
{
    if (start)
        outportb(0x43, 0xB6);
    outportb(0x42, divisor & 0xFF);
    outportb(0x42, divisor >> 8);
    if (start)
        outportb(0x61, inportb(0x61) | 3);
}

void sys_speakeroff(void)
{
    outportb(0x61, inportb(0x61) & 0xFC);
}

/* ---- PIT, 조이스틱 (원래: 3253, 04D3) ---------------------------------------- */
unsigned short sys_readpit(void)
{
    unsigned lo, hi;

    outportb(0x43, 0);
    lo = inportb(0x40);
    hi = inportb(0x40);
    return (unsigned short)(lo | (hi << 8));
}

int sys_joyaxis(int axis)
{
    unsigned char bit = (unsigned char)(1 << axis);
    unsigned short start, end;
    long n = 0;

    disable();
    if (inportb(0x201) & bit) {
        enable();
        return 0xA00;
    }
    kbdevent = 0;
    start = sys_readpit();
    outportb(0x201, 0);
    while ((inportb(0x201) & bit) && ++n < 100000L)     /* 원본은 끝없이 기다렸다 */
        ;
    end = sys_readpit();
    enable();
    if (kbdevent)
        return 0x280;
#ifdef SWVGA
    /* 개선판은 음악 시계(uclock)가 PIT 를 모드 2 로 바꿔서 카운터가 반만 내려간다 */
    return (unsigned short)((unsigned short)(start - end) * 2);
#else
    return (unsigned short)(start - end);
#endif
}

int sys_joybuttons(void)
{
    return inportb(0x201);
}

void sys_exit(int code)
{
#ifdef SWVGA
    music_off();
#endif
    sys_restoreints();
    sys_speakeroff();
    if (graphmode)
        sys_videomode(3);
    exit(code);
}

/* BIOS 8x8 글꼴 (int 10h AX=1130h, BH=3: 0..127, BH=4: 128..255) */
static void loadfont(void)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof r);
    r.x.ax = 0x1130;
    r.h.bh = 3;
    __dpmi_int(0x10, &r);
    dosmemget(((unsigned long)r.x.es << 4) + r.x.bp, 128 * 8, font);
    memset(&r, 0, sizeof r);
    r.x.ax = 0x1130;
    r.h.bh = 4;
    __dpmi_int(0x10, &r);
    dosmemget(((unsigned long)r.x.es << 4) + r.x.bp, 128 * 8, font + 128 * 8);
}

int main(int argc, char **argv)
{
    loadfont();
    signal(SIGINT, onbreak);
    return swmain(argc, argv);
}
