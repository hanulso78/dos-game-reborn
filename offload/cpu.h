/* ============================================================================
 *  cpu.h  -  8086 state and memory used by the translated code (or_code.c)
 * ----------------------------------------------------------------------------
 *  The original is OFFROAD.EXE (hand-written assembly) of Off-Road (Montsoft 1988, IBM CGA).
 *  The translated C is a single function; registers are global variables, and memory is a flat
 *  array M[] (1MB + 64KB) addressed exactly like real-mode addresses.  Segment:offset math, 16-bit overflow and even stack contents
 *  match the original, so the whole memory can be compared against the emulator (tools/emu.py).
 *
 *  B8000-BBFFF : CGA screen memory (directly in M[]; in text mode 80x25 chars+attributes).
 *
 *  Time: the original runs at CPU speed without interrupts.  The translated code adds an estimated 8088
 *  clock count per block with CYC() (or_cyc), and at the end-of-frame poll point or_poll() advances one tick.
 * ========================================================================== */
#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <string.h>

#define LOADSEG 0x1000
#define PSPSEG (LOADSEG - 0x10)
#define BIOSSEG 0xF000
#define SEG(x) ((uint16_t)(LOADSEG + (x)))
#define MEMSIZE 0x110000
/* dispatch key: linear address relative to LOADSEG */
#define KEY(s, o) ((((uint32_t)(uint16_t)((s) - LOADSEG)) << 4) + (uint16_t)(o))

extern uint8_t M[MEMSIZE];

typedef union {
    uint16_t x;
    struct {
        uint8_t l, h;
    } b;
} reg16_t;

extern reg16_t cpu_a, cpu_b, cpu_c, cpu_d;
extern uint16_t SI, DI, BP, SP, CS_, DS_, ES_, SS_;
extern int CF, ZF, SF, OF, DF, IF_;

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

/* Flags word (pushf): only C Z S O I D (the emulator applies the same mask after pushf) */
#define GETFLAGS() ((uint16_t)(0x0002 | CF | (ZF << 6) | (SF << 7) | (IF_ << 9) | (DF << 10) | (OF << 11)))
#define SETFLAGS(f) do { uint16_t f_ = (f); CF = f_ & 1; ZF = (f_ >> 6) & 1; SF = (f_ >> 7) & 1; \
        IF_ = (f_ >> 9) & 1; DF = (f_ >> 10) & 1; OF = (f_ >> 11) & 1; } while (0)

/* Runtime (orrt.c) */
void io_out(uint16_t port, uint8_t v);
void io_outw(uint16_t port, uint16_t v);
uint8_t io_in(uint16_t port);
void do_int(int n);
void or_fault(uint32_t at, int why);
uint32_t or_unknown(uint32_t key);
int or_poll(void);
int or_int16_wait(void);                 /* int 16h AH=0 with the BIOS keyboard buffer empty? */

/* Estimated 8088 4.77MHz clocks (the DOS build makes this much real time pass) */
extern uint32_t or_cyc;
#define CYC(n) (or_cyc += (n))
/* In-place empty loop "loop $": runs CX times (65536 if 0), leaves CX = 0 */
void or_spin(uint32_t n);
uint32_t or_fast(uint32_t at);          /* orfast.c: hand-translated fast versions (0 = none) */
#define SPIN() do { or_spin(CX ? CX : 0x10000u); CX = 0; } while (0)

#ifdef ORVGA
/* 256-color build: hooks before drawing instructions (tools/vhooks.txt -> VH) and CGA screen write interception (orvga.c) */
void orvga_hook(uint32_t at);
#define VH(a) orvga_hook(a)
void trk_wb(uint32_t a, uint8_t v);
#define IS_TRK(a) ((uint32_t)((a) - 0xB8000u) < 0x4000u)
extern int orvga_trk;                   /* track tags only while drawing text / clearing */
#define MWB(a, v) do { uint32_t a__ = (a); if (orvga_trk && IS_TRK(a__)) trk_wb(a__, (v)); else M[a__] = (v); } while (0)
#else
#define VH(a) ((void)0)
/* CGA build: 'dirty' marks per 80-byte row of screen memory (the DOS build copies only changed rows) */
/* per 64-byte chunk (shift instead of division) */
extern uint8_t cga_dirty[256];
#define CGA_MARK(a) do { uint32_t d__ = (a) - 0xB8000u; if (d__ < 0x4000u) cga_dirty[d__ >> 6] = 1; } while (0)
#define MWB(a, v) do { uint32_t a__ = (a); M[a__] = (v); CGA_MARK(a__); } while (0)
#endif

static inline __attribute__((always_inline)) uint8_t RB(uint16_t s, uint16_t o)
{
    return M[LIN(s, o)];
}

/* Words in one access (x86 allows unaligned 16-bit access).  Only offset FFFF wraps within the segment */
static inline __attribute__((always_inline)) uint16_t RW(uint16_t s, uint16_t o)
{
    if (__builtin_expect(o == 0xFFFF, 0))
        return (uint16_t)(M[LIN(s, o)] | (M[LIN(s, 0)] << 8));
    return *(const uint16_t *)(M + LIN(s, o));
}

static inline __attribute__((always_inline)) void WB(uint16_t s, uint16_t o, uint8_t v)
{
    MWB(LIN(s, o), v);
}

static inline __attribute__((always_inline)) void WW(uint16_t s, uint16_t o, uint16_t v)
{
    uint32_t a = LIN(s, o);
#ifdef ORVGA
    if (__builtin_expect(o == 0xFFFF || (orvga_trk && (IS_TRK(a) || IS_TRK(a + 1))), 0)) {
#else
    if (__builtin_expect(o == 0xFFFF, 0)) {
#endif
        MWB(a, (uint8_t)v);
        MWB(LIN(s, (uint16_t)(o + 1)), (uint8_t)(v >> 8));
        return;
    }
    *(uint16_t *)(M + a) = v;
#ifndef ORVGA
    CGA_MARK(a);
    CGA_MARK(a + 1);
#endif
}

static inline __attribute__((always_inline)) void PUSH(uint16_t v)
{
    SP -= 2;
    WW(SS_, SP, v);
}

static inline __attribute__((always_inline)) uint16_t POP(void)
{
    uint16_t v = RW(SS_, SP);
    SP += 2;
    return v;
}

#define STEP(w) (DF ? (uint16_t)-(w) : (uint16_t)(w))

#ifdef ORVGA
extern uint32_t vga_src;        /* 256-color build: where the value copied by movs came from (linear, 0 = none) */
#define MOVS_ON(a) (vga_src = (a))
#define MOVS_OFF() (vga_src = 0)
#else
#define MOVS_ON(a) ((void)0)
#define MOVS_OFF() ((void)0)
#endif

static inline __attribute__((always_inline)) void MOVSB(uint16_t sseg)
{
    MOVS_ON(LIN(sseg, SI));
    WB(ES_, DI, RB(sseg, SI));
    MOVS_OFF();
    SI += STEP(1);
    DI += STEP(1);
}

static inline __attribute__((always_inline)) void MOVSW(uint16_t sseg)
{
    MOVS_ON(LIN(sseg, SI));
    WW(ES_, DI, RW(sseg, SI));
    MOVS_OFF();
    SI += STEP(2);
    DI += STEP(2);
}

static inline __attribute__((always_inline)) void REP_MOVSB(uint16_t sseg)
{
    while (CX) {
        MOVSB(sseg);
        CX--;
    }
}

static inline __attribute__((always_inline)) void STOSB(void)
{
    WB(ES_, DI, AL);
    DI += STEP(1);
}

static inline __attribute__((always_inline)) void STOSW(void)
{
    WW(ES_, DI, AX);
    DI += STEP(2);
}

static inline __attribute__((always_inline)) void LODSB(uint16_t sseg)
{
    AL = RB(sseg, SI);
    SI += STEP(1);
}

static inline __attribute__((always_inline)) void LODSW(uint16_t sseg)
{
    AX = RW(sseg, SI);
    SI += STEP(2);
}

/* Per-instruction trace (-DORTRACE: for test build comparison) */
#ifdef ORTRACE
void or_trace(uint32_t a);
#define TR(a) or_trace(a)
#else
#define TR(a) ((void)0)
#endif

#endif
