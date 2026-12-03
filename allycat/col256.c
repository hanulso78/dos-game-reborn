/* ============================================================================
 *  col256.c  -  Enhanced 256 colors: reading ALLEY256.SPR and composing the screen (shared by DOS/PC)
 * ----------------------------------------------------------------------------
 *  ALLEY256.SPR (made by tools/mkspr256.py)
 *      0..7      "ALLEY256"
 *      8..775    palette 256 colors x RGB (0..63).  Newly painted colors from 16 on
 *      776..823  16 colors x RGB replacing the CGA 16 colors (used for pixels left in original CGA colors)
 *      824..     color index for each data segment pixel (DS_IMAGE_SIZE x 4 bytes)
 *
 *  Screen compose: a vram_col color index of 0..3 is one of the four colors of the current CGA palette
 *  (port 3D9h) -> those colors are put in VGA 0..3.  16 and above stay as they are.
 * ========================================================================== */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "allycat.h"
#include "col256.h"

extern uint8_t ds_col[0x10000 * 4];
extern uint8_t vram_col[VRAM_SIZE * 4];

uint8_t pal256[256][3];
uint8_t cga_remaster[16][3] = {
    {0x00, 0x00, 0x00}, {0x00, 0x00, 0x2A}, {0x00, 0x2A, 0x00}, {0x00, 0x2A, 0x2A},
    {0x2A, 0x00, 0x00}, {0x2A, 0x00, 0x2A}, {0x2A, 0x15, 0x00}, {0x2A, 0x2A, 0x2A},
    {0x15, 0x15, 0x15}, {0x15, 0x15, 0x3F}, {0x15, 0x3F, 0x15}, {0x15, 0x3F, 0x3F},
    {0x3F, 0x15, 0x15}, {0x3F, 0x15, 0x3F}, {0x3F, 0x3F, 0x15}, {0x3F, 0x3F, 0x3F},
};

/* Original CGA colors as is (when the file is missing) */
static void logical_colors(void)
{
    unsigned o;

    for (o = 0; o < 0x10000; o++) {
        uint8_t v = ds[o], *c = ds_col + o * 4;
        c[0] = v >> 6;
        c[1] = (v >> 4) & 3;
        c[2] = (v >> 2) & 3;
        c[3] = v & 3;
    }
    memset(vram_col, 0, sizeof vram_col);
}

tween_t tweens[MAX_TWEENS];
int tween_count;

const tween_t *tween_find(uint16_t from, uint16_t to)
{
    int i;
    for (i = 0; i < tween_count; i++)
        if (tweens[i].from == from && tweens[i].to == to)
            return &tweens[i];
    return NULL;
}

int col256_load(const char *fn)
{
    off_table_init();
    FILE *f = fopen(fn, "rb");
    char magic[8];
    int ok = 0;

    logical_colors();
    if (!f)
        return 0;
    if (fread(magic, 1, 8, f) == 8 && !memcmp(magic, "ALLEY256", 8) &&
        fread(pal256, 1, sizeof pal256, f) == sizeof pal256 &&
        fread(cga_remaster, 1, sizeof cga_remaster, f) == sizeof cga_remaster &&
        fread(ds_col, 1, DS_IMAGE_SIZE * 4, f) == DS_IMAGE_SIZE * 4)
        ok = 1;
    /* extension: in-between frame sprites "TWEN" (tools/tweens.py) */
    if (ok && fread(magic, 1, 4, f) == 4 && !memcmp(magic, "TWEN", 4)) {
        uint8_t n[2], hd[6];
        int i, cnt;
        if (fread(n, 1, 2, f) == 2) {
            cnt = n[0] | n[1] << 8;
            for (i = 0; i < cnt && tween_count < MAX_TWEENS; i++) {
                tween_t *t = &tweens[tween_count];
                if (fread(hd, 1, 6, f) != 6)
                    break;
                t->from = (uint16_t)(hd[0] | hd[1] << 8);
                t->to = (uint16_t)(hd[2] | hd[3] << 8);
                t->w = hd[4];
                t->h = hd[5];
                t->pix = malloc((size_t)t->w * t->h);
                if (!t->pix || fread(t->pix, 1, (size_t)t->w * t->h, f) != (size_t)t->w * t->h)
                    break;
                tween_count++;
            }
        }
    }
    fclose(f);
    if (!ok)
        logical_colors();
    return ok;
}

/* The four colors of the current CGA palette -> palette 0..3 */
void col256_update_cga(void)
{
    uint8_t sel = cga_color_select;
    int hi = (sel & 0x10) ? 8 : 0, c[4], i;

    c[0] = sel & 0x0F;
    c[1] = ((sel & 0x20) ? 3 : 2) + hi;
    c[2] = ((sel & 0x20) ? 5 : 4) + hi;
    c[3] = ((sel & 0x20) ? 7 : 6) + hi;
    for (i = 0; i < 4; i++)
        memcpy(pal256[i], cga_remaster[c[i]], 3);
}

/* ---------------------------------------------------------------------------
 *  Pixels left in original CGA colors (0..3) are painted with the color theme of the visible room (theme_room).
 *  The theme is palette 16 + room*16 + band*4 + color (band = screen height split in four).
 *  While flashing by changing the background color (low 4 bits of port 3D9h nonzero), color 0
 *  stays the CGA color.
 * ------------------------------------------------------------------------- */
int theme_room;
short col256_lx[200], col256_rx[200];   /* line spans painted last */

static const signed char bayer[4][4] = {
    { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 }
};

/* ---------------------------------------------------------------------------
 *  Theme color table: for each line (y) and phase (x&3), which palette index to paint original CGA colors 0..3 with.
 *  Drawing (gfx.c) writes this index straight into the color plane, so composing the screen only copies.
 * ------------------------------------------------------------------------- */
uint8_t theme_tab[200][16];

static void theme_build(void)
{
    uint8_t map[4][4];
    int band, v, y, k, yy;

    for (band = 0; band < 4; band++)
        for (v = 0; v < 4; v++)
            map[band][v] = (uint8_t)(16 + ((theme_room & 7) << 4) + (band << 2) + v);
    if (cga_color_select & 0x0F)
        for (band = 0; band < 4; band++)
            map[band][0] = 0;           /* while flashing the background color, keep the CGA color */
    for (y = 0; y < 200; y++)
        for (k = 0; k < 4; k++) {
            /* band boundaries are blended over 16 lines with a 4x4 ordered dither */
            yy = y + bayer[y & 3][k] - 8;
            band = yy < 0 ? 0 : yy >= 150 ? 3 : yy / 50;
            for (v = 0; v < 4; v++)
                theme_tab[y][k * 4 + v] = map[band][v];
        }
}

/* The room (color theme) or background color changed: recompute the theme colors already painted on screen.
   Colors from sprites (144 and above) are left as they are. */
void col256_theme_refresh(void)
{
    unsigned o;

    theme_build();
    for (o = 0; o < VRAM_SIZE; o++) {
        uint8_t *c = vram_col + o * 4, b = vram[o];
        int y = off_row[o & 0x1FFF] + ((o & 0x2000) ? 1 : 0), k;

        if (y >= 200)
            continue;
        for (k = 0; k < 4; k++)
            if (c[k] < COL_SPRITE)
                c[k] = theme_tab[y][k * 4 + ((b >> (6 - 2 * k)) & 3)];
    }
    vram_dirty_all();
}

void col256_compose(uint8_t *frame)
{
    extern double actor_clock;
    void actor_compose(uint8_t *frame, double now);

    static uint8_t *last_frame;
    static int last_theme = -1, last_sel = -1;
    int y, x0, x1;

    /* areas to repaint: line spans changed by the game + where actors were/will be */
    actor_prepare(actor_clock);
    if (theme_room != last_theme || (int)cga_color_select != last_sel) {
        last_theme = theme_room;
        last_sel = cga_color_select;
        col256_theme_refresh();
    }
    if (frame != last_frame) {
        last_frame = frame;
        vram_dirty_all();
    }
    for (y = 0; y < 200; y++) {
        x0 = dirty_lx[y];
        x1 = dirty_rx[y];
        col256_lx[y] = (short)x0;
        col256_rx[y] = (short)x1;
        if (x1 >= x0)
            memcpy(frame + y * 320 + x0,
                   vram_col + (((y >> 1) * 80 + ((y & 1) ? 0x2000 : 0)) * 4) + x0,
                   (size_t)(x1 - x0 + 1));
    }
    vram_dirty_clear();
    actor_compose(frame, actor_clock);         /* cat and bulldog (actor.c) */
}

/* Closest color in the palette (0..63 components, excluding theme colors 0..15) */
uint8_t col256_nearest(int r, int g, int b)
{
    int i, best = COL_SPRITE, bd = 1 << 30;

    for (i = COL_SPRITE; i < 256; i++) {
        int d = (pal256[i][0] - r) * (pal256[i][0] - r) + (pal256[i][1] - g) * (pal256[i][1] - g) +
                (pal256[i][2] - b) * (pal256[i][2] - b);
        if (d < bd) {
            bd = d;
            best = i;
        }
    }
    return (uint8_t)best;
}
