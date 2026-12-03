/* skbvga.h  -  remaster 256-color shadow and screen composition */
#ifndef SKBVGA_H
#define SKBVGA_H
#include <stdint.h>

enum { SC_TEXT, SC_TITLE, SC_LOBBY, SC_PLAYERS, SC_LEVEL, SC_EDITOR, SC_SELECT, SC_TOUR, SC_PAUSE, SC_ICONS, SC_ELEV };

extern uint8_t vga_pal[256][3];
extern int vga_scene;
extern char vga_picname[13];

int vga_load(const char *path);         /* SKBVGA.DAT */
void vga_reset(void);                   /* after cpu_reset: EXE picture colors */
void vga_file_read(const char *name, uint32_t lin, uint32_t pos, uint32_t n);
void vga_render(uint8_t *out);          /* 320x200 color indices */
int vga_music(void);                    /* song for the current scene (MUS_...) */
extern int vga_in_tune;
extern uint32_t vga_ms;                 /* DOS build: current time (ms) */                 /* playing the original victory tune (speaker) */

/* skbopl.c - AdLib background music */
enum { MUS_NONE, MUS_TITLE, MUS_PLAY, MUS_WIN, MUS_COUNT };
void music_want(int which);
void music_poll(void);
void music_off(void);
int music_muted(void);
int music_found(void);

#endif
