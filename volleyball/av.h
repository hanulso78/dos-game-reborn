/* ============================================================================
 *  av.h  -  Arcade Volleyball (1988, AV.EXE) 역컴파일판 공통 머리
 * ----------------------------------------------------------------------------
 *  원본은 터보 C 1.x (small 모델) + BGI CGA 드라이버.  게임 변수는 모두 DS 에
 *  있던 자리 그대로 D[] 에 둔다 (에뮬레이터로 돌린 원본과 틀마다 바이트 단위로
 *  견주기 위해서).  이름은 아래 매크로로 붙인다.
 *  그림(malloc 한 BGI 그림 버퍼)을 가리키던 DS 의 낱말은 img[] 에 따로 둔다.
 * ========================================================================== */
#ifndef AV_H
#define AV_H
#include <stdint.h>

typedef int8_t   i8;
typedef uint8_t  u8;
typedef int16_t  i16;
typedef uint16_t u16;
typedef int32_t  i32;
typedef uint32_t u32;

extern u8 D[0x1000];               /* 원본 DS 0000..0FFF */
extern u8 cga[0x10000];            /* B800 (짝수 줄 0000.., 홀수 줄 2000..) */
extern u8 *img[0x800];             /* DS 낱말 자리 o 의 그림 포인터 = img[o >> 1] */

/* VGA 판: CGA 바이트마다 누가 그렸는지 (vga.c 가 글자·메뉴 막대만 골라 다시 그린다) */
enum { TG_NONE, TG_SPRITE, TG_HILITE, TG_UI };
#ifdef AVVGA
extern u8 cgatag[0x10000];
extern int vga_court;              /* draw_court 뒤 (코트가 보인다) */
#define TAG(o, t)   (cgatag[(u16)(o)] = (u8)(t))
#else
#define TAG(o, t)   ((void)0)
#endif

#define W(o)        (*(i16 *)&D[o])
#define IMG(o)      img[(o) >> 1]

/* ---- 처음 값이 있는 것 (DS 0000..02B7, avdata.c) ---- */
#define KEY(i)      W(0x09E + 2 * (i))      /* 0..2 = PL1 왼쪽/오른쪽/뛰기, 3..5 = PL2 (스캔코드) */
#define MENU_CUR(j) W(0x0AA + 0x3C * (j))   /* 메뉴 줄 j (0..6) 에서 고른 것 */
#define MENU_N(j)   W(0x0AC + 0x3C * (j))   /* 고를 수 있는 것 수 (0 = 누르면 끝나는 줄) */
#define MENU_STR(j, k) ((char *)&D[0x0AE + 0x3C * (j) + 14 * (k)])
#define sound_on    W(0x24E)
#define NETTAB(i)   W(0x250 + 2 * (i))      /* 그물 꼭대기 모양 (10) */
#define JUMPTAB(i)  W(0x264 + 2 * (i))      /* 뛰기 한 틀마다 y 변화 (38) */

/* ---- BSS ---- */
#define ball_cnt    W(0x986)    /* 공 도는 그림 바꿀 때까지 */
#define ball_vx     W(0x988)    /* 공 x 속도 (1/64 점) */
#define ball_y      W(0x98A)    /* 공 y (점) */
#define PX(i)       W(0x98C + 2 * (i))      /* 선수 x */
#define PLASTX(i)   W(0x990 + 2 * (i))      /* 걷는 그림을 마지막으로 바꾼 x */
#define ball_vy     W(0x9B6)    /* 공 y 속도 (1/64 점, + 아래) */
#define ai_state    W(0x9B8)    /* 컴퓨터 서브 단계 */
#define hitshift    W(0x9BC)    /* 1 = 서브 (공을 치는 힘이 크다) */
#define POSE(i)     W(0x9BE + 2 * (i))      /* 0,1 걷기 / 2 오르기 / 3 내리기 */
#define ball_oy     W(0x9C4)
#define ball_x      W(0x9C6)    /* 공 x (점) */
#define IN_L(i)     W(0x9C8 + 6 * (i))      /* 입력: 왼쪽 (-2/0) */
#define IN_R(i)     W(0x9CA + 6 * (i))      /* 입력: 오른쪽 (2/0) */
#define IN_J(i)     W(0x9CC + 6 * (i))      /* 입력: 뛰기 */
#define quit        W(0x9D4)
#define side        W(0x9D6)    /* 공을 마지막으로 친 쪽 (2 = 아무도) */
#define server      W(0x9D8)    /* 이번 판 먼저 서브하는 쪽 */
#define hits        W(0x9DC)    /* 같은 쪽이 잇달아 친 수 */
#define TOUCH(i)    W(0x9DE + 2 * (i))      /* 공이 선수에 닿아 있다 */
#define rnd         W(0x9E2)    /* 틀마다 x5+1 (난수) */
#define PY(i)       W(0x9E4 + 2 * (i))
#define JUMP(i)     W(0x9E8 + 2 * (i))      /* 뛰기 틀 (-1 땅, -2 막 내려옴) */
#define ball_yf     W(0x9EC)    /* 공 y (1/64 점) */
#define ball_xor    W(0xA0E)    /* 1 = 작은 공을 XOR 로 (선수 가까이) */
#define SCORE(i)    W(0xA10 + 2 * (i))
#define serve_side  W(0xA14)    /* 서브권 (처음엔 server+2 = 아무도 아님) */
#define ball_ox     W(0xA3A)
#define ball_anim   W(0xA3C)    /* 공 도는 그림 0..3 */
#define ai_style    W(0xA3E)    /* 컴퓨터 서브 방식 0..5 */
#define ball_xf     W(0xA40)    /* 공 x (1/64 점) */
#define joy_max     W(0xA42)    /* 조이스틱 읽기 한계 */
#define joy_center  W(0xA44)    /* 가운데일 때 읽은 수 */
#define serving     W(0xA4B)    /* 1 = 서브 기다림 (공이 멈춰 있다) */
#define minby       W(0xA4D)    /* 이번 공이 올라간 가장 높은 y */

/* 그림 */
#define BALL(f, x)   IMG(0x966 + 8 * (f) + 2 * ((x) & 3))  /* 작은 공 (XOR) */
#define P1IMG(p, x)  IMG(0x994 + 8 * (p) + 2 * ((x) & 3))
#define P2IMG(p, x)  IMG(0x9EE + 8 * (p) + 2 * ((x) & 3))
#define BIGBALL(f, x) IMG(0xA18 + 8 * (f) + 2 * ((x) & 3)) /* 둘레가 빈 공 (덮어 그림) */
#define NETIMG      IMG(0x9B4)
#define EDGE_TB     IMG(0x9BA)  /* 위/아래 테두리 조각 */
#define HILITE      IMG(0x9C2)  /* 메뉴 막대 */
#define EDGE_L      IMG(0x9DA)
#define EDGE_R      IMG(0xA38)

/* ---- av.c ---- */
int  av_main(void);
void kbd_isr(u8 sc);           /* 원본 0C5D (인터럽트 9) */

/* 원본의 어셈블리 도우미 (22BF..2461) */
void vsync(void);
void putimg(int x, int y, const u8 *p);
void xorimg(int x, int y, const u8 *p);
void clrimg(int x, int y, const u8 *p);

/* ---- avdata.c ---- */
extern const u8 ds_init[0x2B8];
extern const u8 drv_font[0x7B - 0x41][8];   /* BGI CGA 드라이버 안 글꼴 'A'..'z' */
extern const u8 rom_font[128][8];           /* BIOS ROM 8x8 (F000:FA6E, DOSBox) */

/* ---- bgi.c : 원본이 부르는 BGI 함수 (CGA 320x200, cga[] 위에) ---- */
int  bgi_init(void);           /* registerbgidriver + initgraph(CGA, CGAC3) + graphresult */
void closegraph(void);
void cleardevice(void);
void setcolor(int c);
void setfillstyle(int pattern, int color);
void bar(int l, int t, int r, int b);
void rectangle(int l, int t, int r, int b);
void circle(int x, int y, int r);
unsigned imagesize(int l, int t, int r, int b);
void getimage(int l, int t, int r, int b, void *buf);
void outtextxy(int x, int y, const char *s);
void outtext(const char *s);

/* ---- 플랫폼 (sys_dos.c / tools/hosttest.c) ---- */
void sys_vsync(void);          /* 수직 귀선을 기다린다 (화면을 보여 줄 때) */
void sys_setmode(int mode);    /* int 10h 모드 (4 = CGA, 3 = 글자) */
int  sys_kbhit(void);
int  sys_getch(void);
int  sys_bioskey(void);        /* bioskey(0): 스캔<<8 | 아스키 */
void sys_hook_kbd(int on);
u8   sys_inportb(u16 port);    /* 201h (조이스틱) */
void sys_outportb(u16 port, u8 v);
int  sys_mouse(int ax, int *pbx, int *pcx);   /* int 33h: 돌려주는 값 = ax */
int  sys_equip(void);          /* int 11h */
void sys_sound(unsigned hz);
void sys_nosound(void);
void sys_delay(unsigned ms);
int  sys_open_dat(void);       /* AV.DAT 열기 (0 = 없다) */
int  sys_read_dat(void *buf, unsigned n);
void sys_close_dat(void);
void sys_puts(const char *s);  /* 글자 모드에서 한 줄 (printf) */
void *sys_malloc(unsigned n);
#endif
