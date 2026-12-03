/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform
 * ----------------------------------------------------------------------------
 *  Screen    The original drew directly to CGA 320x200 4 colors (B800).  Here VGA mode 13h is
 *          set and cga[] is unpacked and shown at every vertical retrace (colors are BGI CGAC3: black/cyan/
 *          magenta/light gray).  For the AVVGA version, vga.c composes a new 256-color screen.
 *  Keyboard  In the menu, DOS int 21h (kbhit 0Bh / getch 07h) and BIOS int 16h.
 *          During a match, interrupt 9 is hooked as in the original and scan codes go to kbd_isr().
 *  Joystick port 201h, mouse int 33h, speaker PIT channel 2 - same hardware as the original.
 *  Music   Only with -DAVMUSIC: AdLib background music (avmusic.c, not in the current build).
 *          Menu = AVTITLE, in match = AVPLAY,
 *          AVWIN once when someone wins and the match ends.  Follows Sound Off in the menu.
 *          music_poll() every frame, and also while waiting for a key.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <crt0.h>
#include <dos.h>
#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include <time.h>
#include "av.h"
#ifdef AVVGA
#include "vga.h"
#endif
#ifdef AVMUSIC                           /* background music (left out for now: user request) */
#include "avmusic.h"
#endif

int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

u8 cga[0x10000];
static int gfx, kbd_on;
static FILE *dat;
static _go32_dpmi_seginfo old_int9, new_int9;

/* ---- Screen ---------------------------------------------------------------- */
static u8 frame[64000];

/* ---- Test mode: AVTEST=file (tools/dosshot.py) ------------------------------
 * Lines: "<frame> ch <hex>" key, "<frame> sc <hex>" scan code, "<frame> shot <name>" screen to name.BMP,
 *     "<frame> quit" ends.  frame = vsync count (same as hosttest) */
static int tst, tframe, tnk, tik;
static struct { int f, v; char t; char name[9]; } tq[4096];

static void test_init(void)
{
    char ln[128], a[32], b[32], c[32];
    FILE *f;
    const char *e = getenv("AVTEST");
    if (!e || !(f = fopen(e, "r")))
        return;
    tst = 1;
    while (fgets(ln, sizeof ln, f) && tnk < 4096) {
        a[0] = b[0] = c[0] = 0;
        if (strchr(ln, '#'))
            *strchr(ln, '#') = 0;
        if (sscanf(ln, "%31s %31s %31s", a, b, c) < 2)
            continue;
        tq[tnk].f = atoi(a);
        tq[tnk].t = b[0] == 'c' ? 'c' : b[0] == 's' && b[1] == 'c' ? 's' : b[0] == 's' ? 'p' : 'q';
        if (tq[tnk].t == 'p')
            snprintf(tq[tnk].name, 9, "%s", c);
        else
            tq[tnk].v = (int)strtol(c, 0, 16);
        tnk++;
    }
    fclose(f);
}

static int tkey_ready(void)
{
    int i;
    for (i = tik; i < tnk; i++)
        if (tq[i].t == 'c')
            return tq[i].f <= tframe;
    return 0;
}

static int tkey_pop(void)
{
    for (; tik < tnk; tik++)
        if (tq[tik].t == 'c')
            return tq[tik++].v;
    sys_setmode(3);
    exit(0);
}

static void save_bmp(const char *name, const u8 *pal6)
{
    char fn[16];
    u8 hd[54 + 1024];
    FILE *f;
    int i, y;
    memset(hd, 0, sizeof hd);
    hd[0] = 'B'; hd[1] = 'M';
    *(u32 *)(hd + 2) = 54 + 1024 + 64000;
    *(u32 *)(hd + 10) = 54 + 1024;
    *(u32 *)(hd + 14) = 40;
    *(u32 *)(hd + 18) = 320;
    *(u32 *)(hd + 22) = 200;
    *(u16 *)(hd + 26) = 1;
    *(u16 *)(hd + 28) = 8;
    *(u32 *)(hd + 46) = 256;
    for (i = 0; i < 256; i++) {
        hd[54 + i * 4] = (u8)(pal6[i * 3 + 2] << 2);
        hd[54 + i * 4 + 1] = (u8)(pal6[i * 3 + 1] << 2);
        hd[54 + i * 4 + 2] = (u8)(pal6[i * 3] << 2);
    }
    snprintf(fn, sizeof fn, "%s.BMP", name);
    if (!(f = fopen(fn, "wb")))
        return;
    fwrite(hd, 1, sizeof hd, f);
    for (y = 199; y >= 0; y--)
        fwrite(frame + y * 320, 1, 320, f);
    fclose(f);
}

static void wait_retrace(void)
{
    while (inportb(0x3da) & 8)
        ;
    while (!(inportb(0x3da) & 8))
        ;
}

#ifdef AVVGA
static void present(void)
{
    vga_compose(frame, kbd_on);
    dosmemput(frame, 64000, 0xa0000);
}

static void set_palette(void)
{
    int i;
    outportb(0x3c8, 0);
    for (i = 0; i < 768; i++)
        outportb(0x3c9, vga_pal[i]);
}
#else
/* CGA memory to VGA (changed rows only) */
static u8 shown[0x4000];
static int shown_valid;

static void present(void)
{
    int y, xb;
    for (y = 0; y < 200; y++) {
        u16 base = (y & 1) * 0x2000 + (y >> 1) * 80;
        u8 *p = frame + y * 320;
        if (shown_valid && !memcmp(shown + base, cga + base, 80))
            continue;
        memcpy(shown + base, cga + base, 80);
        for (xb = 0; xb < 80; xb++) {
            u8 b = cga[base + xb];
            p[0] = b >> 6;
            p[1] = (b >> 4) & 3;
            p[2] = (b >> 2) & 3;
            p[3] = b & 3;
            p += 4;
        }
        dosmemput(frame + y * 320, 320, 0xa0000 + y * 320);
    }
    shown_valid = 1;
}

static void set_palette(void)
{
    static const u8 pal[4][3] = { { 0, 0, 0 }, { 0, 42, 42 }, { 42, 0, 42 }, { 42, 42, 42 } };
    int i;
    outportb(0x3c8, 0);
    for (i = 0; i < 4; i++) {
        outportb(0x3c9, pal[i][0]);
        outportb(0x3c9, pal[i][1]);
        outportb(0x3c9, pal[i][2]);
    }
}
#endif

static void test_frame(void);

#ifdef AVMUSIC
static int win_pending;                 /* someone won and it ended: fanfare once */

static void music_tick(void)
{
    music_mute(MENU_CUR(3) == 1);       /* menu "Sound Off" */
    music_want(kbd_on ? MUS_PLAY : win_pending ? MUS_WIN : MUS_TITLE);
    if (!music_poll() && win_pending && !kbd_on)
        win_pending = 0;
}
#define MUSIC() music_tick()
#else
#define MUSIC() ((void)0)
#endif

void sys_vsync(void)
{
    MUSIC();
    wait_retrace();
    if (gfx)
        present();
    if (tst)
        test_frame();
}

void sys_setmode(int mode)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    if (mode == 4) {
        r.x.ax = 0x13;
        __dpmi_int(0x10, &r);
        set_palette();
        memset(frame, 0, sizeof frame);
#ifndef AVVGA
        shown_valid = 0;
#endif
        gfx = 1;
    } else {
        r.x.ax = 0x03;
        __dpmi_int(0x10, &r);
        gfx = 0;
    }
}

/* ---- Keyboard -------------------------------------------------------------- */
int sys_kbhit(void)
{
    __dpmi_regs r;
    if (tst)
        return tkey_ready();
    memset(&r, 0, sizeof r);
    r.h.ah = 0x0b;
    __dpmi_int(0x21, &r);
    return r.h.al != 0;
}

int sys_getch(void)
{
    __dpmi_regs r;
    if (tst)
        return tkey_pop() & 0xff;
    while (!sys_kbhit())                /* music while waiting too */
        MUSIC();
    memset(&r, 0, sizeof r);
    r.h.ah = 0x07;
    __dpmi_int(0x21, &r);
    return r.h.al;
}

int sys_bioskey(void)
{
    __dpmi_regs r;
    if (tst)
        return tkey_pop();
    for (;;) {                          /* int 16h 1: is there a key (music while waiting) */
        memset(&r, 0, sizeof r);
        r.h.ah = 0x01;
        __dpmi_int(0x16, &r);
        if (!(r.x.flags & 0x40))
            break;
        MUSIC();
    }
    memset(&r, 0, sizeof r);
    r.h.ah = 0x00;
    __dpmi_int(0x16, &r);
    return r.x.ax;
}

static void kbd_handler(void)
{
    u8 sc = inportb(0x60), v = inportb(0x61);
    outportb(0x61, v | 0x80);
    outportb(0x61, v);
    kbd_isr(sc);
    outportb(0x20, 0x20);
}

void sys_hook_kbd(int on)
{
    if (on && !kbd_on) {
        _go32_dpmi_get_protected_mode_interrupt_vector(9, &old_int9);
        new_int9.pm_offset = (unsigned long)kbd_handler;
        new_int9.pm_selector = _go32_my_cs();
        _go32_dpmi_allocate_iret_wrapper(&new_int9);
        _go32_dpmi_set_protected_mode_interrupt_vector(9, &new_int9);
        kbd_on = 1;
    } else if (!on && kbd_on) {
#ifdef AVMUSIC
        {                               /* did it end on points (15 or more, lead of 2) */
            int a = SCORE(0), b = SCORE(1);
            win_pending = (a > 14 && a - b > 1) || (b > 14 && b - a > 1);
        }
#endif
        _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_int9);
        _go32_dpmi_free_iret_wrapper(&new_int9);
        kbd_on = 0;
    }
}

/* ---- Other hardware -------------------------------------------------------- */
u8 sys_inportb(u16 port) { return inportb(port); }
void sys_outportb(u16 port, u8 v) { outportb(port, v); }

int sys_mouse(int ax, int *pbx, int *pcx)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = (unsigned short)ax;
    r.x.bx = (unsigned short)*pbx;
    __dpmi_int(0x33, &r);
    *pbx = r.x.bx;
    *pcx = (short)r.x.cx;
    return r.x.ax;
}

int sys_equip(void)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    __dpmi_int(0x11, &r);
    return r.x.ax;
}

/* same as Turbo C sound()/nosound() */
void sys_sound(unsigned hz)
{
    unsigned d;
    u8 v;
    if (hz <= 0x12)
        return;
    d = 0x1234DDUL / hz;
    v = inportb(0x61);
    if (!(v & 3)) {
        outportb(0x61, v | 3);
        outportb(0x43, 0xb6);
    }
    outportb(0x42, d & 0xff);
    outportb(0x42, d >> 8);
}

void sys_nosound(void) { outportb(0x61, inportb(0x61) & 0xfc); }
void sys_delay(unsigned ms)
{
#ifdef AVMUSIC
    uclock_t end = uclock() + (uclock_t)ms * UCLOCKS_PER_SEC / 1000;
    while (uclock() < end)
        MUSIC();
#else
    delay(ms);
#endif
}

int sys_open_dat(void)
{
    dat = fopen("AV.DAT", "rb");
    return dat != 0;
}

int sys_read_dat(void *buf, unsigned n) { return (int)fread(buf, 1, n, dat); }
void sys_close_dat(void) { fclose(dat); }
void sys_puts(const char *s) { puts(s); }
void *sys_malloc(unsigned n) { return calloc(1, n + 16); }

static void test_frame(void)
{
    int i;
#ifdef AVVGA
    const u8 *pal = vga_pal;
#else
    static u8 pal[768] = { 0, 0, 0, 0, 42, 42, 42, 0, 42, 42, 42, 42 };
#endif
    tframe++;
    for (i = 0; i < tnk; i++) {
        if (tq[i].f != tframe)
            continue;
        if (tq[i].t == 'p')
            save_bmp(tq[i].name, pal);
        else if (tq[i].t == 's' && kbd_on)
            kbd_isr((u8)tq[i].v);
        else if (tq[i].t == 'q') {
#ifdef AVMUSIC
            FILE *lf = fopen("AVLOG.TXT", "w");
            if (lf) {
                fprintf(lf, "frame %d music %d\n", tframe, music_status());
                fclose(lf);
            }
#endif
            sys_hook_kbd(0);
            sys_setmode(3);
            exit(0);
        }
    }
}

int main(void)
{
    test_init();
    av_main();
#ifdef AVMUSIC
    music_off();
#endif
    sys_hook_kbd(0);
    sys_nosound();
    return 0;
}
