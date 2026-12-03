/* ============================================================================
 *  board.c  -  board, blocks, scoreboard, items  (original rest of KOR-SUB.C)
 * ========================================================================== */
#include "korea.h"

#define GLYPH_TARGET_ANIM  0xB0    /* person animation 0xB0..0xCF */
#define GLYPH_LIFE         0x8D
#define GLYPH_NO_LIFE      0x40

#define ITEM_ROCKET_FILL   7       /* MAKE  ROCKET */
#define ITEM_ROCKET_DIG    8       /* ERASE ROCKET */
#define ITEM_BOMB          9
#define ITEM_LASER         10
#define ITEM_TURBO         11
#define ITEM_READY         99      /* state_step: item not fired yet */

/* ---------------------------------------------------------------------------
 *  original: title  (KOR-SUB.C:110, 25CD)   game screen frame
 * ------------------------------------------------------------------------- */
void draw_play_screen(void)
{
    int r;

    cur_x = cur_y = 0;
    for (r = 0; r < 25; r++)
        print_text(play_screen[r]);
}

/* ---------------------------------------------------------------------------
 *  original: put_stage  (KOR-SUB.C:192, 27F8)
 *  Draws the visible board (rows 3..22, cols 3..12) at screen x 11..20.
 *  Redraws only cells that differ from drawn_board; person cells are always animated.
 *
 *  (newly added) If the video backend does smooth movement (256-color version), falling block/item
 *  cells are drawn as empty on the board and passed separately (video_set_piece).  The mono version is as in the original.
 * ------------------------------------------------------------------------- */
static int is_moving_cell(int col, int row, unsigned char v)
{
    if (game_state == ST_MOVE_PIECE)
        return v != CELL_EMPTY && v < CELL_SOLID_MIN;
    if (game_state == ST_MOVE_ITEM)
        return v != CELL_EMPTY && col == piece_x && row == piece_y;
    return 0;
}

void draw_board(void)
{
    unsigned char *drawn = drawn_board;
    const unsigned char *cell;
    signed char dx[16], dy[16];
    unsigned char code[16];
    int smooth = video_smooth_piece();
    int n = 0;
    int x, y, v;

    for (y = FIELD_TOP; y <= FIELD_BOTTOM; y++) {
        cell = board[y] + FIELD_LEFT;
        for (x = FIELD_LEFT + FIELD_X; x <= FIELD_RIGHT + FIELD_X; x++, cell++, drawn++) {
            v = *cell;
            if (smooth && n < 16 && is_moving_cell(x - FIELD_X, y, v)) {
                dx[n] = (signed char)(x - FIELD_X - piece_x);
                dy[n] = (signed char)(y - piece_y);
                code[n++] = (unsigned char)v;
                v = CELL_EMPTY;                 /* empty underneath */
            }
            if (v != *drawn) {
                *drawn = (unsigned char)v;
                put_glyph(x, y, v);
            }
            if (v == CELL_TARGET)
                put_glyph(x, y, GLYPH_TARGET_ANIM + (anim_tick >> 2));
        }
    }
    if (smooth)
        video_set_piece(game_state == ST_MOVE_PIECE || game_state == ST_MOVE_ITEM
                            ? PIECE_NOW * 4 + piece_rot : -1,
                        piece_x + FIELD_X, piece_y, n, dx, dy, code, hard_dropped);
    hard_dropped = 0;
}

/* ---------------------------------------------------------------------------
 *  original: put_stage2  (KOR-SUB.C:213, 28B4)
 *  For the editor.  Draws board row y at screen row y+1, column 3 at screen x 15.
 *  The original copied a row's 10 glyphs straight into 16 screen lines (same job as put_glyph).
 * ------------------------------------------------------------------------- */
void editor_draw_board(void)
{
    int row, c;

    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++)
        for (c = 0; c < MAP_COLS; c++)
            put_glyph(15 + c, row + 1, board[row][FIELD_LEFT + c]);
}

/* ---------------------------------------------------------------------------
 *  original: stage_check  (KOR-SUB.C:249, 2B59)
 *  If the falling block overlaps a solid cell (> 0x10), restores the previous position/rotation and returns 1.
 * ------------------------------------------------------------------------- */
int piece_collides(void)
{
    const unsigned char *shape = piece_shape[PIECE_NOW][piece_rot];
    int row, col;

    for (row = piece_y; row < piece_y + 4; row++)
        for (col = piece_x; col < piece_x + 4; col++)
            if (*shape++ && board[row][col] >= CELL_SOLID_MIN) {
                piece_x   = prev_piece_x;
                piece_y   = prev_piece_y;
                piece_rot = prev_piece_rot;
                return 1;
            }
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: stage_down_check  (KOR-SUB.C:266, 2BFB)
 *  1 if there is a solid cell right below the block (it has landed).
 * ------------------------------------------------------------------------- */
int piece_landed(void)
{
    const unsigned char *shape = piece_shape[PIECE_NOW][piece_rot];
    int row, col;

    for (row = piece_y; row < piece_y + 4; row++)
        for (col = piece_x; col < piece_x + 4; col++)
            if (*shape++ && board[row + 1][col] >= CELL_SOLID_MIN)
                return 1;
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: stage_store  (KOR-SUB.C:280, 2C74)   adds the block shape to the board
 * ------------------------------------------------------------------------- */
void board_add_piece(void)
{
    const unsigned char *shape = piece_shape[PIECE_NOW][piece_rot];
    int row, col;

    for (row = piece_y; row < piece_y + 4; row++)
        for (col = piece_x; col < piece_x + 4; col++)
            board[row][col] += *shape++;
}

/* ---------------------------------------------------------------------------
 *  original: stage_stick_clear  (KOR-SUB.C:292, 2CDF)
 *  Removes all falling-block cells (0x01..0x10) from the board.
 * ------------------------------------------------------------------------- */
void board_remove_piece(void)
{
    int row, col;

    for (row = 0; row <= FIELD_BOTTOM; row++)
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            if (board[row][col] < CELL_SOLID_MIN)
                board[row][col] = CELL_EMPTY;
}

/* ---------------------------------------------------------------------------
 *  original: left_rotate / right_rotate  (KOR-SUB.C:302/319, 2D23/2DB7)
 *  Gimmicks 1, 2: rotates the whole board one cell left/right and plays a sound.
 * ------------------------------------------------------------------------- */
void gimmick_shift_left(void)
{
    int row, col, first, hz;

    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++) {
        first = board[row][FIELD_LEFT];
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            board[row][col] = board[row][col + 1];
        board[row][FIELD_RIGHT] = first;
    }
    for (hz = 1000; hz < 2000; hz += 200) {
        sound_on(hz);
        wait_tick();
    }
    sound_off();
}

void gimmick_shift_right(void)
{
    int row, col, last, hz;

    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++) {
        last = board[row][FIELD_RIGHT];
        for (col = FIELD_RIGHT; col > FIELD_LEFT; col--)
            board[row][col] = board[row][col - 1];
        board[row][FIELD_LEFT] = last;
    }
    for (hz = 2000; hz > 1000; hz -= 200) {
        sound_on(hz);
        wait_tick();
    }
    sound_off();
}

/* ---------------------------------------------------------------------------
 *  original: make_point  (KOR-SUB.C:336, 2E4B)
 *  Gimmick 3: picks a random empty cell with something below it and makes a brick there.
 *  (animation shown with glyphs 0x27..0x22)
 * ------------------------------------------------------------------------- */
void gimmick_add_block(void)
{
    int row, col, n;

    for (;;) {
        row = rand16() % MAP_ROWS + FIELD_TOP;
        col = rand16() % MAP_COLS + FIELD_LEFT;
        if (board[row + 1][col] != CELL_EMPTY && board[row][col] == CELL_EMPTY) {
            sound_off();
            for (n = 0x27; n > 0x21; n--) {
                put_glyph(col + FIELD_X, row, n);
                sound_on((n - 0x22) * 300 + 500);
                wait_tick();
            }
            board[row][col] = (unsigned char)(rand16() % 7 + CELL_LOCKED + 1);
            return;
        }
    }
}

/* ---------------------------------------------------------------------------
 *  original: erase_point  (KOR-SUB.C:357, 2F0A)
 *  Gimmick 4: clears one random filled cell (people can be cleared too).
 * ------------------------------------------------------------------------- */
void gimmick_remove_block(void)
{
    int row, col, n;

    for (;;) {
        row = rand16() % MAP_ROWS + FIELD_TOP;
        col = rand16() % MAP_COLS + FIELD_LEFT;
        if (board[row][col] != CELL_EMPTY) {
            sound_off();
            for (n = 0x22; n < 0x28; n++) {
                put_glyph(col + FIELD_X, row, n);
                sound_on((n - 0x22) * 300 + 500);
                wait_tick();
            }
            board[row][col] = CELL_EMPTY;
            return;
        }
    }
}

/* ---------------------------------------------------------------------------
 *  original: up_stage  (KOR-SUB.C:378, 2FA6)
 *  Gimmick 5: raises the board one line and adds a random brick line (at least one cell) at the bottom.
 * ------------------------------------------------------------------------- */
void gimmick_raise_floor(void)
{
    int row, col, empty = 1;

    sound_on(2000);
    for (row = 0; row < FIELD_BOTTOM; row++)
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            board[row][col] = board[row + 1][col];

    do {
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++) {
            if (rand16() % 3) {
                board[FIELD_BOTTOM][col] = (unsigned char)(rand16() % 7 + CELL_LOCKED + 1);
                empty = 0;
            } else
                board[FIELD_BOTTOM][col] = CELL_EMPTY;
        }
    } while (empty);

    wait_tick();
    sound_on(500);
    wait_tick();
    sound_off();
}

/* ---------------------------------------------------------------------------
 *  original: screen_to_stage / stage_to_screen  (KOR-SUB.C:400/413, 3048/30B4)
 *  Stage map 20x10 <-> board.  When copying to the board, the whole screen cache is invalidated.
 * ------------------------------------------------------------------------- */
void map_to_board(void)
{
    unsigned char *drawn = drawn_board;
    int i, j;

    for (i = 0; i < MAP_ROWS; i++)
        for (j = 0; j < MAP_COLS; j++) {
            board[i + FIELD_TOP][j + FIELD_LEFT] = stage_map[STAGE_IX(stage_no)][i][j];
            *drawn++ = 0xFF;
        }
}

void board_to_map(void)
{
    int i, j;

    for (i = 0; i < MAP_ROWS; i++)
        for (j = 0; j < MAP_COLS; j++)
            stage_map[STAGE_IX(stage_no)][i][j] = board[i + FIELD_TOP][j + FIELD_LEFT];
}

/* ---------------------------------------------------------------------------
 *  original: grp_put_init .. put_life  (KOR-SUB.C:422..486, 3109..3224)
 *  Scoreboard on the right.  Numbers are drawn leftward from x=38.
 * ------------------------------------------------------------------------- */
void draw_status(void)
{
    show_hi_score();
    show_score();
    show_stage_no();
    show_gimmick();
    show_speed();
    show_bonus();
    show_gimmick_timer();
    show_lives();
}

void show_hi_score(void)      { put_long_number(38, 4, hi_score[0]); }
void show_score(void)         { put_long_number(38, 6, score); }
void show_stage_no(void)      { put_number(38, 8, stage_no + 1); }
void show_speed(void)         { put_number(38, 12, 9 - fall_delay); }
void show_bonus(void)         { put_number(38, 14, bonus_left); }
void show_gimmick_timer(void) { put_number(38, 16, gimmick_timer); }

void show_gimmick(void)
{
    cur_x = 34;
    cur_y = 10;
    print_text(gimmick_icon[stage_gimmick[STAGE_IX(stage_no)]]);
}

void show_lives(void)
{
    int i;

    for (i = 0; i < 8; i++)
        put_glyph(38 - i, 18, lives > i ? GLYPH_LIFE : GLYPH_NO_LIFE);
}

/* ---------------------------------------------------------------------------
 *  original: grp_put1  (KOR-SUB.C:489, 3224)
 *  Draws a number leftward from x, then one more '0' to its left
 *  (covers leftover digits when the number of digits shrinks).
 * ------------------------------------------------------------------------- */
void put_number(int x, int y, int n)
{
    do {
        put_glyph(x--, y, '0' + n % 10);
        n /= 10;
    } while (n);
    put_glyph(x, y, '0');
}

/* ---------------------------------------------------------------------------
 *  original: grp_put2  (KOR-SUB.C:498, 3272)   long number
 * ------------------------------------------------------------------------- */
void put_long_number(int x, int y, long n)
{
    do {
        put_glyph(x--, y, '0' + (int)(n % 10));
        n /= 10;
    } while (n);
}

/* ---------------------------------------------------------------------------
 *  original: put_data  (KOR-SUB.C:507, 32C6)
 *  Called every frame.  Adds 5 to frame_ms; every 90 (=18 ticks, about 1 s)
 *      bonus -1 (also -1 at 45, so 2 per second),  gimmick timer -1,
 *      every 60 s the drop interval -1 (after 0 comes 3)
 *  and then redraws the numbers.
 * ------------------------------------------------------------------------- */
void update_status(void)
{
    frame_ms += 5;
    if (frame_ms == 45 && bonus_left)
        bonus_left--;
    else if (frame_ms == 90) {
        if (bonus_left)
            bonus_left--;
        if (gimmick_timer)
            gimmick_timer--;
        if (++speed_seconds == 60) {
            fall_delay = fall_delay ? fall_delay - 1 : 3;
            speed_seconds = 0;
        }
        frame_ms = 0;
    }
    show_bonus();
    show_gimmick_timer();
    show_speed();
    show_score();
}

/* ---------------------------------------------------------------------------
 *  original: next_stage_put  (KOR-SUB.C:529, 3338)
 *  Draws the next stage map small, in 8x8-pixel cells, in the bottom-left window.
 *  (the original wrote to video memory directly here -> put_preview_cell)
 *  The original read past the table (screen[100]) at stage 99 -> STAGE_IX shows stage 1.
 * ------------------------------------------------------------------------- */
void draw_next_stage_preview(void)
{
    int next = STAGE_IX(stage_no % STAGE_COUNT + 1);
    int i, j;

    for (i = 0; i < MAP_ROWS; i++)
        for (j = 0; j < MAP_COLS; j++)
            put_preview_cell(j, i, stage_map[next][i][j]);
}

/* ---------------------------------------------------------------------------
 *  original: kor_y_end  (KOR-SUB.C:551, 342F)   Space: drop to the bottom
 *  The original did nothing if the block was in the top two rows (rows 0..1).
 *  KOREAVGA.EXE drops it even when pressed right after it appears (enhanced_rules).
 * ------------------------------------------------------------------------- */
void hard_drop(void)
{
    if (piece_y < 2 && !enhanced_rules)
        return;
    while (!piece_landed()) {
        piece_y++;
        fall_count = 0;
    }
}

/* ============================ Items ==========================================
 *  Items fall onto the board as a single-cell glyph (game.c state_move_item).
 *  When fired with Space the position is stored in item_x/item_y, and item_step advances
 *  the effect every frame.  When item_step returns 1 it moves on to the line-check state.
 * ========================================================================== */

/* (newly added) The 256-color version draws items separately from the board, so when an explosion/laser/turbo
   starts the separately drawn item is removed (in the original the glyph on the board was simply overwritten) */
static void hide_moving_item(void)
{
    video_set_piece(-1, 0, 0, 0, 0, 0, 0, 0);
}

/* original: power_rocket_make_set  (KOR-SUB.C:563, 3454) */
static void rocket_fill_start(void)
{
    if (item_y == 0 && board[piece_y + 1][piece_x] == CELL_EMPTY) {
        item_y = piece_y;
        item_x = piece_x;
        state_step = 0;
    }
}

/* original: power_rocket_erase_set  (KOR-SUB.C:573, 348D) */
static void rocket_dig_start(void)
{
    if (item_y == 0) {
        item_y = piece_y;
        item_x = piece_x;
    }
}

/* original: power_bomb_laser_turbo_set  (KOR-SUB.C:582, 34A5) */
static void blast_start(void)
{
    if (state_step == ITEM_READY) {
        item_y = piece_y;
        item_x = piece_x;
        state_step = 0;
    }
}

/* ---------------------------------------------------------------------------
 *  original: power_proc_set  (KOR-SUB.C:592, 34C3)   fire item with Space
 * ------------------------------------------------------------------------- */
void item_fire(void)
{
    switch (PIECE_NOW) {
    case ITEM_ROCKET_FILL: rocket_fill_start(); break;
    case ITEM_ROCKET_DIG:  rocket_dig_start();  break;
    default:               blast_start();       break;
    }
}

/* ---------------------------------------------------------------------------
 *  original: put_bomb_pattern_and_store  (KOR-SUB.C:603, 34E4)
 *  If the cell is inside the board, draws an explosion glyph and, unless it is a person/wall, fills
 *  that cell with a brick (0x6E).  Filled lines are then cleared by the line check.
 * ------------------------------------------------------------------------- */
static void blast_cell(int x, int y, int glyph)
{
    if (x < FIELD_LEFT || x > FIELD_RIGHT || y < FIELD_TOP || y > FIELD_BOTTOM)
        return;
    put_glyph(x + FIELD_X, y, glyph);
    drawn_board[(y - FIELD_TOP) * MAP_COLS + x - FIELD_LEFT] = 0xFF;
    if (board[y][x] < CELL_TARGET)
        board[y][x] = CELL_ITEM_BLOCK;
}

/* ---------------------------------------------------------------------------
 *  original: power_rocket_make_proc  (KOR-SUB.C:614, 3555)
 *  MAKE ROCKET: travels down from where it was fired and becomes a brick on top of a solid cell.
 *  (before firing item_y is 0, so only board[0][item_x] is cleared - as in the original)
 * ------------------------------------------------------------------------- */
static int rocket_fill_step(void)
{
    board[item_y][item_x] = CELL_EMPTY;
    if (item_y != 0) {
        if (board[item_y + 1][item_x] > CELL_LOCKED) {
            board[item_y][item_x] = CELL_ITEM_BLOCK;
            item_y = 0;
        } else {
            item_y++;
            if (state_step < 6)
                state_step++;
            board[item_y][item_x] = (unsigned char)(state_step + 0x26);
        }
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: power_rocket_erase_proc  (KOR-SUB.C:632, 35E5)
 *  ERASE ROCKET: travels down and clears the first solid cell it meets (stops at a person/wall).
 * ------------------------------------------------------------------------- */
static int rocket_dig_step(void)
{
    board[item_y][item_x] = CELL_EMPTY;
    if (item_y != 0) {
        item_y++;
        if (board[item_y][item_x] > CELL_LOCKED) {
            if (board[item_y][item_x] < CELL_TARGET) {
                board[item_y][item_x] = CELL_EMPTY;
                item_y = 0;
            } else
                item_y = 0;
        } else
            board[item_y][item_x] = 0x0C;
    }
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: power_bomb_proc  (KOR-SUB.C:654, 3688)
 *  BOMB: draws explosion glyphs 0x1B..0x1F in a shape that widens around the fire point,
 *  filling those cells with bricks.
 * ------------------------------------------------------------------------- */
static int bomb_explode(void)
{
    int g;
    int n, x, y;

    if (state_step != 0)
        return 0;
    state_step = 1;
    hide_moving_item();

    sound_off();
    for (n = 0x1B; n < 0x20; n++) {
        g = n;

        blast_cell(item_x, item_y, g);
        wait_tick();

        blast_cell(item_x - 1, item_y, g);
        blast_cell(item_x + 1, item_y, g);
        blast_cell(item_x, item_y - 1, g);
        blast_cell(item_x, item_y + 1, g);
        wait_tick();

        for (x = item_x - 1; x < item_x + 2; x++)
            for (y = item_y - 2; y < item_y + 3; y++)
                blast_cell(x, y, g);
        for (x = item_x - 2; x < item_x + 3; x += 4)
            for (y = item_y - 1; y < item_y + 2; y++)
                blast_cell(x, y, g);
        wait_tick();

        for (x = item_x - 2; x < item_x + 3; x++)
            for (y = item_y - 3; y < item_y + 4; y++)
                blast_cell(x, y, g);
        for (x = item_x - 3; x < item_x + 4; x += 6)
            for (y = item_y - 2; y < item_y + 3; y++)
                blast_cell(x, y, g);
        blast_cell(item_x - 2, item_y - 2, g);
        blast_cell(item_x - 2, item_y + 2, g);
        blast_cell(item_x + 2, item_y - 2, g);
        blast_cell(item_x + 2, item_y + 2, g);
        wait_tick();
    }
    draw_board();
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: power_laser_proc  (KOR-SUB.C:698, 38C3)
 *  LASER: fills the fired line from the center outward -> that line gets cleared.
 * ------------------------------------------------------------------------- */
static int laser_fire(void)
{
    int i;

    if (state_step != 0)
        return 0;
    state_step = 1;
    hide_moving_item();

    sound_off();
    blast_cell(item_x, item_y, 0x0B);
    wait_tick();
    for (i = 0; i < 10; i++) {
        blast_cell(item_x - i, item_y, 0x1A);
        blast_cell(item_x + i, item_y, 0x1A);
        wait_tick();
    }
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: power_turbo_proc  (KOR-SUB.C:717, 3930)
 *  TURBO: flashes the board screen by inverting it twice, then packs solid cells down in each column.
 * ------------------------------------------------------------------------- */
static int turbo_compact(void)
{
    int flash, col, src, dst;

    if (state_step != 0)
        return 0;
    state_step = 1;
    hide_moving_item();

    for (flash = 0; flash < 2; flash++) {       /* the original XORed video memory directly */
        invert_cells(FIELD_LEFT + FIELD_X, FIELD_TOP, MAP_COLS, MAP_ROWS);
        wait_tick();
    }

    for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++) {
        dst = FIELD_BOTTOM;
        for (src = FIELD_BOTTOM; src >= 0; src--)
            if (board[src][col] > CELL_LOCKED)
                board[dst--][col] = board[src][col];
        for (; dst > FIELD_TOP - 1; dst--)
            board[dst][col] = CELL_EMPTY;
    }
    return 1;
}

/* ---------------------------------------------------------------------------
 *  original: power_process  (KOR-SUB.C:746, 3A1C)
 * ------------------------------------------------------------------------- */
int item_step(void)
{
    switch (PIECE_NOW) {
    case ITEM_ROCKET_FILL: return rocket_fill_step();
    case ITEM_ROCKET_DIG:  return rocket_dig_step();
    case ITEM_BOMB:        return bomb_explode();
    case ITEM_LASER:       return laser_fire();
    case ITEM_TURBO:       return turbo_compact();
    }
    return 0;
}
