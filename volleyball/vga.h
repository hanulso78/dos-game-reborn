/* vga.h - VGA 256-color version (AVVGA.EXE) : redraws the screen from the game state */
#ifndef VGA_H
#define VGA_H
#include "av.h"

typedef struct {
    short w, h, ox, oy;            /* size, offset of the drawing from the original image's top left */
    const u8 *px;                  /* 0 = transparent */
} vspr;

enum { VS_P1 = 0, VS_P2 = 4, VS_BALL = 8, VS_NET = 12, VS_P1B = 13, VS_P2B = 17, VS_CLOUD = 21 };   /* ..B = eyes-closed image */

/* vgadata.c (tools/vgaart.py) */
extern const u8 vga_pal[768];      /* 0..63 */
extern const u8 vga_bg[64000];
extern const u8 vga_shade[256];    /* darkened colors */
extern const vspr vga_spr[25];
extern const u8 vga_glint[256], vga_glint2[256], vga_spark[256];   /* sea glints (strong/faint gold, white) */
extern const u8 vga_cloudlit[256];  /* sunlit clouds (brightened to gold) */
extern const u8 vga_shore[320];
extern const u8 vga_wave[6];      /* waves: water, faint water, foam, faint foam, wet sand, drying sand */    /* shoreline y for each x */
extern const short vga_cloud[4][3];/* cloud x, y, frames per 1-pixel move */

/* palette 240.. : text and menu bar */
enum { C_TEXT = 240, C_SHADOW, C_WHITE, C_BARTXT, C_BAR0, C_BORDER = 249, C_BORDER2, C_CREDIT };

void vga_compose(u8 *fb, int playing);
#endif
