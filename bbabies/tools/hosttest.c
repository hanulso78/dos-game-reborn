/* hosttest.c - runs the translated C on Windows (host) with a key script and logs the state at every poll (compared with tools/emu.py)
 *
 *   hosttest script.txt maxticks log.txt|- [tick:name.bmp ...]
 *   script lines: "tick +key [hold ticks]"  or "tick scanhex"   (keys: enter up down left right space esc a..z 0..9 f1..f10)
 *   log lines (every poll, or every EVERY-th): poll tick irq AX BX CX DX SI DI BP SP CS DS ES SS memoryCRC CGA-CRC
 *   tick = 1/18.2 s of the virtual clock (65536*4 8088 clocks).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../cpu.h"
#include "../plat.h"
#ifdef BBVGA
#include "../bbvga.h"
#endif

static FILE *trace;
static uint32_t maxticks;
static struct {
    uint32_t t;
    int n;
    int sc;
} ev[8192];
static int nev, evpos;
static struct {
    uint32_t t;
    char name[64];
} shots[512];
static int nshots;
static int every = 1;

static uint32_t crc_tab[256];
static void crc_init(void)
{
    uint32_t i, j, c;
    for (i = 0; i < 256; i++) {
        c = i;
        for (j = 0; j < 8; j++)
            c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        crc_tab[i] = c;
    }
}
static uint32_t crc32(const uint8_t *p, uint32_t n, uint32_t c)
{
    c = ~c;
    while (n--)
        c = crc_tab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}

/* the four colors of CGA modes 4/5 (same as cga_rgb in tools/emu.py) */
static void cga_pal(uint8_t pal[4][3])
{
    static const uint8_t base[16][3] = {{0, 0, 0}, {0, 0, 170}, {0, 170, 0}, {0, 170, 170}, {170, 0, 0}, {170, 0, 170},
        {170, 85, 0}, {170, 170, 170}, {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85},
        {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    int bg = bb_cga_color & 15, p = (bb_cga_color >> 5) & 1, in = (bb_cga_color & 0x10) ? 8 : 0, k;
    int c[3];
    if (bb_vmode == 5) {
        c[0] = 3; c[1] = 4; c[2] = 7;
    } else if (p) {
        c[0] = 3; c[1] = 5; c[2] = 7;
    } else {
        c[0] = 2; c[1] = 4; c[2] = 6;
    }
    memcpy(pal[0], base[bg], 3);
    for (k = 0; k < 3; k++)
        memcpy(pal[k + 1], base[c[k] + in], 3);
}

static void write_bmp(const char *name, const uint8_t *px, const uint8_t *rgb, int ncol)
{
    uint8_t hdr[54 + 1024];
    FILE *f = fopen(name, "wb");
    uint32_t sz = 54 + 1024 + 64000;
    int i, y;
    if (!f)
        return;
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(hdr + 2, &sz, 4);
    hdr[10] = (uint8_t)((54 + 1024) & 0xFF); hdr[11] = (uint8_t)((54 + 1024) >> 8);
    hdr[14] = 40;
    hdr[18] = 320 & 0xFF; hdr[19] = 320 >> 8;
    hdr[22] = 200;
    hdr[26] = 1; hdr[28] = 8;
    for (i = 0; i < ncol; i++) {
        hdr[54 + i * 4] = rgb[i * 3 + 2];
        hdr[54 + i * 4 + 1] = rgb[i * 3 + 1];
        hdr[54 + i * 4 + 2] = rgb[i * 3];
    }
    fwrite(hdr, 1, sizeof hdr, f);
    for (y = 199; y >= 0; y--)
        fwrite(px + y * 320, 1, 320, f);
    fclose(f);
}

extern const uint8_t bb_romfont[1024];
static void save_text_bmp(const char *name)
{
    static uint8_t px[640 * 200];
    static const uint8_t rgb16[16 * 3] = {0, 0, 0, 0, 0, 170, 0, 170, 0, 0, 170, 170, 170, 0, 0, 170, 0, 170, 170, 85, 0,
        170, 170, 170, 85, 85, 85, 85, 85, 255, 85, 255, 85, 85, 255, 255, 255, 85, 85, 255, 85, 255, 255, 255, 85,
        255, 255, 255};
    uint8_t hdr[54 + 1024];
    uint32_t sz = 54 + 1024 + 640 * 200;
    int r, c, y, b, i;
    FILE *f;
    for (r = 0; r < 25; r++)
        for (c = 0; c < 80; c++) {
            uint8_t ch = M[0xB8000 + (r * 80 + c) * 2], at = M[0xB8000 + (r * 80 + c) * 2 + 1];
            for (y = 0; y < 8; y++)
                for (b = 0; b < 8; b++)
                    px[(r * 8 + y) * 640 + c * 8 + b] = (uint8_t)(((bb_romfont[(ch & 0x7F) * 8 + y] >> (7 - b)) & 1)
                                                               ? (at & 15) : (at >> 4) & 7);
        }
    if (!(f = fopen(name, "wb")))
        return;
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(hdr + 2, &sz, 4);
    hdr[10] = (uint8_t)((54 + 1024) & 0xFF); hdr[11] = (uint8_t)((54 + 1024) >> 8);
    hdr[14] = 40;
    hdr[18] = 640 & 0xFF; hdr[19] = 640 >> 8;
    hdr[22] = 200;
    hdr[26] = 1; hdr[28] = 8;
    for (i = 0; i < 16; i++) {
        hdr[54 + i * 4] = rgb16[i * 3 + 2];
        hdr[54 + i * 4 + 1] = rgb16[i * 3 + 1];
        hdr[54 + i * 4 + 2] = rgb16[i * 3];
    }
    fwrite(hdr, 1, sizeof hdr, f);
    for (y = 199; y >= 0; y--)
        fwrite(px + y * 640, 1, 640, f);
    fclose(f);
}

static void save_bmp(const char *name)
{
    static uint8_t px[64000];
    uint8_t pal[4][3];
    int x, y;
    if (bb_vmode != 4 && bb_vmode != 5) {
        save_text_bmp(name);
        return;
    }
#ifdef BBVGA
    if (bbvga_on) {
        if (getenv("BBBENCH")) {
            /* compose speed: repeat BBBENCH times */
            int n = atoi(getenv("BBBENCH")), i;
            clock_t c0 = clock();
            for (i = 0; i < n; i++)
                bbvga_frame(px);
            printf("bbvga_frame: %.3f ms\n", (double)(clock() - c0) * 1000.0 / CLOCKS_PER_SEC / n);
        }
        bbvga_frame(px);
        write_bmp(name, px, bbvga_palette(), 256);
        return;
    }
#endif
    for (y = 0; y < 200; y++)
        for (x = 0; x < 320; x++) {
            uint8_t b = M[0xB8000 + (y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
            px[y * 320 + x] = (uint8_t)((b >> (6 - 2 * (x & 3))) & 3);
        }
    cga_pal(pal);
    write_bmp(name, px, &pal[0][0], 4);
}

static void finish(void)
{
    if (trace)
        fclose(trace);
    trace = 0;
    printf("done: %lu ticks, %lu polls, %lu irqs, %llu cycles\n", (unsigned long)bb_ticks, (unsigned long)bb_npoll,
           (unsigned long)bb_nirq, (unsigned long long)bb_cyc);
    exit(0);
}

void plat_tick(uint32_t tick)
{
    int i;
    for (i = 0; i < nshots; i++)
        if (shots[i].t == tick)
            save_bmp(shots[i].name);
    if (tick >= maxticks)
        finish();
}

/* auto player (BOT=record.txt): presses 1/2/3 to get under the lowest falling baby.
 * Keys pressed are recorded as "tick scanhex" lines -> the record works as a script for comparing with the emulator. */
static FILE *botf;
static uint32_t bot_last, bot_rel;
static int bot_pos, bot_pending = -1;

static int cga_px(int x, int y)
{
    uint8_t b = M[0xB8000 + (y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
    return (b >> (6 - 2 * (x & 3))) & 3;
}

static int bot_key(uint32_t tick)
{
    int x, y, by = -1, bx = 0, want;
    if (bot_pending >= 0) {
        int k = bot_pending;
        bot_pending = -1;
        return k;
    }
    if (bot_rel && tick >= bot_rel) {
        int k = 0x80 | (0x02 + bot_pos - 1);
        bot_rel = 0;
        fprintf(botf, "%lu %02X\n", (unsigned long)tick, k);
        return k;
    }
    if (tick == bot_last || bb_vmode != 4)
        return -1;
    bot_last = tick;
    if (tick < 100 || bot_rel)
        return -1;
    if (tick % 100 == 0) {
        /* on the title screen (the "Bouncing Babies" lettering is there) press space to start again */
        int n = 0;
        for (y = 16; y < 34; y++)
            for (x = 140; x < 260; x++)
                n += cga_px(x, y) != 0;
        if (n > 40) {
            bot_pending = 0x39 | 0x80;
            fprintf(botf, "%lu 39\n%lu B9\n", (unsigned long)tick, (unsigned long)tick);
            return 0x39;
        }
    }
    for (y = 174; y >= 24 && by < 0; y--)
        for (x = 26; x < 284; x++)
            if (cga_px(x, y) == 3) {
                by = y;
                bx = x;
                break;
            }
    if (by < 0)
        return -1;
    want = bx < 108 ? 1 : bx < 198 ? 2 : 3;
    if (want == bot_pos)
        return -1;
    bot_pos = want;
    bot_rel = tick + 2;
    fprintf(botf, "%lu %02X\n", (unsigned long)tick, 0x02 + want - 1);
    return 0x02 + want - 1;
}

int plat_key(uint32_t tick)
{
    if (evpos < nev && ev[evpos].t <= tick)
        return ev[evpos++].sc;
    if (botf)
        return bot_key(tick);
    return -1;
}

static void hook(int irq)
{
    uint32_t c1, c2;
    {
        /* DUMPAT=poll: memory 0-9FFFF at that poll into _host.bin (compare with _emu.bin from emu.py) */
        static long dumpat = -2;
        if (dumpat == -2)
            dumpat = getenv("DUMPAT") ? atol(getenv("DUMPAT")) : -1;
        if ((long)bb_npoll == dumpat) {
            FILE *df = fopen("_host.bin", "wb");
            if (df) {
                fwrite(M, 1, 0xA0000, df);
                fclose(df);
            }
        }
    }
    if (!trace || bb_npoll % every)
        return;
    c1 = crc32(M, 0xA0000, 0);
    c2 = crc32(M + 0xB8000, 0x4000, 0);
    fprintf(trace, "%lu %lu %d %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %08X %08X\n",
            (unsigned long)bb_npoll, (unsigned long)bb_ticks, irq, AX, BX, CX, DX, SI, DI, BP, SP, CS_, DS_, ES_, SS_,
            (unsigned)c1, (unsigned)c2);
}

void plat_sound(uint16_t div, int on) { (void)div; (void)on; }
void plat_pace(uint64_t cyc) { (void)cyc; }
void plat_mode(int mode)
{
#ifdef BBVGA
    bbvga_mode(mode);
#else
    (void)mode;
#endif
}

void plat_fatal(const char *msg)
{
    if (trace)
        fclose(trace);
    printf("FATAL %s\n", msg);
    exit(1);
}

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
    fprintf(stderr, "unknown key %s\n", k);
    exit(2);
}

static int cmpev(const void *a, const void *b)
{
    const int *x = a, *y = b;
    if ((uint32_t)x[0] != (uint32_t)y[0])
        return (uint32_t)x[0] < (uint32_t)y[0] ? -1 : 1;
    return x[1] - y[1];
}

/* watchdog: if the virtual clock passes maxticks + 50 without a poll (stuck in a loop without polls), log the state and stop */
#include <pthread.h>
#include <unistd.h>
static void *watchdog(void *arg)
{
    uint32_t lastpoll = 0;
    int still = 0;
    (void)arg;
    for (;;) {
        usleep(200000);
        if (bb_npoll != lastpoll) {
            lastpoll = bb_npoll;
            still = 0;
            continue;
        }
        if ((bb_cyc >> BB_TICK_SHIFT) > maxticks + 50 || ++still >= 25) {
            printf("STUCK: no poll; tick %lu (virtual %llu), polls %lu, CS=%04X DS=%04X SI=%04X DI=%04X AX=%04X CX=%04X\n",
                   (unsigned long)bb_ticks, (unsigned long long)(bb_cyc >> BB_TICK_SHIFT), (unsigned long)bb_npoll,
                   CS_, DS_, SI, DI, AX, CX);
            fflush(stdout);
            if (trace)
                fclose(trace);
            _exit(3);
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    FILE *f;
    pthread_t wd;
    char ln[256];
    int i;
    if (argc < 4) {
        fprintf(stderr, "usage: hosttest script maxticks trace [tick:name.bmp...]\n");
        return 2;
    }
    crc_init();
    f = fopen(argv[1], "r");
    if (!f) {
        perror(argv[1]);
        return 2;
    }
    while (fgets(ln, sizeof ln, f)) {
        char *h = strchr(ln, '#'), k[64];
        unsigned t;
        int hold = 2;
        if (h)
            *h = 0;
        if (sscanf(ln, "%u %63s %d", &t, k, &hold) < 2 || !strcmp(k, "shot") || !strcmp(k, "quit"))
            continue;
        if (k[0] == '+') {
            int sc = keycode(k + 1);
            ev[nev].t = t; ev[nev].n = nev; ev[nev++].sc = sc;
            ev[nev].t = t + hold; ev[nev].n = nev; ev[nev++].sc = sc | 0x80;
        } else {
            ev[nev].t = t; ev[nev].n = nev; ev[nev++].sc = (int)strtol(k, 0, 16);
        }
    }
    fclose(f);
    qsort(ev, nev, sizeof ev[0], cmpev);
    maxticks = (uint32_t)atoi(argv[2]);
    if (strcmp(argv[3], "-"))
        trace = fopen(argv[3], "w");
    if (getenv("EVERY"))
        every = atoi(getenv("EVERY"));
    for (i = 4; i < argc && nshots < 512; i++) {
        char *c = strchr(argv[i], ':');
        if (!c)
            continue;
        shots[nshots].t = (uint32_t)atoi(argv[i]);
        snprintf(shots[nshots].name, sizeof shots[nshots].name, "%s", c + 1);
        nshots++;
    }
    bb_poll_hook = hook;
    if (getenv("BOT")) {
        botf = fopen(getenv("BOT"), "w");
        /* the script's keys go into the record too (so it replays as is) */
        for (i = 0; i < nev; i++)
            fprintf(botf, "%lu %02X\n", (unsigned long)ev[i].t, ev[i].sc);
    }
    pthread_create(&wd, 0, watchdog, 0);
#ifdef BBVGA
    if (!getenv("BBCGA"))
        bbvga_load();
#endif
    bb_init();
    bb_run();
    printf("exit %d at tick %lu\n", bb_exitcode, (unsigned long)bb_ticks);
    finish();
    return 0;
}

#ifdef BBTRACE
/* per-instruction trace: the first TRACEN into _trace_host.txt (compared by tools/itrace.py) */
void bb_trace(uint32_t a)
{
    static FILE *tf;
    static long n, lim = -1, from = -1;
    static uint8_t *cov;
    static int covinit;
    if (!covinit) {
        covinit = 1;
        if (getenv("COVER"))
            cov = calloc(0x10000, 1);
    }
    if (cov) {
        if (a < 0x10000 && !cov[a]) {
            FILE *cf = fopen(getenv("COVER"), "a");
            cov[a] = 1;
            if (cf) {
                fprintf(cf, "%05X\n", (unsigned)a);
                fclose(cf);
            }
        }
        return;
    }
    if (getenv("TRACEN") == 0)
        return;
    if (lim < 0) {
        lim = atol(getenv("TRACEN"));
        from = getenv("TRACEFROM") ? atol(getenv("TRACEFROM")) : 0;
        tf = fopen("_trace_host.txt", "w");
    }
    if ((long)bb_npoll < from)
        return;
    if (n++ >= lim) {
        if (tf) {
            fclose(tf);
            tf = 0;
        }
        return;
    }
    fprintf(tf, "%05X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X\n", (unsigned)a, AX, BX, CX, DX, SI, DI, BP, SP,
            DS_, ES_, SS_);
}
#endif
