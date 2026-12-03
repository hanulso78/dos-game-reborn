/* hanfont.h  -  한글 글자 (개선판) */
#ifndef HANFONT_H
#define HANFONT_H

#define HAN_H   12      /* 글자 높이 */
#define HAN_W   12      /* 한글 폭 */
#define ASC_W   6       /* 로마자 폭 */

int  han_load(const char *hangul, const char *latin);
int  han_width(const char *s);
void han_draw(unsigned char *buf, int x, int y, const char *s, int clr, int sc);
void han_shadow(unsigned char *buf, int x, int y, const char *s, int clr, int shadow, int sc);
void han_center(unsigned char *buf, int cx, int y, const char *s, int clr, int shadow, int sc);

#endif
