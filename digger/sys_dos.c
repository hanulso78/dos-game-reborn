/* ============================================================================
 *  sys_dos.c  -  도스(djgpp) 플랫폼: 원본이 하드웨어를 만지던 곳
 * ----------------------------------------------------------------------------
 *  화면    원본은 CGA 320x200 4 색(B800)에 바로 그렸다.  cga[] 를 VGA 모드 13h 로
 *          풀어 보여 준다.  색은 흉내 낸 CGA 색 선택 레지스터(3D9)를 따른다
 *          (로더의 int 10h 0Bh 도 여기로 온다).
 *  자판    인터럽트 9 를 게임이 걸면 보호 모드 처리기에서 포트 60h 를 읽어
 *          kbd_isr() 로 넘긴다 (원본 0E48).
 *  타이머  인터럽트 8 에 이어 건다(chain).  게임이 걸었을 때는 timer_isr()
 *          (원본 0397: 스피커 펄스, 소리 한 걸음)를 부른다.  게임은 PIT 0 의
 *          속도를 바꾸므로 BIOS 시계도 따라 빨라지지만, 난수가 쓰는 BIOS 틱은
 *          원본처럼 게임이 타이머를 건 순간의 값으로 멈춰 보인다.
 *  스피커  PIT 채널 2, 포트 61h, PIT 채널 0 속도는 실제 포트로 보낸다.
 *  빠르기  원본의 빈 고리(023F: 100 번 도는 고리 한 단위)와 일의 양(그린 수 x 5
 *          단위)을 XT 의 시간으로 바꿔 기다린다.  한 단위 = xt_unit_us / speed.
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

/* ---- 흉내 낸 CGA 레지스터 ---------------------------------------------------- */
static u8 cga_mode = 0x0a, cga_colsel = 0x30, bios_pal = 0x30;
static int pal_dirty = 1;

/* ---- PIT 0 ------------------------------------------------------------------ */
static volatile u32 pit0_div = 65536;
static int pit0_hi;
static u8 pit0_lo;
volatile u32 pit_clock;                 /* 지금까지 흐른 PIT 클록 (1193182 Hz) */

/* ---- 시간 -------------------------------------------------------------------
 * CPU 빠르기와 상관없이 일정한 빠르기: PIT 채널 0 을 시계로 쓴다.
 * 게임은 채널 0 을 모드 3 (0x36) 으로 두는데, 모드 3 은 카운터가 두 번씩 내려가 읽기가
 * 번거로워 하드웨어에는 모드 2 (0x34) 로 보낸다 (인터럽트 주기는 같다).
 * 지금 시각 = 인터럽트마다 더한 클록 + 이번 주기 안에서 흐른 카운트.
 */
static u32 pit_now(void)
{
    u32 c, cnt, div, el;
    u8 lo, hi, irr;
    disable();
    outportb(0x43, 0x00);               /* 채널 0 카운터 잡기 */
    lo = inportb(0x40);
    hi = inportb(0x40);
    outportb(0x20, 0x0a);               /* PIC IRR: 아직 처리 안 된 인터럽트 0? */
    irr = inportb(0x20);
    c = pit_clock;
    div = pit0_div;
    enable();
    cnt = lo | (hi << 8);
    if (cnt == 0 || cnt > div)
        cnt = div;
    el = div - cnt;
    if ((irr & 1) && el < div / 2)      /* 한 바퀴 돌았는데 아직 더하지 않았다 */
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

/* ---- 포트 ------------------------------------------------------------------- */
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
    case 0x3d5:                         /* CRTC 가로 위치 (Ctrl+화살표): VGA 에는 보내지 않는다 */
    case 0x3f2:                         /* 디스켓 모터 */
        break;
    case 0x43:
        if ((v & 0xc0) == 0) {
            pit0_hi = 0;
            if ((v & 0x0e) == 0x06)     /* 채널 0 모드 3 -> 모드 2 (읽기 좋게, 주기는 같다) */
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

static int started;                     /* sys_startup 뒤 (그 전은 글자 모드) */
static int raw_mode;                    /* 모드 13h 를 바로 쓰는 중 (로더의 VGA 첫 그림) */
static int cga_view = 1;                /* 개선판: 게임 밖(로더)은 CGA 화면을 그대로 */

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

/* ---- 인터럽트 ------------------------------------------------------------- */
static void kbd_handler(void)
{
    u8 sc = inportb(0x60), v = inportb(0x61);
    outportb(0x61, v | 0x80);
    outportb(0x61, v);
    last_sc = sc;
    outportb(0x20, 0x20);
    kbd_isr(sc);
}

/* 타이머: BIOS 로 넘기지 않는다 (게임이 PIT 를 빠르게 돌리면 실모드 전환이 너무 잦다).
   BIOS 시계(0040:006C)는 여기서 18.2 Hz 로 올려 준다. */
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
    outportb(0x43, 0x36);               /* BIOS 빠르기, 모드 3 으로 */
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

/* ---- 화면 ------------------------------------------------------------------ */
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
    if (!(cga_mode & 8))                /* 화면 꺼짐 */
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
/* 개선판: 256색 화면을 합성해 VGA 에 */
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
    /* 화면을 먼저 합성한다 (편집기 판은 그리면서 흙 팔레트를 고른다) */
    if (cga_view) {                     /* 로더 화면: CGA 네 색의 뜻을 읽어 256색으로 (vga_ui.c) */
        vga_uiview(frame, ld_ev.active);
        if (ld_ev.active)
            vga_ldview(frame);
    } else
        vga_compose(frame);
    vga_palette(newpal, (cga_mode & 8) && !cga_view ? cga_colsel : 0);
    if (cga_view && !ld_ev.active)
        vga_uipalette(newpal);          /* 로더 화면: 192..255 를 로더 색으로 */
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
/* CGA 메모리를 VGA 에 (바뀐 바이트만) */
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
        /* 한 줄 80 바이트를 4 바이트씩 견준다 */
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

/* ---- 빠르기 ----------------------------------------------------------------
 * 원본은 기계가 빠르면 빨라졌다.  여기서는 원본이 시간을 쓰던 곳마다 "XT 에서 걸렸을
 * 시간 / speed" 만큼 마감 시각을 뒤로 미루고, PIT 시계로 그 시각까지 기다린다:
 *   023F 빈 고리 한 단위       8088 에서 100 x 약 100 클록 = 2 ms (XT 한 틀 = 40 단위 = 80 ms)
 *   그린 것 하나(incpenalty)   원본은 일이 8 보다 적으면 (8-일)x5 단위를 채웠다 = 5 단위
 * 마감 시각을 이어 쌓으므로 그리는 데 걸린 시간은 빠르기에 끼지 않는다.
 */
#define XT_UNIT_US 2000                 /* 8088: 고리 한 바퀴 약 100 클록 (8비트 버스, 명령 가져오기 포함) */
int speed_x10 = 15;                     /* XT 의 몇 배 (x10).  로더의 "1.5 XT" */
int speed_extra_ms;                     /* 로더 F2/F4 */
static u32 deadline;
static int deadline_ok;

static u32 unit_us(u32 n)
{
    return (u32)((u64)n * XT_UNIT_US * 10 / speed_x10);
}

/* 마감 시각을 us 만큼 미루고 거기까지 기다린다 (너무 뒤졌으면 지금부터 다시) */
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
    /* 66E1 안의 빈 고리 (n 번, 8088 에서 한 번 약 20 클록 = 4.2 us) */
    advance((u32)((u64)n * 42 / speed_x10));
}

void sys_pulse(u16 n)
{
    /* 스피커 펄스: loop $ 한 번 = 8088 에서 17 클록 = 3.56 us (인터럽트 안) */
    u32 t = pit_now() + (u32)n * 425 / 100;
    while ((i32)(pit_now() - t) < 0)
        ;
}

void sys_idle(void)
{
    sys_present(0);
    ld_poll();
}

/* 틀 자리: 일의 양(그린 수)만큼 시간을 쓴다 */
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

/* ---- 시작과 끝 -------------------------------------------------------------- */
void sys_startup(void)
{
    __dpmi_regs r;
    outportb(0x43, 0x34);               /* PIT 0: 모드 2, 65536 (BIOS 빠르기) */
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

/* ---- 시험 모드: DIGTEST=스크립트 ------------------------------------------------
 *   줄: "<틀> key <스캔코드16진>"  "<틀> shot <이름>"  "<틀> quit"
 *   틀 = sys_point 를 지난 수 (게임 틀, 타이틀 걸음).  화면은 이름.BMP (320x200 8비트)
 */
static struct { int f; char op; int v; char name[12]; } tscr[512];
static int ntscr, tpos, tframe, testmode;
static FILE *tlog;
/* 로더 키: "b key <bioskey 16진>"  "b shot <이름>"  "b quit" - bioskey 가 차례로 쓴다 */
static struct { char op; int v; char name[12]; } bscr[256];
static int nbscr, bpos, bpeeked;

static void save_bmp(const char *name)
{
    static u8 hdr[54 + 1024];
    char fn[20];
    FILE *f;
    int y, i;
    u32 sz = 54 + 1024 + 64000;
    if (!started) {                     /* 글자 모드: 화면 글자를 이름.TXT 로 */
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

/* sys_point 마다 부른다 */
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

/* ---- 로더 ------------------------------------------------------------------- */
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
    r.x.ax = 0x1a00;                    /* 디스플레이 조합 (VGA BIOS 만 AL=1A) */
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
    outportb(0x42, 0x36);               /* 약 880 Hz */
    outportb(0x42, 0x05);
    outportb(0x61, inportb(0x61) | 3);
    sys_delay_ms(120);
    outportb(0x61, inportb(0x61) & 0xfc);
}

long biostime0(void)
{
    return (long)_farpeekl(_dos_ds, 0x46c);
}

/* 시험 모드의 로더 키: 찍기/끝내기는 하고, 키면 그 값 */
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

/* 자판 버퍼 비우기 (시험 모드: 이미 본(bioskey(1)) 키만 버린다) */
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

/* findfirst/findnext (보통 파일) */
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

/* 글자 화면 80x25 (글자, 속성) 을 바로 쓴다 (로더 도움말) */
void sys_textscreen(const u8 *cells)
{
    dosmemput(cells, 4000, 0xb8000);
}
