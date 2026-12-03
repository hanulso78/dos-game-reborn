/* ============================================================================
 *  KOREA  -  (C) 1990 PARK S.G.
 * ----------------------------------------------------------------------------
 *  KOREA.EXE (83,332 bytes, 1990-03-22) disassembled and moved to C.
 *
 *  The original is a Borland Turbo C 2.0 small-model 16-bit DOS program.
 *  Executable layout (relative to the image after the 0x200-byte MZ header)
 *      0000..01BB   C0.OBJ startup code
 *      01BC..3BA4   game code (7 source files)                  <- these sources
 *                     01BC KOR-BGM.C   023D KOR-TIT.C   047B KOR-STG.C
 *                     0E83 KOR-GRP.C   168C KOR-INT.C   239A KOR-SUB.C
 *                     3A58 KOREA.C
 *      3BA5..       Turbo C runtime (printf, open, rand, sound ...)
 *      6240         data segment DGROUP (seg 0624)
 *      file 0xF946  Turbo Debugger symbol info (names/types/line numbers)
 *
 *  Original source file      ->  this version
 *      KOREA.C    main          korea.c   (globals live here too)
 *      KOR-BGM.C  music         music.c   (KOREA.EXE,    PC speaker)
 *                                musvgm.c  (KOREAVGA.EXE, AdLib VGM - newly written)
 *      KOR-TIT.C  title menu    menu.c
 *      KOR-STG.C  stage editor  editor.c
 *      KOR-GRP.C  screen/text   text.c    (text output, window scroll)
 *                                vidmono.c (KOREA.EXE,    Hercules emulation -> VGA)
 *                                vid256.c  (KOREAVGA.EXE, VESA 256 colors - newly written)
 *      KOR-INT.C  game states   game.c
 *      KOR-SUB.C  helpers       system.c (file/keyboard/clock)
 *                                 board.c  (board/scoreboard/items)
 *      (DGROUP initial values)    data.c
 *
 *  Changes made when moving to djgpp (32-bit protected mode)
 *      - Screen: places where the original touched video memory directly were gathered
 *        into video backend functions (korea.h).  KOREA.EXE draws exactly like the
 *        original into a buffer emulating Hercules 640x400 video memory and copies it to
 *        VGA 640x480; KOREAVGA.EXE draws colored sprites on a VESA 256-color screen.
 *      - Keyboard/clock: like the original, the BIOS data area (0040:001A, 0040:006C)
 *        is read and written directly with _farpeek/_farpoke.
 *      - rand / sound: reimplemented to behave exactly like the Turbo C runtime.
 *      - Stage numbers above 100 made the original read past its tables -> taken modulo 100.
 *      - KOREAVGA.EXE only: the song changes at menu/game/stage clear/game over
 *        (music_play).  In KOREA.EXE it does nothing.
 *
 *  Controls (same as the original)
 *      Menu     : Up/Down or 1/2, Enter/Space selects, ESC quits
 *      Game     : Left/Right move, Down drops one cell,
 *                 keypad 5 rotates (also Up arrow - not in the original),
 *                 Space drops to the bottom (fires if it is an item),
 *                 F1 toggles music, ESC quits
 * ========================================================================== */

#include <stdio.h>
#include <stdlib.h>

#include "korea.h"

/* ============================ Globals =======================================
   Original names and DS offsets are noted next to the declarations in korea.h. */

int            game_state;
int            state_step;
int            option_bits;

int            cur_x, cur_y;
int            win_left, win_top, win_right, win_bottom;

unsigned char  board[BOARD_ROWS][BOARD_COLS];
unsigned char  drawn_board[MAP_ROWS * MAP_COLS];
unsigned char  edit_clipboard[MAP_ROWS][MAP_COLS];

unsigned char  stage_map[STAGE_COUNT][MAP_ROWS][MAP_COLS];
int            stage_fall_delay[STAGE_COUNT];
int            stage_item[STAGE_COUNT];
int            stage_gimmick[STAGE_COUNT];
int            stage_bonus[STAGE_COUNT];
int            stage_gimmick_time[STAGE_COUNT];

int            piece_queue[3];
int            piece_x, piece_y;
int            prev_piece_x, prev_piece_y;
int            piece_rot, prev_piece_rot;

signed char    stage_no;
long           score;
long           hi_score[10];
int            lives;
int            anim_tick;

int            fall_count;
int            fall_delay;
int            speed_seconds;
int            frame_ms;
int            bonus_left;
int            gimmick_timer;
int            lock_count;
int            hard_dropped;
int            item_x, item_y;
int            item_help;
unsigned char  item_blink;
int            stack_height;

int            bgm_freq, bgm_wait, bgm_pos, bgm_song;

/* ---------------------------------------------------------------------------
 *  original: main  (KOREA.C:121, 3A58)
 *  Endless loop that calls the handler for the current state number (game_state) once.
 *  Except in the menu and editor, it redraws the board/scoreboard each time and waits one clock tick.
 * ------------------------------------------------------------------------- */
int main(void)
{
    if (load_font()) {
        printf("Not found \"%s\" image data file.\n", font_file_name);
        exit(1);
    }
    if (load_stages()) {
        printf("Not found \"KOREA.STG\" stage data file.\n");
        exit(1);
    }
    video_init();
    music_init();                           /* (newly added) */

    game_state = ST_MENU;
    win_left = win_top = 0;
    win_right  = SCREEN_COLS;
    win_bottom = SCREEN_ROWS + 1;

    for (;;) {
        switch (game_state) {
        case ST_NEW_GAME:       state_new_game();       break;
        case ST_START_STAGE:    state_start_stage();    break;
        case ST_SPAWN_PIECE:    state_spawn_piece();    break;
        case ST_MOVE_PIECE:     state_move_piece();     break;
        case ST_MOVE_ITEM:      state_move_item();      break;
        case ST_LOCK_PIECE:     state_lock_piece();     break;
        case ST_CHECK_LINES:    state_check_lines();    break;
        case ST_FLASH_LINES:    state_flash_lines();    break;
        case ST_COLLAPSE_LINES: state_collapse_lines(); break;
        case ST_CHECK_TARGETS:  state_check_targets();  break;
        case ST_GIMMICK:        state_gimmick();        break;
        case ST_LOSE_LIFE:      state_lose_life();      break;
        case ST_GAME_OVER:      state_game_over();      break;
        case ST_STAGE_CLEAR:    state_stage_clear();    break;
        case ST_CLEAR_ANIM:     state_clear_anim();     break;

        case ST_MENU:   main_menu();    continue;
        case ST_EDITOR: stage_editor(); continue;
        }
        draw_board();
        update_status();
        wait_tick();
    }
}
