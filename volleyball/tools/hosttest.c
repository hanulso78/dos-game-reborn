/* hosttest.c - runs the C version on the PC and writes per-frame state in the same format as
 *              tools/arun.py (the original run in the emulator).   hosttest keyfile result.bin [frames]
 * Key file lines are the same as arun.py.  frame = number of vsync() calls. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../av.h"
#ifdef AVVGA
#include "../vga.h"
extern int kbd_hooked_for_vga;

/* VGA version preview: with SHOTS=frame,frame,... the composed screen of those frames goes to shot_NNNNN.bmp */
static void vga_shot(int n)
{
    static u8 fb[64000];
    const char *e = getenv("SHOTS");
    char key[16], fn[64];
    u8 hd[54 + 1024];
    FILE *f;
    int i, y;
    static char buf[65536];
    if (!e)
        return;
    vga_compose(fb, kbd_hooked_for_vga);     /* compose every frame (so the cloud/wave clocks advance per frame) */
    sprintf(key, ",%d,", n);
    snprintf(buf, sizeof buf, ",%s,", e);
    if (!strstr(buf, key))
        return;
    memset(hd, 0, sizeof hd);
    hd[0] = 'B'; hd[1] = 'M';
    *(u32 *)(hd + 2) = 54 + 1024 + 64000;
    *(u32 *)(hd + 10) = 54 + 1024;
    *(u32 *)(hd + 14) = 40;
    *(u32 *)(hd + 18) = 320;
    *(u32 *)(hd + 22) = 200;
    *(u16 *)(hd + 26) = 1;
    *(u16 *)(hd + 28) = 8;
    *(u32 *)(hd + 46) = 256;
    for (i = 0; i < 256; i++) {
        hd[54 + i * 4] = (u8)(vga_pal[i * 3 + 2] << 2);
        hd[54 + i * 4 + 1] = (u8)(vga_pal[i * 3 + 1] << 2);
        hd[54 + i * 4 + 2] = (u8)(vga_pal[i * 3] << 2);
    }
    sprintf(fn, "shot_%05d.bmp", n);
    f = fopen(fn, "wb");
    fwrite(hd, 1, sizeof hd, f);
    for (y = 199; y >= 0; y--)
        fwrite(fb + y * 320, 1, 320, f);
    fclose(f);
}
#endif

u8 cga[0x10000];

#define MAXK 16384
static struct { int f, v; } kq[MAXK], sq[MAXK];
static struct { int f, v, n; } jq[MAXK];
static struct { int f, b, dx; } mq[MAXK];
static int nk, ik, ns, nj, nm, mouse_on;
static int nframe, maxframes;
static FILE *out, *dat;
static int kbd_hooked, spk;
static u16 pit2;
static int joyv = 0xff, joylen, joyt, mbtn, mdx;

static void load_keys(const char *fn)
{
    char ln[256], a[32], b[32], c[32];
    FILE *f = fopen(fn, "r");
    if (!f) {
        perror(fn);
        exit(1);
    }
    while (fgets(ln, sizeof ln, f)) {
        char *h = strchr(ln, '#');
        int n;
        if (h)
            *h = 0;
        a[0] = b[0] = c[0] = 0;
        n = sscanf(ln, "%31s %31s %31s", a, b, c);
        (void)n;
        if (!a[0])
            continue;
        if (!strcmp(a, "mouse") && !strcmp(b, "on")) {
            mouse_on = 1;
            continue;
        }
        if (!strcmp(b, "ch")) {
            kq[nk].f = atoi(a);
            kq[nk++].v = (int)strtol(c, 0, 16);
        } else if (!strcmp(b, "sc")) {
            sq[ns].f = atoi(a);
            sq[ns++].v = (int)strtol(c, 0, 16);
        } else if (!strcmp(b, "joy")) {
            char d[32];
            sscanf(ln, "%*s %*s %31s %31s", c, d);
            jq[nj].f = atoi(a);
            jq[nj].v = (int)strtol(c, 0, 16);
            jq[nj++].n = atoi(d);
        } else if (!strcmp(b, "mouse")) {
            char d[32];
            sscanf(ln, "%*s %*s %31s %31s", c, d);
            mq[nm].f = atoi(a);
            mq[nm].b = atoi(c);
            mq[nm++].dx = atoi(d);
        }
    }
    fclose(f);
}

void sys_vsync(void)
{
    int i;
    u8 h[7];
    nframe++;
    for (i = 0; i < nj; i++)
        if (jq[i].f == nframe) {
            joyv = jq[i].v;
            joylen = jq[i].n;
        }
    for (i = 0; i < nm; i++)
        if (mq[i].f == nframe) {
            mbtn = mq[i].b;
            mdx += mq[i].dx;
        }
#ifdef AVVGA
    vga_shot(nframe);
#endif
    memcpy(h, &nframe, 4);
    h[4] = (u8)spk;
    memcpy(h + 5, &pit2, 2);
    fwrite(h, 1, 7, out);
    fwrite(D, 1, 0xA60, out);
    fwrite(cga, 1, 0x4000, out);
    if (nframe >= maxframes) {
        fclose(out);
        exit(0);
    }
    if (kbd_hooked)
        for (i = 0; i < ns; i++)
            if (sq[i].f == nframe)
                kbd_isr((u8)sq[i].v);
}

void sys_setmode(int mode)
{
    if (mode == 4)
        memset(cga, 0, 0x8000);
}

int sys_kbhit(void) { return ik < nk && kq[ik].f <= nframe; }

static int pop_key(void)
{
    if (ik >= nk) {
        fclose(out);
        fprintf(stderr, "keys exhausted at frame %d\n", nframe);
        exit(0);
    }
    return kq[ik++].v;
}

int sys_getch(void) { return pop_key() & 0xff; }
int sys_bioskey(void) { return pop_key(); }
int kbd_hooked_for_vga;
void sys_hook_kbd(int on) { kbd_hooked = kbd_hooked_for_vga = on; }

u8 sys_inportb(u16 port)
{
    u8 v;
    if (port != 0x201)
        return 0xff;
    v = (u8)(joyv & 0xfe);
    if (joyt > 0) {
        joyt--;
        v |= 1;
    }
    return v;
}

void sys_outportb(u16 port, u8 v)
{
    (void)v;
    if (port == 0x201)
        joyt = joylen;
}

int sys_mouse(int ax, int *pbx, int *pcx)
{
    if (!mouse_on)
        return 0;
    switch (ax) {
    case 0:
        *pbx = 2;
        return 0xffff;
    case 3:
        *pbx = mbtn;
        break;
    case 0x0b:
        *pcx = (i16)mdx;
        mdx = 0;
        break;
    }
    return ax;
}

int sys_equip(void) { return 0x21; }

void sys_sound(unsigned hz)
{
    if (hz <= 0x12)
        return;
    spk = 3;
    pit2 = (u16)(0x1234DDUL / hz);
}

void sys_nosound(void) { spk = 0; }
void sys_delay(unsigned ms) { (void)ms; }

int sys_open_dat(void)
{
    dat = fopen("AV.DAT", "rb");
    return dat != 0;
}

int sys_read_dat(void *buf, unsigned n) { return (int)fread(buf, 1, n, dat); }
void sys_close_dat(void) { fclose(dat); }
void sys_puts(const char *s) { puts(s); }
void *sys_malloc(unsigned n) { return calloc(1, n + 16); }

int main(int argc, char **argv)
{
    int i;
    if (argc < 3) {
        fprintf(stderr, "hosttest keys out [frames]\n");
        return 1;
    }
    load_keys(argv[1]);
    for (i = 0; i < nj; i++)            /* frame 0 = from the start */
        if (jq[i].f == 0) {
            joyv = jq[i].v;
            joylen = jq[i].n;
        }
    out = fopen(argv[2], "wb");
    maxframes = argc > 3 ? atoi(argv[3]) : 1000;
    av_main();
    fclose(out);
    return 0;
}
