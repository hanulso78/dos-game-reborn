/* plat.h - what the translated program runtime (socrt.c) needs from the platform (DOS build sys_dos.c / test build hosttest.c) */
#ifndef PLAT_H
#define PLAT_H

#include <stdint.h>

/* when one tick elapses at a poll point (DOS build: real-time sync + screen output).  tick = new tick number */
void plat_tick(uint32_t tick);
/* one keyboard scan code received so far (up to tick) (-1 if none) */
int plat_key(uint32_t tick);
/* speaker/PIT ports (42h, 43h, 61h), joystick (201h) */
void plat_sound(uint16_t port, uint8_t v);
uint8_t plat_joy(void);
/* the original changes the video mode (int 10h AH=0) */
void plat_mode(int mode);
/* where the data files are (with trailing /, empty = current directory) */
extern char plat_datadir[260];
/* where files written by the game (control panel saves) go */
extern char plat_savedir[260];
/* program exit / fatal error */
void plat_exit(int code);
void plat_fatal(const char *msg);

/* socrt.c */
void soc_init(int game, int adapter);   /* game 0 = indoor (in), 1 = outdoor (out); adapter 'E' */
void soc_run(void);
extern uint32_t soc_ticks;              /* ticks elapsed at poll points */
extern uint32_t soc_npoll;              /* number of poll points passed */
extern uint32_t soc_nirq;
extern int soc_game;
extern uint8_t soc_port60;
/* hook the test build calls at every poll (state logging) */
extern void (*soc_poll_hook)(int irq);

#endif
