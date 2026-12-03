/* mus.h - remaster background music (AdLib VGM, mus.c) */
#ifndef MUS_H
#define MUS_H
#include "dig.h"

#define MUS_SONGS 3                     /* original music(n): 0 bonus, 1 game, 2 death */

void mus_init(void);
void mus_shutdown(void);
int  mus_active(void);                  /* AdLib handles the music (speaker music turned off) */
void mus_play(int tune);
void mus_stop(void);
void mus_poll(void);
void mus_status(char *buf);

u32  sys_pit_now(void);                 /* sys_dos.c: PIT clocks (1193182 Hz) */
#endif
