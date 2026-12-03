/* plat.h - what the translated program runtime (orrt.c) expects from the platform (DOS build sys_dos.c / test build hosttest.c) */
#ifndef PLAT_H
#define PLAT_H

#include <stdint.h>

/* When one tick passes at frame end (poll point) (DOS build: wait for the original PC speed and present the screen,
 * test build: capture/quit) */
void plat_tick(uint32_t tick);
/* CPU-speed empty loop (already added to or_cyc): the DOS build waits that long */
void plat_spin(void);
/* One keyboard scan code received by now (up to tick) (-1 if none, release is |0x80) */
int plat_key(uint32_t tick);
/* Read the PIT 0 counter (the original mixes it into random numbers) */
uint8_t plat_pit(void);
/* The original changes the screen mode (int 10h AH=0) */
void plat_mode(int mode);
void plat_fatal(const char *msg);

/* orrt.c */
void or_init(void);
void or_run(void);                      /* returns when the program ends (int 20h / retf PSP:0) */
extern uint32_t or_ticks;               /* elapsed ticks (= end-of-frame polls) */
extern uint32_t or_npoll;               /* number of poll points passed */
extern uint32_t or_nirq;
extern uint32_t or_cyc;                 /* estimated 8088 clocks (excluding empty loops) */
extern uint32_t or_spins;               /* empty loop (loop $) iterations */
extern int or_exitcode;
extern uint8_t or_port60;
extern uint8_t or_cga_color;            /* 3D9 (changed by int 10h AH=0Bh) */
extern int or_vmode;
/* Hook called by the test build at every poll (state logging) */
extern void (*or_poll_hook)(int irq);

#endif
