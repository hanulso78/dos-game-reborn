/* ============================================================================
 *  bbrt.c  -  runtime for the translated code: memory init, BIOS/DOS emulation, ports, poll-point IRQs
 * ----------------------------------------------------------------------------
 *  Behaves step for step like tools/emu.py (same key script -> same registers and memory at every poll).
 *
 *  Clock:
 *   BALL  - the original sets [abc4]=1 in int 1Ch (18.2Hz) and a wait loop waits for it.
 *           The translated C cannot take interrupts at arbitrary moments, so they are injected
 *           only at 'poll points' (that wait loop): if nothing is pending, one tick elapses (plat_tick: the
 *           DOS build syncs to real time here) and the timer IRQ becomes pending.  A pending scan code gets int 9 first.
 *   SELECT- hooks no interrupts; it waits on the BIOS clock (int 1Ah) and BIOS keyboard (int 16h).
 *           Each int 1Ah read and each 'no key' int 16h advances one tick (bb_selpoll).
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
reg16_t cpu_a, cpu_b, cpu_c, cpu_d;
uint16_t SI, DI, BP, SP, CS_, DS_, ES_, SS_;
int CF, ZF, SF, OF, DF, IF_;

uint32_t bb_ticks, bb_npoll, bb_nirq;
int bb_game, bb_exitcode, bb_vmode;
uint8_t bb_port60, bb_cga_mode, bb_cga_color;
void (*bb_poll_hook)(int irq);

#define MEMTOP 0x9FFF

extern const uint8_t bb_img_ball[], bb_img_sel[];
extern const uint32_t bb_img_ball_len, bb_img_sel_len;
extern const uint16_t bb_img_ball_regs[6], bb_img_sel_regs[6];
extern const uint8_t bb_romfont[1024];
void bb_run_ball(void);
void bb_run_sel(void);

static uint16_t memfree;
static FILE *handles[32];
static int tpend, kbuf = -1;
static int nint3da;
static uint32_t dta;
static uint16_t bioskeys[64];
static int nbioskeys;
static int sel16;            /* was the previous clock-related call a keyless int 16h/01 */
static jmp_buf exit_jmp;

/* scan code -> ASCII (same table as tools/emu.py ASCII) */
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

void bb_init(int game)
{
    const uint8_t *img = game ? bb_img_ball : bb_img_sel;
    uint32_t len = game ? bb_img_ball_len : bb_img_sel_len;
    const uint16_t *rg = game ? bb_img_ball_regs : bb_img_sel_regs;
    static const char env[] = "PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0\x01\0C:\\";
    int n;
    bb_game = game;
    make_ascii();
    memset(M, 0, sizeof M);
    memcpy(M + LOADSEG * 16, img, len);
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
    memcpy(M + 0xFFA6E, bb_romfont, 1024);
    /* PSP, environment, empty command tail */
    M[PSPSEG * 16] = 0xCD;
    M[PSPSEG * 16 + 1] = 0x20;
    w16(PSPSEG * 16 + 2, MEMTOP + 1);
    w16(PSPSEG * 16 + 0x2C, 0x0F00);
    memcpy(M + 0xF000, env, sizeof env - 1);
    strcpy((char *)M + 0xF000 + sizeof env - 1, game ? "BALL.EXE" : "SELECT.EXE");
    M[PSPSEG * 16 + 0x80] = 0;
    M[PSPSEG * 16 + 0x81] = 0x0D;
    AX = BX = CX = DX = SI = DI = BP = 0;
    CS_ = SEG(rg[0]);
    SS_ = SEG(rg[2]);
    SP = rg[3];
    DS_ = ES_ = PSPSEG;
    CF = ZF = SF = OF = DF = 0;
    IF_ = 1;
    memfree = (uint16_t)(LOADSEG + rg[5] + rg[4] + 0x100);
    for (n = 0; n < 32; n++)
        if (handles[n]) {
            fclose(handles[n]);
            handles[n] = 0;
        }
    tpend = 0;
    kbuf = -1;
    nint3da = 0;
    nbioskeys = 0;
    sel16 = 0;
    dta = PSPSEG * 16 + 0x80;
    bb_vmode = 3;
    bb_cga_mode = 0x0A;
    bb_cga_color = 0x30;
    bb_ticks = bb_npoll = bb_nirq = 0;
    bb_port60 = 0;
    bb_exitcode = 0;
}

void bb_run(void)
{
    if (setjmp(exit_jmp))
        return;
    if (bb_game == BB_BALL)
        bb_run_ball();
    else
        bb_run_sel();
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
    static const char *what[] = {"?", "divide error", "hlt", "fell into data"};
    sprintf(b, "baseball: %s at %05X (tick %lu)", what[why & 3], (unsigned)at, (unsigned long)bb_ticks);
    plat_fatal(b);
}

uint32_t bb_unknown(uint32_t key)
{
    char b[120];
    if (CS_ == BIOSSEG) {
        /* BIOS area (F000:n*4 = "int n; iret"): the original chained to the old handler (int 1Ch chain) */
        uint16_t off = (uint16_t)(key - (uint32_t)(uint16_t)(BIOSSEG - LOADSEG) * 16), o;
        do_int(off >> 2);
        o = POP();
        CS_ = POP();
        SETFLAGS(POP());
        irq_leave();
        return KEY(CS_, o);
    }
    if (CS_ == 0xFFFF) {
        /* Ctrl+Alt+Del: the original reboots -> quit */
        bb_exit(0);
    }
    sprintf(b, "baseball: jump to unknown %04X:%04X (tick %lu)", (unsigned)(CS_ - LOADSEG),
            (unsigned)(key - (uint32_t)(uint16_t)(CS_ - LOADSEG) * 16), (unsigned long)bb_ticks);
    plat_fatal(b);
    return 0;
}

/* ---- poll points / IRQ ---- */
static int hooked(int n)
{
    return r16(n * 4 + 2) != BIOSSEG;
}

int bb_poll(void)
{
    bb_npoll++;
    if (kbuf < 0)
        kbuf = plat_key(bb_ticks);
    if (kbuf < 0 && !tpend) {
        bb_ticks++;
        tpend = 1;
        plat_tick(bb_ticks);
        kbuf = plat_key(bb_ticks);
    }
    if (bb_poll_hook)
        bb_poll_hook(kbuf >= 0 ? 9 : tpend ? 8 : 0);
    if (kbuf >= 0) {
        int k = kbuf;
        kbuf = -1;
        if (hooked(9)) {
            bb_port60 = (uint8_t)k;
            return 9;
        }
        return 0;
    }
    if (tpend) {
        tpend = 0;
        if (hooked(8))
            return 8;
        if (hooked(0x1C))
            return 0x1C;
    }
    return 0;
}

/* SELECT: one tick per int 1Ah / keyless int 16h.  Incoming keys go to the BIOS buffer */
static void bb_selpoll(void)
{
    int k;
    bb_npoll++;
    if (bb_poll_hook)
        bb_poll_hook(0);
    bb_ticks++;
    plat_tick(bb_ticks);
    while ((k = plat_key(bb_ticks)) >= 0)
        if (!(k & 0x80) && nbioskeys < 64)
            bioskeys[nbioskeys++] = (uint16_t)((k << 8) | ascii_of[k & 0x7F]);
}

uint16_t irq_enter(int n, uint16_t ret_off)
{
    PUSH((uint16_t)(0x0002 | (IF_ << 9) | (DF << 10)));
    PUSH(CS_);
    PUSH(ret_off);
    IF_ = 0;
    bb_nirq++;
    CS_ = r16(n * 4 + 2);
    return r16(n * 4);
}

void irq_leave(void)
{
}

/* ---- ports ---- */
void io_out(uint16_t port, uint8_t v)
{
    switch (port) {
    case 0x42:
    case 0x43:
    case 0x61:
        plat_sound(port, v);
        return;
    case 0x3D8:
        bb_cga_mode = v;
        return;
    case 0x3D9:
        bb_cga_color = v;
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
    case 0x61: return 0;
    case 0x201: return plat_joy();
    case 0x3DA:
        nint3da++;
        return (nint3da & 1) ? 0x09 : 0;
    case 0x21: return 0xB8;
    }
    return 0xFF;
}

/* ---- BIOS text (graphics mode 4): same as tools/emu.py gchar ---- */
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

static void int10(void)
{
    switch (AH) {
    case 0x00:
        bb_vmode = AL & 0x7F;
        M[0x449] = (uint8_t)bb_vmode;
        {
            uint32_t a;
            for (a = 0xB8000; a < 0xBC000; a++)
                MWB(a, 0);
        }
        bb_cga_mode = (bb_vmode == 4 || bb_vmode == 5) ? 0x0A : 0x29;
        bb_cga_color = 0x30;
        plat_mode(bb_vmode);
        break;
    case 0x0B:
        if (BH == 0)
            bb_cga_color = (uint8_t)((bb_cga_color & 0xE0) | (BL & 0x1F));
        else
            bb_cga_color = (uint8_t)((bb_cga_color & 0xDF) | ((BL & 1) << 5));
        break;
    case 0x0F:
        AX = (uint16_t)(0x2800 | bb_vmode);
        BX = 0;
        break;
    case 0x02:
        w16(0x450, DX);
        break;
    case 0x03:
        DX = r16(0x450);
        CX = 0x0607;
        break;
    case 0x09:
    case 0x0A:
    case 0x0E:
#ifdef BBVGA
        bbvga_text(BL);
#endif
        if (AH == 0x0E)
            gchar(AL, BL, 1, 1);
        else
            gchar(AL, BL, CX, 0);
#ifdef BBVGA
        bbvga_text(-1);
#endif
        break;
    }
}

/* file name (path and drive stripped) */
static void base_name(uint16_t s, uint16_t o, char *name)
{
    char buf[80];
    int n = 0;
    const char *p, *q;
    while (n < 79 && M[LIN(s, (uint16_t)(o + n))]) {
        buf[n] = (char)M[LIN(s, (uint16_t)(o + n))];
        n++;
    }
    buf[n] = 0;
    p = strrchr(buf, '\\');
    q = strrchr(buf, '/');
    if (q && (!p || q > p))
        p = q;
    p = p ? p + 1 : buf;
    q = strrchr(p, ':');
    if (q)
        p = q + 1;
    while (*p == ' ')
        p++;
    for (n = 0; p[n] && n < 12; n++)
        name[n] = (char)((p[n] >= 'a' && p[n] <= 'z') ? p[n] - 32 : p[n]);
    while (n > 0 && name[n - 1] == ' ')
        n--;
    name[n] = 0;
}

static void get_path2(uint16_t s, uint16_t o, char *out, const char *dir)
{
    char name[16];
    base_name(s, o, name);
    sprintf(out, "%s%s", dir, name);
}

/* save folder first, otherwise data folder */
static FILE *open_read(uint16_t s, uint16_t o)
{
    char path[300];
    FILE *f;
    get_path2(s, o, path, plat_savedir);
    if ((f = fopen(path, "rb")) != 0)
        return f;
    get_path2(s, o, path, plat_datadir);
    return fopen(path, "rb");
}

static int new_handle(FILE *f)
{
    int h;
    for (h = 5; h < 32 && handles[h]; h++)
        ;
    if (h >= 32) {
        fclose(f);
        return -1;
    }
    handles[h] = f;
    return h;
}

static void int21(void)
{
    int ok = 1;
    switch (AH) {
    case 0x25:
        w16(AL * 4, DX);
        w16(AL * 4 + 2, DS_);
        break;
    case 0x35:
        BX = r16(AL * 4);
        ES_ = r16(AL * 4 + 2);
        break;
    case 0x4A:
    case 0x49:
        break;
    case 0x48: {
        uint16_t seg = (uint16_t)(memfree + 1);
        if ((uint32_t)seg + BX > MEMTOP) {
            BX = (uint16_t)(MEMTOP > seg ? MEMTOP - seg : 0);
            AX = 8;
            ok = 0;
        } else {
            memfree = (uint16_t)(memfree + BX + 1);
            AX = seg;
        }
        break;
    }
    case 0x1A:
        dta = LIN(DS_, DX);
        break;
    case 0x4E: {                /* find: if present, name/size into DTA */
        FILE *f = open_read(DS_, DX);
        if (!f) {
            AX = 2;
            ok = 0;
        } else {
            long n;
            char name[16];
            fseek(f, 0, SEEK_END);
            n = ftell(f);
            fclose(f);
            base_name(DS_, DX, name);
            memset(M + dta, 0, 43);
            M[dta + 0x15] = 0x20;
            w16(dta + 0x1A, (uint16_t)n);
            w16(dta + 0x1C, (uint16_t)(n >> 16));
            memcpy(M + dta + 0x1E, name, strlen(name));
            AX = 0;
        }
        break;
    }
    case 0x43:                  /* attributes */
        if (AL == 0) {
            FILE *f = open_read(DS_, DX);
            if (f) {
                fclose(f);
                CX = 0x20;
            } else {
                AX = 2;
                ok = 0;
            }
        }
        break;
    case 0x3C:                  /* create -> save folder */
    case 0x5B:
    case 0x3D: {                /* open: for writing, save folder (copy from data folder if missing); for reading, save then data */
        char path[300];
        FILE *f = 0;
        int h = -1;
        get_path2(DS_, DX, path, plat_savedir);
        if (AH != 0x3D)
            f = fopen(path, "w+b");
        else if (AL & 3) {
            if (!(f = fopen(path, "r+b"))) {
                FILE *g = open_read(DS_, DX);
                if (g) {
                    FILE *o = fopen(path, "wb");
                    int c;
                    if (o) {
                        while ((c = fgetc(g)) != EOF)
                            fputc(c, o);
                        fclose(o);
                    }
                    fclose(g);
                    f = fopen(path, "r+b");
                }
            }
        } else
            f = open_read(DS_, DX);
        if (f)
            h = new_handle(f);
        if (h < 0) {
            AX = 2;
            ok = 0;
        } else
            AX = (uint16_t)h;
        break;
    }
    case 0x40:
        if (BX == 1 || BX == 2)
            AX = CX;
        else if (BX < 32 && handles[BX]) {
            fseek(handles[BX], 0, SEEK_CUR);
            AX = (uint16_t)fwrite(M + LIN(DS_, DX), 1, CX, handles[BX]);
            fflush(handles[BX]);
        } else {
            AX = 6;
            ok = 0;
        }
        break;
    case 0x3E:
        if (BX < 32 && handles[BX]) {
            fclose(handles[BX]);
            handles[BX] = 0;
        }
        break;
    case 0x3F:
        if (BX < 32 && handles[BX]) {
            uint32_t a = LIN(DS_, DX);
            fseek(handles[BX], 0, SEEK_CUR);
            AX = (uint16_t)fread(M + a, 1, CX, handles[BX]);
        } else if (BX == 0)
            AX = 0;
        else {
            AX = 6;
            ok = 0;
        }
        break;
    case 0x42:
        if (BX < 32 && handles[BX]) {
            long off = (long)(int32_t)((uint32_t)CX << 16 | DX);
            long p;
            fseek(handles[BX], off, AL == 0 ? SEEK_SET : AL == 1 ? SEEK_CUR : SEEK_END);
            p = ftell(handles[BX]);
            AX = (uint16_t)p;
            DX = (uint16_t)(p >> 16);
        } else {
            AX = 6;
            ok = 0;
        }
        break;
    case 0x44:
        DX = BX < 3 ? 0x80 : 0;
        break;
    case 0x4C:
        bb_exit(AL);
        break;
    case 0x30:
        AX = 3;
        break;
    case 0x19:
        AL = 2;
        break;
    case 0x0E:
        AL = 3;
        break;
    }
    CF = !ok;
}

void do_int(int n)
{
    switch (n) {
    case 0x10: int10(); break;
    case 0x11: AX = 0x21; break;
    case 0x13: AX = 0; CF = 0; break;
    case 0x16:
        if (AH == 0 || AH == 0x10) {
            int i;
            while (!nbioskeys)
                bb_selpoll();
            sel16 = 0;
            AX = bioskeys[0];
            nbioskeys--;
            for (i = 0; i < nbioskeys; i++)
                bioskeys[i] = bioskeys[i + 1];
        } else if (AH == 1 || AH == 0x11) {
            /* tick from the second consecutive 'no key' query (an int 1Ah in between ticks instead) */
            if (!nbioskeys) {
                if (sel16)
                    bb_selpoll();
                sel16 = 1;
            }
            if (nbioskeys) {
                AX = bioskeys[0];
                ZF = 0;
            } else
                ZF = 1;
        } else if (AH == 2)
            AL = 0;
        break;
    case 0x1A:
        if (AH == 0) {
            sel16 = 0;
            bb_selpoll();
            CX = (uint16_t)(bb_ticks >> 16);
            DX = (uint16_t)bb_ticks;
            AX = 0;
        }
        break;
    case 0x21: int21(); break;
    case 0x20: bb_exit(0); break;
    }
}
