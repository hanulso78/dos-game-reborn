/* ============================================================================
 *  sys_dos.c  -  DOS (djgpp) platform: performs the translated code's int / in / out for real
 * ----------------------------------------------------------------------------
 *  Video  The original draws to CGA mode 4/5 (320x200 4 colors).  The translated code draws at
 *         B800 inside M[], and here it is unpacked into VGA mode 13h for display
 *         (when keys are read or the clock is checked, at most once per 1/70 s).
 *         The text screen at startup (joystick question) is done by the real BIOS/DOS.
 *  Keys   BIOS (int 16h).  When the game flushes the BIOS keyboard buffer, it is really flushed.
 *  Clock  int 1Ah and 0040:006C are real BIOS ticks.  The game measures machine speed with them.
 *  Sound  ports 42h/43h/61h as is.  "loop $" delays wait as long as on an 8088 at 4.77MHz.
 *  Files  DOS file functions as is (background pictures, HIGH score table)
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
#include <time.h>
#include "cpu.h"
#include "ttcode.h"
#ifdef TTVGA
#include "ttvga.h"
#endif

static int gfx;                 /* 0 text, 4/5 CGA */
static int vga_on;
static uint8_t vbuf[64000];
static uclock_t last_present;
static int32_t tick_ofs;
static int kbd_masked;
#ifdef TTVGA
static struct {
    char name[16];
    uint32_t pos;
} hfiles[64];
#endif

/* ---- screen ------------------------------------------------------------------ */
/*  original CGA mode 5 (monochrome palette, 3D9=0): 0 black, 1 cyan, 2 red, 3 white */
static const uint8_t cgapal[4][3] = {{0, 0, 0}, {0, 42, 42}, {42, 0, 0}, {42, 42, 42}};

static void set_vga(void)
{
    __dpmi_regs r;
    int i;

    memset(&r, 0, sizeof r);
    r.x.ax = 0x0013;
    __dpmi_int(0x10, &r);
    outportb(0x3C8, 0);
#ifdef TTVGA
    for (i = 0; i < 256; i++) {
        outportb(0x3C9, vga_pal[i][0]);
        outportb(0x3C9, vga_pal[i][1]);
        outportb(0x3C9, vga_pal[i][2]);
    }
#else
    for (i = 0; i < 4; i++) {
        outportb(0x3C9, cgapal[i][0]);
        outportb(0x3C9, cgapal[i][1]);
        outportb(0x3C9, cgapal[i][2]);
    }
#endif
    vga_on = 1;
}

static void present(void)
{
    const uint8_t *v = M + 0xB8000;
    uint8_t *d = vbuf;
    int x, y;

    if (!gfx) {
        /* text screen (mode 3): the game writes text straight to B800 (help, statistics).
           What is in our M[] is copied to the real screen.  The question at startup is printed
           directly by DOS, so M[] is empty then, and it is left alone. */
        int any = 0;
        for (x = 0; x < 4000; x++)
            if (v[x]) {
                any = 1;
                break;
            }
        if (any)
            dosmemput(M + 0xB8000, 4000, 0xB8000);
        last_present = uclock();
        return;
    }
#ifdef TTVGA
    vga_ms = (uint32_t)(uclock() * 1000 / UCLOCKS_PER_SEC) + 1;
    vga_render(vbuf);
    dosmemput(vbuf, sizeof vbuf, 0xA0000);
    last_present = uclock();
    return;
#endif
    for (y = 0; y < 200; y++) {
        const uint8_t *s = v + (y & 1) * 0x2000 + (y >> 1) * 80;
        for (x = 0; x < 80; x++) {
            uint8_t b = s[x];
            *d++ = (uint8_t)(b >> 6);
            *d++ = (uint8_t)((b >> 4) & 3);
            *d++ = (uint8_t)((b >> 2) & 3);
            *d++ = (uint8_t)(b & 3);
        }
    }
    dosmemput(vbuf, sizeof vbuf, 0xA0000);
    last_present = uclock();
}

#ifdef TTVGA
static int no_music;                /* TTNOMUS=1: no background music */
#endif

/* Called while waiting.  Screen and music are serviced at most once per 1/70 s
   (in DOSBox reading the clock is port I/O too, so calling this on every idle loop
   eats 30% by itself and the game loses its proper speed) */
static void maybe_present(void)
{
    if (uclock() - last_present <= UCLOCKS_PER_SEC / 70)
        return;
#ifdef TTVGA
    if (!no_music) {
        music_want(vga_music());
        music_poll();
    }
#endif
    present();
}

/* ---- matching the original speed ---------------------------------------------------------
 *  The translated C is much faster than the original, so left alone pieces drop like lightning.  We wait
 *  until as much time has passed as the 8088 clocks counted by the translated code (sim_cyc), running at the
 *  same speed as a 4.77MHz IBM PC.  (TTFAST=1 disables the wait)
 * ---------------------------------------------------------------------------- */
#define PC_HZ 4772727.0
static int no_pace;
static uclock_t pace_t0;
static uint32_t pace_c0;

static void pace(void)
{
    uclock_t want, now;

    if (no_pace)
        return;
    now = uclock();
    want = pace_t0 + (uclock_t)((double)(sim_cyc - pace_c0) * (double)UCLOCKS_PER_SEC / PC_HZ);
    if (want < now || want - now > UCLOCKS_PER_SEC) {   /* too far behind: resync */
        pace_t0 = now;
        pace_c0 = sim_cyc;
        return;
    }
    while (uclock() < want)
        maybe_present();
}

static void text_mode(void)
{
    __dpmi_regs r;

#ifdef TTVGA
    music_off();
#endif
    memset(&r, 0, sizeof r);
    r.x.ax = 0x0003;
    __dpmi_int(0x10, &r);
    vga_on = 0;
    gfx = 0;
}

/* ---- test mode ---------------------------------------------------------------
 *  With TTTEST=scriptfile, a script is read instead of the keyboard (used by tools/dosshot.py)
 *     <ms> key <name|hex>    counts as pressed from that time
 *     <ms> shot <name>        screen to <name>.BMP
 *     <ms> quit
 * -------------------------------------------------------------------------- */
static int test_on;
static struct {
    long ms;
    char what;
    unsigned key;
    char name[16];
} tev[512];
static int ntev, tpos;
static uclock_t tstart;
static FILE *tlog;
static void spk_dump(void);

static long now_ms(void)
{
    return (long)((uclock() - tstart) * 1000 / UCLOCKS_PER_SEC);
}

static unsigned keyval(const char *s)
{
    static const struct {
        const char *n;
        unsigned v;
    } names[] = {{"enter", 0x1C0D}, {"esc", 0x011B}, {"up", 0x4800}, {"down", 0x5000}, {"left", 0x4B00},
                 {"right", 0x4D00}, {"space", 0x3920}, {"bs", 0x0E08}, {"f1", 0x3B00}, {"f2", 0x3C00},
                 {"f3", 0x3D00}, {"f4", 0x3E00}, {"home", 0x4700}, {"end", 0x4F00}};
    static const char sc[] = "..1234567890-=..qwertyuiop[]..asdfghjkl;'`.\\zxcvbnm,./";
    unsigned i;

    for (i = 0; i < sizeof names / sizeof names[0]; i++)
        if (!strcmp(s, names[i].n))
            return names[i].v;
    if (strlen(s) == 1) {
        const char *q = strchr(sc, s[0]);
        return (unsigned)(((q ? q - sc : 0) << 8) | (uint8_t)s[0]);
    }
    return (unsigned)strtoul(s, 0, 16);
}

static void save_bmp(const char *name)
{
    static uint8_t pal[768];
    char fn[40];
    FILE *f;
    int y, i;
    uint8_t hdr[54];
    uint32_t v;

    if (!gfx) {                                 /* text screen: record the text that went to the real screen */
        static uint8_t tb[4000];
        sprintf(fn, "%s.TXT", name);
        f = fopen(fn, "w");
        if (!f)
            return;
        dosmemget(0xB8000, sizeof tb, tb);
        for (y = 0; y < 25; y++) {
            for (i = 0; i < 80; i++)
                fputc(tb[(y * 80 + i) * 2] ? tb[(y * 80 + i) * 2] : ' ', f);
            fputc('\n', f);
        }
        fclose(f);
        return;
    }
    sprintf(fn, "%s.BMP", name);
    f = fopen(fn, "wb");
    if (!f)
        return;
    outportb(0x3C7, 0);
    for (i = 0; i < 768; i++)
        pal[i] = inportb(0x3C9);
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B';
    hdr[1] = 'M';
    v = 54 + 1024 + 64000;
    memcpy(hdr + 2, &v, 4);
    v = 54 + 1024;
    memcpy(hdr + 10, &v, 4);
    v = 40;
    memcpy(hdr + 14, &v, 4);
    v = 320;
    memcpy(hdr + 18, &v, 4);
    v = 200;
    memcpy(hdr + 22, &v, 4);
    hdr[26] = 1;
    hdr[28] = 8;
    fwrite(hdr, 1, 54, f);
    for (i = 0; i < 256; i++) {
        uint8_t q[4];
        q[0] = (uint8_t)(pal[i * 3 + 2] << 2);
        q[1] = (uint8_t)(pal[i * 3 + 1] << 2);
        q[2] = (uint8_t)(pal[i * 3] << 2);
        q[3] = 0;
        fwrite(q, 1, 4, f);
    }
    dosmemget(0xA0000, 64000, vbuf);
    for (y = 199; y >= 0; y--)
        fwrite(vbuf + y * 320, 1, 320, f);
    fclose(f);
}

static void test_poll(void)
{
    long t = now_ms();

    while (tpos < ntev && tev[tpos].ms <= t && tev[tpos].what != 'k') {
        if (tev[tpos].what == 's') {
            present();
            save_bmp(tev[tpos].name);
            if (tlog)
                fprintf(tlog, "%ld shot %s\n", t, tev[tpos].name);
        } else {
            outportb(0x61, (uint8_t)(inportb(0x61) & 0xFC));
            spk_dump();
#ifdef TTVGA
            if (tlog)
                fprintf(tlog, "music: adlib=%d writes=%ld polls=%ld us=%ld\n", music_found(),
                        music_writes, music_polls, music_us);
#endif
            if (tlog)
                fclose(tlog);
            text_mode();
            exit(0);
        }
        tpos++;
    }
}

static int test_peek(void)
{
    test_poll();
    if (tpos < ntev && tev[tpos].what == 'k' && tev[tpos].ms <= now_ms())
        return (int)tev[tpos].key;
    return -1;
}

static unsigned test_get(void)
{
    int k;

    while ((k = test_peek()) < 0) {
        __dpmi_yield();
        present();
        if (tpos >= ntev) {
            text_mode();
            exit(0);
        }
    }
    tpos++;
    if (tlog)
        fprintf(tlog, "%ld key %04X\n", now_ms(), (unsigned)k);
    return (unsigned)k;
}

static void test_init(void)
{
    const char *fn = getenv("TTTEST");
    FILE *f;
    char ln[128], w[16], a[32];
    long ms;

    if (!fn || !(f = fopen(fn, "r")))
        return;
    while (ntev < 512 && fgets(ln, sizeof ln, f)) {
        a[0] = 0;
        if (sscanf(ln, "%ld %15s %31s", &ms, w, a) < 2)
            continue;
        tev[ntev].ms = ms;
        tev[ntev].what = w[0];
        if (w[0] == 'k')
            tev[ntev].key = keyval(a);
        else
            strncpy(tev[ntev].name, a, 15);
        ntev++;
    }
    fclose(f);
    test_on = 1;
    tlog = fopen("TTLOG.TXT", "w");
    tstart = uclock();
}

/* ---- BIOS data area --------------------------------------------------------- */
void bios_sync(uint16_t at)
{
    if (at == 0x046C) {
        uint32_t t = (uint32_t)((int32_t)_farpeekl(_dos_ds, 0x46C) + tick_ofs);
        M[0x46C] = (uint8_t)t;
        M[0x46D] = (uint8_t)(t >> 8);
        M[0x46E] = (uint8_t)(t >> 16);
        M[0x46F] = (uint8_t)(t >> 24);
    } else if (at == 0x041A) {
        M[0x41A] = _farpeekb(_dos_ds, 0x41A);
        M[0x41B] = _farpeekb(_dos_ds, 0x41B);
        M[0x41C] = _farpeekb(_dos_ds, 0x41C);
        M[0x41D] = _farpeekb(_dos_ds, 0x41D);
    } else if (at == 0x0417) {
        M[0x417] = _farpeekb(_dos_ds, 0x417);
    } else if (at == 0x0487) {
        M[0x487] = _farpeekb(_dos_ds, 0x487);
    }
}

void bios_kbflags(void)
{
    _farpokeb(_dos_ds, 0x417, M[0x417]);
}

void bios_spin(uint16_t n)
{
    tick_ofs += n;
}

/* ---- interrupts ---------------------------------------------------------------- */
void int10(void)
{
    __dpmi_regs r;

    if (AH == 0x00) {
        memset(M + 0xB8000, 0, 0x8000);
#ifdef TTVGA
        memset(COL + 0xB8000, 0, 0x8000 * sizeof(uint32_t));
#endif
        if (AL == 4 || AL == 5) {
            gfx = AL;
            if (!vga_on)
                set_vga();
            present();
            return;
        }
        gfx = 0;
        vga_on = 0;
    } else if (gfx) {
        if (AH == 0x0F)
            AX = (uint16_t)(0x2800 | gfx);
        return;
    }
    memset(&r, 0, sizeof r);
    r.x.ax = AX;
    r.x.bx = BX;
    r.x.cx = CX;
    r.x.dx = DX;
    __dpmi_int(0x10, &r);
    AX = r.x.ax;
    BX = r.x.bx;
    CX = r.x.cx;
    DX = r.x.dx;
}

void int16(void)
{
    __dpmi_regs r;

    pace();
    if (test_on) {
        maybe_present();
        if (AH == 1 || AH == 0x11) {
            int k = test_peek();
            ZF = k < 0;
            if (k >= 0)
                AX = (uint16_t)k;
        } else if (AH == 0 || AH == 0x10)
            AX = (uint16_t)test_get();
        return;
    }
    if (AH == 0 || AH == 0x10) {            /* blocking read: show the screen while waiting */
        present();
        while (_farpeekw(_dos_ds, 0x41A) == _farpeekw(_dos_ds, 0x41C)) {
            __dpmi_yield();
            maybe_present();
        }
    } else
        maybe_present();
    memset(&r, 0, sizeof r);
    r.x.ax = AX;
    __dpmi_int(0x16, &r);
    AX = r.x.ax;
    ZF = (r.x.flags & 0x40) != 0;
}

void int1a(void)
{
    pace();
    if (test_on)
        test_poll();
    maybe_present();
    if (AH == 0) {
        uint32_t t = (uint32_t)((int32_t)_farpeekl(_dos_ds, 0x46C) + tick_ofs);
        CX = (uint16_t)(t >> 16);
        DX = (uint16_t)t;
        AL = 0;
    } else if (AH == 1) {
        tick_ofs = (int32_t)(((uint32_t)CX << 16) | DX) - (int32_t)_farpeekl(_dos_ds, 0x46C);
    }
}

void kbd_flush_hook(void)
{
    __dpmi_regs r;

    if (test_on) {
        while (test_peek() >= 0)
            tpos++;
        return;
    }
    for (;;) {
        memset(&r, 0, sizeof r);
        r.h.ah = 1;
        __dpmi_int(0x16, &r);
        if (r.x.flags & 0x40)
            break;
        r.h.ah = 0;
        __dpmi_int(0x16, &r);
    }
}

void int21(void)
{
    __dpmi_regs r;
    uint8_t ah = AH;
    uint32_t src = LIN(DS_, DX);

    memset(&r, 0, sizeof r);
    r.x.ax = AX;
    r.x.bx = BX;
    r.x.cx = CX;
    r.x.dx = DX;
    switch (ah) {
    case 0x09: {                            /* '$'-terminated string */
        unsigned n = 0;
        while (n < 2000 && M[src + n] != '$')
            n++;
        dosmemput(M + src, n + 1, __tb);
        r.x.ds = __tb >> 4;
        r.x.dx = __tb & 15;
        __dpmi_int(0x21, &r);
        return;
    }
    case 0x0A: {                            /* line input (joystick question) */
        unsigned len = M[src] + 2;
        if (test_on) {
            const char *a = getenv("TTJOY");
            M[src + 1] = 1;
            M[src + 2] = (uint8_t)(a ? a[0] : 'n');
            M[src + 3] = 13;
            return;
        }
        dosmemput(M + src, len, __tb);
        r.x.ds = __tb >> 4;
        r.x.dx = __tb & 15;
        __dpmi_int(0x21, &r);
        dosmemget(__tb, len, M + src);
        return;
    }
    case 0x3C:
    case 0x3D: {                            /* create / open */
        unsigned n = 0;
        while (n < 127 && M[src + n])
            n++;
        dosmemput(M + src, n + 1, __tb);
        r.x.ds = __tb >> 4;
        r.x.dx = __tb & 15;
        __dpmi_int(0x21, &r);
        AX = r.x.ax;
        CF = r.x.flags & 1;
#ifdef TTVGA
        if (!CF && AX < 64) {
            unsigned k;
            for (k = 0; k < 15 && M[src + k]; k++)
                hfiles[AX].name[k] = (char)M[src + k];
            hfiles[AX].name[k] = 0;
            hfiles[AX].pos = 0;
        }
#endif
        return;
    }
    case 0x3F: {                            /* read: through the transfer buffer piece by piece */
        unsigned want = CX, got = 0, chunk;
        CF = 0;
        while (got < want) {
            chunk = want - got;
            if (chunk > 0x4000)
                chunk = 0x4000;
            memset(&r, 0, sizeof r);
            r.h.ah = 0x3F;
            r.x.bx = BX;
            r.x.cx = (uint16_t)chunk;
            r.x.ds = __tb >> 4;
            r.x.dx = __tb & 15;
            __dpmi_int(0x21, &r);
            if (r.x.flags & 1) {
                AX = r.x.ax;
                CF = 1;
                return;
            }
            dosmemget(__tb, r.x.ax, M + src + got);
            got += r.x.ax;
            if (r.x.ax < chunk)
                break;
        }
        AX = (uint16_t)got;
#ifdef TTVGA
        {
            unsigned k;
            for (k = 0; k < got; k++)
                COL[src + k] = 0;
            if (BX < 64) {
                vga_file_read(hfiles[BX].name, src, hfiles[BX].pos, got);
                hfiles[BX].pos += got;
            }
        }
#endif
        return;
    }
    case 0x40: {                            /* write */
        unsigned want = CX, put = 0, chunk;
        CF = 0;
        while (put < want) {
            chunk = want - put;
            if (chunk > 0x4000)
                chunk = 0x4000;
            dosmemput(M + src + put, chunk, __tb);
            memset(&r, 0, sizeof r);
            r.h.ah = 0x40;
            r.x.bx = BX;
            r.x.cx = (uint16_t)chunk;
            r.x.ds = __tb >> 4;
            r.x.dx = __tb & 15;
            __dpmi_int(0x21, &r);
            if (r.x.flags & 1) {
                AX = r.x.ax;
                CF = 1;
                return;
            }
            put += r.x.ax;
            if (r.x.ax < chunk)
                break;
        }
        AX = (uint16_t)put;
        return;
    }
    case 0x48: {                            /* memory allocation: given from inside our M[] */
        static uint16_t freeseg;
        if (!freeseg)
            freeseg = (uint16_t)(PSPSEG + 0xA8C + 1);
        if ((uint32_t)freeseg + BX + 1 > 0xB000) {   /* only up to B800 (screen) */
            AX = 8;
            BX = (uint16_t)(0xB000 - freeseg);
            CF = 1;
            return;
        }
        AX = freeseg;
        freeseg = (uint16_t)(freeseg + BX + 1);
        CF = 0;
        return;
    }
    case 0x49:
    case 0x4A:
        CF = 0;
        return;
    case 0x4C:
        text_mode();
        exit(AL);
    default:                                /* 3E close, 2C time, 42 seek ... */
        __dpmi_int(0x21, &r);
        AX = r.x.ax;
        BX = r.x.bx;
        CX = r.x.cx;
        DX = r.x.dx;
        CF = r.x.flags & 1;
        return;
    }
}

/* ---- ports ------------------------------------------------------------------ */
uint8_t port_in(uint16_t port)
{
    return inportb(port);
}

/* test mode: record the times the speaker is toggled (to check sound effects play at the original pitch) */
#define SPKMAX 4000
static long spk_t[SPKMAX];
static uint8_t spk_v[SPKMAX];
static int spk_n;

static void spk_dump(void)
{
    FILE *f;
    int i;

    if (!spk_n)
        return;
    f = fopen("SPK.TXT", "w");
    if (!f)
        return;
    for (i = 0; i < spk_n; i++)
        fprintf(f, "%ld %02X\n", spk_t[i], spk_v[i]);
    fclose(f);
}

void port_out(uint16_t port, uint8_t v)
{
    if (test_on && port == 0x61 && spk_n < SPKMAX) {
        spk_t[spk_n] = (long)((uclock() - tstart) * 1000000 / UCLOCKS_PER_SEC);
        spk_v[spk_n++] = v;
    }
    /* we display in VGA mode 13h, so CGA/EGA display registers are left alone */
    if (port == 0x3D8 || port == 0x3D9 || (port >= 0x3B0 && port <= 0x3BF) ||
        (port >= 0x3C0 && port <= 0x3CF))
        return;
    if (port == 0x21) {
        int m = (v & 2) != 0;
        if (kbd_masked && !m)
            kbd_flush_hook();
        kbd_masked = m;
        return;
    }
    outportb(port, v);
}

/* on an 8088 at 4.77MHz one "loop $" iteration = 17 clocks.  Sound pitch is set by this wait, so
   we really wait instead of just counting clocks (pace() waits that much less) */
void delay_loop(uint16_t n)
{
    uclock_t end = uclock() + (uclock_t)((double)n * 17.0 * UCLOCKS_PER_SEC / PC_HZ);

    sim_cyc += (uint32_t)n * 17;
    while (uclock() < end)
        ;
}

void far_return(void)
{
    text_mode();
    exit(0);
}

void div_error(uint16_t at)
{
    text_mode();
    printf("divide error at %04X\n", at);
    exit(1);
}

void jump_error(uint16_t at)
{
    text_mode();
    printf("bad jump table at %04X\n", at);
    exit(1);
}

static void on_break(int sig)
{
    (void)sig;
    outportb(0x61, (uint8_t)(inportb(0x61) & 0xFC));
    text_mode();
    exit(1);
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    signal(SIGINT, on_break);
    uclock();
    no_pace = getenv("TTFAST") != 0;
#ifdef TTVGA
    no_music = getenv("TTNOMUS") != 0;
#endif
    test_init();
    pace_t0 = uclock();
    cpu_reset();
#ifdef TTVGA
    if (!vga_load("TTVGA.DAT")) {
        printf("TTVGA.DAT not found\n");
        return 1;
    }
    vga_reset();
#endif
    tt_main();
    text_mode();
    return 0;
}
