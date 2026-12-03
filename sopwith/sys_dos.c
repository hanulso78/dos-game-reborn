/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform: where the original touched hardware
 * ----------------------------------------------------------------------------
 *  tick    The original hooked interrupt 1Ch (18.2 times per second).  In protected mode it chains
 *          onto interrupt 8 and calls swtick() at the same rate.
 *          PIT channel 0 is left as the BIOS set it (mode 3) in the original; in the remaster uclock()
 *          switches it to mode 2 - joystick measurement uses that value (sys_joyaxis).
 *  keyboard  With an IBM keyboard, interrupt 9 is hooked and port 60h read like the original.
 *          Otherwise the BIOS keyboard (int 16h) is used.  Ctrl-Break is received as SIGINT.
 *  screen  The original's CGA 320x200 4-color memory (cgascreen[]) is unpacked to VGA mode 13h
 *          and shown.  Colors are BIOS mode 4 default palette 1 (bright cyan/magenta/white).
 *          -w (640x200 monochrome, mode 6) shows on the same screen too.
 *  speaker PIT channel 2 and port 61h as is.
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

/* lock all memory touched by the interrupt handlers so it is not swapped */
int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

static _go32_dpmi_seginfo old_int8, new_int8, old_int9, new_int9;
static int timer_on, kbd_on, graphmode;
static unsigned char font[256 * 8];
#ifndef SWVGA
static unsigned char frame[64000];
static unsigned char shown[0x4000];     /* CGA memory last shown */
#endif
static int shown_valid;

/* ---- interrupt disabling (original: 5743 5745) ------------------------------ */
void intsoff(void)
{
    disable();
}

void intson(void)
{
    enable();
}

/* ---- tick ----------------------------------------------------------------- */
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
    (void)uclock();                     /* PIT channel 0 to mode 2 (draw timing, music clock) */
#endif
}

/* ---- keyboard --------------------------------------------------------------- */
static void keyboard_isr(void)
{
    unsigned char code = inportb(0x60), v = inportb(0x61);

    outportb(0x61, v | 0x80);           /* XT keyboard acknowledge */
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

/* ---- screen ---------------------------------------------------------------- */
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
/* until vertical retrace starts */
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
 *  test build (-DSW_TEST, SOPWTST.EXE / SOPVTST.EXE): following the lines of SOPTEST.TXT
 *      <frame> shot <name>     screen to <name>.BMP
 *      <frame> quit            exit (time taken written to SOPLOG.TXT)
 *  frame = number of sys_present calls (once right after round setup + every frame)
 *  Keys are fed in with a -v recording.
 * ------------------------------------------------------------------------- */
static FILE *test_file;
static long test_frame, test_next = -1;
static char test_cmd[16], test_arg[64];
static uclock_t test_start;
#ifdef SWVGA
static long test_renders;               /* remaster: number of images drawn */
static double test_cost;
static long rendercost = 8000;          /* remaster: time to draw one image (PIT units) */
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
 *  remaster: at the end of a game frame the state is recorded (sys_present), and while waiting
 *  for the tick one image is drawn per vertical retrace (sys_idle).  Where between the previous
 *  and current frame to draw is decided by the time within the frame measured with the PIT counter.
 *
 *  Slow machines (486 etc.): the time to draw one image (rendercost, excluding the retrace wait) is
 *  measured, and if that much does not remain before the next game frame (second tick), nothing is drawn.
 *  So drawing never delays game frames - slow machines only get fewer images,
 *  and the game speed stays as in the original.  But at least one image is drawn per game frame.
 *  If drawing takes more than half a tick, the retrace is not waited for either.
 *  uclock() puts PIT channel 0 in mode 2 (counter goes once from 65536 to 0).
 * ------------------------------------------------------------------------- */
#define TICKLEN 65536L                  /* one tick (PIT units, 1193182/s) */
#ifndef SW_TEST
static long rendercost = 8000;          /* time to draw one image (PIT units, excluding the retrace wait) */
#endif

/* time left until the next game frame (PIT units) */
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

/* until vertical retrace starts - stop if game frame time arrives meanwhile */
static void waitretrace_due(void)
{
    long n = 0;

    while ((inportb(0x3DA) & 8) && movetick < 2 && ++n < 200000L)
        ;
    n = 0;
    while (!(inportb(0x3DA) & 8) && movetick < 2 && ++n < 200000L)
        ;
}

static int drawn;                       /* was at least one image drawn this game frame */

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
        if (rendercost < TICKLEN / 2)   /* machines taking over half a tick to draw don't wait for the retrace */
            waitretrace_due();
        /* if not a single image was drawn, draw one even if late (machines where drawing takes longer than a game frame) */
        if (!drawn || timeleft() > rendercost) {
            t0 = uclock();
            vga_render(1.0 - (double)timeleft() / (2 * TICKLEN));
            dosmemput(vbuf, sizeof vbuf, 0xA0000);
            cost = (long)(uclock() - t0);
            if (cost > rendercost)      /* increase immediately, decrease slowly */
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

/* while waiting for a key in a menu - draw the title every retrace */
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
/* unpack CGA memory to one byte per pixel into A0000 (only when changed) */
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

/* main loop: one frame is fully drawn */
void sys_present(void)
{
    present();
#ifdef SW_TEST
    test_poll();
#endif
}

/* while waiting for a tick - show the screen if it changed and yield the CPU */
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

/* ---- BIOS keyboard ---------------------------------------------------------- */
int sys_kbhit(void)
{
    menuservice();                      /* keep the screen going while waiting in menus */
    return bioskey(1) != 0;
}

int sys_getkey(void)
{
    return bioskey(0);
}

/* ---- speaker (original: 29E4 2A77) ------------------------------------------ */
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

/* ---- PIT, joystick (original: 3253, 04D3) ------------------------------------ */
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
    while ((inportb(0x201) & bit) && ++n < 100000L)     /* the original waited forever */
        ;
    end = sys_readpit();
    enable();
    if (kbdevent)
        return 0x280;
#ifdef SWVGA
    /* in the remaster the music clock (uclock) switches the PIT to mode 2, so the counter counts down at half the rate */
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

/* BIOS 8x8 font (int 10h AX=1130h, BH=3: 0..127, BH=4: 128..255) */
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
