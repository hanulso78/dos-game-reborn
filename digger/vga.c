/* vga.c - remaster 256-color screen
 *
 * The game still draws into CGA memory (cga[]) exactly like the original (bullets read the screen to detect dirt).
 * Here a separate 256-color screen is built:
 *   background layer bg[] - what the original stamps onto the background (dirt pattern, dug tunnels, emeralds, lives, text, title)
 *                  is stamped as 256-color images in the same order.  bgk[] holds the kind per dot
 *                  (0 empty, 1 dirt, 2 tunnel, 3 image, 4 dirt at tunnel edge).
 *   sprites     - each time the screen is shown, the original sprite table (enabled, position, image) is read
 *                  and drawn over the background in drawing order table order.
 */
#include <string.h>
#include "dig.h"
#include "vga.h"

static u8 bg[64000];
static u8 bgk[64000];
static int curdirt;
static u8 rimlut[64];
int vga_paldirty = 1;

enum { K_EMPTY, K_DIRT, K_TUNNEL, K_ART, K_RIM };

/* ---- original image address -> remaster image ------------------------------------------- */
static const struct vgasprite *findspr(u16 img)
{
    const struct vgamap *m;
    for (m = vga_imgmap; m->spr >= 0; m++)
        if (m->img == img)
            return &vga_sprites[m->spr];
    return 0;
}

static void setdirt(int k)
{
    int i, j;
    const u8 *p = vga_dirt[k].pal;
    if (k == curdirt && !vga_paldirty)
        return;
    curdirt = k;
    /* edge shadow: color closest to 55% brightness */
    for (i = 0; i < 64; i++) {
        int r = p[i * 3] * 55 / 100, g = p[i * 3 + 1] * 55 / 100, b = p[i * 3 + 2] * 55 / 100;
        int best = 1 << 30, bi = i;
        for (j = 0; j < 64; j++) {
            int dr = p[j * 3] - r, dg = p[j * 3 + 1] - g, db = p[j * 3 + 2] - b;
            int d = dr * dr + dg * dg + db * db;
            if (d < best) {
                best = d;
                bi = j;
            }
        }
        rimlut[i] = bi;
    }
    vga_paldirty = 1;
}

void vga_init(void)
{
    memset(bg, 0, sizeof bg);
    memset(bgk, 0, sizeof bgk);
    curdirt = -1;
    setdirt(0);
}

/* ---- background ------------------------------------------------------------------ */
static const u8 *base;                  /* backdrop restored when erasing text (title picture, black if none) */

void vga_cls(int c)
{
    (void)c;
    base = 0;
    memset(bg, 0, sizeof bg);
    memset(bgk, K_EMPTY, sizeof bgk);
}

void vga_titlepic(void)
{
    base = vga_title;
    memcpy(bg, vga_title, 64000);
    memset(bgk, K_EMPTY, sizeof bgk);
}

static u8 basecol(int x, int y)
{
    return base && (unsigned)x < 320 && (unsigned)y < 200 ? base[y * 320 + x] : 0;
}

static void put(int x, int y, u8 c, u8 k)
{
    if ((unsigned)x < 320 && (unsigned)y < 200) {
        bg[y * 320 + x] = c;
        bgk[y * 320 + x] = k;
    }
}

/* tunnel edge: darken dirt dots touching a tunnel */
static void rim(int x0, int y0, int x1, int y1)
{
    int x, y;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 319) x1 = 319;
    if (y1 > 199) y1 = 199;
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++) {
            int i = y * 320 + x;
            if (bgk[i] != K_DIRT)
                continue;
            if ((x > 0 && bgk[i - 1] == K_TUNNEL) || (x < 319 && bgk[i + 1] == K_TUNNEL) ||
                (y > 0 && bgk[i - 320] == K_TUNNEL) || (y < 199 && bgk[i + 320] == K_TUNNEL)) {
                if (bg[i] >= DIRT_BASE)
                    bg[i] = DIRT_BASE + rimlut[bg[i] - DIRT_BASE];
                bgk[i] = K_RIM;
            }
        }
}

/* "changing dots" in the original mask image (mask bits 00) */
static int maskbits(u16 mask, int wb, int x, int y)
{
    return (DB(mask + y * wb + (x >> 2)) >> (6 - 2 * (x & 3))) & 3;
}

static int imgbits(u16 img, int wb, int x, int y)
{
    return (DB(img + y * wb + (x >> 2)) >> (6 - 2 * (x & 3))) & 3;
}

static const u8 cga16idx[4] = { 0, 2, 4, 6 };

void vga_stamp(i16 x, i16 y, u16 img, u16 mask, i16 w, i16 h)
{
    int i, j, W = w * 4;
    const struct vgasprite *s;
    x &= ~3;
    /* dirt pattern (drawbackg) */
    if (img >= 0x28da && img <= 0x2a00 && (img - 0x28da) % 0x2a == 0) {
        int k = (img - 0x28da) / 0x2a;
        const u8 *t = vga_dirt[k].tile;
        setdirt(k);
        for (j = 0; j < h; j++)
            for (i = 0; i < W; i++) {
                int xx = x + i, yy = y + j;
                if ((unsigned)xx < 320 && (unsigned)yy < 200)
                    put(xx, yy, DIRT_BASE + t[(yy % DIRT_H) * DIRT_W + xx % DIRT_W], K_DIRT);
            }
        return;
    }
    switch (img) {
    case 0x2706: case 0x2750: case 0x279a: case 0x27e4: case 0x282e: case 0x2890:
        /* digging: dots with mask 00 become tunnel */
        for (j = 0; j < h; j++)
            for (i = 0; i < W; i++)
                if (maskbits(mask, w, i, j) == 0)
                    put(x + i, y + j, DIRT_BASE + vga_dirt[curdirt].tunnel, K_TUNNEL);
        rim(x - 1, y - 1, x + W, y + h);
        return;
    case 0x175e:
        /* emerald eaten: the emerald shape (both original and remaster) becomes tunnel */
        s = findspr(0x16e4);
        for (j = 0; j < h; j++)
            for (i = 0; i < W; i++)
                if (maskbits(mask, w, i, j) == 0 || (s && j < s->h && i < s->w && s->px[j * s->w + i]))
                    put(x + i, y + j, DIRT_BASE + vga_dirt[curdirt].tunnel, K_TUNNEL);
        rim(x - 1, y - 1, x + W, y + h);
        return;
    case 0x1874:
        /* empty life slot */
        for (j = 0; j < h; j++)
            for (i = 0; i < W; i++)
                put(x + i, y + j, 0, K_EMPTY);
        return;
    case 0x17b0: case 0x1812:
        s = findspr(img);
        for (j = 0; j < h; j++)
            for (i = 0; i < W; i++) {
                u8 c = s ? s->px[j * s->w + i] : 0;
                put(x + i, y + j, c, c ? K_ART : K_EMPTY);
            }
        return;
    }
    s = findspr(img);
    if (s) {
        /* emeralds etc.: image dots only */
        for (j = 0; j < s->h; j++)
            for (i = 0; i < s->w; i++)
                if (s->px[j * s->w + i])
                    put(x + i, y + j, s->px[j * s->w + i], K_ART);
        return;
    }
    /* unknown image: original colors as-is */
    for (j = 0; j < h; j++)
        for (i = 0; i < W; i++)
            if (maskbits(mask, w, i, j) != 3 || imgbits(img, w, i, j))
                put(x + i, y + j, cga16idx[imgbits(img, w, i, j)], K_ART);
}

/* one character (the original covers the whole cell with image & color) */
static void glyph(int x, int y, int gi, int col)
{
    int i, j;
    for (j = 0; j < 13; j++)
        for (i = 0; i < 12; i++) {
            int v = gi >= 0 ? vga_font[gi][j * 12 + i] : 0;
            if (v && col)
                put(x + i, y + j, 176 + (col - 1) * 5 + v - 1, K_ART);
            else
                put(x + i, y + j, basecol(x + i, y + j), K_EMPTY);
        }
}

void vga_glyph(i16 x, i16 y, u16 img, int col)
{
    int gi = -1;
    if (img >= 0x6b6 && (img - 0x6b6) % 0x27 == 0 && (img - 0x6b6) / 0x27 < 39)
        gi = (img - 0x6b6) / 0x27;
    glyph(x & ~3, y, gi, col & 3);
}

void vga_leveltext(int level)
{
    char buf[12];
    int i, n;
    if (level < 0)
        return;
    n = level + 1;
    buf[0] = 'L'; buf[1] = 'E'; buf[2] = 'V'; buf[3] = 'E'; buf[4] = 'L';
    i = 5;
    if (n >= 10)
        buf[i++] = '0' + (n / 10) % 10;
    buf[i++] = '0' + n % 10;
    buf[i] = 0;
    for (i = 0; buf[i]; i++) {
        const char *p = strchr(vga_fontchars, buf[i]);
        glyph(236 + i * 12 - (n >= 10 ? 12 : 0), 0, p ? (int)(p - vga_fontchars) : -1, 3);
    }
}

/* ---- compositing ------------------------------------------------------------------ */
void vga_compose(u8 *out)
{
    int c, n;
    u16 order = g_sprorder;
    memcpy(out, bg, 64000);
    for (c = 0; c < 16; c++) {
        const struct vgasprite *s;
        int x, y, i, j;
        n = DW(order + 2 * c);
        if (n < 0 || n > 15 || S_EN(n) != -1)
            continue;
        s = findspr(S_IMG(n));
        if (!s)
            continue;
        x = S_X(n);
        y = S_Y(n);
        for (j = 0; j < s->h; j++) {
            int yy = y + j;
            if ((unsigned)yy >= 200)
                continue;
            for (i = 0; i < s->w; i++) {
                int xx = x + i;
                u8 p = s->px[j * s->w + i];
                if (p && (unsigned)xx < 320)
                    out[yy * 320 + xx] = p;
            }
        }
    }
}

/* palette: base + this level's dirt.  The background/bright bits of the CGA color select are used for the bonus flash */
void vga_palette(u8 *pal, u8 colsel)
{
    int i;
    memcpy(pal, vga_basepal, 768);
    memcpy(pal + DIRT_BASE * 3, vga_dirt[curdirt < 0 ? 0 : curdirt].pal, 192);
    if (DW(0x4012) && (colsel & 0x10)) {           /* bonus: bright and warm */
        for (i = 16 * 3; i < 768; i++) {
            int v = pal[i] + (63 - pal[i]) / 4;
            pal[i] = v > 63 ? 63 : v;
        }
    }
    if (colsel & 0x0f) {                            /* the loader's background flash (blue) */
        static const u8 cga16[16][3] = {
            { 0, 0, 0 }, { 0, 0, 42 }, { 0, 42, 0 }, { 0, 42, 42 }, { 42, 0, 0 }, { 42, 0, 42 }, { 42, 21, 0 }, { 42, 42, 42 },
            { 21, 21, 21 }, { 21, 21, 63 }, { 21, 63, 21 }, { 21, 63, 63 }, { 63, 21, 21 }, { 63, 21, 63 }, { 63, 63, 21 }, { 63, 63, 63 }
        };
        int t = DIRT_BASE + vga_dirt[curdirt < 0 ? 0 : curdirt].tunnel;
        memcpy(pal, cga16[colsel & 15], 3);
        pal[t * 3] = cga16[colsel & 15][0] / 2;
        pal[t * 3 + 1] = cga16[colsel & 15][1] / 2;
        pal[t * 3 + 2] = cga16[colsel & 15][2] / 2;
    }
}

/* ---- loader editor level (remaster only) --------------------------------------------
 * The original editor draws dirt pattern/tunnels/bags/emeralds on CGA.  The tunnel shape is taken from those CGA dots
 * (black = tunnel); dirt uses the game's 256-color dirt pattern, bags and emeralds the game images.
 * While the cursor cross is on, the previously seen shape is used and the cursor is drawn separately. */
#include "ld.h"
#define EV_X0 0
#define EV_Y0 12
#define EV_X1 307
#define EV_Y1 199
static u8 evcls[200][320];              /* 0 dirt, 1 tunnel */

void vga_ldview(u8 *out)
{
    int x, y, k = ld_ev.lev - 1, cx, cy;
    const u8 *t;
    const struct vgasprite *bag = findspr(0x18d6), *em = findspr(0x16e4);
    u8 tun;
    if ((unsigned)k > 7)
        return;
    setdirt(k);
    t = vga_dirt[k].tile;
    tun = DIRT_BASE + vga_dirt[k].tunnel;
    if (!ld_ev.curs)
        for (y = EV_Y0; y <= EV_Y1; y++)
            for (x = EV_X0; x <= EV_X1; x++) {
                int c = (cga[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)] >> (6 - 2 * (x & 3))) & 3;
                evcls[y][x] = c == 0;
            }
    for (y = EV_Y0; y <= EV_Y1; y++)
        for (x = EV_X0; x <= EV_X1; x++) {
            int c = 0, isdirt;
            cx = (x - 4) / 20;
            cy = (y - 16) / 18;
            if (x >= 4 && y >= 16 && cx < 15 && cy < 10) {
                u8 ch = ld_ev.pic[2 + (ld_ev.lev - 1) * 150 + cy * 15 + cx];
                if (ch == 'B' || ch == 'C')
                    c = 1;
            }
            isdirt = c || !evcls[y][x];
            if (isdirt) {
                u8 d = t[(y % DIRT_H) * DIRT_W + x % DIRT_W];
                int rimmed = (x > EV_X0 && evcls[y][x - 1]) || (x < EV_X1 && evcls[y][x + 1]) ||
                             (y > EV_Y0 && evcls[y - 1][x]) || (y < EV_Y1 && evcls[y + 1][x]);
                out[y * 320 + x] = DIRT_BASE + (rimmed && !c ? rimlut[d] : d);
            } else
                out[y * 320 + x] = tun;
        }
    for (cy = 0; cy < 10; cy++)
        for (cx = 0; cx < 15; cx++) {
            u8 ch = ld_ev.pic[2 + (ld_ev.lev - 1) * 150 + cy * 15 + cx];
            const struct vgasprite *s = ch == 'B' ? bag : ch == 'C' ? em : 0;
            int x0 = cx * 20 + 4 + 2, y0 = cy * 18 + 16 + (ch == 'C' ? 4 : 2), i, j;
            if (!s)
                continue;
            for (j = 0; j < s->h; j++)
                for (i = 0; i < s->w; i++)
                    if (s->px[j * s->w + i])
                        out[(y0 + j) * 320 + x0 + i] = s->px[j * s->w + i];
        }
    if (ld_ev.curs) {                   /* cursor: white cross */
        int x0 = ld_ev.cx * 20 + 4, y0 = ld_ev.cy * 18 + 16, i;
        for (i = 2; i <= 16; i++)
            out[(y0 + 9) * 320 + x0 + i] = 15;
        for (i = 2; i <= 15; i++)
            out[(y0 + i) * 320 + x0 + 9] = 15;
    }
}
