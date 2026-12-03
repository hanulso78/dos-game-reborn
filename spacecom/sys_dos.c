/* ============================================================================
 *  sys_dos.c  -  도스(djgpp) 플랫폼: 옮긴 Space Commanders 를 진짜 PC 에서 돌린다
 * ----------------------------------------------------------------------------
 *  화면    원판은 CGA 모드 4 (색) / 5 (흑백) 320x200 4색.  원판판(SC.EXE)은 진짜 모드 4/5 로
 *          M[B8000] 을 옮겨 보이고, 256색판(SCVGA.EXE)은 모드 13h 에 scvga.c 가 그린 것을 보인다.
 *  시계    원판은 PIT 0 을 910Hz 로 돌려 자기 int 8 로 센다.  옮긴 코드는 폴 지점에서 틱을
 *          흘리는데, 실제 1/910.8 초가 지났을 때만 허락한다 (plat_due, uclock).
 *  자판    IRQ1 을 직접 받아 스캔 코드(누름/뗌)를 모아 두었다가 폴 지점에서 게임의 int 9 로.
 *          Ctrl+Q : 바로 끝 (원판의 Ctrl+C 는 게임 끝 -> 메뉴).
 *  소리    스피커 (포트 42h/43h/61h 채널 2).  시험 모드이거나 SCNOSND=1 이면 끈다.
 *  시험    SCTEST=대본 : "틱 +키 [누름틱]" / "틱 스캔16진" / "틱 shot 이름" / "틱 quit"
 *          (시간을 맞추지 않고 빨리 돈다 -> 호스트 시험판과 같은 결과)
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
#ifdef SCVGA
#include "scvga.h"
#endif

static int gfx;                 /* 0 글자, 4/5 CGA, 0x13 VGA */
static uint8_t vbuf[64000];
static uclock_t t0, t_run0, last_present;
static long st_pres, st_behind;
static uclock_t st_prest;
static volatile int quit_req;
static int no_sound;
static uint8_t shown_cga[0x4000];
static int shown_valid;
static uint8_t shown_color = 0xFF;

#define TICK_UC(n) ((uclock_t)((double)(n) * UCLOCKS_PER_SEC / SC_HZ))

/* ---- 자판 IRQ1 ---------------------------------------------------------------- */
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
    /* 원판이 켜 둔 Scroll Lock 등은 BIOS 가 모르므로 불빛만 끈다 */
    _farpokeb(_dos_ds, 0x417, (uint8_t)(_farpeekb(_dos_ds, 0x417) & 0x8F));
}

/* ---- 시험 대본 ------------------------------------------------------------------ */
static int test_on, real_test;       /* real_test: 대본을 쓰되 시간은 실제로 (SCREAL=1, 속도 재기) */
static struct {
    uint32_t t;
    int what;           /* 'k' 키, 's' 찍기, 'q' 끝 */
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

/* ---- 화면 ----------------------------------------------------------------------- */
static void bios_mode(int m)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = (uint16_t)m;
    __dpmi_int(0x10, &r);
}

static void text_mode(void)
{
    if (!no_sound)
        outportb(0x61, (uint8_t)(inportb(0x61) & 0xFC));
    if (!gfx)
        return;
    bios_mode(3);
    gfx = 0;
}

static void gfx_mode(int m)
{
#ifdef SCVGA
    if (scvga_on)
        m = 0x13;
#endif
    if (gfx != m) {
        bios_mode(m);
        gfx = m;
        shown_valid = 0;
        shown_color = 0xFF;
    }
}

static uint8_t *vram;
static uint8_t *frame_dst(void)
{
    if (!vram && __djgpp_nearptr_enable())
        vram = (uint8_t *)(0xA0000 + __djgpp_conventional_base);
    return vram ? vram : vbuf;
}

static void present(void)
{
    uclock_t a;
    if (!gfx)
        return;
    a = uclock();
#ifdef SCVGA
    if (gfx == 0x13) {
        static uint32_t shown_pal = 0xFFFFFFFF;
        uint8_t *d;
        if (shown_pal != scvga_palgen()) {
            const uint8_t *p = scvga_palette();
            int i;
            outportb(0x3C8, 0);
            for (i = 0; i < 768; i++)
                outportb(0x3C9, (uint8_t)(p[i] >> 2));
            shown_pal = scvga_palgen();
        }
        d = frame_dst();
        if (!scvga_present(d))
            return;
        if (d == vbuf)
            dosmemput(vbuf, 64000, 0xA0000);
        goto done;
    }
#endif
    if (shown_color != sc_cga_color) {
        __dpmi_regs r;
        memset(&r, 0, sizeof r);
        r.x.ax = 0x0B00;
        r.x.bx = (uint16_t)(sc_cga_color & 0x1F);
        __dpmi_int(0x10, &r);
        memset(&r, 0, sizeof r);
        r.x.ax = 0x0B00;
        r.x.bx = (uint16_t)(0x0100 | ((sc_cga_color >> 5) & 1));
        __dpmi_int(0x10, &r);
        shown_color = sc_cga_color;
    }
#ifndef SCVGA
    /* 바뀐 80 바이트 토막만 옮긴다 (cpu.h MWB 가 표시): 화면 메모리 쓰기는 ISA 에서 느리다 */
    {
        int k, any = 0;
        for (k = 0; k < 205; k++) {
            uint32_t o = (uint32_t)k * 80, n = k == 204 ? 0x4000 - 204 * 80 : 80;
            if (shown_valid && !cga_dirty[k])
                continue;
            cga_dirty[k] = 0;
            dosmemput(M + 0xB8000 + o, n, 0xB8000 + o);
            any = 1;
        }
        shown_valid = 1;
        if (!any)
            return;
    }
#else
    if (shown_valid && !memcmp(shown_cga, M + 0xB8000, 0x4000))
        return;
    memcpy(shown_cga, M + 0xB8000, 0x4000);
    dosmemput(shown_cga, 0x4000, 0xB8000);
    shown_valid = 1;
#endif
#ifdef SCVGA
done:
#endif
    st_pres++;
    last_present = uclock();
    st_prest += last_present - a;
}

static void save_bmp(const char *name)
{
    uint8_t hdr[54];
    char fn[40];
    FILE *f;
    int y, x, i;
    uint32_t v;
    present();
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
        int c[4], in = (sc_cga_color & 0x10) ? 8 : 0;
        c[0] = sc_cga_color & 15;
        if (sc_vmode == 5) {
            c[1] = 3 + in; c[2] = 4 + in; c[3] = 7 + in;
        } else if (sc_cga_color & 0x20) {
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

/* ---- 플랫폼 ---------------------------------------------------------------------- */
static void leave(int code)
{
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
#ifdef SCVGA
    scvga_mode(mode);
#endif
}

int plat_due(uint32_t tick)
{
    uclock_t now, want;
    if (test_on && !real_test)
        return 1;
    if (quit_req)
        leave(0);
    want = t0 + TICK_UC(tick);
    now = uclock();
    if (now > want + UCLOCKS_PER_SEC / 4) {        /* 너무 뒤처짐: 기준을 다시 잡는다 */
        st_behind++;
        t0 = now - TICK_UC(tick);
        return 1;
    }
    return now >= want;
}

/* 화면은 1/70 초쯤마다 (바뀐 것이 없어 안 보였어도 그 안에는 다시 보지 않는다) */
static void maybe_present(void)
{
    static uclock_t last_try;
    uclock_t now = uclock();
    if (now - last_try >= UCLOCKS_PER_SEC / 70) {
        last_try = now;
        present();
    }
}

void plat_tick(uint32_t tick)
{
    if (test_on) {
        while (tpos < ntev && tev[tpos].t <= tick && tev[tpos].what != 'k') {
            if (tev[tpos].what == 's')
                save_bmp(tev[tpos].name);
            else {
                FILE *f = fopen("SCLOG.TXT", "w");
                if (f) {
                    double el = (double)(uclock() - t_run0) / UCLOCKS_PER_SEC;
                    fprintf(f, "tick %lu in %.1f s (%.0f ticks/s, real game = 910), presents %ld avg %.2f ms, behind %ld\n",
                            (unsigned long)tick, el, el > 0 ? tick / el : 0.0, st_pres,
                            st_pres ? (double)st_prest * 1000.0 / UCLOCKS_PER_SEC / st_pres : 0.0, st_behind);
                    fclose(f);
                }
                leave(0);
            }
            tpos++;
        }
        if (!real_test) {
            if ((tick & 15) == 0)
                present();
            return;
        }
    }
    maybe_present();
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

void plat_sound(uint16_t port, uint8_t v)
{
    if (no_sound)
        return;
    if (port == 0x43 && (v & 0xC0) != 0x80)
        return;                 /* 채널 2 만 */
    outportb(port, v);
}

uint8_t plat_pit(void)
{
    if (test_on)
        return 0x5A;
    outportb(0x43, 0x00);
    return inportb(0x40);
}

void plat_delay(uint32_t cycles)
{
    uclock_t want;
    if (test_on && !real_test)
        return;
    want = uclock() + (uclock_t)((double)cycles * UCLOCKS_PER_SEC / 4772727.0);
    do
        maybe_present();
    while (uclock() < want);
    /* 기다린 만큼 원판 시계도 흐르지 않았던 셈: 틱 기준을 옮기지 않는다 (원판도 이 동안 틱이 흘렀다) */
}

void plat_bios_text(uint8_t ah, uint8_t al, uint16_t dx)
{
    __dpmi_regs r;
    if (gfx)
        return;
    memset(&r, 0, sizeof r);
    r.h.ah = ah;
    r.h.al = al;
    r.x.dx = dx;
    r.x.bx = 7;
    __dpmi_int(0x10, &r);
}

void plat_fatal(const char *msg)
{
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
    const char *ts = getenv("SCTEST");
    (void)argc;
    (void)argv;
    signal(SIGINT, on_break);
    uclock();
    if (ts)
        test_init(ts);
    real_test = getenv("SCREAL") != 0;
    no_sound = (ts != 0) || getenv("SCNOSND") != 0;
#ifdef SCVGA
    if (!getenv("SCCGA") && !scvga_load("SCVGA.DAT"))
        printf("SCVGA.DAT not found - running with CGA colours\n");
#endif
    if (!test_on)
        bios_mode(3);               /* 깨끗한 글자 화면에서 "색 모니터?" 물음 */
    kb_install();
    t_run0 = t0 = uclock();
    sc_init();
    sc_run();
    leave(0);
    return 0;
}
