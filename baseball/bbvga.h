/* bbvga.h - 256색 개선판 (bbvga.c): 옮긴 코드가 부르는 갈고리와 플랫폼이 쓰는 것 */
#ifndef BBVGA_H
#define BBVGA_H
#include <stdint.h>
#ifdef BBVGA
void bbvga_hook(uint32_t at);
#define VH(a) bbvga_hook(a)

extern int bbvga_on;
int bbvga_load(const char *path);       /* BBVGA.DAT 읽기 (0 = 없음) */
void bbvga_game(int game);              /* BB_SEL / BB_BALL 을 막 올렸다 (그림자층 비우기, 고정 그림 칠하기) */
void bbvga_mode(int mode);              /* int 10h 모드 바꿈 */
void bbvga_text(int attr);              /* BIOS 글자 찍기 시작 (속성) / 끝 (-1): 바탕은 투명하게 */
int bbvga_frame(uint8_t *dst);          /* 320x200 8비트로: 바뀐 줄만 dst 에 쓴다 (바뀐 것이 없으면 0) */
void bbvga_frame_full(uint8_t *dst);    /* 모든 줄을 dst 에 (찍기용) */
const uint8_t *bbvga_palette(void);     /* 256 x RGB (0..255) */
uint32_t bbvga_palgen(void);
/* 시험판: 점마다 그림자층이 맞았나 (1 = 그림, 0 = 대신 색) 지도 */
extern uint8_t bbvga_hit[64000];
extern unsigned long bbvga_nmiss;
#else
#define VH(a) ((void)0)
#endif
#endif
