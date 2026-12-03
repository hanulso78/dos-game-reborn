/* ============================================================================
 *  text.c  -  text output, window scroll, line input  (original second half of KOR-GRP.C)
 * ----------------------------------------------------------------------------
 *  The cursor (cur_x, cur_y) and window (win_left..win_right, win_top..win_bottom)
 *  are in character cells.  The actual drawing is done by the video backend (vidmono.c / vid256.c).
 * ========================================================================== */
#include <string.h>
#include <ctype.h>

#include "korea.h"

/* ---------------------------------------------------------------------------
 *  original: up_scroll  (KOR-GRP.C:192, 1250)   scrolls the window up one text line
 *  (the original memcpy'd 16 screen lines, one line at a time)
 * ------------------------------------------------------------------------- */
void scroll_window_up(void)
{
    int width = win_right - win_left;
    int row;

    for (row = win_top; row < win_bottom - 1; row++)
        copy_cell_row(row, row + 1, win_left, width);
    clear_cell_row(win_bottom - 1, win_left, width);
}

/* ---------------------------------------------------------------------------
 *  original: down_scroll  (KOR-GRP.C:210, 1315)   (unused)
 *  As in the original, line win_top+1 is not moved.
 * ------------------------------------------------------------------------- */
void scroll_window_down(void)
{
    int width = win_right - win_left;
    int row;

    for (row = win_bottom - 1; win_top + 1 < row; row--)
        copy_cell_row(row, row - 1, win_left, width);
    clear_cell_row(win_top, win_left, width);
}

/* ---------------------------------------------------------------------------
 *  original: window_cls  (KOR-GRP.C:228, 13D8)   (unused)
 * ------------------------------------------------------------------------- */
void clear_window(void)
{
    int row;

    for (row = win_top; row < win_bottom; row++)
        clear_cell_row(row, win_left, win_right - win_left);
}

/* ---------------------------------------------------------------------------
 *  original: lprint / cprint / crlf  (KOR-GRP.C:240/255/268, 142A/1484/14CD)
 *  Puts a character at the cursor, wraps at the window edge, scrolls the window at its bottom.
 * ------------------------------------------------------------------------- */
static void advance_cursor(void)
{
    if (++cur_x == win_right) {
        cur_x = win_left;
        if (++cur_y == win_bottom) {
            cur_y--;
            scroll_window_up();
        }
    }
}

void print_text(const char *s)
{
    while (*s) {
        put_glyph(cur_x, cur_y, (unsigned char)*s++);
        advance_cursor();
    }
}

void print_char(int c)
{
    put_glyph(cur_x, cur_y, (unsigned char)c);
    advance_cursor();
}

void new_line(void)
{
    cur_x = win_left;
    if (++cur_y == win_bottom) {
        cur_y--;
        scroll_window_up();
    }
}

/* ---------------------------------------------------------------------------
 *  original: cinkey  (KOR-GRP.C:278, 14EC)   (only read_line calls it, and that is unused)
 *  Lowercase becomes uppercase.  Letters/digits/".- \:" are returned as-is,
 *  BackSpace or Left arrow returns 0, Enter returns 1.
 * ------------------------------------------------------------------------- */
int read_line_key(void)
{
    int k;

    for (;;) {
        k = get_key(0);
        if (k < 0x100 && islower(k))
            k -= 0x20;
        if (k < 0x100 && (isdigit(k) || isupper(k) || (k && strchr(".- \\:", k))))
            return k;
        if (k == 0x14B || k == '\b')
            return 0;
        if (k == '\r')
            return 1;
    }
}

/* ---------------------------------------------------------------------------
 *  original: linkey  (KOR-GRP.C:292, 1546)   line input (up to 32 chars).  Unused
 *  (apparently made for the "INPUT PASSWORD" menu)
 * ------------------------------------------------------------------------- */
void read_line(char *buf)
{
    int len = 0;
    int k;

    for (;;) {
        print_char('>');
        cur_x--;
        k = read_line_key();
        if (k > 1) {
            if (++len < 33) {
                print_char(k);
                *buf++ = (char)k;
            } else
                len--;
        } else if (k != 0) {
            *buf = '\0';
            print_char(' ');
            new_line();
            return;
        } else if (len != 0) {
            print_char(' ');
            cur_x--;
            cur_x--;
            len--;
            buf--;
        }
    }
}
