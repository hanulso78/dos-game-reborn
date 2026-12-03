/* hanfont.h  -  Hangul text (remaster) */
#ifndef HANFONT_H
#define HANFONT_H

#define HAN_H   12      /* glyph height */
#define HAN_W   12      /* Hangul width */
#define ASC_W   6       /* Latin width */

int  han_load(const char *hangul, const char *latin);
int  han_width(const char *s);
void han_draw(unsigned char *buf, int x, int y, const char *s, int clr, int sc);
void han_shadow(unsigned char *buf, int x, int y, const char *s, int clr, int shadow, int sc);
void han_center(unsigned char *buf, int cx, int y, const char *s, int clr, int shadow, int sc);

#endif
