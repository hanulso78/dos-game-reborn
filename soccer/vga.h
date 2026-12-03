/* vga.h - EGA planar memory emulation (the original driver EGAIO drives A000 and 3C4/3CE/3D4/3C0 directly)
 *
 *  For speed, the four planes are interleaved in one 32-bit word: byte p of vp[off] = plane p.
 *  Latch reads/writes and write modes 0/1/2 are all a few 32-bit operations (light even on a 486).
 */
#ifndef VGA_H
#define VGA_H

#include <stdint.h>

typedef struct {
    uint32_t vp[0x10000];       /* planes 0..3 interleaved */
    uint32_t latch;
    uint8_t seq[8], gc[9];
    uint8_t seqi, gci;
    uint8_t crtc[32], crtci;    /* CRTC (0C/0D = screen start address) */
    uint8_t atc[16], atci, atcflip;     /* palette: EGA 64-color indices (rgbRGB) */
    int mode;
    uint32_t gen;               /* incremented whenever planar memory changes */
    uint32_t palgen;            /* whenever the ATC changes */
    /* values pre-expanded from the registers (updated by vga_out) */
    uint32_t mm32, bm32, sr32, esr32;
    int wmode, fn, rot, rmode, rmap;
    int fastw;                  /* 1: write mode 1 (latch copy), 2: simple mode 0 (function 0, no rotate/set-reset, bit mask FF) */
    uint32_t latch_off;
    uint8_t pan;                /* attribute register 13h: horizontal fine scroll (0..7 pixels) */
    uint32_t npan;              /* number of writes to 13h (for tests) */
} vga_t;

extern vga_t V;
extern uint32_t vga_oldw;
void vga_line_map(const uint8_t *line, uint8_t *dst, int y, int pan);   /* 41-byte row -> 320 visible pixels */

#define PL(p, off) ((uint8_t)(V.vp[off] >> ((p) * 8)))

void vga_reset(void);
void vga_setmode(int mode);
uint8_t vga_rb(uint32_t off);
void vga_wb(uint32_t off, uint8_t v);
void vga_out(uint16_t port, uint8_t v);
/* start address of the currently visible area (CRTC 0C/0D) */
uint32_t vga_start(void);
/* 320x200 from start address start as color indices (0..15) */
void vga_frame(uint32_t start, uint8_t *dst);
/* unpack plane p into 64KB (for test build comparison) */
void vga_plane(int p, uint8_t *dst);
/* EGA 64-color index -> RGB 0..255 */
void ega_rgb(int c, uint8_t *rgb);
/* table expanding a byte (8 pixels) into 8 color indices in two words */
extern uint32_t vga_spread[256][2];
/* byte of plane p -> color index bits of 8 pixels (shifted by p, and by 4 more for the 256-color build) */
extern uint32_t vga_sp4[4][256][2], vga_sp8[4][256][2];
extern unsigned long vga_nrb, vga_nwb;

#endif
