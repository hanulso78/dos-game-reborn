/* hhmem.c - machine state, loading, keyboard interrupt effects (original ISR 0171 in C) */
#include <string.h>
#include "hh.h"

reg16 rA, rB, rC, rD;
uint16_t SI, DI, BP, SP, ES_;
uint8_t CF, ZF, SF, OF, AF, PF;
uint8_t M[0x110000];
uint32_t cyc, cyc_next = 1;
int hh_level = 1;

const uint8_t PAR[256] = {
#define P2(n) n, n ^ 1, n ^ 1, n
#define P4(n) P2(n), P2(n ^ 1), P2(n ^ 1), P2(n)
#define P6(n) P4(n), P4(n ^ 1), P4(n ^ 1), P4(n)
    P6(1), P6(0), P6(0), P6(1)
};

/* memory as DOS leaves it after loading a COM (same as tools/emu.py) */
void hh_init(void)
{
    int n;
    memset(M, 0, sizeof M);
    for (n = 0; n < 256; n++) {
        WW(n * 4, n * 4);
        WW(n * 4 + 2, 0xF000);
    }
    WW(0x410, 0x0026);
    M[GAME] = 0xCD; M[GAME + 1] = 0x20;         /* PSP: int 20 */
    WW(GAME + 2, 0xA000);
    M[GAME + 0x81] = 0x0D;
    memcpy(M + GAME + 0x100, hh_com, hh_com_len);
    AX = BX = CX = DX = SI = DI = BP = 0;
    SP = 0xFFFE;
    ES_ = 0x1000;
}

/* Level switch (not in the original, Alt+<- / Alt+->).  Returns the same values as kbd_poll.
 *  Title/demo screen ([6208] != 0): starts a new game at that level, like the original's 1/2/3 keys (0BBC)
 *  In game: score and lives unchanged; like the original's level completion, the on-screen LEVEL number ([5F89] ones digit,
 *           [5F8A] tens digit) goes up or down by one, then to that level's entry point */
int hh_stage_move(int dir)
{
    static const uint16_t entry[4] = {0, 0x0CB6, 0x0D72, 0x0BDB};
    int lv, n;
    if (M[GAME + 0x6208]) {
        uint16_t e = RW(GAME + 0xBD9);
        lv = e == 0x0CB6 ? 1 : e == 0x0D72 ? 2 : 3;
        lv = (lv + dir + 2) % 3 + 1;
        WW(GAME + 0xBD9, entry[lv]);
        return 0x0BBC;
    }
    lv = (hh_level + dir + 2) % 3 + 1;
    n = M[GAME + 0x5F8A] * 10 + M[GAME + 0x5F89] + dir;
    if (n < 1)
        n = 1;
    if (n > 99)
        n = 99;
    M[GAME + 0x5F89] = (uint8_t)(n % 10);
    M[GAME + 0x5F8A] = (uint8_t)(n / 10);
    if (dir > 0 && hh_level == 3)
        M[GAME + 0xB7D] = 1;                /* 3 -> 1: second round, like the original's level completion */
    return entry[lv];
}

/* Original ISR (0171): scan code -> Apple II style key value (table 072d).  Values with the top bit set go to [0781].
 *   value 01 (F1)  = back to DOS (when [0103] is nonzero)
 *   value 02 (F10) = setup screen: go to 09de with flags/cs/ip left on the stack */
int hh_irq(uint8_t sc, uint16_t at)
{
    uint8_t v;
    if (sc & 0x80)
        return 0;                               /* release */
    v = M[GAME + 0x72D + sc];
    if (v & 0x80)
        M[GAME + 0x781] = v;
    if (v == 1 && M[GAME + 0x103])
        return 2;
    if (v == 2) {
        PUSH(0x0202);
        PUSH(0x1000);
        PUSH(at);
        return 1;
    }
    return 0;
}
