/* ld.h - loader (the original DLOAD.EXE's "Digger's Loader v2.9b", Mikel soft 1991) */
#ifndef LD_H
#define LD_H
#include <setjmp.h>
#include "dig.h"

/* ---- from the game to the loader (ld_hooks.c) ---- */
#define LD_TOLOADER 0
#define LD_TODOS    1
#define LD_REBOOT   2

extern jmp_buf ld_jmp;
extern volatile int ld_quit;
void ld_setspeed(int x10);
void ld_leveltext(int level);

/* ---- picture (PIC) ----
 * Memory layout (0x52C bytes, [bp-0x5ac] in the original main):
 *   0000  bonus score (word)
 *   0002  8 levels x 150 cells (15 x 10), characters ' ' 'H' 'V' 'S' 'C' 'B'
 *   04B2  name, 12 bytes
 *   04BE  high score table, 110 bytes
 * File (0x2D6 bytes): two cells per byte (base 10), name/scores are -0x28, checksum at the end */
#define PIC_SIZE  0x52c
#define PIC_FILE  0x2d6
#define MAXPICS   50
#define NAMELEN   15

/* lddata.c (the original unpacks LZW-compressed data at 0744:03A9) */
extern const u8 ld_splash_cga[16200];
extern const u8 ld_splash_vga[64000];
extern const u8 ld_helptext[];

/* ld_pic.c (picture files, putting into / taking out of the game) */
void ld_loadpic(u8 *pic, int sel, char names[][NAMELEN], int writable);   /* 0957 */
void pic_pack(u8 *pic);                    /* 098E:0007 */
void pic_unpack(u8 *pic);                  /* 098E:00A9 */
void ld_savepic(int sel, char names[][NAMELEN], u8 *pic);    /* 0B82 */
void ld_patch(const u8 *pic);              /* 09A2: put the picture into the game image */
void ld_newgame(void);                     /* front part of 0630:0218: clean game image + inserted picture */
void ld_savescores(u8 *pic, int sel, char names[][NAMELEN]);  /* 09C0 */

/* ld_main.c */
extern int  ld_video;                      /* 1 CGA, 2 VGA (0D85) */
extern long ld_calib;                      /* 0909: empty loop iterations during 2 ticks */
void ld_cls(void);                         /* 0D5E: clear the screen in a scattering pattern */
void ld_flushkeys(void);                   /* 08D2 */
int  ld_mainmenu(void);                    /* 08D5: 1..7 */
int  ld_listpics(char names[][NAMELEN]);   /* 091B: last index (-1 = none) */
int  ld_picmenu(int last, char names[][NAMELEN], int mode);    /* 0924 */
int  ld_choosepic(char names[][NAMELEN], u8 *pic, int mode, int writable); /* 0915 */
void ld_delay_calib(long n);               /* the original's "for (l = 0; l < n; l++);" (n is relative to ld_calib) */
void ld_beep(void);                        /* 0AA1: printf("\a") */

/* ld_edit.c (editor 09F2 and picture drawing 0BAD..0D38) */
int  ld_edit(int edit, u8 *pic);           /* 09F2: edit 0 = view only, 1 = modify.  1 if modified */
/* What the remaster looks at when redrawing the editor level in 256 colors (not in the original) */
struct ld_edview { const u8 *pic; int lev, cx, cy, curs, active; };
extern struct ld_edview ld_ev;

/* ld_attr.c (attributes 0AC9, score table 0CAB/0C9B, new picture 0B8E, message windows) */
void ld_attr(int sel, char names[][NAMELEN], u8 *pic, int writable);  /* 0AC9 */
void ld_newpic(int writable, char names[][NAMELEN], u8 *pic);        /* 0B8E */
void ld_msg_wprotect(void);                /* 0AA2 */
int  ld_askclear(void);                    /* 0B29 */
void ld_help(const char *text);            /* 0D62 */

/* platform (sys_dos.c / hosttest.c) */
int  bioskey(int cmd);                     /* 0: wait and read, 1: peek (0 if none) */
long biostime0(void);                      /* BIOS ticks (18.2 Hz) */
void sys_delay_ms(int ms);
int  ld_findfirst(const char *pat, char *name);  /* 0 = found, file name (8.3) in name */
int  ld_findnext(char *name);
#endif
