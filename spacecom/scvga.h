/* scvga.h - 256색 개선판 (scvga.c): 런타임과 플랫폼이 쓰는 것 */
#ifndef SCVGA_H
#define SCVGA_H
#include <stdint.h>

extern int scvga_on;
int scvga_load(const char *path);       /* 켜기 (자료는 실행 파일 안: path 는 쓰지 않는다) */
void scvga_mode(int mode);              /* int 10h 모드 바꿈 */
void scvga_text(int attr);              /* BIOS 글자 찍기 시작 (속성) / 끝 (-1) */
int scvga_present(uint8_t *dst);        /* 바뀐 줄만 dst(320x200) 에 (바뀐 것이 없으면 0) */
void scvga_frame(uint8_t *dst);         /* 모든 줄을 dst 에 (찍기용) */
const uint8_t *scvga_palette(void);     /* 256 x RGB (0..255) */
uint32_t scvga_palgen(void);

#endif
