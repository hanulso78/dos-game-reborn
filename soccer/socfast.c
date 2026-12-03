/* ============================================================================
 *  socfast.c  -  the driver's hot loops done in C in one go (to reach full speed on a 486)
 * ----------------------------------------------------------------------------
 *  The translator (tools/asm2c.py) calls fast_xxx() at the first instruction of a block.  If the conditions hold it
 *  produces exactly the original's results (registers, memory, EGA planes, latches, flags) and returns the address after
 *  the block (dispatch key).  Otherwise 0 -> the regular translated code runs instruction by instruction.
 *  Byte-for-byte equality is checked by comparing against the emulator (tools/difftest.py).
 *
 *  fast_tile   one pitch tile: mov si,[bx] / add bx,2 / 8 rows of movsb for each plane 1,2,4,8
 *  fast_scroll scroll latch copy (1209:082c, a loop that jumps via jmp bx into the middle of a movsb list)
 *  fast_spr3   sprite rows (mov al,es:[di] / three movsb / add di,cx) 21 rows
 * ========================================================================== */
#include <string.h>
#include "cpu.h"
#include "vga.h"
#ifdef SOCVGA
#include "socvga.h"
#endif

static int video(uint16_t seg)
{
    return seg >= 0xA000 && seg < 0xB000;
}

/* flags of sub r16, imm */
static void flags_sub16(uint16_t a, uint16_t b)
{
    unsigned r = (unsigned)a - b;
    CF = (r >> 16) & 1;
    ZF = (uint16_t)r == 0;
    SF = (r >> 15) & 1;
    OF = (((a ^ b) & (a ^ r)) >> 15) & 1;
}

static void flags_add16(uint16_t a, uint16_t b)
{
    unsigned r = (unsigned)a + b;
    CF = r > 0xFFFF;
    ZF = (uint16_t)r == 0;
    SF = (r >> 15) & 1;
    OF = (((a ^ r) & (b ^ r)) >> 15) & 1;
}

extern void vga_seq_mapmask(uint8_t v);

/* one pitch tile (after = linear address after the block) */
uint32_t fast_tile(uint32_t after)
{
    uint32_t src, dst0;
    uint16_t si;
    int r;
    if (DX != 0x3C5 || V.seqi != 2 || BP != 0x27 || DF || !video(ES_) || video(DS_) || V.wmode != 0 ||
        V.fn != 0 || V.rot != 0 || (V.gc[1] & 15) || V.gc[8] != 0xFF)
        return 0;
    if ((uint32_t)DI + 7 * 40 + 1 > 0x10000u)
        return 0;
    si = RW(DS_, BX);
    src = LIN(DS_, si);
    if ((uint16_t)(si + 31) < si)
        return 0;
    dst0 = LIN(ES_, DI) - 0xA0000u;
    for (r = 0; r < 8; r++) {
        uint32_t off = (dst0 + (uint32_t)r * 40) & 0xFFFF;
        V.vp[off] = (uint32_t)M[src + r] | (uint32_t)M[src + 8 + r] << 8 | (uint32_t)M[src + 16 + r] << 16 |
                    (uint32_t)M[src + 24 + r] << 24;
#ifdef SOCVGA
        if (socvga_on)
            socvga_shade8(off, 0xFF, 0xFF);
#endif
    }
    V.gen++;
    BX += 2;
    SI = (uint16_t)(si + 32);
    AL = 8;
    vga_seq_mapmask(8);
    flags_sub16((uint16_t)(DI + 0x119), 0x118);        /* the last sub di, 0x118 */
    DI = (uint16_t)(DI + 1);
    return after;
}

/* scroll latch copy: 1209:082c jmp bx.  bx = 082e + (28 - bp) -> movsb bp times, add si,ax, add di,ax, loop */
uint32_t fast_scroll(uint32_t after)
{
    unsigned n = BP, rows = CX, k;
    uint32_t mm = V.mm32;
    if (BX != (uint16_t)(0x82e + 0x28 - BP) || n > 38 || !rows || DF || V.wmode != 1 || !video(ES_) || !video(DS_))
        return 0;
    for (; rows; rows--) {
        uint32_t s = LIN(DS_, SI) - 0xA0000u, d = LIN(ES_, DI) - 0xA0000u;
        if ((uint32_t)SI + n > 0x10000u || (uint32_t)DI + n > 0x10000u)
            return 0;           /* (can only happen on the first row: nothing has been done yet then) */
        for (k = 0; k < n; k++) {
            uint32_t la = V.vp[s + k];
            V.vp[d + k] = (V.vp[d + k] & ~mm) | (la & mm);
#ifdef SOCVGA
            if (socvga_on && mm)
                { uint32_t *q_ = (uint32_t *)(vsh + (d + k) * 8); const uint32_t *r_ = (const uint32_t *)(vsh + (s + k) * 8); q_[0] = r_[0]; q_[1] = r_[1]; }
#endif
#ifdef SOCDBG
            { extern uint8_t vkind[]; memcpy(vkind + (d + k) * 8, vkind + (s + k) * 8, 8); }
#endif
        }
        if (n) {
            V.latch = V.vp[s + n - 1];
#ifdef SOCVGA
            V.latch_off = s + n - 1;
#endif
        }
        SI = (uint16_t)(SI + n);
        DI = (uint16_t)(DI + n);
        flags_add16(SI, AX);
        SI = (uint16_t)(SI + AX);
        flags_add16(DI, AX);
        DI = (uint16_t)(DI + AX);
    }
    V.gen++;
    CX = 0;
    return after;
}

/* sprite 21 rows: (mov al,es:[di] / movsb) x3 / add di,cx  ... after the last row sub di,0x323 / ret
 *  after = location of the ret (so it returns normally) */
#ifdef SOCDBG
unsigned long fspr_n[4];
#endif
uint32_t fast_spr3(uint32_t after)
{
    int r, k;
    if (DF || !video(ES_) || video(DS_) || CX != 0x25)
        return 0;
    if ((uint32_t)DI + 20 * 40 + 3 > 0x10000u || (uint32_t)SI + 63 > 0x10000u)
        return 0;
    /* 486 speed: with write mode 0 and no set-reset, 21 rows x 3 bytes without function calls.  The driver uses rotate (per-pixel
     * shifting) and bit mask (half a byte at a time), read mode 1 (color compare: only fills the latches, AL is the last one).
     * Results are the same as calling vga_rb / vga_wb (compared with tools/difftest.py) */
#ifdef SOCDBG
    {
        extern unsigned long fspr_n[4];
        fspr_n[V.wmode == 0 && V.esr32 == 0]++;
    }
#endif
    if (V.wmode == 0 && V.esr32 == 0) {
        uint32_t mm = V.mm32, bm = V.bm32, off = 0, la = 0;
        uint32_t base = LIN(ES_, DI) - 0xA0000u, src = LIN(DS_, SI);
        int fn = V.fn, rot = V.rot;
        uint8_t b8 = (uint8_t)bm;
        for (r = 0; r < 21; r++) {
            for (k = 0; k < 3; k++) {
                uint32_t old, d;
                uint8_t v = M[src + r * 3 + k];
                off = (base + (uint32_t)r * 0x28 + (uint32_t)k) & 0xFFFF;
                old = la = V.vp[off];
                if (rot)
                    v = (uint8_t)((v >> rot) | (v << (8 - rot)));
                d = v * 0x01010101u;
#ifdef SOCVGA
                {
                    uint32_t dm = d & mm, dn = ~d & mm;
                    uint8_t aff = mm ? (uint8_t)(fn == 0 ? b8 : fn == 1 ? (b8 & (uint8_t)(dn | dn >> 8 | dn >> 16 | dn >> 24))
                                                                       : (b8 & (uint8_t)(dm | dm >> 8 | dm >> 16 | dm >> 24)))
                                     : 0;
#endif
                    if (fn == 1)
                        d &= la;
                    else if (fn == 2)
                        d |= la;
                    else if (fn == 3)
                        d ^= la;
                    d = (d & bm) | (la & ~bm);
                    V.vp[off] = (old & ~mm) | (d & mm);
#ifdef SOCVGA
                    if (socvga_on && aff) {
                        uint32_t x = old ^ V.vp[off];
                        vga_movs = 1;
                        vga_oldw = old;
                        socvga_shade8(off, aff, (uint8_t)(x | x >> 8 | x >> 16 | x >> 24));
                        vga_movs = 0;
                    }
                }
#endif
            }
        }
        V.gen += 63;
        V.latch = la;
#ifdef SOCVGA
        V.latch_off = off;
#endif
        if (V.rmode) {          /* read mode 1: color compare (same as vga_rb) */
            uint8_t cc = V.gc[2], dc = V.gc[7], rr = 0xFF;
            int p;
            for (p = 0; p < 4; p++)
                if (dc >> p & 1) {
                    uint8_t lp = (uint8_t)(la >> (p * 8));
                    rr &= (uint8_t)((cc >> p & 1) ? lp : ~lp);
                }
            AL = rr;
        } else
            AL = (uint8_t)(la >> (V.rmap * 8));
        SI = (uint16_t)(SI + 63);
        DI = (uint16_t)(DI + 20 * CX + 3 * 21);
        flags_sub16(DI, 0x323);
        DI = (uint16_t)(DI - 0x323);
        return after;
    }
    for (r = 0; r < 21; r++) {
        for (k = 0; k < 3; k++) {
            AL = VRB(LIN(ES_, DI) - 0xA0000u);
#ifdef SOCVGA
            vga_movs = 1;
#endif
            VWB(LIN(ES_, DI) - 0xA0000u, M[LIN(DS_, SI)]);
#ifdef SOCVGA
            vga_movs = 0;
#endif
            SI++;
            DI++;
        }
        if (r < 20)
            DI = (uint16_t)(DI + CX);
    }
    flags_sub16(DI, 0x323);
    DI = (uint16_t)(DI - 0x323);
    return after;
}
