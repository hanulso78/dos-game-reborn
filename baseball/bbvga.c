/* ============================================================================
 *  bbvga.c  -  256-color remaster: recolors the 4-color CGA screen per pixel by 'what drew it'
 * ----------------------------------------------------------------------------
 *  The translated code draws CGA values (0..3) exactly like the original.  Here a shadow layer sits beside it:
 *  16 bits per CGA pixel = 256-color index(8) | CGA value when that color was painted(2) | valid(1).
 *  The shadow layer covers the CGA screen (B800) and BALL's data segment (10000-2FFFF: background copy DS:0000,
 *  compose buffer DS:4000, scoreboard picture DS:8190 ...).
 *
 *    - bytes moved by movs: the shadow is moved from the source too (background restore, compose -> screen)
 *    - while unpacking a background (114e:4812 large window, 47b1 small window): from that background's 256-color picture
 *    - sprite drawing (114e:4331): on entry the shape's 256-color picture is painted straight into the target buffer
 *      shadow, and the shadow is left alone while the original writes the CGA bytes.
 *      The caller tells the side: 5f3c/5f95/5ce7 = fielding, 5fee/6047/5c8e = batting, [a0a4] tells which team -> uniform color.
 *    - any other write: keep the shadow and only invalidate via the tag (clear routines are neutralized by hooks: CTX_CLEAR)
 *  On display: if the tag's CGA value equals the current CGA value, the picture color; otherwise a per-scene/region fallback color.
 *  -> whatever is missed, the screen layout always matches the original.
 *
 *  BBVGA.DAT (tools/mkvga.py): palette, scenes (fallback color maps), background pictures, sprite pictures, fixed pictures.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"
#include "plat.h"
#include "bbvga.h"

int bbvga_on;
#ifdef BBVDBG
extern uint32_t bb_lastat;
#endif
uint32_t vga_src;
uint8_t bbvga_hit[64000];
unsigned long bbvga_nmiss;

#define SH_VALID 0x400
static uint16_t shT[TRK_N * 4];         /* TRK_LO.. (cpu.h) */
static uint16_t shC[0x4000 * 4];        /* B8000-BBFFF */
static uint8_t fb[64000];               /* composed screen */
static uint8_t rowdirty[200];           /* rows to copy to dst */
static int recompose = 1;               /* recompose the whole screen */

/* ---- BBVGA.DAT ---- */
#define MAXPAL 8
#define MAXSCENE 16
static uint8_t pal[MAXPAL][768];
static int npal;
typedef struct {
    uint8_t pal;
    uint8_t reg[25][40];        /* region number per 8x8 cell */
    uint8_t col[16][4];         /* region x CGA value -> fallback color */
} scene_t;
static scene_t scenes[MAXSCENE];
static int nscene;
typedef struct {
    uint8_t kind, field;
    uint16_t id, x0, y0, w, h;
    const uint8_t *px;
} bgart_t;
static bgart_t *bgs;
static int nbg;
typedef struct {
    uint16_t id;
    uint8_t w, h, kid;          /* kid: 0..15 for a kid's head (body skin uses this kid), otherwise FF */
    const uint8_t *px;
} sprart_t;
static sprart_t *sprs;
static int nspr;
typedef struct {
    uint8_t game, layout;       /* layout 0 = bpr bytes per row consecutively, 1 = two CGA banks */
    uint32_t lin;
    uint16_t bpr, rows;
    const uint8_t *px;          /* (bpr*4) x rows */
} statart_t;
static statart_t *stats;
static int nstat;
static uint8_t teamlut[2][16];  /* sprite picture F0..FF (uniform region) -> team color (0 away, 1 home) */
static uint8_t skinlut[16][4];  /* F6..F9 (skin) -> per-kid skin color */
static int last_kid;            /* kid of the last head drawn (the body is drawn after the head) */
static uint8_t *dat;

static int cur_scene;
static const scene_t *curS = &scenes[0];
static uint32_t palgen = 1;
static int shown_scene = -1;

/* current painting context */
enum { CTX_NONE, CTX_BG, CTX_SKIP, CTX_CLEAR, CTX_TEXT };
static int ctx;
static const bgart_t *ctx_bg;
static uint32_t ctx_base;

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

int bbvga_load(const char *path)
{
    FILE *f = fopen(path, "rb");
    long n;
    const uint8_t *p;
    int i;
    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    dat = malloc((size_t)n);
    if (!dat || fread(dat, 1, (size_t)n, f) != (size_t)n) {
        fclose(f);
        return 0;
    }
    fclose(f);
    if (memcmp(dat, "BBV1", 4))
        return 0;
    p = dat + 4;
    npal = rd16(p); p += 2;
    for (i = 0; i < npal && i < MAXPAL; i++, p += 768)
        memcpy(pal[i], p, 768);
    nscene = rd16(p); p += 2;
    for (i = 0; i < nscene && i < MAXSCENE; i++) {
        scenes[i].pal = *p++;
        memcpy(scenes[i].reg, p, 1000); p += 1000;
        memcpy(scenes[i].col, p, 64); p += 64;
    }
    nbg = rd16(p); p += 2;
    bgs = calloc((size_t)nbg + 1, sizeof *bgs);
    for (i = 0; i < nbg; i++) {
        bgs[i].kind = p[0];
        bgs[i].field = p[1];
        bgs[i].id = rd16(p + 2);
        bgs[i].x0 = rd16(p + 4);
        bgs[i].y0 = rd16(p + 6);
        bgs[i].w = rd16(p + 8);
        bgs[i].h = rd16(p + 10);
        bgs[i].px = p + 12;
        p += 12 + bgs[i].w * bgs[i].h;
    }
    nspr = rd16(p); p += 2;
    sprs = calloc((size_t)nspr + 1, sizeof *sprs);
    for (i = 0; i < nspr; i++) {
        sprs[i].id = rd16(p);
        sprs[i].w = p[2];
        sprs[i].h = p[3];
        sprs[i].kid = p[4];
        sprs[i].px = p + 5;
        p += 5 + sprs[i].w * sprs[i].h;
    }
    nstat = rd16(p); p += 2;
    stats = calloc((size_t)nstat + 1, sizeof *stats);
    for (i = 0; i < nstat; i++) {
        stats[i].game = p[0];
        stats[i].layout = p[1];
        stats[i].lin = rd32(p + 2);
        stats[i].bpr = rd16(p + 6);
        stats[i].rows = rd16(p + 8);
        stats[i].px = p + 10;
        p += 10 + stats[i].bpr * 4 * stats[i].rows;
    }
    memcpy(teamlut, p, 32);
    memcpy(skinlut, p + 32, 64);
    bbvga_on = 1;
    return 1;
}

const uint8_t *bbvga_palette(void)
{
    return pal[scenes[cur_scene].pal];
}

uint32_t bbvga_palgen(void)
{
    return palgen;
}

/* linear address -> the 4 shadow pixels of that byte (data segment side is BALL only: SELECT has code/face data there) */
static inline uint16_t *shp(uint32_t a)
{
    if (a - TRK_LO < TRK_N && bb_game == BB_BALL)
        return shT + (a - TRK_LO) * 4;
    if (a - 0xB8000u < 0x4000u)
        return shC + (a - 0xB8000u) * 4;
    return 0;
}

static void paint_static(int game)
{
    int i;
    for (i = 0; i < nstat; i++) {
        const statart_t *s = &stats[i];
        int y, x;
        if (s->game != game)
            continue;
        for (y = 0; y < s->rows; y++)
            for (x = 0; x < s->bpr * 4; x++) {
                uint32_t o = s->layout ? (uint32_t)((y & 1) * 0x2000 + (y >> 1) * s->bpr + (x >> 2))
                                       : (uint32_t)(y * s->bpr + (x >> 2));
                uint16_t *e = shp(s->lin + o);
                uint8_t b = M[s->lin + o];
                if (e)
                    e[x & 3] = (uint16_t)(s->px[y * s->bpr * 4 + x] | (((b >> (6 - 2 * (x & 3))) & 3) << 8) | SH_VALID);
            }
    }
}

void bbvga_game(int game)
{
    memset(shT, 0, sizeof shT);
    memset(shC, 0, sizeof shC);
    ctx = CTX_NONE;
    vga_src = 0;
    paint_static(game);
    recompose = 1;
}

void bbvga_mode(int mode)
{
    (void)mode;
    memset(shC, 0, sizeof shC);         /* mode change = screen cleared */
    recompose = 1;
}

/* BIOS text: background is transparent (picture behind stays), only glyph pixels get the fallback (text) color.
   Background pixels become black(0) in CGA, so only the shadow tag is set to 0 to keep their color.
   XOR text (attribute 80h) leaves background pixels alone, so the shadow is left as is too */
static int text_saved_ctx = -1, text_xor;
void bbvga_text(int attr)
{
    if (attr >= 0) {
        text_saved_ctx = ctx;
        text_xor = (attr & 0x80) != 0;
        ctx = CTX_TEXT;
    } else if (text_saved_ctx >= 0) {
        ctx = text_saved_ctx;
        text_saved_ctx = -1;
    }
}

static int pick_scene(void)
{
    if (bb_game == BB_BALL)
        return (bb_cga_color & 0x20) ? 1 : 0;
    return nscene > 2 ? 2 : 0;
}

/* ---- one screen byte -> 4 composed pixels (immediately on write) ---- */
static inline void pix4(uint32_t o)
{
    unsigned y = (unsigned)((o & 0x1FFF) / 80) * 2 + (o >= 0x2000), xb = (unsigned)((o & 0x1FFF) % 80), k;
    uint8_t b = M[0xB8000 + o], *d, *hit;
    const uint16_t *e = shC + o * 4;
    const uint8_t *fc;
    if (y >= 200)
        return;
    d = fb + y * 320 + xb * 4;
    hit = bbvga_hit + y * 320 + xb * 4;
    fc = curS->col[curS->reg[y >> 3][xb >> 1]];
    for (k = 0; k < 4; k++) {
        unsigned v = (b >> (6 - 2 * k)) & 3;
        if ((e[k] & 0x700) == (SH_VALID | (v << 8))) {
            d[k] = (uint8_t)e[k];
            hit[k] = 1;
        } else {
            d[k] = fc[v];
            hit[k] = 0;
        }
    }
    rowdirty[y] = 1;
}

/* ---- write interception ---- */
static inline void trk_shadow(uint32_t a, uint8_t v, uint8_t old)
{
    uint16_t *e = shp(a);
    int k;
    if (vga_src) {
        uint16_t *s = shp(vga_src);
        vga_src++;              /* movsw is two bytes: the next byte comes from the next source address */
        if (s) {
            memcpy(e, s, 8);
            return;
        }
    }
    if (ctx == CTX_SKIP)
        return;
    if (ctx == CTX_CLEAR) {
        memset(e, 0, 8);
        return;
    }
    if (ctx == CTX_TEXT) {
        if (!text_xor)
            for (k = 0; k < 4; k++) {
                if ((v >> (6 - 2 * k)) & 3)
                    e[k] = 0;                                          /* glyph pixel: always text color */
                else if (e[k] & SH_VALID)
                    e[k] = (uint16_t)((e[k] & 0xFF) | SH_VALID);      /* background: keep color, tag only 0 */
            }
        return;
    }
    if (ctx == CTX_BG && ctx_bg) {
        uint32_t o = (a - (a - 0xB8000u < 0x4000u ? 0xB8000u : ctx_base)) & 0x3FFF;   /* buffer or screen, CGA layout */
        int bank = o >= 0x2000, r = (int)((o & 0x1FFF) / 80), xb = (int)((o & 0x1FFF) % 80);
        int y = r * 2 + bank - ctx_bg->y0;
        for (k = 0; k < 4; k++) {
            int x = xb * 4 + k - ctx_bg->x0;
            uint8_t pv = (uint8_t)((v >> (6 - 2 * k)) & 3);
            if (x >= 0 && x < ctx_bg->w && y >= 0 && y < ctx_bg->h)
                e[k] = (uint16_t)(ctx_bg->px[y * ctx_bg->w + x] | (pv << 8) | SH_VALID);
            else if (pv != ((old >> (6 - 2 * k)) & 3))
                e[k] = 0;
        }
        return;
    }
    /* any other write: leave the shadow alone.  Changed pixels fail the tag check and get the fallback color,
       and when they revert (blinking, erase then redraw) the picture shows again */
    (void)old;
}

void trk_wb(uint32_t a, uint8_t v)
{
    uint8_t old = M[a];
    M[a] = v;
    if (!bbvga_on || !shp(a))
        return;
#ifdef BBVDBG
    {
        static uint32_t watch = 1;
        if (watch == 1)
            watch = getenv("BBWATCH") ? (uint32_t)strtoul(getenv("BBWATCH"), 0, 16) : 0;
        if (a == watch)
            fprintf(stderr, "w %05X old %02X v %02X ctx %d src %05X tick %lu at %05X\n", (unsigned)a, old, v, ctx,
                    (unsigned)vga_src, (unsigned long)bb_ticks, (unsigned)bb_lastat);
    }
#endif
    trk_shadow(a, v, old);
    if (a - 0xB8000u < 0x4000u)
        pix4(a - 0xB8000u);
}

/* ---- sprites (114e:4331) ---- */
static const sprart_t *find_spr(uint16_t id)
{
    int lo = 0, hi = nspr - 1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (sprs[m].id == id)
            return &sprs[m];
        if (sprs[m].id < id)
            lo = m + 1;
        else
            hi = m - 1;
    }
    return 0;
}

static void ball_sprite(void)
{
    uint32_t cs = LIN(SEG(0x114E), 0);
    uint16_t shseg = (uint16_t)(M[cs + 6] | M[cs + 7] << 8);
    uint16_t dseg = (uint16_t)(M[cs + 0x69C9] | M[cs + 0x69CA] << 8);
    uint16_t doff = (uint16_t)(M[cs + 0x69CB] | M[cs + 0x69CC] << 8);
    int y0 = M[cs + 0xA] | M[cs + 0xB] << 8, x0 = M[cs + 0xC] | M[cs + 0xD] << 8;
    int w = M[cs + 0xE], h = M[cs + 0xF], bw = w >> 2, sx, sy;
    uint16_t ret = (uint16_t)(M[LIN(SS_, SP)] | M[LIN(SS_, (uint16_t)(SP + 1))] << 8);
    /* caller gives batting(0)/fielding(1); [a0a4] = 2 means away (first-row team) bats -> real team (0 = away, 1 = home) */
    /* right window: 5C8E = batter seen from above (batting), 5CE7 = pitcher on the mound (fielding) */
    int field = (ret == 0x5F3C || ret == 0x5F95 || ret == 0x5CE7) ? 1 : 0;
    int side = ((M[LIN(SEG(0x20), 0xA0A4)] >> 1) & 1) ^ field ^ 1;
    const sprart_t *art = find_spr(DI);
    uint32_t src = LIN(shseg, DI);
#ifdef BBVDBG
    if (getenv("BBSPR"))
        fprintf(stderr, "spr t%lu ret %04X di %04X x %d y %d si %04X a0a4 %d side %d\n", (unsigned long)bb_ticks, ret, DI,
                x0, y0, SI, M[LIN(SEG(0x20), 0xA0A4)], side);
#endif
    ctx = CTX_SKIP;
    if (art && art->kid < 16)
        last_kid = art->kid;
    for (sy = 0; sy < h; sy++) {
        int y = y0 + sy;
        uint32_t row;
        if (y < 0 || y >= 200)
            continue;
        row = LIN(dseg, (uint16_t)(doff + (y & 1) * 0x2000 + (y >> 1) * 80));
        for (sx = 0; sx < w; sx++) {
            uint8_t d = (uint8_t)((M[src + sy * bw + (sx >> 2)] >> (6 - 2 * (sx & 3))) & 3);
            int x = x0 + sx;
            uint16_t *e;
            uint8_t c;
            if (!d || x < 0 || x >= 320)
                continue;
            e = shp(row + (x >> 2));
            if (!e)
                continue;

            if (art && sx < art->w && sy < art->h) {
                c = art->px[sy * art->w + sx];
                if (c >= 0xF6 && c <= 0xF9)
                    c = skinlut[last_kid][c - 0xF6];
                else if (c >= 0xF0)
                    c = teamlut[side][c - 0xF0];
            } else              /* shape without a picture: uniform / skin / black (using background fallback colors flickers) */
                c = d == 3 ? teamlut[side][3] : d == 2 ? skinlut[last_kid][2] : 0;
            e[x & 3] = (uint16_t)(c | ((d == 1 ? 0 : d) << 8) | SH_VALID);
        }
    }
}

/* ---- hooks (tools/vhooks_<game>.txt) ---- */
static const bgart_t *find_bg(int kind, uint16_t id)
{
    int i, field = (bb_cga_color & 0x20) ? 1 : 0;
    const bgart_t *any = 0;
    for (i = 0; i < nbg; i++)
        if (bgs[i].kind == kind && bgs[i].id == id) {
            if (bgs[i].field == field)
                return &bgs[i];
            any = &bgs[i];
        }
    return any;
}

/* SELECT pictures: kind 2 (RLE) / 3 (face), field = data segment (DS - LOADSEG) >> 8 */
static const bgart_t *find_sel(int kind, uint16_t id)
{
    int i, f = (uint16_t)(DS_ - LOADSEG) >> 8;
    for (i = 0; i < nbg; i++)
        if (bgs[i].kind == kind && bgs[i].id == id && bgs[i].field == f)
            return &bgs[i];
    return 0;
}

void bbvga_hook(uint32_t at)
{
    if (!bbvga_on)
        return;
    if (bb_game == BB_SEL) {
        switch (at) {
        case 0x2357:
            ctx = CTX_BG;
            ctx_bg = find_sel(2, SI);
            break;
        case 0x2607:
            ctx = CTX_BG;
            ctx_bg = find_sel(3, SI);
#ifdef BBVDBG
            fprintf(stderr, "face %04X ds %04X %s tick %lu\n", SI, (unsigned)(DS_ - LOADSEG), ctx_bg ? "ok" : "none",
                    (unsigned long)bb_ticks);
#endif
            break;
        case 0x240D:
        case 0x16EB:
            ctx = CTX_CLEAR;
            break;
        case 0x2384:
        case 0x262B:
        case 0x242E:
        case 0x16FC:
            ctx = CTX_NONE;
            break;
        }
        return;
    }
    if (bb_game == BB_BALL) {
        switch (at - 0x114E0) {
        case 0x4812:            /* unpack large-window background (0c72:SI) */
            ctx = CTX_BG;
            ctx_bg = find_bg(0, SI);
            ctx_base = LIN(SEG(0x20), 0);
#ifdef BBVDBG
            fprintf(stderr, "bg big %04X %s tick %lu\n", SI, ctx_bg ? "ok" : "none", (unsigned long)bb_ticks);
#endif
            break;
        case 0x47B1:            /* unpack small-window background (DS:SI) */
            ctx = CTX_BG;
            ctx_bg = find_bg(1, SI);
            ctx_base = LIN(SEG(0x20), 0);
            break;
        case 0x48F1:
        case 0x4811:
        case 0x45A4:
        case 0x4716:
            ctx = CTX_NONE;
            break;
        case 0x4331:
            ball_sprite();
            break;
        }
    }
}

/* compose one row: 80 CGA bytes x 4 pixels */
static void compose_row(const scene_t *S, int y)
{
    const uint8_t *row = M + 0xB8000 + (y & 1) * 0x2000 + (y >> 1) * 80;
    const uint16_t *er = shC + ((y & 1) * 0x2000 + (y >> 1) * 80) * 4;
    uint8_t *d = fb + y * 320;
    uint8_t *hit = bbvga_hit + y * 320;
    const uint8_t *reg = S->reg[y >> 3];
    int xb, k;
    for (xb = 0; xb < 80; xb++, er += 4, d += 4, hit += 4) {
        uint8_t b = row[xb];
        const uint8_t *fc = S->col[reg[xb >> 1]];
        for (k = 0; k < 4; k++) {
            unsigned v = (b >> (6 - 2 * k)) & 3;
            uint16_t e = er[k];
            if ((e & 0x700) == (SH_VALID | (v << 8))) {
                d[k] = (uint8_t)e;
                hit[k] = 1;
            } else {
                d[k] = fc[v];
                hit[k] = 0;
            }
        }
    }
}

/* ---- display: recompose only changed rows into dst (full = all rows to dst) ---- */
static int frame_rows(uint8_t *dst, int full)
{
    int sc = pick_scene(), y, any = 0;
    const scene_t *S;
    if (sc != cur_scene) {
        if (scenes[sc].pal != scenes[cur_scene].pal)
            palgen++;
        cur_scene = sc;
    }
    S = &scenes[sc];
    curS = S;
    if (shown_scene != sc || recompose) {
        shown_scene = sc;
        recompose = 0;
        for (y = 0; y < 200; y++)
            compose_row(S, y);
        memset(rowdirty, 1, sizeof rowdirty);
    }
    for (y = 0; y < 200; y++) {
        if (rowdirty[y]) {
            rowdirty[y] = 0;
            if (!full)
                memcpy(dst + y * 320, fb + y * 320, 320);
            any = 1;
        }
    }
    if (full) {
        memcpy(dst, fb, 64000);
        bbvga_nmiss = 0;
        for (y = 0; y < 64000; y++)
            bbvga_nmiss += !bbvga_hit[y];
        return 1;
    }
    return any;
}

int bbvga_frame(uint8_t *dst)
{
    return frame_rows(dst, 0);
}

void bbvga_frame_full(uint8_t *dst)
{
    frame_rows(dst, 1);
}
