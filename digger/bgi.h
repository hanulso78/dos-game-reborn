/* bgi.h - the part of Borland BGI used by the loader (CGA 320x200 4 colors, CGAC0), on top of cga[]
 *
 * The original loader turns on mode 4 with initgraph(CGA, CGAC0) and uses only the SMALL font
 * (settextstyle(2,0,4)).  Here the same function names plot the same dots into cga[] (B800 layout: even rows 0000.., odd rows 2000..).
 * The font dots were captured from what the original BGI drew (bgifont.c).
 * CGA has only one page, so setactivepage/setvisualpage do nothing.
 */
#ifndef BGI_H
#define BGI_H

#define COPY_PUT 0
#define XOR_PUT  1
#define OR_PUT   2
#define AND_PUT  3
#define NOT_PUT  4

void initgraph_cga(void);          /* initgraph(&gd=CGA, &gm=CGAC0, "") */
void closegraph(void);             /* to text mode 3 */
void setcolor(int c);
int  getcolor(void);
void line(int x1, int y1, int x2, int y2);
void rectangle(int l, int t, int r, int b);
void putpixel(int x, int y, int c);
int  getpixel(int x, int y);
unsigned imagesize(int l, int t, int r, int b);
void getimage(int l, int t, int r, int b, void *buf);   /* BGI layout: width-1, height-1 (two words) + dots per row */
void putimage(int l, int t, const void *buf, int op);
void setfillstyle(int pattern, int color);
void floodfill(int x, int y, int border);
void settextstyle(int font, int dir, int size);         /* only (2,0,4) */
void outtextxy(int x, int y, const char *s);
int  textwidth(const char *s);
void setactivepage(int p);
void setvisualpage(int p);

/* Font (bgifont.c) */
extern const signed char bgi_font_data[];
extern const unsigned short bgi_font_off[95];
#endif
