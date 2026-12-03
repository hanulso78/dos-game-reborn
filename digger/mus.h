/* mus.h - 개선판 배경음악 (애드립 VGM, mus.c) */
#ifndef MUS_H
#define MUS_H
#include "dig.h"

#define MUS_SONGS 3                     /* 원판 music(n): 0 보너스, 1 게임, 2 죽음 */

void mus_init(void);
void mus_shutdown(void);
int  mus_active(void);                  /* 애드립이 음악을 맡는다 (스피커 음악은 끈다) */
void mus_play(int tune);
void mus_stop(void);
void mus_poll(void);
void mus_status(char *buf);

u32  sys_pit_now(void);                 /* sys_dos.c: PIT 클록 (1193182 Hz) */
#endif
