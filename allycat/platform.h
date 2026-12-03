/* ============================================================================
 *  platform.h  -  Internal wiring of the DOS version (sys_dos.c <-> screen/music backends)
 * ----------------------------------------------------------------------------
 *  Original (ALLEY.EXE)     vidcga.c   CGA 4 colors shown as is on VGA 320x200 (mode 13h)
 *  Enhanced (ALLEYVGA.EXE)  vid256.c   256-color screen following colors per sprite
 *                           musvgm.c   AdLib background music (SOUND.DAT)
 * ========================================================================== */
#ifndef PLATFORM_H
#define PLATFORM_H

extern volatile int quit_requested;     /* Ctrl-Alt-Del */

int video_open(void);
void video_close(void);
void video_present(void);
void video_palette_changed(void);
void video_dump(const char *name);      /* test build: current screen to <name>.BMP */
void write_bmp(const char *name, const uint8_t *pixels, const uint8_t pal[][3], int colors);

void extra_init(void);                  /* music etc. of the enhanced build */
void extra_poll(void);

#endif
