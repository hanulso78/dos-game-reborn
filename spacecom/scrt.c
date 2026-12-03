/* ============================================================================
 *  scrt.c  -  Runtime for the translated code: memory init, BIOS/DOS emulation, ports, poll-point IRQs
 * ----------------------------------------------------------------------------
 *  Matches tools/emu.py action by action (with the same key script, registers and memory are equal at every poll).
 *
 *  Clock: the original runs PIT 0 at 910Hz, and in its own int 8 (0094) decrements seven time counters,
 *        advances the sound sequence, and chains to the BIOS int 8 once every 50 times.  The main loop never blocks,
 *        it only peeks at the counters, so the translated C injects interrupts only at 'poll points':
 *          - when a wait loop that only the timer can release goes around again (tools/polls.py)
 *          - int 16h spots (AH=0 until a key arrives, AH=1 once)
 *        At each poll: int 9 if there is a keyboard scan code, otherwise one tick + int 8 when plat_due allows it.
 *        The test build always allows (one tick per poll: deterministic), the DOS build only when a real 1/910 s has passed.
 *  Keyboard: the game's int 9 (032C) reads port 60h, sets the direction/fire bits, and chains to the BIOS int 9.
 *        The BIOS int 9 emulation puts the scan code into the BIOS keyboard buffer (read by int 16h).
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include "cpu.h"
#include "plat.h"
#ifdef SCVGA
#include "scvga.h"
#endif

uint8_t M[MEMSIZE];
#ifndef SCVGA
uint8_t cga_dirty[208];
#endif
reg16_t cpu_a, cpu_b, cpu_c, cpu_d;
uint16_t SI, DI, BP, SP, CS_, DS_, ES_, SS_;
int CF, ZF, SF, OF, DF, IF_;

uint32_t sc_ticks, sc_npoll, sc_nirq;
int sc_exitcode, sc_vmode;
uint8_t sc_port60, sc_cga_color;
void (*sc_poll_hook)(int irq);

#define MEMTOP 0x9FFF

extern const uint8_t sc_img[];
extern const uint32_t sc_img_len;
extern const uint16_t sc_img_regs[6];
extern const uint8_t sc_romfont[1024];
void sc_run_code(void);

static int tpend, kbuf = -1;
static int nint3da, npit;
static uint16_t bioskeys[16];
static int nbioskeys;
static int polled16;
static int k_ctrl, k_shift, k_alt;
static uint8_t port61;
static jmp_buf exit_jmp;

/* Scan code -> ASCII (same table as ASCII in tools/emu.py) */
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

void sc_init(void)
{
    static const char env[] = "PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0\x01\0C:\\SPACECOM.EXE";
    int n;
    make_ascii();
    memset(M, 0, sizeof M);
    memcpy(M + LOADSEG * 16, sc_img, sc_img_len);
    for (n = 0; n < 256; n++) {
        w16(n * 4, (uint16_t)(n * 4));
        w16(n * 4 + 2, BIOSSEG);
        M[BIOSSEG * 16 + n * 4] = 0xCD;
        M[BIOSSEG * 16 + n * 4 + 1] = (uint8_t)n;
        M[BIOSSEG * 16 + n * 4 + 2] = 0xCF;
        M[BIOSSEG * 16 + n * 4 + 3] = 0x90;
    }
    w16(0x410, 0x0021);
    w16(0x41A, 0x1E);
    w16(0x41C, 0x1E);
    w16(0x413, 640);
    M[0x449] = 3;
    w16(0x44A, 80);
    w16(0x463, 0x3D4);
    M[0xFFFFE] = 0xFC;
    memcpy(M + 0xFFA6E, sc_romfont, 1024);
    M[PSPSEG * 16] = 0xCD;
    M[PSPSEG * 16 + 1] = 0x20;
    w16(PSPSEG * 16 + 2, MEMTOP + 1);
    w16(PSPSEG * 16 + 0x2C, 0x0F00);
    memcpy(M + 0xF000, env, sizeof env);
    M[PSPSEG * 16 + 0x80] = 0;
    M[PSPSEG * 16 + 0x81] = 0x0D;
    AX = BX = CX = DX = SI = DI = BP = 0;
    CS_ = SEG(sc_img_regs[0]);
    SS_ = SEG(sc_img_regs[2]);
    SP = sc_img_regs[3];
    DS_ = ES_ = PSPSEG;
    CF = ZF = SF = OF = DF = 0;
    IF_ = 1;
    tpend = 0;
    kbuf = -1;
    nint3da = npit = 0;
    nbioskeys = 0;
    polled16 = 0;
    k_ctrl = k_shift = k_alt = 0;
    port61 = 0;
    sc_vmode = 3;
    sc_cga_color = 0x30;
    sc_ticks = sc_npoll = sc_nirq = 0;
    sc_port60 = 0;
    sc_exitcode = 0;
}

void sc_run(void)
{
    if (setjmp(exit_jmp))
        return;
    sc_run_code();
}

static void sc_exit(int code)
{
    sc_exitcode = code;
    longjmp(exit_jmp, 1);
}

/* ---- Errors ---- */
void sc_fault(uint32_t at, int why)
{
    char b[120];
    static const char *what[] = {"?", "divide error", "hlt", "fell into data", "int 19h (checksum)"};
    sprintf(b, "spacecom: %s at %05X (tick %lu)", what[why % 5], (unsigned)at, (unsigned long)sc_ticks);
    plat_fatal(b);
}



uint32_t sc_unknown(uint32_t key)
{
    char b[120];
    if (CS_ == BIOSSEG) {
        /* BIOS spot (F000:n*4 = "int n; iret"): the original chained to the old handler (int 8/9 chain) */
        uint16_t off = (uint16_t)(key - (uint32_t)(uint16_t)(BIOSSEG - LOADSEG) * 16), o;
        do_int(off >> 2);
        o = POP();
        CS_ = POP();
        SETFLAGS(POP());
        irq_leave();
        return KEY(CS_, o);
    }
    sprintf(b, "spacecom: jump to unknown %04X:%04X (tick %lu)", (unsigned)(CS_ - LOADSEG),
            (unsigned)(key - (uint32_t)(uint16_t)(CS_ - LOADSEG) * 16), (unsigned long)sc_ticks);
    plat_fatal(b);
    return 0;
}

/* ---- Poll points / IRQ ---- */
static int hooked(int n)
{
    return r16(n * 4 + 2) != BIOSSEG;
}

static void bios_key(uint8_t sc);

int sc_poll(void)
{
    sc_npoll++;
    if (kbuf < 0)
        kbuf = plat_key(sc_ticks);
    if (kbuf < 0 && !tpend && plat_due(sc_ticks + 1)) {
        sc_ticks++;
        tpend = 1;
        plat_tick(sc_ticks);
        kbuf = plat_key(sc_ticks);
    }
    if (sc_poll_hook)
        sc_poll_hook(kbuf >= 0 ? 9 : tpend ? 8 : 0);
    if (kbuf >= 0) {
        int k = kbuf;
        kbuf = -1;
        sc_port60 = (uint8_t)k;
        if (hooked(9))
            return 9;
        bios_key((uint8_t)k);
        return 0;
    }
    if (tpend) {
        tpend = 0;
        if (hooked(8))
            return 8;
    }
    return 0;
}

/* int 16h spot: poll first?  AH=0 (blocking read) always until a key arrives, AH=1 (peek) once when
 * there is no key (when the handler returns to this int, then it just proceeds) */
int sc_int16_poll(void)
{
    if (AH == 0 || AH == 0x10)
        return nbioskeys == 0;
    if (AH == 1 || AH == 0x11) {
        if (!nbioskeys && !polled16) {
            polled16 = 1;
            return 1;
        }
        polled16 = 0;
    }
    return 0;
}

void sc_delay(uint32_t cycles)
{
    plat_delay(cycles);
}

uint16_t irq_enter(int n, uint16_t ret_off)
{
    PUSH((uint16_t)(0x0002 | (IF_ << 9) | (DF << 10)));
    PUSH(CS_);
    PUSH(ret_off);
    IF_ = 0;
    sc_nirq++;
    CS_ = r16(n * 4 + 2);
    return r16(n * 4);
}

void irq_leave(void)
{
}

/* ---- BIOS int 9: scan code -> keyboard buffer (same as bios_key in tools/emu.py) ---- */
static void bios_key(uint8_t sc)
{
    uint8_t k = sc & 0x7F, a;
    int up = sc & 0x80;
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
    if (nbioskeys < 15)
        bioskeys[nbioskeys++] = (uint16_t)((k << 8) | a);
}

/* ---- Ports ---- */
void io_out(uint16_t port, uint8_t v)
{
    switch (port) {
    case 0x61:
        port61 = v;
        /* fall through */
    case 0x42:
    case 0x43:
        plat_sound(port, v);
        return;
    case 0x3D9:
        sc_cga_color = v;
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
    case 0x60: return sc_port60;
    case 0x61: return port61;
    case 0x40: return plat_pit();
    case 0x3DA:
        nint3da++;
        return (nint3da & 1) ? 0x09 : 0;
    case 0x21: return 0xB8;
    }
    return 0xFF;
}

/* ---- BIOS text (graphics modes 4/5): same as gchar in tools/emu.py ---- */
static void gchar(uint8_t ch, uint8_t attr, int count, int tty)
{
    int col = M[0x450], row = M[0x451], k, y, b;
    const uint8_t *glyph;
    if (tty) {
        if (ch == 13)
            col = 0;
        else if (ch == 10)
            row = row + 1 > 24 ? 24 : row + 1;
        else if (ch == 7)
            ;
        else if (ch == 8)
            col = col > 0 ? col - 1 : 0;
        else {
            gchar(ch, attr, 1, 0);
            col++;
            if (col >= 40) {
                col = 0;
                row = row + 1 > 24 ? 24 : row + 1;
            }
        }
        M[0x450] = (uint8_t)col;
        M[0x451] = (uint8_t)row;
        return;
    }
    if (sc_vmode != 4 && sc_vmode != 5)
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

static void int10(void)
{
    switch (AH) {
    case 0x00:
        sc_vmode = AL & 0x7F;
        M[0x449] = (uint8_t)sc_vmode;
        {
            uint32_t a;
            for (a = 0xB8000; a < 0xBC000; a++)
                MWB(a, 0);
        }
        sc_cga_color = 0x30;
        plat_mode(sc_vmode);
        break;
    case 0x0B:
        if (BH == 0)
            sc_cga_color = (uint8_t)((sc_cga_color & 0xE0) | (BL & 0x1F));
        else
            sc_cga_color = (uint8_t)((sc_cga_color & 0xDF) | ((BL & 1) << 5));
        break;
    case 0x0F:
        AX = (uint16_t)(0x2800 | sc_vmode);
        BX = 0;
        break;
    case 0x02:
        w16(0x450, DX);
        if (sc_vmode != 4 && sc_vmode != 5)
            plat_bios_text(AH, AL, DX);
        break;
    case 0x03:
        DX = r16(0x450);
        CX = 0x0607;
        break;
    case 0x09:
    case 0x0A:
    case 0x0E:
#ifdef SCVGA
        scvga_text(BL);
#endif
        if (AH == 0x0E && sc_vmode != 4 && sc_vmode != 5)
            plat_bios_text(AH, AL, DX);
        if (AH == 0x0E)
            gchar(AL, BL, 1, 1);
        else
            gchar(AL, BL, CX, 0);
#ifdef SCVGA
        scvga_text(-1);
#endif
        break;
    }
}

void do_int(int n)
{
    switch (n) {
    case 0x10: int10(); break;
    case 0x11: AX = 0x21; break;
    case 0x08: break;
    case 0x09: bios_key(sc_port60); break;
    case 0x16:
        if (AH == 0 || AH == 0x10) {
            int i;
            if (!nbioskeys) {
                sc_fault(0, 0);
                return;
            }
            AX = bioskeys[0];
            nbioskeys--;
            for (i = 0; i < nbioskeys; i++)
                bioskeys[i] = bioskeys[i + 1];
        } else if (AH == 1 || AH == 0x11) {
            if (nbioskeys) {
                AX = bioskeys[0];
                ZF = 0;
            } else
                ZF = 1;
        } else if (AH == 2)
            AL = (uint8_t)((k_ctrl ? 4 : 0) | (k_alt ? 8 : 0) | (k_shift ? 2 : 0));
        break;
    case 0x20: sc_exit(0); break;
    case 0x21:
        if (AH == 0x4C)
            sc_exit(AL);
        break;
    }
}


