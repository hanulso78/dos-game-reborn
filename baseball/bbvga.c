/* ============================================================================
 *  bbvga.c  -  256색 개선판: CGA 4색 화면을 점마다 '무엇이 그렸나' 로 다시 칠한다
 * ----------------------------------------------------------------------------
 *  옮긴 코드는 원판 그대로 CGA 값(0..3)을 그린다.  여기서는 그 옆에 그림자층을 둔다:
 *  CGA 점 하나마다 16비트 = 256색 번호(8) | 그 색을 칠할 때의 CGA 값(2) | 쓸모 있음(1).
 *  그림자층은 CGA 화면(B800)과 BALL 의 자료 세그먼트(10000-2FFFF: 배경 사본 DS:0000,
 *  합성 버퍼 DS:4000, 점수판 그림 DS:8190 ...) 에 있다.
 *
 *    - movs 로 옮기는 바이트: 그림자도 원본 자리에서 옮긴다 (배경 복구, 합성 -> 화면)
 *    - 배경 풀기 (114e:4812 큰 창, 47b1 작은 창) 동안: 그 배경의 256색 그림에서
 *    - 스프라이트 그리기 (114e:4331): 들어올 때 모양의 256색 그림을 목적 버퍼 그림자에 바로
 *      칠하고, 원판이 CGA 바이트를 쓰는 동안은 그림자를 건드리지 않는다.
 *      부른 곳으로 편을 안다: 5f3c/5f95/5ce7 = 수비, 5fee/6047/5c8e = 공격, [a0a4] 로 어느 팀인지 -> 유니폼 색.
 *    - 그 밖의 쓰기: 그림자를 두고 꼬리표로만 가린다 (지우기 루틴은 갈고리로 무효: CTX_CLEAR)
 *  보일 때: 꼬리표 CGA 값이 지금 CGA 값과 같으면 그림 색, 아니면 장면/자리별 대신 색.
 *  -> 무엇을 놓쳐도 화면 모양은 늘 원판과 같다.
 *
 *  BBVGA.DAT (tools/mkvga.py): 팔레트, 장면(대신 색 지도), 배경 그림, 스프라이트 그림, 고정 그림.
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
static uint8_t fb[64000];               /* 합성한 화면 */
static uint8_t rowdirty[200];           /* dst 로 옮길 줄 */
static int recompose = 1;               /* 합성 화면을 통째로 다시 */

/* ---- BBVGA.DAT ---- */
#define MAXPAL 8
#define MAXSCENE 16
static uint8_t pal[MAXPAL][768];
static int npal;
typedef struct {
    uint8_t pal;
    uint8_t reg[25][40];        /* 8x8 칸마다 자리 번호 */
    uint8_t col[16][4];         /* 자리 x CGA 값 -> 대신 색 */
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
    uint8_t w, h, kid;          /* kid: 아이 머리면 0..15 (몸통 살색을 이 아이로), 아니면 FF */
    const uint8_t *px;
} sprart_t;
static sprart_t *sprs;
static int nspr;
typedef struct {
    uint8_t game, layout;       /* layout 0 = 줄마다 bpr 바이트 잇달아, 1 = CGA 두 뱅크 */
    uint32_t lin;
    uint16_t bpr, rows;
    const uint8_t *px;          /* (bpr*4) x rows */
} statart_t;
static statart_t *stats;
static int nstat;
static uint8_t teamlut[2][16];  /* 스프라이트 그림의 F0..FF (유니폼 자리) -> 팀 색 (0 원정, 1 홈) */
static uint8_t skinlut[16][4];  /* F6..F9 (살) -> 아이별 살색 */
static int last_kid;            /* 마지막으로 그린 머리의 아이 (몸통은 머리 다음에 그린다) */
static uint8_t *dat;

static int cur_scene;
static const scene_t *curS = &scenes[0];
static uint32_t palgen = 1;
static int shown_scene = -1;

/* 지금 칠하는 문맥 */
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

/* 선형 주소 -> 그 바이트의 그림자 4 점 (자료 세그먼트 쪽은 BALL 만: SELECT 는 거기에 코드/얼굴 자료가 있다) */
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
    memset(shC, 0, sizeof shC);         /* 모드 바꿈 = 화면 지움 */
    recompose = 1;
}

/* BIOS 글자: 바탕은 투명 (뒤 그림 그대로), 글자 점만 대신 색 (글자색).
   바탕 점은 CGA 로는 검정(0)이 되므로 그림자의 꼬리표만 0 으로 바꿔 색을 지킨다.
   XOR 글자 (속성 80h) 는 바탕 점을 건드리지 않으니 그림자도 그대로 둔다 */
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

/* ---- 화면 바이트 하나 -> 합성 화면 4 점 (써질 때 바로) ---- */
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

/* ---- 쓰기 가로채기 ---- */
static inline void trk_shadow(uint32_t a, uint8_t v, uint8_t old)
{
    uint16_t *e = shp(a);
    int k;
    if (vga_src) {
        uint16_t *s = shp(vga_src);
        vga_src++;              /* movsw 는 두 바이트: 다음 바이트는 원본 다음 자리에서 */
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
                    e[k] = 0;                                          /* 글자 점: 늘 글자색 */
                else if (e[k] & SH_VALID)
                    e[k] = (uint16_t)((e[k] & 0xFF) | SH_VALID);      /* 바탕: 색은 두고 꼬리표만 0 */
            }
        return;
    }
    if (ctx == CTX_BG && ctx_bg) {
        uint32_t o = (a - (a - 0xB8000u < 0x4000u ? 0xB8000u : ctx_base)) & 0x3FFF;   /* 버퍼든 화면이든 CGA 배치 */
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
    /* 그 밖의 쓰기: 그림자는 그대로 둔다.  값이 바뀐 점은 꼬리표가 안 맞아 대신 색이 되고,
       되돌아오면 (깜박임, 지운 뒤 다시 그림) 그림이 다시 보인다 */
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

/* ---- 스프라이트 (114e:4331) ---- */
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
    /* 부른 곳으로 공격(0)/수비(1), [a0a4] = 2 이면 원정(첫 줄 팀) 공격 -> 실제 팀 (0 = 원정, 1 = 홈) */
    /* 오른쪽 창: 5C8E = 위에서 본 타자 (공격), 5CE7 = 마운드의 투수 (수비) */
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
            } else              /* 그림이 없는 모양: 유니폼 / 살 / 검정 (배경 대신 색을 쓰면 번쩍인다) */
                c = d == 3 ? teamlut[side][3] : d == 2 ? skinlut[last_kid][2] : 0;
            e[x & 3] = (uint16_t)(c | ((d == 1 ? 0 : d) << 8) | SH_VALID);
        }
    }
}

/* ---- 갈고리 (tools/vhooks_<game>.txt) ---- */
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

/* SELECT 그림: 종류 2 (RLE) / 3 (얼굴), field = 자료 세그먼트 (DS - LOADSEG) >> 8 */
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
        case 0x4812:            /* 큰 창 배경 풀기 (0c72:SI) */
            ctx = CTX_BG;
            ctx_bg = find_bg(0, SI);
            ctx_base = LIN(SEG(0x20), 0);
#ifdef BBVDBG
            fprintf(stderr, "bg big %04X %s tick %lu\n", SI, ctx_bg ? "ok" : "none", (unsigned long)bb_ticks);
#endif
            break;
        case 0x47B1:            /* 작은 창 배경 풀기 (DS:SI) */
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

/* 한 줄 합성: CGA 바이트 80 개 x 점 4 */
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

/* ---- 보이기: 바뀐 줄만 다시 합성해 dst 에 (full 이면 모든 줄을 dst 로) ---- */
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
