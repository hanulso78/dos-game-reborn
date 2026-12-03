/* socvga.h - 256-color remaster (SOCVGA)
 *
 *  The original driver (EGAIO) runs unchanged and draws into the EGA planar emulation (vga.c).  Beside it sits one more
 *  per-pixel 'shade' (0..15) layer.  When the translated code passes the driver's drawing spots (tools/vhooks.txt), socvga_hook
 *  sets the 'context' (pitch tile / sprite frame / text / fill) and origin, and when a pixel is written to the EGA,
 *  vga.c derives that pixel's shade from the context and records it (latch copies copy the shade too).
 *  On output, color = original EGA color * 16 + shade  ->  256 colors as a 16-step ramp per original color.
 */
#ifndef SOCVGA_H
#define SOCVGA_H

#include <stdint.h>

extern int socvga_on;
extern void (*socvga_sound)(int ax, int si);
extern void (*socvga_kick)(void);
extern void (*socvga_foul)(void);
extern void (*socvga_restart)(int type);
extern uint8_t vsh[0x10000 * 8];        /* shade per pixel (plane offset*8 + pixel 0..7 from the left) */

/* from vga.c: shade for pixel b (0=left) of this byte (off) when it is newly drawn */
uint8_t socvga_shade(uint32_t off, int b);
/* shades of this byte's pixels (bits of aff, left = 0x80) in one go.  chg = pixels whose color actually changed */
void socvga_shade8(uint32_t off, uint8_t aff, uint8_t chg);
int socvga_kind(void);
/* hooks for the translated code (at tools/vhooks.txt spots) */
void socvga_hook(uint32_t lin);
#ifdef SOCVGA
#define VH(a) socvga_hook(a)
#else
#define VH(a) ((void)0)
#endif

/* from the platform */
int socvga_load(const char *fn);
void socvga_mode(int mode);
const uint8_t *socvga_palette(void);    /* 256*3, 0..255 */
uint32_t socvga_palgen(void);
int socvga_frame(uint8_t *dst);         /* visible page in 256 colors (0 if nothing changed) */
void socvga_game(int game);             /* 0 indoor, 1 outdoor */

#endif
