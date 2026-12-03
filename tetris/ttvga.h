/* ttvga.h - remaster (TETVGA): the part that shows the CGA screen in 256 colors */
#ifndef TTVGA_H
#define TTVGA_H

#include <stdint.h>

extern uint8_t vga_pal[256][3];     /* palette (0..63) */
extern uint32_t vga_ms;             /* current time (ms) - used for twinkling things */

int vga_load(const char *path);     /* read TTVGA.DAT (0 = missing) */
void vga_reset(void);               /* attach piece cell color tables */
void vga_file_read(const char *name, uint32_t lin, uint32_t pos, uint32_t n);
void vga_render(uint8_t *out);      /* CGA screen at B800 + color table -> 320x200 256 colors */

/* ---- background music (ttmusic.c, AdLib OPL2 + VGM) ---- */
enum { MUS_NONE = 0, MUS_SPLASH, MUS_TITLE,
       MUS_L1, MUS_L2, MUS_L3, MUS_L4, MUS_L5, MUS_L6, MUS_L7, MUS_L8, MUS_L9, MUS_L10,
       MUS_ADVANCE, MUS_OVER, MUS_TOP10, MUS_HIGH, MUS_COUNT };

int vga_music(void);                /* song matching the current scene */
int music_muted(void);              /* was sound turned off in the game (S key) */
void music_want(int which);
void music_poll(void);
void music_off(void);
int music_found(void);
int music_done(int which);
extern long music_writes;           /* for tests: number of AdLib writes */
extern long music_us, music_polls;

#endif
