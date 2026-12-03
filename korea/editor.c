/* ============================================================================
 *  editor.c  -  stage editor  (original KOR-STG.C, "STAGE EDIT VERSION 1.5")
 * ----------------------------------------------------------------------------
 *  On the editor screen the board is drawn at a different place (x+12, y+1) than on the game screen.
 *  piece_x / piece_y are borrowed for the cursor position (board coords, cols 3..12 / rows 3..22).
 *
 *  Keys (get_key value: ASCII for character keys, 0x100 + scan code for extended keys)
 *      arrows            move cursor (wraps to the next line at line end)
 *      a..z / A..Z       put a block glyph in the cell (lowercase), Space clears
 *      PgUp / PgDn       next / previous stage
 *      8 2 4 6           rotate the whole board one cell up/down/left/right
 *      Enter             copy board,  BackSpace paste,  Del clear board
 *      Ctrl+S / Alt+S    SPEED +/-      Alt+P / Ctrl+P   POWER +/-
 *      Alt+O,Tab / Ctrl+O OPTION +/-    Alt+B / Ctrl+B   BONUS +/-
 *      Alt+T / Ctrl+T    TIMER +/-
 *      Ctrl+Enter(LF)    save to KOREA.STG
 *      ESC               back to menu
 * ========================================================================== */
#include <ctype.h>

#include "korea.h"

#define KEY_CTRL_B    0x02
#define KEY_BS        0x08
#define KEY_TAB       0x09
#define KEY_LF        0x0A
#define KEY_CR        0x0D
#define KEY_CTRL_O    0x0F
#define KEY_CTRL_P    0x10
#define KEY_CTRL_S    0x13
#define KEY_CTRL_T    0x14
#define KEY_ESC       0x1B
#define KEY_ALT_T     0x114
#define KEY_ALT_O     0x118
#define KEY_ALT_P     0x119
#define KEY_ALT_S     0x11F
#define KEY_ALT_B     0x130
#define KEY_UP        0x148
#define KEY_PGUP      0x149
#define KEY_LEFT      0x14B
#define KEY_RIGHT     0x14D
#define KEY_DOWN      0x150
#define KEY_PGDN      0x151
#define KEY_DEL       0x153

#define EDIT_BOARD_X  12        /* editor screen: board column + 12 = screen x */

/* ---------------------------------------------------------------------------
 *  original: user_stage_title  (KOR-STG.C:57, 047B)
 * ------------------------------------------------------------------------- */
static void editor_draw_screen(void)
{
    int r;

    cur_x = cur_y = 0;
    for (r = 0; r < 25; r++)
        print_text(editor_screen[r]);
}

/* ---------------------------------------------------------------------------
 *  original: put_cursor  (KOR-STG.C:89, 059B)
 *  Inverted (XOR) the 16x16 cursor cell directly in video memory.
 * ------------------------------------------------------------------------- */
static void editor_toggle_cursor(void)
{
    invert_cells(piece_x + EDIT_BOARD_X, piece_y + 1, 1, 1);
}

/* ---------------------------------------------------------------------------
 *  original: screen_left / screen_right / screen_up / screen_down
 *        (KOR-STG.C:100/112/124/137, 05E9/0662/06DB/0734)
 *  Shifts the board by one cell; the line pushed out comes back on the opposite side.
 * ------------------------------------------------------------------------- */
static void editor_roll_left(void)
{
    int row, col, first;

    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++) {
        first = board[row][FIELD_LEFT];
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            board[row][col] = board[row][col + 1];
        board[row][FIELD_RIGHT] = first;
    }
}

static void editor_roll_right(void)
{
    int row, col, last;

    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++) {
        last = board[row][FIELD_RIGHT];
        for (col = FIELD_RIGHT; col > FIELD_LEFT; col--)
            board[row][col] = board[row][col - 1];
        board[row][FIELD_LEFT] = last;
    }
}

static void editor_roll_up(void)
{
    int col, row, top;

    for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++) {
        top = board[FIELD_TOP][col];
        for (row = FIELD_TOP; row < FIELD_BOTTOM; row++)
            board[row][col] = board[row + 1][col];
        board[FIELD_BOTTOM][col] = top;
    }
}

static void editor_roll_down(void)
{
    int col, row, bottom;

    for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++) {
        bottom = board[FIELD_BOTTOM][col];
        for (row = FIELD_BOTTOM; row > FIELD_TOP; row--)
            board[row][col] = board[row - 1][col];
        board[FIELD_TOP][col] = bottom;
    }
}

/* ---------------------------------------------------------------------------
 *  original: screen_store / screen_restore / screen_delete
 *        (KOR-STG.C:150/159/168, 078D/07D7/0821)
 * ------------------------------------------------------------------------- */
static void editor_copy(void)
{
    int i, j;

    for (i = 0; i < MAP_ROWS; i++)
        for (j = 0; j < MAP_COLS; j++)
            edit_clipboard[i][j] = board[i + FIELD_TOP][j + FIELD_LEFT];
}

static void editor_paste(void)
{
    int i, j;

    for (i = 0; i < MAP_ROWS; i++)
        for (j = 0; j < MAP_COLS; j++)
            board[i + FIELD_TOP][j + FIELD_LEFT] = edit_clipboard[i][j];
}

static void editor_clear(void)
{
    int i, j;

    for (i = 0; i < MAP_ROWS; i++)
        for (j = 0; j < MAP_COLS; j++)
            board[i + FIELD_TOP][j + FIELD_LEFT] = CELL_EMPTY;
}

/* ---------------------------------------------------------------------------
 *  original: locprt / locprtl  (KOR-STG.C:177/183, 0856/0875)
 * ------------------------------------------------------------------------- */
static void put_digit(int x, int y, int n)
{
    put_glyph(x, y, '0' + n);
}

static void put_2digits(int x, int y, int n)
{
    int tens = n / 10;
    int ones = n % 10;

    put_glyph(x++, y, '0' + tens);
    put_glyph(x,   y, '0' + ones);
}

/* ---------------------------------------------------------------------------
 *  original: cursor_right / cursor_left / cursor_down / cursor_up
 *        (KOR-STG.C:203/212/221/230, 0917/093C/0961/0986)
 *  If wrap is true, passing the end also moves to the neighboring line (cell).
 * ------------------------------------------------------------------------- */
static void editor_cursor_up(int wrap);
static void editor_cursor_left(int wrap);
static void editor_cursor_down(int wrap);

static void editor_cursor_right(int wrap)
{
    if (++piece_x == FIELD_RIGHT + 1) {
        piece_x = FIELD_LEFT;
        if (wrap)
            editor_cursor_down(0);
    }
}

static void editor_cursor_left(int wrap)
{
    if (--piece_x == FIELD_LEFT - 1) {
        piece_x = FIELD_RIGHT;
        if (wrap)
            editor_cursor_up(0);
    }
}

static void editor_cursor_down(int wrap)
{
    if (++piece_y == FIELD_BOTTOM + 1) {
        piece_y = FIELD_TOP;
        if (wrap)
            editor_cursor_right(0);
    }
}

static void editor_cursor_up(int wrap)
{
    if (--piece_y == FIELD_TOP - 1) {
        piece_y = FIELD_BOTTOM;
        if (wrap)
            editor_cursor_left(0);
    }
}

/* ---------------------------------------------------------------------------
 *  original: cursor_move  (KOR-STG.C:192, 08CC)   1 up, 2 down, 3 left, 4 right
 * ------------------------------------------------------------------------- */
static void editor_move_cursor(int dir)
{
    switch (dir) {
    case 1: editor_cursor_up(1);    break;
    case 2: editor_cursor_down(1);  break;
    case 3: editor_cursor_left(1);  break;
    case 4: editor_cursor_right(1); break;
    }
}

/* ---------------------------------------------------------------------------
 *  original: stage_up / stage_down  (KOR-STG.C:239/247, 09AB/09C5)
 *  Puts the edited board back into the map and loads the neighboring stage (not written to file).
 * ------------------------------------------------------------------------- */
static void editor_next_stage(void)
{
    board_to_map();
    stage_no = (stage_no + 1) % STAGE_COUNT;
    map_to_board();
}

static void editor_prev_stage(void)
{
    board_to_map();
    stage_no = (stage_no == 0) ? STAGE_COUNT - 1 : stage_no - 1;
    map_to_board();
}

/* ---------------------------------------------------------------------------
 *  original: cursor_set  (KOR-STG.C:255, 09E3)
 *  Letters are lowercased and put in the cell ('a'=0x61 is settled block glyph 1,
 *  'o'=0x6F is a person).  Space clears the cell.
 * ------------------------------------------------------------------------- */
static void editor_put_cell(int key)
{
    if (key < 0x100 && isalpha(key))
        board[piece_y][piece_x] = (unsigned char)tolower(key);
    if (key == ' ')
        board[piece_y][piece_x] = CELL_EMPTY;
}

/* ---------------------------------------------------------------------------
 *  original: stage_put_option / stage_put_power  (KOR-STG.C:262/272, 0A30/0A53)
 * ------------------------------------------------------------------------- */
static void editor_show_gimmick(int n)
{
    cur_x = 36;
    cur_y = 11;
    print_text(editor_digit3[n]);
}

static void editor_show_item(int n)
{
    cur_x = 36;
    cur_y = 9;
    print_text(editor_digit3[n]);
}

/* ---------------------------------------------------------------------------
 *  original: put_env  (KOR-STG.C:282, 0A76)  shows the settings on the right
 * ------------------------------------------------------------------------- */
static void editor_show_settings(void)
{
    put_2digits(37, 5, stage_no + 1);
    put_digit(38, 7, 9 - stage_fall_delay[stage_no]);
    editor_show_item(stage_item[stage_no]);
    editor_show_gimmick(stage_gimmick[stage_no]);
    put_2digits(37, 13, stage_bonus[stage_no]);
    put_2digits(37, 15, stage_gimmick_time[stage_no]);
}

/* ---------------------------------------------------------------------------
 *  original: add_speed ... sub_optime  (KOR-STG.C:293..350, 0B05..0CBD)
 *  Raise or lower one value each.  Reaching one end wraps to the other end.
 *      SPEED  = drop interval 0..9 (shown as 9-value)
 *      POWER  = item that appears 0..5  (0 means random)
 *      OPTION = gimmick 0..5
 *      BONUS  = bonus (x5) 0..99,  TIMER = gimmick interval (s) 0..99
 * ------------------------------------------------------------------------- */
static void editor_inc_speed(void)   { stage_fall_delay[stage_no] = (stage_fall_delay[stage_no] + 1) % 10; }
static void editor_dec_speed(void)   { int *v = &stage_fall_delay[stage_no];   *v = *v ? *v - 1 : 9;  }
static void editor_inc_item(void)    { stage_item[stage_no] = (stage_item[stage_no] + 1) % 6; }
static void editor_dec_item(void)    { int *v = &stage_item[stage_no];         *v = *v ? *v - 1 : 5;  }
static void editor_inc_gimmick(void) { stage_gimmick[stage_no] = (stage_gimmick[stage_no] + 1) % 6; }
static void editor_dec_gimmick(void) { int *v = &stage_gimmick[stage_no];      *v = *v ? *v - 1 : 5;  }
static void editor_inc_bonus(void)   { stage_bonus[stage_no] = (stage_bonus[stage_no] + 1) % 100; }
static void editor_dec_bonus(void)   { int *v = &stage_bonus[stage_no];        *v = *v ? *v - 1 : 99; }
static void editor_inc_timer(void)   { stage_gimmick_time[stage_no] = (stage_gimmick_time[stage_no] + 1) % 100; }
static void editor_dec_timer(void)   { int *v = &stage_gimmick_time[stage_no]; *v = *v ? *v - 1 : 99; }

/* ---------------------------------------------------------------------------
 *  original: user_stage  (KOR-STG.C:354, 0CBD)
 * ------------------------------------------------------------------------- */
void stage_editor(void)
{
    int key;

    music_play(SONG_NONE);                  /* (newly added) */
    load_stages();
    cur_x = cur_y = 0;
    piece_x = 8;
    piece_y = 13;
    editor_draw_screen();
    stage_no = 0;
    map_to_board();
    editor_show_settings();

    do {
        editor_draw_board();
        editor_toggle_cursor();
        editor_show_settings();

        key = get_key(0);
        switch (key) {
        case KEY_UP:     editor_move_cursor(1);  break;
        case KEY_DOWN:   editor_move_cursor(2);  break;
        case KEY_LEFT:   editor_move_cursor(3);  break;
        case KEY_RIGHT:  editor_move_cursor(4);  break;
        case KEY_PGUP:   editor_next_stage();    break;
        case KEY_PGDN:   editor_prev_stage();    break;
        case KEY_TAB:    editor_inc_gimmick();   break;
        case KEY_LF:     save_stages();          break;
        case '8':        editor_roll_up();       break;
        case '2':        editor_roll_down();     break;
        case '4':        editor_roll_left();     break;
        case '6':        editor_roll_right();    break;
        case KEY_CR:     editor_copy();          break;
        case KEY_BS:     editor_paste();         break;
        case KEY_DEL:    editor_clear();         break;
        case KEY_CTRL_S: editor_inc_speed();     break;
        case KEY_ALT_S:  editor_dec_speed();     break;
        case KEY_ALT_P:  editor_inc_item();      break;
        case KEY_CTRL_P: editor_dec_item();      break;
        case KEY_ALT_O:  editor_inc_gimmick();   break;
        case KEY_CTRL_O: editor_dec_gimmick();   break;
        case KEY_ALT_B:  editor_inc_bonus();     break;
        case KEY_CTRL_B: editor_dec_bonus();     break;
        case KEY_ALT_T:  editor_inc_timer();     break;
        case KEY_CTRL_T: editor_dec_timer();     break;
        default:         editor_put_cell(key);   break;
        }
    } while (key != KEY_ESC);

    game_state = ST_MENU;
}
