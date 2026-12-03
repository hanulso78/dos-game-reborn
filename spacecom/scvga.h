/* scvga.h - 256-color enhanced build (scvga.c): what the runtime and platform use */
#ifndef SCVGA_H
#define SCVGA_H
#include <stdint.h>

extern int scvga_on;
int scvga_load(const char *path);       /* enable (the data is inside the executable: path is unused) */
void scvga_mode(int mode);              /* int 10h mode change */
void scvga_text(int attr);              /* BIOS text printing start (attribute) / end (-1) */
int scvga_present(uint8_t *dst);        /* only changed lines into dst (320x200) (0 if nothing changed) */
void scvga_frame(uint8_t *dst);         /* all lines into dst (for snapshots) */
const uint8_t *scvga_palette(void);     /* 256 x RGB (0..255) */
uint32_t scvga_palgen(void);

#endif
