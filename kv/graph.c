/* ============================================================================
 *  graph.c  -  emulation of the Borland Graph unit + BGI CGA driver  (CGA 640x200 monochrome)
 * ----------------------------------------------------------------------------
 *  The original drew with the Turbo Pascal Graph unit linked with CGA.BGI in CGAHi mode (640x200,
 *  2 colors).  All the game uses is
 *      PutImage, Line, Rectangle, SetColor, SetViewPort, ClearViewPort,
 *      ClearDevice  and  direct writes to video memory (B800:0000) (title picture),
 *      BIOS int 10h AH=06 scroll (credits screen)
 *  and nothing else.
 *
 *  This version draws exactly like the original into a 640x200 1bpp buffer (80 bytes per line),
 *  and graph_present copies it to the middle of VGA mode 12h (640x480 16 colors), doubling each line
 *  (640x400).  In the default mode 12h state (write mode 0, map mask 0Fh), writing
 *  bytes as they are makes 1 bits white (15) and 0 bits black.
 *  Copies only when something changed (dirty).
 * ========================================================================== */
#ifdef KV_SHADOW
/* The test build KVTESTV.EXE compiles and links this file a second time under shadow_* names.
   graph256.c draws the original monochrome screen alongside and checks it against the color scene list (it is not shown on screen). */
#define screen                  shadow_screen
#define graph_init              shadow_init
#define graph_close             shadow_close
#define graph_present           shadow_present
#define graph_touch             shadow_touch
#define graph_to_cga            shadow_to_cga
#define graph_from_cga          shadow_from_cga
#define graph_bios_scroll_up    shadow_bios_scroll_up
#define graph_put_image         shadow_put_image
#define graph_set_color         shadow_set_color
#define graph_line              shadow_line
#define graph_rectangle         shadow_rectangle
#define graph_set_viewport      shadow_set_viewport
#define graph_clear_viewport    shadow_clear_viewport
#define graph_clear_device      shadow_clear_device
#define graph_dump              shadow_dump
#endif
#include <stdio.h>
#include <string.h>
#include <dpmi.h>                /* __dpmi_int */
#include <go32.h>                /* _dos_ds, _my_ds */
#include <sys/movedata.h>        /* movedata */

#include "kv.h"

#define VGA_ADDR    0xA0000
#define VGA_TOP     40              /* 400 lines in the middle of 480 */

unsigned char screen[SCREEN_H * SCREEN_BPL];     /* originally B800:0000 (de-interlaced) */

static int dirty;

/* Graph unit state (originally DS:CDAA.. viewport, DS:CD96 color) */
static int vp_x1, vp_y1, vp_x2, vp_y2, vp_clip;
static int draw_color;

#ifndef KV_SHADOW
static void bios_set_mode(int mode)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof r);
    r.x.ax = mode;
    __dpmi_int(0x10, &r);
}
#endif

static void put_pixel(int x, int y, int c)
{
    unsigned char *p = screen + y * SCREEN_BPL + (x >> 3);
    unsigned char bit = 0x80 >> (x & 7);

    if (c) *p |= bit; else *p &= ~bit;
}

/* ---------------------------------------------------------------------------
 *  InitGraph(CGA, CGAHi)  -  original 0000:35A7
 *  When BGI changes the mode, the screen is cleared, the viewport is the full screen, the color is the max color (1).
 * ------------------------------------------------------------------------- */
void graph_init(void)
{
#ifndef KV_SHADOW
    bios_set_mode(0x12);
#endif
    memset(screen, 0, sizeof screen);
    vp_x1 = 0; vp_y1 = 0; vp_x2 = SCREEN_W - 1; vp_y2 = SCREEN_H - 1; vp_clip = 1;
    draw_color = 1;
    dirty = 1;
}

/* CloseGraph - return to text mode */
void graph_close(void)
{
#ifndef KV_SHADOW
    bios_set_mode(0x03);
#endif
}

/* ---------------------------------------------------------------------------
 *  Not in the original.  The original drew directly into video memory.
 *  Called from the waiting spots (Delay, key reads).
 * ------------------------------------------------------------------------- */
void graph_present(void)
{
    unsigned char doubled[SCREEN_H * 2 * SCREEN_BPL];
    int y;

    if (!dirty)
        return;
    dirty = 0;
#ifdef KV_SHADOW
    (void)doubled; (void)y;
    return;
#endif
    for (y = 0; y < SCREEN_H; y++) {
        memcpy(doubled + (y * 2) * SCREEN_BPL, screen + y * SCREEN_BPL, SCREEN_BPL);
        memcpy(doubled + (y * 2 + 1) * SCREEN_BPL, screen + y * SCREEN_BPL, SCREEN_BPL);
    }
    movedata(_my_ds(), (unsigned)doubled, _dos_ds, VGA_ADDR + VGA_TOP * SCREEN_BPL, sizeof doubled);
}

void graph_touch(void)
{
    dirty = 1;
}

/* ---------------------------------------------------------------------------
 *  Emulates where the original read and wrote the whole CGA video memory (B800:0000) with Move.
 *  Video memory layout: 0000..1F3F even lines (100 lines x 80), 2000..3F3F odd lines.
 *  Copies only n bytes (the original sometimes copied slightly less than the end, like $3F48, $3EE4).
 * ------------------------------------------------------------------------- */
static int cga_to_line(int ofs, int *x)
{
    int bank = ofs & 0x2000 ? 1 : 0;
    int rel = ofs & 0x1FFF;

    if (rel >= (SCREEN_H / 2) * SCREEN_BPL)
        return -1;                              /* gap at the end of a bank */
    *x = rel % SCREEN_BPL;
    return (rel / SCREEN_BPL) * 2 + bank;
}

/* Move(Mem[$B800:0], dst, n) */
void graph_to_cga(unsigned char *dst, int n)
{
    int i, x, y;

    for (i = 0; i < n; i++) {
        y = cga_to_line(i, &x);
        dst[i] = y < 0 ? 0 : screen[y * SCREEN_BPL + x];
    }
}

/* Move(src, Mem[$B800:0], n) */
void graph_from_cga(const unsigned char *src, int n)
{
    int i, x, y;

    for (i = 0; i < n; i++) {
        y = cga_to_line(i, &x);
        if (y >= 0)
            screen[y * SCREEN_BPL + x] = src[i];
    }
    dirty = 1;
}

/* ---------------------------------------------------------------------------
 *  Same as BIOS int 10h AH=06 (scroll window up) in graphics mode 6.
 *  Character cells are 8x8, lines=0 clears the window.  Blank lines use the color of bit 0 of attr.
 * ------------------------------------------------------------------------- */
void graph_bios_scroll_up(int lines, int top, int left, int bottom, int right, int attr)
{
    int rows, y, x0, w, fill;

    if (right > 79) right = 79;
    if (bottom > 24) bottom = 24;
    if (left > right || top > bottom)
        return;
    rows = bottom - top + 1;
    if (lines == 0 || lines > rows)
        lines = rows;
    x0 = left;
    w = right - left + 1;
    fill = (attr & 1) ? 0xFF : 0x00;

    for (y = top * 8; y < (bottom + 1 - lines) * 8; y++)
        memcpy(screen + y * SCREEN_BPL + x0, screen + (y + lines * 8) * SCREEN_BPL + x0, w);
    for (; y < (bottom + 1) * 8; y++)
        memset(screen + y * SCREEN_BPL + x0, fill, w);
    dirty = 1;
}

/* ---------------------------------------------------------------------------
 *  PutImage(x, y, bitmap, op)   Graph 0C93:0E93 + CGA driver restorebitmap
 *  bitmap = word width-1, word height-1, (width+7)/8 bytes per line.
 *  The Graph unit clips the height only at the bottom of the screen; if the image goes past the right edge
 *  or left/top is negative, it is not drawn at all.
 *  op: 0 COPY, 1 XOR, 2 OR, 3 AND, 4 NOT(COPY inverted)
 * ------------------------------------------------------------------------- */
void graph_put_image(int x, int y, const unsigned char *img, int op)
{
    unsigned w1 = img[0] | img[1] << 8;
    unsigned h1 = img[2] | img[3] << 8;
    unsigned lim;
    const unsigned char *src = img + 4;
    int bpr = (w1 + 8) / 8;
    int row, i, nbits;

    x += vp_x1;
    y += vp_y1;
    lim = (unsigned)(SCREEN_H - 1 - y) & 0xFFFF;
    if (lim < h1)
        h1 = lim;
    if ((long)x + (long)w1 > SCREEN_W - 1 || x < 0 || y < 0)
        return;
    if (y + (int)h1 > SCREEN_H - 1)            /* the original wrote off screen - here it is clipped */
        h1 = SCREEN_H - 1 - y;

    /* The driver masks bits beyond the width only for COPY/AND/NOT; XOR/OR write the whole last byte */
    nbits = (op == 1 || op == 2) ? bpr * 8 : (int)w1 + 1;

    for (row = 0; row <= (int)h1; row++, src += bpr) {
        unsigned char *dst = screen + (y + row) * SCREEN_BPL;
        for (i = 0; i < nbits; i++) {
            int s = (src[i >> 3] >> (7 - (i & 7))) & 1;
            int px = x + i;
            unsigned char bit = 0x80 >> (px & 7);
            unsigned char *d = dst + (px >> 3);
            int cur = (*d & bit) != 0;
            int v;

            if (px >= SCREEN_W)
                break;
            switch (op) {
            case 1:  v = cur ^ s; break;
            case 2:  v = cur | s; break;
            case 3:  v = cur & s; break;
            case 4:  v = !s;      break;
            default: v = s;       break;
            }
            if (v) *d |= bit; else *d &= ~bit;
        }
    }
    dirty = 1;
}

/* SetColor - in CGAHi the driver writes 1 for anything non-zero */
void graph_set_color(int c)
{
    draw_color = (c & 0xFF) != 0;
}

/* ---------------------------------------------------------------------------
 *  Line(x1, y1, x2, y2)  - viewport-relative coordinates, clipped outside the viewport.
 * ------------------------------------------------------------------------- */
void graph_line(int x1, int y1, int x2, int y2)
{
    int dx, dy, sx, sy, err, e2;
    int cx1, cy1, cx2, cy2;

    x1 += vp_x1; x2 += vp_x1;
    y1 += vp_y1; y2 += vp_y1;
    if (vp_clip) { cx1 = vp_x1; cy1 = vp_y1; cx2 = vp_x2; cy2 = vp_y2; }
    else         { cx1 = 0; cy1 = 0; cx2 = SCREEN_W - 1; cy2 = SCREEN_H - 1; }

    dx = x2 > x1 ? x2 - x1 : x1 - x2;
    dy = y2 > y1 ? y2 - y1 : y1 - y2;
    sx = x1 < x2 ? 1 : -1;
    sy = y1 < y2 ? 1 : -1;
    err = dx - dy;
    for (;;) {
        if (x1 >= cx1 && x1 <= cx2 && y1 >= cy1 && y1 <= cy2)
            put_pixel(x1, y1, draw_color);
        if (x1 == x2 && y1 == y2)
            break;
        e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
    dirty = 1;
}

/* Rectangle = four lines (same order as Graph 0C93:0CC2) */
void graph_rectangle(int x1, int y1, int x2, int y2)
{
    graph_line(x1, y1, x2, y1);
    graph_line(x2, y1, x2, y2);
    graph_line(x2, y2, x1, y2);
    graph_line(x1, y2, x1, y1);
}

/* SetViewPort - ignored if values are invalid (original: GraphResult = grError) */
void graph_set_viewport(int x1, int y1, int x2, int y2, int clip)
{
    if (x1 < 0 || y1 < 0 || x2 > SCREEN_W - 1 || y2 > SCREEN_H - 1 || x2 < x1 || y2 < y1)
        return;
    vp_x1 = x1; vp_y1 = y1; vp_x2 = x2; vp_y2 = y2;
    vp_clip = clip & 0xFF;
}

/* ClearViewPort - fill the viewport with the background color (0) */
void graph_clear_viewport(void)
{
    int y;

    for (y = vp_y1; y <= vp_y2; y++) {
        int x;
        for (x = vp_x1; x <= vp_x2; x++)
            put_pixel(x, y, 0);
    }
    dirty = 1;
}

/* ClearDevice - the driver clears the whole screen with a BIOS scroll */
void graph_clear_device(void)
{
    memset(screen, 0, sizeof screen);
    dirty = 1;
}

/* Test build (KV_TEST): current screen as PBM */
void graph_dump(const char *name)
{
    char path[80];
    FILE *f;
    int i;

    sprintf(path, "%s.pbm", name);
    f = fopen(path, "wb");
    if (!f)
        return;
    fprintf(f, "P4\n640 200\n");
    for (i = 0; i < SCREEN_H * SCREEN_BPL; i++)
        fputc(~screen[i] & 0xFF, f);
    fclose(f);
}
