/* vga.h - remaster 256-color screen */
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

/* called from game drawing (gfx.c, draw.c) */
void vga_cls(int c);
void vga_titlepic(void);
void vga_stamp(i16 x, i16 y, u16 img, u16 mask, i16 w, i16 h);
void vga_glyph(i16 x, i16 y, u16 img, int col);
void vga_leveltext(int level);

/* platform */
void vga_init(void);
void vga_compose(u8 *out);             /* background + sprites -> 320x200 */
void vga_palette(u8 *pal, u8 colsel);  /* palette to use now (768) */
extern int vga_paldirty;
void vga_ldview(u8 *out);
void vga_uipalette(u8 *pal);           /* loader screen colors (192..255) */
void vga_uiview(u8 *out, int editor);  /* the loader's CGA screen in 256 colors (vga_ui.c) */              /* the loader editor level in 256 colors (ld_ev) */
#endif
