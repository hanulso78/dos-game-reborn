/* ============================================================================
 *  swutil.c  -  고정소수점 움직임, 인터럽트 막기 (원본은 어셈블리, 05E1..065A,
 *               5743 5745)
 * ========================================================================== */
#include "sw.h"

/* ---------------------------------------------------------------------------
 *  원래: 05E1  위치(정수부:소수부 32비트) += 속도.  새 x, y 를 돌려준다
 * ------------------------------------------------------------------------- */
void movexy(OBJECTS *ob, int *x, int *y)
{
    unsigned long v;

    v = (((unsigned long)(unsigned short)ob->ob_x << 16) | ob->ob_lx)
        + (((unsigned long)(unsigned short)ob->ob_dx << 16) | ob->ob_ldx);
    ob->ob_x = (short)(v >> 16);
    ob->ob_lx = (unsigned short)v;
    *x = ob->ob_x;
    v = (((unsigned long)(unsigned short)ob->ob_y << 16) | ob->ob_ly)
        + (((unsigned long)(unsigned short)ob->ob_dy << 16) | ob->ob_ldy);
    ob->ob_y = (short)(v >> 16);
    ob->ob_ly = (unsigned short)v;
    *y = ob->ob_y;
}

/* ---------------------------------------------------------------------------
 *  원래: 062E  속도를 8.8 고정소수점 값으로 (윗바이트 = 부호 있는 정수부)
 * ------------------------------------------------------------------------- */
void setdxdy(OBJECTS *ob, int dx, int dy)
{
    ob->ob_dx = (signed char)((unsigned short)dx >> 8);
    ob->ob_ldx = (unsigned short)((dx & 0xFF) << 8);
    ob->ob_dy = (signed char)((unsigned short)dy >> 8);
    ob->ob_ldy = (unsigned short)((dy & 0xFF) << 8);
}
