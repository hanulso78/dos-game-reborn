/* draw.c - text, numbers, random numbers, title picture, sprite image selection  (original CS:117B..2BC1)
 *
 * All images are inside DS (DS offsets of image/mask pairs).
 * Sprite numbers: 0 digger, 1..7 gold bags, 8..13 monsters, 14 bonus (cherry), 15 bullet.
 */
#include "dig.h"
#ifdef DIGVGA
#include "vga.h"
#endif

/* 11E4: one character (12x13 dots, 0x27 bytes each) */
void outchar(int c, i16 x, i16 y, int col)
{
    u16 g;
    if (c >= 'A' && c <= 'Z')
        g = 0x6b6 + (c - 'A') * 0x27;
    else if (c >= '0' && c <= '9')
        g = 0xaac + (c - '0') * 0x27;
    else if (c == '.')
        g = 0xc32;
    else if (c == '_')
        g = 0xc59;
    else if (c == ' ')
        g = 0xc80;
    else
        return;
    spr_glyph(x, y, g, col);
}

/* 11A4: text line (DS offset), 12 dots per character */
void outtext(u16 s, i16 x, i16 y, int col)
{
    i16 i = 0;
    while (DB(s + i) != 0) {
        outchar(DB(s + i), x, y, col);
        i++;
        x += 12;
    }
}

/* 1681: one digit */
static void outdigit(i16 d, i16 x, i16 y, int col)
{
    if ((u16)d < 10)
        spr_glyph(x, y, 0xaac + d * 0x27, col);
}

/* 15BA: 16-bit number in w digits (of the leading zeros only the topmost digit becomes a blank) */
void writenum(i16 n, i16 x, i16 y, i16 w, int col)
{
    i16 xp = (w - 1) * 12 + x;
    while (w > 0) {
        i16 d = n % 10;
        if (w > 1 || d != 0)
            outdigit(d, xp, y, col);
        n = n / 10;
        w--;
        xp -= 12;
    }
}

/* 1617: 32-bit number in w digits */
void writelong(i32 n, i16 x, i16 y, i16 w, int col)
{
    i16 xp = (w - 1) * 12 + x;
    while (w > 0) {
        i16 d = (i16)(n % 10);
        if (w > 1 || d != 0)
            outdigit(d, xp, y, col);
        n = n / 10;
        w--;
        xp -= 12;
    }
}

/* 17C1: low byte of the BIOS tick counter */
static int biostick(void)
{
    u16 seg = g_peekseg;
    int r;
    g_peekseg = 0x40;
    r = peekb(0x6c);
    g_peekseg = seg;
    return r;
}

/* 177F: random number in 0..n (256-byte table at DS:0CA7) */
i16 randno(i16 n)
{
    u16 c = DU(0xda7) + 1;
    u16 b;
    DU(0xda7) = c;
    b = (c + biostick()) & 0xff;
    return ((u16)(DB(0xca7 + b) * (u16)(n + 1)) >> 8) & 0xff;
}

/* 17EB: title picture (RLE at DS:0DAC, FE n b = b repeated n times) */
void drawtitle(void)
{
    u16 si = 0xdac, di = 0;
    scr_dirty = 1;
#ifdef DIGVGA
    vga_titlepic();
#endif
    for (;;) {
        u8 a = DB(si);
        if (a != 0xfe) {
            cga[di++] = a;
            si++;
            if (di == 0x4000)
                return;
        } else {
            u8 n = DB(si + 1);
            a = DB(si + 2);
            si += 3;
            do {
                cga[di++] = a;
                if (di == 0x4000)
                    return;
            } while (--n);
        }
    }
}

/* 20F6: create the digger, bonus and bullet sprites */
static void createdigger(void)
{
    DW(0x2702) = 1;
    DW(0x2700) = 0;
    DW(0x2704) = 0;
    spr_create(0, 0x2ba2, 0x2bdf, 0x2c1c, 4, 15, 0, 0);
    spr_create(14, 0x2aec, 0x2b29, 0x2b66, 4, 15, 0, 0);
    spr_create(15, 0x2a2a, 0x2a39, 0x2a48, 2, 7, 0, 0);
}

/* 2167 */
static void initdigger(void)
{
    DW(0x2702) = 1;
    DW(0x2700) = 0;
    DW(0x2704) = 0;
    spr_init(0, 0x2ba2, 0x2bdf, 4, 15, 0, 0);
    spr_init(14, 0x2aec, 0x2b29, 4, 15, 0, 0);
    spr_init(15, 0x2a2a, 0x2a39, 2, 7, 0, 0);
}

#define MONANIM(n)  DW(0x16cc + 2 * (n))
#define MONADIR(n)  DW(0x16d8 + 2 * (n))

/* 1826: create sprites when starting a new level (the loader replaced xor ax,ax with int 61) */
void createsprites(void)
{
    static const u16 save[6] = { 0x2598, 0x25d4, 0x2610, 0x264c, 0x2688, 0x26c4 };
    static const u16 bsave[7] = { 0x1950, 0x1c68, 0x1ca4, 0x1ce0, 0x1d1c, 0x1d58, 0x1d94 };
    int i;
    ld_int61();
    for (i = 0; i < 7; i++)
        spr_create(1 + i, 0x18d6, 0x1913, bsave[i], 4, 15, 0, 0);
    for (i = 0; i < 6; i++)
        spr_create(8 + i, 0x1dd0, 0x1e0d, save[i], 4, 15, 0, 0);
    createdigger();
    for (i = 0; i < 6; i++) {
        MONANIM(i) = 0;
        MONADIR(i) = 1;
    }
}

/* 1A03: when continuing the level after death (the loader replaced xor ax,ax with int f3) */
void initsprites(void)
{
    int i;
    ld_intf3();
    for (i = 0; i < 7; i++)
        spr_init(1 + i, 0x18d6, 0x1913, 4, 15, 0, 0);
    for (i = 0; i < 6; i++)
        spr_init(8 + i, 0x1dd0, 0x1e0d, 4, 15, 0, 0);
    initdigger();
}

/* 1B84: draw a monster (nob=1 Nobbin, 0 Hobbin) */
i16 drawmon(i16 n, i16 nob, i16 dir, i16 x, i16 y)
{
    MONANIM(n) += MONADIR(n);
    if (MONANIM(n) == 2 || MONANIM(n) == 0)
        MONADIR(n) = -MONADIR(n);
    if (MONANIM(n) > 2)
        MONANIM(n) = 2;
    if (MONANIM(n) < 0)
        MONANIM(n) = 0;
    if (nob == 0) {
        if (dir == 0) {
            switch (MONANIM(n)) {
            case 0: spr_init(n + 8, 0x1ff4, 0x2031, 4, 15, 0, 0); break;
            case 1: spr_init(n + 8, 0x20aa, 0x20e7, 4, 15, 0, 0); break;
            case 2: spr_init(n + 8, 0x2160, 0x219d, 4, 15, 0, 0); break;
            }
        } else if (dir == 4) {
            switch (MONANIM(n)) {
            case 0: spr_init(n + 8, 0x22cc, 0x2309, 4, 15, 0, 0); break;
            case 1: spr_init(n + 8, 0x2382, 0x23bf, 4, 15, 0, 0); break;
            case 2: spr_init(n + 8, 0x2438, 0x2475, 4, 15, 0, 0); break;
            }
        }
        return spr_move(n + 8, x, y);
    }
    if (nob == 1) {
        switch (MONANIM(n)) {
        case 0: spr_init(n + 8, 0x1dd0, 0x1e0d, 4, 15, 0, 0); break;
        case 1: spr_init(n + 8, 0x1e4a, 0x1e87, 4, 15, 0, 0); break;
        case 2: spr_init(n + 8, 0x1ec4, 0x1f01, 4, 15, 0, 0); break;
        }
        return spr_move(n + 8, x, y);
    }
    return 0;                   /* in the original, an uninitialized local (never happens) */
}

/* 1DDB: dying monster */
i16 drawmondie(i16 n, i16 nob, i16 dir, i16 x, i16 y)
{
    if (nob == 1) {
        spr_init(n + 8, 0x1f3e, 0x1f7b, 4, 15, 0, 0);
        return spr_move(n + 8, x, y);
    }
    if (nob == 0) {
        if (dir == 4)
            spr_init(n + 8, 0x24ee, 0x2527, 4, 14, 0, 0);
        else if (dir == 0)
            spr_init(n + 8, 0x2216, 0x2253, 4, 15, 0, 0);
        return spr_move(n + 8, x, y);
    }
    return 0;
}

/* 1E9D: gold bag (t 0 still, 1..3 wobbling, 4..6 breaking) */
i16 drawgold(i16 n, i16 t, i16 x, i16 y)
{
    static const u16 img[7][2] = {
        { 0x18d6, 0x1913 }, { 0x198c, 0x19c9 }, { 0x1a06, 0x1a43 }, { 0x1a80, 0x1abd },
        { 0x1afa, 0x1b37 }, { 0x1b74, 0x1bb1 }, { 0x1bee, 0x1c2b }
    };
    if ((u16)t >= 7)
        return 0;
    spr_init(n, img[t][0], img[t][1], 4, 15, 0, 0);
    return spr_move(n, x, y);
}

/* 201A: remaining lives picture */
void drawlife(i16 t, i16 x, i16 y)
{
    switch (t) {
    case 0: spr_misc(x, y, 0x17b0, 0x17e1, 4, 12); break;
    case 1: spr_misc(x, y, 0x1812, 0x1843, 4, 12); break;
    case 2: spr_misc(x, y, 0x1874, 0x18a5, 4, 12); break;
    }
}

/* 208A: emerald */
void drawemerald(i16 x, i16 y)
{
    spr_clearmisc(x, y, 4, 10);
    spr_misc(x, y, 0x16e4, 0x170d, 4, 10);
    spr_drawmisc();
}

/* 20C0: erase emerald */
void eraseemerald(i16 x, i16 y)
{
    spr_clearmisc(x, y, 4, 10);
    spr_misc(x, y, 0x175e, 0x1787, 4, 10);
    spr_drawmisc();
}

/* 21CC..2334: dig out dirt (erase background) */
static void eatfield(i16 x, i16 y, u16 img, u16 mask, i16 w, i16 h)
{
    spr_clearmisc(x, y, w, h);
    spr_misc(x, y, img, mask, w, h);
    spr_drawmisc();
}

void eatright(i16 x, i16 y)   { eatfield(x + 16, y - 1, 0x2706, 0x272b, 2, 18); }
void eatleft(i16 x, i16 y)    { eatfield(x - 8, y - 1, 0x2750, 0x2775, 2, 18); }
void eatup(i16 x, i16 y)      { eatfield(x - 4, y - 6, 0x279a, 0x27bf, 6, 6); }
void eatdown(i16 x, i16 y)    { eatfield(x - 4, y + 15, 0x27e4, 0x2809, 6, 6); }
void eatbagdown(i16 x, i16 y) { eatfield(x - 4, y + 15, 0x282e, 0x285f, 6, 8); }
void eatbagland(i16 x, i16 y) { eatfield(x - 4, y + 17, 0x2890, 0x28b5, 6, 6); }

/* 237A: dirt pattern (level type 1..8) */
void drawbackg(i16 lev)
{
    static const u16 img[8] = { 0x28da, 0x2904, 0x292e, 0x2958, 0x2982, 0x29ac, 0x29d6, 0x2a00 };
    i16 x, y;
    for (y = 14; y < 200; y += 4)
        for (x = 0; x < 320; x += 20)
            if ((u16)(lev - 1) < 8)
                spr_misc(x, y, img[lev - 1], img[lev - 1] + 0x15, 5, 4);
}

/* 24C6: bullet (t 0 flying, 1..3 exploding) */
i16 drawfire(i16 x, i16 y, i16 t)
{
    switch (t) {
    case 0:
        if (++DW(0x2704) > 2)
            DW(0x2704) = 0;
        switch (DW(0x2704)) {
        case 0: spr_init(15, 0x2a2a, 0x2a39, 2, 7, 0, 0); break;
        case 1: spr_init(15, 0x2a56, 0x2a65, 2, 7, 0, 0); break;
        case 2: spr_init(15, 0x2a74, 0x2a83, 2, 7, 0, 0); break;
        }
        break;
    case 1: spr_init(15, 0x2a92, 0x2aa1, 2, 7, 0, 0); break;
    case 2: spr_init(15, 0x2ab0, 0x2abf, 2, 7, 0, 0); break;
    case 3: spr_init(15, 0x2ace, 0x2add, 2, 7, 0, 0); break;
    default:
        return 0;
    }
    return spr_move(15, x, y);
}

/* 260E: bonus (cherry) */
void drawbonus(i16 x, i16 y)
{
    spr_init(14, 0x2aec, 0x2b29, 4, 15, 0, 0);
    spr_draw(14, x, y);
}

/* 263F: digger (dir 0 right 2 up 4 left 6 down, 10..15 death animation, f = bullet loaded) */
i16 drawdigger(i16 dir, i16 x, i16 y, i16 f)
{
    /* [dir/2][anim][f] images */
    static const u16 walk[4][3][2] = {
        { { 0x2dc6, 0x2c58 }, { 0x2e40, 0x2cd2 }, { 0x2eba, 0x2d4c } },   /* right */
        { { 0x33ba, 0x3210 }, { 0x3434, 0x328a }, { 0x34ea, 0x3340 } },   /* up */
        { { 0x30a2, 0x2f34 }, { 0x311c, 0x2fae }, { 0x3196, 0x3028 } },   /* left */
        { { 0x36d2, 0x3564 }, { 0x374c, 0x35de }, { 0x37c6, 0x3658 } },   /* down */
    };
    static const u16 death[6] = { 0x3840, 0x38ba, 0x3934, 0x39ae, 0x3a28, 0x3aa2 };
    u16 img;
    DW(0x2700) += DW(0x2702);
    if (DW(0x2700) == 2 || DW(0x2700) == 0)
        DW(0x2702) = -DW(0x2702);
    if (DW(0x2700) > 2)
        DW(0x2700) = 2;
    if (DW(0x2700) < 0)
        DW(0x2700) = 0;
    switch (dir) {
    case 0: case 2: case 4: case 6:
        img = walk[dir >> 1][DW(0x2700)][f != 0];
        break;
    case 10: case 11: case 12: case 13: case 14: case 15:
        img = death[dir - 10];
        break;
    default:
        return 0;               /* in the original, an uninitialized local */
    }
    spr_init(0, img, img + 0x3d, 4, 15, 0, 0);
    return spr_move(0, x, y);
}
