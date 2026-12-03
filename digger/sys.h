/* sys.h - 도스 플랫폼과 로더 사이 */
#ifndef SYS_H
#define SYS_H
#include "dig.h"

extern volatile u32 pit_clock;
extern int speed_x10, speed_extra_ms;

void sys_startup(void);
void sys_shutdown(void);
void sys_present(int force);
void sys_invalidate(void);
void sys_wait_us(u32 us);

/* 로더가 쓰는 것 */
void sys_cgaview(int on);      /* 개선판: 1 = CGA 화면을 그대로 보인다 (로더), 0 = 256색 합성 (게임) */
int  sys_is_vga(void);
void sys_setdac(const u8 *pal);            /* 256 x RGB (0..63) */
void sys_vga_raw(const u8 *pix);           /* 모드 13h 화면에 바로 */
void sys_beep(void);
void sys_kbflush(void);                    /* BIOS 자판 버퍼 비우기 */
void sys_test_init(void);                  /* DIGTEST 시험 모드 */
void sys_textscreen(const u8 *cells);      /* 80x25 글자/속성 */
void sys_hook_kbd(int on);
void sys_hook_timer(int on);

/* 로더 (ld_*.c) */
void ld_poll(void);            /* 게임을 끝내라는 키(ESC/F10)가 왔으면 로더로 돌아간다 */
#endif
