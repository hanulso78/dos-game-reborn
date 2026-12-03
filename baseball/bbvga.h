/* bbvga.h - 256-color remaster (bbvga.c): hooks called by the translated code and things the platform uses */
#ifndef BBVGA_H
#define BBVGA_H
#include <stdint.h>
#ifdef BBVGA
void bbvga_hook(uint32_t at);
#define VH(a) bbvga_hook(a)

extern int bbvga_on;
int bbvga_load(const char *path);       /* read BBVGA.DAT (0 = missing) */
void bbvga_game(int game);              /* BB_SEL / BB_BALL was just loaded (clear shadow layer, paint fixed pictures) */
void bbvga_mode(int mode);              /* int 10h mode change */
void bbvga_text(int attr);              /* start (attribute) / end (-1) of BIOS text output: background transparent */
int bbvga_frame(uint8_t *dst);          /* to 320x200 8-bit: writes only changed rows to dst (0 if nothing changed) */
void bbvga_frame_full(uint8_t *dst);    /* all rows to dst (for screenshots) */
const uint8_t *bbvga_palette(void);     /* 256 x RGB (0..255) */
uint32_t bbvga_palgen(void);
/* test build: per-pixel map of whether the shadow layer matched (1 = picture, 0 = fallback color) */
extern uint8_t bbvga_hit[64000];
extern unsigned long bbvga_nmiss;
#else
#define VH(a) ((void)0)
#endif
#endif
