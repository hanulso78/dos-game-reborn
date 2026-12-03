/* hosttest.c - runs the ported game on a PC (MSYS2 mingw) and dumps state every frame
 *   hosttest keyfile result.bin [frames]
 * Dumps at the same points and in the same format as tools/grun.py (the original in the emulator):
 *   frame = checkpause / checkstart / after-death loop.  Per frame, keys (interrupt 9) and one timer tick.
 */
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include "../dig.h"
#include "../game.h"
#include "../ld.h"

/* used by the loader code (ld_pic.c) */
void sys_shutdown(void) { }
int ld_findfirst(const char *pat, char *name)
{
    FILE *f = fopen(pat, "rb");
    if (!f)
        return -1;
    fclose(f);
    strcpy(name, pat);
    return 0;
}

u8 D[0x10000];
u8 cga[0x10000];
volatile int scr_dirty;
u16 bonus_imm[4];
extern const u16 game_bonus_imm_init[4];

static FILE *out;
static int maxframes, nframe, nkeys;
static struct { int f, sc; } keys[16384];
static struct { int f, kind; unsigned off, v, n; } pokes[1024];
static int npokes, ni, nikeys;
static struct { int f, sc; } ikeys[4096];
static struct { int f, i, sc; } pkeys[1024];  /* key injected at the n-th empty loop after frame f (to unpause) */
static int npkeys, nidle;
static int kbd_hooked, tmr_hooked;
static u8 port60, port61, port3d9, bios_pal = 0x30, bios3f;
static jmp_buf done;
static int ld_level = -1, ld_flash;

void sys_out(u16 port, u8 v)
{
    if (port == 0x61) port61 = v;
    if (port == 0x3d9) port3d9 = v;
}

u8 sys_in(u16 port)
{
    switch (port) {
    case 0x60: return port60;
    case 0x61: return port61;
    case 0x3da: return 8;
    }
    return 0xff;
}

void sys_int10_setmode(int mode)
{
    memset(cga, 0, 0x8000);
    bios_pal = mode == 6 ? 0x3f : 0x30;
}

void sys_int10_palette(int bh, int bl)
{
    if (bh == 0)
        bios_pal = (bios_pal & 0xe0) | (bl & 0x1f);
    else
        bios_pal = (bios_pal & 0xdf) | ((bl & 1) ? 0x20 : 0);
    port3d9 = bios_pal;
}

void sys_delay(int n) { (void)n; }
void sys_delay_loop(int n) { (void)n; }
void sys_pulse(u16 n) { (void)n; }
u8 sys_bios_tick(void) { return 0; }
void sys_setbios3f(u8 v) { bios3f = v; }
u8 sys_getbios3f(void) { return bios3f; }
void sys_hook_kbd(int on) { kbd_hooked = on; }
void sys_hook_timer(int on) { tmr_hooked = on; }
void sys_reboot(void) { longjmp(done, 2); }
void sys_frame(void) { }
u8 sys_equip(void) { return 0x21; }

void sys_idle(void)
{
    int k;
    nidle++;
    for (k = 0; k < npkeys; k++)
        if (pkeys[k].f == nframe && pkeys[k].i == nidle && kbd_hooked) {
            port60 = pkeys[k].sc;
            kbd_isr(pkeys[k].sc);
        }
    if (tmr_hooked)
        timer_isr();
}

/* Frame: dump, inject keys, one tick */
void sys_point(int kind)
{
    int k;
    u32 fr;
    u8 hdr[6];
    if (kind == 'i') {                      /* initials wait: counted separately, only keys are injected */
        ni++;
        for (k = 0; k < nikeys; k++)
            if (ikeys[k].f == ni && kbd_hooked) {
                port60 = ikeys[k].sc;
                kbd_isr(ikeys[k].sc);
            }
        return;
    }
    nframe++;
    nidle = 0;
    fr = nframe;
    memcpy(hdr, &fr, 4);
    hdr[4] = kind;
    hdr[5] = port3d9;
    fwrite(hdr, 1, 6, out);
    fwrite(D, 1, 0x5390, out);
    fwrite(cga, 1, 0x4000, out);
    if (nframe >= maxframes)
        longjmp(done, 1);
    for (k = 0; k < npokes; k++)
        if (pokes[k].f == nframe) {
            if (pokes[k].kind == 'w')
                DU(pokes[k].off) = pokes[k].v;
            else if (pokes[k].kind == 'b')
                DB(pokes[k].off) = pokes[k].v;
            else
                memset(D + pokes[k].off, pokes[k].n, pokes[k].v);
        }
    for (k = 0; k < nkeys; k++)
        if (keys[k].f == nframe && kbd_hooked) {
            port60 = keys[k].sc;
            kbd_isr(keys[k].sc);
        }
    if (tmr_hooked)
        timer_isr();
}

/* ---------------- loader intercepts (loader's 0744:06BF.. , 0630:0090..) ---------------- */
void ld_int61(void)
{
    ld_flash = 0;
    ld_level++;
    /* the "Level n" text is drawn by BGI (tests compare without that area) */
    sys_int10_palette(0, 0x10);
}

void ld_int63(void)
{
    ld_level = -1;
    ld_flash = 0;
    sys_int10_palette(0, 0x10);
}

void ld_intf1(void)
{
    ld_flash++;
    if (ld_flash == 1)
        sys_int10_palette(0, 0x11);
    else if (ld_flash == 20) {
        sys_int10_palette(0, 0x10);
        ld_flash = 0;
    }
}

void ld_intf3(void)
{
    ld_flash = 0;
    sys_int10_palette(0, 0x10);
}

static int ld_ctrl, ld_alt;

u8 ld_int65(u8 sc, int *n)
{
    *n = 0x15;
    switch (sc) {
    case 0x1d: case 0xe0: ld_ctrl = 1; break;
    case 0x38: ld_alt = 1; break;
    case 0x9d: ld_ctrl = 0; break;
    case 0xb8: ld_alt = 0; break;
    case 0x01: longjmp(done, 3);            /* ESC: to DOS */
    case 0x53:
        if (ld_ctrl && ld_alt)
            longjmp(done, 4);
        break;
    case 0x44: longjmp(done, 5);            /* F10: to the loader */
    case 0x3f:
        g_scancode = 1;                     /* F5 -> ESC (one player / two players) */
        return 1;
    }
    return sc;
}

u8 ld_int66(u8 al)
{
    return al;
}

static void load_keys(const char *fn)
{
    char ln[256];
    FILE *f = fopen(fn, "r");
    if (!f) {
        perror(fn);
        exit(1);
    }
    while (fgets(ln, sizeof ln, f)) {
        int fr;
        unsigned sc;
        char *p = ln;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '#' || *p == 'm' || *p == 'p' || *p == '\n' || *p == '\r' || !*p)
            continue;
        {
            char kw[16];
            unsigned off, v, n = 0;
            if (sscanf(p, "%d %15s %x %x %x", &fr, kw, &off, &v, &n) >= 4 &&
                (!strcmp(kw, "pokew") || !strcmp(kw, "pokeb") || !strcmp(kw, "fill"))) {
                pokes[npokes].f = fr;
                pokes[npokes].kind = kw[0] == 'f' ? 'f' : kw[4];
                pokes[npokes].off = off;
                pokes[npokes].v = v;
                pokes[npokes].n = n;
                npokes++;
                continue;
            }
        }
        if (*p == 'i' && sscanf(p + 1, "%d %x", &fr, &sc) == 2) {
            ikeys[nikeys].f = fr;
            ikeys[nikeys].sc = sc;
            nikeys++;
            continue;
        }
        {
            int ix;
            if (sscanf(p, "%d:%d %x", &fr, &ix, &sc) == 3) {
                pkeys[npkeys].f = fr;
                pkeys[npkeys].i = ix;
                pkeys[npkeys].sc = sc;
                npkeys++;
                continue;
            }
        }
        if (sscanf(p, "%d %x", &fr, &sc) == 2) {
            keys[nkeys].f = fr;
            keys[nkeys].sc = sc;
            nkeys++;
        }
    }
    fclose(f);
}

int main(int argc, char **argv)
{
    int r;
    if (argc < 3) {
        fprintf(stderr, "hosttest keys out [frames]\n");
        return 1;
    }
    load_keys(argv[1]);
    out = fopen(argv[2], "wb");
    maxframes = argc > 3 ? atoi(argv[3]) : 1000;
    {   /* like the loader: read BABY.PIC and put it into a clean game image */
        static char names[1][NAMELEN] = { "BABY.PIC" };
        static u8 pic[PIC_SIZE];
        ld_loadpic(pic, 0, names, 0);
        ld_patch(pic);
        ld_newgame();
    }
    /* values set by the original startup code (DS:0000 stack end, 0002, argc/argv) */
    r = setjmp(done);
    if (r == 0)
        game_main();
    fclose(out);
    printf("end %d frames %d\n", r, nframe);
    return 0;
}
