/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform: where the original touched the hardware
 * ----------------------------------------------------------------------------
 *  Speed   The original had no timer and ran at CPU speed (based on a 4.77MHz PC).  The translated code
 *          counts estimated 8088 cycles (cyc), so with the PIT clock (1193182 Hz = 4.77MHz / 4)
 *          we follow along by waiting until "cyc / 4" ticks have passed.  => the original PC's speed.
 *  Sound   The original made sound by toggling the speaker bit of port 61h by hand.  The toggles are
 *          sent to the real port timed by the clock above => pitch and duration match the original.
 *  Video   The game draws into the CGA memory (B800) inside M[].  It is copied to the real B800 every 1/70 s.
 *  Keys    Interrupt 9 is hooked and scan codes are queued; where the game reads keys (poll points)
 *          the effect of the original ISR (hh_irq) is applied.
 *  With -DHHVGA, vga.c handles video/sound (game logic is the same).
 *  Slow machines (386/486)  so drawing does not slow the game down:
 *      - only changed rows are rebuilt (vga.c) and only those rows are copied to the screen.
 *      - the time taken to draw a frame is measured and that long is waited before drawing the next one.
 *      - drawing is skipped when behind 8088 time (game speed comes first).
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
#include "hh.h"
#ifdef HHVGA
#include "vga.h"
#endif

int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

typedef int32_t i32;
typedef uint32_t u32;

static _go32_dpmi_seginfo old_int8, new_int8, old_int9, new_int9;
static int hooked;
static volatile u32 pit_clock;          /* 65536 per interrupt 8 */
static volatile uint8_t kq[64];
static volatile int kq_head, kq_tail;
static int vmode = 3;
static volatile int ctrl_down, quit_req;      /* Ctrl+Q */
static void quit_now(void);
static int stage_move(int dir);

/* ---- time --------------------------------------------------------------------- */
static u32 pit_now(void)
{
    u32 c, cnt, el;
    uint8_t lo, hi, irr;
    disable();
    outportb(0x43, 0x00);
    lo = inportb(0x40);
    hi = inportb(0x40);
    outportb(0x20, 0x0a);
    irr = inportb(0x20);
    c = pit_clock;
    enable();
    cnt = lo | (hi << 8);
    if (cnt == 0)
        cnt = 65536;
    el = 65536 - cnt;
    if ((irr & 1) && el < 32768)
        el += 65536;
    return c + el;
}

static void tmr_handler(void)
{
    pit_clock += 65536;
}

static void kbd_handler(void)
{
    uint8_t sc = inportb(0x60), v = inportb(0x61);
    int n;
    outportb(0x61, v | 0x80);
    outportb(0x61, v);
    /* Ctrl+Q = quit (a key not in the original: not passed to the game) */
    if ((sc & 0x7F) == 0x1D)
        ctrl_down = !(sc & 0x80);
    if (sc == 0x10 && ctrl_down) {
        quit_req = 1;
        outportb(0x20, 0x20);
        return;
    }
    n = (kq_head + 1) & 63;
    if (n != kq_tail) {
        kq[kq_head] = sc;
        kq_head = n;
    }
    outportb(0x20, 0x20);
}

static u32 t_base, c_base, t_present;
static u32 present_gap = 1193182 / 70;  /* time taken to draw a frame (measured and adjusted) */
static long n_present, n_skip;          /* frames drawn / skipped (for test logs) */
static u32 t_compose, t_xfer;           /* time spent compositing / transferring to the screen */
static long n_rows, n_bytes;
static int pace_behind;                 /* behind 8088 time */
int hh_speed = 1;                       /* 1 = 4.77MHz PC speed */

/* wait until cyc worth of time has passed (reset the reference if too far behind) */
static void pace(void)
{
    u32 target = t_base + (cyc - c_base) / 4 / hh_speed;
    u32 now = pit_now();
    if ((i32)(now - target) > 1193182 / 8) {    /* too far behind: do not catch up */
        t_base = now;
        c_base = cyc;
        pace_behind = 1;
        return;
    }
    pace_behind = (i32)(now - target) > 1193182 / 100;
    while ((i32)(pit_now() - target) < 0)
        ;
}

static void present(void)
{
    u32 t0 = pit_now();
    u32 cost;
#ifdef HHVGA
    vga_present(vmode);
#else
    dosmemput(M + VRAM, vmode == 3 ? 4000 : 0x4000, 0xB8000);
#endif
    t_present = pit_now();
    cost = t_present - t0;
    if (cost > 1193182 / 10)            /* discard implausible measurements */
        cost = 1193182 / 10;
    present_gap = (present_gap * 3 + cost * 2) / 4;   /* rest twice the drawing time */
#ifdef HHVGA
    /* reduce the next frame's row count only when a frame takes very long (slow machines like a 386).
       Reducing it updates the screen in pieces, so trails of moving objects briefly remain visible;
       on a 486-class machine (under 25ms per frame) it is not reduced. */
    if (cost > 1193182 / 40 && vga_budget > 64)
        vga_budget -= 8;
    else if (cost < 1193182 / 60 && vga_budget < 200)
        vga_budget += 16;
#endif
    if (present_gap < 1193182 / 70)     /* never draw faster than 70Hz */
        present_gap = 1193182 / 70;
    if (present_gap > 1193182 / 10)
        present_gap = 1193182 / 10;
}

/* The screen is output where the game reads keys (poll: after a whole frame is drawn).
   Moving objects are "XOR-erase old position -> XOR-draw new position", so outputting at arbitrary times
   can catch them between erase and draw and flicker.  Time-based only when there is no poll for a while (1/8 s). */
static int no_draw;                     /* HHNODRAW=1: no drawing (speed measurement) */

static void poll_present(void)
{
    u32 now;
    if (no_draw)
        return;
    now = pit_now();
    if ((i32)(now - t_present) < (i32)present_gap)
        return;                         /* rest as long as the previous frame took to draw */
    if (pace_behind && (i32)(now - t_present) < 1193182 / 4) {
        n_skip++;
        return;                         /* the game is behind 8088 time: skip this frame */
    }
    n_present++;
    present();
}

void hh_sync(void)
{
    if (quit_req)
        quit_now();
    pace();
    /* path for when there is no poll for a while.  The drawing cost (present_gap) and lag are respected here too
       (otherwise this path eats all the CPU on slow machines) */
    if (!no_draw) {
        u32 now = pit_now(), d = now - t_present;
        u32 want = present_gap > 1193182 / 8 ? present_gap : 1193182 / 8;
        if ((i32)d >= (i32)want && !(pace_behind && (i32)d < 1193182 / 4)) {
            n_present++;
            present();
        }
    }
    cyc_next = cyc + 2000;
}

#ifdef HHVGA
/* ---- VGA build output: one composited frame in mode 13h ---------------------------------------- */
static uint8_t fb[64000];
static uint8_t prev[64000];             /* what is currently on the screen */
static int vga_on;

static void set_mode(int m)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = m;
    __dpmi_int(0x10, &r);
}

void vga_init(void) {}
void vga_close(void) {}
void vga_speaker(uint8_t v) { outportb(0x61, v); }
int vga_key(uint8_t sc) { (void)sc; return 0; }

void vga_mode(int mode)
{
    if (mode == 3) {
        set_mode(3);
        vga_on = 0;
        return;
    }
    set_mode(0x13);
    vga_on = 1;
    memset(fb, 0, sizeof fb);
    memset(prev, 0, sizeof prev);
    vga_reset();
    vga_paldirty = 1;
}

void vga_present(int vm)
{
    int i;
    if (vm == 3 || !vga_on) {
        dosmemput(M + VRAM, 4000, 0xB8000);
        return;
    }
    {   /* time compositing/transfer separately (for test logs) */
        u32 t0 = pit_now();
        vga_compose(fb);
        t_compose += pit_now() - t0;
        for (i = 0; i < vga_nspan; i++)
            n_rows += vga_span1[i] - vga_span0[i] + 1;
    }
    if (vga_paldirty) {
        vga_paldirty = 0;
        while (inportb(0x3DA) & 8)
            ;
        while (!(inportb(0x3DA) & 8))
            ;
        outportb(0x3C8, 0);
        for (i = 0; i < 768; i++)
            outportb(0x3C9, vga_palette[i]);
    }
    /* among the rebuilt rows, copy only spots that really differ from the last frame.
       (VGA memory writes are the slowest thing on ISA cards: writing a whole 64000-byte frame
        takes tens of ms even on a 486) */
    t_xfer -= pit_now();
    for (i = 0; i < vga_nspan; i++) {
        int y;
        for (y = vga_span0[i]; y <= vga_span1[i]; y++) {
            const uint32_t *a = (const uint32_t *)(fb + y * 320);
            uint32_t *b = (uint32_t *)(prev + y * 320);
            int k = 0;
            while (k < 80) {
                int k0, gap;
                while (k < 80 && a[k] == b[k])
                    k++;
                if (k == 80)
                    break;
                k0 = k;
                gap = 0;
                while (k < 80 && gap < 4) {     /* merge spans with small gaps into one */
                    if (a[k] == b[k])
                        gap++;
                    else
                        gap = 0;
                    k++;
                }
                memcpy(b + k0, a + k0, (size_t)(k - k0) * 4);
                dosmemput(fb + y * 320 + k0 * 4, (size_t)(k - k0) * 4, 0xA0000 + y * 320 + k0 * 4);
                n_bytes += (k - k0) * 4;
            }
        }
    }
    t_xfer += pit_now();
}

void vga_shot(const char *fn)
{
    FILE *f = fopen(fn, "wb");
    int x, y;
    uint8_t h[54] = {'B', 'M'};
    u32 sz = 54 + 320 * 200 * 3;
    if (!f)
        return;
    vga_compose(fb);
    memcpy(h + 2, &sz, 4); h[10] = 54; h[14] = 40;
    x = 320; memcpy(h + 18, &x, 4); x = 200; memcpy(h + 22, &x, 4);
    h[26] = 1; h[28] = 24;
    fwrite(h, 1, 54, f);
    for (y = 199; y >= 0; y--)
        for (x = 0; x < 320; x++) {
            const uint8_t *p = vga_palette + fb[y * 320 + x] * 3;
            fputc(p[2] << 2 | p[2] >> 4, f); fputc(p[1] << 2 | p[1] >> 4, f); fputc(p[0] << 2 | p[0] >> 4, f);
        }
    fclose(f);
}
#endif

/* ---- exit -------------------------------------------------------------------- */
static void unhook(void)
{
    __dpmi_regs r;
    if (hooked) {
        _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_int9);
        _go32_dpmi_free_iret_wrapper(&new_int9);
        _go32_dpmi_set_protected_mode_interrupt_vector(8, &old_int8);
        hooked = 0;
    }
    outportb(0x61, inportb(0x61) & 0xfc);
#ifdef HHVGA
    vga_close();
#endif
    memset(&r, 0, sizeof r);
    r.x.ax = 3;
    __dpmi_int(0x10, &r);
}

static void quit_now(void)
{
    unhook();
    exit(0);
}

void hh_fault(uint16_t at)
{
    unhook();
    printf("HHMACK: 번역 코드 오류 (%04X)\n", at);
    exit(3);
}

/* ---- hardware the original used ---------------------------------------------------------- */
uint8_t io_in(uint16_t port)
{
    return inportb(port);               /* 61 (speaker), 201 (joystick), 40 (PIT 0) */
}

void io_out(uint16_t port, uint8_t v)
{
    if (port == 0x61) {
        pace();
#ifdef HHVGA
        vga_speaker(v);
        return;
#endif
    }
    outportb(port, v);
}

void int10(void)
{
    if (AH == 0) {
        vmode = AL;
        memset(M + VRAM, 0, 0x8000);
#ifdef HHVGA
        vga_mode(AL);
#else
        {
            __dpmi_regs r;
            memset(&r, 0, sizeof r);
            r.x.ax = AL;
            __dpmi_int(0x10, &r);
        }
#endif
        present();
    }
}

/* ---- test mode (HHTEST=script): per line "pollno sc hex | shot name | quit" ---- */
static FILE *tscr;
static long npoll, tnext = -1;
static char tcmd[16], targ[32];

static void test_next(void)
{
    char ln[128];
    tnext = -1;
    while (tscr && fgets(ln, sizeof ln, tscr))
        if (sscanf(ln, "%ld %15s %31s", &tnext, tcmd, targ) >= 2)
            return;
        else
            tnext = -1;
}

static void shot(const char *name)
{
    char fn[64];
    sprintf(fn, "%s.BMP", name);
#ifdef HHVGA
    vga_shot(fn);
#else
    {
        static const uint8_t pal[4][3] = {{0, 0, 0}, {85, 255, 255}, {255, 85, 255}, {255, 255, 255}};
        FILE *f = fopen(fn, "wb");
        int x, y;
        uint8_t h[54] = {'B', 'M'};
        u32 sz = 54 + 320 * 200 * 3;
        memcpy(h + 2, &sz, 4); h[10] = 54; h[14] = 40;
        x = 320; memcpy(h + 18, &x, 4); x = 200; memcpy(h + 22, &x, 4);
        h[26] = 1; h[28] = 24;
        fwrite(h, 1, 54, f);
        for (y = 199; y >= 0; y--)
            for (x = 0; x < 320; x++) {
                uint8_t b = M[VRAM + (y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
                int c = (b >> (6 - 2 * (x & 3))) & 3;
                fputc(pal[c][2], f); fputc(pal[c][1], f); fputc(pal[c][0], f);
            }
        fclose(f);
    }
#endif
}

static u32 t_start;

static int test_poll(uint16_t at)
{
    int r = 0;
    npoll++;
    while (tnext >= 0 && tnext <= npoll) {
        if (!strcmp(tcmd, "sc")) {
            int x = hh_irq((uint8_t)strtol(targ, 0, 16), at);
            if (x == 1) r = 1;
        } else if (!strcmp(tcmd, "stage")) {
            int x = stage_move(atoi(targ));
            if (x) {
                test_next();
                return x;
            }
        } else if (!strcmp(tcmd, "shot")) {
            present();
            shot(targ);
        } else if (!strcmp(tcmd, "quit")) {
            FILE *f = fopen("HHLOG.TXT", "w");
            if (f) {
                fprintf(f, "polls %ld cyc %lu pit %lu (cyc/4 = %lu)\n", npoll, (unsigned long)cyc,
                        (unsigned long)(pit_now() - t_start), (unsigned long)(cyc / 4));
                fprintf(f, "drawn %ld skipped %ld gap %lu us\n", n_present, n_skip,
                        (unsigned long)(present_gap / 1.193182));
                fprintf(f, "compose %.1f ms (%ld rows), xfer %.1f ms (%ld bytes) per frame\n",
                        n_present ? t_compose / 1193.182 / n_present : 0.0,
                        n_present ? n_rows / n_present : 0,
                        n_present ? t_xfer / 1193.182 / n_present : 0.0,
                        n_present ? n_bytes / n_present : 0);
#ifdef VGACOUNT
                { void vga_counts_to(FILE *); vga_counts_to(f); }
#endif
                fclose(f);
            }
            unhook();
            exit(0);
        }
        test_next();
    }
    return r;
}

/* ---- level switch (Alt+<- / Alt+->, hh_stage_move) ---- */
static int alt_down, alt_used;

static int stage_move(int dir)
{
    if (vmode != 4)
        return 0;
    outportb(0x61, inportb(0x61) & 0xFC);
    return hh_stage_move(dir);
}

int kbd_poll(uint16_t at)
{
    if (quit_req)
        quit_now();
    poll_present();
    if (tscr)
        return test_poll(at);
    while (kq_tail != kq_head) {
        uint8_t sc = kq[kq_tail];
        int x;
        kq_tail = (kq_tail + 1) & 63;
#ifdef HHVGA
        if (vga_key(sc))
            continue;
#endif
        /* Alt+<- / Alt+-> : level switch.  Alt pressed and released alone goes to the game as in the original (setup menu) */
        if (sc == 0x38) {
            if (!alt_down) {
                alt_down = 1;
                alt_used = 0;
            }
            continue;
        }
        if (sc == 0xB8) {
            alt_down = 0;
            if (alt_used)
                continue;
            sc = 0x38;
        }
        if (alt_down && (sc == 0x4B || sc == 0x4D)) {
            alt_used = 1;
            x = stage_move(sc == 0x4D ? 1 : -1);
            if (x)
                return x;
            continue;
        }
        if (alt_down && (sc == 0xCB || sc == 0xCD || sc == 0xE0))
            continue;
        x = hh_irq(sc, at);
        if (x == 2) {
            unhook();
            exit(0);
        }
        if (x == 1)
            return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++)
        if (argv[i][0] == '-' || argv[i][0] == '/') {
            int s = atoi(argv[i] + 1);
            if (s >= 1 && s <= 8)
                hh_speed = s;
        }
    no_draw = getenv("HHNODRAW") != 0;
    if (getenv("HHTEST")) {
        tscr = fopen(getenv("HHTEST"), "r");
        test_next();
    }
    hh_init();
#ifdef HHVGA
    vga_init();
#endif
    _go32_dpmi_get_protected_mode_interrupt_vector(9, &old_int9);
    new_int9.pm_offset = (unsigned long)kbd_handler;
    new_int9.pm_selector = _go32_my_cs();
    _go32_dpmi_allocate_iret_wrapper(&new_int9);
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &new_int9);
    _go32_dpmi_get_protected_mode_interrupt_vector(8, &old_int8);
    new_int8.pm_offset = (unsigned long)tmr_handler;
    new_int8.pm_selector = _go32_my_cs();
    _go32_dpmi_chain_protected_mode_interrupt_vector(8, &new_int8);
    hooked = 1;
    t_base = t_start = pit_now();
    c_base = cyc;
    hh_run();
    unhook();
    return 0;
}
