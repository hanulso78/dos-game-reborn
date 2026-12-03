/* ============================================================================
 *  av.h  -  Arcade Volleyball (1988, AV.EXE) decompiled version, common header
 * ----------------------------------------------------------------------------
 *  The original is Turbo C 1.x (small model) + the BGI CGA driver.  All game variables are
 *  kept in D[] at their original DS offsets (to compare byte for byte, frame by frame, with
 *  the original running in the emulator).  Names are given by the macros below.
 *  DS words that pointed to images (malloc'ed BGI image buffers) are kept separately in img[].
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

extern u8 D[0x1000];               /* original DS 0000..0FFF */
extern u8 cga[0x10000];            /* B800 (even rows 0000.., odd rows 2000..) */
extern u8 *img[0x800];             /* image pointer at DS word offset o = img[o >> 1] */

/* VGA version: who drew each CGA byte (vga.c picks out only text and menu bar to redraw) */
enum { TG_NONE, TG_SPRITE, TG_HILITE, TG_UI };
#ifdef AVVGA
extern u8 cgatag[0x10000];
extern int vga_court;              /* after draw_court (court is visible) */
#define TAG(o, t)   (cgatag[(u16)(o)] = (u8)(t))
#else
#define TAG(o, t)   ((void)0)
#endif

#define W(o)        (*(i16 *)&D[o])
#define IMG(o)      img[(o) >> 1]

/* ---- Initialized data (DS 0000..02B7, avdata.c) ---- */
#define KEY(i)      W(0x09E + 2 * (i))      /* 0..2 = PL1 left/right/jump, 3..5 = PL2 (scan codes) */
#define MENU_CUR(j) W(0x0AA + 0x3C * (j))   /* selection on menu line j (0..6) */
#define MENU_N(j)   W(0x0AC + 0x3C * (j))   /* number of choices (0 = line that ends when pressed) */
#define MENU_STR(j, k) ((char *)&D[0x0AE + 0x3C * (j) + 14 * (k)])
#define sound_on    W(0x24E)
#define NETTAB(i)   W(0x250 + 2 * (i))      /* shape of the net top (10) */
#define JUMPTAB(i)  W(0x264 + 2 * (i))      /* y change per jump frame (38) */

/* ---- BSS ---- */
#define ball_cnt    W(0x986)    /* until the ball spin image changes */
#define ball_vx     W(0x988)    /* ball x velocity (1/64 pixel) */
#define ball_y      W(0x98A)    /* ball y (pixels) */
#define PX(i)       W(0x98C + 2 * (i))      /* player x */
#define PLASTX(i)   W(0x990 + 2 * (i))      /* x where the walk image last changed */
#define ball_vy     W(0x9B6)    /* ball y velocity (1/64 pixel, + = down) */
#define ai_state    W(0x9B8)    /* computer serve stage */
#define hitshift    W(0x9BC)    /* 1 = serve (ball is hit harder) */
#define POSE(i)     W(0x9BE + 2 * (i))      /* 0,1 walk / 2 rising / 3 falling */
#define ball_oy     W(0x9C4)
#define ball_x      W(0x9C6)    /* ball x (pixels) */
#define IN_L(i)     W(0x9C8 + 6 * (i))      /* input: left (-2/0) */
#define IN_R(i)     W(0x9CA + 6 * (i))      /* input: right (2/0) */
#define IN_J(i)     W(0x9CC + 6 * (i))      /* input: jump */
#define quit        W(0x9D4)
#define side        W(0x9D6)    /* side that last hit the ball (2 = nobody) */
#define server      W(0x9D8)    /* side serving first this game */
#define hits        W(0x9DC)    /* consecutive hits by the same side */
#define TOUCH(i)    W(0x9DE + 2 * (i))      /* ball is touching the player */
#define rnd         W(0x9E2)    /* x5+1 every frame (random number) */
#define PY(i)       W(0x9E4 + 2 * (i))
#define JUMP(i)     W(0x9E8 + 2 * (i))      /* jump frame (-1 ground, -2 just landed) */
#define ball_yf     W(0x9EC)    /* ball y (1/64 pixel) */
#define ball_xor    W(0xA0E)    /* 1 = small ball with XOR (near a player) */
#define SCORE(i)    W(0xA10 + 2 * (i))
#define serve_side  W(0xA14)    /* side with the serve (initially server+2 = nobody) */
#define ball_ox     W(0xA3A)
#define ball_anim   W(0xA3C)    /* ball spin image 0..3 */
#define ai_style    W(0xA3E)    /* computer serve style 0..5 */
#define ball_xf     W(0xA40)    /* ball x (1/64 pixel) */
#define joy_max     W(0xA42)    /* joystick read limit */
#define joy_center  W(0xA44)    /* count read when centered */
#define serving     W(0xA4B)    /* 1 = waiting for serve (ball is still) */
#define minby       W(0xA4D)    /* highest y reached by this ball */

/* Images */
#define BALL(f, x)   IMG(0x966 + 8 * (f) + 2 * ((x) & 3))  /* small ball (XOR) */
#define P1IMG(p, x)  IMG(0x994 + 8 * (p) + 2 * ((x) & 3))
#define P2IMG(p, x)  IMG(0x9EE + 8 * (p) + 2 * ((x) & 3))
#define BIGBALL(f, x) IMG(0xA18 + 8 * (f) + 2 * ((x) & 3)) /* hollow-border ball (drawn over) */
#define NETIMG      IMG(0x9B4)
#define EDGE_TB     IMG(0x9BA)  /* top/bottom border piece */
#define HILITE      IMG(0x9C2)  /* menu bar */
#define EDGE_L      IMG(0x9DA)
#define EDGE_R      IMG(0xA38)

/* ---- av.c ---- */
int  av_main(void);
void kbd_isr(u8 sc);           /* original 0C5D (interrupt 9) */

/* Assembly helpers from the original (22BF..2461) */
void vsync(void);
void putimg(int x, int y, const u8 *p);
void xorimg(int x, int y, const u8 *p);
void clrimg(int x, int y, const u8 *p);

/* ---- avdata.c ---- */
extern const u8 ds_init[0x2B8];
extern const u8 drv_font[0x7B - 0x41][8];   /* font inside the BGI CGA driver, 'A'..'z' */
extern const u8 rom_font[128][8];           /* BIOS ROM 8x8 (F000:FA6E, DOSBox) */

/* ---- bgi.c : BGI functions called by the original (CGA 320x200, on cga[]) ---- */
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

/* ---- Platform (sys_dos.c / tools/hosttest.c) ---- */
void sys_vsync(void);          /* wait for vertical retrace (when showing the screen) */
void sys_setmode(int mode);    /* int 10h mode (4 = CGA, 3 = text) */
int  sys_kbhit(void);
int  sys_getch(void);
int  sys_bioskey(void);        /* bioskey(0): scan<<8 | ASCII */
void sys_hook_kbd(int on);
u8   sys_inportb(u16 port);    /* 201h (joystick) */
void sys_outportb(u16 port, u8 v);
int  sys_mouse(int ax, int *pbx, int *pcx);   /* int 33h: return value = ax */
int  sys_equip(void);          /* int 11h */
void sys_sound(unsigned hz);
void sys_nosound(void);
void sys_delay(unsigned ms);
int  sys_open_dat(void);       /* open AV.DAT (0 = missing) */
int  sys_read_dat(void *buf, unsigned n);
void sys_close_dat(void);
void sys_puts(const char *s);  /* one line in text mode (printf) */
void *sys_malloc(unsigned n);
#endif
