/* bgi.h - 로더가 쓰는 Borland BGI 의 일부 (CGA 320x200 4색, CGAC0) 를 cga[] 위에
 *
 * 원본 로더는 initgraph(CGA, CGAC0) 로 모드 4 를 켜고 SMALL 글꼴(settextstyle(2,0,4))
 * 하나만 쓴다.  여기서는 같은 함수 이름으로 cga[] (B800 모양: 짝수 줄 0000.., 홀수 줄 2000..)
 * 에 같은 점을 찍는다.  글꼴 점은 원본 BGI 가 그린 것을 떠 온 것이다 (bgifont.c).
 * 쪽(page)은 CGA 에 하나뿐이라 setactivepage/setvisualpage 는 아무 일도 않는다.
 */
#ifndef BGI_H
#define BGI_H

#define COPY_PUT 0
#define XOR_PUT  1
#define OR_PUT   2
#define AND_PUT  3
#define NOT_PUT  4

void initgraph_cga(void);          /* initgraph(&gd=CGA, &gm=CGAC0, "") */
void closegraph(void);             /* 글자 모드 3 으로 */
void setcolor(int c);
int  getcolor(void);
void line(int x1, int y1, int x2, int y2);
void rectangle(int l, int t, int r, int b);
void putpixel(int x, int y, int c);
int  getpixel(int x, int y);
unsigned imagesize(int l, int t, int r, int b);
void getimage(int l, int t, int r, int b, void *buf);   /* BGI 모양: 폭-1, 높이-1 (낱말 둘) + 줄마다 점들 */
void putimage(int l, int t, const void *buf, int op);
void setfillstyle(int pattern, int color);
void floodfill(int x, int y, int border);
void settextstyle(int font, int dir, int size);         /* (2,0,4) 만 */
void outtextxy(int x, int y, const char *s);
int  textwidth(const char *s);
void setactivepage(int p);
void setvisualpage(int p);

/* 글꼴 (bgifont.c) */
extern const signed char bgi_font_data[];
extern const unsigned short bgi_font_off[95];
#endif
