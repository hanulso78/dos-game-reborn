/* ============================================================================
 *  gfx.c  -  Basic drawing functions, random numbers, rectangle collision
 * ----------------------------------------------------------------------------
 *  Original code segment 2B24..2E50.
 *
 *  The original drew directly into CGA video memory (B800:0000).  320x200 4 colors, 4 pixels
 *  per byte (2 bits each).  Even lines start at 0000, odd lines at 2000, 80 bytes per line.
 *  Sprites are in 2-byte ("word") units, so one word is 8 pixels.
 *  Sizes were always passed as a single "cx" value - the low byte (cl) is the number of words (or bytes)
 *  per line, the high byte (ch) the number of lines.
 *
 *  This version keeps video memory as vram[] and the data segment as ds[] and draws exactly
 *  like the original.  All changes to sprites on screen or in the data segment are made only by the
 *  functions in this file (so the 256-color build can follow colors per sprite).
 * ========================================================================== */
#include <string.h>
#include "allycat.h"
#ifdef CATVGA
#include "col256.h"
#endif

uint8_t vram[VRAM_SIZE];
int vram_dirty;
#ifdef CATVGA
/* Enhanced build: to repaint only changed areas, record the changed span (left, right) per line
   (col256.c reads it and paints only that much, vid256.c copies only that much to the screen) */
short dirty_lx[200], dirty_rx[200];
#endif
unsigned long cpu_clocks;

/* ============================================================================
 *  Basic byte operations.  Screen offsets wrap at 16K (CGA repeats every 16K).
 *
 *  The enhanced build (CATVGA) keeps one extra color index per pixel of the data segment and video memory
 *  (ds_col, vram_col - 4 per byte).  0..3 means "original CGA color as is",
 *  and 16 and above are colors newly painted per sprite from ALLEY256.SPR.  When a sprite is
 *  moved its colors move too; a newly computed pixel (AND/OR etc.) takes the sprite's color if the
 *  result came from the sprite, otherwise the original CGA color.
 * ========================================================================== */
#define V(o) ((o) & (VRAM_SIZE - 1))

#ifdef CATVGA
/* Screen offset -> pixel coordinate table (to avoid division).  On a slow 486, dividing on every draw
   keeps the game from keeping up with 8088 speed. */
short off_row[0x2000], off_col[0x2000];

void off_table_init(void)
{
    int i;

    if (off_row[1])
        return;
    for (i = 0; i < 0x2000; i++) {
        off_row[i] = (short)((i / 80) * 2);
        off_col[i] = (short)((i % 80) * 4);
    }
}

/* x0..x1 of one line changed */
void vram_dirty_span(int y, int x0, int x1)
{
    if (y < 0 || y >= 200)
        return;
    if (x0 < 0) x0 = 0;
    if (x1 > 319) x1 = 319;
    if (x1 < x0)
        return;
    if (dirty_rx[y] < dirty_lx[y]) {
        dirty_lx[y] = (short)x0;
        dirty_rx[y] = (short)x1;
    } else {
        if (x0 < dirty_lx[y]) dirty_lx[y] = (short)x0;
        if (x1 > dirty_rx[y]) dirty_rx[y] = (short)x1;
    }
    vram_dirty = 1;
}

/* One screen byte (4 pixels) */
static void mark(uint16_t off)
{
    unsigned o = off & (VRAM_SIZE - 1);
    int y = off_row[o & 0x1FFF] + ((o & 0x2000) ? 1 : 0), x = off_col[o & 0x1FFF];

    vram_dirty_span(y, x, x + 3);
}

/* Several consecutive bytes (split per line when crossing lines) */
static void mark_range(uint16_t off, int n)
{
    while (n > 0) {
        unsigned o = off & (VRAM_SIZE - 1);
        int y = off_row[o & 0x1FFF] + ((o & 0x2000) ? 1 : 0);
        int col = off_col[o & 0x1FFF] >> 2, take = 80 - col;

        if (take > n)
            take = n;
        vram_dirty_span(y, col * 4, (col + take) * 4 - 1);
        off = (uint16_t)(off + take);
        n -= take;
    }
}

void vram_dirty_all(void)
{
    int y;

    for (y = 0; y < 200; y++) {
        dirty_lx[y] = 0;
        dirty_rx[y] = 319;
    }
    vram_dirty = 1;
}

void vram_dirty_clear(void)
{
    int y;

    for (y = 0; y < 200; y++) {
        dirty_lx[y] = 320;
        dirty_rx[y] = -1;
    }
}
#else
#define mark(off)               ((void)(off))
#define mark_range(off, n)      ((void)(off), (void)(n))
#endif
#ifdef CATVGA
uint8_t ds_col[0x10000 * 4];
uint8_t vram_col[VRAM_SIZE * 4];
#define DSC(o)  (ds_col + (unsigned)(uint16_t)(o) * 4)
#define VC(o)   (vram_col + (unsigned)V(o) * 4)
#define PIX(b, k)   (((b) >> (6 - 2 * (k))) & 3)

/* The screen (vram_col) gets the final palette index directly (so composing only copies).
   Original CGA colors 0..3 are replaced with the room color theme index for that spot (line, phase). */
static uint8_t th(uint16_t off, int k, uint8_t v)
{
    unsigned o = V(off);
    int y = off_row[o & 0x1FFF] + ((o & 0x2000) ? 1 : 0);

    if (y >= 200)
        y = 199;
    return theme_tab[y][k * 4 + (v & 3)];
}

/* Color from a sprite/data to a screen color (16 and above stay as the newly painted color) */
static uint8_t th_of(uint16_t off, int k, uint8_t c)
{
    return c < 4 ? th(off, k, c) : c;
}

#ifdef CAT_DEBUG_PIX
#include <stdio.h>
#include <stdlib.h>
/* For inspection: log every place that writes a color to one pixel (environment variable DBGPIX="x y") */
static int dbg_x = -1, dbg_y = -1;
extern double actor_clock;
static void dbg_note(const char *fn, uint16_t off, int k, int val)
{
    unsigned o = V(off);
    int y, x;
    if (dbg_x < 0) {
        const char *e = getenv("DBGPIX");
        if (!e || sscanf(e, "%d %d", &dbg_x, &dbg_y) != 2)
            dbg_x = dbg_y = -2;
    }
    if (dbg_x < 0)
        return;
    y = off_row[o & 0x1FFF] + ((o & 0x2000) ? 1 : 0);
    x = off_col[o & 0x1FFF] + k;
    if (x == dbg_x && y == dbg_y)
        fprintf(stderr, "%.3f %s val=%d vram=%02x\n", actor_clock / 1e6, fn, val, vram[o]);
}
#define DBG(fn, off, k, val)    dbg_note(fn, off, k, val)
#else
#define DBG(fn, off, k, val)    ((void)0)
#endif

/* When storing screen colors in the data segment: theme colors are turned back into the original CGA values (0..3)
   before storing.  That way, drawing them back at another spot paints them with that spot's theme color. */
static void save_colors(uint16_t save, uint16_t dst)
{
    uint8_t *d = DSC(save), *v = VC(dst), b = vram[V(dst)];
    int k;

    for (k = 0; k < 4; k++)
        d[k] = v[k] < COL_SPRITE ? (uint8_t)((b >> (6 - 2 * k)) & 3) : v[k];
}

/* The four pixels of one screen byte to original CGA value v */
static void set_screen(uint16_t off, uint8_t v)
{
    uint8_t *c = VC(off);
    int k;

    for (k = 0; k < 4; k++) {
        c[k] = th(off, k, (uint8_t)((v >> (6 - 2 * k)) & 3));
        DBG("set_screen", off, k, v);
    }
}

static void set_logical(uint8_t *c, uint8_t v)
{
    c[0] = v >> 6;
    c[1] = (v >> 4) & 3;
    c[2] = (v >> 2) & 3;
    c[3] = v & 3;
}

/* If the sprite's color is a newly painted color, that color; if original, the original color of the result pixel.
   Color index 4 is "transparent": that pixel is not painted (COL_CLEAR) */
#define COL_CLEAR   4
static uint8_t pick(uint8_t src_color, uint8_t result)
{
    return src_color > COL_CLEAR ? src_color : result;
}
#endif

/* n bytes from data segment src to screen dst */
void vram_put(uint16_t dst, uint16_t src, int n)
{
    uint16_t dst0 = dst;
    int n0 = n;

    CPU(n * 9);
    while (n--) {
#ifdef CATVGA
        if (actor_capture >= 0) {
            /* drawing an actor (cat/dog): painted color pixels go to the actor layer (actor.c) */
            int k;
            for (k = 0; k < 4; k++) {
                uint8_t c = DSC(src)[k];
                if (c > COL_CLEAR)
                    actor_set(dst, k, c);
                /* pixels in original colors (the sprite background) are not painted - the background shows through */
            }
        } else {
            int k;
            actor_touch(dst);
            for (k = 0; k < 4; k++)
                if (DSC(src)[k] != COL_CLEAR) {
                    VC(dst)[k] = th_of(dst, k, DSC(src)[k]);
                    DBG("vram_put", dst, k, DSC(src)[k]);
                }
        }
#endif
        vram[V(dst++)] = ds[src++];
    }
    mark_range(dst0, n0);
}

/* n bytes from screen src to data segment dst */
void vram_get(uint16_t dst, uint16_t src, int n)
{
    CPU(n * 9);
    while (n--) {
#ifdef CATVGA
        save_colors(dst, src);
#endif
        ds[dst++] = vram[V(src++)];
    }
}

/* Copy within the data segment (one byte at a time from the front - same as rep movsb) */
void ds_copy(uint16_t dst, uint16_t src, int n)
{
    CPU(n * 9);
    while (n--) {
#ifdef CATVGA
        memcpy(DSC(dst), DSC(src), 4);
#endif
        ds[dst++] = ds[src++];
    }
}

/* The same word n times into the data segment (rep stosw) */
void ds_fill_word(uint16_t dst, uint16_t value, int n)
{
    CPU(9 + n * 10);
    while (n--) {
#ifdef CATVGA
        set_logical(DSC(dst), (uint8_t)value);
        set_logical(DSC(dst + 1), (uint8_t)(value >> 8));
#endif
        ds[dst++] = (uint8_t)value;
        ds[dst++] = (uint8_t)(value >> 8);
    }
}

/* Data segment words ANDed with mask into dst (lodsw / and / stosw) */
void ds_and_words(uint16_t dst, uint16_t src, uint16_t mask, int n)
{
    int b;
    uint8_t m, r;

    CPU(n * 45);
    for (n *= 2, b = 0; b < n; b++) {
        m = (uint8_t)(mask >> (8 * (b & 1)));
        r = ds[src] & m;
#ifdef CATVGA
        {
            uint8_t *d = DSC(dst), *sc = DSC(src);
            int k;
            for (k = 0; k < 4; k++)
                d[k] = (PIX(r, k) == PIX(ds[src], k)) ? pick(sc[k], PIX(r, k)) : PIX(r, k);
        }
#endif
        ds[dst++] = r;
        src++;
    }
}

/* One screen byte */
void vram_set(uint16_t dst, uint8_t value)
{
    CPU(10);
#ifdef CATVGA
    actor_touch(dst);
    set_screen(dst, value);
#endif
    vram[V(dst)] = value;
    mark(dst);
}

/* The same word n times onto the screen (rep stosw) */
void vram_fill_word(uint16_t dst, uint16_t value, int n)
{
    uint16_t dst0 = dst;
    int n0 = n;

    CPU(9 + n * 10);
    while (n--) {
#ifdef CATVGA
        actor_touch(dst);
        actor_touch(dst + 1);
        set_screen(dst, (uint8_t)value);
        set_screen((uint16_t)(dst + 1), (uint8_t)(value >> 8));
#endif
        vram[V(dst++)] = (uint8_t)value;
        vram[V(dst++)] = (uint8_t)(value >> 8);
    }
    mark_range(dst0, n0 * 2);
}

/* Move n bytes within the screen.  step = +1 (cld) or -1 (std), same as rep movsb */
void vram_move(uint16_t dst, uint16_t src, int n, int step)
{
    uint16_t dst0 = dst;
    int n0 = n;

    CPU(n * 17);
    while (n--) {
#ifdef CATVGA
        actor_move(dst, src);           /* when a clothesline scrolls, the cat on the line moves with it */
        {
            uint8_t *d = VC(dst), *sc = VC(src), b = vram[V(src)];
            int k;
            /* repaint with the theme color of the new spot (colors from sprites stay) */
            for (k = 0; k < 4; k++)
                d[k] = sc[k] < COL_SPRITE ? th(dst, k, (uint8_t)((b >> (6 - 2 * k)) & 3)) : sc[k];
        }
#endif
        vram[V(dst)] = vram[V(src)];
        dst += step; src += step;
    }
    mark_range(step < 0 ? (uint16_t)(dst0 - n0 + 1) : dst0, n0);
}

/* One pixel (x 0..319, y 0..199, value 0..3) - title text in the enhanced build */
void vram_plot(int x, int y, uint8_t v)
{
    uint16_t off = (uint16_t)((y >> 1) * 80 + ((y & 1) ? 0x2000 : 0) + (x >> 2));
    int shift = 6 - 2 * (x & 3);

#ifdef CATVGA
    actor_touch(off);
    VC(off)[x & 3] = th_of(off, x & 3, v);
#endif
    vram[V(off)] = (uint8_t)((vram[V(off)] & ~(3 << shift)) | (v << shift));
    mark(off);
}

/* Two screen bytes (stosw) */
void vram_set_word(uint16_t dst, uint16_t value)
{
    vram_set(dst, (uint8_t)value);
    vram_set(dst + 1, (uint8_t)(value >> 8));
}

/* Before drawing, save the screen bytes to be covered into the data segment */
static void save_byte(uint16_t save, uint16_t dst)
{
#ifdef CATVGA
    save_colors(save, dst);
#endif
    ds[save] = vram[V(dst)];
}

/* screen = screen OR data (lodsw / or / stosw done bytewise) */
void put_or(uint16_t dst, uint16_t src)
{
    uint8_t r = vram[V(dst)] | ds[src];

#ifdef CATVGA
    {
        uint8_t *d = VC(dst), *sc = DSC(src);
        int k;
        actor_touch(dst);
        for (k = 0; k < 4; k++)
            if (PIX(ds[src], k)) {
                if (sc[k] != COL_CLEAR) {
                    d[k] = sc[k] > COL_CLEAR ? sc[k] : th(dst, k, PIX(r, k));
                    DBG("put_or", dst, k, sc[k]);
                }
            } else if (d[k] < COL_SPRITE) {
                d[k] = th(dst, k, PIX(r, k));
                DBG("put_or_bg", dst, k, sc[k]);
            }
    }
#endif
    vram[V(dst)] = r;
    mark(dst);
}

/* screen = screen AND data
   (enhanced build: pixels with an assigned color are painted even if the original value is unchanged - the cat's
    outline and eyes, the cat's body over black areas) */
void put_and(uint16_t dst, uint16_t src)
{
    uint8_t v = vram[V(dst)], r = v & ds[src];

#ifdef CATVGA
    {
        uint8_t *d = VC(dst), *sc = DSC(src);
        int k;
        if (actor_capture < 0)
            actor_touch(dst);
        for (k = 0; k < 4; k++)
            if (sc[k] == COL_CLEAR) {
                continue;
            } else if (sc[k] > COL_CLEAR) {
                if (actor_capture >= 0)
                    actor_set(dst, k, sc[k]);
                else
                    d[k] = sc[k];
                DBG("put_and_spr", dst, k, sc[k]);
            } else if (PIX(r, k) != PIX(v, k)) {
                d[k] = th(dst, k, PIX(r, k));
                DBG("put_and_bg", dst, k, sc[k]);
            }
    }
#endif
    vram[V(dst)] = r;
    mark(dst);
}

/* Per pixel: background where the sprite is 0, otherwise the sprite */
void put_masked(uint16_t dst, uint16_t src)
{
    uint8_t s = ds[src], mask = s, r;
    int shift;

    for (shift = 6; shift >= 0; shift -= 2)
        if (!((s >> shift) & 3))
            mask |= 3 << shift;
    r = (vram[V(dst)] & mask) | s;
#ifdef CATVGA
    {
        uint8_t *d = VC(dst), *sc = DSC(src);
        int k;
        if (actor_capture < 0)
            actor_touch(dst);
        for (k = 0; k < 4; k++)
            if (PIX(s, k) && sc[k] != COL_CLEAR) {
                if (actor_capture >= 0 && sc[k] > COL_CLEAR)
                    actor_set(dst, k, sc[k]);
                else
                    d[k] = sc[k] > COL_CLEAR ? sc[k] : th(dst, k, PIX(r, k));
                DBG("put_masked", dst, k, sc[k]);
            }
    }
#endif
    vram[V(dst)] = r;
    mark(dst);
}

/* Next line: alternate between the even-line and odd-line areas; returning to even goes 80 bytes down */
static uint16_t row_down(uint16_t off)
{
    off ^= 0x2000;
    if (!(off & 0x2000))
        off += 80;
    return off;
}

/* ---------------------------------------------------------------------------
 *  Original: 2CB0  (cx=x, dl=y -> ax)
 *  Screen coordinates -> video memory offset.  x is in pixels but rounded down to bytes.
 * ------------------------------------------------------------------------- */
uint16_t screen_offset(uint16_t x, uint8_t y)
{
    uint16_t off = (uint16_t)(y * 40);
    if (y & 1)
        off += 0x1FD8;                  /* (y-1)*40 + 2000h */
    return off + (x >> 2);
}

/* ---------------------------------------------------------------------------
 *  Original: 2CCC  "transparent draw" - pixels of color 0 keep the background, and the covered background
 *  is saved in save (data segment) in word units.
 * ------------------------------------------------------------------------- */
/* Enhanced build: drawing with a save buffer is something moving - automatically an actor (actor.c) */
#ifdef CATVGA
#define AUTO_ACTOR_BEGIN(save)     int auto_act = actor_capture < 0 && (save) && (save) != SCRATCH;     uint16_t auto_dst = dst, auto_src = src;     if (auto_act) actor_auto_begin(save)
#define AUTO_ACTOR_END()     if (auto_act) actor_auto_end(auto_dst, auto_src)
#else
#define AUTO_ACTOR_BEGIN(save)  ((void)0)
#define AUTO_ACTOR_END()        ((void)0)
#endif

void draw_sprite(uint16_t dst, uint16_t src, uint16_t save, uint16_t size)
{
    int w = size & 0xFF, h = size >> 8, i;
    AUTO_ACTOR_BEGIN(save);

    CPU(60 + h * 120 + w * h * 274);

    while (h--) {
        for (i = 0; i < w; i++) {
            save_byte(save, dst);
            save_byte(save + 1, dst + 1);
            put_masked(dst, src);
            put_masked(dst + 1, src + 1);
            dst += 2; src += 2; save += 2;
        }
        dst = row_down(dst - 2 * w);
    }
    AUTO_ACTOR_END();
}

/* ---------------------------------------------------------------------------
 *  Original: 2D35  "AND draw" - screen = screen AND sprite.  The background is saved in save.
 *  (used only on background color 2.  A sprite 3 leaves the background, 0 leaves black)
 * ------------------------------------------------------------------------- */
void draw_sprite_and(uint16_t dst, uint16_t src, uint16_t save, uint16_t size)
{
    int w = size & 0xFF, h = size >> 8, i;
    AUTO_ACTOR_BEGIN(save);

    CPU(56 + h * 107 + w * h * 84);

    while (h--) {
        for (i = 0; i < 2 * w; i++) {
            save_byte(save + i, dst + i);
            put_and(dst + i, src + i);
        }
        dst = row_down(dst);
        src += 2 * w; save += 2 * w;
    }
    AUTO_ACTOR_END();
}

/* ---------------------------------------------------------------------------
 *  Original: 3365 (broom), 4FE7 (love room cats)  "OR draw" - screen = screen OR sprite.
 *  If save is nonzero, the background is saved before covering it.
 * ------------------------------------------------------------------------- */
void draw_sprite_or(uint16_t dst, uint16_t src, uint16_t save, uint16_t size)
{
    int w = size & 0xFF, h = size >> 8, i;
    AUTO_ACTOR_BEGIN(save);

    CPU(56 + h * 107 + w * h * 84);

    while (h--) {
        for (i = 0; i < 2 * w; i++) {
            if (save)
                save_byte(save + i, dst + i);
            put_or(dst + i, src + i);
        }
        dst = row_down(dst);
        src += 2 * w;
        if (save)
            save += 2 * w;
    }
    AUTO_ACTOR_END();
}

/* ---------------------------------------------------------------------------
 *  Original: 2D70  extract sprite lines within the data segment.
 *  Appends h lines of w words each from src to dst, while the source lines
 *  advance by stride words (when cutting part of a wide sprite).
 * ------------------------------------------------------------------------- */
void extract_rows(uint16_t dst, uint16_t src, uint8_t stride, uint16_t size)
{
    int w = size & 0xFF, h = size >> 8;

    CPU(93 + h * 124);

    while (h--) {
        ds_copy(dst, src, 2 * w);
        dst += 2 * w;
        src += (uint8_t)(stride * 2);
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 2D9D  copy a data segment sprite to the screen as is
 * ------------------------------------------------------------------------- */
void blit(uint16_t dst, uint16_t src, uint16_t size)
{
    int w = size & 0xFF, h = size >> 8;

    CPU(56 + h * 124);

    while (h--) {
        vram_put(dst, src, 2 * w);
        dst = row_down(dst);
        src += 2 * w;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 2DCA  save a screen rectangle into the data segment
 * ------------------------------------------------------------------------- */
void save_rect(uint16_t dst, uint16_t src, uint16_t size)
{
    int w = size & 0xFF, h = size >> 8;

    CPU(44 + h * 125);

    while (h--) {
        vram_get(dst, src, 2 * w);
        src = row_down(src);
        dst += 2 * w;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 2B24  draw a sprite list.
 *  list: [size] followed by {sprite offset, screen offset} pairs up to FFFF.  Size is in bytes
 *  (low = bytes per line, high = number of lines).  base is added to the screen offsets.
 * ------------------------------------------------------------------------- */
void draw_list(uint16_t list, uint16_t base)
{
    uint16_t size = DW(list);
    int w = size & 0xFF, rows;
    uint16_t src, dst;

    list += 2;
    while ((src = DW(list)) != 0xFFFF) {
        dst = DW(list + 2) + base;
        CPU(150 + (size >> 8) * (107 + w * 9));
        for (rows = size >> 8; rows; rows--) {
            vram_put(dst, src, w);
            src += w;
            dst = row_down(dst);
        }
        list += 4;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 29E1  draw a 95-line vertical line with a single byte value
 * ------------------------------------------------------------------------- */
void draw_column(uint16_t dst, uint8_t value)
{
    int n;

    CPU(0x5F * 30);
    for (n = 0; n < 0x5F; n++) {
        vram_set(dst, value);
        dst = row_down(dst);
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 2DFD  random number.  16-bit shift register (seed is at DS:2AE5)
 *  Returns: the new seed (the original returned it in dx and callers used dl or dx)
 * ------------------------------------------------------------------------- */
uint16_t random16(void)
{
    uint8_t lo = (uint8_t)rand_seed, hi = (uint8_t)(rand_seed >> 8);
    uint16_t bit = ((lo ^ hi) >> 1) & 1;

    rand_seed = (uint16_t)((rand_seed >> 1) | (bit << 15));
    return rand_seed;
}

/* Original: 2E10  set the seed from the timer 0 counter (FA59 if 0) */
void random_seed(void)
{
    uint16_t v = sys_pit_counter_raw();
    rand_seed = v ? v : 0xFA59;
}

/* ---------------------------------------------------------------------------
 *  Original: 2E29  do two rectangles overlap (1 = CF if they do)
 *      ax=x1 si=w1 dl=y1 cl=h1,  bx=x2 di=w2 dh=y2 ch=h2
 *  x is computed in 16 bits, y in 8 bits (wraps if y+h exceeds 255).
 *  No overlap if x1+w1 < x2 or x1-w2 > x2 (below 0 is 0); likewise for y.
 * ------------------------------------------------------------------------- */
int rects_overlap(uint16_t x1, uint16_t w1, uint8_t y1, uint8_t h1,
                  uint16_t x2, uint16_t w2, uint8_t y2, uint8_t h2)
{
    uint16_t a;
    uint8_t b;

    a = (uint16_t)(x1 + w1);
    if (a < x2)
        return 0;
    a = (x1 >= w2) ? (uint16_t)(x1 - w2) : 0;
    if (a > x2)
        return 0;
    b = (uint8_t)(y1 + h1);
    if (b < y2)
        return 0;
    b = (uint8_t)(y1 >= h2 ? y1 - h2 : 0);
    if (b > y2)
        return 0;
    return 1;
}
