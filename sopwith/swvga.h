/* ============================================================================
 *  swvga.h  -  개선판 화면 (SOPVGA.EXE)
 * ========================================================================== */
#ifndef SWVGA_H
#define SWVGA_H

extern unsigned char vbuf[64000];       /* 320x200 한 점 한 바이트 */
extern unsigned char vpal[256][3];      /* VGA DAC 값 (0..63) */

void vga_init(void);                    /* 팔레트, 글꼴 */
void vga_capture(void);                 /* 게임 한 프레임이 끝났다 - 상태를 적어 둔다 */
void vga_render(double frac);           /* frac: 지난 프레임에서 이번 프레임까지 (0..1) */
void vga_title(void);                   /* 타이틀 (원본 swtitle) */
void vga_menu(int which);               /* 1 놀이 방식, 2 자판 */
void vga_gamestart(void);               /* 판이 시작됐다 (원본 initdisp(0)) */
void vga_alloc(int index);              /* 객체 칸이 새로 쓰였다 (보간하지 않는다) */

/* swopl.c - 애드립 배경음악 (SOUND.DAT) */
enum { MUS_NONE, MUS_TITLE, MUS_FLY, MUS_WIN, MUS_OVER, MUS_COUNT };
void music_want(int which);             /* 곡 청하기 (같은 곡이면 그대로) */
void music_poll(void);                  /* 기다리는 곳마다 */
void music_off(void);
void opl_music(int on);                 /* 원판 타이틀 자리에서 켜고 끈다 */
int  opl_playing(void);                 /* 타이틀 곡이 애드립으로 울리는 중 */

#endif
