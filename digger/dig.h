/* dig.h - 원조 Digger (Windmill Software 1983) C 이식 공용 선언
 *
 * 게임의 전역 변수는 원래 데이터 세그먼트(DS) 모양 그대로 D[] 에 둔다.
 *   - 이름은 아래 매크로로 붙이고, 값은 원본과 같은 오프셋에 같은 크기로 있다.
 *   - 그래서 원본(에뮬레이터)과 이식판의 상태를 바이트 단위로 견줄 수 있고,
 *     원본의 넘치는 쓰기도 원본과 똑같이 옆 변수를 덮는다.
 *   - 데이터 안의 "포인터"는 16비트 DS 오프셋 그대로다 (DP(o) 로 실제 주소).
 * CGA 화면 메모리(B800 세그먼트)는 cga[] 64K 에 흉내 낸다 (오프셋은 16비트로 돈다).
 */
#ifndef DIG_H
#define DIG_H
#include <stdint.h>
#include <string.h>

typedef int16_t  i16;
typedef uint16_t u16;
typedef int32_t  i32;
typedef uint32_t u32;
typedef uint64_t u64;
typedef uint8_t  u8;

extern u8 D[0x10000];          /* 게임 데이터 세그먼트 (DS = SS) */
extern volatile int scr_dirty; /* 화면이 바뀌었다 (내보낼 것이 있다) */
extern u8 cga[0x10000];        /* CGA 화면 메모리 B800:0000 */
extern const u8 game_ds_init[];/* DS 초기값 (gdata.c, tools/mkgdata.py 가 만든다) */
extern const unsigned game_ds_size;

#define DB(o)  (*(u8  *)(D + (u16)(o)))
#define DW(o)  (*(i16 *)(D + (u16)(o)))
#define DU(o)  (*(u16 *)(D + (u16)(o)))
#define DL(o)  (*(i32 *)(D + (u16)(o)))
#define DP(o)  ((u8 *)(D + (u16)(o)))
#define DSTR(o) ((char *)(D + (u16)(o)))

/* ---------------- 스프라이트 (원본 03CF..0627) ---------------- */
/* n 번 스프라이트 (0..15, 16 = 배경을 지우는 "보조" 스프라이트) */
#define S_REDRAW(n)  DW(0x3cf + 2 * (n))   /* 다시 그릴 것 (-1) */
#define S_RECOL(n)   DW(0x3f1 + 2 * (n))   /* 겹침 검사를 이미 했음 (-1) */
#define S_EN(n)      DW(0x413 + 2 * (n))   /* 켜짐 (-1) */
#define S_IMG(n)     DU(0x433 + 2 * (n))   /* 그림 (DS 오프셋) */
#define S_MASK(n)    DU(0x455 + 2 * (n))   /* 가림 (DS 오프셋) */
#define S_SAVE(n)    DU(0x477 + 2 * (n))   /* 뒤 배경 저장 자리 (DS 오프셋) */
#define S_X(n)       DW(0x497 + 2 * (n))
#define S_Y(n)       DW(0x4b9 + 2 * (n))
#define S_W(n)       DW(0x4db + 2 * (n))   /* 폭 (바이트 = 4 점) */
#define S_H(n)       DW(0x4fd + 2 * (n))   /* 높이 (줄) */
#define S_BX(n)      DW(0x51f + 2 * (n))   /* 부딪힘 여백 x */
#define S_BY(n)      DW(0x53f + 2 * (n))   /* 부딪힘 여백 y */
#define S_NIMG(n)    DU(0x55f + 2 * (n))   /* 다음 그림 */
#define S_NMASK(n)   DU(0x57f + 2 * (n))
#define S_NX         DW(0x59f)             /* 옮겨 그릴 새 자리 */
#define S_NY         DW(0x5a1)
#define S_NW(n)      DW(0x5a3 + 2 * (n))
#define S_NH(n)      DW(0x5c3 + 2 * (n))
#define S_NBX(n)     DW(0x5e3 + 2 * (n))
#define S_NBY(n)     DW(0x603 + 2 * (n))
#define g_glyphcol   DB(0x623)             /* 글자 색 (4 점 반복 바이트) */
#define g_oddline    DB(0x624)             /* 그리는 줄이 짝수 줄이면 ff */
#define g_sprorder   DU(0x625)             /* 그리는 차례 표 (DS 오프셋) */

/* ---------------- 화면 (원본 03B3..03B6) ---------------- */
#define g_waitretr   DB(0x3b3)             /* 1 = CGA 레지스터 쓰기 전 귀선 기다림 */
#define g_colsel     DB(0x3b5)             /* 3D9 색 선택 레지스터 그림자 */

/* ---------------- 자판 (원본 0647..0675, 인터럽트 9 가 바꾼다) ---------------- */
#define g_scancode   DB(0x658)             /* 마지막 스캔 코드 */
#define g_dir        DW(0x659)             /* 지금 누른 방향 (0 오 2 위 4 왼 6 아래, -1 없음) */
#define g_dirlatch   DW(0x65b)             /* 마지막으로 누른 방향 (읽으면 -1 로) */
#define g_horzdir    DW(0x65d)             /* 좌우 누름 (1 왼 2 오) */
#define g_firekey    DW(0x661)             /* F1 누르고 있음 */
#define g_firelatch  DW(0x663)             /* F1 눌렀음 (읽으면 0 으로) */
#define g_esckey     DW(0x665)             /* 한 명/두 명 바꾸기 (ESC) */
#define g_soundon    DW(0x667)             /* F9 로 뒤집는 소리 켬 */
#define g_musicon    DW(0x669)             /* F7 로 뒤집는 음악 켬 */
#define g_joyx       DW(0x66b)
#define g_joyy       DW(0x66d)
#define g_joyb1      DW(0x66f)
#define g_joyb2      DW(0x671)
#define g_hpos       DB(0x673)             /* CRTC 가로 위치 (Ctrl+좌우) */
#define g_peekseg    DU(0x674)             /* peekb/pokeb 가 쓰는 세그먼트 */

/* ---------------- 게임 (원본 4FDE..5016) ---------------- */
#define PL_DEAD(p)   DW(0x4fde + 8 * (p))  /* 판을 다 못 하고 죽음 */
#define PL_LIVES(p)  DW(0x4fe0 + 8 * (p))
#define PL_LEVEL(p)  DW(0x4fe2 + 8 * (p))
#define PL_DONE(p)   DW(0x4fe4 + 8 * (p))  /* 판을 깼음 */
#define g_curplayer  DW(0x500c)
#define g_nplayers   DW(0x500e)
#define g_newlevel   DW(0x5010)            /* 판을 새로 그려야 함 */
#define g_flashplyr  DW(0x5012)            /* "PLAYER n" 번쩍임 */
#define g_frametime  DW(0x5014)            /* 이번 틀에서 한 일의 양 (그린 수) */
#define g_protect    DW(0x5016)            /* 복사 방지 검사 결과 (45h = 통과) */

/* ---------------- 로더가 바꾸는 것 ---------------- */
extern u16 bonus_imm[4];       /* 5EF4/6038/60F6/7940 의 즉치값 (PIC 의 보너스 점수) */

/* ---------------- 플랫폼 (sys_*.c) ---------------- */
void sys_out(u16 port, u8 val);
u8   sys_in(u16 port);
void sys_int10_setmode(int mode);
void sys_int10_palette(int bh, int bl);
void sys_delay(int n);         /* 원본 0x023F: 100 번 도는 빈 고리 n 번 */
u8   sys_bios_tick(void);      /* BIOS 틱 카운터 0040:006C 의 낮은 바이트 */
void sys_setbios3f(u8 v);      /* 0040:003F (디스켓 모터) */
u8   sys_getbios3f(void);
void sys_hook_kbd(int on);     /* 인터럽트 9 를 게임 처리로 */
void sys_hook_timer(int on);   /* 인터럽트 8 을 게임 처리로 */
void sys_reboot(void);
void sys_frame(void);          /* 틀 하나가 끝났다 (화면 내보내기) */
void sys_point(int kind);      /* 대조 시험의 틀 자리 ('g' 게임, 't' 타이틀, 'd' 죽은 뒤) */
u8   sys_equip(void);          /* 0040:0010 */

/* 로더 가로채기 (원본은 로더가 건 인터럽트 61/63/65/66/F1/F3) */
void ld_int61(void);           /* 새 판: "Level n" 표시 */
void ld_int63(void);           /* 게임 시작: 판 번호 되돌림 */
u8   ld_int65(u8 sc, int *count); /* 자판 스캔 코드 가로채기 */
u8   ld_int66(u8 al);          /* 틀마다: 속도 늦추기 */
void ld_intf1(void);           /* 보너스 때 배경 번쩍임 */
void ld_intf3(void);           /* 배경 되돌림 */

/* ---------------- 게임 함수 ---------------- */
/* gfx.c */
int  gfx_init(void);
void gfx_videooff(void);
void gfx_videoon(void);
void gfx_cls(int col);
void gfx_setpal(int p);
void gfx_setbg(int c);
void gfx_setretrace(int on);
void gfx_setintens(int on);
void spr_create(int n, u16 img, u16 mask, u16 save, i16 w, i16 h, i16 bx, i16 by);
i16  spr_draw(int n, i16 x, i16 y);
void spr_erase(int n);
i16  spr_move(int n, i16 x, i16 y);
void spr_init(int n, u16 img, u16 mask, i16 w, i16 h, i16 bx, i16 by);
void spr_setorder(u16 tab);
void spr_clearmisc(i16 x, i16 y, i16 w, i16 h);
void spr_drawmisc(void);
void spr_misc(i16 x, i16 y, u16 img, u16 mask, i16 w, i16 h);
void spr_glyph(i16 x, i16 y, u16 img, int col);
/* input.c */
void kbd_install(void);
void kbd_restore(void);
void kbd_isr(u8 sc);
void joy_read(void);
/* 그 밖 */
int  peekb(u16 off);
void pokeb(u16 off, int v);
#endif
