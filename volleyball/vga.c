/* ============================================================================
 *  vga.c  -  VGA 256색 판 화면 합성
 * ----------------------------------------------------------------------------
 *  게임 논리는 원본과 똑같이 cga[] 에 그리지만, 보여 줄 때는 cga[] 대신 게임
 *  상태(선수 x/y/자세, 공 x/y/도는 그림)로 새 그림을 다시 그린다.
 *  글자(BGI outtextxy)와 메뉴 막대만은 cga[] 에서 가져온다: 바이트마다 누가
 *  그렸는지 적어 둔 cgatag[] 가 TG_UI / TG_HILITE 인 곳.
 *    배경 -> 구름 -> 반짝이는 바다 -> 파도 -> 그림자 -> 선수 -> 공 -> 그물 -> 테두리 -> 글자 판
 *  구름·바다·눈 깜빡임은 합성한 횟수(틀)로만 움직인다 - 게임 상태는 건드리지 않는다.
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

/* 땅 위 둥근 그림자 (가로 반지름 rx, 세로 ry) */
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

static u32 ticks;                   /* 합성한 횟수 (70Hz) */

static u32 hash(u32 a, u32 b)
{
    u32 h = a * 0x9E3779B1u ^ b * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}

/* 구름: 저마다 다른 빠르기로 오른쪽으로 흘러가고, 오른쪽 벽을 넘으면 왼쪽에서 다시 */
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
                /* 해 가까이: 해 원판 위에선 반쯤 비치고 (구름 점과 해 점을 엇갈려),
                   햇무리 안에선 해에 가까울수록 금빛으로 밝게 */
                dx = sx - 62;
                dy = (sy - 58) * 6 / 5;
                d2 = dx * dx + dy * dy;
                if (d2 < 13 * 13) {
                    if ((sx + sy) & 1)
                        continue;                       /* 해가 비친다 */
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

/* 바다 반짝임.  해 아래 금빛 길(배경에 그려 둠) 위에 짧은 금빛 조각 70 개:
 * 조각마다 1..2 초 동안 옅게 -> 밝게 -> 옅게 켜졌다 꺼지고, 그동안 옆으로 한두 점
 * 흘러간다.  꺼질 때마다 새 자리 (수평선 가까이는 좁고 짧게, 가까운 물은 넓고 길게).
 * 길 밖 바다에는 흰 반짝임 몇 개만 같은 식으로. */
static void glints(u8 *fb, int n, int white, u32 salt)
{
    int i, k;
    for (i = 0; i < n; i++) {
        u32 per = 70 + hash(i, salt) % 60;          /* 1..1.9 초 */
        u32 t = ticks + hash(i, salt + 1) % per;    /* 조각마다 켜지는 때가 다르다 */
        u32 pos = t % per, h = hash(i + salt, t / per);
        int dy = (int)(h % 21), y = 129 + dy, x, len, lv, tri;
        if (white) {
            x = 6 + (int)((h >> 8) % 300);
            if (x > 62 - 40 && x < 62 + 40)
                continue;                           /* 금빛 길은 금빛 조각이 맡는다 */
            len = 1 + (int)((h >> 28) & 1);
        } else {
            int spread = 3 + dy * 3 / 2;           /* 두 고른 수의 합 = 가운데가 잦은 퍼짐 */
            int g = (int)((h >> 8) % 1000) + (int)((h >> 18) % 1000) - 1000;
            x = 62 + g * spread / 1000;
            len = 1 + dy / 5 + (int)((h >> 29) & 1);
        }
        x += (int)(pos * 2 / per) * (((h >> 5) & 1) ? 1 : -1);   /* 천천히 흘러감 */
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

/* 파도: 약 10 초마다 바닷물이 모래를 몇 점 덮었다가 (앞머리 흰 거품) 빠지고,
 * 빠진 자리에 젖은 모래가 남았다가 마른다.  앞머리는 x 마다 조금씩 다르게 출렁인다. */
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
        if (!rising && ph < 0.95)                   /* 젖은 모래 (빠진 자리), 끝 무렵엔 드문드문 마른다 */
            for (y = front + 1; y <= top; y++) {
                if (ph > 0.75 && (hash(x * 256 + y, ticks / 40) & 3) < (u32)((ph - 0.75) * 20))
                    continue;
                fb[y * 320 + x] = vga_wave[ph < 0.7 ? 4 : 5];
            }
        for (y = sh + 1; y < front; y++)            /* 덮인 물 (가장자리는 옅게) */
            fb[y * 320 + x] = vga_wave[y < front - 2 ? 0 : 1];
        if (front > sh + 1 && (hash(x, ticks / 20) & 7))    /* 앞머리 거품 */
            fb[front * 320 + x] = vga_wave[rising ? 2 : 3];
    }
}

/* 눈 깜빡임: 선수마다 2..6 초에 한 번, 6 틀 동안 감는다 (가끔 두 번 잇달아).
 * 게임 난수(rnd)는 건드리지 않게 따로 셈한다 - 보이는 것만 바뀐다. */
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

/* 메뉴 막대가 켜진 줄인가 (막대 자리 x 68..D8 이 거의 다 3) */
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
                    on[y][x] = 1;               /* 글자 */
            } else {
                if (hb < 0)
                    hb = bar_on(y);
                if (hb && x >= 0x68 && x <= 0xd8)
                    on[y][x] = v == 3 ? 2 : 3;  /* 막대 / 막대 속 글자 */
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
    /* 메뉴가 떠 있으면 (막대가 켜진 줄이 있다) Exit 아래 한 줄 비우고 만든 사람 */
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
    /* 코트 안에 글자가 있으면 (메뉴, 키 바꾸기) 어두운 판을 깐다 */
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

/* 코트를 위로 살짝: 천장(y 13)은 그대로, 바닥 쪽은 LIFT 점 위로 (그 사이는 고르게).
 * 선수·공·그물·그림자가 같은 규칙으로 옮겨져 서로 닿는 자리는 그대로이고,
 * 선수 발밑과 바닥 선 사이에 모래가 보인다.  게임 좌표는 건드리지 않는다. */
#define LIFT 5
static int lift(int y)
{
    return y - (LIFT * (y - 13) + 82) / 165;
}

void vga_compose(u8 *fb, int playing)
{
    int i, x, y;
    if (!vga_court) {                   /* 불러오는 중: 검은 화면 */
        memset(fb, 0, 64000);
        ui(fb);
        return;
    }
    ticks++;
    memcpy(fb, vga_bg, 64000);
    clouds(fb);
    sea(fb);
    waves(fb);
    /* 그림자: 높이 뛸수록 작게 (발밑 = 들어 올린 바닥) */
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
    for (x = 3; x <= 312; x++) {        /* 코트 테두리: 선수 발이 바닥 선 위에 서게 맨 나중에 */
        fb[11 * 320 + x] = C_BORDER;
        fb[199 * 320 + x] = C_BORDER;
    }
    for (y = 11; y <= 199; y++) {
        fb[y * 320 + 3] = C_BORDER;
        fb[y * 320 + 312] = C_BORDER;
    }
    ui(fb);
}
