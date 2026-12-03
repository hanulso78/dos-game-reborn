/* plat.h - what the translated program's runtime (bbrt.c) needs from the platform (DOS: sys_dos.c / test: hosttest.c) */
#ifndef PLAT_H
#define PLAT_H

#include <stdint.h>

/* Virtual clock: 8088 4.77MHz clocks (bb_cyc).  A 'tick' = 1/18.2 s = 65536*4 clocks (one BIOS clock step).
 * Key scripts and screenshots count in these ticks. */
#define BB_TICK_SHIFT 18

/* Each time a tick passes at a poll point (DOS: wait to keep original PC speed and show the screen,
 * test build: screenshots/quit) */
void plat_tick(uint32_t tick);
/* At every poll: wait until real time catches up with the virtual clock cyc (8088 clocks) (DOS).  The test build just returns */
void plat_pace(uint64_t cyc);
/* One keyboard scan code that has arrived by now (up to tick) (-1 if none, release is |0x80) */
int plat_key(uint32_t tick);
/* Speaker (PIT channel 2 divisor, enable bits of port 61h) */
void plat_sound(uint16_t div, int on);
/* The original changes the video mode (int 10h AH=0) */
void plat_mode(int mode);
void plat_fatal(const char *msg);

/* bbrt.c */
void bb_init(void);
void bb_run(void);                      /* returns when the program ends (int 20h / retf PSP:0) */
extern uint32_t bb_ticks;               /* ticks passed (bb_cyc >> BB_TICK_SHIFT as seen at polls) */
extern uint32_t bb_npoll;               /* number of poll points passed */
extern uint32_t bb_nirq;
extern uint32_t bb_spins;
extern int bb_exitcode;
extern uint8_t bb_port60;
extern uint8_t bb_cga_color;            /* 3D9 (changed by int 10h AH=0Bh) */
extern int bb_vmode;
/* Hook the test build calls at every poll (state logging) */
extern void (*bb_poll_hook)(int irq);

#endif
