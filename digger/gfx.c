/* gfx.c - CGA 화면과 스프라이트  (원본은 어셈블리, CS:03F4..0DB9)
 *
 * 스프라이트 16 개(0..15)와 배경 지우기/글자용 보조 스프라이트 16 번.
 * 스프라이트를 옮기면 겹치는 스프라이트를 모두 찾아(겹침이 번지는 것까지)
 * 배경을 되돌린 뒤 차례표(g_sprorder) 순서로 다시 그린다.
 * 좌표 x 는 점(0..319, 4 의 배수로 맞춘다), y 는 줄(0..199).
 */
#include "dig.h"
#ifdef DIGVGA
#include "vga.h"
#endif

/* 0418: B800:0000 에 55 를 써서 CGA 메모리가 있는지 본다 */
static int cga_present(void)
{
    cga[0] = 0x55;
    return cga[0] == 0x55;
}

/* 050B: 귀선 기다리기를 켰으면 수직 귀선이 올 때까지 기다린다 */
static void wait_retrace(void)
{
    if (g_waitretr == 0)
        return;
    while ((sys_in(0x3da) & 8) == 0)
        ;
}

/* 048A: 화면 끄기 (3D8 = 02) */
void gfx_videooff(void)
{
    wait_retrace();
    sys_out(0x3d8, 2);
}

/* 04A0: 화면 켜기 (3D8 = 0A, 320x200 4 색) */
void gfx_videoon(void)
{
    wait_retrace();
    sys_out(0x3d8, 0x0a);
}

/* 04B9: 화면 전체를 색 c 로 */
void gfx_cls(int c)
{
    u8 b = c & 3;
    unsigned i;
    scr_dirty = 1;
    b |= b << 2;
    b |= b << 4;
    gfx_videooff();
    for (i = 0; i < 0x4000; i++)
        cga[i] = b;
    gfx_videoon();
#ifdef DIGVGA
    vga_cls(c);
#endif
}

/* 0429: 320x200 4 색 모드로 */
static void gfx_mode(void)
{
    gfx_videooff();
    sys_int10_setmode(4);
    sys_int10_palette(1, 0);
    sys_out(0x3d9, 0x20);
    g_colsel = 0x20;
    gfx_cls(0);
    /* 원본은 여기서 호출을 돌아오는 자리에 dec word [bp+di] 가 박혀 있다.
       bp+di 는 늘 DS:002A (쓰지 않는 argv 칸) 이다. */
    DW(0x2a)--;
}

/* 03FC: 화면 준비. CGA 가 없으면 0 */
int gfx_init(void)
{
    if (cga_present()) {
        gfx_mode();
        /* 0456: 흑백 카드가 있을 때만 DS:0263 의 알림을 찍는다 - 컬러이므로 생략 */
        return -1;
    }
    return 0;
}

/* 04F2: 팔레트 (0 = 초록/빨강/갈색, 1 = 하늘/분홍/흰) */
void gfx_setpal(int p)
{
    g_colsel = (g_colsel & 0xdf) | ((p & 1) << 5);
    wait_retrace();
    sys_out(0x3d9, g_colsel);
}

/* 052B: 바탕색 */
void gfx_setbg(int c)
{
    g_colsel = (g_colsel & 0xf0) | (c & 0x0f);
    wait_retrace();
    sys_out(0x3d9, g_colsel);
}

/* 0540 */
void gfx_setretrace(int on)
{
    g_waitretr = on;
}

/* 0556: 밝은 색 */
void gfx_setintens(int on)
{
    if (on & 0xff)
        g_colsel |= 0x10;
    else
        g_colsel &= 0xef;
    wait_retrace();
    sys_out(0x3d9, g_colsel);
}

/* ------------------------------------------------------------------ */
/* 화면 주소 (05CF, 0C3D, 0C9E) */

static u16 scr;         /* 원본의 di: B800 안의 오프셋 */

/* 0C3D: n 번 스프라이트 왼쪽 위의 화면 주소, 짝수 줄 표시 */
static void spr_addr(int n)
{
    u16 x = S_X(n);
    u16 y = S_Y(n);
    scr = (u16)(0x28 * ((u8)y & 0xfe));
    if (y & 1)
        scr += 0x2000;
    scr += x >> 2;
    g_oddline = (y & 1) ? 0 : 0xff;
}

/* 0C9E: 다음 줄로 (w 바이트 나아간 뒤) */
static void next_line(int n)
{
    scr -= S_W(n);
    g_oddline = ~g_oddline;
    if (g_oddline == 0xff)
        scr -= 0x1fb0;
    else
        scr += 0x2000;
}

/* 0BFF: 저장해 둔 배경을 화면에 되돌린다 */
static void spr_restore(int n)
{
    u16 src = S_SAVE(n);
    int h = S_H(n), w, k;
    scr_dirty = 1;
    spr_addr(n);
    for (; h; h--) {                     /* loop: cx=0 이면 65536 번이지만 높이는 늘 양수 */
        w = S_W(n);
        for (k = 0; k < w; k++)
            cga[scr++] = DB(src++);
        next_line(n);
    }
}

/* 0CD2: 화면의 배경을 저장한다 */
static void spr_save(int n)
{
    u16 dst = S_SAVE(n);
    int h = S_H(n), w, k;
    spr_addr(n);
    for (; h; h--) {
        w = S_W(n);
        for (k = 0; k < w; k++)
            DB(dst++) = cga[scr++];
        next_line(n);
    }
}

/* 0CF3: 가림 그림으로 그린다  (화면 = 화면 & mask | img) */
static void spr_put(int n)
{
    u16 si = 0;
    int h = S_H(n), w, k;
    scr_dirty = 1;
    spr_addr(n);
    for (; h; h--) {
        w = S_W(n);
        for (k = 0; k < w; k++) {
            u8 a = DB(S_MASK(n) + si) & cga[scr];
            a |= DB(S_IMG(n) + si);
            cga[scr] = a;
            si++;
            scr++;
        }
        next_line(n);
    }
}

/* 0C1E: 글자 (화면 = 그림 & 색) */
static void spr_putglyph(int n)
{
    u16 src = S_IMG(n);
    int h = S_H(n), w, k;
    scr_dirty = 1;
    spr_addr(n);
    for (; h; h--) {
        w = S_W(n);
        for (k = 0; k < w; k++)
            cga[scr++] = DB(src++) & g_glyphcol;
        next_line(n);
    }
}

/* ------------------------------------------------------------------ */
/* 겹침 */

/* 0B05: k 와 n 의 그림 네모가 겹치는가 */
static int overlap(int k, int n)
{
    if (S_X(k) >= S_X(n)) {
        if (S_X(k) > (i16)(S_W(n) * 4 + S_X(n) - 1))
            return 0;
    } else {
        if ((i16)(S_W(k) * 4 + S_X(k) - 1) < S_X(n))
            return 0;
    }
    if (S_Y(k) >= S_Y(n)) {
        if (S_Y(k) > (i16)(S_H(n) + S_Y(n) - 1))
            return 0;
    } else {
        if ((i16)(S_H(k) + S_Y(k) - 1) < S_Y(n))
            return 0;
    }
    return 1;
}

/* 0B6E: 부딪힘 여백을 뺀 네모가 겹치는가 */
static int collide(int k, int n)
{
    i16 a, c;
    if (S_X(k) >= S_X(n)) {
        a = S_W(n) * 4 + S_X(n) - S_BX(n) - 1;
        c = S_X(k) + S_BX(k);
        if (c > a)
            return 0;
    } else {
        a = S_W(k) * 4 + S_X(k) - S_BX(k) - 1;
        c = S_X(n) + S_BX(n);
        if (a < c)
            return 0;
    }
    if (S_Y(k) >= S_Y(n)) {
        a = S_H(n) + S_Y(n) - S_BY(n) - 1;
        c = S_Y(k) + S_BY(k);
        if (c > a)
            return 0;
    } else {
        a = S_H(k) + S_Y(k) - S_BY(k) - 1;
        c = S_Y(n) + S_BY(n);
        if (a < c)
            return 0;
    }
    return 1;
}

/* 0A7C, 0A65 */
static void clear_recol(void)
{
    int k;
    for (k = 0; k < 17; k++)
        S_RECOL(k) = 0;
}

static void clear_flags(void)
{
    int k;
    clear_recol();
    for (k = 0; k < 17; k++)
        S_REDRAW(k) = 0;
}

/* 0A90: n 과 겹치는 켜진 스프라이트에 다시 그리기 표시 (번지는 것까지).
   CGA 한 줄이 80 바이트라 (x+320, y-2) 와 (x-320, y+2) 도 같은 자리다. */
static void mark_overlaps(int n)
{
    int k;
    if (S_RECOL(n) == -1)
        return;
    S_RECOL(n) = -1;
    for (k = 0; k < 16; k++) {
        if (S_EN(k) != -1 || k == n)
            continue;
        if (overlap(k, n)) {
            S_REDRAW(k) = -1;
            mark_overlaps(k);
        }
        S_X(k) += 0x140;
        S_Y(k) -= 2;
        if (overlap(k, n)) {
            S_REDRAW(k) = -1;
            mark_overlaps(k);
        }
        S_X(k) -= 0x280;
        S_Y(k) += 4;
        if (overlap(k, n)) {
            S_REDRAW(k) = -1;
            mark_overlaps(k);
        }
        S_X(k) += 0x140;
        S_Y(k) -= 2;
    }
}

/* 0D48: n 과 부딪힌 스프라이트의 비트 모음 */
static i16 collisions(int n)
{
    int k;
    u16 r = 0;
    for (k = 0; k < 16; k++) {
        if (S_EN(k) != -1 || k == n)
            continue;
        if (collide(k, n))
            r |= 1 << k;
        S_X(k) += 0x140;
        S_Y(k) -= 2;
        if (collide(k, n))
            r |= 1 << k;
        S_X(k) -= 0x280;
        S_Y(k) += 4;
        if (collide(k, n))
            r |= 1 << k;
        S_X(k) += 0x140;
        S_Y(k) -= 2;
    }
    return r;
}

/* 0D13: 표시된 것을 차례표 순서로 그린다 */
static void draw_marked(void)
{
    int c;
    u16 si = g_sprorder;
    for (c = 0; c < 16; c++) {
        int k = DW(si);
        if (S_REDRAW(k) == -1)
            spr_put(k);
        si += 2;
    }
}

/* 0D30: 표시된 것의 배경을 되돌린다 */
static void restore_marked(void)
{
    int k;
    for (k = 0; k < 16; k++)
        if (S_REDRAW(k) == -1)
            spr_restore(k);
}

/* 0CBA: 표시된 것의 배경을 저장한다 */
static void save_marked(void)
{
    int k;
    for (k = 0; k < 16; k++)
        if (S_REDRAW(k) == -1)
            spr_save(k);
}

/* ------------------------------------------------------------------ */
/* 바깥에서 부르는 것 */

/* 0754: 스프라이트 만들기 */
void spr_create(int n, u16 img, u16 mask, u16 save, i16 w, i16 h, i16 bx, i16 by)
{
    n &= 15;
    S_NIMG(n) = img;   S_IMG(n) = img;
    S_NMASK(n) = mask; S_MASK(n) = mask;
    S_SAVE(n) = save;
    S_NW(n) = w;       S_W(n) = w;
    S_NH(n) = h;       S_H(n) = h;
    S_NBX(n) = bx;     S_BX(n) = bx;
    S_NBY(n) = by;     S_BY(n) = by;
    S_EN(n) = 0;
}

/* 0804: 다음에 그릴 그림 */
void spr_init(int n, u16 img, u16 mask, i16 w, i16 h, i16 bx, i16 by)
{
    n &= 15;
    S_NIMG(n) = img;
    S_NMASK(n) = mask;
    S_NW(n) = w;
    S_NH(n) = h;
    S_NBX(n) = bx;
    S_NBY(n) = by;
}

/* 0935: 새로 그리기 */
static i16 spr_drawnew(int n)
{
    S_IMG(n) = S_NIMG(n);
    S_MASK(n) = S_NMASK(n);
    S_W(n) = S_NW(n);
    S_H(n) = S_NH(n);
    S_BX(n) = S_NBX(n);
    S_BY(n) = S_NBY(n);
    clear_flags();
    mark_overlaps(n);
    restore_marked();
    spr_save(n);
    S_EN(n) = -1;
    S_REDRAW(n) = -1;
    draw_marked();
    return collisions(n);
}

/* 07B1 */
i16 spr_draw(int n, i16 x, i16 y)
{
    n &= 15;
    S_X(n) = x & 0xfffc;
    S_Y(n) = y;
    return spr_drawnew(n);
}

/* 07D3, 0984: 지우기 */
void spr_erase(int n)
{
    n &= 15;
    spr_restore(n);
    S_EN(n) = 0;
    clear_flags();
    mark_overlaps(n);
    draw_marked();
}

/* 07E4, 0997: 옮겨 그리기 */
i16 spr_move(int n, i16 x, i16 y)
{
    i16 ox, oy, ow, oh;
    n &= 15;
    S_NX = x & 0xfffc;
    S_NY = y;
    clear_flags();
    mark_overlaps(n);
    ox = S_X(n); oy = S_Y(n); ow = S_W(n); oh = S_H(n);
    S_X(n) = S_NX;
    S_Y(n) = S_NY;
    S_W(n) = S_NW(n);
    S_H(n) = S_NH(n);
    clear_recol();
    mark_overlaps(n);
    S_H(n) = oh; S_W(n) = ow; S_Y(n) = oy; S_X(n) = ox;
    S_REDRAW(n) = -1;
    restore_marked();
    S_X(n) = S_NX;
    S_Y(n) = S_NY;
    S_IMG(n) = S_NIMG(n);
    S_MASK(n) = S_NMASK(n);
    S_W(n) = S_NW(n);
    S_H(n) = S_NH(n);
    S_BX(n) = S_NBX(n);
    S_BY(n) = S_NBY(n);
    spr_save(n);
    draw_marked();
    return collisions(n);
}

/* 083C: 그리는 차례표 (0 이면 기본 0627) */
void spr_setorder(u16 tab)
{
    if (tab == 0)
        tab = 0x627;
    g_sprorder = tab;
}

/* 084F, 0A32: 네모 자리의 스프라이트 배경을 되돌린다 (배경을 고치기 전에) */
void spr_clearmisc(i16 x, i16 y, i16 w, i16 h)
{
    S_X(16) = x;
    S_Y(16) = y;
    S_W(16) = w;
    S_H(16) = h;
    clear_flags();
    mark_overlaps(16);
    restore_marked();
}

/* 0876: 되돌렸던 스프라이트의 배경을 다시 저장하고 다시 그린다 */
void spr_drawmisc(void)
{
    save_marked();
    draw_marked();
}

/* 08AD: 배경에 그림 찍기 (가림 그림) */
void spr_misc(i16 x, i16 y, u16 img, u16 mask, i16 w, i16 h)
{
    S_X(16) = x & 0xfffc;
    S_Y(16) = y;
    S_IMG(16) = img;
    S_MASK(16) = mask;
    S_W(16) = w;
    S_H(16) = h;
    spr_put(16);
#ifdef DIGVGA
    vga_stamp(x, y, img, mask, w, h);
#endif
}

/* 08E5: 글자 하나 (그림 앞 두 바이트가 폭, 높이) */
void spr_glyph(i16 x, i16 y, u16 img, int col)
{
    u8 c = col & 3, b = 0;
    S_X(16) = x & 0xfffc;
    S_Y(16) = y;
    S_W(16) = DB(img);
    S_H(16) = DB(img + 1);
    S_IMG(16) = img + 2;
    b |= c; c <<= 2;
    b |= c; c <<= 2;
    b |= c; c <<= 2;
    b |= c;
    g_glyphcol = b;
    spr_putglyph(16);
#ifdef DIGVGA
    vga_glyph(x, y, img, col);
#endif
}
