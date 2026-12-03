/* vga_ui.c - 개선판: 로더 화면(메뉴, 그림 목록, 조작 키, 속성, 알림)을 256색으로
 *
 * 로더는 원본 그대로 BGI 로 cga[] 에 4 색으로 그린다 (원본과 점 단위로 같다).
 * 보여 줄 때 그 4 색의 뜻을 읽어 다시 칠한다 (CGAC0: 1 연초록, 2 연빨강, 3 노랑):
 *   0 바탕      -> 위에서 아래로 짙은 남색-보라 그러데이션, 글자 그림자, 금테 둘레 은은한 빛,
 *                  빨간 선택 네모 안은 붉은 빛
 *   1 글자      -> 초록 단계 (획 위쪽 밝게).  한 줄 거의 다 1 이면 "띠" -> 초록 그러데이션 띠,
 *                  띠 위의 0 (글자) 은 짙은 초록
 *   2 빨강      -> 빨강 단계, 긴 가로줄로 된 네모는 선택 표시로 보고 안을 채운다
 *   3 노랑 선   -> 금빛
 * 팔레트: 176..190 은 게임 글자 단계 (vgadata.c), 192..255 는 여기서 (편집기에서는 흙이 쓴다).
 */
#include <string.h>
#include "dig.h"
#include "vga.h"

#define BG0      192        /* 192..223 바탕 32 단계 */
#define BAR0     224        /* 224..231 띠 */
#define SEL0     232        /* 232..239 선택 칸 안 */
#define SHADOW   248
#define GLOW     249        /* 금테 둘레 */
#define BARTXT   250
#define REDGLOW  251
#define G_(s)    (176 + (s))        /* 초록 0..4 */
#define R_(s)    (181 + (s))        /* 빨강 */
#define Y_(s)    (186 + (s))        /* 금 */

static u8 px[200][320];

static void rgb(u8 *pal, int i, int r, int g, int b)
{
    pal[i * 3] = r >> 2;
    pal[i * 3 + 1] = g >> 2;
    pal[i * 3 + 2] = b >> 2;
}

static int lerp(int a, int b, int t, int n)
{
    return a + (b - a) * t / n;
}

void vga_uipalette(u8 *pal)
{
    int i;
    for (i = 0; i < 32; i++)            /* #070a20 -> #1a0c2c */
        rgb(pal, BG0 + i, lerp(7, 26, i, 31), lerp(10, 12, i, 31), lerp(32, 44, i, 31));
    for (i = 0; i < 8; i++)             /* 띠: 위 밝은 초록 -> 아래 짙은 초록 */
        rgb(pal, BAR0 + i, lerp(150, 20, i, 7), lerp(240, 110, i, 7), lerp(120, 30, i, 7));
    for (i = 0; i < 8; i++)             /* 선택 칸: 붉은 빛 */
        rgb(pal, SEL0 + i, lerp(96, 40, i, 7), lerp(24, 8, i, 7), lerp(40, 30, i, 7));
    rgb(pal, SHADOW, 0, 0, 6);
    rgb(pal, GLOW, 60, 44, 24);
    rgb(pal, BARTXT, 4, 36, 10);
    rgb(pal, REDGLOW, 70, 14, 20);
}

struct rect { int l, t, r, b; };

/* 빨간 긴 가로줄 두 개와 세로줄 둘로 된 네모 찾기 */
static int findrects(struct rect *rc, int max)
{
    int n = 0, y, x, y2;
    for (y = 0; y < 200 && n < max; y++)
        for (x = 0; x < 320; x++) {
            int l = x, r;
            if (px[y][x] != 2 || (x > 0 && px[y][x - 1] == 2))
                continue;
            for (r = x; r + 1 < 320 && px[y][r + 1] == 2; r++)
                ;
            x = r;
            if (r - l < 16 || (y > 0 && px[y - 1][l] == 2))
                continue;
            for (y2 = y + 4; y2 < 200; y2++) {
                int k, ok = 1;
                if (px[y2][l] != 2 || px[y2][r] != 2)
                    break;
                for (k = l; k <= r && ok; k++)
                    ok = px[y2][k] == 2;
                if (ok) {
                    if (n < max) {
                        rc[n].l = l; rc[n].t = y; rc[n].r = r; rc[n].b = y2;
                        n++;
                    }
                    break;
                }
            }
        }
    return n;
}

void vga_uiview(u8 *out, int editor)
{
    static u8 barrow[200];
    static signed char bartop[200], barh[200];
    struct rect rc[8];
    int nrc, x, y, i;

    for (y = 0; y < 200; y++) {
        const u8 *src = cga + (y & 1) * 0x2000 + (y >> 1) * 80;
        int n1 = 0;
        for (x = 0; x < 80; x++) {
            u8 b = src[x];
            px[y][x * 4] = b >> 6;
            px[y][x * 4 + 1] = (b >> 4) & 3;
            px[y][x * 4 + 2] = (b >> 2) & 3;
            px[y][x * 4 + 3] = b & 3;
        }
        for (x = 0; x < 320; x++)
            n1 += px[y][x] == 1;
        barrow[y] = !editor && n1 >= 200;
    }
    for (y = 0; y < 200; y++) {         /* 띠마다 위 끝과 높이 */
        if (barrow[y] && (y == 0 || !barrow[y - 1])) {
            int e = y;
            while (e + 1 < 200 && barrow[e + 1])
                e++;
            for (i = y; i <= e; i++) {
                bartop[i] = y > 127 ? 127 : y;
                barh[i] = e - y + 1 > 127 ? 127 : e - y + 1;
            }
        }
    }
    nrc = editor ? 0 : findrects(rc, 8);

    for (y = 0; y < 200; y++)
        for (x = 0; x < 320; x++) {
            int c = px[y][x];
            int up = y > 0 ? px[y - 1][x] : 0, dn = y < 199 ? px[y + 1][x] : 0;
            int lf = x > 0 ? px[y][x - 1] : 0, rt = x < 319 ? px[y][x + 1] : 0;
            u8 o;
            switch (c) {
            case 1:
                if (barrow[y]) {
                    int t = (y - bartop[y]) * 8 / (barh[y] ? barh[y] : 1);
                    o = BAR0 + (t > 7 ? 7 : t);
                } else
                    o = up != 1 ? G_(4) : dn != 1 ? G_(2) : G_(3);
                break;
            case 2:
                o = (lf == 2 && rt == 2) || (up == 2 && dn == 2) ? R_(3) : up != 2 ? R_(4) : dn != 2 ? R_(1) : R_(3);
                break;
            case 3:
                o = up != 3 && dn != 3 && lf == 3 ? Y_(3) : Y_(4);
                break;
            default:
                if (editor) {
                    o = 0;
                    break;
                }
                if (barrow[y]) {
                    o = BARTXT;
                    break;
                }
                o = BG0 + y * 32 / 200;
                for (i = 0; i < nrc; i++)
                    if (x > rc[i].l && x < rc[i].r && y > rc[i].t && y < rc[i].b) {
                        o = SEL0 + (y - rc[i].t) * 8 / (rc[i].b - rc[i].t + 1);
                        break;
                    }
                if (i < nrc)
                    break;
                if (x > 0 && y > 0 && (px[y - 1][x - 1] == 1 || px[y - 1][x - 1] == 2) && !barrow[y - 1])
                    o = SHADOW;
                else if (up == 3 || dn == 3 || lf == 3 || rt == 3)
                    o = GLOW;
                else if (up == 2 || dn == 2 || lf == 2 || rt == 2)
                    o = REDGLOW;
                break;
            }
            out[y * 320 + x] = o;
        }
}
