/* vga.h - VGA 256색 판 (AVVGA.EXE) : 게임 상태로 화면을 새로 그린다 */
#ifndef VGA_H
#define VGA_H
#include "av.h"

typedef struct {
    short w, h, ox, oy;            /* 크기, 원본 그림 왼쪽 위에서 얼마나 떨어져 그리나 */
    const u8 *px;                  /* 0 = 투명 */
} vspr;

enum { VS_P1 = 0, VS_P2 = 4, VS_BALL = 8, VS_NET = 12, VS_P1B = 13, VS_P2B = 17, VS_CLOUD = 21 };   /* ..B = 눈 감은 그림 */

/* vgadata.c (tools/vgaart.py) */
extern const u8 vga_pal[768];      /* 0..63 */
extern const u8 vga_bg[64000];
extern const u8 vga_shade[256];    /* 어둡게 한 색 */
extern const vspr vga_spr[25];
extern const u8 vga_glint[256], vga_glint2[256], vga_spark[256];   /* 바다 반짝임 (금빛 진하게/옅게, 흰빛) */
extern const u8 vga_cloudlit[256];  /* 햇빛 받은 구름 (금빛으로 밝게) */
extern const u8 vga_shore[320];
extern const u8 vga_wave[6];      /* 파도: 물, 옅은 물, 거품, 옅은 거품, 젖은 모래, 마르는 모래 */    /* x 마다 물가 선 y */
extern const short vga_cloud[4][3];/* 구름 x, y, 한 점 옮길 틀 수 */

/* 팔레트 240.. : 글자와 메뉴 막대 */
enum { C_TEXT = 240, C_SHADOW, C_WHITE, C_BARTXT, C_BAR0, C_BORDER = 249, C_BORDER2, C_CREDIT };

void vga_compose(u8 *fb, int playing);
#endif
