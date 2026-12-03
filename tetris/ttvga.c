/* ============================================================================
 *  ttvga.c  -  remaster (TETVGA): the CGA screen drawn by the same game code, in 256 colors
 * ----------------------------------------------------------------------------
 *  The game code is untouched.  Instead a 'color table' COL[] is kept per memory byte,
 *  and 256 colors are written in advance at the source of the graphics:
 *    - twelve background pictures (BKGR0..9, SLC, TETRIS.TTL): the versions repainted in TTVGA.DAT are
 *      written as is where the file is read (or where it is unpacked).
 *    - the eight piece cells (DS:003F..00BF): 8x8 colors drawn like gems.
 *  When the game moves those bytes (movs, lods/stos), the color table follows along (cpu.h).
 *  On output, pixels with a color table entry use that color, the rest the original CGA color.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "ttvga.h"
#include "ttvars.h"

uint8_t vga_pal[256][3];
uint32_t vga_ms;

#define NPIC 16
static int npic;
static char picname[NPIC][16];
static uint8_t *picdata[NPIC];          /* 320x200 palette indices */
static uint8_t tiles[8][64];            /* piece cells 8x8 */
static char cur_name[16];               /* last picture file opened */

/* pixels without a color table entry: the four colors of the original CGA mode 5 */
static uint8_t fallback[4];

static uint8_t nearest(int r, int g, int b)
{
    int i, best = 1 << 30, bi = 0;

    for (i = 0; i < 256; i++) {
        int dr = vga_pal[i][0] - r, dg = vga_pal[i][1] - g, db = vga_pal[i][2] - b;
        int d = dr * dr * 3 + dg * dg * 4 + db * db * 2;
        if (d < best) {
            best = d;
            bi = i;
        }
    }
    return (uint8_t)bi;
}

/* reverses pack() in tools/mkvga.py */
static void unpack(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t dn)
{
    uint32_t i = 0, o = 0;

    while (i < n && o < dn) {
        uint8_t c = src[i++];
        if (c & 0x80) {
            uint32_t run = (uint32_t)(c - 0x80) + 3;
            uint8_t v = src[i++];
            while (run-- && o < dn)
                dst[o++] = v;
        } else {
            uint32_t k = (uint32_t)c + 1;
            while (k-- && o < dn && i < n)
                dst[o++] = src[i++];
        }
    }
}

int vga_load(const char *path)
{
    FILE *f = fopen(path, "rb");
    uint8_t hdr[8];
    int i, k;

    if (!f)
        return 0;
    if (fread(hdr, 1, 8, f) != 8 || memcmp(hdr, "TTVGA1", 6)) {
        fclose(f);
        return 0;
    }
    if (fread(hdr, 1, 2, f) != 2) {
        fclose(f);
        return 0;
    }
    npic = hdr[0] | (hdr[1] << 8);
    if (npic > NPIC)
        npic = NPIC;
    if (fread(vga_pal, 1, 768, f) != 768) {
        fclose(f);
        return 0;
    }
    if (fread(tiles, 1, sizeof tiles, f) != sizeof tiles) {
        fclose(f);
        return 0;
    }
    for (i = 0; i < npic; i++) {
        uint8_t len[4], *buf;
        uint32_t n;
        if (fread(picname[i], 1, 16, f) != 16 || fread(len, 1, 4, f) != 4)
            break;
        n = (uint32_t)len[0] | ((uint32_t)len[1] << 8) | ((uint32_t)len[2] << 16) | ((uint32_t)len[3] << 24);
        buf = (uint8_t *)malloc(n);
        picdata[i] = (uint8_t *)malloc(320 * 200);
        if (!buf || !picdata[i] || fread(buf, 1, n, f) != n) {
            free(buf);
            fclose(f);
            return 0;
        }
        unpack(buf, n, picdata[i], 320 * 200);
        free(buf);
    }
    fclose(f);
    /* the four CGA colors for pixels without a color table entry */
    fallback[0] = nearest(0, 0, 0);
    fallback[1] = nearest(0, 42, 42);
    fallback[2] = nearest(42, 0, 0);
    fallback[3] = nearest(42, 42, 42);
    for (k = 0; k < 4; k++)
        if (fallback[k] == 0)
            fallback[k] = 16;               /* index 0 means 'no color' and is not used */
    return npic > 0;
}

/* ---- attaching color tables -------------------------------------------------------------- */
#define PIXCOL(c, k) (uint32_t)((uint32_t)(c) << (8 * (k)))

/* the eight piece cells (16 bytes each from DS:003F) */
void vga_reset(void)
{
    int t, y, b, k;

    for (t = 0; t < 8; t++) {
        uint32_t base = LIN(DSEG, (uint16_t)(tile_blank + 16 * t));
        for (y = 0; y < 8; y++)
            for (b = 0; b < 2; b++) {
                uint32_t c = 0;
                for (k = 0; k < 4; k++)
                    c |= PIXCOL(tiles[t][y * 8 + b * 4 + k], k);
                COL[base + y * 2 + b] = c;
            }
    }
}

static int find_pic(const char *name)
{
    int i, k;
    char up[16];

    for (k = 0; k < 15 && name[k]; k++)
        up[k] = (name[k] >= 'a' && name[k] <= 'z') ? (char)(name[k] - 32) : name[k];
    up[k] = 0;
    for (i = 0; i < npic; i++)
        if (!strcmp(picname[i], up))
            return i;
    return -1;
}

/* write one picture (16000 bytes, 80 bytes per row) as a color table at lin */
static void tag_pic(uint32_t lin, int p)
{
    const uint8_t *s;
    int y, x;

    if (p < 0 || !picdata[p])
        return;
    s = picdata[p];
    for (y = 0; y < 200; y++)
        for (x = 0; x < 80; x++) {
            const uint8_t *q = s + y * 320 + x * 4;
            COL[lin + y * 80 + x] = PIXCOL(q[0], 0) | PIXCOL(q[1], 1) | PIXCOL(q[2], 2) | PIXCOL(q[3], 3);
        }
}

void vga_file_read(const char *name, uint32_t lin, uint32_t pos, uint32_t n)
{
    int k;

    (void)lin;
    if (pos == 0) {
        for (k = 0; k < 15 && name[k]; k++)
            cur_name[k] = name[k];
        cur_name[k] = 0;
    }
    /* uncompressed pictures (BKGR0, SLC, TETRIS.TTL) go straight into the drawing buffer (DS:01F2) */
    if (n >= 16000)
        tag_pic(LIN(DSEG, screen_buf), find_pic(cur_name));
}

/* When the unpack (04B1) finishes, ES:0000 holds one background picture.
   Background music is chosen by entering and leaving one game (145F). */
static int in_game, over_pending;

void vga_enter(uint16_t fn)
{
    if (fn == 0x145F) {
        in_game = 1;
        over_pending = 0;
    }
}

void vga_leave(uint16_t fn)
{
    if (fn == 0x04B1)
        tag_pic(LIN(ES_, 0), find_pic(cur_name));
    else if (fn == 0x145F) {
        in_game = 0;
        over_pending = 1;
    }
}

/* the original's sound off flag (toggled with the S key) */
int music_muted(void)
{
    return RB(DSEG, 0x5CBC) == 1;
}

int vga_music(void)
{
    if (in_game)                        /* each game gets its own song (like the original Tetris Classic) */
        return MUS_L1 + (RB(DSEG, 0x4078) % 10);
    if (over_pending) {
        if (music_done(MUS_OVER))       /* the game-over song only once */
            over_pending = 0;
        else
            return MUS_OVER;
    }
    return MUS_TITLE;
}

/* Text (1E3C) is drawn with AND/OR, so the color table does not follow.  Called right after one row
   (2 bytes = 8 pixels) is drawn, it writes colors only for pixels that became text.  Gold/red/blue is chosen
   to match the CGA color the original used (mask DS:5CD0). */
static uint32_t text_keep[2];       /* color table at that spot before the text was drawn */

void vga_text_save(void)
{
    uint32_t a = LIN(ES_, DI);

    text_keep[0] = COL[a];
    text_keep[1] = COL[a + 1];
}

void vga_text_pix(void)
{
    uint32_t a = LIN(ES_, DI);
    uint16_t mask = RW(DS_, 0x5CD0);
    uint8_t col;
    int b, k;

    {   /* dark text on a light background, gold on a dark one - legible on any background */
        int lum = 0, n = 0, i;
        for (b = 0; b < 2; b++)
            for (k = 0; k < 4; k++) {
                uint8_t v = (uint8_t)(text_keep[b] >> (8 * k));
                if (v) {
                    lum += vga_pal[v][0] + vga_pal[v][1] + vga_pal[v][2];
                    n++;
                }
            }
        if (n && lum / n > 78)                  /* light background (63*3 = 189 is the brightest) */
            col = 16 + 17 * 12 + 2;             /* crimson, dark */
        else if (mask == 0x5555)
            col = 16 + 3 * 12 + 9;              /* ice: blue text */
        else if (mask == 0xAAAA)
            col = 16 + 8 * 12 + 9;              /* orange: amber */
        else
            col = 16 + 9 * 12 + 10;             /* gold: bright gold */
        (void)i;
    }
    for (b = 0; b < 2; b++) {
        uint8_t v = b ? AH : AL;                /* pixels just turned on (glyph shape & color mask) */
        uint32_t c = text_keep[b];              /* non-text pixels keep their previous color */
        for (k = 0; k < 4; k++) {
            int p = (v >> (6 - 2 * k)) & 3;
            if (p)
                c = (c & ~(uint32_t)(0xFFu << (8 * k))) | PIXCOL(col, k);
        }
        COL[a + b] = c;
    }
}

/* ---- screen output ---------------------------------------------------------------- */
void vga_render(uint8_t *out)
{
    int y, x, k;

    for (y = 0; y < 200; y++) {
        uint32_t base = 0xB8000 + (uint32_t)(y & 1) * 0x2000 + (uint32_t)(y >> 1) * 80;
        uint8_t *d = out + y * 320;
        for (x = 0; x < 80; x++) {
            uint8_t b = M[base + x];
            uint32_t c = COL[base + x];
            for (k = 0; k < 4; k++) {
                uint8_t v = (uint8_t)(c >> (8 * k));
                *d++ = v ? v : fallback[(b >> (6 - 2 * k)) & 3];
            }
        }
    }
}
