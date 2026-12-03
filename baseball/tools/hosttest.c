/* hosttest.c - runs the translated C on Windows (host) from a key script and logs state at every poll (compared with tools/emu.py)
 *
 *   hosttest sel|ball|both script.txt maxticks log.txt [tick:name.bmp ...]
 *   script lines: "tick +key [presstick]"  or "tick hexscan"   (keys: enter up down left right space esc a..z 0..9 f1..f10)
 *   log lines (per poll): pollno tick irq AX BX CX DX SI DI BP SP CS DS ES SS memCRC CGA CRC
 *   both: run SELECT, then BALL when it ends (like SSBB.BAT).  Ticks keep counting.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#define mkdir(p) _mkdir(p)
#include "../cpu.h"
#include "../plat.h"
#ifdef BBVGA
#include "../bbvga.h"
#endif

char plat_datadir[260] = "orig/";
char plat_savedir[260] = "_save/";
static FILE *trace;
static uint32_t maxticks, tick0;
static struct {
    uint32_t t;
    int n;              /* script order (same tick: first written first, like emu.py sort) */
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

/* the four CGA mode 4 colors (same as tools/emu.py cga_rgb) */
static void cga_pal(uint8_t pal[4][3])
{
    static const uint8_t base[16][3] = {{0, 0, 0}, {0, 0, 170}, {0, 170, 0}, {0, 170, 170}, {170, 0, 0}, {170, 0, 170},
        {170, 85, 0}, {170, 170, 170}, {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85},
        {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};
    int bg = bb_cga_color & 15, p = (bb_cga_color >> 5) & 1, in = (bb_cga_color & 0x10) ? 8 : 0, k;
    int c[3];
    if (bb_cga_mode & 4) {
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

static void save_bmp(const char *name)
{
    static uint8_t px[64000];
    uint8_t pal[4][3];
    int x, y;
#ifdef BBVGA
    if (bbvga_on) {
        bbvga_frame_full(px);
        write_bmp(name, px, bbvga_palette(), 256);
        if (getenv("BBHIT")) {          /* pixels the shadow layer missed: name.hit (320x200, 1 = hit) */
            char hn[80];
            FILE *g;
            snprintf(hn, sizeof hn, "%s.hit", name);
            if ((g = fopen(hn, "wb")) != 0) {
                fwrite(bbvga_hit, 1, 64000, g);
                fclose(g);
            }
        }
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
    printf("done: %lu ticks, %lu polls, %lu irqs\n", (unsigned long)bb_ticks, (unsigned long)bb_npoll, (unsigned long)bb_nirq);
    exit(0);
}

void plat_tick(uint32_t tick)
{
    int i;
    for (i = 0; i < nshots; i++)
        if (shots[i].t == tick + tick0)
            save_bmp(shots[i].name);
    if (tick + tick0 >= maxticks)
        finish();
}

int plat_key(uint32_t tick)
{
    if (evpos < nev && ev[evpos].t <= tick + tick0)
        return ev[evpos++].sc;
    return -1;
}

static void hook(int irq)
{
    uint32_t c1, c2;
    if (!trace || bb_npoll % every)
        return;
    c1 = crc32(M, 0xA0000, 0);
    c2 = crc32(M + 0xB8000, 0x4000, 0);
    fprintf(trace, "%lu %lu %d %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %04X %08X %08X\n",
            (unsigned long)bb_npoll, (unsigned long)bb_ticks, irq, AX, BX, CX, DX, SI, DI, BP, SP, CS_, DS_, ES_, SS_,
            (unsigned)c1, (unsigned)c2);
}

void plat_sound(uint16_t port, uint8_t v) { (void)port; (void)v; }
uint8_t plat_joy(void) { return 0xFF; }
void plat_mode(int mode)
{
#ifdef BBVGA
    bbvga_mode(mode);
#else
    (void)mode;
#endif
}

void plat_exit(int code) { (void)code; }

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
        {"del", 0x53}, {"ctrl", 0x1D}, {"alt", 0x38}, {"lshift", 0x2A}, {"rshift", 0x36}};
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
    const uint32_t *x = a, *y = b;
    if (x[0] != y[0])
        return x[0] < y[0] ? -1 : 1;
    return (int)x[1] - (int)y[1];
}

int main(int argc, char **argv)
{
    FILE *f;
    char ln[256];
    int i, both;
    if (argc < 5) {
        fprintf(stderr, "usage: hosttest sel|ball|both script maxticks trace [tick:name.bmp...]\n");
        return 2;
    }
    crc_init();
    system("if exist _save rmdir /s /q _save");
    mkdir("_save");
    if (getenv("BBGAM")) {     /* BALL.GAM to put in place beforehand (made by SELECT) */
        FILE *a = fopen(getenv("BBGAM"), "rb"), *b = fopen("_save/BALL.GAM", "wb");
        int c;
        while (a && b && (c = fgetc(a)) != EOF)
            fputc(c, b);
        if (a)
            fclose(a);
        if (b)
            fclose(b);
    }
    f = fopen(argv[2], "r");
    if (!f) {
        perror(argv[2]);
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
    maxticks = (uint32_t)atoi(argv[3]);
    if (strcmp(argv[4], "-"))
        trace = fopen(argv[4], "w");
    if (getenv("EVERY"))
        every = atoi(getenv("EVERY"));
    for (i = 5; i < argc && nshots < 512; i++) {
        char *c = strchr(argv[i], ':');
        if (!c)
            continue;
        shots[nshots].t = (uint32_t)atoi(argv[i]);
        snprintf(shots[nshots].name, sizeof shots[nshots].name, "%s", c + 1);
        nshots++;
    }
    both = !strcmp(argv[1], "both");
    bb_poll_hook = hook;
#ifdef BBVGA
    if (!getenv("BBCGA"))
        bbvga_load(getenv("BBVGADAT") ? getenv("BBVGADAT") : "BBVGA.DAT");
#endif
    if (both || !strcmp(argv[1], "sel")) {
        bb_init(BB_SEL);
#ifdef BBVGA
        bbvga_game(BB_SEL);
#endif
        bb_run();
        printf("select exit %d at tick %lu\n", bb_exitcode, (unsigned long)bb_ticks);
        if (!both)
            finish();
        tick0 = bb_ticks;
    }
    bb_init(BB_BALL);
#ifdef BBVGA
    bbvga_game(BB_BALL);
#endif
    bb_run();
    printf("ball exit %d at tick %lu\n", bb_exitcode, (unsigned long)(bb_ticks + tick0));
    finish();
    return 0;
}

#ifdef BBTRACE
/* per-instruction trace: first TRACEN (default 2 million) to _trace_host.txt (compared with tools/itrace.py) */
uint32_t bb_lastat;
void bb_trace(uint32_t a)
{
    static FILE *tf;
    static long n, lim = -1;
    bb_lastat = a;
    if (getenv("TRACEN") == 0)
        return;
    if (lim < 0) {
        lim = getenv("TRACEN") ? atol(getenv("TRACEN")) : 2000000;
        tf = fopen("_trace_host.txt", "w");
    }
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
