/* ============================================================================
 *  cpu.h  -  8086 state and memory used by the translated code (skbcode.c)
 * ----------------------------------------------------------------------------
 *  The original is hand-written assembly: it passes values in registers and switches segments constantly.
 *  So the translated C also keeps the registers as global variables, and memory is a flat array
 *  M[] (1MB + 64KB) using real-mode addresses directly.  Segment:offset arithmetic, 16-bit overflow and
 *  even the stack contents match the original, so memory can be compared wholesale with the emulator (tools/emu.py).
 *
 *  The original's load segment is LOADSEG (the PSP is 10h before it).  SEG(x) converts a segment value x
 *  inside the original EXE into the actual segment (relocation).
 * ========================================================================== */
#ifndef CPU_H
#define CPU_H

#include <stdint.h>

#define LOADSEG 0x1000
#define SEG(x) ((uint16_t)(LOADSEG + (x)))
#define MEMSIZE 0x110000

/* The original's segments */
#define CSEG SEG(0x0000)        /* code (the first 0A8Ch is data) */
#define SSEG SEG(0x0A2C)        /* stack (200 bytes) */
#define DSEG SEG(0x0A39)        /* data: variables, strings, two screen buffers, pictures */
#define GSEG1 SEG(0x180C)       /* pictures */
#define GSEG2 SEG(0x2703)       /* pictures (lobby man) */
#define GSEG3 SEG(0x2CA1)
#define GSEG4 SEG(0x2CEC)

extern uint8_t M[MEMSIZE];

typedef union {
    uint16_t x;
    struct {
        uint8_t l, h;
    } b;
} reg16_t;

extern reg16_t cpu_a, cpu_b, cpu_c, cpu_d;
extern uint16_t SI, DI, BP, SP, CS_, DS_, ES_, SS_;
extern int CF, ZF, SF, OF;

#define AX cpu_a.x
#define AL cpu_a.b.l
#define AH cpu_a.b.h
#define BX cpu_b.x
#define BL cpu_b.b.l
#define BH cpu_b.b.h
#define CX cpu_c.x
#define CL cpu_c.b.l
#define CH cpu_c.b.h
#define DX cpu_d.x
#define DL cpu_d.b.l
#define DH cpu_d.b.h

#define LIN(s, o) (((uint32_t)(uint16_t)(s) << 4) + (uint16_t)(o))

/* The remaster (SKBVGA) keeps a shadow color COL[] for every memory byte: one 256-color index for each
 * of the byte's four pixels (2 bits each, high bits = left); 0 means "no color" (drawn with the original CGA value).
 * Plain writes (WB/WW) clear the color, string copies (movs) carry the color along.  Picture loading and
 * masked sprites have their colors computed by the hooks in skbvga.c. */
#ifdef SKBVGA
extern uint32_t COL[MEMSIZE];
#define COL_CLR(a) (COL[a] = 0)
#define COL_CPY(d, s) (COL[d] = COL[s])
#else
#define COL_CLR(a) ((void)0)
#define COL_CPY(d, s) ((void)0)
#endif

static inline uint8_t RB(uint16_t s, uint16_t o)
{
    return M[LIN(s, o)];
}

static inline uint16_t RW(uint16_t s, uint16_t o)
{
    return (uint16_t)(M[LIN(s, o)] | (M[LIN(s, (uint16_t)(o + 1))] << 8));
}

static inline void WB(uint16_t s, uint16_t o, uint8_t v)
{
    uint32_t a = LIN(s, o);
    M[a] = v;
    COL_CLR(a);
}

static inline void WW(uint16_t s, uint16_t o, uint16_t v)
{
    uint32_t a = LIN(s, o), b = LIN(s, (uint16_t)(o + 1));
    M[a] = (uint8_t)v;
    M[b] = (uint8_t)(v >> 8);
    COL_CLR(a);
    COL_CLR(b);
}

static inline void PUSH(uint16_t v)
{
    SP -= 2;
    WW(SS_, SP, v);
}

static inline uint16_t POP(void)
{
    uint16_t v = RW(SS_, SP);
    SP += 2;
    return v;
}

/* Copy one byte (movs): color too */
static inline void CPB(uint16_t ds, uint16_t so, uint16_t es, uint16_t eo)
{
    uint32_t d = LIN(es, eo), a = LIN(ds, so);
    M[d] = M[a];
    COL_CPY(d, a);
}

static inline void MOVSB(uint16_t sseg)
{
    CPB(sseg, SI, ES_, DI);
    SI++;
    DI++;
}

static inline void MOVSW(uint16_t sseg)
{
    CPB(sseg, SI, ES_, DI);
    CPB(sseg, (uint16_t)(SI + 1), ES_, (uint16_t)(DI + 1));
    SI += 2;
    DI += 2;
}

/* rep string instructions (direction flag is always 0) */
static inline void rep_movsb(uint16_t sseg)
{
    while (CX) {
        MOVSB(sseg);
        CX--;
    }
}

static inline void rep_movsw(uint16_t sseg)
{
    while (CX) {
        MOVSW(sseg);
        CX--;
    }
}

static inline void rep_stosb(void)
{
    while (CX) {
        WB(ES_, DI, AL);
        DI++;
        CX--;
    }
}

static inline void rep_stosw(void)
{
    while (CX) {
        WW(ES_, DI, AX);
        DI += 2;
        CX--;
    }
}

/* ---- Remaster hooks (skbvga.c): original behavior is untouched, only the 256-color shadow is handled ---- */
#ifdef SKBVGA
void vga_enter(uint16_t fn);
void vga_leave(uint16_t fn);
#define VGA_ENTER(fn) vga_enter(fn)
#define VGA_LEAVE(fn) vga_leave(fn)
extern int vga_fast;                /* DOS remaster: shortens the original's long waits */
#define VGA_FAST(stmt) if (vga_fast) { stmt }
#else
#define VGA_FAST(stmt)
#define VGA_ENTER(fn)
#define VGA_LEAVE(fn)
#endif

/* ---- Platform (sys_dos.c / tools/hosttest.c) ---- */
void int10(void);
void int12(void);
void int13(void);
void int16(void);
void int1a(void);
void int21(void);
uint8_t port_in(uint16_t port);
void port_out(uint16_t port, uint8_t v);
void delay_loop(uint16_t n);        /* stall for as long as n iterations of "loop $" on an 8088 */
void kbd_flush_hook(void);          /* the game emptied the BIOS keyboard buffer */
void far_return(void);              /* end of main program (retf) */
void div_error(uint16_t at);

void cpu_reset(void);               /* load: fill M[] and set registers to their start values */
extern const uint8_t skb_image[];   /* skbdata.c: load image (tools/mkdata.py) */
extern const unsigned skb_image_size;

#endif
