/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform: where the original touched hardware
 * ----------------------------------------------------------------------------
 *  Keyboard The original hooked INT 9, read port 60h directly, and recorded only the state of 22 keys
 *           and the press count (nothing goes to the BIOS key buffer).  The same is done
 *           with a protected-mode interrupt handler.  Rebooting on Ctrl-Alt-Del was
 *           changed to exiting to DOS.
 *  Clock    BIOS ticks (0040:006C) are read and written as is.
 *  Timer 0  The original measured short times by reading the mode 3 counter set up by the BIOS.  djgpp's
 *           sys_uclock() switches the counter to mode 2, so the mode 3 counter value is computed
 *           from the time measured with uclock and returned.
 *  Vertical retrace  VGA port 3DAh is read as is, and if the screen changed it is presented at this point.
 *  Speaker, game port  ports as is.
 *  8088 empty loop  one "loop $" iteration = 17 clocks / 4.77MHz = 3.56 microseconds.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <bios.h>
#include <crt0.h>
#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <time.h>
#include <sys/exceptn.h>
#include <sys/farptr.h>

#include "allycat.h"
#include "platform.h"

/* Lock all memory touched by the interrupt handler so it is not swapped out */
int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;


/* ---------------------------------------------------------------------------
 *  A clock that only goes forward.  When the game sets the BIOS clock (0040:006C) back (when unpausing),
 *  djgpp's uclock() goes backward or thinks midnight passed and skips a day.  Unless that difference
 *  is subtracted, speed pacing, screen presentation, smooth motion and music all go off.
 * ------------------------------------------------------------------------- */
static uclock_t clock_adjust;
static uclock_t now_cached;

uclock_t sys_uclock(void)
{
    now_cached = uclock() + clock_adjust;
    return now_cached;
}

/* Read the clock only once per loop iteration (reading the timer port is expensive).
   Music and screen presentation use this value. */
uclock_t sys_now(void)
{
    return now_cached;
}

static _go32_dpmi_seginfo old_int9, new_int9;
static int keyboard_installed;
static volatile int keyboard_ready;     /* after the key table is initialized (from the first key press) */
static uclock_t last_present;
static uclock_t present_gap;    /* minimum time until the screen is presented again (as much as drawing takes) */
static uint8_t font[256 * 8];

/* ---------------------------------------------------------------------------
 *  Original: 14B3  keyboard interrupt
 * ------------------------------------------------------------------------- */
static void keyboard_isr(void)
{
    uint8_t code = inportb(0x60), make = code & 0x7F, v;
    int i;

    if (!(code & 0x80)) {
        key_count++;
        keyboard_ready = 1;
    }
    for (i = 0; i < KEY_COUNT; i++) {
        if (DB(KEY_SCANCODES + i) == make) {
            key_state(i) = code & 0x80;
            break;
        }
    }
    v = inportb(0x61);                  /* XT keyboard acknowledge */
    outportb(0x61, v | 0x80);
    outportb(0x61, v);
    outportb(0x20, 0x20);
    if (code == 0x53 && keyboard_ready && KEY_DOWN(KEY_CTRL) && KEY_DOWN(KEY_ALT))
        quit_requested = 1;             /* the original rebooted here */
#ifdef CATVGA
    if ((code == 0x10 || code == 0x2D) && keyboard_ready && KEY_DOWN(KEY_CTRL))
        quit_requested = 1;             /* enhanced build: Ctrl-Q, Ctrl-X quit at any time */
    if (code >= 0x02 && code <= 0x08 && KEY_DOWN(KEY_ALT))
        warp_room = code - 1;           /* enhanced build: Alt+1..7 go to that room */
#endif
}

void sys_install_keyboard(void)
{
    if (keyboard_installed)
        return;
    _go32_dpmi_get_protected_mode_interrupt_vector(9, &old_int9);
    new_int9.pm_offset = (unsigned long)keyboard_isr;
    new_int9.pm_selector = _go32_my_cs();
    _go32_dpmi_allocate_iret_wrapper(&new_int9);
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &new_int9);
    keyboard_installed = 1;
}

void sys_remove_keyboard(void)
{
    if (!keyboard_installed)
        return;
    keyboard_installed = 0;
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_int9);
    _go32_dpmi_free_iret_wrapper(&new_int9);
}

static void shutdown(void)
{
    union REGS r;

    sys_remove_keyboard();
    outportb(0x61, inportb(0x61) & 0xFC);
    video_close();
    r.x.ax = 0x0003;
    int86(0x10, &r, &r);
}

void sys_exit(void)
{
    shutdown();
    exit(0);
}

#ifdef CAT_TEST
/* ---------------------------------------------------------------------------
 *  Test build (-DCAT_TEST): runs the lines of ALLEYTST.TXT in time order.
 *      <sec> down|up <key>    keys (same names as tools/emu.py; keys not in the table only count presses)
 *      <sec> shot <name>      screen to <name>.BMP
 *      <sec> quit
 * ------------------------------------------------------------------------- */
static const char *const TEST_KEYS[KEY_COUNT] = { "alt", "up", "right", "down", "left",
    "pgup", "pgdn", "end", "home", "esc", "y", "n", "k", "h", "t", "a", "s", "r", "ctrl",
    "del", "m", "9" };
static FILE *test_file;
static uclock_t test_start;
static double test_next = -1;
static char test_line[128];
/* Inspection: time from a key press until the cat moves, time spent presenting the screen */
static uclock_t lat_t;
static unsigned lat_x, lat_y;
static uclock_t pres_sum, pres_max;
static unsigned long pres_n;
static unsigned long svc_n, wait_n;
static int test_full;           /* test: always repaint the whole screen (to measure the old way) */      /* loop iterations, number of waits for 8088 time */

static void test_log(const char *fmt, double a, double b, double c)
{
    FILE *lg = fopen("alleylog.txt", "a");
    if (lg) {
        fprintf(lg, fmt, a, b, c);
        fclose(lg);
    }
}

static void test_latency(void)
{
    if (lat_t && (cat_x != lat_x || cat_y != lat_y)) {
        test_log("key->move %.1f ms x=%.0f y=%.0f\n", (double)(sys_uclock() - lat_t) * 1000.0 / UCLOCKS_PER_SEC,
                 (double)cat_x, (double)cat_y);
        lat_t = 0;
    }
}

static void test_poll(void)
{
    char cmd[16], arg[64];
    double now;
    int k;

    if (!test_file)
        return;
    now = (double)(sys_uclock() - test_start) / UCLOCKS_PER_SEC;
    for (;;) {
        if (test_next < 0) {
            if (!fgets(test_line, sizeof test_line, test_file)) {
                fclose(test_file);
                test_file = NULL;
                return;
            }
            if (sscanf(test_line, "%lf", &test_next) != 1) {
                test_next = -1;
                continue;
            }
        }
        if (now < test_next)
            return;
        test_next = -1;
        arg[0] = 0;
        if (sscanf(test_line, "%*f %15s %63s", cmd, arg) < 1)
            continue;
        if (!strcmp(cmd, "down") || !strcmp(cmd, "up")) {
            for (k = 0; k < KEY_COUNT && strcmp(arg, TEST_KEYS[k]); k++)
                ;
            if (cmd[0] == 'd') {
                if (k >= 1 && k <= 8) {
                    lat_t = sys_uclock();
                    lat_x = cat_x;
                    lat_y = cat_y;
                }
                key_count++;
                if (k < KEY_COUNT)
                    key_state(k) = 0;
            } else if (k < KEY_COUNT) {
                key_state(k) = 0x80;
            }
        } else if (!strcmp(cmd, "shot")) {
            video_present();
            video_dump(arg);
        } else if (!strcmp(cmd, "shown")) {
            video_dump(arg);                    /* the last presented screen as is */
#ifdef CATVGA
        } else if (!strcmp(cmd, "warp")) {
            warp_room = atoi(arg);
#endif
        } else if (!strcmp(cmd, "poke")) {
            unsigned off, val;
            if (sscanf(test_line, "%*f %*s %x %x", &off, &val) == 2)
                DB(off) = (uint8_t)val;
        } else if (!strcmp(cmd, "full")) {
            test_full = 1;
        } else if (!strcmp(cmd, "log")) {
            FILE *lg = fopen("alleylog.txt", "a");
            if (lg) {
                fprintf(lg, "%.3f cat_x=%u cat_y=%u room=%u lives=%u\n", now, cat_x, cat_y, room, lives);
                fclose(lg);
            }
        } else if (!strcmp(cmd, "quit")) {
            if (pres_n)
                test_log("present n=%.0f avg %.2f ms max %.2f ms\n", (double)pres_n,
                         (double)pres_sum * 1000.0 / UCLOCKS_PER_SEC / pres_n,
                         (double)pres_max * 1000.0 / UCLOCKS_PER_SEC);
            test_log("loop n=%.0f wait %.0f%% 8088시간 %.0f ms\n", (double)svc_n,
                     svc_n ? 100.0 * wait_n / svc_n : 0.0,
                     (double)cpu_clocks * 1000.0 / 4772727.0);
            sys_exit();
        }
    }
}
#else
#define test_poll()
#define test_latency()
#endif

/* ---------------------------------------------------------------------------
 *  8088 speed pacing
 *  The original becomes too fast on fast PCs (the cat moves once more every 32 loop iterations
 *  even within one clock tick).  So the time the original would have taken on the IBM PC is
 *  counted in cpu_clocks, and at each place that touches hardware (an event) we wait until that much
 *  real time has passed.  For the non-drawing time between events, values measured from the original
 *  per event kind (tools/cpucost.py, about the 75th percentile) are used.
 * ------------------------------------------------------------------------- */
enum { EV_TICK, EV_RETRACE, EV_PIT, EV_IDLE };
static const unsigned base_cost[4][4] = {
    /*  -> tick  retrace  pit  idle      (previous event) */
    {    600,    145,  650,  142 },     /* tick */
    {    500,    165,  300,  300 },     /* retrace */
    {    400,    317,  128,  300 },     /* pit */
    {   1062,    300,  300,   29 },     /* idle */
};
static int pace_last = EV_TICK;
static unsigned long pace_clocks;
static uclock_t pace_target;

static void pace_wait(void)
{
    unsigned long d = cpu_clocks - pace_clocks;
    uclock_t now = sys_uclock();

    pace_clocks = cpu_clocks;
    pace_target += d >> 2;              /* 8088 clocks / 4 = timer counts (1.193MHz) */
    if (now > pace_target + UCLOCKS_PER_SEC / 20) {
        pace_target = now;                      /* if more than 50ms behind, do not catch up */
        return;
    }
#ifdef CAT_TEST
    if (now < pace_target)
        wait_n++;
#endif
    while (now < pace_target) {
        extra_poll();
        now = sys_uclock();
    }
}

static void pace(int kind)
{
    CPU(base_cost[pace_last][kind]);
    pace_last = kind;
    pace_wait();
}

/* At every waiting spot: screen presentation, music, Ctrl-Alt-Del */
static void service(int in_retrace)
{
    uclock_t now = sys_now();           /* pace() just read it */

#ifdef CAT_TEST
    svc_n++;
#endif

    if (quit_requested)
        sys_exit();
    test_poll();
    extra_poll();
#ifdef CATVGA
    {
        /* in-between motion of the cat and bulldog (actor.c): feed the time, and keep presenting while things move */
        extern double actor_clock;
        int actor_busy(double now);
        actor_clock = (double)now * 1000000.0 / UCLOCKS_PER_SEC;
        if (actor_busy(actor_clock))
            vram_dirty = 1;
    }
#endif
    /* So drawing does not slow the game on slow machines (486 etc.): draw only when the game
       is not behind 8088 time (if behind, the game catches up first).
       Still, draw at least one frame every 0.1 s. */
    if (vram_dirty && now - last_present >= present_gap &&
        (now < pace_target + UCLOCKS_PER_SEC / 100 || now - last_present > UCLOCKS_PER_SEC / 10) &&
        (in_retrace || now - last_present > UCLOCKS_PER_SEC / 60)) {
        uclock_t cost;

        vram_dirty = 0;
        last_present = now;
#if defined(CAT_TEST) && defined(CATVGA)
        if (test_full)
            vram_dirty_all();
#endif
        video_present();
        cost = sys_uclock() - now;
        present_gap = (present_gap * 3 + cost) / 4;
#ifdef CATVGA
        /* on machines that take long to draw a frame (486 etc.), skip shape blending */
        actor_fast = present_gap > UCLOCKS_PER_SEC / 90;
#endif
        if (present_gap > UCLOCKS_PER_SEC / 20)
            present_gap = UCLOCKS_PER_SEC / 20;
#ifdef CAT_TEST
        {
            uclock_t d = sys_uclock() - now;
            pres_sum += d;
            pres_n++;
            if (d > pres_max)
                pres_max = d;
        }
#endif
    }
    test_latency();
}

/* ---- Clock ------------------------------------------------------------------ */
uint32_t sys_ticks(void)
{
    pace(EV_TICK);
    service(0);
    return _farpeekl(_dos_ds, 0x46C);
}

void sys_set_ticks(uint32_t t)
{
    uclock_t before = sys_uclock();

    _farpokel(_dos_ds, 0x46C, t);
    clock_adjust += before - sys_uclock();      /* the clock continues as if it had stopped */
}

int sys_in_retrace(void)
{
    int r;

    pace(EV_RETRACE);
    r = (inportb(0x3DA) & 8) != 0;
    service(r);
    return r;
}

uint16_t sys_pit_counter_raw(void)
{
    /* mode 3: counts down twice per tick (65536) -> by 2 at 1193182Hz */
    uint32_t n;
    uint16_t cnt;

    pace(EV_PIT);
    n = (uint32_t)((sys_uclock() * 1193182ULL / UCLOCKS_PER_SEC) * 2);
    cnt = (uint16_t)(0x10000 - (n & 0xFFFF));
    return (uint16_t)(((cnt & 0xFF) << 8) | (cnt >> 8));
}

void sys_idle(void)
{
    pace(EV_IDLE);
    service(0);
    __dpmi_yield();
}

void sys_cpu_loop(unsigned n)
{
    CPU(n * 17);
    pace_wait();
}

/* ---- Ports ------------------------------------------------------------------ */
uint8_t sys_in61(void)          { return inportb(0x61); }
void sys_out61(uint8_t v)       { outportb(0x61, v); }
void sys_out42(uint8_t v)       { outportb(0x42, v); }
void sys_out43(uint8_t v)       { outportb(0x43, v); }
uint8_t sys_in201(void)         { return inportb(0x201); }
void sys_out201(void)           { outportb(0x201, 0); }
uint16_t sys_equipment(void)    { return (uint16_t)biosequip(); }
uint8_t sys_machine_model(void) { return 0xFF; }        /* treated as an IBM PC */

const uint8_t *sys_font8x8(void)
{
    return font;
}

void sys_cga_port_changed(void)
{
    video_palette_changed();
#ifdef CATVGA
    vram_dirty_all();                   /* the background color changed: redo the whole screen */
#endif
    vram_dirty = 1;
}

/* BIOS 8x8 font (int 10h AX=1130h, BH=3: 0..127) */
static void load_font(void)
{
    __dpmi_regs r;
    unsigned long addr;

    memset(&r, 0, sizeof r);
    r.x.ax = 0x1130;
    r.h.bh = 3;
    __dpmi_int(0x10, &r);
    addr = ((unsigned long)r.x.es << 4) + r.x.bp;
    _dosmemgetb(addr, 128 * 8, font);
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
#ifdef CAT_TEST
    freopen("alleyerr.txt", "w", stderr);
#endif
    __djgpp_set_ctrl_c(0);
    signal(SIGINT, SIG_IGN);
    pace_target = sys_uclock();
    load_font();
    if (!video_open()) {
        fprintf(stderr, "VGA 가 필요합니다.\n");
        return 1;
    }
    atexit(shutdown);
    extra_init();
#ifdef CAT_TEST
    test_file = fopen("alleytst.txt", "r");
    test_start = sys_uclock();
#endif
    game_main();
    return 0;
}
