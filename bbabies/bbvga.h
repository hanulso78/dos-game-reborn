/* bbvga.h - 256-color remaster (bbvga.c): what the runtime and the platform use */
#ifndef BBVGA_H
#define BBVGA_H
#include <stdint.h>

extern int bbvga_on;
extern int bbvga_trk;
int bbvga_load(void);                   /* turn on (all data is inside the exe) */
void bbvga_mode(int mode);              /* int 10h mode change */
int bbvga_present(uint8_t *dst);        /* changed rows only into dst (320x200); 0 if nothing changed */
void bbvga_frame(uint8_t *dst);         /* every row into dst (for screenshots) */
const uint8_t *bbvga_palette(void);     /* 256 x RGB (0..255) */
uint32_t bbvga_palgen(void);

#endif
