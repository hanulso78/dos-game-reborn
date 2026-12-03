/* ld.h - 로더 (원본 DLOAD.EXE 의 "Digger's Loader v2.9b", Mikel soft 1991) */
#ifndef LD_H
#define LD_H
#include <setjmp.h>
#include "dig.h"

/* ---- 게임에서 로더로 (ld_hooks.c) ---- */
#define LD_TOLOADER 0
#define LD_TODOS    1
#define LD_REBOOT   2

extern jmp_buf ld_jmp;
extern volatile int ld_quit;
void ld_setspeed(int x10);
void ld_leveltext(int level);

/* ---- 그림(PIC) ----
 * 메모리 모양 (0x52C 바이트, 원본 main 의 [bp-0x5ac]):
 *   0000  보너스 점수 (낱말)
 *   0002  판 8 개 x 150 칸 (15 x 10), 글자 ' ' 'H' 'V' 'S' 'C' 'B'
 *   04B2  이름 12 바이트
 *   04BE  최고 점수 표 110 바이트
 * 파일 (0x2D6 바이트): 판 두 칸을 한 바이트(자리값 10)로, 이름/점수는 -0x28, 끝에 검사합 */
#define PIC_SIZE  0x52c
#define PIC_FILE  0x2d6
#define MAXPICS   50
#define NAMELEN   15

/* lddata.c (원본은 LZW 로 눌러 둔 것을 0744:03A9 로 푼다) */
extern const u8 ld_splash_cga[16200];
extern const u8 ld_splash_vga[64000];
extern const u8 ld_helptext[];

/* ld_pic.c (그림 파일, 게임에 넣기/빼기) */
void ld_loadpic(u8 *pic, int sel, char names[][NAMELEN], int writable);   /* 0957 */
void pic_pack(u8 *pic);                    /* 098E:0007 */
void pic_unpack(u8 *pic);                  /* 098E:00A9 */
void ld_savepic(int sel, char names[][NAMELEN], u8 *pic);    /* 0B82 */
void ld_patch(const u8 *pic);              /* 09A2: 게임 이미지에 그림을 넣는다 */
void ld_newgame(void);                     /* 0630:0218 앞부분: 깨끗한 게임 이미지 + 넣은 그림 */
void ld_savescores(u8 *pic, int sel, char names[][NAMELEN]);  /* 09C0 */

/* ld_main.c */
extern int  ld_video;                      /* 1 CGA, 2 VGA (0D85) */
extern long ld_calib;                      /* 0909: 2 틱 동안 빈 고리를 돈 수 */
void ld_cls(void);                         /* 0D5E: 화면을 흩어지듯 지운다 */
void ld_flushkeys(void);                   /* 08D2 */
int  ld_mainmenu(void);                    /* 08D5: 1..7 */
int  ld_listpics(char names[][NAMELEN]);   /* 091B: 마지막 번호 (-1 = 없음) */
int  ld_picmenu(int last, char names[][NAMELEN], int mode);    /* 0924 */
int  ld_choosepic(char names[][NAMELEN], u8 *pic, int mode, int writable); /* 0915 */
void ld_delay_calib(long n);               /* 원본의 "for (l = 0; l < n; l++);" (n 은 ld_calib 에 견준 수) */
void ld_beep(void);                        /* 0AA1: printf("\a") */

/* ld_edit.c (편집기 09F2 와 그림 그리기 0BAD..0D38) */
int  ld_edit(int edit, u8 *pic);           /* 09F2: edit 0 = 보기만, 1 = 고치기.  고쳤으면 1 */
/* 개선판이 편집기 판을 256색으로 다시 그릴 때 보는 것 (원본에는 없다) */
struct ld_edview { const u8 *pic; int lev, cx, cy, curs, active; };
extern struct ld_edview ld_ev;

/* ld_attr.c (속성 0AC9, 점수표 0CAB/0C9B, 새 그림 0B8E, 알림 창들) */
void ld_attr(int sel, char names[][NAMELEN], u8 *pic, int writable);  /* 0AC9 */
void ld_newpic(int writable, char names[][NAMELEN], u8 *pic);        /* 0B8E */
void ld_msg_wprotect(void);                /* 0AA2 */
int  ld_askclear(void);                    /* 0B29 */
void ld_help(const char *text);            /* 0D62 */

/* 플랫폼 (sys_dos.c / hosttest.c) */
int  bioskey(int cmd);                     /* 0: 기다려 읽기, 1: 있나 보기 (없으면 0) */
long biostime0(void);                      /* BIOS 틱 (18.2 Hz) */
void sys_delay_ms(int ms);
int  ld_findfirst(const char *pat, char *name);  /* 0 = 찾음, name 에 파일 이름 (8.3) */
int  ld_findnext(char *name);
#endif
