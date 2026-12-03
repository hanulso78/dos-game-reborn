/* ld_edit.c - 로더의 그림(판) 편집기 (원본 09F2) 와 칸 그리기 (0A92, 0BAD..0D38)
 *
 * 한 판은 15 x 10 칸 (줄 우선), 칸 하나는 20 x 18 점.
 * 칸 (x, y) 의 왼쪽 위는 (x*20+4, y*18+16), 둘레 4 점은 흙 테두리.
 * 칸 글자: ' ' 흙, 'H' 가로 굴, 'V' 세로 굴, 'S' 둥근 굴 ("Sphere"),
 *          'C' 에메랄드, 'B' 금 자루 (판마다 7 개까지).
 * 오른쪽 (x 313) 에 판 번호 1..8 이 세로로 있고 지금 판은 색 3 이다.
 *
 * 편집 (edit = 1): 칸마다 십자 커서가 깜박인다.
 *   화살표/Home/End/PgUp/PgDn  커서 옮기기
 *   F1 G   금 자루      F2 E  에메랄드     F5 H  가로 굴
 *   F6 V   세로 굴      F8 S  둥근 굴      빈칸  흙으로 지우기
 *   1..8   판 바꾸기 (지금 판이면 커서를 처음 자리 (7,9) 로)
 *   ESC F10 Alt-X  끝.  고친 것이 있으면 1 을 돌려준다.
 * 보기 (edit = 0): 판 번호가 깜박이고 위/아래, 1..8 로 판을 넘긴다.
 */
#include <string.h>
#include "dig.h"
#include "ld.h"
#include "bgi.h"

/* 판 lev (1..8) 의 칸 (x, y).  그림 버퍼의 0002 부터 판마다 150 바이트 */
#define CELL(pic, lev, x, y)  ((pic)[2 + ((lev) - 1) * 150 + (y) * 15 + (x)])

/* ---- 그림 자료 (모듈마다의 데이터 세그먼트) ---- */

/* 1E67:0002 에메랄드 20 x 18 (2 = 그리지 않음) */
static const u8 emerald_bmp[18 * 20] = {
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,
    2,2,2,2,0,0,1,1,1,1,1,1,1,0,0,2,2,2,2,2,
    2,2,2,0,0,1,1,1,1,1,1,1,1,1,0,0,2,2,2,2,
    2,2,0,0,1,1,3,1,1,1,1,1,1,1,1,0,0,2,2,2,
    2,2,2,0,0,1,1,3,1,1,1,1,0,1,0,0,2,2,2,2,
    2,2,2,2,0,0,1,1,3,1,1,0,1,0,0,2,2,2,2,2,
    2,2,2,2,2,0,0,1,1,1,0,1,0,0,2,2,2,2,2,2,
    2,2,2,2,2,2,0,0,1,1,1,0,0,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,0,0,1,0,0,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,0,0,0,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
};

/* 1E7D:000A 금 자루 20 x 18 (0 과 3 만 그린다) */
static const u8 bag_bmp[18 * 20] = {
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,0,0,0,0,0,0,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,0,3,3,3,3,0,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,0,3,3,0,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,0,0,3,3,3,3,0,0,2,2,2,2,2,2,
    2,2,2,2,2,0,3,3,3,3,3,3,3,3,0,2,2,2,2,2,
    2,2,2,2,0,3,3,3,3,0,0,3,3,3,3,0,2,2,2,2,
    2,2,2,0,3,3,0,0,0,0,0,0,0,0,3,3,0,2,2,2,
    2,2,0,3,3,0,0,3,3,0,0,3,3,3,3,3,3,0,2,2,
    2,2,0,3,3,0,0,0,0,0,0,0,0,0,0,3,3,0,2,2,
    2,2,0,3,3,3,3,3,3,0,0,3,3,0,0,3,3,0,2,2,
    2,2,0,3,3,0,0,3,3,0,0,3,3,0,0,3,3,0,2,2,
    2,2,0,3,3,3,0,0,0,0,0,0,0,0,3,3,3,0,2,2,
    2,2,2,0,3,3,3,3,3,0,0,3,3,3,3,3,0,2,2,2,
    2,2,2,2,0,0,3,3,3,3,3,3,3,3,0,0,2,2,2,2,
    2,2,2,2,2,2,0,0,0,0,0,0,0,0,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
};

/* 1E94:0002 둥근 굴 바탕 (getimage, 가리킴은 1E94:0066) */
static u8 hole_img[100];

/* 1E9A:000A 흙 무늬: 판마다 4 줄, 줄마다 점 색 (0 에서 줄 처음으로 돈다) */
static const u8 dirt_pat[8 * 4 * 11] = {
    2,2,3,3,3,3,3,3,2,2,0,
    3,2,2,3,3,3,3,2,2,3,0,
    3,3,2,2,3,3,2,2,3,3,0,
    3,3,3,2,2,2,2,3,3,3,0,
    1,1,2,2,1,1,2,2,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    2,2,1,1,2,2,1,1,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    2,2,3,3,2,2,3,3,0,0,0,
    3,2,2,3,3,2,2,3,0,0,0,
    3,3,2,2,3,3,2,2,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
    1,1,3,3,3,3,3,3,1,1,0,
    3,1,1,3,3,3,3,1,1,3,0,
    3,3,1,1,3,3,1,1,3,3,0,
    3,3,3,1,1,1,1,3,3,3,0,
    2,2,3,3,3,3,3,3,2,2,0,
    3,1,1,3,3,3,3,1,1,3,0,
    3,3,2,2,3,3,2,2,3,3,0,
    3,3,3,1,1,1,1,3,3,3,0,
    1,1,2,2,1,1,2,2,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    1,1,2,2,1,1,2,2,0,0,0,
    2,1,1,2,2,1,1,2,0,0,0,
    2,2,3,3,2,2,3,3,0,0,0,
    3,1,1,3,3,1,1,3,0,0,0,
    3,3,1,1,3,3,1,1,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
    3,3,2,2,3,3,2,2,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
    2,2,3,3,2,2,3,3,0,0,0,
    2,3,3,2,2,3,3,2,0,0,0,
};

/* 1E9A:016A 판마다 왼쪽 테두리 무늬의 시작 자리 (+4) */
static const u8 dirt_x0[8] = { 10, 8, 8, 10, 10, 8, 8, 8 };

/* 1E9A:0172 칸 안 줄 -> 무늬 줄 (짝수 칸 줄 / 홀수 칸 줄: 18 줄이라 두 줄 어긋난다) */
static const u8 dirt_row[2][18] = {
    { 0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1 },
    { 2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3 },
};

/* 1E9A:0196, 1E9A:01FA 흙 칸 한 개 (짝/홀 줄), 가리킴은 1E9A:025E */
static u8 dirt_tile[2][100];

/* 1EC0:0006 가로 굴 가장자리 (0 인 점을 검게) */
static const u8 htun_bmp[18 * 20] = {
    2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,
    0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,0,0,2,2,
};
static const int htun_rows[3] = { 0, 16, 17 };   /* 1EC0:016E 볼 줄 */
static u8 htun_img[100];                          /* 1EC0:0174 (가리킴 1EC0:01D8) */

/* 1EDD:000C 세로 굴 가장자리 */
static const u8 vtun_bmp[18 * 20] = {
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
    2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,
};
static const int vtun_cols[4] = { 0, 1, 18, 19 };  /* 1EDD:0174 볼 칸 */
static u8 vtun_img[100];                           /* 1EDD:017C (가리킴 1EDD:01E0) */

/* 0A92:0003 오른쪽의 판 번호 n (1..8) 을 색 color 로 */
static void ed_levelno(int n, int color)
{
    setcolor(color);
    switch (n) {
    case 1: outtextxy(0x13a, 0x1e, "1"); break;    /* 1 만 한 점 오른쪽 */
    case 2: outtextxy(0x139, 0x32, "2"); break;
    case 3: outtextxy(0x139, 0x46, "3"); break;
    case 4: outtextxy(0x139, 0x5a, "4"); break;
    case 5: outtextxy(0x139, 0x6e, "5"); break;
    case 6: outtextxy(0x139, 0x82, "6"); break;
    case 7: outtextxy(0x139, 0x96, "7"); break;
    case 8: outtextxy(0x139, 0xaa, "8"); break;
    }
}

/* 0BAD:0001 칸 (cx, cy) 에 에메랄드 (그림의 가운데 줄 4..13, 칸 2..16 만 본다) */
static void ed_emerald(int cx, int cy)
{
    int x = cx * 20 + 4, y = cy * 18 + 16, i, j;

    for (i = 4; i <= 13; i++)
        for (j = 2; j <= 16; j++)
            switch (emerald_bmp[i * 20 + j]) {
            case 0: putpixel(x + j, y + i, 0); break;
            case 3: putpixel(x + j, y + i, 3); break;
            case 1: putpixel(x + j, y + i, 1); break;
            }
}

/* 0BBA:000F 칸 (cx, cy) 에 금 자루 (밑에 있던 것 위에 그대로 덧그린다) */
static void ed_bag(int cx, int cy)
{
    int x = cx * 20 + 4, y = cy * 18 + 16, i, j;

    for (i = 0; i <= 17; i++)
        for (j = 0; j <= 19; j++)
            switch (bag_bmp[i * 20 + j]) {
            case 0: putpixel(x + j, y + i, 0); break;
            case 3: putpixel(x + j, y + i, 3); break;
            }
}

/* 0BC6:0002 칸 (cx, cy) 에 둥근 굴 ('S').  (-1,-1) 이면 바탕을 떠 둔다 */
static void ed_hole(int cx, int cy)
{
    int x, y;

    if (cx == -1 && cy == -1) {
        getimage(1, 1, 0x12, 0x10, hole_img);   /* 막 지운 화면: 검은 18 x 16 */
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    putimage(x + 1, y + 1, hole_img, COPY_PUT);
    setcolor(0);
    line(x + 1, y, x + 18, y);                  /* 칸 둘레 */
    line(x + 1, y + 17, x + 18, y + 17);
    line(x, y + 1, x, y + 16);
    line(x + 19, y + 1, x + 19, y + 16);
    line(x + 4, y - 1, x + 15, y - 1);          /* 위로 둥글게 */
    line(x + 7, y - 2, x + 12, y - 2);
    line(x + 4, y + 18, x + 15, y + 18);        /* 아래로 */
    line(x + 7, y + 19, x + 12, y + 19);
    line(x - 1, y + 3, x - 1, y + 14);          /* 왼쪽으로 */
    line(x - 2, y + 5, x - 2, y + 12);
    line(x - 3, y + 7, x - 3, y + 10);
    line(x + 20, y + 3, x + 20, y + 14);        /* 오른쪽으로 */
    line(x + 21, y + 5, x + 21, y + 12);
    line(x + 22, y + 7, x + 22, y + 10);
}

/* 무늬 줄 row 의 *si 번째 점 색 (0 을 만나면 줄 처음으로).  원본은 0BE7 안에 그대로 풀려 있다 */
static int dirt_px(int row, int *si)
{
    int c;

    if (dirt_pat[row * 11 + *si] == 0)
        *si = 0;
    c = dirt_pat[row * 11 + *si];
    ++*si;
    return c;
}

/* 0BE7:0009 칸 (cx, cy) 을 판 lev 의 흙으로 (가장자리 칸이면 테두리도).
 * 칸 (0,0) 과 (0,1) 에서만 점을 찍어 만들고 떠 두었다가 나머지는 putimage 로 */
static void ed_dirt(int cx, int cy, int lev)
{
    int base = (lev - 1) * 4, x, y, ph, i, j, si;

    if (cx == 0 && cy == 0) {
        /* 테두리 네 귀퉁이 4 x 4 (x 0..3 / 304..307, y 12..15 / 196..199) */
        x = 0;
        y = 12;
        for (i = 0; i <= 3; i++) {
            int c;
            si = dirt_x0[lev - 1] - 4;
            for (j = 0; j <= 3; j++) {
                c = dirt_px(base + i, &si);
                putpixel(x + j, y + i, c);
                putpixel(x + j, y + i + 0xb8, c);
            }
            for (j = 0x130; j <= 0x133; j++) {  /* si 는 이어서 */
                c = dirt_px(base + i, &si);
                putpixel(x + j, y + i, c);
                putpixel(x + j, y + i + 0xb8, c);
            }
        }
    }
    x = cx * 20;
    y = cy * 18;
    ph = y % 4 != 0;                            /* 홀수 칸 줄이면 무늬가 두 줄 어긋난다 */
    x += 4;
    y += 16;
    if ((cx == 0 && cy == 0) || (cx == 0 && cy == 1)) {
        for (i = 0; i <= 17; i++) {
            si = 0;
            for (j = 0; j <= 19; j++)
                putpixel(x + j, y + i, dirt_px(dirt_row[ph][i] + base, &si));
        }
        getimage(x, y, x + 19, y + 17, dirt_tile[ph]);
    } else
        putimage(x, y, dirt_tile[ph], COPY_PUT);

    if (cy == 0)                                /* 위 테두리 (y 12..15) */
        for (i = 0; i <= 3; i++) {
            si = 0;
            for (j = 0; j <= 19; j++)
                putpixel(x + j, y + i - 4, dirt_px(dirt_row[ph][i] + base, &si));
        }
    if (cy == 9)                                /* 아래 테두리 (y 196..199) */
        for (i = 2; i <= 5; i++) {
            si = 0;
            for (j = 0; j <= 19; j++)
                putpixel(x + j, y + i + 0x10, dirt_px(dirt_row[ph][i] + base, &si));
        }
    if (cx == 0)                                /* 왼쪽 테두리 (x 0..3) */
        for (i = 0; i <= 17; i++) {
            si = dirt_x0[lev - 1] - 4;
            for (j = 0; j <= 3; j++)
                putpixel(x + j - 4, y + i, dirt_px(dirt_row[ph][i] + base, &si));
        }
    if (cx == 14)                               /* 오른쪽 테두리 (x 304..307) */
        for (i = 0; i <= 17; i++) {
            si = 0;
            for (j = 0; j <= 3; j++)
                putpixel(x + j + 0x14, y + i, dirt_px(dirt_row[ph][i] + base, &si));
        }
}

/* 0C41:000C 칸 (cx, cy) 에 가로 굴 ('H').  (-1,-1) 이면 바탕을 떠 둔다.
 * 옆 칸이 세로 굴이면 그쪽 끝을 막지 않고 트인다 */
static void ed_htunnel(int cx, int cy, const u8 *pic, int lev)
{
    int x, y, k, j;

    if (cx == -1 && cy == -1) {
        getimage(0, 1, 0x13, 0xf, htun_img);    /* 검은 20 x 15 */
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    putimage(x, y + 1, htun_img, COPY_PUT);
    for (k = 0; k <= 2; k++)                    /* 위아래 들쭉날쭉한 가장자리 */
        for (j = 0; j <= 19; j++)
            if (htun_bmp[htun_rows[k] * 20 + j] == 0)
                putpixel(x + j, y + htun_rows[k], 0);
    setcolor(0);
    line(x - 1, y + 2, x - 1, y + 15);          /* 양 끝 둥글게 */
    line(x - 2, y + 4, x - 2, y + 13);
    line(x - 3, y + 5, x - 3, y + 12);
    line(x + 20, y + 2, x + 20, y + 15);
    line(x + 21, y + 4, x + 21, y + 13);
    line(x + 22, y + 5, x + 22, y + 12);
    if (cx != 0 && CELL(pic, lev, cx - 1, cy) == 'V') {
        line(x - 1, y + 1, x - 1, y + 15);
        line(x - 2, y + 1, x - 2, y + 15);
    }
    if (cx != 14 && CELL(pic, lev, cx + 1, cy) == 'V') {
        line(x + 20, y + 1, x + 20, y + 15);
        line(x + 21, y + 1, x + 21, y + 15);
    }
}

/* 0C6D:000C 칸 (cx, cy) 에 세로 굴 ('V').  (-1,-1) 이면 바탕을 떠 둔다.
 * 위아래 칸이 가로 굴이면 그쪽으로 트인다 */
static void ed_vtunnel(int cx, int cy, const u8 *pic, int lev)
{
    int x, y, i, k;

    if (cx == -1 && cy == -1) {
        getimage(2, 0, 0x11, 0x11, vtun_img);   /* 검은 16 x 18 */
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    putimage(x + 2, y, vtun_img, COPY_PUT);
    for (i = 0; i <= 17; i++)                   /* 양옆 들쭉날쭉한 가장자리 */
        for (k = 0; k <= 3; k++)
            if (vtun_bmp[i * 20 + vtun_cols[k]] == 0)
                putpixel(x + vtun_cols[k], y + i, 0);
    setcolor(0);
    line(x + 4, y - 1, x + 15, y - 1);          /* 위아래 끝 둥글게 */
    line(x + 7, y - 2, x + 12, y - 2);
    line(x + 4, y + 18, x + 15, y + 18);
    line(x + 7, y + 19, x + 12, y + 19);
    if (cy != 0 && CELL(pic, lev, cx, cy - 1) == 'H') {
        line(x + 2, y - 1, x + 17, y - 1);
        line(x + 2, y - 2, x + 17, y - 2);
    }
    if (cy != 9 && CELL(pic, lev, cx, cy + 1) == 'H') {
        line(x + 2, y + 18, x + 17, y + 18);
        line(x + 2, y + 19, x + 17, y + 19);
    }
}

/* 칸 (cx, cy) 이 굴이면 다시 그린다 (원본 0D10 안에 네 번 풀려 있다) */
static void ed_tunnel(int lev, int cx, int cy, const u8 *pic)
{
    switch (CELL(pic, lev, cx, cy)) {
    case 'H': ed_htunnel(cx, cy, pic, lev); break;
    case 'S': ed_hole(cx, cy); break;
    case 'V': ed_vtunnel(cx, cy, pic, lev); break;
    }
}

/* 0D10:000B 칸 (cx, cy) 을 새로 그리고, 둘레 네 칸의 굴도 (끝이 걸치므로) 다시 그린다 */
static void ed_redraw(int lev, int cx, int cy, const u8 *pic)
{
    ed_dirt(cx, cy, lev);
    switch (CELL(pic, lev, cx, cy)) {
    case 'B': ed_bag(cx, cy); break;
    case 'C': ed_emerald(cx, cy); break;
    case 'H': ed_htunnel(cx, cy, pic, lev); break;
    case 'V': ed_vtunnel(cx, cy, pic, lev); break;
    case 'S': ed_hole(cx, cy); break;
    }
    if (cy != 0)
        ed_tunnel(lev, cx, cy - 1, pic);
    if (cy != 9)
        ed_tunnel(lev, cx, cy + 1, pic);
    if (cx != 0)
        ed_tunnel(lev, cx - 1, cy, pic);
    if (cx != 14)
        ed_tunnel(lev, cx + 1, cy, pic);
}

/* 이 칸과 둘레 네 칸을 다시 그린다 (원본 09F2 안의 한 덩어리, 09F2:064D) */
static void ed_redraw_around(int lev, int cx, int cy, const u8 *pic)
{
    ed_redraw(lev, cx, cy, pic);
    if (cx != 0)
        ed_redraw(lev, cx - 1, cy, pic);
    if (cx != 14)
        ed_redraw(lev, cx + 1, cy, pic);
    if (cy != 0)
        ed_redraw(lev, cx, cy - 1, pic);
    if (cy != 9)
        ed_redraw(lev, cx, cy + 1, pic);
}

/* 틱이 4 번 지나거나 (약 0.22 초) 키가 눌릴 때까지 */
static void wait4(long t)
{
    while (biostime0() - t < 4 && !bioskey(1))
        ;
}

/* 0D38:000A 커서 한 번 깜박이기 (키가 눌리면 곧 끝난다).
 * 편집이면 칸 가운데에 십자 (점 색을 뒤집어 0 <-> 3) 를 켰다 끄고,
 * 보기이면 판 번호를 색 0 으로 지웠다 3 으로 다시 쓴다 */
static void ed_cursor(int cx, int cy, int lev, int edit)
{
    int hs[17], vs[16], x, y, i, c;
    long t;

    if (edit == 0) {
        t = biostime0();
        ed_levelno(lev, 0);
        wait4(t);
        t = biostime0();
        ed_levelno(lev, 3);
        wait4(t);
        return;
    }
    x = cx * 20 + 4;
    y = cy * 18 + 16;
    t = biostime0();
    for (i = 2; i <= 16; i++) {                 /* 가로 줄 (가운데 점은 세로에서) */
        if (i == 9)
            continue;
        c = hs[i] = getpixel(x + i, y + 9);
        putpixel(x + i, y + 9, c == 0 ? 3 : 0);
    }
    for (i = 2; i <= 15; i++) {                 /* 세로 줄 */
        c = vs[i] = getpixel(x + 9, y + i);
        putpixel(x + 9, y + i, c == 0 ? 3 : 0);
    }
    ld_ev.cx = cx;
    ld_ev.cy = cy;
    ld_ev.curs = 1;
    wait4(t);
    t = biostime0();
    for (i = 2; i <= 16; i++)
        if (i != 9)
            putpixel(x + i, y + 9, hs[i]);
    for (i = 2; i <= 15; i++)
        putpixel(x + 9, y + i, vs[i]);
    ld_ev.curs = 0;
    wait4(t);
}

/* 09F2:000A 그림 편집기.  edit = 1 이면 고치기, 0 이면 보기만.
 * 판을 고쳤으면 1 (main 이 점수표를 지울지 묻고 저장한다), 아니면 0 */
struct ld_edview ld_ev;

static int ed_main(int edit, u8 *pic);

int ld_edit(int edit, u8 *pic)
{
    int r;
    ld_ev.pic = pic;
    ld_ev.lev = 1;
    ld_ev.curs = 0;
    ld_ev.active = 1;
    r = ed_main(edit, pic);
    ld_ev.active = 0;
    scr_dirty = 1;
    return r;
}

static int ed_main(int edit, u8 *pic)
{
    char name[13] = "";         /* 원본은 DS:0008 의 13 바이트 (모두 0) 로 채운다 */
    int lev, newlev, i, x, key, cx, cy, nbags, changed, c;
    u8 *p;

    lev = 0;
    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    /* 막 지운 화면에서 굴 바탕 (검은 네모) 들을 떠 둔다 */
    ed_htunnel(-1, -1, pic, lev);
    ed_vtunnel(-1, -1, pic, lev);
    ed_hole(-1, -1);
    memcpy(name, pic + 0x4b2, 12);
    settextstyle(2, 0, 4);
    setcolor(3);
    if (edit == 1)
        outtextxy(0, 0, name);
    else
        outtextxy(0x73, 0, name);
    setcolor(1);
    if (edit == 1)
        outtextxy(0x4b, 0, "F1:Gold F2:Emerald F5:Hor F6:Ver F8:Sphere");
    for (i = 1; i <= 8; i++)
        ed_levelno(i, 1);
    lev = 1;
    changed = 0;
    setvisualpage(0);

    for (;;) {
        /* 0131: 판 lev 를 그린다 (흙 -> 굴 -> 자루/에메랄드) */
        ed_levelno(lev, 3);
        ld_ev.lev = lev;
        cx = 7;
        cy = 9;
        nbags = 0;
        for (i = 0; i <= 9; i++)
            for (x = 0; x <= 14; x++)
                ed_dirt(x, i, lev);
        for (x = 0; x <= 14; x++)
            for (i = 0; i <= 9; i++)
                switch (CELL(pic, lev, x, i)) {
                case 'S': ed_hole(x, i); break;
                case 'V': ed_vtunnel(x, i, pic, lev); break;
                case 'H': ed_htunnel(x, i, pic, lev); break;
                }
        for (x = 14; x >= 0; x--)
            for (i = 0; i <= 9; i++)
                switch (CELL(pic, lev, x, i)) {
                case 'B': nbags++; ed_bag(x, i); break;
                case 'C': ed_emerald(x, i); break;
                }

        /* 025E: 키 */
        newlev = 0;
        do {
            while (bioskey(1) == 0)
                ed_cursor(cx, cy, lev, edit);
            ed_cursor(cx, cy, lev, edit);
            key = bioskey(0);
            p = &CELL(pic, lev, cx, cy);
            switch (key) {
            case 0x0000:
            case 0x011b:                        /* ESC */
            case 0x2d00:                        /* Alt-X */
            case 0x4400:                        /* F10 */
                return changed;

            case 0x0231: case 0x0332: case 0x0433: case 0x0534:
            case 0x0635: case 0x0736: case 0x0837: case 0x0938:   /* 1..8 */
                if ((key >> 8) - 1 == lev) {
                    cx = 7;
                    cy = 9;
                    break;
                }
                ed_levelno(lev, 1);
                newlev = (key >> 8) - 1;
                break;

            case 0x4800: case 0x4838:           /* 위 (보기: 앞 판) */
                if (edit == 0) {
                    if (lev == 1)
                        ld_beep();
                    else {
                        ed_levelno(lev, 1);
                        newlev = lev - 1;
                    }
                } else if (cy != 0)
                    cy--;
                break;
            case 0x5000: case 0x5032:           /* 아래 (보기: 다음 판) */
                if (edit == 0) {
                    if (lev == 8)
                        ld_beep();
                    else {
                        ed_levelno(lev, 1);
                        newlev = lev + 1;
                    }
                } else if (cy != 9)
                    cy++;
                break;
            case 0x4d00: case 0x4d36:           /* 오른쪽 */
                if (edit != 0 && cx != 14)
                    cx++;
                break;
            case 0x4b00: case 0x4b34:           /* 왼쪽 */
                if (edit != 0 && cx != 0)
                    cx--;
                break;
            /* 아래 넷은 보기에서도 커서를 옮긴다 (보이지는 않는다) */
            case 0x4700: case 0x4737: cx = 0; break;    /* Home */
            case 0x4f00: case 0x4f31: cx = 14; break;   /* End */
            case 0x4900: case 0x4939: cy = 0; break;    /* PgUp */
            case 0x5100: case 0x5133: cy = 9; break;    /* PgDn */

            /* 칸 바꾸기.  칸 글자가 ' HVSCB' 가 아니면 원본은 다음 키의
             * 처리로 흘러내려 간다: 빈칸 -> 자루 -> 에메랄드 -> H -> V -> S */
            case 0x3920:                        /* 빈칸: 흙으로 */
                if (edit == 0)
                    break;
                c = *p;
                if (c == ' ')
                    break;
                if (c == 'H' || c == 'C' || c == 'S' || c == 'V' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = ' ';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x3b00: case 0x2247: case 0x2267:     /* F1 G g: 금 자루 */
                if (edit == 0)
                    break;
                if (nbags >= 7) {
                    ld_beep();
                    break;
                }
                nbags++;
                c = *p;
                if (c == 'B') {
                    nbags--;
                    break;
                }
                if (c == ' ' || c == 'C') {     /* 흙/에메랄드 위에는 덧그리기만 */
                    changed = 1;
                    *p = 'B';
                    ed_bag(cx, cy);
                    break;
                }
                if (c == 'H' || c == 'S' || c == 'V') {
                    changed = 1;
                    *p = 'B';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* 모르는 글자: nbags 를 늘린 채로 넘어간다 (원본 그대로) */
                /* fall through */
            case 0x3c00: case 0x1245: case 0x1265:     /* F2 E e: 에메랄드 */
                if (edit == 0)
                    break;
                c = *p;
                if (c == 'C')
                    break;
                if (c == 'H' || c == 'S' || c == 'V') {
                    changed = 1;
                    *p = 'C';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                if (c == ' ' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'C';
                    ed_redraw(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x3f00: case 0x2348: case 0x2368:     /* F5 H h: 가로 굴 */
                if (edit == 0)
                    break;
                c = *p;
                if (c == 'H')
                    break;
                if (c == ' ' || c == 'C' || c == 'S' || c == 'V' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'H';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x4000: case 0x2f56: case 0x2f76:     /* F6 V v: 세로 굴 */
                if (edit == 0)
                    break;
                c = *p;
                if (c == 'V')
                    break;
                if (c == ' ' || c == 'C' || c == 'H' || c == 'S' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'V';
                    ed_redraw_around(lev, cx, cy, pic);
                    break;
                }
                /* fall through */
            case 0x4200: case 0x1f53: case 0x1f73:     /* F8 S s: 둥근 굴 */
                if (edit == 0)
                    break;
                c = *p;
                if (c == ' ' || c == 'C' || c == 'H' || c == 'V' || c == 'B') {
                    changed = 1;
                    if (c == 'B')
                        nbags--;
                    *p = 'S';
                    ed_redraw(lev, cx, cy, pic);    /* 둘레는 다시 그리지 않는다 */
                }
                break;
            }
        } while (newlev == 0);
        lev = newlev;
    }
}
