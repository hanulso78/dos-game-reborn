/* ============================================================================
 *  swutil.c  -  fixed-point movement, interrupt disabling (assembly in the original, 05E1..065A,
 *               5743 5745)
 * ========================================================================== */
#include "sw.h"

/* ---------------------------------------------------------------------------
 *  original: 05E1  position (integer:fraction 32-bit) += velocity.  Returns the new x, y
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
 *  original: 062E  velocity as an 8.8 fixed-point value (high byte = signed integer part)
 * ------------------------------------------------------------------------- */
void setdxdy(OBJECTS *ob, int dx, int dy)
{
    ob->ob_dx = (signed char)((unsigned short)dx >> 8);
    ob->ob_ldx = (unsigned short)((dx & 0xFF) << 8);
    ob->ob_dy = (signed char)((unsigned short)dy >> 8);
    ob->ob_ldy = (unsigned short)((dy & 0xFF) << 8);
}
