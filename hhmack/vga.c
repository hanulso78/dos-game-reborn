/* ============================================================================
 *  vga.c  -  Hard Hat Mack VGA build: tracks what the game draws to CGA and redraws it in 256 colors
 * ----------------------------------------------------------------------------
 *  Game logic and CGA memory (M[B8000..]) behave exactly like the original and are not read here.
 *  Instead, screen writes are tracked in three layers (VH(...) calls in hhcode.c):
 *    tag layer    draw-over/OR (fixed graphics: girders, text, score) - for each CGA pixel,
 *               "which pixel of which shape data byte was put here" (lab[])
 *    XOR list   moving objects (0419): XORing the same shape at the same spot twice erases it
 *    pixel layer      pixel XOR (02a0: crane rope etc.)
 *  Compositing: background picture -> tag layer (pixel at the same spot in each shape's new picture) -> pixel layer -> sprites
 * ========================================================================== */
#include <string.h>
#include "hh.h"
#include "vga.h"

#define SRC0 0x6E00u                /* where the shape/glyph data is (6E00..A580) */
#define SRC1 0xA580u
#define UNKNOWN 0xFFFF
#ifndef XORCOL
#define XORCOL(xp) vg_xorcol[xp]
#endif

static uint16_t lab[0x4000 * 4];    /* CGA address*4 + pixel -> tag (0 = none) */
static uint8_t clr[0x4000 * 4];     /* pixels cleared by draw-over/erase (not yet compared with sprites) */
static int clr_any;
static uint8_t xpl[0x4000];         /* pixel XOR layer (in CGA layout) */
static uint8_t row_of[0x4000];      /* CGA offset -> screen row (no division) */
static uint8_t col_of[0x4000];      /* CGA offset -> screen column (left pixel) */
/* area cleared by draw-over/erase (only this is checked when comparing with sprites) */
static int clr_x0 = 320, clr_x1 = -1, clr_y0 = 200, clr_y1 = -1;
static int ready;

/* Marked per row and merged into contiguous ranges at compositing time.
     srow = rows where fixed graphics (background/girders/text/rivets) changed - the cache (stat_fb) is rebuilt
     drow = rows that must be redrawn on screen (fixed graphics changed or a sprite passed) */
static uint8_t drow[200] = {1}, srow[200] = {1};
static uint8_t mrow[200];           /* rows covered by moving graphics (sprites): never deferred
                                       (drawing one figure across two frames makes the body look cut) */
static int d_any = 1, s_any = 1;
/* in rows where fixed graphics changed, which horizontal range of the row changed (often only a little, like the scoreboard) */
static int16_t srx0[200], srx1[200];

static void mark_rows(int y0, int y1)   /* rows where only sprites changed */
{
    if (y0 < 0)
        y0 = 0;
    if (y1 > 199)
        y1 = 199;
    d_any = 1;
    while (y0 <= y1) {
        mrow[y0] = 1;
        drow[y0++] = 1;
    }
}

static void mark_static_x(int y0, int y1, int x0, int x1)   /* area where fixed graphics changed */
{
    if (y0 < 0)
        y0 = 0;
    if (y1 > 199)
        y1 = 199;
    if (x0 < 0)
        x0 = 0;
    if (x1 > 319)
        x1 = 319;
    d_any = s_any = 1;
    while (y0 <= y1) {
        if (!srow[y0]) {
            srow[y0] = 1;
            srx0[y0] = (int16_t)x0;
            srx1[y0] = (int16_t)x1;
        } else {
            if (x0 < srx0[y0])
                srx0[y0] = (int16_t)x0;
            if (x1 > srx1[y0])
                srx1[y0] = (int16_t)x1;
        }
        drow[y0] = 1;
        y0++;
    }
}

static void mark_static(int y0, int y1) /* when the whole row changed */
{
    mark_static_x(y0, y1, 0, 319);
}

static int budget_resume;           /* position deferred by the budget (the next frame starts there) */
#define resume budget_resume

/* for checks: temporarily set aside the "to redraw" table and restore it (when drawing a separate reference screen for comparison) */
void vga_dirty_push(void)
{
    static uint8_t sd[200], ss[200], sm[200];
    static int16_t sx0[200], sx1[200];
    static int sda, ssa, sres, depth;
    if (!depth++) {
        memcpy(sd, drow, sizeof sd);
        memcpy(ss, srow, sizeof ss);
        memcpy(sm, mrow, sizeof sm);
        memcpy(sx0, srx0, sizeof sx0);
        memcpy(sx1, srx1, sizeof sx1);
        sda = d_any; ssa = s_any; sres = budget_resume;
    } else {
        depth -= 2;
        memcpy(drow, sd, sizeof sd);
        memcpy(srow, ss, sizeof ss);
        memcpy(mrow, sm, sizeof sm);
        memcpy(srx0, sx0, sizeof sx0);
        memcpy(srx1, sx1, sizeof sx1);
        d_any = sda; s_any = ssa; budget_resume = sres;
    }
}

void vga_dirty_all(void)
{
    int y;
    memset(drow, 1, sizeof drow);
    memset(srow, 1, sizeof srow);
    memset(mrow, 0, sizeof mrow);
    for (y = 0; y < 200; y++) {
        srx0[y] = 0;
        srx1[y] = 319;
    }
    d_any = s_any = 1;
}

/* Sprites: normally shown whole (intact).  Only those clipped by an erase rectangle get a separate
   pixel mask (mask = mask number, -1 = intact).  Masks never move, so they are cheap to clear. */
typedef struct { uint16_t shape, x, y; int16_t mask; } spr_t;
#define MAXSPR 512
#define MAXMASK 64
#define MASKB 1280                  /* largest shape 184x49 pixels -> bits */
static spr_t spr[MAXSPR];
static uint8_t smask[MAXMASK][MASKB];
static int16_t mask_free[MAXMASK];
static int nmask_free = -1;         /* -1 = not built yet */
static int nspr;

/* all nonzero pixel bits of a shape */
static void full_mask(uint16_t shape, uint8_t *m)
{
    int bw = M[GAME + shape], h = M[GAME + shape + 1], r, c, W = bw * 4;
    memset(m, 0, MASKB);
    for (r = 0; r < h; r++)
        for (c = 0; c < W; c++)
            if ((M[GAME + shape + 2 + r * bw + (c >> 2)] >> (6 - 2 * (c & 3))) & 3)
                m[(r * W + c) >> 3] |= (uint8_t)(1 << ((r * W + c) & 7));
}

static int mask_empty(const uint8_t *m)
{
    int i;
    for (i = 0; i < MASKB; i++)
        if (m[i])
            return 0;
    return 1;
}

static int mask_alloc(void)          /* -1 = no masks left (then it stays intact) */
{
    int i;
    if (nmask_free < 0) {
        for (i = 0; i < MAXMASK; i++)
            mask_free[i] = (int16_t)i;
        nmask_free = MAXMASK;
    }
    return nmask_free ? mask_free[--nmask_free] : -1;
}

static void spr_rows(int i)         /* rows a sprite covers (one extra row for the outline) */
{
    int h = M[GAME + spr[i].shape + 1];
    mark_rows(spr[i].y - h, spr[i].y + 1);
}

static void spr_del(int i)
{
    spr_rows(i);
    if (spr[i].mask >= 0 && nmask_free < MAXMASK)
        mask_free[nmask_free++] = spr[i].mask;
    memmove(spr + i, spr + i + 1, (nspr - i - 1) * sizeof(spr_t));
    nspr--;
}

static uint8_t dyn_acc[0x4000];     /* contribution of XOR sprites to CGA (updated only on change) */

#define MBIT(m, b) (((m)[(b) >> 3] >> ((b) & 7)) & 1)
/* is pixel b of sprite i visible */
#define SVIS(i, b) (spr[i].mask < 0 || MBIT(smask[spr[i].mask], b))

static uint32_t cga_off(int X, int Y);

/* XOR all shape pixels of sprite i into dyn_acc (regardless of mask) */
static void spr_xor_all(int i)
{
    uint16_t p = spr[i].shape;
    int bw = M[GAME + p], h = M[GAME + p + 1], r, c, W = bw * 4;
    for (r = 0; r < h; r++) {
        int Y = spr[i].y - r;
        const uint8_t *row = M + GAME + p + 2 + r * bw;
        if (Y < 0 || Y >= 200)
            continue;
        for (c = 0; c < W; c++) {
            int X = spr[i].x + 20 + c, pv = (row[c >> 2] >> (6 - 2 * (c & 3))) & 3;
            if (pv && X < 320)
                dyn_acc[cga_off(X, Y)] ^= (uint8_t)(pv << (6 - 2 * (X & 3)));
        }
    }
}

/* XOR the visible pixels of sprite i into dyn_acc (adding and removing are the same operation) */
static void spr_xor_acc(int i)
{
    uint16_t p = spr[i].shape;
    int bw = M[GAME + p], h = M[GAME + p + 1], r, c, W = bw * 4;
    for (r = 0; r < h; r++) {
        int Y = spr[i].y - r;
        const uint8_t *row = M + GAME + p + 2 + r * bw;
        if (Y < 0 || Y >= 200)
            continue;
        for (c = 0; c < W; c++) {
            int X = spr[i].x + 20 + c, pv = (row[c >> 2] >> (6 - 2 * (c & 3))) & 3;
            if (pv && X < 320 && SVIS(i, r * W + c))
                dyn_acc[cga_off(X, Y)] ^= (uint8_t)(pv << (6 - 2 * (X & 3)));
        }
    }
}


/* tag -> picture number, position within the picture */
static uint8_t src_art[(SRC1 - SRC0) * 4];
static uint8_t src_x[(SRC1 - SRC0) * 4];
static uint8_t src_y[(SRC1 - SRC0) * 4];
/* tag -> ready-to-use value (prebuilt so slow machines need not look it up per pixel) */
static uint8_t lab_col[(SRC1 - SRC0) * 4];  /* VGA color (0 = leave background) */
static uint8_t lab_sv[(SRC1 - SRC0) * 4];   /* original CGA value 0..3 at that spot */
static uint8_t ptr_art[0x10000];    /* shape address -> picture number+1 */
static uint16_t logo_lo, logo_hi;   /* title lettering data range (for a cheap check in vl_or) */
#ifdef VGACOUNT
long c_or, c_and, c_xor, c_scan, c_erase, c_erasepx, c_flush, c_flushpx, c_xpix;
long c_srow, c_crow, c_accpx, c_accspr, c_cons, c_drawpx, c_drawspr, c_frame;
#define CNT(v) (v)++
#else
#define CNT(v) ((void)0)
#endif

uint8_t vga_palette[768];
int vga_frame;
int vga_mark;
long vga_incons;                    /* pixels where the model and CGA disagree (over all composited frames) */

static void build_map(void);

static void ensure_map(void)        /* before using the tables (draw tracking comes before the first composite) */
{
    if (!ready)
        build_map();
}

static void build_map(void)
{
    int i;
    memset(src_art, 0xFF, sizeof src_art);
    memset(ptr_art, 0, sizeof ptr_art);
    for (i = 0; i < vg_nart; i++) {
        uint16_t p = vg_art[i].ptr;
        int bw = M[GAME + p], h = M[GAME + p + 1], r, c, k;
        ptr_art[p] = (uint8_t)(i + 1);
        for (r = 0; r < h; r++)
            for (c = 0; c < bw; c++)
                for (k = 0; k < 4; k++) {
                    uint32_t s = p + 2 + r * bw + c;
                    uint32_t L;
                    if (s < SRC0 || s >= SRC1)
                        continue;
                    L = (s - SRC0) * 4 + k;
                    if (src_art[L] != 0xFF)
                        continue;       /* shape sharing data: the first one wins */
                    src_art[L] = (uint8_t)i;
                    src_x[L] = (uint8_t)(c * 4 + k);
                    src_y[L] = (uint8_t)(h - 1 - r);
                }
    }
    {
        uint16_t lp = RW(GAME + 0x6E10 + 2 * 94);
        logo_lo = (uint16_t)(lp + 2);
        logo_hi = (uint16_t)(lp + 2 + M[GAME + lp] * M[GAME + lp + 1]);
    }
    for (i = 0; i < (SRC1 - SRC0) * 4; i++) {
        int a = src_art[i];
        lab_sv[i] = (uint8_t)((M[GAME + SRC0 + i / 4] >> (6 - 2 * (i & 3))) & 3);
        lab_col[i] = 0;
        if (a != 0xFF) {
            const vg_art_t *g = &vg_art[a];
            lab_col[i] = g->pix[src_y[i] * g->w + src_x[i]];
        }
    }
    for (i = 0; i < 0x4000; i++) {
        int off = i & 0x1FFF;
        row_of[i] = (uint8_t)(off < 8000 ? (off / 80) * 2 + (i >= 0x2000) : 0);
        col_of[i] = (uint8_t)(off < 8000 ? (off % 80) * 4 / 2 : 0);   /* stored divided by 2 */
    }
    memcpy(vga_palette, vg_pal, 768);
    ready = 1;
}

void vga_reset(void)
{
    vga_dirty_all();
    memset(dyn_acc, 0, sizeof dyn_acc);
    memset(lab, 0, sizeof lab);
    memset(xpl, 0, sizeof xpl);
    nspr = 0;
    if (!ready)
        build_map();
}

/* title screen: was the title lettering (shape 94 = entry 94 of table 6e10) drawn after the screen clear */
static int title_on;

static void logev(const char *op, uint16_t shape, int x, int y);

void vga_cls(void)
{
    ensure_map();
    vga_dirty_all();
    memset(dyn_acc, 0, sizeof dyn_acc);
    nmask_free = -1;
    logev("cls", 0, 0, 0);
    memset(clr, 0, sizeof clr);
    clr_any = 0;
    title_on = 0;
    memset(lab, 0, sizeof lab);
    memset(xpl, 0, sizeof xpl);
    nspr = 0;
}

void vl_and(uint32_t a, uint16_t m)
{
    uint32_t off;
    int b, p;
    CNT(c_and);
    if (a < VRAM || a >= VRAM + 0x3FFF)
        return;
    ensure_map();
    off = a - VRAM;
    if (m == 0xFFFF)
        return;                         /* no pixels erased */
    for (b = 0; b < 2; b++) {
        uint8_t mb = (uint8_t)(m >> (8 * b));
        int Y, X0;
        if (mb == 0xFF)
            continue;
        Y = row_of[off + b];
        X0 = col_of[off + b] * 2;
        mark_static_x(Y, Y, X0, X0 + 3);
        if (Y < clr_y0) clr_y0 = Y;
        if (Y > clr_y1) clr_y1 = Y;
        if (X0 < clr_x0) clr_x0 = X0;
        if (X0 + 3 > clr_x1) clr_x1 = X0 + 3;
        clr_any = 1;
        for (p = 0; p < 4; p++)
            if (((mb >> (6 - 2 * p)) & 3) == 0) {
                lab[(off + b) * 4 + p] = 0;
                clr[(off + b) * 4 + p] = 1;
            }
    }
}

void vl_or(uint32_t a, uint16_t v, uint16_t src, uint8_t sh)
{
    uint32_t off;
    uint8_t data = M[GAME + src];
    int k;
    (void)v;
    CNT(c_or);
    if (a < VRAM || a >= VRAM + 0x3FFF)
        return;
    ensure_map();
    off = a - VRAM;
    if (!logo_hi) {                     /* title lettering data range (found only once) */
        uint16_t lp = RW(GAME + 0x6E10 + 2 * 94);
        logo_lo = (uint16_t)(lp + 2);
        logo_hi = (uint16_t)(lp + 2 + M[GAME + lp] * M[GAME + lp + 1]);
    }
    if (src >= logo_lo && src < logo_hi)
        title_on = 1;
    if (!data)
        return;
    mark_static_x(row_of[off], row_of[off], col_of[off] * 2, col_of[off] * 2 + 7);
    for (k = 0; k < 4; k++) {
        int d;
        if (!((data >> (6 - 2 * k)) & 3))
            continue;
        d = k + (sh >> 1);
        lab[(off + (d >> 2)) * 4 + (d & 3)] =
            (src >= SRC0 && src < SRC1) ? (uint16_t)((src - SRC0) * 4 + k + 1) : UNKNOWN;
    }
}

void vl_xorpix(uint32_t a, uint8_t v)
{
    CNT(c_xpix);
    if (a >= VRAM && a < VRAM + 0x4000) {
        xpl[a - VRAM] ^= v;
        mark_rows(row_of[a - VRAM] - 5, row_of[a - VRAM] + 5);
    }
}

static uint32_t cga_off(int X, int Y)
{
    return (Y & 1) * 0x2000 + (Y >> 1) * 80 + (X >> 2);
}

/* original pixel value a tag points to (CGA 0..3) */
static int lab_val(uint16_t L)
{
    if (!L || L == UNKNOWN)
        return -1;
    return lab_sv[L - 1];
}

/* Does an XOR erase the fixed graphics beneath (girder gaps, picked-up items: the same shape XORed over fixed graphics).
   Compared with the fixed graphics layer, not the screen (CGA) - so it is recognized even if Mack etc. overlaps at that moment.
   If 90% or more of the pixels lie on fixed graphics of the same value, it is treated as an eraser. */
static int erases(uint16_t shape, int x, int y, int apply)
{
    int bw = M[GAME + shape], h = M[GAME + shape + 1], r, c, n = 0, ok = 0;
    CNT(c_erase);
    for (r = 0; r < h; r++) {
        int Y = y - r;
        const uint8_t *row = M + GAME + shape + 2 + r * bw;
        for (c = 0; c < bw * 4; c++) {
            int pv = (row[c >> 2] >> (6 - 2 * (c & 3))) & 3, X = x + 20 + c;
            uint32_t off;
            uint16_t *L;
            if (!pv)
                continue;
            n++;
            CNT(c_erasepx);
            if (Y < 0 || Y >= 200 || X >= 320)
                continue;
            off = cga_off(X, Y);
            L = &lab[off * 4 + (X & 3)];
            if (lab_val(*L) == pv) {
                ok++;
                if (apply)
                    *L = 0;
            }
        }
    }
    return n > 0 && ok * 10 >= n * 9;
}

static uint32_t cga_off(int X, int Y);

#ifdef VGADEBUG
#include <stdio.h>
#include <stdlib.h>
long dbg_poll;
static int trace_on(int x, int y)       /* VGATRACE=x0,x1,y0,y1 : print events in that area */
{
    static int t[4] = {-1};
    if (t[0] == -1) {
        const char *e = getenv("VGATRACE");
        t[0] = -9999;
        if (e) sscanf(e, "%d,%d,%d,%d", &t[0], &t[1], &t[2], &t[3]);
    }
    return t[0] != -9999 && x >= t[0] && x <= t[1] && y >= t[2] && y <= t[3];
}
#define TR(...) printf(__VA_ARGS__)
#else
#define trace_on(x, y) 0
#define TR(...) ((void)0)
#endif

/* XOR sprites almost fully cleared by draw-over/erase (AND) are removed from the list
   (level 1 floor: XOR pieces are laid and gaps carved out with erase rectangles -> carved-out pieces are gone) */
static void flush_clears(void)
{
    int i;
    if (!clr_any)
        return;
    CNT(c_flush);
    for (i = nspr - 1; i >= 0; i--) {
        uint16_t p = spr[i].shape;
        int bw = M[GAME + p], h = M[GAME + p + 1], r, c, W = bw * 4, cut = 0;
        int sx0 = spr[i].x + 20, sy1 = spr[i].y, c0, c1, r0, r1;
        if (sx0 > clr_x1 || sx0 + W - 1 < clr_x0 || sy1 < clr_y0 || sy1 - h + 1 > clr_y1)
            continue;                   /* does not overlap the cleared area */
        c0 = clr_x0 - sx0;
        if (c0 < 0)
            c0 = 0;
        c1 = clr_x1 - sx0;
        if (c1 > W - 1)
            c1 = W - 1;
        r0 = sy1 - clr_y1;              /* r = row counted from the bottom */
        if (r0 < 0)
            r0 = 0;
        r1 = sy1 - clr_y0;
        if (r1 > h - 1)
            r1 = h - 1;
        for (r = r0; r <= r1; r++) {
            int Y = spr[i].y - r;
            const uint8_t *row;
            if (Y < 0 || Y >= 200)
                continue;
            row = M + GAME + p + 2 + r * bw;
            for (c = c0; c <= c1; c++) {
                int X = sx0 + c, b = r * W + c;
                CNT(c_flushpx);
                if (!((row[c >> 2] >> (6 - 2 * (c & 3))) & 3))
                    continue;                   /* pixel not in the shape (transparent) */
                if (X >= 320 || !SVIS(i, b) || !clr[cga_off(X, Y) * 4 + (X & 3)])
                    continue;
                if (spr[i].mask < 0) {          /* first time a mask is made, here */
                    int mi = mask_alloc();
                    if (mi < 0)
                        continue;
                    spr[i].mask = (int16_t)mi;
                    full_mask(p, smask[mi]);
                }
                smask[spr[i].mask][b >> 3] &= (uint8_t)~(1 << (b & 7));
                dyn_acc[cga_off(X, Y)] ^= (uint8_t)(((row[c >> 2] >> (6 - 2 * (c & 3))) & 3)
                                                    << (6 - 2 * (X & 3)));
                cut++;
            }
        }
        {
            int gone = cut && spr[i].mask >= 0 && mask_empty(smask[spr[i].mask]);
            if (cut) {
                spr_rows(i);
                if (trace_on(spr[i].x, spr[i].y))
                    TR("poll %ld cut %04x %d,%d  %d\n", dbg_poll, p, spr[i].x, spr[i].y, cut);
                logev(gone ? "cutdel" : "cut", p, spr[i].x, spr[i].y);
                if (gone)
                    spr_del(i);
            }
        }
    }
    memset(clr + (size_t)0, 0, sizeof clr);
    clr_any = 0;
    clr_x0 = clr_y0 = 32000;
    clr_x1 = clr_y1 = -1;
}

#ifdef VGADEBUG
static FILE *vlog;
static void logev(const char *op, uint16_t shape, int x, int y)
{
    static int init;
    if (!init) {
        init = 1;
        if (getenv("VGALOG"))
            vlog = fopen(getenv("VGALOG"), "w");
    }
    if (vlog)
        fprintf(vlog, "%ld %s %04x %d %d\n", dbg_poll, op, shape, x, y);
}
#else
static void logev(const char *op, uint16_t shape, int x, int y) { (void)op; (void)shape; (void)x; (void)y; }
#endif

/* on entry to the draw-over(0) / erase(1) / OR(2) routines (for logging) */
void vga_draw(int kind, uint16_t shape, uint16_t x, uint16_t y)
{
    static const char *nm[3] = {"mask", "erase", "or"};
    (void)nm; (void)kind; (void)shape; (void)x; (void)y;
    logev(nm[kind], shape, x, y);
}

void vga_xspr(uint16_t shape, uint16_t x, uint16_t y)
{
    int i;
    ensure_map();
    flush_clears();
    logev("xor", shape, x, y);
    if (trace_on(x, y))
        TR("poll %ld xspr %04x %d,%d\n", dbg_poll, shape, x, y);
    CNT(c_xor);
    for (i = nspr - 1; i >= 0; i--)
        if (CNT(c_scan), spr[i].shape == shape && spr[i].x == x && spr[i].y == y) {
            /* same shape XORed again at the same spot: visible pixels turn off and clipped pixels turn on */
            static uint8_t fm[MASKB];
            int k, same = 1;
            if (spr[i].mask < 0) {              /* if intact, it vanishes entirely */
                spr_xor_acc(i);
                spr_del(i);
                logev("off", shape, x, y);
                return;
            }
            spr_rows(i);
            spr_xor_all(i);             /* flipping swaps the visible pixels exactly */
            full_mask(shape, fm);
            for (k = 0; k < MASKB; k++) {
                smask[spr[i].mask][k] ^= fm[k];
                if (smask[spr[i].mask][k] != fm[k])
                    same = 0;
            }
            if (same) {                         /* intact again */
                mask_free[nmask_free++] = spr[i].mask;
                spr[i].mask = -1;
            }
            if (spr[i].mask >= 0 && mask_empty(smask[spr[i].mask])) {
                spr_del(i);             /* the contribution was already flipped above */
                logev("off", shape, x, y);
            } else
                logev(same ? "flipfull" : "flip", shape, x, y);
            return;
        }
    if (erases(shape, x, y, 0)) {
        int h = M[GAME + shape + 1];
        mark_static(y - h, y + 1);
        erases(shape, x, y, 1);
        logev("eraser", shape, x, y);
        return;
    }
    if (nspr < MAXSPR) {
        spr[nspr].shape = shape;
        spr[nspr].x = x;
        spr[nspr].y = y;
        spr[nspr].mask = -1;
        nspr++;
        spr_rows(nspr - 1);
        spr_xor_acc(nspr - 1);
    }
}

/* ---- compositing -------------------------------------------------------------------- */
/* background: 0 = title screen (has title lettering), 1..3 = level (hh_level: on entry to level routines 0CB6 / 0D72 / 0BDB) */
int vga_paldirty = 1;
static int cur_bg = -1;

static const uint8_t *background(void)
{
    int k;
    if (title_on)
        k = 0;
    else
        k = hh_level;           /* [0BD9] is only the level a new game starts at */
    if (k >= vg_nbg)
        k = vg_nbg - 1;
    if (k != cur_bg) {
        cur_bg = k;
        vga_dirty_all();
        if (k || vg_nbg > 1) {
            memcpy(vga_palette + 16 * 3, vg_bgpal[k], 144);
            vga_paldirty = 1;
        }
    }
    return vg_bg[k];
}

/* write text with the original font (table 0x726f), color by shifting the ramp (shift = palette slots) */
static void text(uint8_t *fb, int x, int y, const char *s, int shift)
{
    for (; *s; s++, x += 7) {
        uint16_t p = RW(GAME + 0x726F + 2 * (*s & 0x3F));
        int ai = ptr_art[p], xx, yy;
        const vg_art_t *g;
        if (*s == ' ' || !ai)
            continue;
        g = &vg_art[ai - 1];
        for (yy = 0; yy < g->h; yy++)
            for (xx = 0; xx < g->w; xx++) {
                uint8_t c = g->pix[(g->h - 1 - yy) * g->w + xx];  /* glyph data starts at the top row (the picture is stored upside down) */
                if (c && x + xx < 320 && y + yy < 200) {
                    fb[(y + yy + 1) * 320 + x + xx + 1] = 5;
                    fb[(y + yy) * 320 + x + xx] = (uint8_t)(c + shift);
                }
            }
    }
}

/* Compositing.  The CGA value predicted by the model (tag layer ^ pixel layer ^ sprites) is checked against the real CGA value,
   and where they disagree (e.g. where an erase rectangle clipped an XOR sprite) the real CGA wins.

   For slow machines (386/486):
     - only changed (dirty) rows are rebuilt.  fb still holds the last frame.
     - one CGA byte (four pixels) is looked at at once.  With no tag and no pixel layer the background is copied whole.
     - predicted values are compared per CGA byte too (not per pixel). */
static uint8_t accb[0x4000];        /* predicted CGA bytes */
static uint8_t hold[64000];         /* 0x80 = leave empty, 0x40 = fallback color (no sprite drawn) */
/* is the pixel set in the pixel layer / is it an empty background pixel (looked up directly per position) */
#define XPIX(X, Y) ((xpl[cga_off(X, Y)] >> (6 - 2 * ((X) & 3))) & 3)
#define BGPIX(X, Y) (!lab[cga_off(X, Y) * 4 + ((X) & 3)] && !XPIX(X, Y))
#define NAIL_HI 7                   /* palette: rivet head / body / bottom tip */
#define NAIL_MID 8
#define NAIL_LO 9

int vga_span0[VGA_MAXSPAN], vga_span1[VGA_MAXSPAN], vga_nspan;  /* row ranges rebuilt this time */
int vga_budget = 200;               /* rows that may be rebuilt per frame (reduced on slow machines) */

static const vg_art_t *spr_art(int i)
{
    int ai = ptr_art[spr[i].shape];
    return ai ? &vg_art[ai - 1] : 0;
}

static uint8_t stat_fb[64000];      /* fixed graphics cache (background + tag layer + pixel layer) */
static uint8_t stat_acc[0x4000];    /* predicted CGA bytes at that time */
static uint8_t unkb[0x4000];        /* bytes with pixels of unknown origin (UNKNOWN): one bit per pixel */

/* rebuild the fixed graphics cache (rows r0..r1) - only for rows where girders/text/rivets changed */
static void static_span(const uint8_t *bg, int r0, int r1)
{
    int y;
    for (y = r0; y <= r1; y++) {
        uint32_t row = (y & 1) * 0x2000u + (uint32_t)(y >> 1) * 80;
        uint8_t *o = stat_fb + y * 320;
        const uint8_t *b = bg + y * 320;
        const uint8_t *vr = M + VRAM + row;
        int bx, bx0, bx1;
        if (!srow[y])
            continue;
        CNT(c_srow);
        bx0 = srx0[y] >> 2;
        bx1 = srx1[y] >> 2;
        if (bx1 > 79)
            bx1 = 79;
        for (bx = bx0; bx <= bx1; bx++) {
            uint32_t off = row + bx;
            const uint16_t *L4 = lab + off * 4;
            int px = bx * 4;
            int k, sb = 0, un = 0;
            if (!L4[0] && !L4[1] && !L4[2] && !L4[3]) {
                *(uint32_t *)(o + px) = *(const uint32_t *)(b + px);
                stat_acc[off] = 0;
                unkb[off] = 0;
                continue;
            }
            for (k = 0; k < 4; k++) {
                int sh = 6 - 2 * k, sv = 0;
                uint16_t L = L4[k];
                uint8_t c = b[px + k];
                if (L == UNKNOWN) {
                    sv = (vr[bx] >> sh) & 3;
                    c = XORCOL(sv);
                    un |= 1 << k;       /* this pixel must look at the real CGA on every draw */
                } else if (L) {
                    uint8_t q = lab_col[L - 1];     /* prebuilt table */
                    sv = lab_sv[L - 1];
                    if (q)
                        c = q;
                }
                o[px + k] = c;
                sb |= sv << sh;
            }
            stat_acc[off] = (uint8_t)sb;
            unkb[off] = (uint8_t)un;
        }
    }
    if (cur_bg == 0 && vg_nbg > 1 && r0 <= 156 && r1 >= 147)
        text(stat_fb, 118, 147, "VGA REMASTER BY IN-HAK MIN", 5 * 8);
}

/* one frame: copy the fixed graphics cache and put sprites on top (rows r0..r1) */
static void compose_span(uint8_t *fb, const uint8_t *bg, int r0, int r1)
{
    int y, x, i;
    CNT(c_frame);
    for (y = r0; y <= r1; y++) {
        uint32_t row = (y & 1) * 0x2000u + (uint32_t)(y >> 1) * 80;
        const uint8_t *vr = M + VRAM + row;
        int bx;
        CNT(c_crow);
        memcpy(fb + y * 320, stat_fb + y * 320, 320);
        memcpy(accb + row, stat_acc + row, 80);
        for (bx = 0; bx < 80; bx += 4) {    /* add the pixel layer and sprite contributions to the prediction */
            uint32_t *ab = (uint32_t *)(accb + row + bx);
            *ab ^= *(const uint32_t *)(xpl + row + bx) ^ *(const uint32_t *)(dyn_acc + row + bx);
        }
        /* pixels of unknown origin use the current CGA value directly (must not be baked into the fixed graphics cache) */
        for (bx = 0; bx < 80; bx += 4)
            if (*(const uint32_t *)(unkb + row + bx)) {
                int j;
                for (j = bx; j < bx + 4; j++) {
                    uint8_t u = unkb[row + j];
                    int k;
                    if (!u)
                        continue;
                    for (k = 0; k < 4; k++) {
                        int sh = 6 - 2 * k, cv;
                        if (!((u >> k) & 1))
                            continue;
                        cv = (vr[j] >> sh) & 3;
                        fb[y * 320 + j * 4 + k] = XORCOL(cv);
                        accb[row + j] = (uint8_t)((accb[row + j] & ~(3 << sh)) | (cv << sh));
                    }
                }
            }
    }
    /* pixel layer (flying rivets, crane rope): every frame (must not be baked into the fixed graphics cache): silver metal +
       a dark outline toward empty background.  Bytes (four pixels) where xpl is 0 are skipped whole.
       The rows just above/below the range are scanned too: their pixels leave outlines inside this range
       (otherwise, when only the neighbouring row is redrawn, the outline stays erased) */
    for (y = (r0 > 0 ? r0 - 1 : 0); y <= (r1 < 199 ? r1 + 1 : 199); y++) {
        uint32_t row = (y & 1) * 0x2000u + (uint32_t)(y >> 1) * 80;
        int inside = y >= r0 && y <= r1, bx;
        for (bx = 0; bx < 80; bx++) {
            uint8_t xb = xpl[row + bx];
            int k;
            if (!xb)
                continue;
            for (k = 0; k < 4; k++) {
                int sh = 6 - 2 * k, k2, run = 1, i2;
                if (!((xb >> sh) & 3))
                    continue;
                x = bx * 4 + k;
                i2 = y * 320 + x;
                if (inside) {           /* color of the pixel itself (long continuous lines without outline) */
                    for (k2 = 1; k2 <= 4 && y - k2 >= 0 && XPIX(x, y - k2); k2++) run++;
                    for (k2 = 1; k2 <= 4 && y + k2 < 200 && XPIX(x, y + k2); k2++) run++;
                    if (run < 6) {
                        run = 1;
                        for (k2 = 1; k2 <= 4 && x - k2 >= 0 && XPIX(x - k2, y); k2++) run++;
                        for (k2 = 1; k2 <= 4 && x + k2 < 320 && XPIX(x + k2, y); k2++) run++;
                    }
                    if (run >= 6) {
                        fb[i2] = NAIL_MID;
                        continue;
                    }
                    fb[i2] = (y == 0 || !XPIX(x, y - 1)) ? NAIL_HI :
                             (y == 199 || !XPIX(x, y + 1)) ? NAIL_LO : NAIL_MID;
                    if (x > 0 && BGPIX(x - 1, y)) fb[i2 - 1] = 5;
                    if (x < 319 && BGPIX(x + 1, y)) fb[i2 + 1] = 5;
                } else {                /* pixel outside the range: no outline if part of a continuous line */
                    for (k2 = 1; k2 <= 4 && y - k2 >= 0 && XPIX(x, y - k2); k2++) run++;
                    for (k2 = 1; k2 <= 4 && y + k2 < 200 && XPIX(x, y + k2); k2++) run++;
                    if (run < 6) {
                        run = 1;
                        for (k2 = 1; k2 <= 4 && x - k2 >= 0 && XPIX(x - k2, y); k2++) run++;
                        for (k2 = 1; k2 <= 4 && x + k2 < 320 && XPIX(x + k2, y); k2++) run++;
                    }
                    if (run >= 6)
                        continue;
                }
                /* outlines from the rows above/below are drawn only inside this range */
                if (y > r0 && BGPIX(x, y - 1)) fb[i2 - 320] = 5;
                if (y < r1 && BGPIX(x, y + 1)) fb[i2 + 320] = 5;
            }
        }
    }
    /* where they disagree, follow the real CGA (0 = background, otherwise that color) */
    for (y = r0; y <= r1; y++) {
        uint32_t row = (y & 1) * 0x2000u + (uint32_t)(y >> 1) * 80;
        const uint8_t *vr = M + VRAM + row;
        uint8_t *hp = hold + y * 320, *o = fb + y * 320;
        const uint8_t *b = bg + y * 320;
        int bx;
        for (bx = 0; bx < 80; bx++) {
            int px = bx * 4, k;
            CNT(c_cons);
            if (accb[row + bx] == vr[bx]) {
                *(uint32_t *)(hp + px) = 0;
                continue;
            }
            for (k = 0; k < 4; k++) {
                int sh = 6 - 2 * k;
                int a = (accb[row + bx] >> sh) & 3, cv = (vr[bx] >> sh) & 3;
                if (a == cv) {
                    hp[px + k] = 0;
                    continue;
                }
                o[px + k] = cv ? XORCOL(cv) : b[px + k];
                hp[px + k] = (uint8_t)(cv ? 0x40 : 0x80);
                vga_incons++;
#ifdef VGADEBUG
                if (vga_mark)
                    o[px + k] = 3;
#endif
            }
        }
    }
    /* draw sprites (skip areas to leave empty) */
    for (i = 0; i < nspr; i++) {
        const vg_art_t *g = spr_art(i);
        int x0, y0, xx, yy;
        if (!g)
            continue;
        x0 = spr[i].x + 20 + g->ox;        /* the row table (052d) offsets every row by 5 bytes (20 pixels) */
        y0 = spr[i].y - g->h + 1 + g->oy;
        if (y0 > r1 || y0 + g->sh - 1 < r0)
            continue;
        CNT(c_drawspr);
        for (yy = 0; yy < g->sh; yy++) {
            int sy = y0 + yy;
            if (sy < r0 || sy > r1)
                continue;
            for (xx = 0; xx < g->sw; xx++) {
                int sx = x0 + xx;
                uint8_t q = g->spix[yy * g->sw + xx];
                CNT(c_drawpx);
                if (!q || sx < 0 || sx >= 320 || hold[sy * 320 + sx])
                    continue;
                if (spr[i].mask >= 0) { /* clipped sprite: visible pixels only (row = from the bottom) */
                    int ox = xx + g->ox, oy = g->h - 1 - (yy + g->oy);
                    if (ox < 0 || ox >= g->w || oy < 0 || oy >= g->h ||
                        !MBIT(smask[spr[i].mask], oy * g->w + ox))
                        continue;
                }
                fb[sy * 320 + sx] = q;
            }
        }
    }
}

/* merge row marks (rows) into contiguous ranges in span0/span1 */
static int make_spans(const uint8_t *rows, int *span0, int *span1, int pad)
{
    int y, n = 0;
    for (y = 0; y < 200; y++) {
        int a, b;
        if (!rows[y])
            continue;
        a = y - pad;
        if (a < 0)
            a = 0;
        while (y < 199 && (rows[y + 1] || (y + 2 * pad + 1 < 200 && rows[y + 2 * pad + 1])))
            y++;
        b = y + pad;
        if (b > 199)
            b = 199;
        if (n && a <= span1[n - 1] + 1)
            span1[n - 1] = b;
        else if (n < VGA_MAXSPAN) {
            span0[n] = a;
            span1[n] = b;
            n++;
        } else
            span1[n - 1] = b;
    }
    return n;
}

void vga_compose(uint8_t *fb)
{
    const uint8_t *bg;
    int i;
    if (!ready)
        build_map();
    flush_clears();
    bg = background();
    vga_frame++;
    vga_nspan = 0;
    if (s_any) {                        /* rows where fixed graphics changed: rebuild the cache */
        int s0[VGA_MAXSPAN], s1[VGA_MAXSPAN];
        int n = make_spans(srow, s0, s1, 0);   /* the pixel layer is not fixed graphics, so no margin rows are needed */
        for (i = 0; i < n; i++)
            static_span(bg, s0[i], s1[i]);
        memset(srow, 0, sizeof srow);
        s_any = 0;
    }
    if (!d_any)
        return;
    d_any = 0;
    {
        /* rows covered by moving graphics always go in this frame (deferring makes bodies look cut).
           Only the rest (rows where only fixed graphics changed) is charged to the budget.
           Slow machines: do not build too many rows per frame.  Remaining rows are deferred to the next frame
           (game speed comes first - the screen follows in waves) */
        uint8_t must[VGA_MAXSPAN];
        int a0[VGA_MAXSPAN], a1[VGA_MAXSPAN], m;
        int left = vga_budget, n = 0, y, k, start = 0;

        m = make_spans(drow, a0, a1, 1);
#ifdef VGADEBUG
        {   /* HHTEAR=1: defer moving graphics too, like before (to compare the cut-off look) */
            static int tear = -1;
            if (tear < 0)
                tear = getenv("HHTEAR") != 0;
            if (tear) {
                memset(mrow, 0, sizeof mrow);
            }
        }
#endif
        for (k = 0; k < m; k++) {       /* is the range covered by moving graphics */
            must[k] = 0;
            for (y = a0[k]; y <= a1[k]; y++)
                if (mrow[y]) {
                    must[k] = 1;
                    break;
                }
        }
        memset(drow, 0, sizeof drow);
        memset(mrow, 0, sizeof mrow);
        for (k = 0; k < m; k++)         /* those first (not charged to the budget) */
            if (must[k]) {
                vga_span0[n] = a0[k];
                vga_span1[n] = a1[k];
                n++;
            }

        for (k = 0; k < m; k++)
            if (a0[k] >= resume) {
                start = k;
                break;
            }
        resume = 0;
        for (k = 0; k < m && n < VGA_MAXSPAN; k++) {
            int j = (start + k) % m, rows = a1[j] - a0[j] + 1;
            if (must[j])
                continue;
            if (rows <= left) {
                vga_span0[n] = a0[j];
                vga_span1[n] = a1[j];
                n++;
                left -= rows;
                continue;
            }
            if (left > 8) {             /* only part of the range (the rest later) */
                vga_span0[n] = a0[j];
                vga_span1[n] = a0[j] + left - 1;
                for (y = vga_span1[n] + 1; y <= a1[j]; y++) {
                    drow[y] = 1;
                    d_any = 1;
                }
                if (!resume)
                    resume = vga_span1[n] + 1;
                n++;
                left = 0;
            } else {
                for (y = a0[j]; y <= a1[j]; y++) {
                    drow[y] = 1;
                    d_any = 1;
                }
                if (!resume)
                    resume = a0[j];
            }
        }
        for (; k < m; k++)              /* if there are not enough range slots, the whole range goes to the next frame */
            if (!must[k])
                for (y = a0[k]; y <= a1[k]; y++) {
                    drow[y] = 1;
                    d_any = 1;
                }
        /* redo the ranges in row order (so the transfer runs top to bottom) */
        for (i = 1; i < n; i++) {
            int b0 = vga_span0[i], b1 = vga_span1[i], j = i - 1;
            while (j >= 0 && vga_span0[j] > b0) {
                vga_span0[j + 1] = vga_span0[j];
                vga_span1[j + 1] = vga_span1[j];
                j--;
            }
            vga_span0[j + 1] = b0;
            vga_span1[j + 1] = b1;
        }
        /* merge overlapping or adjacent ranges (so nothing is drawn twice) */
        for (i = 1, k = 0; i < n; i++) {
            if (vga_span0[i] <= vga_span1[k] + 1) {
                if (vga_span1[i] > vga_span1[k])
                    vga_span1[k] = vga_span1[i];
            } else {
                k++;
                vga_span0[k] = vga_span0[i];
                vga_span1[k] = vga_span1[i];
            }
        }
        if (n)
            n = k + 1;
        vga_nspan = n;
    }
    for (i = 0; i < vga_nspan; i++)
        compose_span(fb, bg, vga_span0[i], vga_span1[i]);
}

#ifdef VGADEBUG
/* flicker measurement: is Mack (shapes 95..113) in the list */
int vga_has_mack(void)
{
    int i, k;
    for (i = 0; i < nspr; i++)
        for (k = 95; k <= 113; k++)
            if (spr[i].shape == RW(GAME + 0x6E10 + 2 * k))
                return 1;
    return 0;
}
#endif

#ifdef VGADEBUG
/* ghost hunting: a sprite lies almost exactly over fixed graphics of the same value (in CGA they cancel out and are invisible) */
int vga_ghosts(uint16_t *out, int max)
{
    int i, n = 0;
    for (i = 0; i < nspr && n < max; i++)
        if (spr[i].mask < 0 && erases(spr[i].shape, spr[i].x, spr[i].y, 0))
            out[n++] = spr[i].shape;
    return n;
}
#endif

#ifdef VGACOUNT
#include <stdio.h>
void vga_counts_to(FILE *f)
{
    fprintf(f, "static-rows %ld copy-rows %ld accspr %ld accpx %ld cons %ld drawspr %ld drawpx %ld frames %ld\n",
            c_srow, c_crow, c_accspr, c_accpx, c_cons, c_drawspr, c_drawpx, c_frame);
}

void vga_counts(void)
{
    printf("한 장마다: 고정줄 %.1f  복사줄 %.1f  스프라이트(예측) %.1f개 %.0f화소  맞춤 %.0f바이트  "
           "그리기 %.1f개 %.0f화소\n", c_frame ? (double)c_srow / c_frame : 0,
           c_frame ? (double)c_crow / c_frame : 0, c_frame ? (double)c_accspr / c_frame : 0,
           c_frame ? (double)c_accpx / c_frame : 0, c_frame ? (double)c_cons / c_frame : 0,
           c_frame ? (double)c_drawspr / c_frame : 0, c_frame ? (double)c_drawpx / c_frame : 0);
    printf("vl_or %ld  vl_and %ld  xorpix %ld  xspr %ld (목록 훑기 %ld)  지우개 검사 %ld (화소 %ld)"
           "  잘림 정리 %ld (화소 %ld)\n", c_or, c_and, c_xpix, c_xor, c_scan, c_erase, c_erasepx,
           c_flush, c_flushpx);
}
#endif

#ifdef VGADEBUG
/* print the sprite list (VGASPR=1) + current background/title state */
void vga_dump(void)
{
    int i;
    for (i = 0; i < nspr && getenv("VGASPR"); i++)
        printf("spr %04x x=%d y=%d\n", spr[i].shape, spr[i].x, spr[i].y);
    printf("bg %d title %d 스프라이트 %d\n", cur_bg, title_on, nspr);
}
#endif

#ifdef VGADEBUG
/* VGAPIX="x,y": print the internals of that pixel (after compositing) */
void vga_pixinfo(const uint8_t *fb)
{
    const char *e = getenv("VGAPIX");
    int x, y;
    uint32_t off;
    if (!e || sscanf(e, "%d,%d", &x, &y) != 2)
        return;
    off = cga_off(x, y);
    printf("(%d,%d) lab=%04x unk=%x xpl=%x cga=%d accb=%02x stat=%d fb=%d hold=%d\n", x, y,
           lab[off * 4 + (x & 3)], unkb[off], (xpl[off] >> (6 - 2 * (x & 3))) & 3,
           (M[VRAM + off] >> (6 - 2 * (x & 3))) & 3, accb[off], stat_fb[y * 320 + x],
           fb[y * 320 + x], hold[y * 320 + x]);
}
#endif

#ifdef VGADEBUG
/* sprites covering the VGAPIX coordinate (to check whether they were drawn) */
void vga_sprat(void)
{
    const char *e = getenv("VGAPIX");
    int x, y, i;
    if (!e || sscanf(e, "%d,%d", &x, &y) != 2)
        return;
    for (i = 0; i < nspr; i++) {
        const vg_art_t *g = spr_art(i);
        int x0, y0;
        if (!g)
            continue;
        x0 = spr[i].x + 20 + g->ox;
        y0 = spr[i].y - g->h + 1 + g->oy;
        if (x >= x0 && x < x0 + g->sw && y >= y0 && y < y0 + g->sh)
            printf("  덮는 스프라이트 %d: 모양 %04x (%d,%d) 그림 %dx%d 왼쪽위 (%d,%d) 그림값 %d 마스크 %d\n",
                   i, spr[i].shape, spr[i].x, spr[i].y, g->sw, g->sh, x0, y0,
                   g->spix[(y - y0) * g->sw + (x - x0)], spr[i].mask);
    }
}
#endif
