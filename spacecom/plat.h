/* plat.h - what the translated program's runtime (scrt.c) expects from the platform (DOS build sys_dos.c / test build hosttest.c) */
#ifndef PLAT_H
#define PLAT_H

#include <stdint.h>

/* One tick of the original timer = PIT 0 divisor 0x051E -> 1193182/1310 = 910.8 Hz */
#define SC_HZ (1193182.0 / 1310.0)

/* May the next tick run now (test build: always -> one tick per poll; DOS build: has the real time come) */
int plat_due(uint32_t tick);
/* When a tick passes (DOS build: present the screen, test build: snapshots/end) */
void plat_tick(uint32_t tick);
/* One keyboard scan code received so far (up to tick) (-1 if none, release is |0x80) */
int plat_key(uint32_t tick);
/* Speaker/PIT channel 2 ports (42h, 43h, 61h) */
void plat_sound(uint16_t port, uint8_t v);
/* Read the PIT 0 counter (the original reads it at startup as a random seed) */
uint8_t plat_pit(void);
/* Busy loop wasting time at CPU speed (8088 4.77MHz clock count) */
void plat_delay(uint32_t cycles);
/* The original changes the video mode (int 10h AH=0) */
void plat_mode(int mode);
/* In text mode (2/3) the original prints characters through the BIOS (AH=02 cursor / 0Eh char): the DOS build uses the real BIOS */
void plat_bios_text(uint8_t ah, uint8_t al, uint16_t dx);
void plat_fatal(const char *msg);

/* scrt.c */
void sc_init(void);
void sc_run(void);                      /* returns when the program ends (int 20h) */
extern uint32_t sc_ticks;               /* ticks elapsed (910Hz) */
extern uint32_t sc_npoll;               /* number of poll points passed */
extern uint32_t sc_nirq;
extern int sc_exitcode;
extern uint8_t sc_port60;
extern uint8_t sc_cga_color;            /* 3D9 (changed by int 10h AH=0Bh) */
extern int sc_vmode;
/* Hook the test build calls at every poll (state logging) */
extern void (*sc_poll_hook)(int irq);

#endif
