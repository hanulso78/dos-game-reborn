/* ============================================================================
 *  swkeys.c  -  자판, 조이스틱, 키 기록/재생 (원본은 어셈블리, 코드 031A..0556,
 *               841E..86AE)
 * ----------------------------------------------------------------------------
 *  IBM 자판이면 원본은 인터럽트 9 를 가로채 포트 60h 를 직접 읽고, 키 10 개의
 *  "눌렸었다" 비트를 모은다.  프레임마다 swgetinput() 이 그 비트를 가져간다.
 *  누르고 뗀 사이에 한 번도 못 가져간 키도 한 번은 알려 준다.
 *  IBM 이 아닌 자판이면 BIOS 가 준 아스키 글자를 표에서 찾는다.
 *
 *  기록/재생 (-h 파일 / -v 파일)
 *      파일 = 난수 씨앗(워드), 빈 워드, 그 뒤로 {gamecount, 키 비트} 워드 쌍.
 *      키 값이 바뀔 때만 적는다 (메뉴에서 누른 키도 gamecount 0 으로 적힌다).
 *      재생 중에 진짜 키를 누르면 재생이 멈춘다.  -v 와 -h 를 같이 주면
 *      재생이 끝난 뒤 이어서 기록해 새 파일에 모두 쓴다.
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include "sw.h"

volatile unsigned short kbdstate;       /* 0806 지난번 가져간 키 */
volatile unsigned short kbdlatch1;      /* 0808 지금 눌린 키 */
volatile unsigned short kbdlatch2;      /* 080A 지난번 뒤로 눌렸던 키 */
static unsigned short joylast;          /* 080C */
static unsigned short joycur;           /* 080E */
static unsigned short joyacc;           /* 0810 */
volatile unsigned char kbdevent;        /* 0812 조이스틱을 재는 동안 자판 인터럽트 */

static unsigned short histkey(unsigned short key);
static volatile int escflag;          /* [원본에 없던 것] Esc 를 눌렀다 */

/* [원본에 없던 것] 화살표 키 - 원래 키와 같은 일을 한다 (원래 키도 그대로 쓴다)
 *      위 = ,  기수 올리기     아래 = /  기수 내리기
 *      오른쪽 = X  빠르게      왼쪽 = Z  느리게
 * 스캔 코드 48 50 4D 4B (확장 자판은 앞에 E0 이 오는데 표에 없으니 그냥 지나간다) */
static const unsigned char arrowcodes[4] = { 0x48, 0x50, 0x4D, 0x4B };
static const unsigned short arrowbits[4] = { K_FLAPU, K_FLAPD, K_ACCEL, K_DEACC };

static unsigned short arrowkey(unsigned char scan)
{
    int i;

    for (i = 0; i < 4; ++i)
        if (arrowcodes[i] == scan)
            return arrowbits[i];
    return 0;
}

/* ---------------------------------------------------------------------------
 *  원래: 031A  자판 인터럽트 (IBM 자판) - 플랫폼이 스캔 코드를 넘겨준다
 * ------------------------------------------------------------------------- */
void kbdisr(unsigned char code)
{
    unsigned short bits;
    int i;

    kbdevent = 1;
    if (code == 0x01)               /* [원본에 없던 것] Esc - 곧바로 끝낸다 */
        escflag = 1;
    if (code == 0x46)               /* Scroll Lock (Break) */
        ctlbrk1 = ctlbrk2 = 1;      /* 원본: int 1Bh -> 02FB 가 끊긴 주소를 적는다 */
    for (i = 0; i < 10; ++i)
        if (kbdcodes[i] == (code & 0x7F))
            break;
    if (i < 10)
        bits = kbdbits[i];
    else if ((bits = arrowkey(code & 0x7F)) == 0)
        return;
    if (code & 0x80) {              /* 뗐다 */
        if (kbdstate & bits)
            kbdlatch2 &= ~bits;
        kbdlatch1 &= ~bits;
    } else {
        kbdlatch1 |= bits;
        kbdlatch2 |= bits;
    }
}

/* 원래: 0453  BIOS 자판 버퍼에서 (없으면 0) */
static unsigned short biosgetkey(void)
{
    if (!sys_kbhit())
        return 0;
    return (unsigned short)sys_getkey();
}

/* ---------------------------------------------------------------------------
 *  원래: 03C3  키 비트 (게임 중이 아니면 BIOS 키 값을 그대로)
 * ------------------------------------------------------------------------- */
unsigned short swgetinput(void)
{
    unsigned short key;
    int i;

    if (!inplay) {
        key = biosgetkey();
        if ((key & 0xFF) == 0x1B)   /* [원본에 없던 것] 메뉴에서 Esc 면 끝 */
            swend(NULL, 0);
        return histkey(key);
    }
    if (escflag)                    /* [원본에 없던 것] 게임 중 Esc (IBM 자판) */
        swend(NULL, 0);

    if (ibmkeybd) {
        intsoff();
        key = kbdlatch2;
        kbdlatch2 = kbdlatch1;
        kbdstate = key;
        intson();
    } else {
        key = biosgetkey();
        if ((key & 0xFF) == 0x1B)   /* [원본에 없던 것] 게임 중 Esc (다른 자판) */
            swend(NULL, 0);
        if (key) {                  /* 원래: 0439  아스키 표 두 개에서 찾기 */
            for (i = 0; i < 10 && asckeys[0][i] != (key & 0xFF); ++i)
                ;
            if (i == 10)
                for (i = 0; i < 10 && asckeys[1][i] != (key & 0xFF); ++i)
                    ;
            if (i < 10)
                key = kbdbits[i];
            else if ((key & 0xFF) == 0 || (key & 0xFF) == 0xE0)
                key = arrowkey(key >> 8);   /* 화살표: 아스키 0 (또는 E0) + 스캔 코드 */
            else
                key = 0;
        }
        if (ctlbreak())
            key |= K_BREAK;
    }
    if (joystick) {
        joylast = joyacc;
        joyacc = joycur;
        key |= joylast;
    }
    return histkey(key);
}

/* 메뉴에서 쓰는 이름 */
int swgetc(void)
{
    return swgetinput();
}

/* 원래: 0524  BIOS 자판 버퍼 비우기 (IBM 자판으로 게임 중이면 할 것 없다) */
void flushkeys(void)
{
    if (inplay && ibmkeybd)
        return;
    while (sys_kbhit())
        sys_getkey();
}

/* ---------------------------------------------------------------------------
 *  원래: 0461  조이스틱 (주 루프가 한 프레임에 세 번 부른다)
 *  축 값(PIT 틱)이 280h 이하면 -, 780h 이상이면 +.  단추 1 = 쏘기, 2 = 폭탄.
 * ------------------------------------------------------------------------- */
void swjoy(void)
{
    int x, y, idx = 4, b;
    unsigned short bits;

    if (!joystick)
        return;
    x = sys_joyaxis(0);
    y = sys_joyaxis(1);
    if (y <= 0x280)
        idx -= 3;
    else if (y >= 0x780)
        idx += 3;
    if (x <= 0x280)
        idx -= 1;
    else if (x >= 0x780)
        idx += 1;
    bits = joybits[idx];
    b = sys_joybuttons();           /* 포트 201h: 누르면 0 */
    if (!(b & 0x10))
        bits |= K_SHOT;
    if (!(b & 0x20))
        bits |= K_BOMB;
    joycur = bits;
    joyacc |= bits;
    joyacc &= ~(~bits & joylast);
}

/* ============================================================================
 *  기록 / 재생
 * ========================================================================== */
#define HISTMAX     (1024L * 1024L)     /* 원본은 남은 도스 메모리를 다 잡았다 */

static unsigned short *histbuf;         /* 2489 */
static long histpos;                    /* 2495/2497 (워드 단위) */
static long histleft;                   /* 249B/249D (바이트) */
static long histcap;                    /* 248F/2491 재생이 끝나면 여기서 기록을 잇는다 */
static unsigned short histlast;         /* 2499 */
static int histdirty;                   /* 249F */
static FILE *histfp;                    /* 2493 */

static void histfail(const char *msg)
{
    swputs(msg);
    free(histbuf);
    sys_exit(0);
}

/* 원래: 8629  한 칸 나아가기 - 남은 자리가 없으면 0 */
static int histadv(void)
{
    histpos += 2;
    histleft -= 4;
    return histleft != 0;
}

/* ---------------------------------------------------------------------------
 *  원래: 841E  (explseed 를 받아 재생이면 기록의 씨앗으로 바꾼다)
 * ------------------------------------------------------------------------- */
void inithist(void)
{
    FILE *f;
    long size;

    if (!histin && !histout)
        return;
    if ((histbuf = (unsigned short *)calloc(HISTMAX / 2, 2)) == NULL) {
        swputs("Memory allocation error");
        sys_exit(0);
    }
    histpos = 0;
    if (histin) {
        if ((f = fopen(histin, "rb")) == NULL)
            histfail("Unable to open history input file");
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (size + 16 > HISTMAX)
            histfail("Insufficient memory to load history file");
        histleft = size;
        histcap = HISTMAX;
        if (fread(histbuf, 1, size, f) != (size_t)size) {
            fclose(f);
            histfail("Unable to open history input file");
        }
        fclose(f);
        explseed = histbuf[0];
        histadv();
        if (!histout)
            return;
    }
    if ((histfp = fopen(histout, "wb")) == NULL)
        histfail("Unable to open history output file");
    if (!histin) {
        histleft = HISTMAX;
        histbuf[0] = explseed;
        histbuf[1] = (unsigned short)(HISTMAX / 16);
        histadv();
    }
}

/* 원래: 858D */
static unsigned short histkey(unsigned short key)
{
    if (histin) {
        if (key)
            histin = NULL;          /* 진짜 키를 누르면 재생을 그만둔다 */
        else {
            if ((short)histbuf[histpos] != gamecount)
                return histlast;
            key = histlast = histbuf[histpos + 1];
            if (!histadv()) {
                histin = NULL;
                histleft = histcap - histpos * 2;
            }
            return key;
        }
    }
    if (histout && key != histlast) {
        histbuf[histpos] = (unsigned short)gamecount;
        histbuf[histpos + 1] = key;
        histdirty = 1;
        histlast = key;
        if (!histadv())
            histout = NULL;
    }
    return key;
}

/* 원래: 8652  기록을 파일로 */
void endhist(void)
{
    if (histdirty && histfp)
        fwrite(histbuf, 2, histpos, histfp);
    if (histfp)
        fclose(histfp);
    histfp = NULL;
    free(histbuf);
    histbuf = NULL;
}
