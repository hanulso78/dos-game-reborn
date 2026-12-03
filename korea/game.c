/* ============================================================================
 *  game.c  -  game state handling  (original KOR-INT.C)
 * ----------------------------------------------------------------------------
 *  The loop in main calls the function for game_state once per frame.
 *
 *      MENU           -> NEW_GAME (menu 1) / EDITOR (menu 2)
 *      NEW_GAME       -> START_STAGE
 *      START_STAGE    -> SPAWN_PIECE
 *      SPAWN_PIECE    -> MOVE_PIECE (normal block) / MOVE_ITEM (item)
 *                        / LOSE_LIFE (blocked as soon as it appears)
 *      MOVE_PIECE     -> LOCK_PIECE -> CHECK_LINES
 *      MOVE_ITEM      -> CHECK_LINES (when the effect ends or it settles)
 *      CHECK_LINES    -> FLASH_LINES -> COLLAPSE_LINES -> CHECK_TARGETS
 *                        / GIMMICK (if there are no lines to clear)
 *      CHECK_TARGETS  -> STAGE_CLEAR (all people rescued) / GIMMICK
 *      GIMMICK        -> SPAWN_PIECE / CHECK_LINES (if a gimmick happened)
 *      STAGE_CLEAR    -> CLEAR_ANIM -> START_STAGE (next stage)
 *      LOSE_LIFE      -> START_STAGE (lives left) / GAME_OVER -> MENU
 * ========================================================================== */
#include <stdlib.h>
#include <time.h>

#include "korea.h"

#define NEXT_BOX_X          1       /* inside of the NEXT window */
#define LOCK_LAMP_X         38      /* indicator showing whether the block has landed */
#define LOCK_LAMP_Y         20
#define GLYPH_LOCK_LAMP     0x8B    /* 0x8B off, 0x8C on */
#define LOCK_TICKS          10      /* settles after this long while touching */

/* F1..F4 each flip one bit of option_bits (only bit 0, background music, is used) */
static void toggle_option(int key)
{
    switch (key) {
    case SC_F1: option_bits ^= 0x01; break;
    case SC_F2: option_bits ^= 0x02; break;
    case SC_F3: option_bits ^= 0x04; break;
    case SC_F4: option_bits ^= 0x08; break;
    }
}

/* ---------------------------------------------------------------------------
 *  original: game_start_init  (KOR-INT.C:63, 168C)
 * ------------------------------------------------------------------------- */
void state_new_game(void)
{
    cur_x = cur_y = 0;
    draw_play_screen();

    flush_keys();
    srand16((unsigned)time(NULL));

    piece_queue[0] = rand16() % 7;
    piece_queue[1] = rand16() % 7;
    stage_no = 0;
    score = 0;
    lives = 1;
    item_blink = 0;
    anim_tick = 0;

    game_state = ST_START_STAGE;

    bgm_song = bgm_pos = bgm_freq = bgm_wait = 0;
}

/* ---------------------------------------------------------------------------
 *  original: stage_init  (KOR-INT.C:90, 16FE)
 *  Puts walls around the board and loads the stage map and settings.
 *      rows 0..2   : only cols 3..12 empty, the rest wall (hidden spawn area)
 *      rows 23..25 : all wall (floor)
 *      cols 0..2, 13..15 : wall
 * ------------------------------------------------------------------------- */
void state_start_stage(void)
{
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < BOARD_COLS; j++)
            board[i][j] = board[i + 23][j] = CELL_WALL;
        for (j = FIELD_LEFT; j <= FIELD_RIGHT; j++)
            board[i][j] = CELL_EMPTY;
    }
    for (i = 0; i <= FIELD_BOTTOM; i++)
        for (j = 0; j < 3; j++) {
            board[i][j]      = CELL_WALL;
            board[i][j + 13] = CELL_WALL;
        }

    map_to_board();

    gimmick_timer = stage_gimmick_time[STAGE_IX(stage_no)];
    fall_delay    = stage_fall_delay[STAGE_IX(stage_no)];
    bonus_left    = stage_bonus[STAGE_IX(stage_no)] * 5;

    speed_seconds = frame_ms = bgm_pos = stack_height = item_help = 0;

    draw_status();
    music_play(SONG_GAME);                  /* (newly added) */
    draw_next_stage_preview();

    game_state = ST_SPAWN_PIECE;
}

/* ---------------------------------------------------------------------------
 *  original: get_stick  (KOR-INT.C:129, 17F0)
 *  Shifts the queue by one and takes out a new block.
 *      newly drawn block: 49 times in 50 a normal block 0..4
 *                      (blocks 5 and 6 only appear at the start of a game)
 *                      otherwise an item - the stage setting if there is one, else random
 *      helper item   : while more than 16 blocks have come out, if the stack is higher than 10
 *                      a random item is given about 1 time in 3.
 *  Draws the next two blocks in the NEXT window, and a life is lost if it collides as soon as it appears.
 * ------------------------------------------------------------------------- */
void state_spawn_piece(void)
{
    const unsigned char *shape;
    const char *caption;
    int top, n, row, col, kind;

    sound_on(2093);

    piece_queue[2] = piece_queue[1];
    piece_queue[1] = piece_queue[0];
    if (rand16() % 50)
        piece_queue[0] = rand16() % 5;
    else if (stage_item[STAGE_IX(stage_no)])
        piece_queue[0] = stage_item[STAGE_IX(stage_no)] + 6;
    else
        piece_queue[0] = rand16() % 5 + ITEM_FIRST;

    item_help++;
    if (item_help > 15 && stack_height > 10 && rand16() % 3 == 0) {
        kind = rand16() % 5;
        piece_queue[0] = kind + ITEM_FIRST;
        item_help = item_help > 5 ? item_help - 5 : 0;
    }

    /* NEXT window: piece_queue[0] from row 9, [1] from row 6, 2 rows x 4 cols */
    for (top = 9, n = 0; top > 5; top -= 3, n++) {
        shape = piece_shape[piece_queue[n]][0];
        for (row = top; row < top + 2; row++)
            for (col = NEXT_BOX_X; col < NEXT_BOX_X + 4; col++)
                put_glyph(col, row, *shape++ + CELL_LOCKED);
    }

    fall_count = lock_count = 0;
    item_y = item_x = 0;
    piece_rot = 0;
    state_step = 99;                        /* item: not fired yet */
    piece_x = 6;
    piece_y = 1;

    if (PIECE_NOW >= ITEM_FIRST) {
        caption    = piece_caption[PIECE_NOW - 6];
        game_state = ST_MOVE_ITEM;
        piece_x    = 8;
        piece_y    = 2;
        piece_rot  = 1;                     /* first cell of rotation 1 = glyph on the board */
    } else {
        caption    = piece_caption[0];      /* author credit (data.c CREDIT_CAPTION) */
        game_state = ST_MOVE_PIECE;
    }
    cur_x = 26;
    cur_y = 22;
    print_text(caption);

    if (piece_collides() || piece_landed()) {
        game_state = ST_LOSE_LIFE;
        state_step = FIELD_TOP;             /* first row to cover */
    }
}

/* ---------------------------------------------------------------------------
 *  original: run_stick  (KOR-INT.C:186, 19AF)
 *  Moves a normal block for one frame.
 *      moved   (original f)          1 = moved/dropped, 2 = rotated
 *      blocked (original check_flag) collided while trying to move
 *      landed  (original stop_flag)  blocked below
 *  If lock_count passes 10 while blocked below, it settles.
 * ------------------------------------------------------------------------- */
void state_move_piece(void)
{
    int moved = 0, blocked = 0, landed = 0;
    int key;

    prev_piece_x   = piece_x;
    prev_piece_y   = piece_y;
    prev_piece_rot = piece_rot;

    key = poll_key();
    switch (key) {
    case SC_LEFT:  piece_x--;                          moved = 1; break;
    case SC_UP:                                 /* not in the original: Up arrow also rotates */
    case SC_PAD5:  piece_rot = (piece_rot + 1) & 3;    moved = 2; break;
    case SC_RIGHT: piece_x++;                          moved = 1; break;
    case SC_DOWN:  piece_y++; fall_count = 0;          moved = 1; break;
    case SC_SPACE:
        hard_drop();
        hard_dropped = 1;                       /* (newly added) show the fall on screen */
        board_remove_piece();
        board_add_piece();
        break;
    case SC_F1: case SC_F2: case SC_F3: case SC_F4:
        toggle_option(key);
        break;
    case SC_ESC:
        video_shutdown();
        sound_off();
        exit(1);
    }

    if (moved) {
        blocked = piece_collides();
        board_remove_piece();
        board_add_piece();
        if (moved == 1)
            landed = piece_landed();
        moved = (blocked && landed) ? 1 : 0;
    }

    landed = piece_landed();
    if (++fall_count > fall_delay) {
        fall_count = 0;
        if (landed)
            moved = 1;
        else {
            piece_y++;
            board_remove_piece();
            board_add_piece();
        }
    } else if (landed)
        moved = 1;
    else
        lock_count++;

    put_glyph(LOCK_LAMP_X, LOCK_LAMP_Y, GLYPH_LOCK_LAMP + (moved || blocked));

    lock_count = moved ? lock_count + 1 : (lock_count ? lock_count - 1 : 0);
    if (lock_count > LOCK_TICKS)
        game_state = ST_LOCK_PIECE;
}

/* ---------------------------------------------------------------------------
 *  original: run_power  (KOR-INT.C:237, 1B58)
 *  Moves the one-cell item.  When fired with Space, item_step advances the effect,
 *  and when the effect ends (1) it goes to the line check.  If it settles without firing it becomes a brick (0x6E).
 * ------------------------------------------------------------------------- */
void state_move_item(void)
{
    int moved = 0, blocked = 0, landed = 0;
    int key;

    prev_piece_x   = piece_x;
    prev_piece_y   = piece_y;
    prev_piece_rot = piece_rot;

    board[piece_y][piece_x] = CELL_EMPTY;
    item_blink ^= 5;                        /* blinks between glyph +0 / +5 */

    key = poll_key();
    switch (key) {
    case SC_LEFT:  piece_x--;                 moved = 1; break;
    case SC_RIGHT: piece_x++;                 moved = 1; break;
    case SC_DOWN:  piece_y++; fall_count = 0; moved = 1; break;
    case SC_SPACE: item_fire();                          break;
    case SC_F1: case SC_F2: case SC_F3: case SC_F4:
        toggle_option(key);
        break;
    case SC_ESC:
        video_shutdown();
        exit(1);
    }

    if (item_step()) {
        game_state = ST_CHECK_LINES;
        return;
    }

    if (moved) {
        if (board[piece_y][piece_x] != CELL_EMPTY) {
            blocked = 1;
            piece_x = prev_piece_x;
            piece_y = prev_piece_y;
        }
        if (board[piece_y + 1][piece_x] > CELL_LOCKED)
            landed = 1;
        moved = (blocked && landed) ? 1 : 0;
    }

    if (board[piece_y + 1][piece_x] > CELL_LOCKED)
        landed = 1;
    if (++fall_count > fall_delay) {
        fall_count = 0;
        if (landed)
            moved = 1;
        else
            piece_y++;
    } else if (landed)
        moved = 1;
    else
        lock_count++;

    board[piece_y][piece_x] =
        (unsigned char)(piece_shape[PIECE_NOW][1][0] + item_blink);

    put_glyph(LOCK_LAMP_X, LOCK_LAMP_Y, GLYPH_LOCK_LAMP + (moved || blocked));

    lock_count = moved ? lock_count + 1 : (lock_count ? lock_count - 1 : 0);
    if (lock_count > LOCK_TICKS) {
        game_state = ST_CHECK_LINES;
        board[piece_y][piece_x] = CELL_ITEM_BLOCK;
    }
}

/* ---------------------------------------------------------------------------
 *  original: stage_stick_set  (KOR-INT.C:300, 1D9E)
 *  Adds 0x60 to the falling block's cells to settle them, and records the stack height.
 *  Score per block (stage number + 1).
 * ------------------------------------------------------------------------- */
void state_lock_piece(void)
{
    int row, col;

    for (row = FIELD_BOTTOM; row != 0; row--)
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            if (board[row][col] < CELL_SOLID_MIN && board[row][col] != CELL_EMPTY) {
                board[row][col] += CELL_LOCKED;
                stack_height = FIELD_BOTTOM + 1 - row;
            }

    score += stage_no + 1;
    game_state = ST_CHECK_LINES;
}

/* ---------------------------------------------------------------------------
 *  original: stick_clear_check  (KOR-INT.C:319, 1E12)
 *  Changes full lines to the flash start value (0x12).
 *  Score: 1 line 100, 2 lines 200, 3 lines 400, 4 lines 800, 5 lines 1600, 6 or more lines 2000.
 * ------------------------------------------------------------------------- */
void state_check_lines(void)
{
    int lines = 0;
    int row, col, full;

    game_state = ST_GIMMICK;
    for (row = 0; row <= FIELD_BOTTOM; row++) {
        full = 1;
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            if (board[row][col] == CELL_EMPTY)
                full = 0;
        if (full) {
            lines++;
            game_state = ST_FLASH_LINES;
            state_step = CELL_FLASH;
            item_help = item_help > 3 ? item_help - 3 : 0;
            for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
                board[row][col] = CELL_FLASH;
        }
    }

    if (lines > 5)
        score += 2000;
    else if (lines != 0)
        score += (1 << (lines - 1)) * 100;
}

/* ---------------------------------------------------------------------------
 *  original: stick_clear_sub1  (KOR-INT.C:344, 1ED6)
 *  Steps the glyphs of lines to clear from 0x12 -> 0x19 one at a time with a noise sound.
 * ------------------------------------------------------------------------- */
void state_flash_lines(void)
{
    int row, col;

    for (row = 0; row <= FIELD_BOTTOM; row++)
        if (board[row][FIELD_LEFT] == state_step)
            for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
                board[row][col]++;

    sound_on(rand16() % 10000 + 100);
    if (++state_step == CELL_FLASH_END) {
        game_state = ST_COLLAPSE_LINES;
        sound_off();
    }
}

/* ---------------------------------------------------------------------------
 *  original: stick_clear_sub2  (KOR-INT.C:366, 1F46)
 *  In each column removes the 0x19 cells and pulls down (wall columns 0..2 are processed too).
 * ------------------------------------------------------------------------- */
void state_collapse_lines(void)
{
    int col, src, dst;

    for (col = 0; col <= FIELD_RIGHT; col++) {
        dst = FIELD_BOTTOM;
        for (src = FIELD_BOTTOM; src >= 0; src--)
            if (board[src][col] != CELL_FLASH_END)
                board[dst--][col] = board[src][col];
        for (; dst > FIELD_TOP - 1; dst--)
            board[dst][col] = CELL_EMPTY;
    }
    game_state = ST_CHECK_TARGETS;
}

/* ---------------------------------------------------------------------------
 *  original: stick_clear_sub3  (KOR-INT.C:385, 1FCC)   never called
 *  Packs only solid cells down in each column (almost the same as the turbo item).
 * ------------------------------------------------------------------------- */
void collapse_blocks(void)
{
    int col, src, dst;

    for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++) {
        dst = FIELD_BOTTOM;
        for (src = FIELD_BOTTOM; src != 0; src--)
            if (board[src][col] > CELL_LOCKED)
                board[dst--][col] = board[src][col];
        for (; dst > FIELD_TOP - 1; dst--)
            board[dst][col] = CELL_EMPTY;
    }
    game_state = ST_SPAWN_PIECE;
}

/* ---------------------------------------------------------------------------
 *  original: screen_up_check  (KOR-INT.C:404, 2053)
 *  If no people are left on the board, the stage is cleared.
 * ------------------------------------------------------------------------- */
void state_check_targets(void)
{
    int row, col;

    game_state = ST_STAGE_CLEAR;
    for (row = FIELD_BOTTOM; row > FIELD_TOP - 1; row--)
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            if (board[row][col] == CELL_TARGET) {
                game_state = ST_GIMMICK;
                return;
            }
}

/* ---------------------------------------------------------------------------
 *  original: run_option  (KOR-INT.C:422, 2094)
 *  When the gimmick timer reaches 0, triggers the stage's gimmick once and resets the timer.
 *      1 board left  2 right  3 brick appears  4 one cell cleared  5 floor rises
 * ------------------------------------------------------------------------- */
void state_gimmick(void)
{
    game_state = ST_SPAWN_PIECE;
    if (gimmick_timer == 0) {
        switch (stage_gimmick[STAGE_IX(stage_no)]) {
        case 1: gimmick_shift_left();   break;
        case 2: gimmick_shift_right();  break;
        case 3: gimmick_add_block();    break;
        case 4: gimmick_remove_block(); break;
        case 5: gimmick_raise_floor();  break;
        }
        gimmick_timer = stage_gimmick_time[STAGE_IX(stage_no)];
        game_state = ST_CHECK_LINES;
    }
}

/* ---------------------------------------------------------------------------
 *  original: subtract_stick  (KOR-INT.C:446, 20F9)
 *  Covers the board one line at a time from the top; if lives remain, that stage restarts,
 *  otherwise game over.
 * ------------------------------------------------------------------------- */
void state_lose_life(void)
{
    int col;

    for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
        board[state_step][col] =
            board[state_step][col] ? CELL_LOSE_FULL : CELL_LOSE_EMPTY;

    if (++state_step == FIELD_BOTTOM + 2) {
        wait_ticks(18);
        game_state = ST_START_STAGE;
        if (lives)
            lives--;
        else
            game_state = ST_GAME_OVER;
    }
}

/* ---------------------------------------------------------------------------
 *  original: game_over  (KOR-INT.C:465, 216A)
 *  Raises the "GAME  OVER" text from the bottom of the board upward (row 22 -> 9).
 * ------------------------------------------------------------------------- */
void state_game_over(void)
{
    int row, col;

    sound_off();
    music_play(SONG_OVER);                  /* (newly added) */
    for (row = FIELD_BOTTOM; row > 8; row--) {
        cur_x = 11;
        cur_y = row;
        draw_board();
        print_text("GAME  OVER");
        for (col = 0; col < MAP_COLS; col++)            /* so this line is redrawn next time */
            drawn_board[(row - FIELD_TOP) * MAP_COLS + col] = 0xFF;
        wait_ticks(2);
    }
    wait_ticks(36);
    game_state = ST_MENU;
}

/* ---------------------------------------------------------------------------
 *  original: screen_clear_up  (KOR-INT.C:488, 21CB)
 *  Stage cleared.  Shows a remark depending on the remaining bonus,
 *  and converts the bonus to score 10 at a time (stage number x 10 points per 10).
 * ------------------------------------------------------------------------- */
void state_stage_clear(void)
{
    int wait, row, col;

    stage_no++;
    sound_off();
    music_play(SONG_CLEAR);                 /* (newly added) */
    wait_tick();

    cur_x = 11;
    cur_y = 7;
    print_text("  CLEAR.  ");
    cur_x = 11;
    cur_y = 9;

    wait = 10;
    if (bonus_left > 300)
        print_text("VERY GOOD.");
    else if (bonus_left > 200) {
        print_text("   GOOD.  ");
        wait = 20;
    } else if (bonus_left > 100) {
        print_text("   NICE.  ");
        wait = 30;
    } else if (bonus_left != 0) {
        print_text("   FINE.  ");
        wait = 40;
    } else {
        print_text(" NO BONUS.");
        wait = 50;
    }
    wait_ticks(wait);

    score      += bonus_left % 10;
    bonus_left -= bonus_left % 10;
    while (bonus_left != 0) {
        show_bonus();
        show_score();
        music_effect(EFFECT_BONUS_COUNT);   /* original sound(200) */
        wait_tick();
        score += stage_no * 10;
        bonus_left -= 10;
        sound_off();
    }

    game_state = ST_CLEAR_ANIM;
    state_step = 24;
    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++)
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            if (board[row][col])
                board[row][col] = CELL_CLEAR_ANIM;
}

/* ---------------------------------------------------------------------------
 *  original: screen_up_sub  (KOR-INT.C:537, 2322)
 *  Turns the remaining cells into glyphs 0xF5..0xFC so they vanish, then goes to the next stage.
 * ------------------------------------------------------------------------- */
void state_clear_anim(void)
{
    int row, col;

    for (row = FIELD_TOP; row <= FIELD_BOTTOM; row++)
        for (col = FIELD_LEFT; col <= FIELD_RIGHT; col++)
            if (board[row][col])
                board[row][col] = (unsigned char)(state_step + 0xDD);

    sound_on(6000 - ((state_step - 24) << 9));
    if (++state_step == 32) {
        game_state = ST_START_STAGE;
        sound_off();
        draw_next_stage_preview();
    }
}
