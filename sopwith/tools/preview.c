/* ============================================================================
 *  preview.c  -  renders the remaster screen to BMP on the PC (for shaping the look without DOSBox)
 *      preview recording.his frame,frame,... [game args...]
 *  writes the title (both menus) and, for each given frame, two images at interpolation 0 / 0.5 as VGA_*.BMP.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sw.h"
#include "../swvga.h"

static const unsigned char *font;
static long frames, want[64], lastwant;
static int nwant, graph;

void intsoff(void) {}
void intson(void) {}
void sys_starttimer(void) {}
void sys_hookkbd(void) {}
void sys_restoreints(void) {}
void sys_videomode(int mode) { graph = mode == 4 || mode == 6; if (graph) biosreset(); }
int sys_getvideomode(void) { return 3; }
int sys_graphmode(void) { return graph; }
void sys_textputc(int c) { (void)c; }
const unsigned char *sys_font8x8(void) { return font; }
int sys_kbhit(void) { return 0; }
int sys_getkey(void) { return 0; }
void sys_speaker(unsigned short d, int s) { (void)d; (void)s; }
void sys_speakeroff(void) {}
unsigned short sys_readpit(void) { return 0x5A5A; }
int sys_joyaxis(int axis) { (void)axis; return 0; }
int sys_joybuttons(void) { return 0xF0; }
void sys_exit(int code) { (void)code; exit(0); }
void sys_idle(void) { swtick(); }
void opl_music(int on) { (void)on; }
int opl_playing(void) { return 0; }
void music_want(int w) { (void)w; }
void music_poll(void) {}

static void savebmp(const char *name)
{
    unsigned char h[54 + 1024];
    FILE *f = fopen(name, "wb");
    int y, i;

    memset(h, 0, sizeof h);
    h[0] = 'B'; h[1] = 'M';
    *(unsigned *)(h + 2) = sizeof h + 64000;
    *(unsigned *)(h + 10) = sizeof h;
    *(unsigned *)(h + 14) = 40;
    *(int *)(h + 18) = 320;
    *(int *)(h + 22) = 200;
    *(unsigned short *)(h + 26) = 1;
    *(unsigned short *)(h + 28) = 8;
    *(unsigned *)(h + 34) = 64000;
    for (i = 0; i < 256; ++i) {
        h[54 + i * 4] = (unsigned char)(vpal[i][2] * 255 / 63);
        h[55 + i * 4] = (unsigned char)(vpal[i][1] * 255 / 63);
        h[56 + i * 4] = (unsigned char)(vpal[i][0] * 255 / 63);
    }
    fwrite(h, 1, sizeof h, f);
    for (y = 199; y >= 0; --y)
        fwrite(vbuf + y * 320, 1, 320, f);
    fclose(f);
}

static long animfrom, animto;
static int animsubs;

void sys_present(void)
{
    char fn[64];
    int i;

    ++frames;
    vga_capture();
    if (getenv("SW_BENCH") && frames == atol(getenv("SW_BENCH"))) {
        void vga_bench(void);       /* test: time spent per part (build_host.sh passes -DSW_BENCH) */
        vga_bench();
        exit(0);
    }
    if (animsubs && frames > animfrom && frames <= animto) {
        for (i = 0; i < animsubs; ++i) {
            vga_render((double)i / animsubs);
            sprintf(fn, "test/anim_%04ld_%d.bmp", frames, i);
            savebmp(fn);
        }
        if (frames == animto)
            exit(0);
        return;
    }
    for (i = 0; i < nwant; ++i)
        if (want[i] == frames) {
            vga_render(0.0);
            sprintf(fn, "test/vga_%04ld_a.bmp", frames);
            savebmp(fn);
            vga_render(0.5);
            sprintf(fn, "test/vga_%04ld_b.bmp", frames);
            savebmp(fn);
        }
    if (frames >= lastwant)
        exit(0);
}

int main(int argc, char **argv)
{
    static char *args[64];
    static unsigned char fontbuf[2048];
    FILE *f;
    char *p;
    int n = 0, i;

    f = fopen("test/font.bin", "rb");
    if (f) {
        fread(fontbuf, 1, sizeof fontbuf, f);
        fclose(f);
    }
    font = fontbuf;
    if (getenv("SW_ANIM")) {         /* first-last:count */
        sscanf(getenv("SW_ANIM"), "%ld-%ld:%d", &animfrom, &animto, &animsubs);
        lastwant = animto;
    }
    for (p = strtok(argv[2], ","); p && nwant < 64; p = strtok(NULL, ","))
        if ((want[nwant++] = atol(p)) > lastwant)
            lastwant = want[nwant - 1];
    vga_init();
    for (i = 0; i < 2; ++i) {
        vga_title();
        vga_menu(i + 1);
        vga_render(0);
        savebmp(i ? "test/vga_menu2.bmp" : "test/vga_menu1.bmp");
    }
    args[n++] = "sopwith";
    for (i = 3; i < argc; ++i)
        args[n++] = argv[i];
    if (argc <= 3) {
        args[n++] = "-c";
        args[n++] = "-k";
        args[n++] = "-i";
    }
    args[n++] = "-v";
    args[n++] = argv[1];
    args[n] = NULL;
    return swmain(n, args);
}
