/* ============================================================================
 *  swvga.c  -  개선판 화면 (SOPVGA.EXE)
 * ----------------------------------------------------------------------------
 *  게임 규칙은 원판과 똑같이 돌고(CGA 화면 흉내도 그대로 - 충돌 판정이 그
 *  그림을 쓰기 때문이다), 보이는 화면만 이 파일이 따로 그린다.
 *
 *  - 게임은 초당 9.1 프레임으로 움직이지만 화면은 수직 귀선(초당 70번)마다
 *    새로 그린다.  프레임이 끝날 때마다 객체 위치를 적어 두고(vga_capture),
 *    그 사이에는 지난 프레임과 이번 프레임 위치를 이어서(보간) 그린다.
 *    그래서 한 프레임에 몇 점씩 뛰던 것이 매끄럽게 흐른다.  같은 칸이 다른
 *    객체로 새로 쓰였거나 너무 멀리 뛰었으면 잇지 않는다.
 *  - 하늘 그라데이션, 해, 구름과 먼 산(화면보다 천천히 흐른다), 풀과 흙으로
 *    채운 땅.  원본의 흰 땅 선 대신이다.  구덩이도 그대로 파인다.
 *  - 원본 그림(2비트)을 모양 그대로 쓰고 편과 종류마다 색만 새로 입혔다.
 *    사람 편은 올리브색, 컴퓨터 편은 붉은 복엽기.
 *  - 폭발에는 불꽃이 번진다.
 *  - 아래 계기판: 점수, 목숨/연료/폭탄/총알 막대, 지형 지도(지금 화면 자리 표시).
 *  - 타이틀, 메뉴, 끝, 승리 글은 한글 (hanfont.c).
 * ========================================================================== */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "sw.h"
#include "swvga.h"
#include "hanfont.h"

unsigned char vbuf[64000];
unsigned char vpal[256][3];

#define HUDTOP      181             /* 계기판 첫 줄 (그 위가 하늘과 땅) */
#define PX(x, y)    vbuf[(y) * 320 + (x)]

/* ---- 팔레트 자리 ------------------------------------------------------------ */
enum {
    P_BLACK = 0, P_WHITE, P_TEXT, P_TEXTDIM, P_SHADOW, P_GOLD, P_RED, P_KEY,
    P_PANEL = 8,                    /* 8..11 계기판 (윗줄 밝게 -> 어둡게) */
    P_MAPBG = 12, P_MAPGRND, P_MAPEDGE, P_MAPVIEW,
    P_SKY = 16,                     /* 16..63 하늘 (위 -> 아래) */
    P_MOUNT = 64,                   /* 64..67 먼 산 */
    P_CLOUD = 68,                   /* 68..71 구름 (밝게 -> 그늘) */
    P_SUN = 72,                     /* 72..75 해 */
    P_GRASS = 80,                   /* 80..83 풀 */
    P_EARTH = 84,                   /* 84..99 흙 (얕게 -> 깊게) */
    P_LOOK = 100,                   /* 100.. 그림 색 (종류마다 4칸: 색1 색2 색3, 넷째는 쓰지 않는다) */
    P_FIRE = 180,                   /* 180..187 불꽃 (희게 -> 붉게 -> 검게) */
    P_SMOKE = 188,                  /* 188..191 연기 */
    P_SHOT = 192, P_SHOTT,
    P_GLIVES = 194, P_GFUEL, P_GBOMB, P_GSHOT, P_GEMPTY, P_GLOW,
    P_BOX = 200,                    /* 200..203 메뉴 상자 */
};

enum { L_PLANE1, L_PLANE2, L_TARG1, L_TARG2, L_DEBRIS1, L_DEBRIS2, L_BOMB, L_OX, L_BIRD, NLOOK };

/* 그림 색 (8비트 RGB) - 원본 CGA 색 1, 2, 3 자리에 입힐 색 (넷째는 쓰지 않는다) */
static const unsigned char lookrgb[NLOOK][4][3] = {
    { {150, 160, 80}, {84, 62, 30}, {250, 240, 210}, {28, 26, 18} },     /* 사람 비행기 */
    { {215, 52, 40}, {250, 206, 64}, {44, 32, 32}, {30, 14, 12} },      /* 컴퓨터 비행기 */
    { {176, 164, 122}, {96, 116, 54}, {242, 236, 220}, {34, 32, 26} },  /* 사람 편 표적 */
    { {184, 118, 96}, {176, 38, 30}, {70, 56, 56}, {34, 22, 20} },      /* 컴퓨터 편 표적 */
    { {120, 128, 66}, {250, 150, 40}, {255, 232, 150}, {30, 26, 18} },  /* 파편 (사람 편) */
    { {170, 44, 36}, {250, 150, 40}, {255, 232, 150}, {30, 14, 12} },   /* 파편 (컴퓨터 편) */
    { {70, 72, 78}, {110, 112, 120}, {196, 198, 206}, {24, 24, 28} },   /* 폭탄 */
    { {70, 48, 30}, {150, 96, 54}, {246, 242, 232}, {36, 24, 14} },     /* 소 */
    { {40, 38, 44}, {40, 38, 44}, {54, 52, 60}, {0, 0, 0} },            /* 새 */
};

/* ---- 상태 기록 ---------------------------------------------------------------- */
struct snap {
    unsigned gen;
    short x, y, dx, dy, type, state, clr, w, h, life, orient, owner;
    const unsigned char *sym;
    unsigned char drawn;
};

static struct snap prv[MAX_OBJS], cur[MAX_OBJS];
static unsigned gens[MAX_OBJS];
static unsigned char order[MAX_OBJS];
static int norder, havecap;
static short camprv, camcur;

#define MAXFLASH 16
static struct { short x, y, t, big; } flash[MAXFLASH];

static int state;                   /* 0 없음, 1 타이틀, 2 게임 */
static int menu;
static unsigned long vframes;       /* 그린 횟수 (타이틀 움직임) */

/* 먼 산, 구름 */
static unsigned char mounth[1024];
#define NCLOUD 7
static const short cloudx[NCLOUD] = {20, 120, 230, 330, 420, 520, 600};
static const short cloudy[NCLOUD] = {30, 58, 22, 46, 70, 34, 56};
static const short cloudw[NCLOUD] = {34, 24, 42, 30, 20, 38, 26};

/* 느린 기계(486)를 위해 점마다 하던 계산을 처음에 한 번 표로 (그림은 똑같다) */
#define EARTHD 200                      /* 땅 겉에서 깊이 0..199 */
static unsigned char earthtex[MAX_X][EARTHD];   /* 땅 한 줄(세로)의 색 */
static unsigned char mountcol[256];             /* 산 꼭대기에서 깊이별 색 */
static unsigned char cloudimg[NCLOUD][15][85];  /* 구름 (0 은 빈 곳) */
static unsigned char sunimg[25][25];            /* 해 (0 은 빈 곳) */
static unsigned char maph[158];                 /* 계기판 지도 높이 (게임 프레임마다) */
static unsigned char hudbuf[(200 - HUDTOP) * 320];  /* 그려 둔 계기판 */
static unsigned hudkey = ~0u, capcount;         /* 계기판을 그린 때 (게임 프레임, 깜박임) */

static unsigned char earthpix(int wx, int d)
{
    unsigned n;

    if (d < 2)
        return P_GRASS;
    if (d < 4)
        return P_GRASS + 1;
    if (d < 5)
        return P_GRASS + 2;
    n = (unsigned)(wx * 2654435761u + (d >> 1) * 40503u) >> 29;
    d = (d - 5) / 5 + (int)(n & 1) - (n == 7);
    return (unsigned char)(P_EARTH + (d < 0 ? 0 : d > 15 ? 15 : d));
}

static void maketables(void)
{
    int i, x, y, d, cw;

    for (x = 0; x < MAX_X; ++x)
        for (d = 0; d < EARTHD; ++d)
            earthtex[x][d] = earthpix(x, d);
    for (d = 0; d < 256; ++d)
        mountcol[d] = (unsigned char)(P_MOUNT + (d < 2 ? 0 : d < 10 ? 1 : d < 26 ? 2 : 3));
    for (y = -12; y <= 12; ++y)
        for (x = -12; x <= 12; ++x) {
            d = x * x + y * y;
            sunimg[y + 12][x + 12] = (unsigned char)(d > 144 ? 0 : d <= 49 ? P_SUN : d <= 90 ? P_SUN + 1 : P_SUN + 2);
        }
    for (i = 0; i < NCLOUD; ++i) {
        cw = cloudw[i];
        for (y = -7; y <= 7; ++y)
            for (x = -cw; x <= cw; ++x) {
                /* 둥근 덩어리 세 개를 겹친 모양 */
                double u = (double)x / cw, v = (double)y / 7.0, b1, b2, b3;
                b1 = (u + 0.35) * (u + 0.35) * 2.2 + (v + 0.1) * (v + 0.1);
                b2 = (u - 0.3) * (u - 0.3) * 2.6 + (v + 0.25) * (v + 0.25) * 1.2;
                b3 = u * u + v * v * 2.0;
                cloudimg[i][y + 7][x + cw] = (unsigned char)(b1 < 0.55 || b2 < 0.45 || b3 < 0.9
                    ? P_CLOUD + (y < -2 ? 0 : y < 2 ? 1 : y < 5 ? 2 : 3) : 0);
            }
    }
}

static void setrgb(int i, int r, int g, int b)
{
    vpal[i][0] = (unsigned char)(r >> 2);
    vpal[i][1] = (unsigned char)(g >> 2);
    vpal[i][2] = (unsigned char)(b >> 2);
}

static void ramp(int i, int n, const int a[3], const int b[3])
{
    int k;

    for (k = 0; k < n; ++k)
        setrgb(i + k, a[0] + (b[0] - a[0]) * k / (n - 1), a[1] + (b[1] - a[1]) * k / (n - 1),
               a[2] + (b[2] - a[2]) * k / (n - 1));
}

void vga_init(void)
{
    static const int skytop[3] = {46, 92, 176}, skyhor[3] = {196, 222, 244};
    static const int earth0[3] = {128, 94, 58}, earth1[3] = {64, 44, 30};
    static const int fire0[3] = {255, 250, 220}, fire1[3] = {120, 20, 10};
    static const int sm0[3] = {90, 90, 96}, sm1[3] = {176, 176, 182};
    int i, k;

    memset(vpal, 0, sizeof vpal);
    setrgb(P_WHITE, 255, 255, 255);
    setrgb(P_TEXT, 252, 244, 214);
    setrgb(P_TEXTDIM, 176, 178, 170);
    setrgb(P_SHADOW, 18, 18, 28);
    setrgb(P_GOLD, 255, 214, 90);
    setrgb(P_RED, 236, 72, 56);
    setrgb(P_KEY, 255, 238, 150);
    setrgb(P_PANEL, 132, 140, 156);
    setrgb(P_PANEL + 1, 58, 64, 76);
    setrgb(P_PANEL + 2, 44, 48, 58);
    setrgb(P_PANEL + 3, 30, 33, 41);
    setrgb(P_MAPBG, 22, 30, 40);
    setrgb(P_MAPGRND, 58, 104, 58);
    setrgb(P_MAPEDGE, 112, 172, 100);
    setrgb(P_MAPVIEW, 214, 212, 170);
    ramp(P_SKY, 48, skytop, skyhor);
    setrgb(P_MOUNT, 150, 176, 212);
    setrgb(P_MOUNT + 1, 128, 154, 194);
    setrgb(P_MOUNT + 2, 112, 138, 180);
    setrgb(P_MOUNT + 3, 100, 126, 168);
    setrgb(P_CLOUD, 255, 255, 255);
    setrgb(P_CLOUD + 1, 240, 244, 250);
    setrgb(P_CLOUD + 2, 214, 224, 238);
    setrgb(P_CLOUD + 3, 190, 204, 226);
    setrgb(P_SUN, 255, 252, 230);
    setrgb(P_SUN + 1, 255, 240, 170);
    setrgb(P_SUN + 2, 250, 234, 190);
    setrgb(P_GRASS, 126, 196, 76);
    setrgb(P_GRASS + 1, 92, 168, 60);
    setrgb(P_GRASS + 2, 68, 134, 48);
    setrgb(P_GRASS + 3, 90, 96, 46);
    ramp(P_EARTH, 16, earth0, earth1);
    for (i = 0; i < NLOOK; ++i)
        for (k = 0; k < 4; ++k)
            setrgb(P_LOOK + i * 4 + k, lookrgb[i][k][0], lookrgb[i][k][1], lookrgb[i][k][2]);
    setrgb(P_FIRE, 255, 250, 220);
    setrgb(P_FIRE + 1, 255, 236, 120);
    setrgb(P_FIRE + 2, 255, 190, 60);
    setrgb(P_FIRE + 3, 250, 130, 30);
    setrgb(P_FIRE + 4, 220, 70, 20);
    setrgb(P_FIRE + 5, 160, 36, 16);
    setrgb(P_FIRE + 6, 90, 30, 22);
    setrgb(P_FIRE + 7, 60, 50, 48);
    (void)fire0;
    (void)fire1;
    ramp(P_SMOKE, 4, sm0, sm1);
    setrgb(P_SHOT, 255, 246, 150);
    setrgb(P_SHOTT, 214, 170, 70);
    setrgb(P_GLIVES, 170, 182, 90);
    setrgb(P_GFUEL, 250, 176, 50);
    setrgb(P_GBOMB, 150, 160, 186);
    setrgb(P_GSHOT, 246, 236, 170);
    setrgb(P_GEMPTY, 20, 22, 28);
    setrgb(P_GLOW, 255, 255, 255);
    setrgb(P_BOX, 16, 22, 38);
    setrgb(P_BOX + 1, 110, 130, 170);
    setrgb(P_BOX + 2, 34, 44, 70);

    for (i = 0; i < 1024; ++i) {            /* 먼 산: 사인 셋을 겹친다 (1024 칸마다 되풀이) */
        double t = i * 6.283185307 / 1024.0;
        mounth[i] = (unsigned char)(52 + 14 * sin(t * 3) + 8 * sin(t * 7 + 1.3) + 4 * sin(t * 17 + 0.4));
    }
    maketables();
    han_load("HSMALL.FNT", "ESMALL.FNT");
}

/* ---- 게임 상태를 적는다 --------------------------------------------------------- */
void vga_alloc(int index)
{
    ++gens[index];
}

static void addflash(int x, int y, int big)
{
    int i;

    for (i = 0; i < MAXFLASH; ++i)
        if (flash[i].t <= 0) {
            flash[i].x = (short)x;
            flash[i].y = (short)y;
            flash[i].t = (short)(big ? 16 : 11);
            flash[i].big = (short)big;
            return;
        }
}

void vga_capture(void)
{
    OBJECTS *ob;
    struct snap *s;
    unsigned char flashed[MAX_OBJS];
    int i;

    memcpy(prv, cur, sizeof cur);
    camprv = havecap ? camcur : displx;
    camcur = displx;
    memset(flashed, 0, sizeof flashed);
    for (i = 0; i < MAX_OBJS; ++i)
        cur[i].drawn = 0;
    norder = 0;
    for (ob = objtop; ob; ob = ob->ob_next) {
        i = ob->ob_index;
        s = &cur[i];
        s->gen = gens[i];
        s->x = ob->ob_x;
        s->y = ob->ob_y;
        s->dx = ob->ob_dx;
        s->dy = ob->ob_dy;
        s->type = ob->ob_type;
        s->state = ob->ob_state;
        s->clr = ob->ob_clr;
        s->w = ob->ob_symwdt;
        s->h = ob->ob_symhgt;
        s->life = ob->ob_life;
        s->orient = ob->ob_orient;
        s->owner = ob->ob_owner ? ob->ob_owner->ob_index : -1;
        s->sym = ob->ob_newsym;
        s->drawn = (unsigned char)(ob->ob_drawflg != 0);
        order[norder++] = (unsigned char)i;
        /* 새 파편이 생겼으면 주인 자리에 불꽃 한 번 */
        if (ob->ob_type == EXPLOSION && (prv[i].gen != s->gen || prv[i].type != EXPLOSION)
            && ob->ob_owner && !flashed[ob->ob_owner->ob_index]) {
            OBJECTS *o = ob->ob_owner;
            flashed[o->ob_index] = 1;
            addflash(o->ob_x + o->ob_symwdt / 2, o->ob_y - o->ob_symhgt / 2,
                     o->ob_type == TARGET && o->ob_orient == 2 ? 2 : o->ob_type == TARGET);
        }
    }
    for (i = 0; i < 158; ++i) {         /* 지도: 땅 19 칸 = 한 점, 높이 13 = 한 점 */
        int wx, mh = 0;
        for (wx = i * 19; wx < i * 19 + 19 && wx < MAX_X; ++wx)
            if (ground[wx] > mh)
                mh = ground[wx];
        maph[i] = (unsigned char)(mh / 13);
    }
    ++capcount;
    havecap = 1;
}

/* ---- 그리기 기본 ------------------------------------------------------------------ */
static void hline(int x0, int x1, int y, int c)
{
    if (y < 0 || y >= 200)
        return;
    if (x0 < 0)
        x0 = 0;
    if (x1 > 319)
        x1 = 319;
    if (x0 <= x1)
        memset(&PX(x0, y), c, x1 - x0 + 1);
}

static void rect(int x0, int y0, int x1, int y1, int c)
{
    int y;

    for (y = y0; y <= y1; ++y)
        hline(x0, x1, y, c);
}

static void pset(int x, int y, int c, int ymax)
{
    if (x >= 0 && x < 320 && y >= 0 && y <= ymax)
        PX(x, y) = (unsigned char)c;
}

static int spix(const unsigned char *sym, int w, int x, int y)
{
    return (sym[y * (w >> 2) + (x >> 2)] >> (6 - 2 * (x & 3))) & 3;
}

/* 원본 그림(2비트)을 모양 그대로 색만 look 으로 바꿔서.
   컴퓨터 편(편 2)은 원본이 색 3 을 지우므로(cgamask) 그 점은 찍지 않는다 */
static void drawspr(const unsigned char *sym, int w, int h, int sx, int sy, int look, int ymax, int team2)
{
    int base = P_LOOK + look * 4, x, y, c;

    if (sx + w < 0 || sx > 319 || sy + h < 0 || sy > ymax)
        return;
    for (y = 0; y < h; ++y)
        for (x = 0; x < w; ++x)
            if ((c = spix(sym, w, x, y)) != 0 && !(team2 && c == 3))
                pset(sx + x, sy + y, base + c - 1, ymax);
}

/* ---- 배경 ------------------------------------------------------------------------ */
static void drawsky(int cam, int bottom)
{
    int y, x, i, k, n, x0, x1;
    unsigned char *p;
    const unsigned char *c;

    for (y = 0; y < bottom; ++y)
        memset(&PX(0, y), P_SKY + y * 47 / 180, 320);
    /* 해 */
    for (y = 0; y < 25; ++y)
        for (x = 0; x < 25; ++x)
            if (sunimg[y][x])
                PX(250 + x, 22 + y) = sunimg[y][x];
    /* 먼 산 (0.35 배로 흐른다) */
    k = (int)(cam * 0.35);
    for (x = 0; x < 320; ++x) {
        n = mounth[(k + x) & 1023];
        p = &PX(x, bottom - n);
        for (i = 0; i < n; ++i, p += 320)
            *p = mountcol[i];
    }
    /* 구름 (0.2 배로) */
    for (i = 0; i < NCLOUD; ++i) {
        int cx = ((cloudx[i] - (int)(cam * 0.2)) % 640 + 640) % 640 - 120;
        int cw = cloudw[i];
        x0 = cx - cw < 0 ? -cx : -cw;
        x1 = cx + cw > 319 ? 319 - cx : cw;
        for (y = 0; y < 15; ++y) {
            c = cloudimg[i][y] + cw;
            p = &PX(cx, cloudy[i] - 7 + y);
            for (x = x0; x <= x1; ++x)
                if (c[x])
                    p[x] = c[x];
        }
    }
}

/* 땅: 풀 두 겹, 그 아래는 깊이에 따라 흙 */
static void drawground(const unsigned char *gr, int cam, int bottom)
{
    int sx, y, top, wx, h, n;
    unsigned char *p;
    const unsigned char *c;

    for (sx = 0; sx < 320; ++sx) {
        wx = cam + sx;
        h = (wx >= 0 && wx < MAX_X) ? gr[wx] : 0;
        top = 199 - h;
        if (top < 0)
            top = 0;
        n = bottom - top;
        p = &PX(sx, top);
        if (wx >= 0 && wx < MAX_X) {
            c = earthtex[wx];
            for (y = 0; y < n; ++y, p += 320)
                *p = c[y];
        } else
            for (y = 0; y < n; ++y, p += 320)
                *p = earthpix(wx, y);
    }
}

/* ---- 객체 --------------------------------------------------------------------------- */
static int lookof(const struct snap *s)
{
    int t2 = s->clr == 2;

    switch (s->type) {
    case PLANE:
        return t2 ? L_PLANE2 : L_PLANE1;
    case BOMB:
        return L_BOMB;
    case TARGET:
        return t2 ? L_TARG2 : L_TARG1;
    case EXPLOSION:
        return t2 ? L_DEBRIS2 : L_DEBRIS1;
    case OX:
        return L_OX;
    default:
        return L_BIRD;
    }
}

static void drawobjects(double frac, int cam)
{
    int n, i, x, y;
    struct snap *s, *p;

    for (n = 0; n < norder; ++n) {
        i = order[n];
        s = &cur[i];
        if (!s->drawn)
            continue;
        p = &prv[i];
        x = s->x;
        y = s->y;
        if (p->drawn && p->gen == s->gen && abs(s->x - p->x) < 64 && abs(s->y - p->y) < 64) {
            x = p->x + (int)floor((s->x - p->x) * frac + 0.5);
            y = p->y + (int)floor((s->y - p->y) * frac + 0.5);
        }
        x -= cam;
        y = 199 - y;
        if (s->w == 1 && s->h == 1) {       /* 점 객체 */
            /* 원본처럼 점 하나 - 총알은 밝은 노랑, 연기는 회색 */
            pset(x, y, s->type == SHOT ? P_SHOT : P_SMOKE + 1, HUDTOP - 1);
            continue;
        }
        if ((uintptr_t)s->sym < 0x100)
            continue;
        drawspr(s->sym, s->w, s->h, x, y, lookof(s), HUDTOP - 1, s->clr == 2);
    }
}

static void drawflashes(int cam, int advance)
{
    int i, x, y, r, rr, dx, dy, t, c;

    for (i = 0; i < MAXFLASH; ++i) {
        if ((t = flash[i].t) <= 0)
            continue;
        r = flash[i].big == 2 ? 20 - t : flash[i].big ? 16 - t : 11 - t;   /* 커진다 */
        r = r * (flash[i].big == 2 ? 3 : 2) / 2 + 2;
        x = flash[i].x - cam;
        y = 199 - flash[i].y;
        for (dy = -r; dy <= r; ++dy)
            for (dx = -r; dx <= r; ++dx) {
                rr = dx * dx + dy * dy;
                if (rr > r * r)
                    continue;
                c = P_FIRE + (rr * 4 / (r * r + 1)) + (t < 6 ? 6 - t : 0);
                if (c > P_FIRE + 7)
                    continue;
                if (((dx * 7 + dy * 13 + t) & 3) == 0 && rr > r * r / 2)
                    continue;               /* 가장자리를 성기게 */
                pset(x + dx, y + dy, c, HUDTOP - 1);
            }
        if (advance)
            --flash[i].t;
    }
}

/* ---- 계기판 ---------------------------------------------------------------------- */
static void icon(int x, int y, const char *rows, int c)
{
    int r, k;

    for (r = 0; rows[r * 6]; ++r)
        for (k = 0; k < 5; ++k)
            if (rows[r * 6 + k] == '#')
                pset(x + k, y + r, c, 199);
}

static void bar(int x, int y, int val, int max, int c)
{
    int w = 36, f = max > 0 ? val * w / max : 0;

    if (f < 0)
        f = 0;
    if (f > w)
        f = w;
    rect(x, y, x + w - 1, y + 2, P_GEMPTY);
    if (f)
        rect(x, y, x + f - 1, y + 2, c);
}

static void drawhud(void)
{
    OBJECTS *pl = &objects[player];
    char buf[16];
    int x, c, h, i;

    hline(0, 319, HUDTOP, P_PANEL);
    for (i = HUDTOP + 1; i < 200; ++i)
        hline(0, 319, i, P_PANEL + 1 + (i - HUDTOP - 1) * 3 / 19);

    /* 점수 */
    han_draw(vbuf, 5, 185, "점수", P_TEXTDIM, 1);
    sprintf(buf, "%d", objects[0].ob_score);
    han_draw(vbuf, 32, 185, buf, P_TEXT, 1);

    /* 목숨, 연료, 폭탄, 총알 */
    icon(96, 182, "#...#\0#####\0.#.#.\0", P_GLIVES);
    bar(103, 182, maxcrash - pl->ob_crashcnt, maxcrash, P_GLIVES);
    icon(96, 186, "..#..\0.###.\0.###.\0", P_GFUEL);
    bar(103, 186, pl->ob_life, 9000, P_GFUEL);
    icon(96, 190, ".##..\0#####\0.##..\0", P_GBOMB);
    bar(103, 190, pl->ob_bombs, 5, P_GBOMB);
    icon(96, 194, "#.#.#\0#.#.#\0", P_GSHOT);
    bar(103, 194, pl->ob_rounds, 200, P_GSHOT);

    /* 지도: 땅 19 칸 = 한 점, 높이 13 = 한 점 */
    rect(147, 182, 313, 198, P_MAPBG);
    for (x = 0; x < 158; ++x) {
        h = maph[x];
        for (i = 0; i <= h && i < 15; ++i)
            pset(150 + x, 197 - i, i == h || i == 14 ? P_MAPEDGE : P_MAPGRND, 199);
    }
    i = displx / 19;
    hline(150 + i, 150 + i + 16, 183, P_MAPVIEW);
    hline(150 + i, 150 + i + 16, 197, P_MAPVIEW);
    for (x = 184; x < 197; ++x) {
        pset(150 + i, x, P_MAPVIEW, 199);
        pset(150 + i + 16, x, P_MAPVIEW, 199);
    }
    for (i = 0; i < norder; ++i) {
        struct snap *s = &cur[order[i]];
        if (s->state >= FINISHED)
            continue;
        x = 150 + s->x / 19;
        h = 197 - s->y / 13;
        if (h < 183)
            h = 183;
        switch (s->type) {
        case TARGET:
            c = P_LOOK + (s->clr == 2 ? L_TARG2 : L_TARG1) * 4;
            pset(x, h, c, 197);
            pset(x + 1, h, c, 197);
            break;
        case PLANE:
            c = order[i] == player ? ((vframes >> 3) & 1 ? P_WHITE : P_GOLD) : P_RED;
            pset(x, h, c, 197);
            pset(x + 1, h, c, 197);
            pset(x, h - 1, c, 197);
            pset(x + 1, h - 1, c, 197);
            break;
        case BOMB:
            pset(x, h, P_TEXT, 197);
            break;
        }
    }
}

/* ---- 메뉴 상자 -------------------------------------------------------------------- */
static void box(int x0, int y0, int x1, int y1)
{
    int y, x;

    for (y = y0; y <= y1; ++y)
        for (x = x0; x <= x1; ++x)
            if (((x + y) & 1) || y == y0 || y == y1)
                PX(x, y) = P_BOX;
    hline(x0, x1, y0, P_BOX + 1);
    hline(x0, x1, y1, P_BOX + 1);
    for (y = y0; y <= y1; ++y) {
        PX(x0, y) = P_BOX + 1;
        PX(x1, y) = P_BOX + 1;
    }
}

static void keyline(int x, int y, const char *key, const char *text)
{
    han_shadow(vbuf, x, y, key, P_KEY, P_SHADOW, 1);
    han_shadow(vbuf, x + 16, y, text, P_TEXT, P_SHADOW, 1);
}

/* ---- 타이틀 --------------------------------------------------------------------------- */
static void drawtitle(void)
{
    unsigned t = (unsigned)vframes;
    int cam = (int)((t / 3) % 3600), a;

    cam = 300 + (cam < 1800 ? cam : 3600 - cam);    /* 300..2100 을 천천히 오간다 */

    drawsky(cam, 200);
    music_poll();
    drawground(orground, cam, 200);
    music_poll();
    /* 비행기 한 대가 오르내리며 난다 */
    a = (int)(sin(t / 40.0) * 2.2);
    drawspr(swplnsym[0][(a + 16) % 16], 16, 16, 70 + (int)(sin(t / 97.0) * 30),
            104 - (int)(sin(t / 40.0 - 1.2) * 14), L_PLANE1, 199, 0);
    drawspr(swplnsym[0][(16 - a) % 16], 16, 16, 240 + (int)(sin(t / 83.0 + 2) * 24),
            118 - (int)(sin(t / 47.0 + 0.5) * 10), L_PLANE2, 199, 1);

    han_center(vbuf, 160, 12, "소프위드", P_TEXT, P_SHADOW, 3);
    han_center(vbuf, 160, 52, "SOPWITH 2   BMB 컴퓨사이언스", P_GOLD, P_SHADOW, 1);

    if (menu == 1) {
        box(84, 72, 236, 112);
        keyline(98, 78, "S", "혼자 날기");
        keyline(98, 94, "C", "컴퓨터와 겨루기");
    } else if (menu == 2) {
        box(64, 70, 256, 136);
        keyline(78, 76, "1", "조이스틱 + IBM 자판");
        keyline(78, 91, "2", "조이스틱 + 다른 자판");
        keyline(78, 106, "3", "IBM 자판");
        keyline(78, 121, "4", "다른 자판");
    }
    box(6, 139, 313, 181);
    han_draw(vbuf, 12, 141, "화살표  위아래 기수  오른쪽 빠르게  왼쪽 느리게", P_TEXT, 1);
    han_draw(vbuf, 12, 154, ". 뒤집기  스페이스 쏘기  B 폭탄  H 기지로", P_TEXT, 1);
    han_draw(vbuf, 12, 167, "S 소리  Esc 끝내기", P_TEXT, 1);
    han_center(vbuf, 160, 186, "VGA 개선판   MIN IN HAK 2026", P_TEXTDIM, P_SHADOW, 1);
}

/* ---- 한 장 그리기 ---------------------------------------------------------------------- */
void vga_render(double frac)
{
    int cam;

    ++vframes;
    if (frac < 0)
        frac = 0;
    if (frac > 1)
        frac = 1;
    if (state == 1) {
        drawtitle();
        return;
    }
    if (state != 2 || !havecap) {
        memset(vbuf, 0, sizeof vbuf);
        return;
    }
    cam = camcur;
    if (abs(camcur - camprv) < 64)
        cam = camprv + (int)floor((camcur - camprv) * frac + 0.5);
    /* 배경음악: 게임 중 행진곡, 이기면 팡파르, 지면 끝 곡 (swopl.c) */
    music_want(endsts[player] == WINNER ? MUS_WIN : endsts[player] == LOSER ? MUS_OVER : MUS_FLY);
    drawsky(cam, HUDTOP);
    music_poll();                       /* 느린 기계에서 음악 박자가 흔들리지 않게 그리는 틈틈이 */
    drawground(ground, cam, HUDTOP);
    music_poll();
    drawobjects(frac, cam);
    drawflashes(cam, 1);
    /* 계기판은 게임 프레임마다(와 내 비행기 점이 깜박일 때) 한 번 그려 두고 베낀다 */
    if (hudkey != (capcount << 1 | ((vframes >> 3) & 1))) {
        hudkey = capcount << 1 | ((vframes >> 3) & 1);
        drawhud();
        memcpy(hudbuf, &PX(0, HUDTOP), sizeof hudbuf);
    } else
        memcpy(&PX(0, HUDTOP), hudbuf, sizeof hudbuf);

    if (endsts[player] == LOSER)
        han_center(vbuf, 160, 58, "게임 끝", P_RED, P_SHADOW, 3);
    else if (endsts[player] == WINNER) {
        han_center(vbuf, 160, 50, "승리!", P_GOLD, P_SHADOW, 3);
        han_center(vbuf, 160, 92, "다음 판은 더 어렵습니다", P_TEXT, P_SHADOW, 1);
    }
}

void vga_title(void)
{
    state = 1;
    menu = 0;
}

void vga_menu(int which)
{
    state = 1;
    menu = which;
}

void vga_gamestart(void)
{
    state = 2;
    havecap = 0;
    memset(prv, 0, sizeof prv);
    memset(cur, 0, sizeof cur);
    memset(flash, 0, sizeof flash);
    norder = 0;
}

#ifdef SW_BENCH
#include <time.h>
/* 시험: 부분마다 걸린 시간 (preview.exe, SW_BENCH=프레임) */
void vga_bench(void)
{
    int i, n = 2000, cam = camcur;
    clock_t t;

#define B(name, stmt) t = clock(); for (i = 0; i < n; ++i) { stmt; } \
    fprintf(stderr, "%-10s %7.1f us\n", name, (double)(clock() - t) * 1e6 / CLOCKS_PER_SEC / n)
    B("sky", drawsky(cam, HUDTOP));
    B("ground", drawground(ground, cam, HUDTOP));
    B("objects", drawobjects(0.5, cam));
    B("flashes", drawflashes(cam, 0));
    B("hud", drawhud());
    B("render", vga_render(0.5));
    B("copy", memcpy(vbuf + 1, vbuf, 63999));
}
#endif
