/* ============================================================================
 *  cpu.h  -  8086 state and memory used by the translated code (ttcode.c)
 * ----------------------------------------------------------------------------
 *  The original is hand-written assembly that passes values in registers and switches segments constantly.
 *  So the translated C also keeps registers as global variables, and memory is a flat array M[] (1MB + 64KB)
 *  indexed by real-mode address.  Segment:offset arithmetic, 16-bit overflow, even stack
 *  contents match the original, so memory can be compared wholesale against the emulator (tools/emu.py).
 *
 *  The original's load segment is LOADSEG (the PSP is 10h before it).  SEG(x) converts segment value x
 *  in the original EXE to the real segment (relocation).
 * ========================================================================== */
#ifndef CPU_H
#define CPU_H

#include <stdint.h>

#define LOADSEG 0x1000
#define SEG(x) ((uint16_t)(LOADSEG + (x)))
#define MEMSIZE 0x110000

/* the original's segments (CTETRIS.EXE, EXEPACK unpacked) */
#define CSEG SEG(0x0815)        /* code (9 KB) */
#define SSEG SEG(0x0000)        /* stack (first 80 bytes of the image) */
#define DSEG SEG(0x000D)        /* data: variables, strings, graphics, screen buffer */
#define CMDSEG SEG(0x0005)      /* where the PSP command line is copied */
#define PSPSEG ((uint16_t)(LOADSEG - 0x10))

extern uint8_t M[MEMSIZE];

typedef union {
    uint16_t x;
    struct {
        uint8_t l, h;
    } b;
} reg16_t;

extern reg16_t cpu_a, cpu_b, cpu_c, cpu_d;
extern uint16_t SI, DI, BP, SP, CS_, DS_, ES_, SS_;
extern int CF, ZF, SF, OF, DF;

/* how many clocks it would have taken to get here on an 8088 (4.77MHz).  The translated code adds per block with CYC(),
 * and string instructions add per length.  The DOS build waits by this value to match the original speed. */
extern uint32_t sim_cyc;
#define CYC(n) (sim_cyc += (n))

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

/* The remaster (TTVGA) keeps a shadow color COL[] per memory byte: one 256-color index for each of the byte's four
 * pixels (2 bits each, high bits on the left); 0 means "no color" (paint with the original CGA value).
 * Plain writes (WB/WW) clear the color, string copies (movs) carry the color along.  For lods reads
 * written straight back with stos (drawing piece cells), AX's color is held briefly so the color follows.
 * Writing colors at the source of the graphics is done by ttvga.c. */
#ifdef TTVGA
extern uint32_t COL[MEMSIZE];
extern uint32_t col_ax[2];          /* color fetched by lods (used by stos) */
extern int col_ax_ok;
#define COL_CLR(a) (COL[a] = 0)
#define COL_CPY(d, s) (COL[d] = COL[s])
#define COL_LOD(a, n) (col_ax[0] = COL[a], col_ax[1] = (n) > 1 ? COL[(a) + 1] : 0, col_ax_ok = (n))
#define COL_STO(a, n) (col_ax_ok >= (n) ? (COL[a] = col_ax[0], (n) > 1 ? (COL[(a) + 1] = col_ax[1]) : 0) : 0,                        col_ax_ok = 0)
#else
#define COL_CLR(a) ((void)0)
#define COL_CPY(d, s) ((void)0)
#define COL_LOD(a, n) ((void)0)
#define COL_STO(a, n) ((void)0)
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

/* copy one byte (movs): color too */
static inline void CPB(uint16_t ds, uint16_t so, uint16_t es, uint16_t eo)
{
    uint32_t d = LIN(es, eo), a = LIN(ds, so);
    M[d] = M[a];
    COL_CPY(d, a);
}

/* SI/DI increment or decrement per the direction flag (DF) */
static inline void MOVSB(uint16_t sseg)
{
    CPB(sseg, SI, ES_, DI);
    if (DF) { SI--; DI--; } else { SI++; DI++; }
}

static inline void MOVSW(uint16_t sseg)
{
    CPB(sseg, SI, ES_, DI);
    CPB(sseg, (uint16_t)(SI + 1), ES_, (uint16_t)(DI + 1));
    if (DF) { SI -= 2; DI -= 2; } else { SI += 2; DI += 2; }
}

static inline void STOSB(void)
{
    WB(ES_, DI, AL);
    COL_STO(LIN(ES_, DI), 1);
    DI += DF ? -1 : 1;
}

static inline void STOSW(void)
{
    WW(ES_, DI, AX);
    COL_STO(LIN(ES_, DI), 2);
    DI += DF ? -2 : 2;
}

static inline void LODSB(uint16_t sseg)
{
    AL = RB(sseg, SI);
    COL_LOD(LIN(sseg, SI), 1);
    SI += DF ? -1 : 1;
}

static inline void LODSW(uint16_t sseg)
{
    AX = RW(sseg, SI);
    COL_LOD(LIN(sseg, SI), 2);
    SI += DF ? -2 : 2;
}

/* rep string instructions */
static inline void rep_movsb(uint16_t sseg)
{
    sim_cyc += (uint32_t)CX * 18;
    while (CX) {
        MOVSB(sseg);
        CX--;
    }
}

static inline void rep_movsw(uint16_t sseg)
{
    sim_cyc += (uint32_t)CX * 26;
    while (CX) {
        MOVSW(sseg);
        CX--;
    }
}

static inline void rep_stosb(void)
{
    sim_cyc += (uint32_t)CX * 11;
    while (CX) {
        WB(ES_, DI, AL);
        DI += DF ? -1 : 1;
        CX--;
    }
}

static inline void rep_stosw(void)
{
    sim_cyc += (uint32_t)CX * 15;
    while (CX) {
        WW(ES_, DI, AX);
        DI += DF ? -2 : 2;
        CX--;
    }
}

/* ---- remaster hooks (ttvga.c): original behavior untouched, only the 256-color shadow is handled ---- */
#ifdef TTVGA
void vga_enter(uint16_t fn);
void vga_leave(uint16_t fn);
void vga_text_pix(void);            /* record the color table after drawing one line of text */
void vga_text_save(void);           /* save that spot's color table before drawing */
#define VGA_ENTER(fn) vga_enter(fn)
#define VGA_LEAVE(fn) vga_leave(fn)
#define VGA_TEXT() vga_text_pix()
#define VGA_TEXT_SAVE() vga_text_save()
extern int vga_fast;                /* DOS remaster: shortens the original's long waits */
#define VGA_FAST(stmt) if (vga_fast) { stmt }
#else
#define VGA_FAST(stmt)
#define VGA_ENTER(fn)
#define VGA_LEAVE(fn)
#define VGA_TEXT()
#define VGA_TEXT_SAVE()
#endif

/* ---- platform (sys_dos.c / tools/hosttest.c) ---- */
void int10(void);
void int16(void);
void int1a(void);
void int21(void);
uint8_t port_in(uint16_t port);
void port_out(uint16_t port, uint8_t v);
void delay_loop(uint16_t n);        /* stall as long as n iterations of the 8088's "loop $" */
void kbd_flush_hook(void);          /* the game flushed the BIOS keyboard buffer */
void bios_sync(uint16_t at);        /* before reading 0040:xxxx (clock, keyboard state) */
void bios_kbflags(void);            /* the game changed 0040:0017 (NumLock) */
void bios_spin(uint16_t ticks);     /* speed calibration loop: treat that much time as elapsed */
void far_return(void);              /* end of the main program (retf) */
void div_error(uint16_t at);
void jump_error(uint16_t at);      /* value not in the branch table */

/* log registers on function entry (only when comparing with the original via tools/ftrace.py) */
#ifdef TTFTRACE
void ftrace_log(uint16_t a);
#define FTRACE(a) ftrace_log(a)
#else
#define FTRACE(a) ((void)0)
#endif

void cpu_reset(void);               /* load: fill M[] and set registers to their start values */
extern const uint8_t tt_image[];    /* ttdata.c: load image (tools/mkdata.py) */
extern const unsigned tt_image_size;

#endif
