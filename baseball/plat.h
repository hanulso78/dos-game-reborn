/* plat.h - what the translated program runtime (bbrt.c) needs from the platform (DOS build sys_dos.c / test build hosttest.c) */
#ifndef PLAT_H
#define PLAT_H

#include <stdint.h>

/* when one tick elapses (DOS build: real-time sync + screen output).  tick = new tick number */
void plat_tick(uint32_t tick);
/* one keyboard scan code received so far (up to tick) (-1 if none, release is |0x80) */
int plat_key(uint32_t tick);
/* speaker/PIT ports (42h, 43h, 61h) */
void plat_sound(uint16_t port, uint8_t v);
/* joystick (201h) */
uint8_t plat_joy(void);
/* the original changes the video mode (int 10h AH=0) */
void plat_mode(int mode);
/* where the data files are (with trailing /, empty = current directory) */
extern char plat_datadir[260];
/* where files written by the game (BALL.GAM, team files) go */
extern char plat_savedir[260];
/* program exit (when SELECT ends, BALL follows: decided by sys_dos / hosttest) / fatal error */
void plat_exit(int code);
void plat_fatal(const char *msg);

/* bbrt.c */
#define BB_SEL 0
#define BB_BALL 1
void bb_init(int game);
void bb_run(void);                      /* returns when the program ends (int 21h 4Ch / int 20h) */
extern uint32_t bb_ticks;               /* ticks elapsed */
extern uint32_t bb_npoll;               /* number of poll points passed */
extern uint32_t bb_nirq;
extern int bb_game;
extern int bb_exitcode;
extern uint8_t bb_port60;
extern uint8_t bb_cga_mode, bb_cga_color; /* 3D8 / 3D9 */
extern int bb_vmode;
/* hook the test build calls at every poll (state logging) */
extern void (*bb_poll_hook)(int irq);

#endif
