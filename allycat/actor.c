/* ============================================================================
 *  actor.c  -  Enhanced build: smooth movement (1-pixel positions, in-between frames)
 * ----------------------------------------------------------------------------
 *  The original places sprites only at 4-pixel (one CGA byte) steps and moves them
 *  in jerky jumps of a few pixels at each clock tick.  It has only a few animation
 *  frames.  The game rules (the values in video memory vram) stay untouched; only the display side is changed, like this.
 *
 *    1. While a moving object ("actor") is being drawn, the colored pixels it paints go
 *       to the actor layer instead of the color plane (vram_col).  The actor layer is one
 *       screen, recording the owning actor and color of each pixel.  When some other drawing
 *       overwrites that byte, the pixel in the actor layer is cleared too (as it is overwritten in the original).
 *         - The cat, bulldog, mice, bird, fish and tomcat are captured directly where they are drawn
 *           (ACTOR_BEGIN / ACTOR_END, which also give the true x coordinate)
 *         - The rest, drawn and erased through a save buffer (thrown objects, the trash-can critter, broom,
 *           spider, arrows, birdcage ...), are captured automatically by gfx.c, keyed by the save buffer address
 *    2. When drawing ends, the shape (pixels and colors) is captured relative to where it was drawn.  The previous
 *       shape is kept as well.
 *    3. When the screen is composed (actor_compose)
 *         - Position: the displayed position follows the true position with a critically damped spring
 *           (so it neither stalls nor jumps even when step intervals are uneven)
 *         - Shape: for the cat, the distance fields of the two shapes are blended to make in-between frames;
 *           the others switch sprites when they have followed half of the new step.  If in-between sprites
 *           (tools/tweens.py) exist, they are shown in between.
 *    4. When the clotheslines scroll (4 pixels at a time), the line strip is also pushed smoothly 1 pixel at a time.
 * ========================================================================== */
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "allycat.h"
#include "col256.h"

#define W 320
#define H 200
#define SNAP 56                 /* max size of one shape (pixels).  Larger ones are not smoothed */
#define MARGIN 3
#define MAX_ACT 40
#define GLIDE_V 110.0           /* displayed speed when coming in from the edge (pixels/s) */
#define GRACE 40000.0           /* how long the previous shape stays visible between erase and redraw (us) */

enum { AK_CAT, AK_DOG, AK_SMALL };
/* Per kind: shape blending, follow time (microseconds) */
static const int kind_morph[3] = { 1, 0, 0 };
static const double kind_tau[3] = { 20000, 80000, 45000 };

typedef struct {
    int n;                      /* pixel count (0 = none) */
    int sdf_ok;
    uint16_t src;               /* original sprite the game drew (for tween lookup, 0 = unknown) */
    int x0, y0, w, h;           /* box relative to the drawn position (org) */
    double ax, ay;              /* position to place on screen (1-pixel units) */
    uint8_t col[SNAP * SNAP];
    uint8_t in[SNAP * SNAP];
    float sd[(SNAP + 2 * MARGIN) * (SNAP + 2 * MARGIN)];
} snap_t;

typedef struct {
    uint32_t key;
    int used, kind;
    int count;                  /* pixels left in the actor layer */
    int bx0, by0, bx1, by1;     /* box that may contain pixels */
    int raw;                    /* too big to capture a shape: use the layer pixels as is */
    snap_t prev, cur;
    double t_prev, t_cur, dt_avg;
    double t_gone, gap;         /* time all pixels were erased, time unseen when redrawing began */
    int disp_ok;
    double dispx, dispy, velx, vely, td, d0;
    unsigned seq;               /* order of last draw (later is on top) */
    int shifted;                /* the previous shape was entering clipped at the edge */
    int dx0, dy0, dx1, dy1;     /* area drawn last frame (to repaint) */
    int glide;                  /* coming out from the edge: glide at walking speed */
    double glide_t0;
    double vel;                 /* speed of recent steps (pixels/microsecond) - for even gliding */
} actor_t;

static actor_t actors[MAX_ACT];
static uint8_t owner[W * H];    /* owner of each pixel (actor index + 1, 0 = none) */
static uint8_t ocol[W * H];
static unsigned seq_counter;
int actor_capture = -1;
int actor_title;
int actor_fast;                 /* slow machine: skip shape blending (distance fields) */
int actor_shift;                /* true position of the next shape - drawn position (cat entering clipped at the edge) */
int actor_shift_on;             /* the next shape is entering from the edge */
double actor_clock;
void *actor_trace;              /* for inspection: if a FILE *, log the displayed position at each compose */

/* ---- Clothesline strip ---- */
typedef struct { int y0, dir; double t, dt; } band_t;
static band_t bands[3];

/* Video memory offset -> pixel coordinates (0 if none) */
static int off_xy(uint16_t off, int *x, int *y)
{
    unsigned o = off & 0x3FFF;

    *y = off_row[o & 0x1FFF] + ((o & 0x2000) ? 1 : 0);
    *x = off_col[o & 0x1FFF];
    return *y < H;
}

static void bbox_add(actor_t *a, int x, int y)
{
    if (x < a->bx0) a->bx0 = x;
    if (x > a->bx1) a->bx1 = x;
    if (y < a->by0) a->by0 = y;
    if (y > a->by1) a->by1 = y;
}

static void slot_clear(actor_t *a, uint32_t key, int kind)
{
    memset(a, 0, offsetof(actor_t, prev));
    a->prev.n = a->cur.n = 0;
    a->t_prev = a->t_cur = a->dt_avg = 0;
    a->disp_ok = 0;
    a->key = key;
    a->kind = kind;
    a->used = 1;
    a->bx0 = a->by0 = 1 << 20;
    a->bx1 = a->by1 = -1;
}

/* One pixel of the actor layer went away */
static void count_dec(int ai)
{
    if (--actors[ai].count == 0)
        actors[ai].t_gone = actor_clock;
}

static int find_key(uint32_t key)
{
    int i;
    for (i = 0; i < MAX_ACT; i++)
        if (actors[i].used && actors[i].key == key)
            return i;
    return -1;
}

/* Actor slot for a key (if none, an empty slot or the least recently used one) */
static int slot_for(uint32_t key, int kind)
{
    int i = find_key(key), best = -1;
    double oldest = 1e300;

    if (i >= 0)
        return i;
    for (i = 0; i < MAX_ACT; i++) {
        if (!actors[i].used) {
            best = i;
            break;
        }
        if (actors[i].count == 0 && actors[i].t_cur < oldest) {
            oldest = actors[i].t_cur;
            best = i;
        }
    }
    if (best < 0)
        return -1;
    slot_clear(&actors[best], key, kind);
    return best;
}

void actor_set(uint16_t off, int k, uint8_t color)
{
    int x, y, i;
    actor_t *a;

    if (actor_capture < 0 || !off_xy(off, &x, &y))
        return;
    a = &actors[actor_capture];
    x += k;
    i = y * W + x;
    if (owner[i] != actor_capture + 1) {
        if (owner[i])
            count_dec(owner[i] - 1);
        owner[i] = (uint8_t)(actor_capture + 1);
        a->count++;
    }
    ocol[i] = color;
    bbox_add(a, x, y);
}

void actor_touch(uint16_t off)
{
    int x, y, k;
    uint8_t *p;

    if (!off_xy(off, &x, &y))
        return;
    p = owner + y * W + x;
    for (k = 0; k < 4; k++)
        if (p[k]) {
            count_dec(p[k] - 1);
            p[k] = 0;
        }
}

/* When a screen byte is moved, move the actor-layer pixels with it (vram_move, it is a copy) */
void actor_move(uint16_t dst, uint16_t src)
{
    int dx, dy, sx, sy, k;

    if (!off_xy(dst, &dx, &dy) || !off_xy(src, &sx, &sy))
        return;
    for (k = 0; k < 4; k++) {
        int d = dy * W + dx + k, s = sy * W + sx + k;
        if (owner[d])
            count_dec(owner[d] - 1);
        owner[d] = owner[s];
        ocol[d] = ocol[s];
        if (owner[d]) {
            actors[owner[d] - 1].count++;
            bbox_add(&actors[owner[d] - 1], dx + k, dy);
        }
    }
}

void actor_reset_all(void)
{
    memset(owner, 0, sizeof owner);
    memset(actors, 0, sizeof actors);
    memset(bands, 0, sizeof bands);
    actor_capture = -1;
}

static void begin_key(uint32_t key, int kind)
{
    actor_t *a;

    actor_capture = slot_for(key, kind);
    if (actor_capture < 0)
        return;
    a = &actors[actor_capture];
    a->gap = a->count || !a->t_gone ? 0 : actor_clock - a->t_gone;
}

void actor_begin(int id)
{
    begin_key(0x10000u + (uint32_t)id, id == 0 ? AK_CAT : id == 1 ? AK_DOG : AK_SMALL);
}

/* gfx.c: drawing with a save buffer becomes an actor automatically (key = save buffer address) */
void actor_auto_begin(uint16_t save)
{
    begin_key(save, AK_SMALL);
}

/* ---- Distance fields (shape blending for the cat) ------------------------------------------ */
static void chamfer(float *d, int gw, int gh)
{
    int x, y;
    const float D1 = 1.0f, D2 = 1.4142f;

    for (y = 0; y < gh; y++)
        for (x = 0; x < gw; x++) {
            float *p = d + y * gw + x, v = *p;
            if (x > 0 && p[-1] + D1 < v) v = p[-1] + D1;
            if (y > 0) {
                if (p[-gw] + D1 < v) v = p[-gw] + D1;
                if (x > 0 && p[-gw - 1] + D2 < v) v = p[-gw - 1] + D2;
                if (x < gw - 1 && p[-gw + 1] + D2 < v) v = p[-gw + 1] + D2;
            }
            *p = v;
        }
    for (y = gh - 1; y >= 0; y--)
        for (x = gw - 1; x >= 0; x--) {
            float *p = d + y * gw + x, v = *p;
            if (x < gw - 1 && p[1] + D1 < v) v = p[1] + D1;
            if (y < gh - 1) {
                if (p[gw] + D1 < v) v = p[gw] + D1;
                if (x < gw - 1 && p[gw + 1] + D2 < v) v = p[gw + 1] + D2;
                if (x > 0 && p[gw - 1] + D2 < v) v = p[gw - 1] + D2;
            }
            *p = v;
        }
}

static void make_sdf(snap_t *s)
{
    static float din[(SNAP + 2 * MARGIN) * (SNAP + 2 * MARGIN)];
    static float dout[(SNAP + 2 * MARGIN) * (SNAP + 2 * MARGIN)];
    int gw = s->w + 2 * MARGIN, gh = s->h + 2 * MARGIN, gx, gy;

    if (s->sdf_ok)
        return;
    for (gy = 0; gy < gh; gy++)
        for (gx = 0; gx < gw; gx++) {
            int px = gx - MARGIN, py = gy - MARGIN, g = gy * gw + gx;
            int inside = px >= 0 && py >= 0 && px < s->w && py < s->h && s->in[py * s->w + px];
            dout[g] = inside ? 0 : 1e6f;
            din[g] = inside ? 1e6f : 0;
        }
    chamfer(dout, gw, gh);
    chamfer(din, gw, gh);
    for (gy = 0; gy < gh; gy++)
        for (gx = 0; gx < gw; gx++) {
            int g = gy * gw + gx;
            s->sd[g] = din[g] > 0 ? -(din[g] - 0.5f) : (dout[g] - 0.5f);
        }
    s->sdf_ok = 1;
}

static float sdf_at(snap_t *s, int qx, int qy)
{
    int gw = s->w + 2 * MARGIN, gh = s->h + 2 * MARGIN;
    int gx = qx - s->x0 + MARGIN, gy = qy - s->y0 + MARGIN;

    if (!s->n)
        return 99.0f;
    if (gx < 0 || gy < 0 || gx >= gw || gy >= gh) {
        int cx = gx < 0 ? 0 : gx >= gw ? gw - 1 : gx;
        int cy = gy < 0 ? 0 : gy >= gh ? gh - 1 : gy;
        return s->sd[cy * gw + cx] + (float)(abs(gx - cx) + abs(gy - cy));
    }
    return s->sd[gy * gw + gx];
}

static int inside_at(const snap_t *s, int qx, int qy, uint8_t *c)
{
    int x = qx - s->x0, y = qy - s->y0;

    if (!s->n || x < 0 || y < 0 || x >= s->w || y >= s->h || !s->in[y * s->w + x])
        return 0;
    *c = s->col[y * s->w + x];
    return 1;
}

static uint8_t near_color(const snap_t *s, int qx, int qy)
{
    int r, dx, dy;
    uint8_t c;

    for (r = 1; r <= 4; r++)
        for (dy = -r; dy <= r; dy++)
            for (dx = -r; dx <= r; dx++)
                if (inside_at(s, qx + dx, qy + dy, &c))
                    return c;
    return 0;
}

static double actor_alpha(const actor_t *a, double now);

/* ---------------------------------------------------------------------------
 *  Drawing finished: capture the shape.
 *  org_scr: position the game drew at (video memory offset),  exact_x: true x coordinate (-1 if unknown)
 * ------------------------------------------------------------------------- */
static void end_slot(int ai, uint16_t org_scr, int exact_x, uint16_t src)
{
    actor_t *a = &actors[ai];
    snap_t s;
    int ox, oy, x, y, x0, y0, x1, y1, sub, lim, shift = actor_shift, entering = actor_shift_on;

    actor_shift = 0;
    actor_shift_on = 0;
    off_xy(org_scr, &ox, &oy);
    sub = exact_x - ox;
    if (exact_x < 0 || sub < 0 || sub > 3)
        sub = 0;
    /* this actor's pixel box */
    x0 = y0 = 1 << 20;
    x1 = y1 = -1;
    if (a->count)
        for (y = a->by0 < 0 ? 0 : a->by0; y <= a->by1 && y < H; y++)
            for (x = a->bx0 < 0 ? 0 : a->bx0; x <= a->bx1 && x < W; x++)
                if (owner[y * W + x] == ai + 1) {
                    if (x < x0) x0 = x;
                    if (x > x1) x1 = x;
                    if (y < y0) y0 = y;
                    if (y > y1) y1 = y;
                }
    a->bx0 = x0; a->by0 = y0; a->bx1 = x1; a->by1 = y1;
    a->seq = ++seq_counter;
    if (x1 < 0)
        return;
    if (x1 - x0 >= SNAP || y1 - y0 >= SNAP) {
        a->raw = 1;                     /* too big: use the layer pixels as is */
        a->prev.n = a->cur.n = 0;
        a->disp_ok = 0;
        return;
    }
    a->raw = 0;
    s.n = 0;
    s.src = src == SCRATCH ? 0 : src;   /* a cut-out sprite is unknown */
    s.x0 = x0 - ox;
    s.y0 = y0 - oy;
    s.w = x1 - x0 + 1;
    s.h = y1 - y0 + 1;
    s.ax = ox + sub + shift;            /* a clipped sprite goes to the body's true position */
    s.ay = oy;
    s.x0 -= shift;
    for (y = 0; y < s.h; y++)
        for (x = 0; x < s.w; x++) {
            int i = (y0 + y) * W + x0 + x, on = owner[i] == ai + 1;
            s.in[y * s.w + x] = (uint8_t)on;
            s.col[y * s.w + x] = on ? ocol[i] : 0;
            s.n += on;
        }
    /* Same sprite redrawn at the same position: keep it (compare by screen position - so a cat
       entering clipped does not lose its body position when captured again elsewhere (clothesline)) */
    if (a->cur.n == s.n && a->cur.w == s.w && a->cur.h == s.h &&
        a->cur.x0 + a->cur.ax == s.x0 + s.ax && a->cur.y0 + a->cur.ay == s.y0 + s.ay &&
        !memcmp(a->cur.in, s.in, (size_t)(s.w * s.h)) && !memcmp(a->cur.col, s.col, (size_t)(s.w * s.h)))
        return;
    s.sdf_ok = 0;
    if (a->cur.n) {
        double dt = actor_clock - a->t_cur;
        if (s.ax != a->cur.ax || s.ay != a->cur.ay) {
            double d;
            a->dt_avg = a->dt_avg > 0 ? a->dt_avg * 0.6 + dt * 0.4 : dt;
            /* The original moves the same distance at uneven intervals (bulldog alternates 50ms, 117ms).
               Measure the average speed of recent steps and glide evenly at that speed. */
            d = fabs(s.ax - a->cur.ax) + fabs(s.ay - a->cur.ay);
            if (dt > 1000.0 && dt < 400000.0) {
                double v = d / dt;
                a->vel = a->vel > 0 ? a->vel * 0.6 + v * 0.4 : v;
            }
        }
    } else {
        a->dt_avg = 0;
        a->vel = 0;
    }
    /* Teleport: jumped far, reappeared after being gone a while, or the bulldog switched to a sprite
       that does not continue its run (fight dust) -> new position, new sprite immediately */
    lim = a->shifted || a->glide ? 60 : 20;  /* while coming out from the edge the displayed position lags behind */
    if ((entering || a->shifted) && !a->glide) {
        a->glide = 1;
        a->glide_t0 = actor_clock;
    }
    a->shifted = entering;
    if (!a->disp_ok || fabs(s.ax - a->dispx) > lim || fabs(s.ay - a->dispy) > 20 ||
        a->gap > 250000.0 ||
        (a->kind == AK_DOG && a->cur.n && s.src != a->cur.src &&
         !(s.src && a->cur.src && (tween_find(a->cur.src, s.src) || tween_find(s.src, a->cur.src))))) {
        a->dispx = s.ax;
        a->dispy = s.ay;
        a->velx = a->vely = 0;
        a->disp_ok = 1;
        a->td = actor_clock;
        a->vel = 0;
        a->cur.n = 0;                   /* discard the previous shape */
    }
    a->d0 = fabs(s.ax - a->dispx) + fabs(s.ay - a->dispy);
    a->prev = a->cur;
    a->cur = s;
    a->t_prev = a->t_cur;
    a->t_cur = actor_clock;
}

void actor_end(int id, uint16_t org_scr, int exact_x, uint16_t src)
{
    int ai = actor_capture >= 0 ? actor_capture : find_key(0x10000u + (uint32_t)id);

    actor_capture = -1;
    if (ai >= 0)
        end_slot(ai, org_scr, exact_x, src);
}

void actor_auto_end(uint16_t org_scr, uint16_t src)
{
    int ai = actor_capture;

    actor_capture = -1;
    if (ai >= 0)
        end_slot(ai, org_scr, -1, src);
}

/* Directly by key (fish, tomcat) */
void actor_begin_key(uint32_t key)
{
    begin_key(key, AK_SMALL);
}

/* ---------------------------------------------------------------------------
 *  Clothesline scrolled one cell (4 pixels): push the line strip (16 lines from src) on screen 1 pixel at a time
 *  dir = +1 right, -1 left
 * ------------------------------------------------------------------------- */
void actor_line_scroll(int line, uint16_t src, int dir)
{
    band_t *b = &bands[line];
    int x, y;
    double dt = actor_clock - b->t;

    off_xy(src, &x, &y);
    if (b->t > 0 && dt > 0 && dt < 500000.0)
        b->dt = b->dt > 0 ? b->dt * 0.7 + dt * 0.3 : dt;
    else
        b->dt = 0;
    b->y0 = y;
    b->dir = dir;
    b->t = actor_clock;
}

static void compose_bands(uint8_t *frame, double now)
{
    static uint8_t row[W];
    int i, y, x;

    if (theme_room != ROOM_ALLEY)
        return;
    for (i = 0; i < 3; i++) {
        band_t *b = &bands[i];
        double al;
        int o;
        if (b->dt <= 0 || b->t <= 0)
            continue;
        al = (now - b->t) / (b->dt * 1.1);
        if (al >= 1.0 || al < 0)
            continue;
        o = (int)floor(4.0 * (1.0 - al) + 0.5);         /* distance not yet covered */
        if (!o)
            continue;
        for (y = b->y0; y < b->y0 + 16 && y < H; y++) {
            uint8_t *r = frame + y * W;
            memcpy(row, r, W);
            for (x = 0; x < W; x++) {
                int sx = x + o * b->dir;              /* from the position before scrolling */
                r[x] = row[sx < 0 ? 0 : sx >= W ? W - 1 : sx];
            }
        }
    }
}

/* ---------------------------------------------------------------------------
 *  Screen compose
 * ------------------------------------------------------------------------- */
static double actor_alpha(const actor_t *a, double now)
{
    double dt = a->dt_avg > 0 ? a->dt_avg * 1.25 : a->t_cur - a->t_prev, al;

    if (!a->prev.n || dt <= 0 || dt > 250000.0)
        return 1.0;
    if (dt < 15000.0)
        dt = 15000.0;
    if (dt > 150000.0)
        dt = 150000.0;
    al = (now - a->t_cur) / dt;
    return al < 0 ? 0 : al > 1 ? 1 : al;
}

/* Is anything moving?  The game loop asks every iteration, so keep it cheap (even on a slow 486
   the loop must keep up with 8088 speed).  The real decision is made when the screen is composed; here
   we only check "moving until when". */
double actor_busy_until;

int actor_busy(double now)
{
    return now < actor_busy_until;
}

/* While composing: if something is still moving, have the next frame sent out too */
static void busy_check(double now)
{
    int i;

    for (i = 0; i < 3; i++)
        if (bands[i].dt > 0 && now - bands[i].t < bands[i].dt * 1.1) {
            actor_busy_until = now + 34000.0;
            return;
        }
    for (i = 0; i < MAX_ACT; i++) {
        actor_t *a = &actors[i];
        if (!a->used)
            continue;
        if (a->count && a->cur.n &&
            (actor_alpha(a, now) < 1.0 ||
             fabs(a->cur.ax - a->dispx) + fabs(a->cur.ay - a->dispy) > 0.3)) {
            actor_busy_until = now + 34000.0;
            return;
        }
        /* briefly showing the previous shape after it was erased: the finished frame must be sent once more */
        if (!a->count && !a->raw && a->cur.n && now - a->t_gone < GRACE + 20000.0) {
            actor_busy_until = now + 34000.0;
            return;
        }
    }
}

static double overlap(const snap_t *p, const snap_t *c)
{
    int x, y, both = 0, any = 0;
    uint8_t t;
    int qx0 = p->x0 < c->x0 ? p->x0 : c->x0, qy0 = p->y0 < c->y0 ? p->y0 : c->y0;
    int qx1 = p->x0 + p->w > c->x0 + c->w ? p->x0 + p->w : c->x0 + c->w;
    int qy1 = p->y0 + p->h > c->y0 + c->h ? p->y0 + p->h : c->y0 + c->h;

    for (y = qy0; y < qy1; y++)
        for (x = qx0; x < qx1; x++) {
            int a = inside_at(p, x, y, &t), b = inside_at(c, x, y, &t);
            both += a && b;
            any += a || b;
        }
    return any ? (double)both / any : 0;
}

static uint8_t nearest_pal(int r, int g, int b)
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

/* Critically damped spring (follows continuously, including velocity) */
static void smooth_damp(double *x, double *v, double target, double smooth, double dt)
{
    double om = 2.0 / smooth, e = om * dt;
    double ex = 1.0 / (1.0 + e + 0.48 * e * e + 0.235 * e * e * e);
    double ch = *x - target, tmp = (*v + om * ch) * dt;

    *v = (*v - om * tmp) * ex;
    *x = target + (ch + tmp) * ex;
    if ((target - *x) * ch > 0) {
        *x = target;
        *v = 0;
    }
}

/* Is the cat standing on a clothesline (alley, feet at the height of one of the three lines) */
static int cat_on_clothesline(void)
{
    int i;

    if (room != ROOM_ALLEY || cat_standing < 1)
        return 0;
    for (i = 0; i < 3; i++)
        if (cat_foot_y >= line_foot_min(i) && cat_foot_y < line_foot_max(i))
            return 1;
    return 0;
}

#define GS (SNAP + 8)

static void compose_actor(uint8_t *frame, double now, int ai)
{
    static uint8_t gcol[GS * GS];
    actor_t *a = &actors[ai];
    snap_t *c = &a->cur, *p = &a->prev;
    const tween_t *tw = NULL;
    double al, dx, dy, dtc, dy_prev;
    int x, y, bx, by, qx0, qy0, qx1, qy1, gw, gh, morph;

    if (a->raw) {
        /* too big: use the layer pixels as is */
        for (y = a->by0 < 0 ? 0 : a->by0; y <= a->by1 && y < H; y++)
            for (x = a->bx0 < 0 ? 0 : a->bx0; x <= a->bx1 && x < W; x++)
                if (owner[y * W + x] == ai + 1)
                    frame[y * W + x] = ocol[y * W + x];
        a->dx0 = a->bx0; a->dy0 = a->by0;
        a->dx1 = a->bx1; a->dy1 = a->by1;
        return;
    }
    if (!c->n)
        return;
    al = actor_alpha(a, now);
    morph = kind_morph[a->kind] && !actor_fast && al < 1.0 && overlap(p, c) >= 0.35;
    if (morph) {
        make_sdf(p);
        make_sdf(c);
    }
    /* displayed position: follows the true position with a spring */
    dy_prev = a->dispy;
    dtc = now - a->td;
    if (dtc < 0)
        dtc = 0;
    if (dtc > 100000.0)
        dtc = 100000.0;
    a->td = now;
    {
        double ox = a->dispx, oy = a->dispy;
        smooth_damp(&a->dispx, &a->velx, c->ax, kind_tau[a->kind], dtc);
        /* except for the cat, do not exceed the speed of recent steps (smooths the original's uneven steps) */
        if (a->kind != AK_CAT && a->vel > 0 && !a->glide) {
            double mx = a->vel * 1.35 * dtc + 0.35;
            double rem = fabs(c->ax - ox) + fabs(c->ay - oy);
            if (rem > 20.0)
                mx = a->vel * 3.0 * dtc + 0.35;     /* if far behind, catch up faster */
            if (a->dispx - ox > mx)
                a->dispx = ox + mx;
            else if (ox - a->dispx > mx)
                a->dispx = ox - mx;
        }
        if (a->glide) {
            /* the original pushes the body out 24 pixels behind the head piece in 50ms - at walking speed */
            /* control comes soon, so speed up gradually to catch up */
            double mx = actor_title ? GLIDE_V * (1.0 + (now - a->glide_t0) / 250000.0)
                                    : GLIDE_V * 1.8 * (1.0 + (now - a->glide_t0) / 120000.0);
            mx *= dtc / 1000000.0;
            if (a->dispx - ox > mx)
                a->dispx = ox + mx;
            else if (ox - a->dispx > mx)
                a->dispx = ox - mx;
            a->velx = 0;
            if (fabs(c->ax - a->dispx) < 0.5)
                a->glide = 0;
        }
    }
    smooth_damp(&a->dispy, &a->vely, c->ay, kind_tau[a->kind], dtc);
    if (a->kind != AK_CAT && a->vel > 0) {
        double my = a->vel * 1.35 * dtc + 0.35, oy2 = dy_prev;
        if (a->dispy - oy2 > my)
            a->dispy = oy2 + my;
        else if (oy2 - a->dispy > my)
            a->dispy = oy2 - my;
    }
    dx = a->dispx;
    dy = a->dispy;
    /* non-blending actors: previous sprite -> (in-between sprite) -> new sprite */
    if (!kind_morph[a->kind] && p->n) {
        double rem = fabs(c->ax - dx) + fabs(c->ay - dy);
        double prog = a->d0 > 0.5 ? 1.0 - rem / a->d0 : al;    /* stepping in place uses the time ratio */
        const tween_t *t = (p->src && c->src) ? tween_find(p->src, c->src) : NULL;
        if (t && prog > 0.2 && prog < 0.8)
            tw = t;
        else if (prog < 0.5)
            c = p;
    }
    bx = (int)floor(dx + 0.5);
    by = (int)floor(dy + 0.5);
    if (actor_trace)
        fprintf((FILE *)actor_trace, "%.0f %lx %d %d %.0f %.0f %x\n", now, (unsigned long)a->key, bx, by,
                c->ax, c->ay, tw ? 0xFFFF : c->src);

    if (tw) {
        qx0 = 0; qy0 = 0;
        qx1 = tw->w; qy1 = tw->h;
    } else if (morph) {
        qx0 = p->x0 < c->x0 ? p->x0 : c->x0;
        qy0 = p->y0 < c->y0 ? p->y0 : c->y0;
        qx1 = p->x0 + p->w > c->x0 + c->w ? p->x0 + p->w : c->x0 + c->w;
        qy1 = p->y0 + p->h > c->y0 + c->h ? p->y0 + p->h : c->y0 + c->h;
    } else {
        qx0 = c->x0; qy0 = c->y0;
        qx1 = c->x0 + c->w; qy1 = c->y0 + c->h;
    }
    qx0 -= 2; qy0 -= 2; qx1 += 2; qy1 += 2;
    gw = qx1 - qx0;
    gh = qy1 - qy0;
    if (gw > GS || gh > GS)
        return;
    memset(gcol, 0, (size_t)(gw * gh));
    for (y = qy0; y < qy1; y++)
        for (x = qx0; x < qx1; x++) {
            uint8_t col = 0;
            if (tw) {
                if (x >= 0 && y >= 0 && x < tw->w && y < tw->h)
                    col = tw->pix[y * tw->w + x];
            } else if (!morph) {
                inside_at(c, x, y, &col);
            } else {
                float d = (float)((1.0 - al) * sdf_at(p, x, y) + al * sdf_at(c, x, y));
                if (d >= 0)
                    continue;
                if (al >= 0.5) {
                    if (!inside_at(c, x, y, &col) && !inside_at(p, x, y, &col))
                        col = near_color(c, x, y);
                } else {
                    if (!inside_at(p, x, y, &col) && !inside_at(c, x, y, &col))
                        col = near_color(p, x, y);
                }
            }
            gcol[(y - qy0) * gw + (x - qx0)] = col;
        }

    /* the cat hanging on a clothesline, in a room or on the title screen gets a one-pixel outline to stand out from the background */
    if (a->key == 0x10000u &&
        (actor_title || cat_on_clothesline() || (room != ROOM_ALLEY && theme_room == room))) {
        static uint8_t line_col;
        if (!line_col)
            line_col = nearest_pal(44, 42, 52);
        for (y = 0; y < gh; y++)
            for (x = 0; x < gw; x++) {
                int sx = bx + qx0 + x, sy = by + qy0 + y;
                if (gcol[y * gw + x] || sx < 0 || sx >= W || sy < 0 || sy >= H)
                    continue;
                if ((x > 0 && gcol[y * gw + x - 1]) || (x < gw - 1 && gcol[y * gw + x + 1]) ||
                    (y > 0 && gcol[(y - 1) * gw + x]) || (y < gh - 1 && gcol[(y + 1) * gw + x]))
                    frame[sy * W + sx] = line_col;
            }
    }
    for (y = 0; y < gh; y++)
        for (x = 0; x < gw; x++) {
            int sx = bx + qx0 + x, sy = by + qy0 + y;
            if (gcol[y * gw + x] && sx >= 0 && sx < W && sy >= 0 && sy < H)
                frame[sy * W + sx] = gcol[y * gw + x];
        }
    a->dx0 = bx + qx0 - 1; a->dy0 = by + qy0 - 1;      /* including the outline */
    a->dx1 = bx + qx1 + 1; a->dy1 = by + qy1 + 1;
}

/* ---------------------------------------------------------------------------
 *  Before composing the screen: rectangles to repaint because of actors this time (only changed areas are painted)
 *  Adds both the area drawn last frame and the area that may be drawn this time (between the displayed and true
 *  positions).
 * ------------------------------------------------------------------------- */
void actor_prepare(double now)
{
    int i, y;

    for (i = 0; i < 3; i++) {
        band_t *b = &bands[i];
        if (theme_room == ROOM_ALLEY && b->dt > 0 && b->t > 0 &&
            now - b->t < b->dt * 1.1 + 34000.0)
            for (y = b->y0; y < b->y0 + 16; y++)
                vram_dirty_span(y, 0, W - 1);       /* scrolling clothesline strip */
    }
    for (i = 0; i < MAX_ACT; i++) {
        actor_t *a = &actors[i];
        int bx0, by0, bx1, by1;

        if (!a->used)
            continue;
        if (a->dx1 >= a->dx0)                       /* area drawn last frame */
            for (y = a->dy0; y <= a->dy1; y++)
                vram_dirty_span(y, a->dx0, a->dx1);
        if (!a->count && !(!a->raw && a->cur.n && now - a->t_gone < GRACE))
            continue;
        if (a->raw) {
            bx0 = a->bx0; by0 = a->by0;
            bx1 = a->bx1; by1 = a->by1;
        } else {
            snap_t *c = &a->cur, *p = &a->prev;
            double lo = a->dispx < c->ax ? a->dispx : c->ax;
            double hi = a->dispx > c->ax ? a->dispx : c->ax;
            double vlo = a->dispy < c->ay ? a->dispy : c->ay;
            double vhi = a->dispy > c->ay ? a->dispy : c->ay;
            int sx0 = c->x0, sy0 = c->y0, sx1 = c->x0 + c->w, sy1 = c->y0 + c->h;
            if (p->n) {
                if (p->x0 < sx0) sx0 = p->x0;
                if (p->y0 < sy0) sy0 = p->y0;
                if (p->x0 + p->w > sx1) sx1 = p->x0 + p->w;
                if (p->y0 + p->h > sy1) sy1 = p->y0 + p->h;
            }
            bx0 = (int)lo + sx0 - 4;
            by0 = (int)vlo + sy0 - 4;
            bx1 = (int)hi + sx1 + 4;
            by1 = (int)vhi + sy1 + 4;
        }
        if (bx1 < bx0)
            continue;
        if (by0 < 0) by0 = 0;
        if (by1 > H - 1) by1 = H - 1;
        for (y = by0; y <= by1; y++)
            vram_dirty_span(y, bx0, bx1);
    }
}

void actor_compose(uint8_t *frame, double now)
{
    int order[MAX_ACT], n = 0, i, j;

    compose_bands(frame, now);
    for (i = 0; i < MAX_ACT; i++) {
        actor_t *a = &actors[i];
        /* between erase and redraw (the original's flicker) keep showing the previous shape */
        if (a->used && (a->count || (!a->raw && a->cur.n && now - a->t_gone < GRACE)))
            order[n++] = i;
    }
    /* in drawing order (later drawn is on top) */
    for (i = 1; i < n; i++)
        for (j = i; j > 0 && actors[order[j - 1]].seq > actors[order[j]].seq; j--) {
            int t = order[j];
            order[j] = order[j - 1];
            order[j - 1] = t;
        }
    for (i = 0; i < MAX_ACT; i++)
        if (actors[i].used)
            actors[i].dx1 = actors[i].dy1 = -1;
    for (i = 0; i < n; i++)
        compose_actor(frame, now, order[i]);
    busy_check(now);
}
