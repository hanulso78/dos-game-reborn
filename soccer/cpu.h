/* ============================================================================
 *  cpu.h  -  8086 state and memory used by the translated code (soc_in.c / soc_out.c)
 * ----------------------------------------------------------------------------
 *  The original is hand assembly (MicroProse Soccer, Designer Software 1989 IBM version) and the graphics
 *  driver EGAIO.EXE.  The translated C is the whole program in one function; registers are global
 *  variables and memory is a flat array M[] (1MB + 64KB) indexed by real-mode address.
 *  Segment:offset arithmetic, 16-bit overflow, even stack contents match the original, so memory can be
 *  compared wholesale against the emulator (tools/emu.py).
 *
 *  A0000-AFFFF : EGA planar memory -> vga_rb / vga_wb
 *
 *  Interrupts: timer (int 8, 120Hz) and keyboard (int 9) only at poll points (when a wait loop goes around again)
 *  (when the wait loop goes around again) (POLL_POINT).  The emulator uses the same places and rules.
 * ========================================================================== */
#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <string.h>

#define LOADSEG 0x1000
#define PSPSEG (LOADSEG - 0x10)
#define DRVSEG 0x2200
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

/* flags word (pushf): C Z S O I D only (the emulator applies the same mask after pushf) */
#define GETFLAGS() ((uint16_t)(0x0002 | CF | (ZF << 6) | (SF << 7) | (IF_ << 9) | (DF << 10) | (OF << 11)))
#define SETFLAGS(f) do { uint16_t f_ = (f); CF = f_ & 1; ZF = (f_ >> 6) & 1; SF = (f_ >> 7) & 1; \
        IF_ = (f_ >> 9) & 1; DF = (f_ >> 10) & 1; OF = (f_ >> 11) & 1; } while (0)

/* runtime (socrt.c) */
uint8_t vga_rb(uint32_t off);
void vga_wb(uint32_t off, uint8_t v);
void io_out(uint16_t port, uint8_t v);
void io_outw(uint16_t port, uint16_t v);
uint8_t io_in(uint16_t port);
void do_int(int n);
void soc_fault(uint32_t at, int why);
uint32_t soc_unknown(uint32_t key);
int soc_poll(void);
uint16_t irq_enter(int n, uint16_t ret_off);   /* FLAGS/CS/IP onto stack, CS_ = handler, returns handler offset */
void irq_leave(void);

/* poll point: when the wait loop goes around again.  If an IRQ is pending, go to the handler (return to = loop head) */
#define POLL_POINT(off) do { if (IF_) { int n_ = soc_poll(); \
        if (n_) { uint16_t ip_ = irq_enter(n_, (off)); jkey = KEY(CS_, ip_); goto dispatch; } } } while (0)

#define IS_VGA(a) ((uint32_t)((a) - 0xA0000u) < 0x10000u)

/* EGA read/write (vga.c: small functions that check the common case first) */
#define VRB(off) vga_rb(off)
#define VWB(off, v) vga_wb(off, v)

static inline __attribute__((always_inline)) uint8_t RB(uint16_t s, uint16_t o)
{
    uint32_t a = LIN(s, o);
    if (IS_VGA(a))
        return VRB(a - 0xA0000u);
    return M[a];
}

static inline __attribute__((always_inline)) uint16_t RW(uint16_t s, uint16_t o)
{
    uint32_t a = LIN(s, o);
    if (IS_VGA(a)) {
        uint8_t lo = VRB(a - 0xA0000u);
        uint8_t hi = RB(s, (uint16_t)(o + 1));
        return (uint16_t)(lo | (hi << 8));
    }
    return (uint16_t)(M[a] | (M[LIN(s, (uint16_t)(o + 1))] << 8));
}

static inline __attribute__((always_inline)) void WB(uint16_t s, uint16_t o, uint8_t v)
{
    uint32_t a = LIN(s, o);
    if (IS_VGA(a)) {
        VWB(a - 0xA0000u, v);
        return;
    }
    M[a] = v;
}

static inline __attribute__((always_inline)) void WW(uint16_t s, uint16_t o, uint16_t v)
{
    uint32_t a = LIN(s, o);
    if (IS_VGA(a)) {
        VWB(a - 0xA0000u, (uint8_t)v);
        WB(s, (uint16_t)(o + 1), (uint8_t)(v >> 8));
        return;
    }
    M[a] = (uint8_t)v;
    M[LIN(s, (uint16_t)(o + 1))] = (uint8_t)(v >> 8);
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

#ifdef SOCVGA
extern int vga_movs;            /* 256-color build: does the value being written come from memory (movs) */
#define MOVS_ON() (vga_movs = 1)
#define MOVS_OFF() (vga_movs = 0)
#else
#define MOVS_ON() ((void)0)
#define MOVS_OFF() ((void)0)
#endif

static inline __attribute__((always_inline)) void MOVSB(uint16_t sseg)
{
    MOVS_ON();
    WB(ES_, DI, RB(sseg, SI));
    MOVS_OFF();
    SI += STEP(1);
    DI += STEP(1);
}

static inline __attribute__((always_inline)) void MOVSW(uint16_t sseg)
{
    MOVS_ON();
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

#endif
