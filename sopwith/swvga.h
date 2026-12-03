/* ============================================================================
 *  swvga.h  -  remaster screen (SOPVGA.EXE)
 * ========================================================================== */
#ifndef SWVGA_H
#define SWVGA_H

extern unsigned char vbuf[64000];       /* 320x200, one byte per pixel */
extern unsigned char vpal[256][3];      /* VGA DAC values (0..63) */

void vga_init(void);                    /* palette, font */
void vga_capture(void);                 /* a game frame has ended - record the state */
void vga_render(double frac);           /* frac: from the last frame to this one (0..1) */
void vga_title(void);                   /* title (original swtitle) */
void vga_menu(int which);               /* 1 play mode, 2 keyboard */
void vga_gamestart(void);               /* a round has started (original initdisp(0)) */
void vga_alloc(int index);              /* an object slot was newly used (not interpolated) */

/* swopl.c - AdLib background music (SOUND.DAT) */
enum { MUS_NONE, MUS_TITLE, MUS_FLY, MUS_WIN, MUS_OVER, MUS_COUNT };
void music_want(int which);             /* request a tune (left alone if the same) */
void music_poll(void);                  /* at every waiting point */
void music_off(void);
void opl_music(int on);                 /* turned on/off at the original title hooks */
int  opl_playing(void);                 /* title tune is playing on the AdLib */

#endif
