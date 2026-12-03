/* ============================================================================
 *  bbvga.c  -  Bouncing Babies 256-color remaster: redraws the CGA screen in VGA mode 13h
 * ----------------------------------------------------------------------------
 *  The original (compiled BASIC) draws with runtime calls: LINE/PAINT/CIRCLE for the scene,
 *  PUT (XOR) for flames, babies and firemen, PRINT for text.  Before every runtime call the
 *  translated code calls bbvga_hook(call site) (tools/vhooks.txt -> VH), and every CGA byte
 *  written gets that call site as its tag.  tools/mkvga.py maps call sites to kinds.
 *
 *  scene[]  the CGA bytes as the scene calls (building, ground, ambulance) and clears left them.
 *           XOR sprites are cur ^ scene: the sprite's own pixels even where it crosses the scene.
 *  Pixel colors come from the kind, the sprite's CGA value and where it is:
 *     backdrop       night sky, skyline, stars, glowing rooms behind the windows (bbvgatab.c)
 *     building       brick wall and stone trim
 *     flames         hot inside, red at the edges, flickering palette
 *     babies         skin and diaper, eyes inked in
 *     firemen        helmet, face, coat, gloves, pants, boots by sprite row; canvas stretcher
 *     ambulance      white body, red cross, tire
 *     text           soft gradients with a drop shadow
 * ========================================================================== */
#include <string.h>
#include "cpu.h"
#include "plat.h"
#include "bbvga.h"

extern const uint8_t bbv_pal[768];
extern const uint8_t bbv_ramp[19];
extern const uint8_t bbv_kind[0x15B0];
extern const uint8_t bbv_backdrop[64000];
extern const uint8_t bb_romfont[1024];

enum { K_NONE, K_SCENE, K_CLEAR, K_FIRE, K_BABY, K_MAN, K_TEXT, K_DIGIT, K_TITLE, K_ERASE };
enum { R_BRICK, R_TRIM, R_SKIN, R_DIAPER, R_HELMET, R_COAT, R_PANTS, R_CANVAS, R_AMBW, R_CROSS, R_TIRE, R_ROAD,
       R_TEXT, R_GOLD, R_TITLE, R_INK, R_GC, R_GM, R_FIRE };
#define C(r, l) ((uint8_t)(bbv_ramp[r] + (l)))
#define NOTAG 0xFFFF
#define ROOM 52

int bbvga_on, bbvga_trk;
uint32_t vga_src;
static uint16_t ctx = NOTAG;
static uint16_t tag[0x4000];
static uint8_t scene[0x4000];
static uint8_t dirty[0x4000];
static uint16_t dlist[0x4000];
static int ndirty, full, ntitle;
static uint8_t fb[64000];
static int16_t rowx0[200], rowx1[200];  /* changed span of each row (x0 > x1: none) */
static void clear_spans(void);
static uint8_t pal[768];
static uint32_t palgen = 1;

static inline int kind_of(uint16_t t)
{
    return t < 0x15B0 ? bbv_kind[t] : K_NONE;
}

static inline int is_xor(int k)
{
    return k == K_FIRE || k == K_BABY || k == K_MAN;
}

static inline int is_text(int k)
{
    return k == K_TEXT || k == K_DIGIT || k == K_TITLE;
}

static inline uint32_t ofs(int x, int y)
{
    return (uint32_t)(y & 1) * 0x2000 + (uint32_t)(y >> 1) * 80 + (uint32_t)(x >> 2);
}

int bbvga_load(void)
{
    memcpy(pal, bbv_pal, 768);
    memset(tag, 0xFF, sizeof tag);
    memset(scene, 0, sizeof scene);
    clear_spans();
    bbvga_on = bbvga_trk = 1;
    full = 1;
    return 1;
}

void bbvga_hook(uint32_t at)
{
    ctx = (uint16_t)at;
}

static void mark(uint32_t o)
{
    if (o < 0x4000 && (o & 0x1FFF) < 8000 && !dirty[o]) {
        dirty[o] = 1;
        dlist[ndirty++] = (uint16_t)o;
    }
}

/* the byte and the neighbors whose color can depend on it:
 * flame heat looks up/down/left/right, baby eyes left/right, text shadow falls down-right */
static void mark_near(uint32_t o, int k)
{
    uint32_t up, dn;
    mark(o);
    if (k != K_FIRE && k != K_BABY && !is_text(k))
        return;
    if (o < 0x2000) {
        up = o + 0x2000 - 80;
        dn = o + 0x2000;
    } else {
        up = o - 0x2000;
        dn = o - 0x2000 + 80;
    }
    mark(o - 1);
    mark(o + 1);
    if (k == K_FIRE)
        mark(up);
    if (k != K_BABY)
        mark(dn);
    if (is_text(k))
        mark(dn + 1);
}

void trk_wb(uint32_t a, uint8_t v)
{
    uint32_t o = a - 0xB8000u;
    int k = kind_of(ctx);
    if (k == K_SCENE || k == K_CLEAR)
        scene[o] = v;
    if (M[a] != v || tag[o] != ctx) {
        int was = kind_of(tag[o]);
        M[a] = v;
        tag[o] = ctx;
        ntitle += (k == K_TITLE) - (was == K_TITLE);
        mark_near(o, k);
        if (was != k)
            mark_near(o, was);
    }
}

void bbvga_mode(int mode)
{
    (void)mode;
    memset(scene, 0, sizeof scene);
    memset(tag, 0xFF, sizeof tag);
    ntitle = 0;
    full = 1;
}

/* ---- pixels ---- */
static inline uint32_t hash(int x, int y)
{
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

/* ambulance wheel (CGA ellipse around 310,187): 0..99 from the hub out, -1 outside */
static int wheel(int x, int y)
{
    int dx = x - 310, dy = y - 187, q = dx * dx * 81 + dy * dy * 121;
    return q < 9801 ? q * 100 / 9801 : -1;
}

static uint8_t scene_color(int s, int x, int y)
{
    if (!s) {
        int w = x >= 298 && y >= 177 && y < 197 ? wheel(x, y) : -1;
        if (w >= 0)
            return C(R_TIRE, w > 70 ? 2 : 1);
        return bbv_backdrop[y * 320 + x];
    }
    if (y >= 197)
        return C(R_ROAD, y == 197 ? 7 : 3);
    if (x <= 20 && y >= 20) {
        if (s == 2) {
            /* bricks 8x4, every other row shifted half a brick */
            int row = y >> 2, bx = x + ((row & 1) << 2);
            if ((y & 3) == 3 || (bx & 7) == 7)
                return C(R_BRICK, 1);
            return C(R_BRICK, 3 + (int)(hash(bx >> 3, row) % 3) + ((y & 3) == 0));
        }
        return C(R_TRIM, x == 20 ? 7 : 5 + (y & 1));
    }
    if (x >= 276 && y >= 150) {
        int w = wheel(x, y);
        if (w >= 0) {
            if (s == 3)
                return C(R_TRIM, 7 - w / 40);
            return w < 45 ? C(R_TRIM, 3) : C(R_TIRE, 4);
        }
        if (s == 3)
            return C(R_AMBW, 7 - (y > 160) - (y > 170));
        if (s == 2)
            return y < 175 ? C(R_CROSS, 6 + (y < 163)) : C(R_TIRE, 3);
        return C(R_AMBW, 5);
    }
    return s == 3 ? C(R_TRIM, 7) : s == 2 ? C(R_GM, 5) : C(R_GC, 5);
}

static uint8_t sprite_color(int k, int d, int x, int y)
{
    int r;
    switch (k) {
    case K_BABY:
        return d == 3 ? C(R_SKIN, 6 + ((y & 3) == 0)) : d == 2 ? C(R_DIAPER, 5) : C(R_SKIN, 3);
    case K_MAN:
        r = y - 176;
        if (r <= 2)
            return d == 3 ? C(R_HELMET, 7) : C(R_HELMET, r == 0 ? 6 : 5);
        if (r <= 6)
            return d == 3 ? C(R_SKIN, 6) : d == 1 ? C(R_SKIN, 2) : C(R_HELMET, 5);
        if (r <= 13)
            return d == 1 ? C(R_COAT, r == 10 ? 7 : r == 7 ? 4 : 5) : d == 2 ? C(R_TIRE, 3) : C(R_CANVAS, r == 11 ? 7 : 5);
        if (d == 2)
            return r <= 17 ? C(R_PANTS, 5 - (r > 15)) : C(R_INK, 4);
        return d == 3 ? C(R_CANVAS, 6) : C(R_COAT, 4);
    }
    return d == 3 ? C(R_TRIM, 7) : d == 2 ? C(R_GM, 5) : C(R_GC, 5);
}

static uint8_t text_color(int k, int v, int x, int y)
{
    int g = y & 7;
    if (k == K_DIGIT)
        return C(R_GOLD, 7 - g / 2);
    if (k == K_TITLE) {
        if (v == 2) {
            int l = (y - 16) * 8 / 34;
            return C(R_TITLE, l < 0 ? 0 : l > 7 ? 7 : l);
        }
        return C(R_TEXT, 7 - (y > 60) - g / 4);
    }
    if (k == K_TEXT)
        return v == 3 ? C(R_TEXT, 7 - g / 3) : v == 2 ? C(R_TITLE, 4) : C(R_GC, 6);
    return v == 3 ? C(R_TRIM, 7) : v == 2 ? C(R_GM, 5) : C(R_GC, 5);
}

/* title screen credit line (only while the title is up, never over the original's pixels) */
#define CREDIT_X 90
#define CREDIT_Y 140
static const char credit_txt[] = "VGA REMASTER BY IN-HAK MIN";
static int credit_on;

static int credit_px(int x, int y)
{
    int c = (x - CREDIT_X) >> 3, g = y - CREDIT_Y;
    if (!credit_on || g < 0 || g > 7 || x < CREDIT_X || c >= (int)sizeof credit_txt - 1)
        return 0;
    return (bb_romfont[(uint8_t)credit_txt[c] * 8 + g] >> (7 - ((x - CREDIT_X) & 7))) & 1;
}

/* a byte's own object pixels (XOR sprites: cur ^ scene; others: cur where it differs from the scene) */
static inline uint8_t obj_byte(uint32_t o, int *kd)
{
    int k = kind_of(tag[o]);
    uint8_t v = M[0xB8000 + o], s = scene[o], x, m;
    *kd = k;
    if (is_xor(k))
        return v ^ s;
    x = v ^ s;
    m = (uint8_t)((x | (x >> 1)) & 0x55);
    return v & (uint8_t)(m | (m << 1));
}

/* 4-bit mask (bit 3 = leftmost pixel) of nonzero pixels */
static inline int nz4(uint8_t b)
{
    uint8_t m = (uint8_t)((b | (b >> 1)) & 0x55);
    return ((m >> 3) & 8) | ((m >> 2) & 4) | ((m >> 1) & 2) | (m & 1);
}

/* the neighbor byte's object mask if it is of kind want (0 otherwise or off screen) */
static inline int nb_mask(uint32_t o, int ok, int want)
{
    int kd;
    uint8_t b;
    if (!ok)
        return 0;
    b = obj_byte(o, &kd);
    return kd == want ? nz4(b) : 0;
}

static inline int nb_text(uint32_t o, int ok)
{
    int kd;
    uint8_t b;
    if (!ok)
        return 0;
    b = obj_byte(o, &kd);
    return is_text(kd) ? nz4(b) : 0;
}

static void draw_byte(uint32_t o)
{
    int y = (int)((o & 0x1FFF) / 80) * 2 + (o >= 0x2000), xb = (int)(o & 0x1FFF) % 80, x0 = xb * 4, p, k;
    uint32_t up = o < 0x2000 ? o + 0x2000 - 80 : o - 0x2000, dn = o < 0x2000 ? o + 0x2000 : o - 0x2000 + 80;
    uint8_t vb, sb, db, *d;
    if (y >= 200)
        return;
    d = fb + y * 320 + x0;
    k = kind_of(tag[o]);
    vb = M[0xB8000 + o];
    sb = scene[o];
    if (!vb && !sb && !is_text(k) && k != K_BABY && !credit_on && (y < 177 || xb < 74) &&
        !nb_text(up, y > 0) && !nb_text(up - 1, y > 0 && xb > 0)) {
        /* empty sky byte (the common case): backdrop */
        memcpy(d, bbv_backdrop + y * 320 + x0, 4);
        goto done;
    }
    db = obj_byte(o, &k);
    if (is_xor(k)) {
        int row = 0, fu = 0, fd = 0, cur = nz4(db);
        if (k == K_BABY)        /* 12 pixels: left byte, this byte, right byte (eyes look 2 pixels each way) */
            row = (nb_mask(o - 1, xb > 0, K_BABY) << 8) | (cur << 4) | nb_mask(o + 1, xb < 79, K_BABY);
        else if (k == K_FIRE && db) {
            row = (nb_mask(o - 1, xb > 0, K_FIRE) << 8) | (cur << 4) | nb_mask(o + 1, xb < 79, K_FIRE);
            fu = nb_mask(up, y > 0, K_FIRE);
            fd = nb_mask(dn, y < 199, K_FIRE);
        }
        for (p = 0; p < 4; p++) {
            int x = x0 + p, dv = (db >> (6 - 2 * p)) & 3, s = (sb >> (6 - 2 * p)) & 3, i = 11 - (4 + p);
            if (dv) {
                if (k == K_FIRE) {
                    int n = ((row >> (i + 1)) & 1) + ((row >> (i - 1)) & 1) + ((fu >> (3 - p)) & 1) + ((fd >> (3 - p)) & 1);
                    n = 1 + n * 3 + (int)(hash(x, y) & 1);
                    d[p] = C(R_FIRE, n > 15 ? 15 : n);
                } else
                    d[p] = sprite_color(k, dv, x, y);
                continue;
            }
            /* eyes and mouth: background inside a baby */
            if (k == K_BABY && (row >> (i + 1) & 3) && (row >> (i - 2) & 3)) {
                d[p] = C(R_INK, 1);
                continue;
            }
            if (!s && credit_px(x, y))
                d[p] = C(R_GOLD, 7 - (y - CREDIT_Y) / 2);
            else
                d[p] = scene_color(s, x, y);
        }
        goto done;
    }
    {
        /* text above-left casts a shadow: pixel (x-1, y-1) */
        int sh = y > 0 ? (nb_text(up - 1, xb > 0) & 1) << 4 | nb_text(up, 1) : 0;
        for (p = 0; p < 4; p++) {
            int x = x0 + p, v = (vb >> (6 - 2 * p)) & 3, s = (sb >> (6 - 2 * p)) & 3;
            if (v != s)
                d[p] = v ? (is_text(k) ? text_color(k, v, x, y) : sprite_color(K_NONE, v, x, y)) : bbv_backdrop[y * 320 + x];
            else if (!s && (sh >> (4 - p) & 1))
                d[p] = C(R_INK, 1);
            else if (!s && credit_px(x, y))
                d[p] = C(R_GOLD, 7 - (y - CREDIT_Y) / 2);
            else
                d[p] = scene_color(s, x, y);
        }
    }
done:
    if (rowx0[y] > xb * 4)
        rowx0[y] = (int16_t)(xb * 4);
    if (rowx1[y] < xb * 4 + 3)
        rowx1[y] = (int16_t)(xb * 4 + 3);
}

/* flames and the rooms behind the windows flicker (palette only) */
static void flicker(void)
{
    static const uint8_t wave[16] = {14, 16, 13, 15, 16, 12, 14, 16, 15, 13, 16, 14, 12, 15, 16, 13};
    static uint32_t cur_ph = 0xFFFFFFFF;
    uint32_t ph = bb_ticks >> 1;
    int i, k;
    if (ph == cur_ph)
        return;
    cur_ph = ph;
    for (i = 0; i < 16; i++) {
        int at = bbv_ramp[R_FIRE] + i, f = wave[(ph * 3 + i) & 15];
        for (k = 0; k < 3; k++) {
            int c = bbv_pal[at * 3 + k] * f / 15;
            pal[at * 3 + k] = (uint8_t)(c > 255 ? 255 : c);
        }
    }
    for (i = 0; i < 12; i++) {
        int f = wave[(ph + i / 4) & 15];
        for (k = 0; k < 3; k++)
            pal[(ROOM + i) * 3 + k] = (uint8_t)(bbv_pal[(ROOM + i) * 3 + k] * f / 16);
    }
    palgen++;
}

static void credit_check(void)
{
    int on = ntitle > 0, y;
    uint32_t x;
    if (on == credit_on)
        return;
    credit_on = on;
    for (y = CREDIT_Y; y < CREDIT_Y + 8; y++)
        for (x = 0; x < 80; x++)
            mark(ofs((int)x * 4, y));
}

static int compose(void)
{
    int i, any = 0;
    flicker();
    credit_check();
    if (full) {
        uint32_t o;
        for (o = 0; o < 0x4000; o++) {
            if ((o & 0x1FFF) >= 8000)
                continue;
            draw_byte(o);
            dirty[o] = 0;
        }
        ndirty = 0;
        full = 0;
        return 1;
    }
    for (i = 0; i < ndirty; i++) {
        draw_byte(dlist[i]);
        dirty[dlist[i]] = 0;
        any = 1;
    }
    ndirty = 0;
    return any;
}

static void clear_spans(void)
{
    int y;
    for (y = 0; y < 200; y++) {
        rowx0[y] = 320;
        rowx1[y] = -1;
    }
}

int bbvga_present(uint8_t *dst)
{
    int y, any;
    uint32_t g = palgen;
    compose();
    any = g != palgen;
    for (y = 0; y < 200; y++)
        if (rowx0[y] <= rowx1[y]) {
            memcpy(dst + y * 320 + rowx0[y], fb + y * 320 + rowx0[y], (size_t)(rowx1[y] - rowx0[y] + 1));
            rowx0[y] = 320;
            rowx1[y] = -1;
            any = 1;
        }
    return any;
}

void bbvga_frame(uint8_t *dst)
{
    compose();
    memcpy(dst, fb, 64000);
    clear_spans();
}

const uint8_t *bbvga_palette(void)
{
    flicker();
    return pal;
}

uint32_t bbvga_palgen(void)
{
    flicker();
    return palgen;
}
