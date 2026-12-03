/* sys.h - between the DOS platform and the loader */
#ifndef SYS_H
#define SYS_H
#include "dig.h"

extern volatile u32 pit_clock;
extern int speed_x10, speed_extra_ms;

void sys_startup(void);
void sys_shutdown(void);
void sys_present(int force);
void sys_invalidate(void);
void sys_wait_us(u32 us);

/* used by the loader */
void sys_cgaview(int on);      /* remaster: 1 = show the CGA screen as-is (loader), 0 = 256-color compositing (game) */
int  sys_is_vga(void);
void sys_setdac(const u8 *pal);            /* 256 x RGB (0..63) */
void sys_vga_raw(const u8 *pix);           /* directly to the mode 13h screen */
void sys_beep(void);
void sys_kbflush(void);                    /* empty the BIOS keyboard buffer */
void sys_test_init(void);                  /* DIGTEST test mode */
void sys_textscreen(const u8 *cells);      /* 80x25 chars/attributes */
void sys_hook_kbd(int on);
void sys_hook_timer(int on);

/* loader (ld_*.c) */
void ld_poll(void);            /* return to the loader if a game-ending key (ESC/F10) arrived */
#endif
