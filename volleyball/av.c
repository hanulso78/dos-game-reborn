/* ============================================================================
 *  av.c  -  Arcade Volleyball (1988) : AV.EXE 의 게임 부분 (원본 01A5..2461)
 * ----------------------------------------------------------------------------
 *  함수마다 원본 주소를 적었다.  변수는 원본 DS 자리 그대로 (av.h 의 매크로).
 *  16 비트 셈의 넘침·부호 있는 나눗셈·산술 밀기(sar)는 원본과 같게 i16 로 한다.
 *
 *  화면 좌표: 320x200 CGA.  코트 테두리 (3,11)-(312,199), 그물 x=9E..,
 *  선수는 왼쪽 x 3..7A, 오른쪽 x 9E..115, 땅 y=AD.  공 위치는 1/64 점 단위로
 *  (ball_xf, ball_yf) 를 셈하고 점 단위 (ball_x, ball_y) 로 그린다.
 * ========================================================================== */
#include <string.h>
#include <stdio.h>
#include "av.h"

u8 D[0x1000];
u8 *img[0x800];

static i16 iabs(i16 v)
{
    return v < 0 ? (i16)-v : v;
}

/* ---- 원본의 어셈블리 도우미 ------------------------------------------------ */

/* 22BF: 수직 귀선 기다림 (3DAh 비트 3 이 꺼졌다 켜질 때까지) */
void vsync(void)
{
    sys_vsync();
}

/* 22D0 / 234E / 23E2 : BGI getimage 모양 그림을 B800 에 (x 는 4 점 단위로 내림).
 * 폭 = (머리[0]+4)>>2 바이트, 줄은 두 줄씩 (머리[1]+1)/2 번. */
enum { OP_PUT, OP_XOR, OP_CLR };

static void blit(int x, int y, const u8 *p, int op)
{
    u16 di = (u16)((y & 0xfe) * 40 + ((u16)x >> 2));
    u16 bw = (u16)((*(const u16 *)p + 4) >> 2);
    u8 n = (u8)(p[2] + 1) >> 1;
    u16 skip = 80 - bw;
    const u8 *s = p + 4;
    int k, first;
    int tg = op == OP_CLR ? TG_NONE : p == HILITE ? TG_HILITE : TG_SPRITE;
    (void)tg;
    if (op == OP_XOR)
        bw &= 0xff;                     /* 원본: shr bl,1 (바이트) - 폭은 작아서 같다 */
    /* 홀수 줄에서 시작하면 홀수 쪽(2000h)부터 */
    if (y & 1)
        di += 0x2000;
    do {
        for (first = 0; first < 2; first++) {
            for (k = 0; k < bw; k++, di++) {
                if (op == OP_PUT)
                    cga[di] = *s++;
                else if (op == OP_XOR)
                    cga[di] ^= *s++;
                else
                    cga[di] = 0;
                TAG(di, tg);
            }
            if ((y & 1) == first) {     /* 짝수 시작: 첫 줄 뒤 되돌아가 홀수 쪽 / 홀수 시작: 둘째 줄 뒤 */
                di -= bw;
                di ^= 0x2000;
            } else {
                di ^= 0x2000;
                di += skip;
            }
        }
    } while ((i8)--n > 0);
}

void putimg(int x, int y, const u8 *p) { blit(x, y, p, OP_PUT); }
void xorimg(int x, int y, const u8 *p) { blit(x, y, p, OP_XOR); }
void clrimg(int x, int y, const u8 *p) { blit(x, y, p, OP_CLR); }

/* ---- 불러오기 ------------------------------------------------------------- */

/* 0300: 쥐가 있나 (int 33h 0, 있으면 커서 숨김) */
static int mouse_detect(void)
{
    int bx_, cx_;
    if (sys_mouse(0, &bx_, &cx_) == 0)
        return 0;
    sys_mouse(2, &bx_, &cx_);
    return 1;
}

/* 0345: 그림 네 벌 중 첫째를 1 점(2 비트)씩 오른쪽으로 밀어 나머지 셋을 만든다
 *       (오른쪽 끝 점은 떨어져 나간다) */
static void mkshift(int o)
{
    const u8 *s;
    u8 *d;
    int k, r, b, carry;
    int bw = (i16)(*(u16 *)IMG(o) + 4) >> 2;
    int rows = (i16)(*(u16 *)(IMG(o) + 2) + 1);
    for (k = 0; k < 3; k++) {
        s = IMG(o + 2 * k);
        d = IMG(o + 2 * k + 2) = sys_malloc(imagesize(0, 0, *(u16 *)IMG(o), rows - 1));
        memcpy(d, s, 4);
        d += 4;
        s += 4;
        for (r = 0; r < rows; r++) {
            carry = 0;
            for (b = 0; b < bw; b++) {
                *d++ = (u8)((*s >> 2) + carry);
                carry = (*s & 3) << 6;
                s++;
            }
        }
    }
}

/* 041A: AV.DAT 에서 n 바이트를 새 버퍼로 */
static u8 *loadimg(unsigned n)
{
    u8 *p = sys_malloc(n);
    sys_read_dat(p, n);
    return p;
}

/* 043A: 그림 불러오기 */
static int load_data(void)
{
    int i;
    if (!sys_open_dat()) {
        outtext("File ``AV.DAT'' not found.");
        return 0;
    }
    EDGE_L = loadimg(0x46);
    EDGE_R = loadimg(0x46);
    EDGE_TB = loadimg(0x1a);
    IMG(0x9EE) = loadimg(0x10a);        /* 오른쪽 선수: 걷기 둘, 뛰기 둘 */
    IMG(0x9F6) = loadimg(0x10a);
    IMG(0x9FE) = loadimg(0x132);
    IMG(0xA06) = loadimg(0x132);
    IMG(0x994) = loadimg(0x10a);        /* 왼쪽 선수 */
    IMG(0x99C) = loadimg(0x10a);
    IMG(0x9A4) = loadimg(0x132);
    IMG(0x9AC) = loadimg(0x132);
    NETIMG = loadimg(0xca);
    IMG(0xA18) = loadimg(0x146);        /* 큰 공 (둘레가 비어 지나간 자리를 지운다) */
    IMG(0xA20) = loadimg(0x146);
    IMG(0xA28) = loadimg(0x146);
    IMG(0xA30) = loadimg(0x146);
    IMG(0x966) = loadimg(0xb6);         /* 작은 공 (XOR) */
    IMG(0x96E) = loadimg(0xb6);
    IMG(0x976) = loadimg(0xb6);
    IMG(0x97E) = loadimg(0xb6);
    sys_close_dat();
    for (i = 0; i < 4; i++) {
        mkshift(0x994 + 8 * i);
        mkshift(0x9EE + 8 * i);
        mkshift(0xA18 + 8 * i);
        mkshift(0x966 + 8 * i);
    }
    /* 메뉴 막대: 흰 막대를 그려 떠 둔다 */
    setfillstyle(1, 15);
    HILITE = sys_malloc(imagesize(0, 0, 0x70, 7));
    vsync();
    bar(0, 0, 0x70, 7);
    getimage(0, 0, 0x70, 7, HILITE);
    clrimg(0, 0, HILITE);
    setfillstyle(1, 0);
    bar(0, 0, 0x70, 7);
    return 1;
}

/* ---- 선수 ----------------------------------------------------------------- */

/* 0E7A: 입력대로 선수를 옮기고 뛰기를 한 틀 진행 */
static void players_update(void)
{
    int si;
    i16 v, nx, lo;
    for (si = 0; si < 2; si++) {
        if (IN_J(si) && JUMP(si) == -1)
            JUMP(si) = 0;
        v = IN_L(si) + IN_R(si);
        nx = v + PX(si);
        lo = si * 0x9b + 3;
        if (v > 0)
            PX(si) = (i16)(lo + 0x77) > nx ? nx : lo + 0x77;
        else
            PX(si) = nx > lo ? nx : lo;
        if (JUMP(si) == -2) {
            PY(si) = 0xad;
            POSE(si) = 0;
            JUMP(si) = -1;
        }
        if (JUMP(si) == -1) {
            if (v != 0) {
                if (iabs(PLASTX(si) - PX(si)) > 4) {
                    POSE(si) ^= 1;
                    PLASTX(si) = PX(si);
                }
            } else
                POSE(si) = 0;
        } else {
            POSE(si) = (JUMP(si) > 0x12) + 2;
            if (JUMP(si) == 0x13)
                PY(si) -= 4;
            PY(si) += JUMPTAB(JUMP(si)++);
            if (JUMP(si) > 0x25)
                JUMP(si) = -2;
        }
    }
}

/* ---- 공 ------------------------------------------------------------------- */

/* 1006: 공을 한 틀 옮긴다.  바닥에 닿으면 0 */
static int ball_move(void)
{
    i16 vx = ball_vx, vy = ball_vy;
    int ret;
    if (vx > 0x13f) vx = 0x13f;
    if (vx < -0x13f) vx = -0x13f;
    if (vy > 0x13f) vy = 0x13f;
    if (vy < -0x13f) vy = -0x13f;
    ball_ox = ball_x;
    ball_oy = ball_y;
    ball_xf += vx;
    ball_yf += vy;
    if (ball_xf < 0x140) {                  /* 왼쪽 벽 */
        ball_xf = 0x140;
        vx = -vx;
        vx -= vx >> 4;
        vy -= vy >> 4;
        if (side == 1) {
            side = 2;
            hits = 0;
        }
    }
    if (ball_xf > 0x46c0) {                 /* 오른쪽 벽 */
        ball_xf = 0x46c0;
        vx = -vx;
        vx -= vx >> 4;
        vy -= vy >> 4;
        if (side == 0) {
            side = 2;
            hits = 0;
        }
    }
    if (ball_yf < 0x340) {                  /* 천장 */
        ball_yf = 0x340;
        vy = -vy;
        vx -= vx >> 4;
        vy -= vy >> 4;
    }
    if (ball_yf > 0x2c80) {                 /* 바닥 */
        ball_yf = 0x2c80;
        vy = -vy;
        ret = 0;
    } else
        ret = 1;
    vy++;
    ball_x = ball_xf >> 6;
    ball_y = ball_yf >> 6;
    ball_vx = vx;
    ball_vy = vy;
    return ret;
}

/* 1121: 공이 선수·그물에 맞는지 */
static void ball_hit(void)
{
    int si, hit;
    i16 di, t, d, r;
    for (si = 0; si < 2; si++) {
        di = ball_x - PX(si) - si * 7;
        t = (i16)(ball_y - PY(si)) >> 1;
        d = (i16)((di >> 2) * di + t * t);
        if (d < 0x6e) {
            r = 8 - (rnd & 0xf);
            if (JUMP(si) > -1) {        /* 뛰는 중: 뛰는 힘을 더한다 */
                int sh = 3 << hitshift;
                ball_vy = (i16)(-iabs(ball_vy) + (i16)(JUMPTAB(JUMP(si)) << sh));
            } else
                ball_vy = -iabs(ball_vy);
            ball_vy += r;
            ball_vx += (i16)(iabs(di) * di) + (i16)((IN_R(si) + IN_L(si)) << (hitshift + 4)) + r;
            if (!TOUCH(si)) {
                minby = 0xc8;
                serving = 0;
                TOUCH(si) = 1;
                if (side != si) {
                    side = si;
                    hits = 0;
                } else
                    hits++;
            }
        } else if (TOUCH(si)) {
            hitshift = 0;
            TOUCH(si) = 0;
        }
    }
    /* 그물 */
    si = 1;
    if (ball_y > 0x5b) {
        if (ball_ox < 0x80 && ball_x > 0x7f) {
            ball_vx = (i16)-iabs(ball_vx) >> 1;
            ball_xf = 0x1fc0;
            si = 0;
        } else if (ball_ox > 0x9f && ball_x < 0xa0) {
            ball_vx = iabs(ball_vx) >> 1;
            ball_xf = 0x2800;
            si = 0;
        }
    }
    if (!si || ball_y <= 0x51 || ball_x <= 0x7f || ball_x >= 0xa0)
        return;
    if (ball_y > 0x5b) {
        ball_vx = ball_x < 0x94 ? -iabs(ball_vx) : iabs(ball_vx);
        return;
    }
    if (ball_x > 0x93)                      /* 그물 꼭대기 모양 */
        hit = NETTAB(0x5b - ball_y) <= 0xa1 - ball_x;
    else
        hit = NETTAB(0x5b - ball_y) <= ball_x - 0x85;
    if (!hit)
        return;
    if (ball_vy > 0) {
        i16 dd = ball_x - 0x91;
        if (dd < -5)
            ball_vx = -iabs(ball_vx);
        if (dd > 5)
            ball_vx = iabs(ball_vx);
        ball_vy = -iabs(ball_vy);
    }
    if (iabs(ball_vx) > 0x20)
        ball_vx >>= 1;
    if (iabs(ball_vy) > 0x20)
        ball_vy >>= 1;
}

/* ---- 그리기 --------------------------------------------------------------- */

/* 13CA: 공 그림이 덮은 테두리를 다시 */
static void fix_edges(i16 x, i16 y)
{
    i16 si = x - 4, di = y - 5;
    if (si < 4) si = 4;
    if (si > 0x110) si = 0x110;
    if (di < 0xb) di = 0xb;
    if (di > 0xa7) di = 0xa7;
    if (x < 8)
        putimg(0, di, EDGE_L);
    if (x > 0x117)
        putimg(0x138, di, EDGE_R);
    if (y < 0x11)
        putimg(si, 0xb, EDGE_TB);
    if (y > 0xab)
        putimg(si, 0xc7, EDGE_TB);
}

/* 1452: 한 틀 그리기.  선수 가까이에서는 작은 공을 XOR 로, 아니면 둘레 빈 큰 공으로 */
static void draw_frame(void)
{
    i16 x0 = PX(0), x1 = PX(1);
    int near_;
    near_ = (iabs(ball_x - x0) < 0x29 && iabs(ball_y - PY(0)) < 0x21) ||
            (iabs(ball_x - x1) < 0x29 && iabs(ball_y - PY(1)) < 0x21) || ball_oy > 0xab;
    vsync();
    if (ball_xor)
        clrimg(ball_ox, ball_oy, BALL(ball_anim, ball_ox));
    else if (near_) {
        clrimg(ball_ox - 4, ball_oy - 5, BIGBALL(ball_anim, ball_ox - 4));
        fix_edges(ball_ox, ball_oy);
    }
    ball_xor = near_;
    if (ball_cnt-- == 0) {
        ball_cnt = iabs(12 - ((i16)(iabs(ball_vx) + iabs(ball_vy)) >> 6));
        ball_anim = (ball_anim + 1) & 3;
    }
    putimg(x0, PY(0), P1IMG(POSE(0), x0));
    putimg(x1, PY(1), P2IMG(POSE(1), x1));
    if (ball_xor)
        xorimg(ball_x, ball_y, BALL(ball_anim, ball_x));
    else
        putimg(ball_x - 4, ball_y - 5, BIGBALL(ball_anim, ball_x - 4));
    fix_edges(ball_x, ball_y);
    if (x0 < 6)
        putimg(0, PY(0) - 2, EDGE_L);
    if (x1 > 0x113)
        putimg(0x138, PY(1) - 2, EDGE_R);
    putimg(0x9e, 0x67, NETIMG);
}

/* 166F: 공을 지우고 (공이 지운) 선수·테두리·그물을 다시 그린다 */
static void erase_all(void)
{
    vsync();
    if (ball_xor)
        clrimg(ball_x, ball_y, BALL(ball_anim, ball_x));
    else
        clrimg(ball_x - 4, ball_y - 5, BIGBALL(ball_anim, ball_x - 4));
    putimg(PX(0), PY(0), P1IMG(POSE(0), PX(0)));
    putimg(PX(1), PY(1), P2IMG(POSE(1), PX(1)));
    rectangle(3, 11, 312, 199);
    putimg(0x9e, 0x67, NETIMG);
}

/* 0BEE: 코트 */
static void draw_court(void)
{
    vsync();
    cleardevice();
    rectangle(3, 11, 312, 199);
    putimg(0x9e, 0x67, NETIMG);
    outtextxy(0x5a, 0, "Arcade Volleyball");
    outtextxy(0x28, 0, "0");
    outtextxy(0x10e, 0, "0");
}

/* ---- 점수 ----------------------------------------------------------------- */

/* 1747: 공이 떨어졌다 (또는 한 쪽이 세 번 넘게 쳤다) */
static void point_end(void)
{
    int si;
    i16 vyl, vxl, n, x;
    char buf[8];
    if (hits > 2)
        si = 1 - side;
    else
        si = ball_x < 0x96 ? 1 : 0;         /* 왼쪽에 떨어지면 오른쪽(1)이 이겼다 */
    draw_frame();
    vyl = iabs(ball_vy) >> 3;
    vxl = iabs(ball_vx) >> 3;
    n = 0x14;
    do {                                /* 공이 느리게 굴러가는 동안 */
        IN_J(0) = 0;
        IN_J(1) = 0;
        sys_nosound();
        players_update();
        if (iabs(ball_vx) > vxl)
            ball_vx = ball_vx < 0 ? -vxl : vxl;
        if (iabs(ball_vy) > vyl)
            ball_vy = ball_vy < 0 ? -vyl : vyl;
        ball_hit();
        if (sound_on)
            sys_sound(si == serve_side ? 5000 : 100);
        ball_move();
        draw_frame();
    } while (n-- > 0 || JUMP(0) != -1 || JUMP(1) != -1);
    sys_nosound();
    x = si * 0xe6 + 0x28;
    if (si == serve_side) {             /* 서브권 있는 쪽이 이겼다: 점수 */
        bar(x, 0, x + 0xf, 7);
        SCORE(si)++;
        sprintf(buf, "%d", SCORE(si));
        outtextxy(x, 0, buf);
        if (SCORE(si) > 0xe && SCORE(si) - SCORE(1 - si) > 1)
            quit = 1;
    } else {                            /* 서브권이 넘어간다: 점수 옆 동그라미 */
        setcolor(0);
        circle((1 - si) * 0xe6 + 0x23, 3, 1);
        setcolor(15);
        circle(x - 5, 3, 1);
        serve_side = si;
    }
    sys_delay(100);
    erase_all();
    ball_ox = ball_x = si * 0xa5 + 0x40;
    ball_xf = ball_x << 6;
    ball_oy = ball_y = 0x87;
    ball_yf = ball_y << 6;
    TOUCH(1) = 0;
    TOUCH(0) = 0;
    hits = 0;
    ball_vy = 0;
    ball_vx = 0;
    ball_xor = 0;
    ball_anim = 0;
    ball_cnt = 6;
    hitshift = 1;
    serving = 1;
    side = 2;
    ai_style = iabs(rnd) % 5;
    if (SCORE(serve_side) == 0xe)
        ai_style = 5;
    ai_state = 0;
}

/* ---- 컴퓨터 --------------------------------------------------------------- */

/* 199B: 선수 p 를 target 쪽으로 (tol 안이면 멈추고 1) */
static int ai_move(int p, i16 target, i16 tol)
{
    i16 x = PX(p);
    if (iabs(x - target) < tol) {
        IN_L(p) = 0;
        IN_R(p) = 0;
        return 1;
    }
    if (x < target) {
        IN_L(p) = 0;
        IN_R(p) = 2;
    } else {
        IN_L(p) = -2;
        IN_R(p) = 0;
    }
    return 0;
}

/* 공이 y=8C 에 닿을 때의 x 어림 (19F4/1CEA 가운데 부분) */
static i16 ai_guess(void)
{
    i16 n;
    if ((i16)(ball_vy >> 6) == 0)
        n = 0;
    else
        n = (i16)(0x8c - ball_y) / (i16)(ball_vy >> 6);
    if (n < 1 || (i16)(ball_vx >> 6) == 0)
        return ball_x;
    return (i16)((ball_vx >> 6) * n) + ball_x - 4;
}

/* 19F4: 왼쪽 컴퓨터.  si = 부른 쪽의 si (서브 방식이 틀린 값일 때 그대로 쓰인다) */
static void ai_left(int si)
{
    i16 r, di, dist;
    IN_J(0) = 0;
    if (ball_y < minby)
        minby = ball_y;
    r = 5 - rnd % 10;
    if (serving && !(serve_side & 1)) {
        switch ((u16)ai_style) {
        case 0: si = ai_move(0, 0x37, 2); break;
        case 1: si = ai_move(0, 0x54, 2); break;
        case 2: si = ai_move(0, 0x50, 2); break;
        case 3:
            if (ai_state == 0) {
                si = ai_move(0, 0x2c, 2);
                if (si)
                    ai_state = 1;
            } else {
                ai_move(0, 0x3a, 2);
                si = 1;
            }
            break;
        case 4:
            if (ai_state == 0) {
                si = ai_move(0, 0x5a, 2);
                if (si)
                    ai_state = 1;
            } else {
                ai_move(0, 0x3a, 2);
                si = 1;
            }
            break;
        case 5:                         /* 매치 포인트: 벽까지 물러났다가 달려 나온다 */
            if (ai_state == 0) {
                if (ai_move(0, 3, 2))
                    ai_state = 1;
                si = 0;
            } else {
                ai_move(0, ai_state++ + 8, 1);
                si = 1;
            }
            break;
        }
        IN_J(0) = si;
        return;
    }
    if (ball_vy > 0 && ball_x < 0x8c) {
        di = ai_guess();
        dist = PX(0) - ball_x;
        if (iabs(ball_vx) < 0x80 && minby < 0x4b) {
            if ((ball_y < 0x9e) != (ball_vx < 0))
                ai_move(0, ball_x - 15, 3);
            else
                ai_move(0, ball_x + 15, 3);
            return;
        }
        if (ball_y > 0x82) {
            if (iabs(dist) > 6 && iabs(ball_vx) < 0x400) {
                ai_move(0, ball_x - ((i16)(PX(0) - 0x3c) >> 3), 3);
                return;
            }
            ai_move(0, ((i16)(PX(0) - 0x3c) >> 3) + ball_x + r, 10);
            IN_J(0) = PX(0) < 0x69 && (side != 0 || hits < 2);
            return;
        }
        if (di < 3)
            di = 6 - di;
        if (di > 0x7b)
            di = 0xf6 - di;
        ai_move(0, di + r, 3);
        return;
    }
    ai_move(0, 0x38, 8);
}

/* 1CEA: 오른쪽 컴퓨터 */
static void ai_right(int si)
{
    i16 r, di, dist;
    IN_J(1) = 0;
    if (ball_y < minby)
        minby = ball_y;
    r = 5 - rnd % 10;
    if (serving && (serve_side & 1) == 1) {
        switch ((u16)ai_style) {
        case 0: si = ai_move(1, 0xe8, 2); break;
        case 1: si = ai_move(1, 0xca, 2); break;
        case 2: si = ai_move(1, 0xd0, 2); break;
        case 3:
            if (ai_state == 0) {
                si = ai_move(1, 0xfa, 2);
                if (si)
                    ai_state = 1;
            } else {
                ai_move(1, 0xdc, 2);
                si = 1;
            }
            break;
        case 4:
            if (ai_state == 0) {
                si = ai_move(1, 0xbe, 2);
                if (si)
                    ai_state = 1;
            } else {
                ai_move(1, 0xe6, 2);
                si = 1;
            }
            break;
        case 5:
            if (ai_state == 0) {
                if (ai_move(1, 0x115, 2))
                    ai_state = 1;
                si = 0;
            } else {
                ai_move(1, 0x110 - ai_state++, 1);
                si = 1;
            }
            break;
        }
        IN_J(1) = si;
        return;
    }
    if (ball_vy > 0 && ball_x > 0x7d) {
        di = ai_guess();
        dist = PX(1) - ball_x;
        if (iabs(ball_vx) < 0x80 && minby < 0x4b) {
            if ((ball_y < 0x9e) != (ball_vx < 0))
                ai_move(1, ball_x + 15, 3);
            else
                ai_move(1, ball_x - 15, 3);
            return;
        }
        if (ball_y > 0x82) {
            if (iabs(dist) > 6 && iabs(ball_vx) < 0x400) {
                ai_move(1, ((i16)(PX(1) - 0xda) >> 3) + ball_x, 3);
                return;
            }
            ai_move(1, ball_x - r - ((i16)(PX(1) - 0xda) >> 3), 10);
            IN_J(1) = PX(1) > 0xaf && (side != 1 || hits < 2);
            return;
        }
        if (di < 0x9e)
            di = 0x13c - di;
        if (di > 0x115)
            di = 0x22a - di;
        ai_move(1, di - r, 3);
        return;
    }
    ai_move(1, 0xd3, 8);
}

/* ---- 입력 ----------------------------------------------------------------- */

/* 0C5D: 인터럽트 9.  ESC 를 떼면 끝, 키보드로 고른 선수의 키 */
void kbd_isr(u8 sc)
{
    int i;
    if (sc == 0x81)
        quit = 1;
    for (i = 0; i < 2; i++) {
        if (MENU_CUR(i + 1) != 0)
            continue;
        if (sc == KEY(3 * i)) IN_L(i) = -2;
        if (sc == KEY(3 * i) + 0x80) IN_L(i) = 0;
        if (sc == KEY(3 * i + 1)) IN_R(i) = 2;
        if (sc == KEY(3 * i + 1) + 0x80) IN_R(i) = 0;
        if (sc == KEY(3 * i + 2)) IN_J(i) = 1;
        if (sc == KEY(3 * i + 2) + 0x80) IN_J(i) = 0;
    }
}

/* 0724: 조이스틱 X 축을 재어 가운데 값을 잡는다 */
static int joy_detect(void)
{
    i16 si = 0;
    joy_max = 0x7d00;
    sys_outportb(0x201, 0x7f);
    while (!(sys_inportb(0x201) & 1) && si < joy_max)
        si++;
    if (si < 0)
        return 0;
    si = 0;
    while ((sys_inportb(0x201) & 1) && si < joy_max)
        si++;
    if (si < 0)
        return 0;
    joy_center = si;
    joy_max = (si >> 1) + si;
    return 1;
}

/* 0D50: 조이스틱 (단추 1 = 뛰기) */
static void joy_read(int p)
{
    i16 si = 0;
    IN_J(p) = (sys_inportb(0x201) & 0x10) ? 0 : 1;
    sys_outportb(0x201, 0xff);
    while (!(sys_inportb(0x201) & 1) && si < joy_max)
        si++;
    si = 0;
    while ((sys_inportb(0x201) & 1) && si < joy_max)
        si++;
    IN_R(p) = (joy_center >> 1) < si ? 2 : 0;
    IN_L(p) = si < joy_max ? -2 : 0;
}

/* 0DE9: 쥐 (왼쪽 단추 = 뛰기, 가로로 움직인 만큼) */
static void mouse_read(int p)
{
    int b, cx_;
    sys_mouse(3, &b, &cx_);
    IN_J(p) = b & 1;
    sys_mouse(0x0b, &b, &cx_);
    IN_R(p) = (i16)cx_ > 0 ? 2 : 0;
    IN_L(p) = (i16)cx_ < 0 ? -2 : 0;
}

/* ---- 메뉴 ----------------------------------------------------------------- */

/* 063F: 키를 기다리는 동안 두 선수가 번갈아 뛴다 */
static int menu_idle(void)
{
    i16 x0, x1;
    while (!sys_kbhit()) {
        rnd++;
        if (JUMP(side) == -1) {
            IN_J(side) = 0;
            side = 1 - side;
            IN_J(side) = 1;
        }
        players_update();
        x0 = PX(0);
        x1 = PX(1);
        vsync();
        putimg(x0, PY(0), P1IMG(POSE(0), x0));
        putimg(x1, PY(1), P2IMG(POSE(1), x1));
        if (x0 < 6)
            putimg(0, PY(0) - 2, EDGE_L);
        if (x1 > 0x113)
            putimg(0x138, PY(1) - 2, EDGE_R);
        putimg(0x9e, 0x67, NETIMG);
    }
    return sys_getch();
}

/* 0779: 메뉴.  Enter 로 고를 수 있는 줄은 돌리고, 아닌 줄이면 그 번호를 돌려준다.
 *       '8'/위, '2'/아래 (확장키 두 번째 바이트 'H'/'P') */
static int menu(void)
{
    int si, i;
    u8 key;
    for (si = 0; si < 7; si++)
        clrimg(0x68, si * 8 + 0x28, HILITE);
    vsync();
    for (si = 0; si < 7; si++)
        outtextxy(0x70, si * 8 + 0x28, MENU_STR(si, MENU_CUR(si)));
    xorimg(0x68, 0x28, HILITE);
    si = 0;
    for (;;) {
        key = (u8)menu_idle();
        if (key == 13) {
            if (MENU_N(si) <= 0)
                break;
            MENU_CUR(si)++;
            MENU_CUR(si) %= MENU_N(si);
            clrimg(0x68, si * 8 + 0x28, HILITE);
            outtextxy(0x70, si * 8 + 0x28, MENU_STR(si, MENU_CUR(si)));
        } else {
            if (sys_kbhit())
                key = (u8)sys_getch();
            sys_sound(4000);
            sys_nosound();
            vsync();
            xorimg(0x68, si * 8 + 0x28, HILITE);
            if (key == '2' || key == 'P')
                si = (si + 1) % 7;
            if (key == '8' || key == 'H')
                si = (si + 6) % 7;
        }
        xorimg(0x68, si * 8 + 0x28, HILITE);
    }
    for (i = 0; i < 7; i++)
        clrimg(0x68, i * 8 + 0x28, HILITE);
    return si;
}

/* 0965: 키 하나 (bioskey) 를 받아 보이고 스캔코드를 돌려준다 */
static int define_key(int y)
{
    char s[2] = { 0, 0 };
    int k = sys_bioskey();
    s[0] = (char)k;
    outtextxy(200, y, s);
    return (i16)k >> 8;
}

/* 09AF: 메뉴 화면.  0 = 끝내기 */
static int main_menu(void)
{
    int si, r;
    clrimg(PX(0), PY(0), P1IMG(POSE(0), PX(0)));
    clrimg(PX(1), PY(1), P2IMG(POSE(1), PX(1)));
    rectangle(3, 11, 312, 199);
    putimg(0x9e, 0x67, NETIMG);
    for (si = 0; si < 2; si++) {
        POSE(si) = 0;
        IN_L(si) = 0;
        IN_R(si) = 0;
        IN_J(si) = si;
        JUMP(si) = si - 1;
        PY(si) = 0xad;
    }
    side = 1;
    do {
        r = menu();
        if (r == 4) {                   /* Define Keys */
            outtextxy(0x68, 0x28, "PL1 Left  : ");
            KEY(0) = define_key(0x28);
            outtextxy(0x68, 0x30, "PL1 Right : ");
            KEY(1) = define_key(0x30);
            outtextxy(0x68, 0x38, "PL1 Jump  : ");
            KEY(2) = define_key(0x38);
            outtextxy(0x68, 0x40, "PL2 Left  : ");
            KEY(3) = define_key(0x40);
            outtextxy(0x68, 0x48, "PL2 Right : ");
            KEY(4) = define_key(0x48);
            outtextxy(0x68, 0x50, "PL2 Jump  : ");
            KEY(5) = define_key(0x50);
            for (si = 0; si < 7; si++)
                clrimg(0x68, si * 8 + 0x28, HILITE);
        }
        if (r == 5) {                   /* Set Joystick */
            outtextxy(0x28, 0x28, "Center stick then press a key.");
            sys_getch();
            joy_detect();
            for (si = 0; si < 4; si++)
                clrimg(si * 0x2a + 0x28, 0x28, HILITE);
        }
    } while (r > 0 && r < 6);
    if (r == 6)
        return 0;
    sound_on = MENU_CUR(3) ^ 1;
    return 1;
}

/* ---- 경기 ----------------------------------------------------------------- */

static int input_type(char c)
{
    switch (c) {                        /* 메뉴 글자 "PL1 Keyboard" 의 다섯째 글자 */
    case 'J': return 1;
    case ' ': return 2;                 /* " PL1  Mouse " */
    case 'C': return 3;
    }
    return 0;
}

/* 2008: 한 경기 (15 점, 2 점 차) */
static void play(void)
{
    int si, t1, t2;
    i16 di = 1;
    ball_vy = 0;
    ball_vx = 0;
    ball_xor = 0;
    ball_anim = 0;
    hits = 0;
    ball_cnt = 6;
    minby = 0xc8;
    for (si = 0; si < 2; si++) {
        PLASTX(si) = PX(si);
        PY(si) = 0xad;
        JUMP(si) = -1;
        POSE(si) = 0;
        IN_J(si) = 0;
        IN_L(si) = 0;
        IN_R(si) = 0;
        SCORE(si) = 0;
        TOUCH(si) = 0;
        /* 사람 대 컴퓨터면 사람이 먼저 서브 */
        if (MENU_CUR(si + 1) < MENU_N(si + 1) - 1 && MENU_CUR(2 - si) == MENU_N(2 - si) - 1)
            server = si;
    }
    joy_max = (joy_center >> 1) + joy_center;
    ball_ox = ball_x = server * 0xa5 + 0x40;
    ball_xf = ball_x << 6;
    ball_oy = ball_y = 0x87;
    ball_yf = ball_y << 6;
    serve_side = server + 2;
    side = 2;
    hitshift = 1;
    serving = 1;
    quit = 0;
    t1 = input_type(MENU_STR(1, MENU_CUR(1))[4]);
    t2 = input_type(MENU_STR(2, MENU_CUR(2))[4]);
    sys_hook_kbd(1);
    draw_court();
    si = 0;
    while (!quit) {
        rnd = rnd * 5 + 1;
        switch (t1) {
        case 1: joy_read(0); break;
        case 2: if (si) mouse_read(0); break;
        case 3: ai_left(si); break;
        }
        switch (t2) {
        case 1: joy_read(1); break;
        case 2: if (si) mouse_read(1); break;
        case 3: ai_right(si); break;
        }
        si = 1 - si;
        players_update();
        if (serving) {
            ball_hit();
            draw_frame();
            di = 1;
        } else if (di) {
            ball_hit();
            di = ball_move();
            draw_frame();
        }
        if (!di || hits > 2)
            point_end();
    }
    erase_all();
    sys_hook_kbd(0);
    while (sys_kbhit())
        sys_getch();
}

/* 01A5: main */
int av_main(void)
{
    int j, k;
    memcpy(D, ds_init, sizeof ds_init);
    if (bgi_init() < 0) {
        sys_puts("CGA mode not available.");
        return 0;
    }
    if (load_data()) {
        sound_on = 0;
        server = 0;
        if (!mouse_detect())            /* 쥐가 없으면 메뉴에서 뺀다 */
            for (j = 1; j < 3; j++) {
                for (k = 0; k < 14; k++)
                    MENU_STR(j, 2)[k] = MENU_STR(j, 3)[k];
                MENU_N(j)--;
            }
        if (!(sys_equip() & 1) || !joy_detect())    /* 조이스틱도 */
            for (j = 1; j < 3; j++) {
                for (k = 0; k < 14; k++) {
                    MENU_STR(j, 1)[k] = MENU_STR(j, 2)[k];
                    MENU_STR(j, 2)[k] = MENU_STR(j, 3)[k];
                }
                MENU_N(j)--;
            }
        draw_court();
        PX(0) = 0x40;
        PX(1) = 0xe2;
        PY(0) = PY(1) = 0xad;
        while (main_menu()) {
            play();
            server ^= 1;
        }
    }
    closegraph();
    return 0;
}
