/* ============================================================================
 *  bbrt.c  -  runtime of the translated code: memory setup, BIOS emulation, ports, virtual clock, poll points
 * ----------------------------------------------------------------------------
 *  Behaves step for step like tools/emu.py (with the same key script, registers and memory match at every poll).
 *
 *  Clock: the original (compiled BASIC) runs at CPU speed.  The translated code adds 8088 clocks per block
 *        to bb_cyc and counts when PIT 0 fires (bb_next) on this virtual clock.  Interrupts only at poll points:
 *          - int 16h sites (INKEY$ = AH 1, wait for key = AH 0)
 *          - music wait loops (runtime 015B:0707, time is advanced to the next tick)
 *        The int 8 vector is the BIOS at first (F000:1000: saves AX/DX/DS, increments 0040:006C, int 1Ch);
 *        while music (PLAY) plays it is the runtime's handler (PIT at 32x, int F0 = old int 8 every 32nd time).
 *  Keyboard: the game does not hook int 9 -> at each poll, scan codes up to that tick go into the BIOS key buffer.
 *  Screen: text mode before the title, CGA mode 4 for the game.  The runtime uses int 10h for mode/cursor/clear/text.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include "cpu.h"
#include "plat.h"
#ifdef BBVGA
#include "bbvga.h"
#endif

uint8_t M[MEMSIZE];
#ifndef BBVGA
uint8_t cga_dirty[256];
#endif
reg16_t cpu_a, cpu_b, cpu_c, cpu_d;
uint16_t SI, DI, BP, SP, CS_, DS_, ES_, SS_;
int CF, ZF, SF, OF, DF, IF_;

uint64_t bb_cyc;
uint32_t bb_ticks, bb_npoll, bb_nirq, bb_spins;
int bb_exitcode, bb_vmode;
uint8_t bb_port60, bb_cga_color;
void (*bb_poll_hook)(int irq);

#define MEMTOP 0x9FFF
/* where the BIOS int 8 stub lives (same address as INT8_CODE in tools/emu.py) */
#define INT8_OFF 0x1000
#define INT8_RET 0x1015

extern const uint8_t bb_img[];
extern const uint32_t bb_img_len;
extern const uint16_t bb_img_regs[6];
extern const uint8_t bb_romfont[1024];
void bb_run_code(void);

static int k_ctrl, k_shift, k_alt;
static int polled16;
static uint8_t port61;
static uint32_t n3da;
static uint64_t bb_next;                /* next PIT 0 interrupt (bb_cyc) */
static uint32_t pit_div[3];             /* 0 = 65536 */
static int pit_lohi[3], pit_access[3];
static uint32_t pit_latch[3];
static jmp_buf exit_jmp;

/* scan code -> ASCII (same table as ASCII in tools/emu.py) */
static uint8_t ascii_of[128];

static void make_ascii(void)
{
    static const char *rows[4] = {"1234567890-=", "qwertyuiop[]", "asdfghjkl;'`", "\\zxcvbnm,./"};
    static const int base[4] = {2, 0x10, 0x1E, 0x2B};
    int r, k;
    memset(ascii_of, 0, sizeof ascii_of);
    for (r = 0; r < 4; r++)
        for (k = 0; rows[r][k]; k++)
            ascii_of[base[r] + k] = (uint8_t)rows[r][k];
    ascii_of[0x01] = 27;
    ascii_of[0x0E] = 8;
    ascii_of[0x0F] = 9;
    ascii_of[0x1C] = 13;
    ascii_of[0x39] = 32;
}

static void w16(uint32_t a, uint16_t v)
{
    M[a] = (uint8_t)v;
    M[a + 1] = (uint8_t)(v >> 8);
}

static uint16_t r16(uint32_t a)
{
    return (uint16_t)(M[a] | M[a + 1] << 8);
}

static uint32_t period(int ch)
{
    return (pit_div[ch] ? pit_div[ch] : 0x10000u) * 4u;
}

static void text_clear(void)
{
    uint32_t a;
    for (a = 0xB8000; a < 0xBC000; a += 2) {
        MWB(a, 0x20);
        MWB(a + 1, 0x07);
    }
}

void bb_init(void)
{
    static const char env[] = "PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0\x01\0C:\\BBABIES.EXE";
    /* push ax; push dx; push ds; xor ax,ax; mov ds,ax; inc word [46C]; jnz +4; inc word [46E];
     * sub ax,ax; int 1Ch; pop ds; pop dx; pop ax; iret  (this code is not run; bb_unknown emulates it) */
    static const uint8_t int8_code[] = {0x50, 0x52, 0x1E, 0x33, 0xC0, 0x8E, 0xD8, 0xFF, 0x06, 0x6C, 0x04, 0x75, 0x04,
                                        0xFF, 0x06, 0x6E, 0x04, 0x2B, 0xC0, 0xCD, 0x1C, 0x1F, 0x5A, 0x58, 0xCF};
    int n;
    make_ascii();
    memset(M, 0, sizeof M);
    memcpy(M + LOADSEG * 16, bb_img, bb_img_len);
    for (n = 0; n < 256; n++) {
        w16(n * 4, (uint16_t)(n * 4));
        w16(n * 4 + 2, BIOSSEG);
        M[BIOSSEG * 16 + n * 4] = 0xCD;
        M[BIOSSEG * 16 + n * 4 + 1] = (uint8_t)n;
        M[BIOSSEG * 16 + n * 4 + 2] = 0xCF;
        M[BIOSSEG * 16 + n * 4 + 3] = 0x90;
    }
    memcpy(M + BIOSSEG * 16 + INT8_OFF, int8_code, sizeof int8_code);
    w16(8 * 4, INT8_OFF);
    w16(0x410, 0x0021);
    w16(0x41A, 0x1E);
    w16(0x41C, 0x1E);
    w16(0x413, 640);
    M[0x449] = 3;
    w16(0x44A, 80);
    w16(0x463, 0x3D4);
    M[0xFFFFE] = 0xFC;
    memcpy(M + 0xFFA6E, bb_romfont, 1024);
    M[PSPSEG * 16] = 0xCD;
    M[PSPSEG * 16 + 1] = 0x20;
    w16(PSPSEG * 16 + 2, MEMTOP + 1);
    w16(PSPSEG * 16 + 0x2C, 0x0F00);
    memcpy(M + 0xF000, env, sizeof env);
    M[PSPSEG * 16 + 0x80] = 0;
    M[PSPSEG * 16 + 0x81] = 0x0D;
    AX = BX = CX = DX = SI = DI = BP = 0;
    CS_ = SEG(bb_img_regs[0]);
    SS_ = SEG(bb_img_regs[2]);
    SP = bb_img_regs[3];
    DS_ = ES_ = PSPSEG;
    CF = ZF = SF = OF = DF = 0;
    IF_ = 1;
    k_ctrl = k_shift = k_alt = 0;
    polled16 = 0;
    port61 = 0;
    n3da = 0;
    memset(pit_div, 0, sizeof pit_div);
    memset(pit_lohi, 0, sizeof pit_lohi);
    memset(pit_access, 0, sizeof pit_access);
    memset(pit_latch, 0, sizeof pit_latch);
    bb_cyc = 0;
    bb_next = period(0);
    bb_vmode = 3;
    bb_cga_color = 0x30;
    bb_ticks = bb_npoll = bb_nirq = bb_spins = 0;
    bb_port60 = 0;
    bb_exitcode = 0;
    text_clear();
}

void bb_run(void)
{
    if (setjmp(exit_jmp))
        return;
    bb_run_code();
}

static void bb_exit(int code)
{
    bb_exitcode = code;
    longjmp(exit_jmp, 1);
}

/* ---- errors ---- */
void bb_fault(uint32_t at, int why)
{
    char b[120];
    static const char *what[] = {"?", "divide error", "hlt", "fell into data", "int 19h"};
    sprintf(b, "bbabies: %s at %05X (tick %lu)", what[why % 5], (unsigned)at, (unsigned long)bb_ticks);
    plat_fatal(b);
}

static uint32_t do_iret(void)
{
    uint16_t o = POP();
    CS_ = POP();
    SETFLAGS(POP());
    return KEY(CS_, o);
}

/* control flow that left the translated code: emulate the BIOS area (F000) */
uint32_t bb_unknown(uint32_t key)
{
    char b[120];
    uint32_t lin = (uint32_t)CS_ * 16 + (uint16_t)(key - (uint32_t)(uint16_t)(CS_ - LOADSEG) * 16);
    if (lin >= BIOSSEG * 16 && lin < BIOSSEG * 16 + 0x400 && (lin & 3) == 0 && CS_ == BIOSSEG) {
        /* BIOS vector stubs "int n / iret" */
        do_int((int)((lin - BIOSSEG * 16) >> 2));
        return do_iret();
    }
    if (CS_ == BIOSSEG && lin == BIOSSEG * 16 + INT8_OFF) {
        uint16_t t;
        PUSH(AX);
        PUSH(DX);
        PUSH(DS_);
        AX = 0;
        DS_ = 0;
        t = (uint16_t)(r16(0x46C) + 1);
        w16(0x46C, t);
        if (!t)
            w16(0x46E, (uint16_t)(r16(0x46E) + 1));
        /* sub ax,ax -> ZF PF, int 1Ch */
        PUSH((uint16_t)(0x0046 | (DF << 10)));
        PUSH(BIOSSEG);
        PUSH(INT8_RET);
        IF_ = 0;
        CS_ = r16(0x1C * 4 + 2);
        return KEY(CS_, r16(0x1C * 4));
    }
    if (CS_ == BIOSSEG && lin == BIOSSEG * 16 + INT8_RET) {
        DS_ = POP();
        DX = POP();
        AX = POP();
        return do_iret();
    }
    if (key == KEY(PSPSEG, 0))
        bb_exit(0);
    sprintf(b, "bbabies: jump to unknown %04X:%04X (tick %lu)", (unsigned)CS_,
            (unsigned)(lin - (uint32_t)CS_ * 16), (unsigned long)bb_ticks);
    plat_fatal(b);
    return 0;
}

/* ---- interrupts ---- */
uint16_t irq_enter(int n, uint16_t ret_off)
{
    PUSH((uint16_t)(0x0002 | (IF_ << 9) | (DF << 10)));
    PUSH(CS_);
    PUSH(ret_off);
    IF_ = 0;
    CS_ = r16(n * 4 + 2);
    return r16(n * 4);
}

void irq_leave(void)
{
}

/* int n (other than BIOS/DOS services): emulate if the vector is still the BIOS one, else really go through the vector */
uint32_t bb_int(int n, uint16_t ret_off)
{
    if (r16(n * 4 + 2) == BIOSSEG && r16(n * 4) == n * 4) {
        do_int(n);
        return KEY(CS_, ret_off);
    }
    {
        uint16_t ip = irq_enter(n, ret_off);
        return KEY(CS_, ip);
    }
}

/* ---- BIOS int 9: scan code -> key buffer 0040:001E-003D (same as bios_key in tools/emu.py) ---- */
static void bios_key(uint8_t sc)
{
    uint8_t k = sc & 0x7F, a;
    int up = sc & 0x80;
    uint16_t tail, nt;
    if (k == 0x1D) {
        k_ctrl = !up;
        return;
    }
    if (k == 0x2A || k == 0x36) {
        k_shift = !up;
        return;
    }
    if (k == 0x38) {
        k_alt = !up;
        return;
    }
    if (up || k == 0x3A || k == 0x45 || k == 0x46)
        return;
    a = ascii_of[k];
    if (k_alt)
        a = 0;
    else if (k_ctrl)
        a = (a >= 'a' && a <= 'z') ? (uint8_t)(a - 0x60) : a == 13 ? 10 : 0;
    else if (k_shift && a >= 'a' && a <= 'z')
        a = (uint8_t)(a - 0x20);
    tail = r16(0x41C);
    nt = (uint16_t)(tail + 2 >= 0x3E ? 0x1E : tail + 2);
    if (nt == r16(0x41A))
        return;                 /* full (the BIOS would beep) */
    w16(0x400 + tail, (uint16_t)((k << 8) | a));
    w16(0x41C, nt);
}

/* ---- poll point: passing time + keys + PIT 0 interrupt ---- */
int bb_poll(int wait)
{
    int k, irq = 0;
    uint32_t t;
    bb_npoll++;
    if (wait && bb_cyc < bb_next)
        bb_cyc = bb_next;
    plat_pace(bb_cyc);
    t = (uint32_t)(bb_cyc >> BB_TICK_SHIFT);
    while (bb_ticks < t) {
        bb_ticks++;
        plat_tick(bb_ticks);
    }
    while ((k = plat_key(bb_ticks)) >= 0) {
        bb_port60 = (uint8_t)k;
        bios_key((uint8_t)k);
    }
    if (IF_ && bb_cyc >= bb_next) {
        bb_next += period(0);
        bb_nirq++;
        irq = 8;
    }
    if (bb_poll_hook)
        bb_poll_hook(irq);
    return irq;
}

/* int 16h site: AH=0 with an empty buffer polls until a key arrives (advancing time),
 * AH=1 polls once (injecting any PIT 0 interrupt that came due) */
int bb_int16_poll(void)
{
    int empty = r16(0x41A) == r16(0x41C);
    if (AH == 0 || AH == 0x10) {
        if (!empty)
            return 0;
        if (bb_cyc < bb_next)
            bb_cyc = bb_next;
        else
            bb_cyc = (bb_cyc | ((1u << BB_TICK_SHIFT) - 1)) + 1;
        return 1;
    }
    if (AH == 1 || AH == 0x11) {
        if (!polled16) {
            polled16 = 1;
            return 1;
        }
        polled16 = 0;
    }
    return 0;
}

void bb_spin(uint32_t n)
{
    bb_spins += n;
}

/* ---- ports ---- */
static void pit_write(int ch, uint8_t v)
{
    int acc = pit_access[ch];
    if (acc == 1)
        pit_div[ch] = v;
    else if (acc == 2)
        pit_div[ch] = (uint32_t)v << 8;
    else {
        if (!pit_lohi[ch]) {
            pit_latch[ch] = v;
            pit_lohi[ch] = 1;
            return;
        }
        pit_div[ch] = pit_latch[ch] | ((uint32_t)v << 8);
        pit_lohi[ch] = 0;
    }
    if (ch == 0)
        bb_next = bb_cyc + period(0);
    else if (ch == 2)
        plat_sound((uint16_t)pit_div[2], (port61 & 3) == 3);
}

void io_out(uint16_t port, uint8_t v)
{
    switch (port) {
    case 0x3D9:
        bb_cga_color = v;
        return;
    case 0x43: {
        int ch = v >> 6;
        if (ch < 3 && (v & 0x30)) {
            pit_access[ch] = (v >> 4) & 3;
            pit_lohi[ch] = 0;
        }
        return;
    }
    case 0x40:
    case 0x41:
    case 0x42:
        pit_write(port - 0x40, v);
        return;
    case 0x61:
        port61 = v;
        plat_sound((uint16_t)pit_div[2], (port61 & 3) == 3);
        return;
    }
}

void io_outw(uint16_t port, uint16_t v)
{
    io_out(port, (uint8_t)v);
    io_out((uint16_t)(port + 1), (uint8_t)(v >> 8));
}

uint8_t io_in(uint16_t port)
{
    switch (port) {
    case 0x60: return bb_port60;
    case 0x61: return port61;
    case 0x40: return 0x5A;
    case 0x21: return 0xB8;
    case 0x3DA: return (++n3da & 1) ? 0x09 : 0x00;
    }
    return 0xFF;
}

/* ---- text modes (0-3): B800 characters+attributes ---- */
static int is_text(void)
{
    return bb_vmode <= 3 || bb_vmode == 7;
}

static int text_cols(void)
{
    return bb_vmode <= 1 ? 40 : 80;
}

static void text_put(int col, int row, uint8_t ch, int attr)
{
    uint32_t a = 0xB8000 + (uint32_t)(row * text_cols() + col) * 2;
    MWB(a, ch);
    if (attr >= 0)
        MWB(a + 1, (uint8_t)attr);
}

/* ---- BIOS text in graphics modes 4/5: same as gchar in tools/emu.py ---- */
static void gchar(uint8_t ch, uint8_t attr, int count)
{
    int col = M[0x450], row = M[0x451], k, y, b;
    const uint8_t *glyph;
    if (bb_vmode != 4 && bb_vmode != 5)
        return;
    glyph = M + 0xFFA6E + (ch & 0x7F) * 8;
    for (k = 0; k < count; k++) {
        int x = col + k;
        if (x >= 40)
            break;
        for (y = 0; y < 8; y++) {
            uint8_t g = glyph[y];
            uint16_t v = 0;
            int py = row * 8 + y;
            uint32_t a = 0xB8000 + (py & 1) * 0x2000 + (py >> 1) * 80 + x * 2;
            for (b = 0; b < 8; b++)
                if (g >> (7 - b) & 1)
                    v |= (uint16_t)((attr & 3) << (14 - 2 * b));
            if (attr & 0x80)
                v ^= (uint16_t)(M[a] << 8 | M[a + 1]);
            MWB(a, (uint8_t)(v >> 8));
            MWB(a + 1, (uint8_t)v);
        }
    }
}

static void tty(uint8_t ch, uint8_t attr)
{
    int col = M[0x450], row = M[0x451];
    int cols = is_text() ? text_cols() : 40;
    if (ch == 13)
        col = 0;
    else if (ch == 10)
        row = row + 1 > 24 ? 24 : row + 1;
    else if (ch == 7)
        ;
    else if (ch == 8)
        col = col > 0 ? col - 1 : 0;
    else {
        if (is_text())
            text_put(col, row, ch, -1);
        else
            gchar(ch, attr, 1);
        if (++col >= cols) {
            col = 0;
            row = row + 1 > 24 ? 24 : row + 1;
        }
    }
    M[0x450] = (uint8_t)col;
    M[0x451] = (uint8_t)row;
}

/* AH=06/07 scroll window up/down (AL lines, 0 = clear), fill attribute BH (graphics modes: raw byte) */
static void scroll(int up)
{
    int r0 = CH, c0 = CL, r1 = DH, c1 = DL, n = AL, r, c;
    int rows = 25, cols = is_text() ? text_cols() : 40;
    if (r1 >= rows)
        r1 = rows - 1;
    if (c1 >= cols)
        c1 = cols - 1;
    if (r0 > r1 || c0 > c1)
        return;
    if (n == 0 || n > r1 - r0)
        n = r1 - r0 + 1;
    for (r = 0; r <= r1 - r0; r++) {
        int dst = up ? r0 + r : r1 - r;
        int src = up ? dst + n : dst - n;
        int blank = up ? src > r1 : src < r0;
        for (c = c0; c <= c1; c++) {
            if (is_text()) {
                uint32_t d = 0xB8000 + (uint32_t)(dst * cols + c) * 2;
                if (blank) {
                    MWB(d, 0x20);
                    MWB(d + 1, BH);
                } else {
                    uint32_t s = 0xB8000 + (uint32_t)(src * cols + c) * 2;
                    MWB(d, M[s]);
                    MWB(d + 1, M[s + 1]);
                }
            } else {
                int y;
                for (y = 0; y < 8; y++) {
                    int pd = dst * 8 + y, ps = src * 8 + y;
                    uint32_t d = 0xB8000 + (pd & 1) * 0x2000 + (pd >> 1) * 80 + c * 2;
                    uint32_t s = 0xB8000 + (ps & 1) * 0x2000 + (ps >> 1) * 80 + c * 2;
                    MWB(d, blank ? BH : M[s]);
                    MWB(d + 1, blank ? BH : M[s + 1]);
                }
            }
        }
    }
}

static void int10(void)
{
    switch (AH) {
    case 0x00:
        bb_vmode = AL & 0x7F;
        M[0x449] = (uint8_t)bb_vmode;
        w16(0x44A, (uint16_t)((bb_vmode <= 1 || bb_vmode == 4 || bb_vmode == 5) ? 40 : 80));
        w16(0x450, 0);
        if (is_text())
            text_clear();
        else {
            uint32_t a;
            for (a = 0xB8000; a < 0xBC000; a++)
                MWB(a, 0);
        }
        bb_cga_color = (uint8_t)(bb_vmode == 6 ? 0x3F : 0x30);
        plat_mode(bb_vmode);
        break;
    case 0x01:
        w16(0x460, CX);
        break;
    case 0x02:
        w16(0x450, DX);
        break;
    case 0x03:
        DX = r16(0x450);
        CX = r16(0x460);
        break;
    case 0x05:
        M[0x462] = AL;
        break;
    case 0x06:
    case 0x07:
        scroll(AH == 0x06);
        break;
    case 0x08:
        if (is_text()) {
            uint32_t a = 0xB8000 + (uint32_t)(M[0x451] * text_cols() + M[0x450]) * 2;
            AL = M[a];
            AH = M[a + 1];
        } else
            AX = 0;
        break;
    case 0x09:
    case 0x0A:
        if (is_text()) {
            int col = M[0x450], row = M[0x451], k, cols = text_cols();
            for (k = 0; k < CX; k++) {
                int p = row * cols + col + k;
                if (p >= 25 * cols)
                    break;
                text_put(p % cols, p / cols, AL, AH == 0x09 ? BL : -1);
            }
        } else
            gchar(AL, BL, CX);
        break;
    case 0x0B:
        if (BH == 0)
            bb_cga_color = (uint8_t)((bb_cga_color & 0xE0) | (BL & 0x1F));
        else
            bb_cga_color = (uint8_t)((bb_cga_color & 0xDF) | ((BL & 1) << 5));
        break;
    case 0x0E:
        tty(AL, BL);
        break;
    case 0x0F:
        AX = (uint16_t)((r16(0x44A) << 8) | bb_vmode);
        BH = M[0x462];
        break;
    }
}

void do_int(int n)
{
    switch (n) {
    case 0x10: int10(); break;
    case 0x11: AX = 0x21; break;
    case 0x12: AX = 640; break;
    case 0x16:
        if (AH == 0 || AH == 0x10) {
            uint16_t h = r16(0x41A);
            if (h == r16(0x41C)) {
                bb_fault(0, 0);
                return;
            }
            AX = r16(0x400 + h);
            w16(0x41A, (uint16_t)(h + 2 >= 0x3E ? 0x1E : h + 2));
        } else if (AH == 1 || AH == 0x11) {
            uint16_t h = r16(0x41A);
            if (h != r16(0x41C)) {
                AX = r16(0x400 + h);
                ZF = 0;
            } else
                ZF = 1;
        } else if (AH == 2)
            AL = (uint8_t)((k_ctrl ? 4 : 0) | (k_alt ? 8 : 0) | (k_shift ? 2 : 0));
        break;
    case 0x20: bb_exit(0); break;
    case 0x21:
        if (AH == 0x4C)
            bb_exit(AL);
        break;
    }
}
