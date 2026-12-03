/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform: runs the translated Bouncing Babies on a real PC
 * ----------------------------------------------------------------------------
 *  Screen  The original uses CGA mode 4 (320x200, 4 colors).  BABIES.EXE uses real mode 4 and copies only
 *          the changed blocks of M[B8000]; BABYVGA.EXE shows what bbvga.c draws in mode 13h.
 *          In text mode (3) the characters+attributes at B800 are copied as they are.
 *  Speed   The original runs at CPU speed (unplayably fast on faster PCs).  The translated code counts an
 *          8088 clock estimate per block (bb_cyc), so each poll waits until that much real time has passed
 *          -> the same speed as on a 4.77MHz IBM PC on any machine.
 *  Keys    IRQ1 is taken directly; scan codes (press/release) are queued and put into the BIOS key buffer at poll points.
 *          Ctrl+Q : quit immediately.
 *  Sound   PC speaker (PIT channel 2, port 61h).  Off in test mode or with BBNOSND=1.
 *  Tests   BBTEST=script : "tick +key [hold ticks]" / "tick scanhex" / "tick shot name" / "tick quit"
 *          (runs as fast as it can, unpaced -> same results as the host test build).  BBREAL=1 paces
 *          to real time (speed measurement, BBLOG.TXT at the end).
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include <sys/nearptr.h>
#include <time.h>
#include "cpu.h"
#include "plat.h"
#ifdef BBVGA
#include "bbvga.h"
#endif

#define CPU_HZ 4772727.0

static int gfx;                 /* 0 text, 4/5 CGA, 0x13 VGA */
static uint8_t vbuf[64000];
static uclock_t t0, t_run0;
static long st_pres, st_behind;
static uclock_t st_prest;
static volatile int quit_req;
static int no_sound;
static uint8_t shown_text[4000];
static int shown_valid;
static uint8_t shown_color = 0xFF;
static uint64_t cyc0;           /* bb_cyc at time t0 */

/* ---- keyboard IRQ1 ------------------------------------------------------------ */
#define KQ 256
static volatile uint8_t kq[KQ];
static volatile unsigned kq_head, kq_tail;
static volatile int k_ctrl;
static _go32_dpmi_seginfo old_kb, new_kb;
static int kb_on;

static void kb_isr(void)
{
    uint8_t sc = inportb(0x60);
    uint8_t v = inportb(0x61);
    outportb(0x61, v | 0x80);
    outportb(0x61, v);
    if ((sc & 0x7F) == 0x1D)
        k_ctrl = !(sc & 0x80);
    if (sc == 0x10 && k_ctrl)
        quit_req = 1;
    if (sc != 0xE0 && ((kq_head + 1) & (KQ - 1)) != kq_tail) {
        kq[kq_head] = sc;
        kq_head = (kq_head + 1) & (KQ - 1);
    }
    outportb(0x20, 0x20);
}
static void kb_isr_end(void) {}

static void kb_install(void)
{
    if (kb_on)
        return;
    _go32_dpmi_lock_code((void *)kb_isr, (unsigned long)kb_isr_end - (unsigned long)kb_isr);
    _go32_dpmi_lock_data((void *)kq, sizeof kq);
    _go32_dpmi_lock_data((void *)&kq_head, sizeof kq_head);
    _go32_dpmi_lock_data((void *)&kq_tail, sizeof kq_tail);
    _go32_dpmi_lock_data((void *)&k_ctrl, sizeof k_ctrl);
    _go32_dpmi_lock_data((void *)&quit_req, sizeof quit_req);
    _go32_dpmi_get_protected_mode_interrupt_vector(9, &old_kb);
    new_kb.pm_offset = (unsigned long)kb_isr;
    new_kb.pm_selector = _go32_my_cs();
    _go32_dpmi_allocate_iret_wrapper(&new_kb);
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &new_kb);
    kq_head = kq_tail = 0;
    kb_on = 1;
}

static void kb_remove(void)
{
    if (!kb_on)
        return;
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_kb);
    _go32_dpmi_free_iret_wrapper(&new_kb);
    kb_on = 0;
    _farpokew(_dos_ds, 0x41A, _farpeekw(_dos_ds, 0x41C));
}

/* ---- test script ------------------------------------------------------------- */
static int test_on, real_test;
static struct {
    uint32_t t;
    int what;           /* 'k' key, 's' screenshot, 'q' quit */
    int sc;
    char name[16];
} tev[8192];
static int ntev, tpos;

static int keycode(const char *k)
{
    static const struct { const char *n; int sc; } T[] = {
        {"enter", 0x1C}, {"up", 0x48}, {"down", 0x50}, {"left", 0x4B}, {"right", 0x4D}, {"space", 0x39},
        {"esc", 0x01}, {"tab", 0x0F}, {"home", 0x47}, {"end", 0x4F}, {"pgup", 0x49}, {"pgdn", 0x51}, {"ins", 0x52},
        {"del", 0x53}, {"ctrl", 0x1D}, {"alt", 0x38}, {"lshift", 0x2A}, {"rshift", 0x36}, {"scroll", 0x46},
        {"bksp", 0x0E}};
    static const char *rows[4] = {"1234567890", "qwertyuiop", "asdfghjkl", "zxcvbnm"};
    static const int base[4] = {2, 0x10, 0x1E, 0x2C};
    unsigned i;
    int r;
    for (i = 0; i < sizeof T / sizeof T[0]; i++)
        if (!strcmp(T[i].n, k))
            return T[i].sc;
    if (k[0] == 'f' && k[1] >= '1' && k[1] <= '9')
        return 0x3B + atoi(k + 1) - 1;
    if (k[0] && !k[1])
        for (r = 0; r < 4; r++) {
            const char *p = strchr(rows[r], k[0]);
            if (p)
                return base[r] + (int)(p - rows[r]);
        }
    return 0;
}

static void test_init(const char *fn)
{
    FILE *f = fopen(fn, "r");
    char ln[128], a[32], b[32];
    unsigned t;
    int n, i, j;
    if (!f)
        return;
    while (ntev < 8000 && fgets(ln, sizeof ln, f)) {
        char *h = strchr(ln, '#');
        if (h)
            *h = 0;
        b[0] = 0;
        n = sscanf(ln, "%u %31s %31s", &t, a, b);
        if (n < 2)
            continue;
        if (!strcmp(a, "shot")) {
            tev[ntev].t = t;
            tev[ntev].what = 's';
            strncpy(tev[ntev].name, b, 15);
            ntev++;
        } else if (!strcmp(a, "quit")) {
            tev[ntev].t = t;
            tev[ntev++].what = 'q';
        } else if (a[0] == '+') {
            int sc = keycode(a + 1), hold = n > 2 ? atoi(b) : 2;
            tev[ntev].t = t; tev[ntev].what = 'k'; tev[ntev++].sc = sc;
            tev[ntev].t = t + hold; tev[ntev].what = 'k'; tev[ntev++].sc = sc | 0x80;
        } else {
            tev[ntev].t = t; tev[ntev].what = 'k'; tev[ntev++].sc = (int)strtol(a, 0, 16);
        }
    }
    fclose(f);
    for (i = 1; i < ntev; i++)
        for (j = i; j > 0 && tev[j - 1].t > tev[j].t; j--) {
            tev[8191] = tev[j];
            tev[j] = tev[j - 1];
            tev[j - 1] = tev[8191];
        }
    test_on = 1;
}

/* ---- screen ------------------------------------------------------------------ */
static void bios_mode(int m)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = (uint16_t)m;
    __dpmi_int(0x10, &r);
}

static void sound_off(void)
{
    outportb(0x61, (uint8_t)(inportb(0x61) & 0xFC));
}

static void text_mode(void)
{
    if (gfx)
        bios_mode(3);
    gfx = 0;
    shown_valid = 0;
}

#ifdef BBVGA
static uint32_t shown_pal = 0xFFFFFFFF;  /* palette generation in the DAC (a mode set resets the DAC) */
#endif

static void gfx_mode(int m)
{
#ifdef BBVGA
    if (bbvga_on)
        m = 0x13;
#endif
    if (gfx != m) {
        bios_mode(m);
#ifdef BBVGA
        shown_pal = 0xFFFFFFFF;
#endif
        gfx = m;
        shown_valid = 0;
        shown_color = 0xFF;
    }
}

#ifdef BBVGA
static uint8_t *vram;
static uint8_t *frame_dst(void)
{
    if (!vram && __djgpp_nearptr_enable())
        vram = (uint8_t *)(0xA0000 + __djgpp_conventional_base);
    return vram ? vram : vbuf;
}
#endif

static void present(void)
{
    uclock_t a = uclock();
    if (!gfx) {
        /* text mode: 80x25 characters+attributes */
        if (shown_valid && !memcmp(shown_text, M + 0xB8000, 4000))
            return;
        memcpy(shown_text, M + 0xB8000, 4000);
        dosmemput(shown_text, 4000, 0xB8000);
        shown_valid = 1;
        return;
    }
#ifdef BBVGA
    if (gfx == 0x13) {
        uint8_t *d;
        if (shown_pal != bbvga_palgen()) {
            /* only the entries that changed (the flames flicker a few entries) */
            static uint8_t dac[768];
            const uint8_t *p = bbvga_palette();
            int i, k, next = -1;
            if (shown_pal == 0xFFFFFFFF)
                memset(dac, 0xFF, sizeof dac);
            for (i = 0; i < 256; i++) {
                if (dac[i * 3] == p[i * 3] >> 2 && dac[i * 3 + 1] == p[i * 3 + 1] >> 2 && dac[i * 3 + 2] == p[i * 3 + 2] >> 2)
                    continue;
                if (i != next)
                    outportb(0x3C8, (uint8_t)i);
                for (k = 0; k < 3; k++) {
                    dac[i * 3 + k] = (uint8_t)(p[i * 3 + k] >> 2);
                    outportb(0x3C9, dac[i * 3 + k]);
                }
                next = i + 1;
            }
            shown_pal = bbvga_palgen();
        }
        d = frame_dst();
        if (!bbvga_present(d))
            return;
        if (d == vbuf)
            dosmemput(vbuf, 64000, 0xA0000);
        goto done;
    }
#endif
    if (shown_color != bb_cga_color) {
        __dpmi_regs r;
        memset(&r, 0, sizeof r);
        r.x.ax = 0x0B00;
        r.x.bx = (uint16_t)(bb_cga_color & 0x1F);
        __dpmi_int(0x10, &r);
        memset(&r, 0, sizeof r);
        r.x.ax = 0x0B00;
        r.x.bx = (uint16_t)(0x0100 | ((bb_cga_color >> 5) & 1));
        __dpmi_int(0x10, &r);
        shown_color = bb_cga_color;
    }
#ifndef BBVGA
    /* copy only the changed 64-byte blocks (marked by MWB in cpu.h): video memory writes are slow on ISA */
    {
        int k, any = 0;
        for (k = 0; k < 256; k++) {
            if (shown_valid && !cga_dirty[k])
                continue;
            cga_dirty[k] = 0;
            dosmemput(M + 0xB8000 + k * 64, 64, 0xB8000 + k * 64);
            any = 1;
        }
        shown_valid = 1;
        if (!any)
            return;
    }
#else
    {
        static uint8_t shown_cga[0x4000];
        if (shown_valid && !memcmp(shown_cga, M + 0xB8000, 0x4000))
            return;
        memcpy(shown_cga, M + 0xB8000, 0x4000);
        dosmemput(shown_cga, 0x4000, 0xB8000);
        shown_valid = 1;
    }
#endif
#ifdef BBVGA
done:
#endif
    st_pres++;
    st_prest += uclock() - a;
}

static void save_bmp(const char *name)
{
    uint8_t hdr[54];
    char fn[40];
    FILE *f;
    int y, x, i;
    uint32_t v;
    present();
    if (!gfx)
        return;
    sprintf(fn, "%s.BMP", name);
    if (!(f = fopen(fn, "wb")))
        return;
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B';
    hdr[1] = 'M';
    v = 54 + 1024 + 64000; memcpy(hdr + 2, &v, 4);
    v = 54 + 1024; memcpy(hdr + 10, &v, 4);
    v = 40; memcpy(hdr + 14, &v, 4);
    v = 320; memcpy(hdr + 18, &v, 4);
    v = 200; memcpy(hdr + 22, &v, 4);
    hdr[26] = 1;
    hdr[28] = 8;
    fwrite(hdr, 1, 54, f);
    if (gfx == 0x13) {
        outportb(0x3C7, 0);
        for (i = 0; i < 256; i++) {
            uint8_t q[4];
            q[2] = (uint8_t)(inportb(0x3C9) << 2);
            q[1] = (uint8_t)(inportb(0x3C9) << 2);
            q[0] = (uint8_t)(inportb(0x3C9) << 2);
            q[3] = 0;
            fwrite(q, 1, 4, f);
        }
        dosmemget(0xA0000, 64000, vbuf);
    } else {
        static const uint8_t base[16][3] = {{0, 0, 0}, {0, 0, 170}, {0, 170, 0}, {0, 170, 170}, {170, 0, 0},
            {170, 0, 170}, {170, 85, 0}, {170, 170, 170}, {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255},
            {255, 85, 85}, {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
        int c[4], in = (bb_cga_color & 0x10) ? 8 : 0;
        c[0] = bb_cga_color & 15;
        if (bb_vmode == 5) {
            c[1] = 3 + in; c[2] = 4 + in; c[3] = 7 + in;
        } else if (bb_cga_color & 0x20) {
            c[1] = 3 + in; c[2] = 5 + in; c[3] = 7 + in;
        } else {
            c[1] = 2 + in; c[2] = 4 + in; c[3] = 6 + in;
        }
        for (i = 0; i < 256; i++) {
            uint8_t q[4] = {0, 0, 0, 0};
            if (i < 4) {
                q[2] = base[c[i]][0];
                q[1] = base[c[i]][1];
                q[0] = base[c[i]][2];
            }
            fwrite(q, 1, 4, f);
        }
        for (y = 0; y < 200; y++)
            for (x = 0; x < 320; x++) {
                uint8_t b = M[0xB8000 + (y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
                vbuf[y * 320 + x] = (uint8_t)((b >> (6 - 2 * (x & 3))) & 3);
            }
    }
    for (y = 199; y >= 0; y--)
        fwrite(vbuf + y * 320, 1, 320, f);
    fclose(f);
}

/* ---- platform ---------------------------------------------------------------- */
static void write_log(uint32_t tick)
{
    FILE *f = fopen("BBLOG.TXT", "w");
    double el = (double)(uclock() - t_run0) / UCLOCKS_PER_SEC;
    if (!f)
        return;
    fprintf(f, "tick %lu in %.1f s (%.1f ticks/s, real PC = 18.2), presents %ld avg %.2f ms, behind %ld\n",
            (unsigned long)tick, el, el > 0 ? tick / el : 0.0, st_pres,
            st_pres ? (double)st_prest * 1000.0 / UCLOCKS_PER_SEC / st_pres : 0.0, st_behind);
    fclose(f);
}

static void leave(int code)
{
    if (!no_sound)
        sound_off();
    text_mode();
    kb_remove();
    exit(code);
}

void plat_mode(int mode)
{
    if (mode == 4 || mode == 5)
        gfx_mode(mode);
    else
        text_mode();
#ifdef BBVGA
    bbvga_mode(mode);
#endif
}

/* show the screen about every 1/70 s (nothing is copied if nothing changed) */
static void maybe_present(void)
{
    static uclock_t last_try;
    uclock_t now = uclock();
    if (now - last_try >= UCLOCKS_PER_SEC / 70) {
        last_try = now;
        present();
    }
}

void plat_pace(uint64_t cyc)
{
    uclock_t want, now;
    if (quit_req)
        leave(0);
    if (test_on && !real_test)
        return;
    want = t0 + (uclock_t)((double)(cyc - cyc0) * UCLOCKS_PER_SEC / CPU_HZ);
    now = uclock();
    if (now > want + UCLOCKS_PER_SEC / 4) {
        /* too far behind (slow PC): reset the reference point */
        st_behind++;
        t0 = now;
        cyc0 = cyc;
        maybe_present();
        return;
    }
    do
        maybe_present();
    while (uclock() < want);
}

void plat_tick(uint32_t tick)
{
    if (test_on) {
        while (tpos < ntev && tev[tpos].t <= tick && tev[tpos].what != 'k') {
            if (tev[tpos].what == 's')
                save_bmp(tev[tpos].name);
            else {
                write_log(tick);
                leave(0);
            }
            tpos++;
        }
        if (!real_test && (tick & 15) == 0)
            present();
    }
}

int plat_key(uint32_t tick)
{
    if (test_on) {
        if (tpos < ntev && tev[tpos].what == 'k' && tev[tpos].t <= tick)
            return tev[tpos++].sc;
        return -1;
    }
    if (kq_tail != kq_head) {
        int k = kq[kq_tail];
        kq_tail = (kq_tail + 1) & (KQ - 1);
        return k;
    }
    return -1;
}

void plat_sound(uint16_t div, int on)
{
    static uint16_t last_div = 0xFFFF;
    static int last_on = -1;
    if (no_sound)
        return;
    if (on && div != last_div) {
        outportb(0x43, 0xB6);
        outportb(0x42, (uint8_t)div);
        outportb(0x42, (uint8_t)(div >> 8));
        last_div = div;
    }
    if (on != last_on) {
        uint8_t v = inportb(0x61);
        outportb(0x61, (uint8_t)(on ? (v | 3) : (v & 0xFC)));
        last_on = on;
    }
}

void plat_fatal(const char *msg)
{
    if (!no_sound)
        sound_off();
    text_mode();
    kb_remove();
    printf("%s\n", msg);
    exit(1);
}

static void on_break(int sig)
{
    (void)sig;
    leave(1);
}

int main(int argc, char **argv)
{
    const char *ts = getenv("BBTEST");
    (void)argc;
    (void)argv;
    signal(SIGINT, on_break);
    uclock();
    if (ts)
        test_init(ts);
    real_test = getenv("BBREAL") != 0;
    no_sound = (ts != 0) || getenv("BBNOSND") != 0;
#ifdef BBVGA
    if (!getenv("BBCGA"))
        bbvga_load();
#endif
    kb_install();
    t_run0 = t0 = uclock();
    cyc0 = 0;
    bb_init();
    bb_run();
    if (test_on)
        write_log(bb_ticks);
    leave(bb_exitcode);
    return 0;
}
