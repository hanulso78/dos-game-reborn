/* ============================================================================
 *  vga.c  -  screen composition for the VGA 256-color version
 * ----------------------------------------------------------------------------
 *  The game logic draws into cga[] exactly like the original, but when displaying, instead of cga[]
 *  a new picture is drawn from the game state (player x/y/pose, ball x/y/spin image).
 *  Only text (BGI outtextxy) and the menu bar are taken from cga[]: the places where cgatag[],
 *  which records who drew each byte, is TG_UI / TG_HILITE.
 *    background -> clouds -> sparkling sea -> waves -> shadows -> players -> ball -> net -> border -> text panel
 *  Clouds, sea and eye blinks move only by the composition count (frames) - the game state is not touched.
 * ========================================================================== */
#include <string.h>
#include <math.h>
#include "vga.h"

u8 cgatag[0x10000];
int vga_court;

static void spr(u8 *fb, const vspr *s, int x, int y)
{
    int i, j;
    x += s->ox;
    y += s->oy;
    for (j = 0; j < s->h; j++) {
        const u8 *p = s->px + j * s->w;
        u8 *d;
        if ((unsigned)(y + j) >= 200)
            continue;
        d = fb + (y + j) * 320;
        for (i = 0; i < s->w; i++)
            if (p[i] && (unsigned)(x + i) < 320)
                d[x + i] = p[i];
    }
}

/* round shadow on the ground (horizontal radius rx, vertical ry) */
static void shadow(u8 *fb, int cx, int cy, int rx, int ry)
{
    int x, y;
    if (rx < 1)
        return;
    for (y = -ry; y <= ry; y++) {
        if ((unsigned)(cy + y) >= 200)
            continue;
        for (x = -rx; x <= rx; x++)
            if (x * x * (2 * ry + 1) * (2 * ry + 1) + 4 * y * y * rx * rx <= rx * rx * (2 * ry + 1) * (2 * ry + 1) &&
                (unsigned)(cx + x) < 320) {
                u8 *d = fb + (cy + y) * 320 + cx + x;
                *d = vga_shade[*d];
            }
    }
}

static u32 ticks;                   /* composition count (70Hz) */

static u32 hash(u32 a, u32 b)
{
    u32 h = a * 0x9E3779B1u ^ b * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}

/* clouds: each drifts right at its own speed and reappears from the left after crossing the right wall */
static void clouds(u8 *fb)
{
    int i, x, y;
    for (i = 0; i < 4; i++) {
        const vspr *c = &vga_spr[VS_CLOUD + i];
        int span = 309 + c->w;
        int left = vga_cloud[i][0] + c->ox + (int)(ticks / (u32)vga_cloud[i][2]);
        int top = vga_cloud[i][1] + c->oy;
        left = ((left - (3 - c->w)) % span + span) % span + (3 - c->w);
        for (y = 0; y < c->h; y++) {
            const u8 *p = c->px + y * c->w;
            if (top + y < 12 || top + y > 198)
                continue;
            for (x = 0; x < c->w; x++) {
                int sx = left + x, sy = top + y, dx, dy, d2;
                static const u8 bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
                if (!p[x] || sx < 4 || sx > 311)
                    continue;
                /* near the sun: half see-through over the sun disc (alternating cloud and sun pixels),
                   inside the halo brighter gold the closer to the sun */
                dx = sx - 62;
                dy = (sy - 58) * 6 / 5;
                d2 = dx * dx + dy * dy;
                if (d2 < 13 * 13) {
                    if ((sx + sy) & 1)
                        continue;                       /* sun shows through */
                    fb[sy * 320 + sx] = vga_cloudlit[p[x]];
                } else if (d2 < 36 * 36) {
                    int d = 13, t;
                    while (d * d < d2)
                        d++;
                    t = (36 - d) * 16 / 23;             /* 0..16 */
                    fb[sy * 320 + sx] = bayer[sy & 3][sx & 3] < t ? vga_cloudlit[p[x]] : p[x];
                } else
                    fb[sy * 320 + sx] = p[x];
            }
        }
    }
}

/* Sea glints.  70 short gold pieces on the golden path below the sun (drawn in the background):
 * each piece fades faint -> bright -> faint over 1..2 seconds while drifting sideways by one or two
 * pixels.  Each time it goes out it gets a new place (narrow and short near the horizon, wide and long in closer water).
 * Outside the path only a few white glints, done the same way. */
static void glints(u8 *fb, int n, int white, u32 salt)
{
    int i, k;
    for (i = 0; i < n; i++) {
        u32 per = 70 + hash(i, salt) % 60;          /* 1..1.9 seconds */
        u32 t = ticks + hash(i, salt + 1) % per;    /* each piece lights up at a different time */
        u32 pos = t % per, h = hash(i + salt, t / per);
        int dy = (int)(h % 21), y = 129 + dy, x, len, lv, tri;
        if (white) {
            x = 6 + (int)((h >> 8) % 300);
            if (x > 62 - 40 && x < 62 + 40)
                continue;                           /* the golden path is handled by the gold pieces */
            len = 1 + (int)((h >> 28) & 1);
        } else {
            int spread = 3 + dy * 3 / 2;           /* sum of two uniform numbers = spread denser in the middle */
            int g = (int)((h >> 8) % 1000) + (int)((h >> 18) % 1000) - 1000;
            x = 62 + g * spread / 1000;
            len = 1 + dy / 5 + (int)((h >> 29) & 1);
        }
        x += (int)(pos * 2 / per) * (((h >> 5) & 1) ? 1 : -1);   /* slow drift */
        tri = (int)(pos * 200 / per);                            /* 0..199 */
        if (tri > 100)
            tri = 200 - tri;                                     /* 0 -> 100 -> 0 */
        lv = tri < 30 ? 0 : tri < 65 ? 1 : 2;
        if (!lv || y >= vga_shore[x] - 1)
            continue;
        for (k = 0; k < len; k++) {
            u8 *p = fb + y * 320 + x + k;
            if (x + k < 4 || x + k > 311)
                continue;
            if (white)
                *p = vga_spark[*p];
            else
                *p = (lv == 2 && k > 0 && k < len - 1) || (lv == 2 && len <= 2) ? vga_glint[*p] : vga_glint2[*p];
        }
    }
}

static void sea(u8 *fb)
{
    glints(fb, 70, 0, 11);
    glints(fb, 14, 1, 71);
}

/* Waves: about every 10 seconds the sea covers a few pixels of sand (white foam at the front) and retreats,
 * leaving wet sand that then dries.  The front ripples slightly differently at each x. */
static void waves(u8 *fb)
{
    const double HALF_PI = 1.5707963267949;
    double ph = (ticks % 700) / 700.0, amp;
    int x, y, rising = ph < 0.4;
    amp = rising ? sin(ph / 0.4 * HALF_PI) : cos((ph - 0.4) / 0.6 * HALF_PI);
    for (x = 4; x <= 311; x++) {
        int sh = vga_shore[x];
        double wob = 0.7 + 0.3 * sin(x / 11.0 + (ticks / 700) * 1.7) + 0.08 * sin(x / 3.0 + ticks * 0.008);
        int front = sh + 1 + (int)(amp * 7.0 * wob + 0.5);
        int top = sh + 1 + (int)(7.0 * wob + 0.5);
        if (!rising && ph < 0.95)                   /* wet sand (where it retreated), drying in patches near the end */
            for (y = front + 1; y <= top; y++) {
                if (ph > 0.75 && (hash(x * 256 + y, ticks / 40) & 3) < (u32)((ph - 0.75) * 20))
                    continue;
                fb[y * 320 + x] = vga_wave[ph < 0.7 ? 4 : 5];
            }
        for (y = sh + 1; y < front; y++)            /* covering water (fainter at the edge) */
            fb[y * 320 + x] = vga_wave[y < front - 2 ? 0 : 1];
        if (front > sh + 1 && (hash(x, ticks / 20) & 7))    /* front foam */
            fb[front * 320 + x] = vga_wave[rising ? 2 : 3];
    }
}

/* Eye blinks: each player once every 2..6 seconds, eyes closed for 6 frames (sometimes twice in a row).
 * Counted separately so the game random number (rnd) is not touched - only the visuals change. */
static int blinking(int p)
{
    static u32 seed = 0x1988u;
    static int wait[2] = { 150, 230 }, shut[2];
    if (shut[p] > 0) {
        shut[p]--;
        if (shut[p] == 0) {
            seed = seed * 1103515245u + 12345u;
            wait[p] = (seed >> 16) % 5 == 0 ? 10 : 140 + (int)((seed >> 16) % 280);
        }
        return 1;
    }
    if (--wait[p] <= 0)
        shut[p] = 6;
    return 0;
}

static int cpix(int x, int y)
{
    return (cga[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)] >> (6 - 2 * (x & 3))) & 3;
}

static int ctag(int x, int y)
{
    return cgatag[(y & 1) * 0x2000 + (y >> 1) * 80 + (x >> 2)];
}

static int is_border(int x, int y)
{
    return (y == 11 || y == 199) ? (x >= 3 && x <= 312) : ((x == 3 || x == 312) && y > 11 && y < 199);
}

/* is the menu bar lit on this row (bar area x 68..D8 is almost all 3) */
static int bar_on(int y)
{
    int x, n = 0;
    for (x = 0x68; x <= 0xd8; x++)
        if (ctag(x, y) == TG_HILITE && cpix(x, y) == 3)
            n++;
    return n > 56;
}

static void ui(u8 *fb)
{
    static u8 on[200][320];
    int x, y, x0 = 320, y0 = 200, x1 = -1, y1 = -1;
    memset(on, 0, sizeof on);
    for (y = 0; y < 200; y++) {
        int hb = -1;
        for (x = 0; x < 320; x++) {
            int t = ctag(x, y), v;
            if (t != TG_UI && t != TG_HILITE)
                continue;
            v = cpix(x, y);
            if (t == TG_UI) {
                if (v && !is_border(x, y))
                    on[y][x] = 1;               /* text */
            } else {
                if (hb < 0)
                    hb = bar_on(y);
                if (hb && x >= 0x68 && x <= 0xd8)
                    on[y][x] = v == 3 ? 2 : 3;  /* bar / text inside bar */
                else if (!hb && v)
                    on[y][x] = 1;
            }
            if (on[y][x] && y > 11 && y < 199) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
        }
    }
    /* if the menu is up (some row has the bar lit), leave one blank line below Exit and show the author */
    for (y = 0x28; y < 0x60; y++)
        if (bar_on(y)) {
            static const char credit[] = "VGA REMASTER IN-HAK MIN";
            int n = (int)sizeof credit - 1, cx = 0xa0 - n * 4, i, j, k;
            for (k = 0; k < n; k++) {
                u8 c = (u8)credit[k];
                const u8 *g = c >= 0x41 && c < 0x7b ? drv_font[c - 0x41] : rom_font[c & 0x7f];
                for (j = 0; j < 8; j++)
                    for (i = 0; i < 8; i++)
                        if (g[j] & (0x80 >> i))
                            on[0x68 + j][cx + k * 8 + i] = 4;
            }
            if (cx < x0) x0 = cx;
            if (cx + n * 8 - 1 > x1) x1 = cx + n * 8 - 1;
            if (0x6f > y1) y1 = 0x6f;
            break;
        }
    /* if there is text inside the court (menu, key redefinition), lay down a dark panel */
    if (x1 >= 0) {
        x0 -= 6; x1 += 6; y0 -= 5; y1 += 5;
        if (x0 < 5) x0 = 5;
        if (x1 > 310) x1 = 310;
        if (y0 < 13) y0 = 13;
        if (y1 > 197) y1 = 197;
        for (y = y0; y <= y1; y++)
            for (x = x0; x <= x1; x++) {
                u8 *d = fb + y * 320 + x;
                if (y == y0 || y == y1 || x == x0 || x == x1)
                    *d = C_BORDER2;
                else
                    *d = C_SHADOW;
            }
    }
    for (y = 0; y < 199; y++)
        for (x = 0; x < 319; x++)
            if ((on[y][x] == 1 || on[y][x] == 4) && !on[y + 1][x + 1])
                fb[(y + 1) * 320 + x + 1] = C_SHADOW;
    for (y = 0; y < 200; y++)
        for (x = 0; x < 320; x++)
            switch (on[y][x]) {
            case 1: fb[y * 320 + x] = y < 11 ? C_WHITE : C_TEXT; break;
            case 2: fb[y * 320 + x] = C_BAR0 + ((((y - 0x28) & 7) * 5) >> 3); break;
            case 3: fb[y * 320 + x] = C_BARTXT; break;
            case 4: fb[y * 320 + x] = C_CREDIT; break;
            }
}

/* Lift the court slightly: the ceiling (y 13) stays, the floor side moves up LIFT pixels (evenly in between).
 * Players, ball, net and shadows are moved by the same rule so where they touch stays the same,
 * and sand shows between the players' feet and the floor line.  Game coordinates are not touched. */
#define LIFT 5
static int lift(int y)
{
    return y - (LIFT * (y - 13) + 82) / 165;
}

void vga_compose(u8 *fb, int playing)
{
    int i, x, y;
    if (!vga_court) {                   /* loading: black screen */
        memset(fb, 0, 64000);
        ui(fb);
        return;
    }
    ticks++;
    memcpy(fb, vga_bg, 64000);
    clouds(fb);
    sea(fb);
    waves(fb);
    /* shadows: smaller the higher the jump (feet = raised floor) */
    for (i = 0; i < 2; i++) {
        int h = 0xad - PY(i);
        shadow(fb, PX(i) + 18, lift(0xad) + 25, 15 - h / 4, 2);
    }
    if (playing) {
        int h = 178 - ball_y, r = 12 - h / 14;
        if (r >= 4)
            shadow(fb, ball_x + 14, lift(0xad) + 25, r, 1 + (h < 60));
    }
    for (i = 0; i < 2; i++)
        spr(fb, &vga_spr[(blinking(i) ? (i ? VS_P2B : VS_P1B) : (i ? VS_P2 : VS_P1)) + (POSE(i) & 3)], PX(i), lift(PY(i)));
    if (playing)
        spr(fb, &vga_spr[VS_BALL + (ball_anim & 3)], ball_x, lift(ball_y));
    spr(fb, &vga_spr[VS_NET], 0x9e, lift(0x67));
    for (x = 3; x <= 312; x++) {        /* court border: drawn last so the players' feet stand on the floor line */
        fb[11 * 320 + x] = C_BORDER;
        fb[199 * 320 + x] = C_BORDER;
    }
    for (y = 11; y <= 199; y++) {
        fb[y * 320 + 3] = C_BORDER;
        fb[y * 320 + 312] = C_BORDER;
    }
    ui(fb);
}
