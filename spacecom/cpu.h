/* ============================================================================
 *  cpu.h  -  8086 state and memory used by the translated code (sc_code.c)
 * ----------------------------------------------------------------------------
 *  The original is SPACECOM.EXE (hand-written assembly) of Space Commanders (Data Products 1983, IBM CGA).
 *  The translated C is a single function; registers are global variables and memory is a flat array
 *  M[] (1MB + 64KB) using real-mode addresses as is.  Segment:offset arithmetic, 16-bit overflow and even stack
 *  contents match the original, so the whole memory can be compared with the emulator (tools/emu.py).
 *
 *  B8000-BBFFF : CGA video memory (M[] as is).  The 256-color build (SCVGA) receives writes through trk_wb and
 *                records with each pixel a tag of 'what drew it'.
 *
 *  Interrupts: the original runs PIT 0 at 910Hz and counts time in its own int 8.  The translated C injects the timer and
 *  keyboard (int 9) only at poll points (POLL_POINT).  The emulator uses the same spots and the same rules.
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

/* Runtime (scrt.c) */
void io_out(uint16_t port, uint8_t v);
void io_outw(uint16_t port, uint16_t v);
uint8_t io_in(uint16_t port);
void do_int(int n);
void sc_fault(uint32_t at, int why);
uint32_t sc_unknown(uint32_t key);
int sc_poll(void);
int sc_int16_poll(void);                  /* int 16h spot: poll first? */
void sc_delay(uint32_t cycles);          /* CPU-speed busy loop (8088 clocks) */
uint16_t irq_enter(int n, uint16_t ret_off);   /* FLAGS/CS/IP onto the stack, CS_ = handler, handler offset */
void irq_leave(void);

/* Poll point: when a wait loop goes around again.  If an IRQ is pending, go to the handler (return to = loop head) */
#define POLL_POINT(off) do { if (IF_) { int n_ = sc_poll(); \
        if (n_) { uint16_t ip_ = irq_enter(n_, (off)); jkey = KEY(CS_, ip_); goto dispatch; } } } while (0)

#ifdef SCVGA
/* 256-color build: hook before drawing instructions (tools/vhooks.txt -> VH) and interception of CGA screen writes (scvga.c) */
void scvga_hook(uint32_t at);
#define VH(a) scvga_hook(a)
void trk_wb(uint32_t a, uint8_t v);
#define IS_TRK(a) ((uint32_t)((a) - 0xB8000u) < 0x4000u)
#define MWB(a, v) do { uint32_t a__ = (a); if (IS_TRK(a__)) trk_wb(a__, (v)); else M[a__] = (v); } while (0)
#else
#define VH(a) ((void)0)
/* CGA build: 'changed' mark per 80-byte line of video memory (the DOS build copies only changed lines) */
extern uint8_t cga_dirty[208];
#define MWB(a, v) do { uint32_t a__ = (a); M[a__] = (v);         if ((uint32_t)(a__ - 0xB8000u) < 0x4000u) cga_dirty[(a__ - 0xB8000u) / 80] = 1; } while (0)
#endif

static inline __attribute__((always_inline)) uint8_t RB(uint16_t s, uint16_t o)
{
    return M[LIN(s, o)];
}

static inline __attribute__((always_inline)) uint16_t RW(uint16_t s, uint16_t o)
{
    return (uint16_t)(M[LIN(s, o)] | (M[LIN(s, (uint16_t)(o + 1))] << 8));
}

static inline __attribute__((always_inline)) void WB(uint16_t s, uint16_t o, uint8_t v)
{
    MWB(LIN(s, o), v);
}

static inline __attribute__((always_inline)) void WW(uint16_t s, uint16_t o, uint16_t v)
{
    MWB(LIN(s, o), (uint8_t)v);
    MWB(LIN(s, (uint16_t)(o + 1)), (uint8_t)(v >> 8));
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

#ifdef SCVGA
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

/* Per-instruction trace (-DSCTRACE: for test-build comparison) */
#ifdef SCTRACE
void sc_trace(uint32_t a);
#define TR(a) sc_trace(a)
#else
#define TR(a) ((void)0)
#endif

#endif
