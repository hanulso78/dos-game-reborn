/* ============================================================================
 *  tp.c  -  Turbo Pascal Graph / Crt / Dos / System compatibility layer  (DJGPP implementation)
 * ----------------------------------------------------------------------------
 *  djgpp is 32-bit protected mode (DPMI) and cannot call the 16-bit BGI driver (CGA.BGI).
 *  So instead of BGI, it draws straight into the VGA mode 13h framebuffer (0xA0000).
 *  The original only uses the 4 CGA colors (0..3), so setting just DAC entries 0..3 to CGA palette 1
 *  (black / light cyan / light magenta / white) makes the screen look like the original.
 *
 *  Only the resolution (320x200) is the same; color depth is 8 bits.  The original CGA uses
 *  2 bits per pixel, but since the game only uses color numbers 0..3 the visible result is identical.
 * ========================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>        /* pow - sliding tone */

#include <time.h>         /* djgpp: uclock(), uclock_t, UCLOCKS_PER_SEC */
#include <dos.h>
#include <dpmi.h>         /* __dpmi_int, __dpmi_regs, __dpmi_yield */
#include <go32.h>         /* _dos_ds                   */
#include <sys/farptr.h>   /* _farpeekb, _farpokeb      */
#include <pc.h>           /* inportb, outportb         */
#include <sys/movedata.h> /* dosmemput                 */

#include "tp.h"

#ifndef UCLOCKS_PER_SEC   /* fallback for environments without uclock (only less precise) */
   typedef clock_t uclock_t;
#  define uclock()        clock()
#  define UCLOCKS_PER_SEC CLOCKS_PER_SEC
#endif

#define SCR_W     320
#define SCR_H     200
#define VGA_BASE  0xA0000UL

/* ---------------------------------------------------------------- state --- */
static int  gfx_on     = 0;
static int  cur_color  = 3;    /* SetColor      - Line/Rectangle/OutTextXY */
static int  fill_color = 0;    /* SetFillStyle  - Bar                      */
static int  just_h     = 0;    /* 0 left 1 center 2 right  (BGI default 0)  */
static int  just_v     = 2;    /* 0 bottom 1 center 2 top  (BGI default 2)  */
static int  text_size  = 1;    /* SetTextStyle scale (the game only uses 1) */
static unsigned long font8x8 = 0;   /* linear address of the ROM 8x8 font */

/* back buffer / background page (used only when GfxOpenPages has been called) */
static unsigned char *page = NULL;   /* where drawing actually goes */
static unsigned char *bgpg = NULL;   /* the screen without moving things */
static int static_mode = 1;          /* 1 = also draw to the background page */
#define PAGE_BYTES ((unsigned long)SCR_W * SCR_H)

/* ------------------------------------------------------------ low level --- */
static void bios_video(unsigned ax)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = ax;
    __dpmi_int(0x10, &r);
}

/* set one VGA DAC entry (r,g,b are 0..63) */
static void set_dac(int idx, int r, int g, int b)
{
    outportb(0x3C8, (unsigned char)idx);
    outportb(0x3C9, (unsigned char)r);
    outportb(0x3C9, (unsigned char)g);
    outportb(0x3C9, (unsigned char)b);
}

static void px_put(int x, int y, int c)
{
    unsigned long o;
    if ((unsigned)x >= SCR_W || (unsigned)y >= SCR_H) return;
    o = (unsigned long)y * SCR_W + x;
    if (page) {
        page[o] = (unsigned char)c;
        if (static_mode) bgpg[o] = (unsigned char)c;
    } else {
        _farpokeb(_dos_ds, VGA_BASE + o, (unsigned char)c);
    }
}

static int px_get(int x, int y)
{
    unsigned long o;
    if ((unsigned)x >= SCR_W || (unsigned)y >= SCR_H) return 0;
    o = (unsigned long)y * SCR_W + x;
    return page ? page[o] : _farpeekb(_dos_ds, VGA_BASE + o);
}

/* ask the BIOS for the ROM 8x8 font address (int 10h AX=1130h BH=03) */
static void font_init(void)
{
    __dpmi_regs r;
    memset(&r, 0, sizeof r);
    r.x.ax = 0x1130;
    r.h.bh = 0x03;
    __dpmi_int(0x10, &r);
    font8x8 = ((unsigned long)r.x.es << 4) + r.x.bp;
}

/* ============================== Graph ==================================== */

void InitGraph(int *driver, int *mode, const char *path)
{
    (void)path;                  /* BGI driver path - not needed */

    bios_video(0x0013);          /* VGA 320x200x256 */
    gfx_on = 1;

    /* load CGA palette 1 (high intensity) into DAC 0..3 */
    set_dac(0,  0,  0,  0);      /* black         */
    set_dac(1, 21, 63, 63);      /* light cyan    */
    set_dac(2, 63, 21, 63);      /* light magenta */
    set_dac(3, 63, 63, 63);      /* white         */

    font_init();

    cur_color  = 3;              /* BGI default: highest color number */
    fill_color = 3;
    just_h     = 0;              /* LeftText */
    just_v     = 2;              /* TopText  */

    if (driver) *driver = 1;     /* CGA  */
    if (mode)   *mode   = 1;     /* CGAC1 */

    /* [Not in original] however the program exits (Halt, exit, error), silence the sound */
    atexit(SoundShutdown);
}

void CloseGraph(void)
{
    SoundShutdown();             /* [Not in original] silence any remaining sound */
    GfxClosePages();
    if (gfx_on) {
        bios_video(0x0003);      /* back to 80x25 text mode */
        gfx_on = 0;
    }
}

void ClearDevice(void)
{
    unsigned long i;
    if (page) {
        memset(page, 0, (size_t)PAGE_BYTES);
        if (static_mode) memset(bgpg, 0, (size_t)PAGE_BYTES);
        return;
    }
    for (i = 0; i < PAGE_BYTES; i++)
        _farpokeb(_dos_ds, VGA_BASE + i, 0);
}

/* ---------------------- back buffer / background page ------------------- */

int GfxOpenPages(void)
{
    if (page) return 1;
    page = (unsigned char *)malloc((size_t)PAGE_BYTES);
    bgpg = (unsigned char *)malloc((size_t)PAGE_BYTES);
    if (!page || !bgpg) {                 /* no memory: draw directly as before */
        free(page); free(bgpg);
        page = bgpg = NULL;
        return 0;
    }
    memset(page, 0, (size_t)PAGE_BYTES);
    memset(bgpg, 0, (size_t)PAGE_BYTES);
    static_mode = 1;
    return 1;
}

void GfxClosePages(void)
{
    free(page); free(bgpg);
    page = bgpg = NULL;
}

int  GfxPaged(void)        { return page != NULL; }
void GfxStatic(int on)     { static_mode = on ? 1 : 0; }

/* restore a piece of the background page into the back buffer (erases sprite trails) */
void GfxRestoreRect(int x, int y, int w, int h)
{
    int yy;
    if (!page) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCR_W) w = SCR_W - x;
    if (y + h > SCR_H) h = SCR_H - y;
    if (w <= 0 || h <= 0) return;
    for (yy = 0; yy < h; yy++) {
        unsigned long o = (unsigned long)(y + yy) * SCR_W + x;
        memcpy(page + o, bgpg + o, (size_t)w);
    }
}

/* back buffer to screen.  Briefly wait for the start of vertical retrace to reduce tearing. */
void GfxFlip(void)
{
    uclock_t limit;
    if (!page) return;
    limit = uclock() + UCLOCKS_PER_SEC / 50;          /* wait at most 20ms */
    while ( (inportb(0x3DA) & 0x08) && uclock() < limit) ;   /* if in retrace, wait for it to end */
    while (!(inportb(0x3DA) & 0x08) && uclock() < limit) ;   /* until retrace starts */
    dosmemput(page, (size_t)PAGE_BYTES, VGA_BASE);
}

void SetColor(int color)                        { cur_color = color; }
void SetFillStyle(int pattern, int color)       { (void)pattern; fill_color = color; }
void SetLineStyle(int s, unsigned p, int t)     { (void)s; (void)p; (void)t; }  /* only solid lines are used */
void SetTextJustify(int horiz, int vert)        { just_h = horiz; just_v = vert; }

void SetTextStyle(int font, int direction, int size)
{
    (void)font;                                 /* only the default 8x8 bitmap font exists */
    (void)direction;                            /* only horizontal text is used */
    text_size = (size < 1) ? 1 : size;
}

void PutPixel(int x, int y, int color)          { px_put(x, y, color); }

/* one VGA palette entry (not in the original CGA - shading colors are made here) */
void SetPaletteEntry(int idx, int r, int g, int b) { set_dac(idx, r, g, b); }

void Bar(int x1, int y1, int x2, int y2)
{
    int x, y, t;
    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
    for (y = y1; y <= y2; y++)
        for (x = x1; x <= x2; x++)
            px_put(x, y, fill_color);
}

void Line(int x1, int y1, int x2, int y2)
{
    int dx =  abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;

    for (;;) {
        px_put(x1, y1, cur_color);
        if (x1 == x2 && y1 == y2) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void Rectangle(int x1, int y1, int x2, int y2)
{
    Line(x1, y1, x2, y1);
    Line(x2, y1, x2, y2);
    Line(x2, y2, x1, y2);
    Line(x1, y2, x1, y1);
}

/* ============================================================================
   [Not in original]  Hangul text drawing
   ----------------------------------------------------------------------------
   HSMALL.FNT  Johab 8/4/4-set Hangul font.  360 glyphs x 32 bytes
               (initial 8 sets x20 + medial 4 sets x22 + final 4 sets x28), drawn at
               12x12 inside a 16x16 box.
   ESMALL.FNT  Latin font, 256 chars x 16 bytes (8x16 box, actual ink 5x11).

   Korean strings in the source stay as UTF-8; here they are decoded UTF-8 -> Unicode ->
   initial/medial/final jamo, and three pieces from the Johab font are overlaid.
   So no Johab/KS completion codes need to be embedded in the source.

   Line height 12 pixels, Latin width 6, Hangul width 12.
   ========================================================================== */

#define TXT_H      12
#define TXT_ASC_W   6
#define TXT_HAN_W  12

static unsigned char *hfnt = NULL;     /* HSMALL.FNT 11520 bytes */
static unsigned char *efnt = NULL;     /* ESMALL.FNT  4096 bytes */

/* Johab set selection tables (Johab 5-bit code -> position within set / set number) */
static const unsigned char T_JUNG[32] =
    {0,0,0,1,2,3,4,5,0,0,6,7,8,9,10,11,0,0,12,13,14,15,16,17,0,0,18,19,20,21,0,0};
static const unsigned char T_JONG[32] =
    {0,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,0,17,18,19,20,21,22,23,24,25,26,27,0,0};
static const unsigned char T_CHO_NOBAT[22] =
    {0,0,0,0,0,0,0,0,0,1,3,3,3,1,2,4,4,4,2,1,3,0};
static const unsigned char T_CHO_BAT[22] =
    {0,5,5,5,5,5,5,5,5,6,7,7,7,6,6,7,7,7,6,6,7,5};
static const unsigned char T_JONG_BEOL[22] =
    {0,0,2,0,2,1,2,1,2,3,0,2,1,3,3,1,2,1,3,3,1,1};
/* Unicode order -> Johab 5-bit code */
static const unsigned char T_UJUNG[21] =
    {3,4,5,6,7,10,11,12,13,14,15,18,19,20,21,22,23,26,27,28,29};
static const unsigned char T_UJONG[28] =
    {0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21,22,23,24,25,26,27,28,29};

static unsigned char *load_file(const char *path, long want)
{
    FILE *f = fopen(path, "rb");
    unsigned char *b;
    if (!f) return NULL;
    b = (unsigned char *)malloc((size_t)want);
    if (!b) { fclose(f); return NULL; }
    if (fread(b, 1, (size_t)want, f) != (size_t)want) { free(b); fclose(f); return NULL; }
    fclose(f);
    return b;
}

int LoadTextFonts(const char *hangul, const char *latin)
{
    if (!hfnt) hfnt = load_file(hangul, 11520L);
    if (!efnt) efnt = load_file(latin,   4096L);
    return (hfnt && efnt) ? 1 : 0;
}

static unsigned hglyph_row(int idx, int r)
{
    const unsigned char *g = hfnt + (long)idx * 32;
    return ((unsigned)g[r * 2] << 8) | g[r * 2 + 1];
}

/* one Unicode Hangul syllable -> 12-row bit pattern */
static void han_rows(int uni, unsigned *out)
{
    int c    = uni - 0xAC00;
    int cho  = c / 588 + 1;                 /* 1..19 */
    int jung = (c % 588) / 28;              /* 0..20 */
    int jong = c % 28;                      /* 0..27 */
    int vj   = T_JUNG[T_UJUNG[jung]];
    int vg   = jong ? T_JONG[T_UJONG[jong]] : 0;
    int ci   = (vg ? T_CHO_BAT : T_CHO_NOBAT)[vj];
    int jb   = (cho == 1 || cho == 16) ? 0 : 1;
    int r;

    if (vg) jb += 2;
    for (r = 0; r < TXT_H; r++) {
        unsigned v = hglyph_row(ci * 20 + cho, r) | hglyph_row(160 + jb * 22 + vj, r);
        if (vg) v |= hglyph_row(248 + T_JONG_BEOL[vj] * 28 + vg, r);
        out[r] = v;
    }
}

/* read one UTF-8 character.  -1 at end */
static long utf8_next(const unsigned char **pp)
{
    const unsigned char *p = *pp;
    unsigned c = *p;
    if (!c) return -1;
    if (c < 0x80)          { *pp = p + 1; return (long)c; }
    if ((c & 0xE0) == 0xC0 && p[1]) {
        *pp = p + 2;
        return (long)(((c & 0x1F) << 6) | (p[1] & 0x3F));
    }
    if ((c & 0xF0) == 0xE0 && p[1] && p[2]) {
        *pp = p + 3;
        return (long)(((c & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F));
    }
    *pp = p + 1;                            /* skip unknown bytes */
    return 0;
}

static int cp_width(long cp)
{
    if (cp >= 0xAC00 && cp <= 0xD7A3) return TXT_HAN_W;
    return TXT_ASC_W;
}

/* [Not in original] draw text enlarged by an integer factor (for the title screen).
   The same font is drawn with each pixel scaled sc times.  Horizontal/vertical justification apply. */
void OutTextScaled(int x, int y, const char *s, int sc)
{
    const unsigned char *p = (const unsigned char *)s;
    long cp;
    int  row, bit, sx, sy;

    if (sc < 1) sc = 1;
    if (!hfnt || !efnt) { OutTextXY(x, y, s); return; }

    if (just_h == 1)      x -= TextWidth(s) * sc / 2;
    else if (just_h == 2) x -= TextWidth(s) * sc;
    if (just_v == 0)      y -= TXT_H * sc;
    else if (just_v == 1) y -= TXT_H * sc / 2;

    while ((cp = utf8_next(&p)) >= 0) {
        if (cp >= 0xAC00 && cp <= 0xD7A3) {         /* Hangul syllable */
            unsigned g[TXT_H];
            han_rows((int)cp, g);
            for (row = 0; row < TXT_H; row++)
                for (bit = 0; bit < TXT_HAN_W; bit++)
                    if (g[row] & (0x8000u >> bit))
                        for (sy = 0; sy < sc; sy++)
                            for (sx = 0; sx < sc; sx++)
                                px_put(x + bit * sc + sx, y + row * sc + sy, cur_color);
            x += TXT_HAN_W * sc;
        } else {                                     /* Latin, digits, symbols */
            const unsigned char *g = efnt + (cp & 0xFF) * 16;
            for (row = 0; row < TXT_H; row++)
                for (bit = 0; bit < 8; bit++)
                    if (g[row] & (0x80 >> bit))
                        for (sy = 0; sy < sc; sy++)
                            for (sx = 0; sx < sc; sx++)
                                px_put(x + bit * sc + sx, y + row * sc + sy, cur_color);
            x += TXT_ASC_W * sc;
        }
    }
}

int TextWidth(const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    long cp;
    int w = 0;
    if (!hfnt || !efnt) return (int)strlen(s) * 8;
    while ((cp = utf8_next(&p)) >= 0)
        w += cp_width(cp);
    return w;
}

/* BGI text does not clear the background; only set pixels are drawn */
void OutTextXY(int x, int y, const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    long cp;
    int  row, bit, sx, sy;

    if (!hfnt || !efnt) {                   /* no font files: old ROM font */
        int n  = (int)strlen(s);
        int cw = 8 * text_size, chh = 8 * text_size;
        int i;
        if (just_h == 1) x -= n * cw / 2; else if (just_h == 2) x -= n * cw;
        if (just_v == 0) y -= chh;         else if (just_v == 1) y -= chh / 2;
        for (i = 0; i < n; i++) {
            unsigned ch = (unsigned char)s[i];
            for (row = 0; row < 8; row++) {
                unsigned bits = _farpeekb(_dos_ds, font8x8 + ch * 8 + row);
                for (bit = 0; bit < 8; bit++) {
                    if (!(bits & (0x80 >> bit))) continue;
                    for (sy = 0; sy < text_size; sy++)
                        for (sx = 0; sx < text_size; sx++)
                            px_put(x + i * cw + bit * text_size + sx,
                                   y + row * text_size + sy, cur_color);
                }
            }
        }
        return;
    }

    if (just_h == 1)      x -= TextWidth(s) / 2;
    else if (just_h == 2) x -= TextWidth(s);
    if (just_v == 0)      y -= TXT_H;
    else if (just_v == 1) y -= TXT_H / 2;

    while ((cp = utf8_next(&p)) >= 0) {
        if (cp >= 0xAC00 && cp <= 0xD7A3) {         /* Hangul syllable */
            unsigned g[TXT_H];
            han_rows((int)cp, g);
            for (row = 0; row < TXT_H; row++)
                for (bit = 0; bit < TXT_HAN_W; bit++)
                    if (g[row] & (0x8000u >> bit))
                        px_put(x + bit, y + row, cur_color);
            x += TXT_HAN_W;
        } else {                                     /* Latin, digits, symbols */
            const unsigned char *g = efnt + (cp & 0xFF) * 16;
            for (row = 0; row < TXT_H; row++)
                for (bit = 0; bit < 8; bit++)
                    if (g[row] & (0x80 >> bit))
                        px_put(x + bit, y + row, cur_color);
            x += TXT_ASC_W;
        }
    }
}

/* ---- image buffer ------------------------------------------------------
   Stored in the same layout as BGI:  word (width-1), word (height-1), then pixels.
   The original CGA BGI packs pixels into 2 bits, but since the game never looks inside
   the buffer, here it is one byte per pixel (only the size has to match ImageSize). */

static void put_w(unsigned char *p, int i, unsigned v)
{
    p[i]     = (unsigned char)(v & 0xFF);
    p[i + 1] = (unsigned char)(v >> 8);
}

static unsigned get_w(const unsigned char *p, int i)
{
    return (unsigned)p[i] | ((unsigned)p[i + 1] << 8);
}

int ImageSize(int x1, int y1, int x2, int y2)
{
    return 4 + (x2 - x1 + 1) * (y2 - y1 + 1);
}

void GetImage(int x1, int y1, int x2, int y2, void *buf)
{
    unsigned char *p = (unsigned char *)buf;
    int w = x2 - x1 + 1, h = y2 - y1 + 1;
    int x, y, i = 4;

    put_w(p, 0, (unsigned)(w - 1));
    put_w(p, 2, (unsigned)(h - 1));
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
            p[i++] = (unsigned char)px_get(x1 + x, y1 + y);
}

void PutImage(int x, int y, void *buf, int mode)
{
    const unsigned char *p = (const unsigned char *)buf;
    int w = (int)get_w(p, 0) + 1;
    int h = (int)get_w(p, 2) + 1;
    int i = 4, dx, dy;

    for (dy = 0; dy < h; dy++) {
        for (dx = 0; dx < w; dx++) {
            int c = p[i++];
            if (mode == 2) {                     /* TransPut: color 0 is transparent */
                if (c) px_put(x + dx, y + dy, c);
                continue;
            }
            if (mode == 1)                       /* XORPut */
                c ^= px_get(x + dx, y + dy);
            px_put(x + dx, y + dy, c);
        }
    }
}

/* ================================ Crt ==================================== */

/* ---- sound --------------------------------------------------------------
   The original simply switches a square wave on and off on the PC speaker.  With no gap
   between notes they blur together, and abrupt starts and ends click.  So it sounds harsh.

   The PC speaker has only on/off, but by opening and closing the gate (bit 1 of port 61h)
   faster than the ear can hear, volume can be imitated by the "fraction of time it is on".
   Using this, the following four were added.

     - a very short rest (4ms) when the note changes : notes are cleanly separated
     - a short 4ms glide at note start               : removes the click
     - gradually lower volume while waiting (decay)  : softens the square wave's edge
     - a very faint vibrato on long notes            : less flat

   Currently SOFT_SOUND is 0 - just switch the square wave on and off, exactly like the original.
   To use the softer sound again, change it to 1. */

#define SOFT_SOUND 0
#define PWM_TICKS  (UCLOCKS_PER_SEC / 3000)     /* volume control at about 3kHz */

static int      spk_on = 0;                     /* is a sound playing now */
static int      spk_hz = 0;
static uclock_t spk_t0 = 0;

static void pit_freq(int hz)
{
    unsigned div;
    if (hz < 19) hz = 19;
    div = (unsigned)(1193180L / hz);
    outportb(0x43, 0xB6);                       /* channel 2, mode 3, 16-bit */
    outportb(0x42, (unsigned char)(div & 0xFF));
    outportb(0x42, (unsigned char)(div >> 8));
}

static void spk_enable(int on)                  /* timer gate + sound */
{
    unsigned char v = inportb(0x61);
    if (on) v |= 0x03; else v = (unsigned char)(v & ~0x03);
    outportb(0x61, v);
}

#if SOFT_SOUND
static void spk_gate(int on)                    /* leave the timer, only gate the sound */
{
    unsigned char v = inportb(0x61);
    if (on) v |= 0x02; else v = (unsigned char)(v & ~0x02);
    outportb(0x61, v);
}

static void spin_us(long us)                    /* very short wait */
{
    uclock_t until = uclock() + (uclock_t)us * (UCLOCKS_PER_SEC / 1000) / 1000;
    while (uclock() < until)
        ;
}

/* volume (0..64) ms milliseconds after a note starts */
static int env_duty(long ms)
{
    if (ms < 3)   return 20 + (int)(ms * 15);   /* 3ms fade-in */
    if (ms < 45)  return 64;                    /* sustain */
    if (ms < 260) return 64 - (int)((ms - 45) * 30 / 215);   /* decay */
    return 34;
}
#endif  /* SOFT_SOUND */

/* [Not in original] sound off switch.  When off, Sound() does nothing. */
static int snd_on = 1;
void VgmStop(void);
void SetSoundOn(int on) { snd_on = on ? 1 : 0;
                         if (!snd_on) { SoundJingleStop(); VgmStop(); NoSound(); } }
int  GetSoundOn(void)   { return snd_on; }

static void snd_raw_off(void);

static void snd_raw_on(int hz)
{
    if (hz <= 18) { snd_raw_off(); return; }

#if SOFT_SOUND
    if (spk_on) {                               /* short rest so it doesn't join the previous note */
        spk_gate(0);
        spin_us(4000);
    }
    pit_freq(hz - hz / 40);                     /* start 2.5% below and */
    spk_enable(1);
    spin_us(2000);
    pit_freq(hz - hz / 100);                    /* slide up */
    spin_us(2000);
#endif

    pit_freq(hz);
    spk_enable(1);
    spk_hz = hz;
    spk_on = 1;
    spk_t0 = uclock();
}

static void snd_raw_off(void)
{
#if SOFT_SOUND
    if (spk_on) {                               /* close without cutting the end abruptly */
        int i;
        for (i = 7; i >= 0; i--) {
            spk_gate(1); spin_us(50L * i);
            spk_gate(0); spin_us(50L * (8 - i));
        }
    }
#endif
    spk_enable(0);
    spk_on = 0;
}

/* [Not in original] a downward sliding tone - the "wheee~" when the raccoon falls.
   Lowers the PC speaker pitch a little each frame and chains it together.  Like the
   jingle it does not stall the game; it continues each time FrameSync is called.
   The ear perceives pitch logarithmically, so frequency must fall exponentially to sound even. */
static int      sl_on = 0;
static int      sl_hz0, sl_hz1, sl_last;
static uclock_t sl_t0, sl_t1;

static void slide_poll(void)
{
    uclock_t now;
    double   r;
    if (!sl_on) return;
    now = uclock();
    if (now >= sl_t1) { sl_on = 0; snd_raw_off(); return; }
    r = (double)(now - sl_t0) / (double)(sl_t1 - sl_t0);
    {
        int hz = (int)(sl_hz0 * pow((double)sl_hz1 / (double)sl_hz0, r));
        /* Retune only when it changed by 1/50 or more.  It still sounds continuous
           to the ear, without needlessly rewriting the timer thousands of times. */
        if (sl_last <= 0 || hz * 50 < sl_last * 49 || hz * 49 > sl_last * 50) {
            sl_last = hz;
            snd_raw_on(hz);
        }
    }
}

void SoundSlide(int hz_from, int hz_to, int ms)
{
    if (!snd_on || ms <= 0 || hz_from <= 0 || hz_to <= 0) return;
    SoundJingleStop();
    sl_hz0 = hz_from; sl_hz1 = hz_to;
    sl_t0  = uclock();
    sl_t1  = sl_t0 + (uclock_t)ms * (UCLOCKS_PER_SEC / 1000);
    sl_on  = 1;
    sl_last = hz_from;
    snd_raw_on(hz_from);
}

void SoundSlideStop(void) { if (sl_on) { sl_on = 0; snd_raw_off(); } }
int  SoundSlideBusy(void) { return sl_on; }

/* [Not in original] short jingle that does not stall the game ---------------- */
#define JINGLE_MAX 16
static int      jg_hz[JINGLE_MAX];
static int      jg_n = 0, jg_i = -1, jg_step = 0;
static uclock_t jg_next;

static void jingle_poll(void)
{
    if (jg_i < 0) return;
    while (uclock() >= jg_next) {
        jg_i++;
        if (jg_i >= jg_n) { jg_i = -1; snd_raw_off(); return; }
        snd_raw_on(jg_hz[jg_i]);
        jg_next += (uclock_t)jg_step * (UCLOCKS_PER_SEC / 1000);
    }
}

void SoundJingle(const int *hz, int n, int ms_each)
{
    int i;
    if (!snd_on || n <= 0) return;
    SoundSlideStop();
    if (n > JINGLE_MAX) n = JINGLE_MAX;
    for (i = 0; i < n; i++) jg_hz[i] = hz[i];
    jg_n = n; jg_i = 0; jg_step = ms_each;
    jg_next = uclock() + (uclock_t)ms_each * (UCLOCKS_PER_SEC / 1000);
    snd_raw_on(jg_hz[0]);
}

void SoundJingleStop(void)
{
    if (jg_i < 0) return;
    jg_i = -1;
    snd_raw_off();
}

int SoundJingleBusy(void) { return jg_i >= 0; }

/* while a jingle plays, keep things like footstep sounds from cutting in */
void Sound(int hz)
{
    if (!snd_on || jg_i >= 0 || sl_on) return;
    snd_raw_on(hz);
}

void NoSound(void)
{
    if (jg_i >= 0 || sl_on) return;
    snd_raw_off();
}

/* [Not in original] AdLib (OPL2 / YM3812) VGM playback -----------------------
   A VGM file such as BB00.VGM is a log of "at sample N, write this to that register".
   The OPL2 has two ports, 0x388 (address) / 0x389 (data), so just writing it
   out as-is produces sound on AdLib, Sound Blaster and DOSBox.
   Does not stall the game - like the short jingle, each time FrameSync is called
   only the commands that are due are processed. */
#define OPL_ADDR 0x388
#define OPL_DATA 0x389

/* ---- SOUND.DAT : all songs bundled in one file ---------------------------
   Instead of carrying seven separate BB0n.VGM files, a table (name/offset/length)
   is prepended and they are concatenated into one blob.  The VGMs themselves are stored
   untouched, so later you can swap in a single song and rebundle.
       0..7    "BBSND10"           (signature, last byte is 0)
       8..9    song count           (2 bytes, little-endian)
       10..    20 bytes per song    name 12 / offset 4 / length 4
       then    the VGM data
   Built by tools/mksnd.py. */
#define SND_DAT   "SOUND.DAT"
#define SND_MAGIC "BBSND10"
#define SND_MAX   24

typedef struct { char name[13]; unsigned long off, len; } snd_ent;
static snd_ent snd_toc[SND_MAX];
static int     snd_toc_n = -1;           /* -1 not read yet / 0 none */

static int snd_ieq(const char *a, const char *b)
{
    while (*a && *b) {
        int x = *a, y = *b;
        if (x >= 'a' && x <= 'z') x -= 32;
        if (y >= 'a' && y <= 'z') y -= 32;
        if (x != y) return 0;
        a++; b++;
    }
    return *a == *b;
}

static unsigned long snd_u32(const unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8)
         | ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

static void snd_toc_load(void)
{
    FILE *f;
    unsigned char e[20];
    int n, i;

    snd_toc_n = 0;
    f = fopen(SND_DAT, "rb");
    if (!f) return;
    if (fread(e, 1, 8, f) != 8 || memcmp(e, SND_MAGIC, 8) != 0) { fclose(f); return; }
    if (fread(e, 1, 2, f) != 2) { fclose(f); return; }
    n = (int)(e[0] | (e[1] << 8));
    if (n > SND_MAX) n = SND_MAX;
    for (i = 0; i < n; i++) {
        if (fread(e, 1, 20, f) != 20) { fclose(f); snd_toc_n = 0; return; }
        memcpy(snd_toc[i].name, e, 12);
        snd_toc[i].name[12] = 0;
        snd_toc[i].off = snd_u32(e + 12);
        snd_toc[i].len = snd_u32(e + 16);
    }
    fclose(f);
    snd_toc_n = n;
}

/* read one whole song from the bundle.  0 if not found */
static unsigned char *snd_load(const char *name, long *len)
{
    FILE *f;
    unsigned char *p;
    int i;

    if (snd_toc_n < 0) snd_toc_load();
    for (i = 0; i < snd_toc_n; i++)
        if (snd_ieq(snd_toc[i].name, name)) break;
    if (i >= snd_toc_n) return 0;
    if (snd_toc[i].len < 0x40 || snd_toc[i].len > 1024L * 1024L) return 0;

    f = fopen(SND_DAT, "rb");
    if (!f) return 0;
    if (fseek(f, (long)snd_toc[i].off, SEEK_SET) != 0) { fclose(f); return 0; }
    p = (unsigned char *)malloc((size_t)snd_toc[i].len);
    if (!p) { fclose(f); return 0; }
    *len = (long)fread(p, 1, (size_t)snd_toc[i].len, f);
    fclose(f);
    if (*len < 0x40 || memcmp(p, "Vgm ", 4) != 0) { free(p); return 0; }
    return p;
}

static unsigned char *vgm_buf = 0;
static long      vgm_len = 0, vgm_pos = 0, vgm_loop = 0;
static char      vgm_name[16] = "";      /* song currently loaded */
static uclock_t  vgm_next = 0;
static int       vgm_on = 0;
static int       opl_found = -1;         /* -1 not checked yet / 0 absent / 1 present */

/* OPL2 needs a short pause after a register write (address 3.3us / data 23us).
   Reading the status port several times is the traditional method - it holds even on fast machines. */
static void opl_wait(int n) { int i; for (i = 0; i < n; i++) (void)inportb(OPL_ADDR); }

static void opl_write(int reg, int val)
{
    outportb(OPL_ADDR, (unsigned char)reg);
    opl_wait(6);
    outportb(OPL_DATA, (unsigned char)val);
    opl_wait(35);
}

/* is there an AdLib - run timer 1 and see whether the status bits change */
static int opl_detect(void)
{
    unsigned char s1, s2;
    int i;
    opl_write(4, 0x60);                  /* reset both timers */
    opl_write(4, 0x80);                  /* reset IRQ */
    s1 = inportb(OPL_ADDR);
    opl_write(2, 0xFF);                  /* 0xFF into timer 1 */
    opl_write(4, 0x21);                  /* start timer 1 */
    for (i = 0; i < 400; i++) (void)inportb(OPL_ADDR);   /* over 80us */
    s2 = inportb(OPL_ADDR);
    opl_write(4, 0x60);
    opl_write(4, 0x80);
    return ((s1 & 0xE0) == 0x00 && (s2 & 0xE0) == 0xC0);
}

static void opl_silence(void)
{
    int i;
    for (i = 0xB0; i <= 0xB8; i++) opl_write(i, 0x00);   /* key off */
    for (i = 0x40; i <= 0x55; i++) opl_write(i, 0x3F);   /* minimum volume */
    opl_write(0xBD, 0x00);
}

/* Return the chip to its power-on state.  Key-off alone leaves the release tail,
   and that note keeps ringing even after the program ends.  Writing 0 to every
   register shuts the envelopes off entirely and makes it fully silent. */
static void opl_reset(void)
{
    int i;
    for (i = 0xB0; i <= 0xB8; i++) opl_write(i, 0x00);   /* key off first */
    opl_write(0xBD, 0x00);                               /* rhythm section off */
    for (i = 0x60; i <= 0x75; i++) opl_write(i, 0xFF);   /* fastest decay */
    for (i = 0x80; i <= 0x95; i++) opl_write(i, 0xFF);   /* fastest release too */
    for (i = 0x40; i <= 0x55; i++) opl_write(i, 0x3F);   /* minimum volume */
    for (i = 0x01; i <= 0xF5; i++) opl_write(i, 0x00);   /* everything else 0 */
}

/* at program exit - silence both the PC speaker and the OPL */
void SoundShutdown(void)
{
    jg_i = -1;
    sl_on = 0;
    vgm_on = 0;
    snd_raw_off();
    if (opl_found == 1) opl_reset();
}

static uclock_t vgm_smp(long n)          /* 44100Hz sample count -> uclock */
{
    return (uclock_t)((double)n * (double)UCLOCKS_PER_SEC / 44100.0);
}

void VgmStop(void)
{
    if (!vgm_on) return;
    vgm_on = 0;
    opl_silence();
    opl_write(0xBD, 0x00);
}

int VgmBusy(void) { return vgm_on; }

/* is the song currently playing this file */
int VgmIsPlaying(const char *fname)
{
    return vgm_on && strncmp(vgm_name, fname, sizeof vgm_name - 1) == 0;
}

int VgmPlay(const char *fname)
{
    unsigned long off;
    int   i;

    VgmStop();
    if (!snd_on) return 0;
    if (opl_found < 0) opl_found = opl_detect();
    if (!opl_found) return 0;                       /* no AdLib */

    /* reload if it is a different song (title BB00 <-> game BB01) */
    if (vgm_buf && strncmp(vgm_name, fname, sizeof vgm_name - 1) != 0) {
        free(vgm_buf); vgm_buf = 0;
    }
    if (!vgm_buf) {
        /* [Differs from original] the songs live in the SOUND.DAT bundle */
        vgm_buf = snd_load(fname, &vgm_len);
        if (!vgm_buf) return 0;
        strncpy(vgm_name, fname, sizeof vgm_name - 1);
        vgm_name[sizeof vgm_name - 1] = 0;
    }

    /* loop start offset stored at 0x1C (0 = play once and stop) */
    {
        unsigned long lp = (unsigned long)vgm_buf[0x1C]
                         | ((unsigned long)vgm_buf[0x1D] << 8)
                         | ((unsigned long)vgm_buf[0x1E] << 16)
                         | ((unsigned long)vgm_buf[0x1F] << 24);
        vgm_loop = lp ? (long)(0x1C + lp) : 0;
        if (vgm_loop >= vgm_len) vgm_loop = 0;
    }

    /* from version 1.50 on, 0x34 holds the data start offset as a relative value */
    off = (unsigned long)vgm_buf[0x34] | ((unsigned long)vgm_buf[0x35] << 8)
        | ((unsigned long)vgm_buf[0x36] << 16) | ((unsigned long)vgm_buf[0x37] << 24);
    vgm_pos = off ? (long)(0x34 + off) : 0x40;
    if (vgm_pos >= vgm_len) return 0;

    /* start with a clean chip */
    for (i = 0x20; i <= 0xF5; i++) opl_write(i, 0x00);
    opl_write(1, 0x20);                             /* enable waveform select */
    opl_silence();

    vgm_next = uclock();
    vgm_on   = 1;
    return 1;
}

static void vgm_poll(void)
{
    uclock_t now;
    if (!vgm_on) return;

    now = uclock();
    /* if far behind (e.g. after visiting another screen), resync to the current time */
    if (now > vgm_next + UCLOCKS_PER_SEC / 4) vgm_next = now;

    while (vgm_on && now >= vgm_next) {
        unsigned char c;
        if (vgm_pos >= vgm_len) {
            if (!vgm_loop) { VgmStop(); return; }
            vgm_pos = vgm_loop;
        }
        c = vgm_buf[vgm_pos];
        if (c == 0x5A) {                            /* OPL2 port 0 register write */
            opl_write(vgm_buf[vgm_pos + 1], vgm_buf[vgm_pos + 2]);
            vgm_pos += 3;
        } else if (c == 0x61) {                     /* wait n samples */
            long w = (long)vgm_buf[vgm_pos + 1] | ((long)vgm_buf[vgm_pos + 2] << 8);
            vgm_pos += 3;
            vgm_next += vgm_smp(w);
        } else if (c == 0x62) { vgm_pos++; vgm_next += vgm_smp(735); }   /* 1/60 s */
        else if (c == 0x63) { vgm_pos++; vgm_next += vgm_smp(882); }     /* 1/50 s */
        else if (c >= 0x70 && c <= 0x7F) { vgm_pos++; vgm_next += vgm_smp((c & 15) + 1); }
        else if (c >= 0x80 && c <= 0x8F) { vgm_pos++; vgm_next += vgm_smp(c & 15); }
        else if (c == 0x66) {                       /* end - loop back if there is a loop point */
            if (!vgm_loop) { VgmStop(); return; }
            vgm_pos = vgm_loop;
        }
        else if (c == 0x4F || c == 0x50) vgm_pos += 2;          /* other chip - skip */
        else if (c >= 0x51 && c <= 0x5F) vgm_pos += 3;
        else if (c >= 0x30 && c <= 0x3F) vgm_pos += 2;
        else if (c >= 0xA0 && c <= 0xBF) vgm_pos += 3;
        else if (c >= 0xC0 && c <= 0xDF) vgm_pos += 4;
        else if (c >= 0xE0) vgm_pos += 5;
        else vgm_pos++;                                          /* unknown */
        now = uclock();
    }
}

static void ts_poll(void);              /* test mode (below) */

/* ------------------------------------------------------- virtual clock -- */
static uclock_t clk_base = 0;

static long vclock_cs(void)      /* elapsed time in 1/100 s */
{
    return (long)((uclock() - clk_base) / (UCLOCKS_PER_SEC / 100));
}

/* Wait until the time reaches until.  If more than 1ms remains, yield time to the
   DPMI host so the CPU is not held at 100%. */
static void wait_until(uclock_t until)
{
    uclock_t now;

#if SOFT_SOUND
    if (spk_on) {
        /* While sound plays, gate it rapidly to shape the volume curve.
           (No CPU yield here - yielding would break the curve) */
        long lastvib = -1;
        while ((now = uclock()) < until) {
            long ms   = (long)((now - spk_t0) / (UCLOCKS_PER_SEC / 1000));
            long ph   = (long)((now - spk_t0) % PWM_TICKS);
            int  duty = env_duty(ms);

            spk_gate(ph * 64 < (long)duty * PWM_TICKS);

            if (ms > 90) {                      /* faint vibrato only on long notes */
                static const int vib[4] = { 0, 1, 0, -1 };
                long v = (ms / 28) & 3;         /* about 9Hz */
                if (v != lastvib) {
                    pit_freq(spk_hz + spk_hz * vib[v] / 200);
                    lastvib = v;
                }
            }
        }
        spk_gate(1);
        return;
    }
#endif

    while ((now = uclock()) < until) {
        ts_poll();                      /* [Not in original] test mode */
        jingle_poll();                  /* [Not in original] continue the jingle */
        slide_poll();                   /* [Not in original] sliding tone */
        vgm_poll();                     /* [Not in original] continue the AdLib song */
        if (until - now > UCLOCKS_PER_SEC / 1000)
            __dpmi_yield();
    }
}

/* The original (Turbo Pascal) Delay waited using an empty-loop count measured at startup.
   So on fast machines it is effectively 0 and the game flies by in a blink.
   Here real time is measured with uclock(), which reads the PIT, so the wait is the
   same no matter how fast the machine is. */
void Delay(int ms)
{
    uclock_t until;
    if (ms <= 0) return;
    until = uclock() + (uclock_t)ms * (UCLOCKS_PER_SEC / 1000);
    wait_until(until);
}

/* Guarantee a minimum frame length.  When the game loop calls this it runs fps times
   per second regardless of machine speed (the original just ran at full speed). */
void FrameSync(int fps)
{
    static uclock_t next = 0;
    uclock_t step = UCLOCKS_PER_SEC / (fps > 0 ? fps : 70);
    uclock_t now;

    ts_poll();                          /* [Not in original] test mode */
    jingle_poll();                      /* [Not in original] continue the jingle */
    slide_poll();                       /* [Not in original] sliding tone */
    vgm_poll();                         /* [Not in original] continue the AdLib song */
    now = uclock();

    if (next == 0 || now > next + step * 4)   /* first time, or too far behind: resync */
        next = now;

    wait_until(next);
    next += step;
}

/* milliseconds since program start */
long TicksMs(void)
{
    return (long)(uclock() / (UCLOCKS_PER_SEC / 1000));
}

/* ------------------------------------------------- test mode (BBTEST) ---
   [Not in original] If the BBTEST environment variable names a script file, then at the
   times in the script (ms since program start) it feeds keys, saves the screen as BMP, and exits.
   Used to capture screens running DOSBox without a window (tools/dosshot.py).

       <ms> key <char or 0x-hex>         0x100 or above is an extended key (0x148 = up)
       <ms> shot <name>                  <name>.BMP (up to 8 chars)
       <ms> quit
*/
#define TS_MAX 64
static struct { long ms; int op; int arg; char name[9]; } ts_cmd[TS_MAX];
static int ts_n = 0, ts_i = 0, ts_loaded = 0;
static int ts_key = -1;                     /* key due to be fed */

static void ts_load(void)
{
    const char *fn = getenv("BBTEST");
    FILE *f;
    char ln[80], w[16], a[16];
    ts_loaded = 1;
    if (!fn || !(f = fopen(fn, "r"))) return;
    while (ts_n < TS_MAX && fgets(ln, sizeof ln, f)) {
        long ms;
        a[0] = 0;
        if (sscanf(ln, "%ld %15s %15s", &ms, w, a) < 2) continue;
        ts_cmd[ts_n].ms = ms;
        if (!strcmp(w, "key")) {
            ts_cmd[ts_n].op  = 1;
            ts_cmd[ts_n].arg = (a[0] == '0' && a[1] == 'x') ? (int)strtol(a, NULL, 16)
                             : (unsigned char)a[0];
        } else if (!strcmp(w, "shot")) {
            ts_cmd[ts_n].op = 2;
            strncpy(ts_cmd[ts_n].name, a, 8);
            ts_cmd[ts_n].name[8] = 0;
        } else if (!strcmp(w, "quit")) {
            ts_cmd[ts_n].op = 3;
        } else continue;
        ts_n++;
    }
    fclose(f);
}

static void ts_shot(const char *name)       /* current screen as an 8-bit BMP */
{
    static unsigned char hdr[54], pal[1024], row[SCR_W];
    char fn[16];
    FILE *f;
    int i, y;
    unsigned long sz = 54 + 1024 + PAGE_BYTES;

    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    hdr[2] = sz; hdr[3] = sz >> 8; hdr[4] = sz >> 16;
    hdr[10] = (54 + 1024) & 0xFF; hdr[11] = (54 + 1024) >> 8;
    hdr[14] = 40;
    hdr[18] = SCR_W & 0xFF; hdr[19] = SCR_W >> 8;
    hdr[22] = SCR_H;
    hdr[26] = 1; hdr[28] = 8;
    hdr[47] = 1;                            /* 256 colors */
    outportb(0x3C7, 0);
    for (i = 0; i < 256; i++) {
        int r = inportb(0x3C9), g = inportb(0x3C9), b = inportb(0x3C9);
        pal[i*4+0] = (b << 2) | (b >> 4);
        pal[i*4+1] = (g << 2) | (g >> 4);
        pal[i*4+2] = (r << 2) | (r >> 4);
        pal[i*4+3] = 0;
    }
    sprintf(fn, "%s.BMP", name);
    if (!(f = fopen(fn, "wb"))) return;
    fwrite(hdr, 1, 54, f);
    fwrite(pal, 1, 1024, f);
    for (y = SCR_H - 1; y >= 0; y--) {      /* BMP stores the bottom row first */
        dosmemget(VGA_BASE + (unsigned long)y * SCR_W, SCR_W, row);
        fwrite(row, 1, SCR_W, f);
    }
    fclose(f);
}

static void ts_poll(void)
{
    long now;
    if (!ts_loaded) ts_load();
    if (ts_i >= ts_n) return;
    now = TicksMs();
    while (ts_i < ts_n && ts_cmd[ts_i].ms <= now) {
        switch (ts_cmd[ts_i].op) {
        case 1: ts_key = ts_cmd[ts_i].arg; break;
        case 2: ts_shot(ts_cmd[ts_i].name); break;
        case 3: CloseGraph(); exit(0);
        }
        ts_i++;
    }
}

/* Turbo Pascal ReadKey: for extended keys returns 0 first, then the scan code on the next call */
static int pending_scan = -1;

/* The original used the old int 16h functions (AH=00/01).  Those filter out codes that
   only exist on 101-key keyboards (such as Alt+arrow), so the enhanced functions
   (AH=10/11) are used here.  In exchange, the gray arrow keys give 0xE0 in AL instead of 0,
   so both are treated as extended keys. */
int KeyPressed(void)
{
    __dpmi_regs r;
    if (pending_scan >= 0) return 1;
    ts_poll();
    if (ts_key >= 0) return 1;
    memset(&r, 0, sizeof r);
    r.h.ah = 0x11;                          /* enhanced keyboard: is a key waiting */
    __dpmi_int(0x16, &r);
    return (r.x.flags & 0x40) ? 0 : 1;      /* ZF=1 means no key waiting */
}

char ReadKey(void)
{
    __dpmi_regs r;

    if (pending_scan >= 0) {
        char c = (char)pending_scan;
        pending_scan = -1;
        return c;
    }
    if (ts_n > 0 || !ts_loaded) {           /* test mode: wait for a script key */
        while (!KeyPressed()) __dpmi_yield();
        if (ts_key >= 0) {
            int k = ts_key;
            ts_key = -1;
            if (k >= 0x100) { pending_scan = k & 0xFF; return 0; }
            return (char)k;
        }
    }
    memset(&r, 0, sizeof r);
    r.h.ah = 0x10;                          /* enhanced keyboard: read one key */
    __dpmi_int(0x16, &r);

    if (r.h.al == 0 || r.h.al == 0xE0) {    /* extended key */
        pending_scan = r.h.ah;              /* 0x48 up 0x50 down 0x4B left 0x4D right
                                               0x9B Alt+left 0x9D Alt+right */
        return 0;
    }
    return (char)r.h.al;
}

/* ================================ Dos ====================================
   The original reads seconds/hundredths with GetTime and resets the clock with SetTime(0,0,0,0)
   every second.  Touching the real system clock would be bad, so a virtual clock imitates it. */

void GetTime(int *h, int *m, int *s, int *s100)
{
    long t = vclock_cs();
    if (s100) *s100 = (int)(t % 100);
    t /= 100;
    if (s) *s = (int)(t % 60);
    t /= 60;
    if (m) *m = (int)(t % 60);
    t /= 60;
    if (h) *h = (int)(t % 24);
}

void SetTime(int h, int m, int s, int s100)
{
    long t = ((long)h * 3600L + (long)m * 60L + (long)s) * 100L + s100;
    clk_base = uclock() - (uclock_t)t * (UCLOCKS_PER_SEC / 100);
}

/* ============================== System =================================== */

static void die(const char *msg)
{
    CloseGraph();
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

void Assign(FILE_T *f, const char *name)
{
    f->fp = NULL;
    strncpy(f->name, name, sizeof f->name - 1);
    f->name[sizeof f->name - 1] = '\0';
}

void Reset(FILE_T *f)
{
    f->fp = fopen(f->name, "rb");
    if (!f->fp) {
        char buf[128];
        sprintf(buf, "%s 를 열 수 없습니다.", f->name);
        die(buf);
    }
}

/* [Not in original] Does not halt the program if the file is missing.
   1 if present, 0 if not. */
int ResetTry(FILE_T *f)
{
    f->fp = fopen(f->name, "rb");
    return f->fp ? 1 : 0;
}

void Close(FILE_T *f)
{
    if (f->fp) { fclose(f->fp); f->fp = NULL; }
}

/* Pascal read(f, ch) : at end of line returns CR (#13) and does not advance to the next line */
char ReadChar(FILE_T *f)
{
    int c = fgetc(f->fp);
    if (c == EOF) return 26;                 /* ^Z */
    if (c == '\r' || c == '\n') { ungetc(c, f->fp); return '\r'; }
    return (char)c;
}

/* peek at the next char without consuming it (CR at end of line, ^Z at end of file) */
char PeekChar(FILE_T *f)
{
    int c = fgetc(f->fp);
    if (c == EOF) return 26;
    ungetc(c, f->fp);
    if (c == '\r' || c == '\n') return '\r';
    return (char)c;
}

/* Pascal read(f, i) : skip leading spaces and newlines, read one integer */
int ReadInt(FILE_T *f)
{
    int v = 0;
    if (fscanf(f->fp, " %d", &v) != 1) v = 0;
    return v;
}

/* Pascal readln(f) : discard to end of line, go to start of next line */
void Readln(FILE_T *f)
{
    int c;
    while ((c = fgetc(f->fp)) != EOF && c != '\n')
        ;
}

/* Pascal Str(value:width, result) - width 0 means minimum length */
void Str(long value, int width, char *result)
{
    if (width > 0) sprintf(result, "%*ld", width, value);
    else           sprintf(result, "%ld", value);
}

/* Pascal Delete(s, index, count) - index is 1-based */
void Delete(char *s, int index, int count)
{
    int n = (int)strlen(s);
    if (index < 1 || index > n || count <= 0) return;
    if (index - 1 + count > n) count = n - (index - 1);
    memmove(s + index - 1, s + index - 1 + count,
            (size_t)(n - (index - 1 + count) + 1));
}

void GetMem(void **p, int size)
{
    *p = malloc((size_t)size);
    if (!*p) die("메모리가 모자랍니다.");
}

void Halt(int code)
{
    NoSound();
    CloseGraph();
    exit(code);
}
