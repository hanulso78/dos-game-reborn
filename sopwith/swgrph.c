/* ============================================================================
 *  swgrph.c  -  그리기 (원본은 어셈블리, 코드 07B3..0D15 와 053C..06AA)
 * ----------------------------------------------------------------------------
 *  원본은 CGA 320x200 4색 화면 메모리(B800)에 바로 그린다.  한 바이트에 점 4개
 *  (왼쪽 점이 높은 비트), 짝수 줄은 0000 부터, 홀수 줄은 2000 부터.
 *  스프라이트는 모두 XOR 로 그려서, 같은 자리에 한 번 더 그리면 지워진다.
 *
 *  아래쪽 계기판/지도는 데이터 세그먼트 안의 "화면 밖 버퍼"(2604, 8K)에 먼저
 *  그린 뒤 화면 아래 절반으로 옮긴다.  그 뒤로 이 버퍼 구석은 충돌 검사용
 *  그림판으로 쓴다 (swcollsn.c).  버퍼는 줄 간격이 1000h 이고, 주소 계산은
 *  화면과 같게 하되 기준을 2604-1000 으로 잡아 아래 절반만 버퍼에 들어가게 했다.
 *
 *  이 판은 두 메모리를 배열로 두고 주소 계산(16비트로 넘치는 것까지)을
 *  어셈블리 그대로 따라간다.  충돌 결과가 점 단위로 원본과 같아야 하기 때문이다.
 *
 *  글자는 원본이 BIOS(int 10h)로 찍었다.  BIOS 가 그래픽 화면에 글자를 찍는
 *  방식(8x8 글꼴, 색 비트 7 이면 XOR)을 흉내 낸다.
 * ========================================================================== */
#include <string.h>
#include "sw.h"

unsigned char cgascreen[0x10000];       /* B800 세그먼트 (앞 16K 가 화면) */
unsigned char dsimage[0x10000];         /* 데이터 세그먼트 흉내 - 버퍼 자리만 쓴다 */

#define BUFSEG      0x2604              /* 버퍼가 있던 데이터 세그먼트 오프셋 */

static unsigned char *dispseg = cgascreen;  /* 4622 */
static unsigned short dispoff;              /* 4624 */
static unsigned short interlace = 0x2000;   /* 4626 */
static unsigned char savegrnd[SCR_WDTH];    /* 085F 지난번 그린 땅 */

#define SEG(off)    dispseg[(unsigned short)(off)]

/* ---------------------------------------------------------------------------
 *  원래: 3AA3 3A81  그릴 곳 정하기
 * ------------------------------------------------------------------------- */
void setvscreen(void)
{
    dispseg = cgascreen;
    dispoff = 0;
    interlace = 0x2000;
}

void setvbuffer(void)
{
    dispseg = dsimage;
    dispoff = BUFSEG - 0x1000;
    interlace = 0x1000;
}

/* 원래: 3B2C */
void clrbuffer(void)
{
    memset(dsimage + BUFSEG, 0, 0x2000);
}

/* 원래: 3ABF  화면 위 절반을 지우고 아래 절반에 버퍼를 옮긴다 */
void copybuffer(void)
{
    memset(cgascreen, 0, 0x1000);
    memset(cgascreen + 0x2000, 0, 0x1000);
    memcpy(cgascreen + 0x1000, dsimage + BUFSEG, 0x1000);
    memcpy(cgascreen + 0x3000, dsimage + BUFSEG + 0x1000, 0x1000);
}

/* 점 (x, y) 의 바이트 주소 - y 는 아래가 0, 화면 줄은 199-y */
static unsigned short pixaddr(int x, int y, int *shift)
{
    unsigned short row = (unsigned short)(199 - y);
    unsigned short off;

    *shift = (3 - (x & 3)) * 2;
    off = (unsigned short)((((unsigned long)(row >> 1) * 320) + (unsigned short)x) >> 2);
    if (row & 1)
        off += interlace;
    return (unsigned short)(off + dispoff);
}

/* ---------------------------------------------------------------------------
 *  원래: 0992/0AAF  점 찍기 (clr 비트 7 이면 XOR)
 * ------------------------------------------------------------------------- */
void swpntcol(int x, int y, int clr)
{
    int cl;
    unsigned short off = pixaddr(x, y, &cl);
    unsigned char b, al = (unsigned char)clr;

    if (al & 0x80)
        SEG(off) ^= (unsigned char)((al & 0x7F) << cl);
    else {
        b = SEG(off);
        b ^= b & (unsigned char)(3 << cl);
        b |= (unsigned char)((al << cl) | (al >> (8 - cl)));   /* rol */
        SEG(off) = b;
    }
}

/* 원래: 0A2D/0B0D  점 찍고 원래 색을 돌려준다 */
int swpixel(int x, int y, int clr)
{
    int cl;
    unsigned short off = pixaddr(x, y, &cl);
    unsigned char old, al = (unsigned char)clr;

    old = SEG(off) & (unsigned char)(3 << cl);
    if (al & 0x80)
        SEG(off) ^= (unsigned char)((al & 0x7F) << cl);
    else {
        SEG(off) ^= old;
        SEG(off) |= (unsigned char)((al << cl) | (al >> (8 - cl)));
    }
    return old >> cl;
}

/* ---------------------------------------------------------------------------
 *  원래: 0B70  그림 그릴 준비: 오른쪽/아래 끝에서 자르기
 * ------------------------------------------------------------------------- */
struct symset {
    unsigned short off;         /* di */
    int shift;                  /* cl  (x & 3) * 2 */
    int width;                  /* al  줄마다 바이트 */
    int skip;                   /* ah  잘린 바이트 (음수면 안 잘렸다) */
    int height;                 /* bp */
    unsigned short delta;       /* bx  다음 줄로 */
    unsigned short delta2;      /* 085B */
};

static void symsetup(OBJECTS *ob, int x, int y, struct symset *s)
{
    unsigned short row = (unsigned short)(199 - y), avail;
    int w, h;

    s->shift = (x & 3) * 2;
    w = (unsigned char)(ob->ob_symwdt >> 2);
    avail = (unsigned char)(0x50 - ((unsigned short)x >> 2));
    s->skip = (signed char)(unsigned char)(w - avail);
    if (s->skip > 0)
        w = avail;
    s->width = w;
    h = (unsigned short)ob->ob_symhgt;
    if ((unsigned short)h > (unsigned short)(200 - row))
        h = (unsigned short)(200 - row);
    s->height = h;
    s->off = (unsigned short)((((unsigned long)(row >> 1) * 320) + (unsigned short)x) >> 2);
    s->delta2 = (unsigned short)(0x50 - interlace);
    s->delta = interlace;
    if (row & 1) {
        s->off += interlace;
        s->delta = s->delta2;
        s->delta2 = interlace;
    }
    s->off += dispoff;
}

static int ispixel(OBJECTS *ob)
{
    return ob->ob_symhgt == 1 && ob->ob_symwdt == 1;
}

/* 그림 주소가 색 값이나 0 으로 남아 있으면 원본처럼 데이터 세그먼트 앞부분을 읽는다 */
static const unsigned char *symdata(const unsigned char *sym)
{
    if ((uintptr_t)sym < 0x100)
        return dslow + (uintptr_t)sym;
    return sym;
}

static void nextline(struct symset *s)
{
    unsigned short t;

    s->off += s->delta;
    t = s->delta;
    s->delta = s->delta2;
    s->delta2 = t;
}

/* ---------------------------------------------------------------------------
 *  원래: 0A4A  그림을 XOR 로 (편 2 는 색 1 <-> 2 를 바꾸고 3 은 지운다)
 * ------------------------------------------------------------------------- */
void drawsym(OBJECTS *ob, int x, int y, const unsigned char *sym, int clr)
{
    struct symset s;
    unsigned char mask = cgamask[clr & 3], ch, dh, dl;
    int line, i;
    unsigned short di;

    if (ispixel(ob)) {
        swpntcol(x, y, CLRSYM(sym));
        return;
    }
    symsetup(ob, x, y, &s);
    if (!(s.width | ((s.skip & 0xFF) << 8)))    /* 원본: or ax,ax (폭 0 이면 점으로) */
        return;
    sym = symdata(sym);
    for (line = s.height; line; --line) {       /* bp 가 0 이면 65536 번 - 쓰이지 않는다 */
        di = s.off;
        ch = 0;
        for (i = 0; i < (s.width ? s.width : 256); ++i) {
            dh = (unsigned char)(*sym >> s.shift);
            dl = (unsigned char)(*sym << (8 - s.shift));
            dh |= ch;
            dh ^= cgaxor[dh] & mask;
            SEG(di) ^= dh;
            ch = dl;
            ++sym;
            ++di;
        }
        if (s.skip >= 0)
            sym += s.skip;
        else if (ch) {
            ch ^= cgaxor[ch] & mask;
            SEG(di) ^= ch;
        }
        nextline(&s);
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 09AF  충돌 검사: 그림을 XOR 로 그리면서 이미 있던 점과 겹치는지
 * ------------------------------------------------------------------------- */
int collsym(int x, int y, OBJECTS *ob)
{
    struct symset s;
    const unsigned char *sym = ob->ob_newsym;
    unsigned char ch, dh, dl, hit = 0;
    int line, i;
    unsigned short di;

    if (ispixel(ob))
        return swpixel(x, y, CLRSYM(sym));
    symsetup(ob, x, y, &s);
    sym = symdata(sym);
    for (line = s.height; line; --line) {
        di = s.off;
        ch = 0;
        for (i = 0; i < (s.width ? s.width : 256); ++i) {
            dh = (unsigned char)(*sym >> s.shift);
            dl = (unsigned char)(*sym << (8 - s.shift));
            dh |= ch;
            hit |= cgaxor[dh] & SEG(di);
            SEG(di) ^= dh;
            ch = dl;
            ++sym;
            ++di;
        }
        if (s.skip >= 0)
            sym += s.skip;
        else if (ch) {
            hit |= cgaxor[ch] & SEG(di);
            SEG(di) ^= ch;
        }
        nextline(&s);
    }
    return hit;
}

/* 원래: 096F  충돌 그림판에 객체를 */
void colldraw(int x, int y, OBJECTS *ob)
{
    drawsym(ob, x, y, ob->ob_newsym, ob->ob_clr);
}

/* 원래: 093C  충돌 그림판(버퍼 아래 구석 48x16)을 지운다 */
void collclear(void)
{
    unsigned short si = (unsigned short)(dispoff + 0x1EF0), di;
    int bank, n;

    for (bank = 0; bank < 2; ++bank) {
        di = si;
        for (n = 0; n < 8; ++n) {
            memset(&SEG(di), 0, 12);    /* 버퍼 안이므로 넘치지 않는다 */
            di -= 0x50;
        }
        si += interlace;
    }
}

/* ---------------------------------------------------------------------------
 *  원래: 07B3  객체 그리기 - 바뀐 것만 지웠다 다시 그린다
 * ------------------------------------------------------------------------- */
void swdisp(void)
{
    OBJECTS *ob;

    setvscreen();
    for (ob = objtop; ob; ob = ob->ob_next) {
        if (!(ob->ob_delflg && ob->ob_drawflg && ob->ob_symhgt != 1
              && ob->ob_oldsym == ob->ob_newsym && ob->ob_y == ob->ob_oldy
              && ob->ob_oldx + displx == ob->ob_x)) {
            if (ob->ob_delflg)
                drawsym(ob, ob->ob_oldx, ob->ob_oldy, ob->ob_oldsym, ob->ob_clr);
            if (!ob->ob_drawflg)
                continue;
            if (ob->ob_x < displx || ob->ob_x > disprx) {
                ob->ob_drawflg = 0;
                continue;
            }
            ob->ob_oldx = ob->ob_x - displx;
            ob->ob_oldy = ob->ob_y;
            drawsym(ob, ob->ob_oldx, ob->ob_oldy, ob->ob_newsym, ob->ob_clr);
        }
        if (ob->ob_drawf)
            (*ob->ob_drawf)(ob);
    }
    for (ob = deltop; ob; ob = ob->ob_next)
        if (ob->ob_delflg)
            drawsym(ob, ob->ob_oldx, ob->ob_oldy, ob->ob_oldsym, ob->ob_clr);
    dispgrnd();
    dispinit = 0;
    forcdisp = 0;
}

/* ---------------------------------------------------------------------------
 *  원래: 08C2  땅 높이선 320 칸 (흰색 XOR, 높이가 바뀌면 세로로 잇는다)
 * ------------------------------------------------------------------------- */
static void drawgrnd(const unsigned char *h)
{
    unsigned short dx = interlace, bx = (unsigned short)(interlace - 0x50), t, di;
    const unsigned char *end = h + SCR_WDTH;
    unsigned char al, ah, ch = 0xC0, cl = h[0];

    di = (unsigned short)((unsigned char)((unsigned char)(0xC7 - cl) >> 1) * 0x50);
    if (!(cl & 1)) {                    /* 홀수 줄에서 시작 */
        di += dx;
        bx = (unsigned short)-bx;
        dx = (unsigned short)-dx;
        t = dx; dx = bx; bx = t;
    }
    di += dispoff;
    ah = h[0];
    for (;;) {
        al = *h++;
        if (al > ah) {                  /* 올라간다 */
            do {
                di += bx;
                bx = (unsigned short)-bx;
                dx = (unsigned short)-dx;
                t = dx; dx = bx; bx = t;
                SEG(di) ^= ch;
                ++ah;
            } while (al != ah);
        } else if (al < ah) {           /* 내려간다 */
            do {
                di += dx;
                bx = (unsigned short)-bx;
                dx = (unsigned short)-dx;
                t = dx; dx = bx; bx = t;
                SEG(di) ^= ch;
                --ah;
            } while (al != ah);
        } else
            SEG(di) ^= ch;
        ch >>= 2;
        if (!ch) {
            ++di;
            ch = 0xC0;
            if (h >= end)
                break;
        }
    }
}

/* 원래: 0887  땅: 화면이 움직였거나 땅이 바뀌었으면 지난 선을 지우고 새로 */
void dispgrnd(void)
{
    if (dispinit != 1) {
        if (!dispdx && !forcdisp)
            return;
        drawgrnd(savegrnd);
    }
    memcpy(savegrnd, ground + displx, SCR_WDTH);
    drawgrnd(savegrnd);
}

/* ============================================================================
 *  BIOS 글자 (원래: 053C 0556 0571 0687, 3414 의 int 10h AH=0Ah)
 * ========================================================================== */
static int currow, curcol;
static unsigned char curclr;            /* 0805 */

/* 커서 자리에 글자 하나 (그림 화면) */
static void biosglyph(int c, int clr)
{
    const unsigned char *g = sys_font8x8() + (c & 0xFF) * 8;
    unsigned short bits, off;
    int y, x;

    for (y = 0; y < 8; ++y) {
        int py = currow * 8 + y;
        off = (unsigned short)((py >> 1) * 80 + ((py & 1) ? 0x2000 : 0) + curcol * 2);
        bits = 0;
        for (x = 0; x < 8; ++x)
            bits = (unsigned short)((bits << 2) | ((g[y] & (0x80 >> x)) ? (clr & 3) : 0));
        if (clr & 0x80) {
            cgascreen[off] ^= (unsigned char)(bits >> 8);
            cgascreen[off + 1] ^= (unsigned char)bits;
        } else {
            cgascreen[off] = (unsigned char)(bits >> 8);
            cgascreen[off + 1] = (unsigned char)bits;
        }
    }
}

/* 한 줄 올리기 (그림 화면, 빈 곳은 0) */
static void biosscroll(void)
{
    int bank;

    for (bank = 0; bank < 0x4000; bank += 0x2000) {
        memmove(cgascreen + bank, cgascreen + bank + 320, 0x2000 - 320 - 192);
        memset(cgascreen + bank + 0x2000 - 192 - 320, 0, 320);
    }
}

/* 원래: 053C  텔레타이프 (AH=0Eh) */
void swputc(int c)
{
    c &= 0xFF;
    if (!sys_graphmode()) {
        sys_textputc(c);
        return;
    }
    switch (c) {
    case '\r':
        curcol = 0;
        return;
    case '\n':
        break;
    case '\b':
        if (curcol)
            --curcol;
        return;
    case 7:
        return;
    default:
        biosglyph(c, curclr);
        if (++curcol < 40)
            return;
        curcol = 0;
        break;
    }
    if (++currow > 24) {
        currow = 24;
        biosscroll();
    }
}

/* 원래: 0687 */
void swputs(const char *s)
{
    while (*s)
        swputc((unsigned char)*s++);
}

/* 원래: 3414 안의 int 10h AH=0Ah  커서 자리부터 같은 글자 n 번 (커서는 그대로) */
void swputnc(int c, int clr, int n)
{
    int col = curcol;

    if (!sys_graphmode())
        return;
    while (n-- > 0 && curcol < 40) {
        biosglyph(c, clr);
        ++curcol;
    }
    curcol = col;
}

/* 원래: 0556 */
void swposcur(int col, int row)
{
    curcol = col;
    currow = row;
}

/* 원래: 0571 */
void swcolour(int c)
{
    curclr = (unsigned char)c;
}

/* 모드를 바꾸면 BIOS 가 화면과 커서를 지운다 */
void biosreset(void)
{
    memset(cgascreen, 0, sizeof cgascreen);
    currow = curcol = 0;
}
