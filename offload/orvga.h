/* orvga.h - 256-color remaster (orvga.c) */
#ifndef ORVGA_H
#define ORVGA_H

#include <stdint.h>

extern int orvga_on;                    /* data present, shown in 256 colors? */
int orvga_load(void);                   /* prepare data (orvgatab.c is inside the executable) */
void orvga_mode(int mode);              /* the original changes the screen mode */
void orvga_frame(uint8_t *dst);         /* composite one 320x200 256-color frame */
int orvga_present(uint8_t *dst);        /* composite into dst (1 = drawn) */
const uint8_t *orvga_palette(void);     /* 768 bytes (0..255) */
uint32_t orvga_palgen(void);            /* increases every time the palette changes */
void orvga_clear_row(int y);            /* zero a whole CGA row (30F0 fast version): clears tags too */

#endif
