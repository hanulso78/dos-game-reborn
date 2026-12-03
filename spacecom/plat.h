/* plat.h - 옮긴 프로그램 런타임(scrt.c)이 플랫폼(도스판 sys_dos.c / 시험판 hosttest.c)에 바라는 것 */
#ifndef PLAT_H
#define PLAT_H

#include <stdint.h>

/* 원판 타이머 한 틱 = PIT 0 나눔수 0x051E -> 1193182/1310 = 910.8 Hz */
#define SC_HZ (1193182.0 / 1310.0)

/* 다음 틱(tick)을 지금 흘려도 되나 (시험판: 늘 된다 -> 폴마다 한 틱; 도스판: 실제 시간이 되었나) */
int plat_due(uint32_t tick);
/* 틱 하나가 흐를 때 (도스판: 화면 내보내기, 시험판: 찍기/끝) */
void plat_tick(uint32_t tick);
/* 지금 (tick 까지) 들어온 자판 스캔 코드 하나 (없으면 -1, 뗌은 |0x80) */
int plat_key(uint32_t tick);
/* 스피커/PIT 채널 2 포트 (42h, 43h, 61h) */
void plat_sound(uint16_t port, uint8_t v);
/* PIT 0 계수기 읽기 (원판은 처음에 난수 씨앗으로 읽는다) */
uint8_t plat_pit(void);
/* CPU 속도로 시간을 끄는 빈 되돌이 (8088 4.77MHz 클럭 수) */
void plat_delay(uint32_t cycles);
/* 원판이 화면 모드를 바꿈 (int 10h AH=0) */
void plat_mode(int mode);
/* 글자 모드(2/3)에서 원판이 BIOS 로 글자를 찍음 (AH=02 커서 / 0Eh 글자): 도스판은 진짜 BIOS 로 */
void plat_bios_text(uint8_t ah, uint8_t al, uint16_t dx);
void plat_fatal(const char *msg);

/* scrt.c */
void sc_init(void);
void sc_run(void);                      /* 프로그램이 끝나면 (int 20h) 돌아온다 */
extern uint32_t sc_ticks;               /* 흐른 틱 (910Hz) */
extern uint32_t sc_npoll;               /* 폴 지점 지난 횟수 */
extern uint32_t sc_nirq;
extern int sc_exitcode;
extern uint8_t sc_port60;
extern uint8_t sc_cga_color;            /* 3D9 (int 10h AH=0Bh 로 바뀜) */
extern int sc_vmode;
/* 시험판이 폴마다 부르는 갈고리 (상태 기록) */
extern void (*sc_poll_hook)(int irq);

#endif
