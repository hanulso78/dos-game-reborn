/* ============================================================================
 *  scvga.c  -  Space Commanders 256색 개선판: CGA 화면을 VGA 모드 13h 로 다시 그린다
 * ----------------------------------------------------------------------------
 *  원판은 CGA 320x200 4색에 그림(스프라이트)을 rep movsb 로 자료 세그먼트에서 바로 옮겨 그린다.
 *  그래서 CGA 바이트마다 '어디서 왔나' 꼬리표를 적어 두면 (movs 원본 = 그림 자료의 자리),
 *  점마다 그 그림의 몇째 줄 몇째 점인지 알 수 있다 -> tools/mkvga.py 가 미리 칠한 256색 그림.
 *
 *  꼬리표 (CGA 바이트마다 16비트)
 *     0            꼬리표 없음 (지우기, 알 수 없는 쓰기) -> 기본 재질 (화면 위치로 음영)
 *     1..1FFF      movs 로 옮긴 그림 자료의 자리 (자료 세그먼트 오프셋)
 *     T_STAR       제목의 반짝이는 별 (12FC / 132A)
 *     T_FILL       제목 번개 띠 (1346)
 *     T_TEXT|속성  BIOS 글자
 *  116F (그림 다시 칠하기) 는 꼬리표를 그대로 두고 CGA 값만 바꾼다 -> 그림은 CGA 값별로 칠해 둔다.
 *
 *  CGA 0 (바탕색) 점은 우주 배경.  바탕색 레지스터(3D9 의 아래 4비트)가 검정이면 보랏빛 우주,
 *  파랑이면 푸른 우주, 그 밖 (배가 터질 때 번쩍임) 은 그 색으로 물든 우주 (팔레트 0..47 만 바꾼다).
 *  팔레트 선택(3D9 비트5)/흑백 모드 5 에 따라 그림 색 벌이 바뀐다 (원판도 판마다 팔레트를 바꾼다).
 * ========================================================================== */
#include <string.h>
#include "cpu.h"
#include "plat.h"
#include "scvga.h"

extern const uint8_t scv_pal[768];
extern const uint8_t scv_bgpal[2][144];
extern const uint8_t scv_backdrop[64000];
extern const uint8_t scv_base[3][4];
extern const int scv_nspr;
extern const uint16_t scv_spr_off[];
extern const uint8_t scv_spr_w[];
extern const uint8_t scv_spr_h[];
extern const uint32_t scv_spr_art[];
extern const uint8_t scv_art[];

#define DSLIN ((uint32_t)(LOADSEG + 0x013D) * 16)
#define T_STAR 0x8000
#define T_FILL 0x8100
#define T_TEXT 0x8200

enum { CTX_NONE, CTX_KEEP, CTX_STAR, CTX_FILL, CTX_TEXT };

int scvga_on;
uint32_t vga_src;
static uint16_t tag[0x4000];
static uint8_t dirty[0x4000];
static uint16_t dlist[0x4000];
static int ndirty, full;
static int ctx, text_attr;
static uint8_t fb[64000];
static uint8_t rowdirty[200];
static uint8_t pal[768];
static uint32_t palgen = 1;
static int cur_bg = -1, cur_ps = -1;
/* 자료 오프셋 -> 그림 (번호+1), 그 그림 안의 줄/바이트 */
static uint8_t off_spr[0x2000];
static uint8_t off_row[0x2000];
static uint8_t off_col[0x2000];

static const uint8_t cga16[16][3] = {{0, 0, 0}, {0, 0, 170}, {0, 170, 0}, {0, 170, 170}, {170, 0, 0}, {170, 0, 170},
    {170, 85, 0}, {170, 170, 170}, {85, 85, 85}, {85, 85, 255}, {85, 255, 85}, {85, 255, 255}, {255, 85, 85},
    {255, 85, 255}, {255, 255, 85}, {255, 255, 255}};

int scvga_load(const char *path)
{
    int i;
    (void)path;
    memset(off_spr, 0, sizeof off_spr);
    for (i = 0; i < scv_nspr; i++) {
        int w = scv_spr_w[i], h = scv_spr_h[i], y, x;
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                int o = scv_spr_off[i] + 4 + y * w + x;
                if (o < 0x2000) {
                    off_spr[o] = (uint8_t)(i + 1);
                    off_row[o] = (uint8_t)y;
                    off_col[o] = (uint8_t)x;
                }
            }
    }
    memcpy(pal, scv_pal, 768);
    scvga_on = 1;
    full = 1;
    return 1;
}

static void mark(uint32_t o)
{
    if (!dirty[o]) {
        dirty[o] = 1;
        dlist[ndirty++] = (uint16_t)o;
    }
}

void trk_wb(uint32_t a, uint8_t v)
{
    uint32_t o = a - 0xB8000u;
    uint16_t t;
    if (vga_src) {
        uint32_t s = vga_src - DSLIN;
        t = (uint16_t)(s < 0x2000 ? s : 0);
    } else {
        switch (ctx) {
        case CTX_KEEP:
            /* 다시 칠하기: 그림 꼬리표는 그대로.  글자 칸은 판(꼬리표 없음)으로 -> 제목 상표 띠가 한 색 네모로 */
            t = tag[o] >= T_TEXT ? 0 : tag[o];
            break;
        case CTX_STAR: t = T_STAR; break;
        case CTX_FILL: t = T_FILL; break;
        case CTX_TEXT: t = (uint16_t)(T_TEXT | (text_attr & 0xFF)); break;
        default: t = 0;
        }
    }
    if (M[a] != v || tag[o] != t) {
        M[a] = v;
        tag[o] = t;
        if (scvga_on)
            mark(o);
    }
}

void scvga_hook(uint32_t at)
{
    switch (at) {
    case 0x01195: ctx = CTX_KEEP; break;
    case 0x01318:
    case 0x0133b: ctx = CTX_STAR; break;
    case 0x01351: ctx = CTX_FILL; break;
    default: ctx = CTX_NONE;
    }
}

void scvga_text(int attr)
{
    if (attr < 0)
        ctx = CTX_NONE;
    else {
        ctx = CTX_TEXT;
        text_attr = attr;
    }
}

void scvga_mode(int mode)
{
    (void)mode;
    full = 1;
}

/* 지금 팔레트 선택 (0/1, 흑백 모드 5 는 2) 과 바탕색 */
static int pal_sel(void)
{
    return sc_vmode == 5 ? 2 : (sc_cga_color >> 5) & 1;
}

/* 배경 별 반짝임: 팔레트 48..63 을 틱에 따라 밝게/어둡게 (1/14 초마다) */
static void twinkle(void)
{
    static const uint8_t wave[16] = {10, 12, 14, 15, 16, 15, 14, 12, 10, 8, 6, 5, 4, 5, 6, 8};
    static uint32_t cur_ph = 0xFFFFFFFF;
    uint32_t ph = sc_ticks >> 6;
    int i, k;
    if (ph == cur_ph)
        return;
    cur_ph = ph;
    for (i = 0; i < 16; i++) {
        int f = wave[(ph + i * 5 + (i >> 2)) & 15];
        for (k = 0; k < 3; k++)
            pal[(48 + i) * 3 + k] = (uint8_t)(scv_pal[(48 + i) * 3 + k] * f / 16);
    }
    palgen++;
}

static void update_palette(void)
{
    int bg = sc_cga_color & 15, i;
    twinkle();
    if (bg == cur_bg)
        return;
    cur_bg = bg;
    if (bg == 0 || bg == 1)
        memcpy(pal, scv_bgpal[bg], 144);
    else
        for (i = 0; i < 48; i++) {
            /* 번쩍임: 검정 우주를 그 CGA 색으로 물들인다 */
            int k;
            for (k = 0; k < 3; k++) {
                int c = scv_bgpal[0][i * 3 + k] + (cga16[bg][k] * (40 + i)) / 110;
                pal[i * 3 + k] = (uint8_t)(c > 255 ? 255 : c);
            }
        }
    palgen++;
}

/* 한 점: CGA 값 v, 꼬리표 t, 그 바이트 안 k 번째 점, 화면 (x, y) */
static uint8_t shade(int v, uint16_t t, int k, int x, int y, int ps)
{
    int lvl;
    if (!v)
        return scv_backdrop[y * 320 + x];
    if (t && t < 0x2000) {
        int i = off_spr[t];
        if (i) {
            int s = i - 1, w = scv_spr_w[s], h = scv_spr_h[s];
            return scv_art[scv_spr_art[s] + ((uint32_t)((ps * 3 + v - 1) * h + off_row[t]) * w + off_col[t]) * 4 + k];
        }
        lvl = 11;
    } else if (t >= T_TEXT) {
        /* 글자: 8줄 칸 안에서 위가 밝게 */
        static const uint8_t tl[8] = {15, 14, 13, 12, 11, 10, 9, 8};
        return (uint8_t)(scv_base[ps][v] + tl[y & 7]);
    } else if (t == T_STAR) {
        return (uint8_t)(scv_base[ps][v] + 15 - ((x ^ y) & 3));
    } else if (t == T_FILL) {
        lvl = 6 + (x * 9) / 320 + ((y & 1) ? 0 : 1);
        return (uint8_t)(scv_base[ps][v] + (lvl > 15 ? 15 : lvl));
    } else
        lvl = 13 - (y % 50) / 8;        /* 꼬리표 없음: 판 모양 음영 */
    return (uint8_t)(scv_base[ps][v] + lvl);
}

/* 제목 화면 아래 한 줄: 개선판 표시 (원판 "by XDF" 그림이 있을 때만, 원판 점 위에는 안 쓴다) */
#define CREDIT_Y 191
#define CREDIT_TAG 0x15C4               /* 15C0 그림의 첫 자료 바이트 = B800:1B2A 의 꼬리표 */
static const char credit_txt[] = "VGA REMASTER BY IN-HAK MIN";
static int credit_on;
extern const uint8_t sc_romfont[1024];

static int credit_px(int x, int y)
{
    int c = x >> 3, g = y - CREDIT_Y;
    if (!credit_on || g < 0 || g > 7 || c >= (int)sizeof credit_txt - 1)
        return 0;
    return (sc_romfont[(uint8_t)credit_txt[c] * 8 + g] >> (7 - (x & 7))) & 1;
}

static void draw_byte(uint32_t o, int ps)
{
    int y = (int)((o & 0x1FFF) / 80) * 2 + (o >= 0x2000), xb = (int)(o & 0x1FFF) % 80, k;
    uint8_t b, *d;
    if (y >= 200)
        return;
    b = M[0xB8000 + o];
    d = fb + y * 320 + xb * 4;
    for (k = 0; k < 4; k++) {
        int v = (b >> (6 - 2 * k)) & 3;
        if (!v && credit_px(xb * 4 + k, y))
            d[k] = (uint8_t)(64 + 3 * 16 + 13 - (y - CREDIT_Y));        /* 금빛, 위가 밝게 */
        else
            d[k] = shade(v, tag[o], k, xb * 4 + k, y, ps);
    }
    rowdirty[y] = 1;
}

static void credit_check(void)
{
    int on = tag[0x1B2A] == CREDIT_TAG, y;
    uint32_t o;
    if (on == credit_on)
        return;
    credit_on = on;
    for (y = CREDIT_Y; y < CREDIT_Y + 8; y++)
        for (o = 0; o < 80; o++)
            mark((uint32_t)(y & 1) * 0x2000 + (uint32_t)(y >> 1) * 80 + o);
}

static int compose(void)
{
    int ps = pal_sel(), i, any = 0;
    update_palette();
    credit_check();
    if (ps != cur_ps) {
        cur_ps = ps;
        full = 1;
    }
    if (full) {
        uint32_t o;
        for (o = 0; o < 0x4000; o++) {
            if ((o & 0x1FFF) >= 8000)
                continue;
            draw_byte(o, ps);
            dirty[o] = 0;
        }
        ndirty = 0;
        full = 0;
        return 1;
    }
    for (i = 0; i < ndirty; i++) {
        draw_byte(dlist[i], ps);
        dirty[dlist[i]] = 0;
        any = 1;
    }
    ndirty = 0;
    return any;
}

int scvga_present(uint8_t *dst)
{
    int y, any;
    uint32_t g = palgen;
    compose();
    any = g != palgen;
    for (y = 0; y < 200; y++)
        if (rowdirty[y]) {
            memcpy(dst + y * 320, fb + y * 320, 320);
            rowdirty[y] = 0;
            any = 1;
        }
    return any;
}

void scvga_frame(uint8_t *dst)
{
    compose();
    memcpy(dst, fb, 64000);
    memset(rowdirty, 0, sizeof rowdirty);
}

const uint8_t *scvga_palette(void)
{
    update_palette();
    return pal;
}

uint32_t scvga_palgen(void)
{
    update_palette();
    return palgen;
}
