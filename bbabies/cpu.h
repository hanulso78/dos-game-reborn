/* ============================================================================
 *  cpu.h  -  8086 state and memory used by the translated code (bb_code.c)
 * ----------------------------------------------------------------------------
 *  The original is BBABIES.EXE of Bouncing Babies (Dave Baskin 1984, IBM CGA): a program compiled with
 *  IBM BASIC Compiler 1.0 + the IBM BASIC runtime linked with it.
 *  The translated C is one function; registers are global variables and memory is a flat array M[]
 *  (1MB + 64KB) at the real-mode addresses.  Segment:offset arithmetic, 16-bit overflow, even the stack
 *  contents match the original, so all of memory can be compared with the emulator (tools/emu.py).
 *
 *  B8000-BBFFF : CGA screen memory (in M[]; in text mode 80x25 characters+attributes).
 *
 *  Time: the original runs at CPU speed.  The translated code adds an 8088 clock estimate per block with CYC() (bb_cyc)
 *  and counts PIT 0 ticks on this virtual clock.  Interrupts (int 8) are injected only at poll points (int 16h sites, music wait).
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

/* flags word (pushf): only C Z S O I D (the emulator applies the same mask after pushf) */
#define GETFLAGS() ((uint16_t)(0x0002 | CF | (ZF << 6) | (SF << 7) | (IF_ << 9) | (DF << 10) | (OF << 11)))
#define SETFLAGS(f) do { uint16_t f_ = (f); CF = f_ & 1; ZF = (f_ >> 6) & 1; SF = (f_ >> 7) & 1; \
        IF_ = (f_ >> 9) & 1; DF = (f_ >> 10) & 1; OF = (f_ >> 11) & 1; } while (0)

/* runtime (bbrt.c) */
void io_out(uint16_t port, uint8_t v);
void io_outw(uint16_t port, uint16_t v);
uint8_t io_in(uint16_t port);
void do_int(int n);
void bb_fault(uint32_t at, int why);
uint32_t bb_unknown(uint32_t key);
int bb_poll(int wait);                   /* poll: IRQ number to inject (0 = none).  wait = wait loop (advance time to the next tick) */
int bb_int16_poll(void);                 /* int 16h site: whether to poll first */
uint32_t bb_int(int n, uint16_t ret_off);   /* int through the vector: key of where to go */
uint16_t irq_enter(int n, uint16_t ret_off);   /* FLAGS/CS/IP on the stack, CS_ = handler; returns the handler offset */
void irq_leave(void);

/* Poll point.  If there is an IRQ, go to its handler (return to off) */
#define POLL_POINT(off) do { int n_ = bb_poll(0); if (n_) { uint16_t ip_ = irq_enter(n_, (off)); jkey = KEY(CS_, ip_); goto dispatch; } } while (0)
#define POLL_WAIT(off) do { int n_ = bb_poll(1); if (n_) { uint16_t ip_ = irq_enter(n_, (off)); jkey = KEY(CS_, ip_); goto dispatch; } } while (0)

/* 8088 4.77MHz clock estimate (the DOS build lets this much real time pass) */
extern uint64_t bb_cyc;
#define CYC(n) (bb_cyc += (n))
/* empty busy loop "loop $": runs CX times (65536 if 0) and leaves CX = 0 */
void bb_spin(uint32_t n);
#define SPIN() do { bb_spin(CX ? CX : 0x10000u); CX = 0; } while (0)

#ifdef BBVGA
/* 256-color build: hooks before drawing calls (tools/vhooks.txt -> VH) and CGA screen write capture (bbvga.c) */
void bbvga_hook(uint32_t at);
#define VH(a) bbvga_hook(a)
void trk_wb(uint32_t a, uint8_t v);
#define IS_TRK(a) ((uint32_t)((a) - 0xB8000u) < 0x4000u)
extern int bbvga_trk;                   /* nonzero: CGA screen writes go through trk_wb (tagging) */
#define MWB(a, v) do { uint32_t a__ = (a); if (bbvga_trk && IS_TRK(a__)) trk_wb(a__, (v)); else M[a__] = (v); } while (0)
#else
#define VH(a) ((void)0)
/* CGA build: marks changed parts of screen memory (the DOS build copies only those) */
/* per 64-byte block (a shift, no division) */
extern uint8_t cga_dirty[256];
#define CGA_MARK(a) do { uint32_t d__ = (a) - 0xB8000u; if (d__ < 0x4000u) cga_dirty[d__ >> 6] = 1; } while (0)
#define MWB(a, v) do { uint32_t a__ = (a); M[a__] = (v); CGA_MARK(a__); } while (0)
#endif

static inline __attribute__((always_inline)) uint8_t RB(uint16_t s, uint16_t o)
{
    return M[LIN(s, o)];
}

/* words in one access (x86 allows unaligned 16-bit access).  Only offset FFFF wraps within the segment */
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
#ifdef BBVGA
    if (__builtin_expect(o == 0xFFFF || (bbvga_trk && (IS_TRK(a) || IS_TRK(a + 1))), 0)) {
#else
    if (__builtin_expect(o == 0xFFFF, 0)) {
#endif
        MWB(a, (uint8_t)v);
        MWB(LIN(s, (uint16_t)(o + 1)), (uint8_t)(v >> 8));
        return;
    }
    *(uint16_t *)(M + a) = v;
#ifndef BBVGA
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

#ifdef BBVGA
extern uint32_t vga_src;        /* 256-color build: where the value moved by movs came from (linear, 0 = none) */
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

/* per-instruction trace (-DBBTRACE: for comparing test builds) */
#ifdef BBTRACE
void bb_trace(uint32_t a);
#define TR(a) bb_trace(a)
#else
#define TR(a) ((void)0)
#endif

#endif
