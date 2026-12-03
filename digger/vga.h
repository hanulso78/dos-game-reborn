/* vga.h - 개선판 256색 화면 */
#ifndef VGA_H
#define VGA_H
#include "dig.h"

struct vgasprite { const char *name; int w, h; const u8 *px; };
struct vgamap { u16 img; int spr; };
struct vgadirt { const u8 *tile; const u8 *pal; int tunnel; };

extern const u8 vga_basepal[768];
extern const struct vgasprite vga_sprites[];
extern const int vga_nsprites;
extern const struct vgamap vga_imgmap[];
extern const struct vgadirt vga_dirt[8];
extern const u8 vga_font[][156];
extern const char vga_fontchars[];
extern const u8 vga_title[64000];

#define DIRT_W 320
#define DIRT_H 200
#define DIRT_BASE 192

/* 게임 그리기에서 부르는 곳 (gfx.c, draw.c) */
void vga_cls(int c);
void vga_titlepic(void);
void vga_stamp(i16 x, i16 y, u16 img, u16 mask, i16 w, i16 h);
void vga_glyph(i16 x, i16 y, u16 img, int col);
void vga_leveltext(int level);

/* 플랫폼 */
void vga_init(void);
void vga_compose(u8 *out);             /* 배경 + 스프라이트 -> 320x200 */
void vga_palette(u8 *pal, u8 colsel);  /* 지금 쓸 팔레트 (768) */
extern int vga_paldirty;
void vga_ldview(u8 *out);
void vga_uipalette(u8 *pal);           /* 로더 화면 색 (192..255) */
void vga_uiview(u8 *out, int editor);  /* 로더의 CGA 화면을 256색으로 (vga_ui.c) */              /* 로더 편집기 판을 256색으로 (ld_ev) */
#endif
