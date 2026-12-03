/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform: where the original touched the hardware
 * ----------------------------------------------------------------------------
 *  Screen  the original drew directly in CGA 320x200 4 colors (B800).  cga[] is expanded to VGA mode 13h
 *          and shown.  Colors follow the emulated CGA color select register (3D9)
 *          (the loader's int 10h 0Bh also lands here).
 *  Keys    when the game hooks interrupt 9, the protected-mode handler reads port 60h
 *          and passes it to kbd_isr() (original 0E48).
 *  Timer   chained onto interrupt 8.  When the game has hooked it, timer_isr()
 *          (original 0397: speaker pulse, one sound step) is called.  The game changes the PIT 0
 *          rate, so the BIOS clock speeds up too, but the BIOS tick used for random numbers
 *          appears frozen at the value from when the game hooked the timer, as in the original.
 *  Speaker PIT channel 2, port 61h and the PIT channel 0 rate go to the real ports.
 *  Speed   the original's empty loops (023F: one unit = a loop of 100 iterations) and amount of work (number drawn x 5
 *          units) are converted to XT time and waited out.  One unit = xt_unit_us / speed.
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

#include "dig.h"
#include "game.h"
#include "sys.h"
#include "ld.h"
#ifdef DIGVGA
#include "vga.h"
#include "mus.h"
#endif

int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

u8 D[0x10000];
u8 cga[0x10000];
volatile int scr_dirty = 1;
u16 bonus_imm[4];

static _go32_dpmi_seginfo old_int8, new_int8, old_int9, new_int9;
static volatile int kbd_on, tmr_on, game_tmr;
static volatile u8 last_sc;
static u8 frozen_tick;

/* ---- emulated CGA registers ---------------------------------------------------- */
static u8 cga_mode = 0x0a, cga_colsel = 0x30, bios_pal = 0x30;
static int pal_dirty = 1;

/* ---- PIT 0 ------------------------------------------------------------------ */
static volatile u32 pit0_div = 65536;
static int pit0_hi;
static u8 pit0_lo;
volatile u32 pit_clock;                 /* PIT clocks elapsed so far (1193182 Hz) */

/* ---- time -------------------------------------------------------------------
 * Constant speed regardless of CPU speed: PIT channel 0 is used as the clock.
 * The game sets channel 0 to mode 3 (0x36), but in mode 3 the counter counts down twice, making reads
 * awkward, so mode 2 (0x34) is sent to the hardware (same interrupt period).
 * Current time = clocks added at each interrupt + counts elapsed within this period.
 */
static u32 pit_now(void)
{
    u32 c, cnt, div, el;
    u8 lo, hi, irr;
    disable();
    outportb(0x43, 0x00);               /* latch channel 0 counter */
    lo = inportb(0x40);
    hi = inportb(0x40);
    outportb(0x20, 0x0a);               /* PIC IRR: interrupt 0 not yet serviced? */
    irr = inportb(0x20);
    c = pit_clock;
    div = pit0_div;
    enable();
    cnt = lo | (hi << 8);
    if (cnt == 0 || cnt > div)
        cnt = div;
    el = div - cnt;
    if ((irr & 1) && el < div / 2)      /* wrapped around but not yet added */
        el += div;
    return c + el;
}

#define US2PIT(us) ((u32)((u64)(us) * 1193182 / 1000000))

static void wait_until(u32 t)
{
    while ((i32)(pit_now() - t) < 0)
        sys_present(0);
}

void sys_wait_us(u32 us)
{
    wait_until(pit_now() + US2PIT(us));
}

/* ---- ports ------------------------------------------------------------------- */
void sys_out(u16 port, u8 v)
{
    switch (port) {
    case 0x3d8:
        cga_mode = v;
        break;
    case 0x3d9:
        cga_colsel = v;
        pal_dirty = 1;
        break;
    case 0x3d4:
    case 0x3d5:                         /* CRTC horizontal position (Ctrl+arrow): not sent to VGA */
    case 0x3f2:                         /* diskette motor */
        break;
    case 0x43:
        if ((v & 0xc0) == 0) {
            pit0_hi = 0;
            if ((v & 0x0e) == 0x06)     /* channel 0 mode 3 -> mode 2 (easier to read, same period) */
                v = (v & 0xf1) | 0x04;
        }
        outportb(0x43, v);
        break;
    case 0x40:
        if (!pit0_hi)
            pit0_lo = v;
        else
            pit0_div = (pit0_lo | (v << 8)) ? (u32)(pit0_lo | (v << 8)) : 65536;
        pit0_hi ^= 1;
        outportb(0x40, v);
        break;
    default:                            /* 42, 61, 201 */
        outportb(port, v);
        break;
    }
}

u8 sys_in(u16 port)
{
    switch (port) {
    case 0x60:
        return last_sc;
    case 0x3da:
        return inportb(0x3da);
    case 0x61:
    case 0x201:
        return inportb(port);
    }
    return 0xff;
}

static int started;                     /* after sys_startup (text mode before that) */
static int raw_mode;                    /* writing mode 13h directly (the loader's VGA opening picture) */
static int cga_view = 1;                /* remaster: outside the game (loader) the CGA screen is shown as-is */

void sys_int10_setmode(int mode)
{
    raw_mode = mode == 0x13;
    cga_mode = mode == 5 ? 0x0e : 0x0a;
    sys_invalidate();
    memset(cga, 0, 0x8000);
    bios_pal = mode == 6 ? 0x3f : 0x30;
    cga_colsel = bios_pal;
    pal_dirty = 1;
}

void sys_int10_palette(int bh, int bl)
{
    if (bh == 0)
        bios_pal = (bios_pal & 0xe0) | (bl & 0x1f);
    else
        bios_pal = (bios_pal & 0xdf) | ((bl & 1) ? 0x20 : 0);
    cga_colsel = bios_pal;
    pal_dirty = 1;
}

/* ---- interrupts ------------------------------------------------------------- */
static void kbd_handler(void)
{
    u8 sc = inportb(0x60), v = inportb(0x61);
    outportb(0x61, v | 0x80);
    outportb(0x61, v);
    last_sc = sc;
    outportb(0x20, 0x20);
    kbd_isr(sc);
}

/* Timer: not passed to the BIOS (when the game runs the PIT fast, real-mode switches get too frequent).
   The BIOS clock (0040:006C) is advanced here at 18.2 Hz. */
static u32 bios_acc;

static void tmr_handler(void)
{
    pit_clock += pit0_div;
    bios_acc += pit0_div;
    if (bios_acc >= 65536) {
        u32 t;
        bios_acc -= 65536;
        t = _farpeekl(_dos_ds, 0x46c) + 1;
        if (t >= 0x1800b0) {
            t = 0;
            _farpokeb(_dos_ds, 0x470, 1);
        }
        _farpokel(_dos_ds, 0x46c, t);
    }
    if (game_tmr)
        timer_isr();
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
        _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_int9);
        _go32_dpmi_free_iret_wrapper(&new_int9);
        kbd_on = 0;
    }
}

void sys_hook_timer(int on)
{
    if (on && !game_tmr)
        frozen_tick = _farpeekb(_dos_ds, 0x46c);
    game_tmr = on;
}

static void timer_install(void)
{
    _go32_dpmi_get_protected_mode_interrupt_vector(8, &old_int8);
    new_int8.pm_offset = (unsigned long)tmr_handler;
    new_int8.pm_selector = _go32_my_cs();
    _go32_dpmi_allocate_iret_wrapper(&new_int8);
    _go32_dpmi_set_protected_mode_interrupt_vector(8, &new_int8);
    tmr_on = 1;
}

static void timer_remove(void)
{
    if (!tmr_on)
        return;
    _go32_dpmi_set_protected_mode_interrupt_vector(8, &old_int8);
    _go32_dpmi_free_iret_wrapper(&new_int8);
    tmr_on = 0;
    outportb(0x43, 0x36);               /* BIOS rate, to mode 3 */
    outportb(0x40, 0);
    outportb(0x40, 0);
    outportb(0x61, inportb(0x61) & 0xfc);
}

u8 sys_bios_tick(void)
{
    return game_tmr ? frozen_tick : _farpeekb(_dos_ds, 0x46c);
}

static u8 bios3f;
void sys_setbios3f(u8 v) { bios3f = v; }
u8 sys_getbios3f(void) { return bios3f; }
u8 sys_equip(void) { return _farpeekb(_dos_ds, 0x410); }

void sys_reboot(void)
{
    sys_shutdown();
    exit(0);
}

/* ---- screen ------------------------------------------------------------------ */
static const u8 cga16[16][3] = {
    { 0, 0, 0 }, { 0, 0, 42 }, { 0, 42, 0 }, { 0, 42, 42 }, { 42, 0, 0 }, { 42, 0, 42 }, { 42, 21, 0 }, { 42, 42, 42 },
    { 21, 21, 21 }, { 21, 21, 63 }, { 21, 63, 21 }, { 21, 63, 63 }, { 63, 21, 21 }, { 63, 21, 63 }, { 63, 63, 21 }, { 63, 63, 63 }
};
static u8 frame[64000];
static u8 shown[0x4000];
static int shown_valid;
static u32 last_present;

static void set_palette(void)
{
    int i, hi = (cga_colsel & 0x10) ? 8 : 0, c[4];
    c[0] = cga_colsel & 15;
    if (cga_colsel & 0x20) {
        c[1] = 3 + hi; c[2] = 5 + hi; c[3] = 7 + hi;
    } else {
        c[1] = 2 + hi; c[2] = 4 + hi; c[3] = 6 + hi;
    }
    if (!(cga_mode & 8))                /* screen off */
        c[0] = c[1] = c[2] = c[3] = 0;
    outportb(0x3c8, 0);
    for (i = 0; i < 4; i++) {
        outportb(0x3c9, cga16[c[i]][0]);
        outportb(0x3c9, cga16[c[i]][1]);
        outportb(0x3c9, cga16[c[i]][2]);
    }
    pal_dirty = 0;
}

#ifdef DIGVGA
/* Remaster: composite the 256-color screen to VGA */
static u8 curpal[768], newpal[768];
static int curpal_ok;

void sys_present(int force)
{
    int i;
    u32 now = pit_clock;
    mus_poll();
    if (raw_mode || !started)
        return;
    if (!force && (!(scr_dirty || pal_dirty) || now - last_present < 1193182 / 70))
        return;
    last_present = now;
    scr_dirty = 0;
    /* composite the screen first (the editor level picks the dirt palette while drawing) */
    if (cga_view) {                     /* loader screen: read the meaning of the four CGA colors into 256 colors (vga_ui.c) */
        vga_uiview(frame, ld_ev.active);
        if (ld_ev.active)
            vga_ldview(frame);
    } else
        vga_compose(frame);
    vga_palette(newpal, (cga_mode & 8) && !cga_view ? cga_colsel : 0);
    if (cga_view && !ld_ev.active)
        vga_uipalette(newpal);          /* loader screen: 192..255 to loader colors */
    if (!(cga_mode & 8))
        memset(newpal, 0, 768);
    pal_dirty = 0;
    if (!curpal_ok || memcmp(newpal, curpal, 768)) {
        memcpy(curpal, newpal, 768);
        curpal_ok = 1;
        outportb(0x3c8, 0);
        for (i = 0; i < 768; i++)
            outportb(0x3c9, curpal[i]);
    }
    dosmemput(frame, 64000, 0xa0000);
}
#else
/* CGA memory to VGA (changed bytes only) */
void sys_present(int force)
{
    int y, xb;
    u32 now = pit_clock;
    if (raw_mode || !started)
        return;
    if (!force && (!(scr_dirty || pal_dirty) || now - last_present < 1193182 / 70))
        return;
    last_present = now;
    scr_dirty = 0;
    if (pal_dirty)
        set_palette();
    for (y = 0; y < 200; y++) {
        u16 base = (y & 1) * 0x2000 + (y >> 1) * 80;
        int x0 = 80, x1 = -1;
        /* compare an 80-byte row 4 bytes at a time */
        for (xb = 0; xb < 80; xb += 4) {
            u32 a = *(u32 *)(cga + base + xb);
            int k;
            if (shown_valid && *(u32 *)(shown + base + xb) == a)
                continue;
            *(u32 *)(shown + base + xb) = a;
            if (xb < x0)
                x0 = xb;
            x1 = xb + 3;
            for (k = 0; k < 4; k++) {
                u8 b = cga[base + xb + k];
                u8 *p = frame + y * 320 + (xb + k) * 4;
                p[0] = b >> 6;
                p[1] = (b >> 4) & 3;
                p[2] = (b >> 2) & 3;
                p[3] = b & 3;
            }
        }
        if (x1 >= 0)
            dosmemput(frame + y * 320 + x0 * 4, (x1 - x0 + 1) * 4, 0xa0000 + y * 320 + x0 * 4);
    }
    shown_valid = 1;
}
#endif

void sys_frame(void)
{
    sys_present(1);
}

/* ---- speed ----------------------------------------------------------------
 * The original got faster on faster machines.  Here, wherever the original spent time, the deadline is pushed back by
 * "time it would take on an XT / speed", and the PIT clock is used to wait until that time:
 *   one 023F empty loop unit   100 x about 100 clocks on an 8088 = 2 ms (one XT frame = 40 units = 80 ms)
 *   one drawn item (incpenalty) the original filled (8-work)x5 units when work was below 8 = 5 units
 * The deadlines accumulate, so the time spent drawing does not count against the speed.
 */
#define XT_UNIT_US 2000                 /* 8088: about 100 clocks per loop iteration (8-bit bus, including instruction fetch) */
int speed_x10 = 15;                     /* multiple of XT (x10).  The loader's "1.5 XT" */
int speed_extra_ms;                     /* loader F2/F4 */
static u32 deadline;
static int deadline_ok;

static u32 unit_us(u32 n)
{
    return (u32)((u64)n * XT_UNIT_US * 10 / speed_x10);
}

/* Push the deadline back by us and wait until then (if too far behind, restart from now) */
static void advance(u32 us)
{
    u32 now = pit_now();
    if (!deadline_ok || (i32)(now - deadline) > (i32)US2PIT(250000)) {
        deadline = now;
        deadline_ok = 1;
    }
    deadline += US2PIT(us);
    wait_until(deadline);
}

void sys_delay(int n)
{
    sys_present(0);
    advance(unit_us(n));
    ld_poll();
}

void sys_delay_loop(int n)
{
    /* empty loop inside 66E1 (n times, about 20 clocks each on an 8088 = 4.2 us) */
    advance((u32)((u64)n * 42 / speed_x10));
}

void sys_pulse(u16 n)
{
    /* speaker pulse: one loop $ = 17 clocks on an 8088 = 3.56 us (inside the interrupt) */
    u32 t = pit_now() + (u32)n * 425 / 100;
    while ((i32)(pit_now() - t) < 0)
        ;
}

void sys_idle(void)
{
    sys_present(0);
    ld_poll();
}

/* Frame point: spend time according to the amount of work (number drawn) */
void sys_test_step(void);

void sys_point(int kind)
{
    if (kind != 'i')
        sys_test_step();
    if (kind == 'g' || kind == 'd')
        advance(unit_us(5 * (u16)g_frametime) + (kind == 'g' ? speed_extra_ms * 1000 : 0));
    if (kind != 'i')
        sys_present(1);
    ld_poll();
}

/* ---- startup and shutdown -------------------------------------------------- */
void sys_startup(void)
{
    __dpmi_regs r;
    outportb(0x43, 0x34);               /* PIT 0: mode 2, 65536 (BIOS rate) */
    outportb(0x40, 0);
    outportb(0x40, 0);
    pit0_div = 65536;
    memset(&r, 0, sizeof r);
    r.x.ax = 0x13;
    __dpmi_int(0x10, &r);
    shown_valid = 0;
    pal_dirty = 1;
    timer_install();
    started = 1;
#ifdef DIGVGA
    mus_init();
#endif
}

void sys_shutdown(void)
{
    __dpmi_regs r;
    sys_hook_kbd(0);
    game_tmr = 0;
    started = 0;
#ifdef DIGVGA
    mus_shutdown();
#endif
    timer_remove();
    memset(&r, 0, sizeof r);
    r.x.ax = 0x03;
    __dpmi_int(0x10, &r);
}

void sys_invalidate(void)
{
    shown_valid = 0;
    pal_dirty = 1;
#ifdef DIGVGA
    curpal_ok = 0;
#endif
}

/* ---- test mode: DIGTEST=script ------------------------------------------------
 *   lines: "<frame> key <scancode-hex>"  "<frame> shot <name>"  "<frame> quit"
 *   frame = number of sys_point passes (game frames, title steps).  Screens go to name.BMP (320x200 8-bit)
 */
static struct { int f; char op; int v; char name[12]; } tscr[512];
static int ntscr, tpos, tframe, testmode;
static FILE *tlog;
/* Loader keys: "b key <bioskey hex>"  "b shot <name>"  "b quit" - consumed in order by bioskey */
static struct { char op; int v; char name[12]; } bscr[256];
static int nbscr, bpos, bpeeked;

static void save_bmp(const char *name)
{
    static u8 hdr[54 + 1024];
    char fn[20];
    FILE *f;
    int y, i;
    u32 sz = 54 + 1024 + 64000;
    if (!started) {                     /* text mode: screen text to name.TXT */
        u8 t[4000];
        sprintf(fn, "%.8s.TXT", name);
        dosmemget(0xb8000, 4000, t);
        if ((f = fopen(fn, "wb")) != 0) {
            for (y = 0; y < 25; y++) {
                for (i = 0; i < 80; i++)
                    fputc(t[(y * 80 + i) * 2], f);
                fputc('\n', f);
            }
            fclose(f);
        }
        return;
    }
    sys_present(1);
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(hdr + 2, &sz, 4);
    sz = 54 + 1024; memcpy(hdr + 10, &sz, 4);
    sz = 40; memcpy(hdr + 14, &sz, 4);
    sz = 320; memcpy(hdr + 18, &sz, 4);
    sz = 200; memcpy(hdr + 22, &sz, 4);
    hdr[26] = 1; hdr[28] = 8;
    outportb(0x3c7, 0);
    for (i = 0; i < 256; i++) {
        hdr[54 + i * 4 + 2] = inportb(0x3c9) << 2;
        hdr[54 + i * 4 + 1] = inportb(0x3c9) << 2;
        hdr[54 + i * 4 + 0] = inportb(0x3c9) << 2;
    }
    sprintf(fn, "%.8s.BMP", name);
    f = fopen(fn, "wb");
    if (!f)
        return;
    fwrite(hdr, 1, sizeof hdr, f);
    for (y = 199; y >= 0; y--)
        fwrite(frame + y * 320, 1, 320, f);
    fclose(f);
}

void sys_test_init(void)
{
    char ln[128];
    const char *fn = getenv("DIGTEST");
    FILE *f;
    if (!fn || !(f = fopen(fn, "r")))
        return;
    testmode = 1;
    tlog = fopen("DIGLOG.TXT", "w");
    while (fgets(ln, sizeof ln, f) && ntscr < 512) {
        int fr;
        char op[16], arg[16] = "";
        if (ln[0] == 'b') {
            if (sscanf(ln + 1, "%15s %15s", op, arg) >= 1 && nbscr < 256) {
                bscr[nbscr].op = op[0];
                bscr[nbscr].v = (int)strtol(arg, 0, 16);
                strncpy(bscr[nbscr].name, arg, 11);
                nbscr++;
            }
            continue;
        }
        if (sscanf(ln, "%d %15s %15s", &fr, op, arg) < 2)
            continue;
        tscr[ntscr].f = fr;
        tscr[ntscr].op = op[0];
        if (op[0] == 'k')
            tscr[ntscr].v = (int)strtol(arg, 0, 16);
        strncpy(tscr[ntscr].name, arg, 11);
        ntscr++;
    }
    fclose(f);
}

/* Called at every sys_point */
void sys_test_step(void)
{
    if (!testmode)
        return;
    tframe++;
    while (tpos < ntscr && tscr[tpos].f <= tframe) {
        switch (tscr[tpos].op) {
        case 'k':
            last_sc = tscr[tpos].v;
            if (kbd_on)
                kbd_isr(tscr[tpos].v);
            break;
        case 's':
            save_bmp(tscr[tpos].name);
            if (tlog) {
                char ms[80] = "";
#ifdef DIGVGA
                mus_status(ms);
#endif
                fprintf(tlog, "shot %s at %d  %lu ms  %s\n", tscr[tpos].name, tframe,
                        (unsigned long)((u64)pit_now() * 1000 / 1193182), ms), fflush(tlog);
            }
            break;
        case 'q':
            if (tlog)
                fclose(tlog);
            sys_shutdown();
            exit(0);
        }
        tpos++;
    }
}

/* ---- loader ------------------------------------------------------------------- */
u32 sys_pit_now(void)
{
    return pit_now();
}

void sys_cgaview(int on)
{
    cga_view = on;
    sys_invalidate();
}

int sys_is_vga(void)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = 0x1a00;                    /* display combination (only VGA BIOS returns AL=1A) */
    __dpmi_int(0x10, &r);
    return r.h.al == 0x1a;
}

void sys_setdac(const u8 *pal)
{
    int i;
    outportb(0x3c8, 0);
    for (i = 0; i < 768; i++)
        outportb(0x3c9, pal[i]);
}

void sys_vga_raw(const u8 *pix)
{
    memcpy(frame, pix, 64000);
    dosmemput(pix, 64000, 0xa0000);
}

void sys_delay_ms(int ms)
{
    u32 t = pit_now() + US2PIT((u32)ms * 1000);
    while ((i32)(pit_now() - t) < 0)
        sys_present(0);
}

void sys_beep(void)
{
    outportb(0x43, 0xb6);
    outportb(0x42, 0x36);               /* about 880 Hz */
    outportb(0x42, 0x05);
    outportb(0x61, inportb(0x61) | 3);
    sys_delay_ms(120);
    outportb(0x61, inportb(0x61) & 0xfc);
}

long biostime0(void)
{
    return (long)_farpeekl(_dos_ds, 0x46c);
}

/* Loader keys in test mode: performs shots/quit, returns the value for keys */
static int bscript(int take)
{
    while (testmode && bpos < nbscr) {
        switch (bscr[bpos].op) {
        case 's':
            save_bmp(bscr[bpos].name);
            if (tlog)
                fprintf(tlog, "bshot %s\n", bscr[bpos].name), fflush(tlog);
            bpos++;
            continue;
        case 'q':
            if (tlog)
                fclose(tlog);
            sys_shutdown();
            exit(0);
        case 'k':
            bpeeked = !take;
            if (take)
                return bscr[bpos++].v;
            return bscr[bpos].v;
        default:
            bpos++;
            continue;
        }
    }
    return -1;
}

int bioskey(int cmd)
{
    __dpmi_regs r;
    int k;
    if (cmd == 1) {
        sys_present(0);
        if ((k = bscript(0)) >= 0)
            return k ? k : 1;
        memset(&r, 0, sizeof r);
        r.h.ah = 1;
        __dpmi_int(0x16, &r);
        return (r.x.flags & 0x40) ? 0 : (r.x.ax ? r.x.ax : 1);
    }
    if (cmd == 0) {
        sys_present(1);
        if ((k = bscript(1)) >= 0)
            return k;
        for (;;) {
            memset(&r, 0, sizeof r);
            r.h.ah = 1;
            __dpmi_int(0x16, &r);
            if (!(r.x.flags & 0x40))
                break;
            sys_present(0);
            __dpmi_yield();
        }
        memset(&r, 0, sizeof r);
        __dpmi_int(0x16, &r);
        return r.x.ax;
    }
    memset(&r, 0, sizeof r);
    r.h.ah = 2;
    __dpmi_int(0x16, &r);
    return r.h.al;
}

/* Empty the keyboard buffer (test mode: drop only keys already seen by bioskey(1)) */
void sys_kbflush(void)
{
    __dpmi_regs r;
    if (testmode && bpeeked && bpos < nbscr && bscr[bpos].op == 'k')
        bpos++;
    bpeeked = 0;
    for (;;) {
        memset(&r, 0, sizeof r);
        r.h.ah = 1;
        __dpmi_int(0x16, &r);
        if (r.x.flags & 0x40)
            break;
        memset(&r, 0, sizeof r);
        __dpmi_int(0x16, &r);
    }
}

/* findfirst/findnext (regular files) */
#include <dir.h>
static struct ffblk ffb;

int ld_findfirst(const char *pat, char *name)
{
    if (findfirst(pat, &ffb, FA_ARCH) != 0)
        return -1;
    strcpy(name, ffb.ff_name);
    return 0;
}

int ld_findnext(char *name)
{
    if (findnext(&ffb) != 0)
        return -1;
    strcpy(name, ffb.ff_name);
    return 0;
}

/* Write the 80x25 text screen (char, attribute) directly (loader help) */
void sys_textscreen(const u8 *cells)
{
    dosmemput(cells, 4000, 0xb8000);
}
