/* hh.h - Hard Hat Mack C version: machine state and platform boundary
 *
 *   Registers, flags and memory used by hhcode.c (translation made by tools/asm2c.py), and
 *   the functions the platform (sys_dos.c / tools/hosttest.c) must provide.
 */
#ifndef HH_H
#define HH_H
#include <stdint.h>

typedef union { uint16_t x; struct { uint8_t l, h; } b; } reg16;
extern reg16 rA, rB, rC, rD;
extern uint16_t SI, DI, BP, SP, ES_;
extern uint8_t CF, ZF, SF, OF, AF, PF;
extern uint8_t M[];                 /* 1MB real-mode memory (game = 1000:0000, CGA = B800:0000) */
extern const uint8_t PAR[256];      /* even parity */
extern uint32_t cyc, cyc_next;      /* estimated 8088 cycles (4.77MHz) */

#define AX rA.x
#define BX rB.x
#define CX rC.x
#define DX rD.x
#define AL rA.b.l
#define AH rA.b.h
#define BL rB.b.l
#define BH rB.b.h
#define CL rC.b.l
#define CH rC.b.h
#define DL rD.b.l
#define DH rD.b.h

#define GAME 0x10000u               /* linear address of the game segment */
#define VRAM 0xB8000u

static inline uint16_t RW(uint32_t a) { return (uint16_t)(M[a] | (M[a + 1] << 8)); }
static inline void WW(uint32_t a, uint32_t v) { M[a] = (uint8_t)v; M[a + 1] = (uint8_t)(v >> 8); }
static inline void PUSH(uint16_t v) { SP -= 2; WW(GAME + SP, v); }
static inline uint16_t POP(void) { uint16_t v = RW(GAME + SP); SP += 2; return v; }
static inline uint16_t FLAGS(void)
{
    return (uint16_t)(CF | 2 | (PF << 2) | (AF << 4) | (ZF << 6) | (SF << 7) | 0x200 | (OF << 11));
}
static inline void SETFLAGS(uint16_t f)
{
    CF = f & 1; PF = (f >> 2) & 1; AF = (f >> 4) & 1; ZF = (f >> 6) & 1; SF = (f >> 7) & 1; OF = (f >> 11) & 1;
}

void hh_sync(void);                 /* when cyc passes cyc_next: speed sync, screen, keyboard */
#define CY(n) do { cyc += (n); if ((int32_t)(cyc - cyc_next) >= 0) hh_sync(); } while (0)

/* ---- platform ---- */
uint8_t io_in(uint16_t port);
void io_out(uint16_t port, uint8_t v);
void int10(void);
int kbd_poll(uint16_t at);          /* 0 = continue, 1 = F10 (to the setup screen),
                                       0BBC/0CB6/0D72/0BDB = unwind the stack and go there (level switch) */
extern int hh_level;
int hh_stage_move(int dir);         /* level switch: value for kbd_poll to return */                /* current level (1..3, recorded when passing a level entry point) */
void hh_fault(uint16_t at);

/* ---- VGA build: tracking screen writes (vga.c) ---- */
#ifdef HHVGA
void vl_and(uint32_t a, uint16_t m);
void vl_or(uint32_t a, uint16_t v, uint16_t src, uint8_t sh);
void vl_xorpix(uint32_t a, uint8_t v);
void vga_cls(void);
void vga_xspr(uint16_t shape, uint16_t x, uint16_t y);
void vga_draw(int kind, uint16_t shape, uint16_t x, uint16_t y);  /* 0 draw over, 1 erase, 2 OR */
#define VH(x) x
#else
#define VH(x) ((void)0)
#endif

/* ---- hhcode.c / hhmem.c ---- */
void hh_run(void);
void hh_init(void);                 /* memory as DOS leaves it after loading a COM */
int hh_irq(uint8_t sc, uint16_t at);/* keyboard interrupt effects. 1 = F10, 2 = F1 (quit) */
extern const uint8_t hh_com[];
extern const unsigned hh_com_len;

#endif
