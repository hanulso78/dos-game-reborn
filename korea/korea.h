/* ============================================================================
 *  korea.h  -  KOREA (1990, PARK S.G.) shared declarations
 * ----------------------------------------------------------------------------
 *  KOREA.EXE is a 16-bit DOS game built with Turbo C 2.0 (small model).
 *  Turbo Debugger symbol info is appended to the executable, so the original source file names
 *  (KOREA.C, KOR-BGM.C, KOR-TIT.C, KOR-STG.C, KOR-GRP.C, KOR-INT.C, KOR-SUB.C),
 *  function/global/local variable names, and even source line numbers could be recovered.
 *
 *  In this C source the names were reassigned to match what they do.  The original names are
 *  kept as a comment on each declaration below, and above each function as "original: name (file:line, code offset)"
 *  as well.
 *
 *  Game overview - Tetris style.
 *      The board is 10 cells wide (cols 3..12) x 23 tall (rows 0..22); the top 3 rows (0..2) are hidden.
 *      "People" (cell value 0x6F) are trapped all over the board; clearing lines to rescue
 *      all of them (no 0x6F left on the board) clears the stage.
 *      Sometimes an item (two kinds of rocket, bomb, laser, turbo) falls instead of a block.
 *      At a set time in each stage a "gimmick" (original name option) happens, such as the board
 *      shifting sideways or bricks appearing.  The 100 stages are in KOREA.STG and
 *      can be changed with the editor.
 *
 *  Screen - the original supported both Hercules (640x400 mono, 16x16 glyphs 40x25) and
 *         CGA (320x200 4 colors, 8x8 glyphs), and the game code touched video memory
 *         directly in many places.  In this version all of those places were replaced by the
 *         "video backend" functions below, and one of two backends is linked in.
 *             vidmono.c  Hercules screen as-is (VGA 640x480 mono)  -> KOREA.EXE
 *             vid256.c   VESA 256 colors, colored sprites          -> KOREAVGA.EXE
 * ========================================================================== */
#ifndef KOREA_H
#define KOREA_H

/* ---- Sizes ----------------------------------------------------------------- */
#define SCREEN_COLS     40          /* screen size in character cells */
#define SCREEN_ROWS     25
#define SCREEN_W        640         /* Hercules screen pixels */
#define SCREEN_H        400
#define BYTES_PER_LINE  80          /* 1bpp, 80 bytes per line */

#define BOARD_ROWS      26          /* board[row][col] */
#define BOARD_COLS      16
#define FIELD_TOP       3           /* first row visible on screen */
#define FIELD_BOTTOM    22          /* last row */
#define FIELD_LEFT      3           /* first column */
#define FIELD_RIGHT     12          /* last column */
#define FIELD_X         8           /* board column -> screen x offset on the game screen (col 3 = x11) */

#define STAGE_COUNT     100         /* number of stages in KOREA.STG */
#define MAP_ROWS        20          /* stage map = visible board 20x10 */
#define MAP_COLS        10

#define PIECE_KINDS     12          /* 7 normal blocks + 5 items */
#define ITEM_FIRST      7           /* 7 and above are items */

/* ---- Board cell values ------------------------------------------------------ */
#define CELL_EMPTY      0x00
/*      0x01..0x10  falling block (piece_shape value)                           */
#define CELL_SOLID_MIN  0x11        /* this value and above is solid            */
#define CELL_FLASH      0x12        /* start of cleared-line flash (0x12..0x19)  */
#define CELL_FLASH_END  0x19
#define CELL_LOCKED     0x60        /* settled block = block glyph + 0x60       */
#define CELL_ITEM_BLOCK 0x6E        /* brick left by an item                     */
#define CELL_TARGET     0x6F        /* person to rescue                          */
#define CELL_WALL       0x7F
#define CELL_LOSE_EMPTY 0x8B        /* pattern covering the board on losing a life */
#define CELL_LOSE_FULL  0x8C
#define CELL_CLEAR_ANIM 0xF5        /* pattern that vanishes on stage clear (0xF5..) */

/* ---- Game state (original flag) --------------------------------------------- */
enum {
    ST_NEW_GAME       = 2,          /* game_start_init   */
    ST_START_STAGE    = 3,          /* stage_init        */
    ST_SPAWN_PIECE    = 6,          /* get_stick         */
    ST_MOVE_PIECE     = 20,         /* run_stick         */
    ST_MOVE_ITEM      = 23,         /* run_power         */
    ST_LOCK_PIECE     = 26,         /* stage_stick_set   */
    ST_CHECK_LINES    = 30,         /* stick_clear_check */
    ST_FLASH_LINES    = 31,         /* stick_clear_sub1  */
    ST_COLLAPSE_LINES = 33,         /* stick_clear_sub2  */
    ST_CHECK_TARGETS  = 40,         /* screen_up_check   */
    ST_GIMMICK        = 50,         /* run_option        */
    ST_LOSE_LIFE      = 60,         /* subtract_stick    */
    ST_GAME_OVER      = 66,         /* game_over         */
    ST_STAGE_CLEAR    = 80,         /* screen_clear_up   */
    ST_CLEAR_ANIM     = 83,         /* screen_up_sub     */
    ST_MENU           = 100,        /* game_title        */
    ST_EDITOR         = 200         /* user_stage        */
};

/* option_bits (original information) - toggled with F1..F4.  Only bit 0 is used */
#define OPT_MUSIC       0x01

/* Scan codes */
#define SC_ESC   0x01
#define SC_1     0x02
#define SC_2     0x03
#define SC_ENTER 0x1C
#define SC_SPACE 0x39
#define SC_F1    0x3B
#define SC_F2    0x3C
#define SC_F3    0x3D
#define SC_F4    0x3E
#define SC_UP    0x48
#define SC_LEFT  0x4B
#define SC_PAD5  0x4C
#define SC_RIGHT 0x4D
#define SC_DOWN  0x50

/* ============================ Globals (korea.c) ============================= */
/*                                                   original name  DS offset  */
extern int            game_state;                 /* flag           0FFC */
extern int            state_step;                 /* sub_flag       9229 */
extern int            option_bits;                /* information    027C */

extern int            cur_x, cur_y;               /* locx, locy     0FFE,1000 */
extern int            win_left, win_top;          /* windowx1,y1    1A64,1A66 */
extern int            win_right, win_bottom;      /* windowx2,y2    1A68,1A6A */

extern unsigned char  board[BOARD_ROWS][BOARD_COLS]; /* STAGE       18BA */
extern unsigned char  drawn_board[MAP_ROWS * MAP_COLS]; /* chk_stage 922B cells already drawn on screen */
extern unsigned char  edit_clipboard[MAP_ROWS][MAP_COLS]; /* STORE_STAGE 17EE */

extern unsigned char  stage_map[STAGE_COUNT][MAP_ROWS][MAP_COLS]; /* screen 43DD */
extern int            stage_fall_delay[STAGE_COUNT];   /* speed      40AE */
extern int            stage_item[STAGE_COUNT];         /* power      424C */
extern int            stage_gimmick[STAGE_COUNT];      /* option     4315 */
extern int            stage_bonus[STAGE_COUNT];        /* bonus      417E */
extern int            stage_gimmick_time[STAGE_COUNT]; /* timer_chk  9301 */

extern int            piece_queue[3];             /* STICK          1A5E [2]=current block */
#define PIECE_NOW     piece_queue[2]
extern int            piece_x, piece_y;           /* korx, kory     417C,4246 */
extern int            prev_piece_x, prev_piece_y; /* korxr, koryr   4248,424A */
extern int            piece_rot;                  /* stick_img      92F7 */
extern int            prev_piece_rot;             /* stick_rimg     93CD */

extern signed char    stage_no;                   /* point          4314 (from 0) */
extern long           score;                      /* score          4176 */
extern long           hi_score[10];               /* hi_score       9201 (unused, always 0) */
extern int            lives;                      /* life           20AC */
extern int            anim_tick;                  /* simul          417A cycles 1..127 */

extern int            fall_count;                 /* d_wait         91FD */
extern int            fall_delay;                 /* speed_w        92F9 */
extern int            speed_seconds;              /* speed_sec      92F5 */
extern int            frame_ms;                   /* mili_sec       91FF +5 per tick */
extern int            bonus_left;                 /* bonus_w        92F3 */
extern int            gimmick_timer;              /* timer_w        92FB */
extern int            lock_count;                 /* set_wait       93C9 */
extern int            hard_dropped;               /* (newly added) dropped with Space this frame */
extern int            item_x, item_y;             /* power_x/y      92FD,92FF */
extern int            item_help;                  /* help_power     93D1 */
extern unsigned char  item_blink;                 /* power_simul    93D3 */
extern int            stack_height;               /* stick_power    93D4 */

extern int            bgm_freq;                   /* play_data      17E6 */
extern int            bgm_wait;                   /* play_wait      17E8 */
extern int            bgm_pos;                    /* play_point     17EA */
extern int            bgm_song;                   /* music_select   17EC */

/* ============================ Data tables (data.c) ========================== */
extern const int            note_freq[44];                        /* oct_data  */
extern const signed char    bgm_score[2][200];                    /* play      */
extern const unsigned char  piece_shape[PIECE_KINDS][4][16];      /* PTN       */
extern const char           piece_caption[6][14];                 /* power_msg */
extern const char           gimmick_icon[6][7];                   /* op_msg    */
extern const char           editor_digit3[6][5];                  /* msg       */
extern const unsigned char  preview_pattern[3][8];                /* next_img  */
extern const char           menu_screen[25][41];
extern const char           editor_screen[25][41];
extern const char           play_screen[25][41];
extern const int            enhanced_rules;       /* (newly added) 1 only in KOREAVGA.EXE */

/* Stage number -> table index.  The original used it as-is (reading past the table after
   stage 100); here the remainder modulo 100 is used. */
#define STAGE_IX(n)   ((unsigned char)(n) % STAGE_COUNT)

/* ============================ Music backend (KOR-BGM.C) =====================
   music.c  PC speaker as in the original (turned on with F1)  -> KOREA.EXE
   musvgm.c AdLib (OPL2) VGM songs (on from the start)        -> KOREAVGA.EXE */
enum { SONG_NONE, SONG_TITLE, SONG_GAME, SONG_CLEAR, SONG_OVER };
void music_init(void);                            /* (newly added) */
void music_play(int song);                        /* (newly added) does nothing in the original */
void music_poll(void);                            /* (newly added) called often while waiting */
enum { EFFECT_BONUS_COUNT };
void music_effect(int effect);                    /* (newly added) sound effect - PC speaker in the original */
void bgm_tick(void);                              /* music_play - once per clock tick */

/* ============================ menu.c   (KOR-TIT.C) ========================= */
void menu_select(int item);                       /* select_subrutine */
void main_menu(void);                             /* game_title */

/* ============================ editor.c (KOR-STG.C) ========================= */
void stage_editor(void);                          /* user_stage */

/* ============================ Video backend (KOR-GRP.C) =====================
   Provided by vidmono.c or vid256.c.  Coordinates x, y are character cells (40x25). */
extern const char font_file_name[];               /* font file name (for error messages) */
int  load_font(void);                             /* chrinit */
void video_init(void);                            /* grset */
void video_shutdown(void);                        /* textset */
void video_present(void);                         /* (newly added) push the frame to the screen */
void put_glyph(int x, int y, int code);           /* putptn  (the original took a glyph address) */
void invert_cells(int x, int y, int w, int h);    /* (newly added) XOR screen bytes with 0xFF */
void put_preview_cell(int col, int row, unsigned char cell); /* (newly added) 8x8 preview */
void copy_cell_row(int dst_row, int src_row, int x, int w);  /* (newly added) window scroll */
void clear_cell_row(int row, int x, int w);
/* (newly added) Draw the falling block separately from the board and move it smoothly between cells.
   If video_smooth_piece is 0 (mono version) it is stamped into the board as in the original.
   video_set_piece: if key is unchanged and it moved only 1-2 cells it slides, otherwise it jumps.
   key -1 means there is no moving block (n is 0 too).
   (col, row) is the reference cell (character coords); per cell, dx/dy from the reference and glyph code.
   If dropped is true it was dropped to the bottom with Space - the fall is shown on screen. */
int  video_smooth_piece(void);
/* (newly added) 1 on a color screen - the title logo is drawn with a different color per glyph.
   Colored bricks start at LOGO_GLYPH, LOGO_COLORS of them (only in KOREA256.SPR) */
int  video_has_color(void);
#define LOGO_GLYPH      0x97
#define LOGO_COLORS     8
void video_set_piece(int key, int col, int row, int n,
                     const signed char *dx, const signed char *dy, const unsigned char *code,
                     int dropped);
void video_idle(void);                            /* called often while waiting */

/* ============================ text.c   (KOR-GRP.C) ========================= */
void scroll_window_up(void);                      /* up_scroll */
void scroll_window_down(void);                    /* down_scroll */
void clear_window(void);                          /* window_cls */
void print_text(const char *s);                   /* lprint */
void print_char(int c);                           /* cprint */
void new_line(void);                              /* crlf */
int  read_line_key(void);                         /* cinkey */
void read_line(char *buf);                        /* linkey */

/* ============================ game.c   (KOR-INT.C) ========================= */
void state_new_game(void);                        /* game_start_init */
void state_start_stage(void);                     /* stage_init */
void state_spawn_piece(void);                     /* get_stick */
void state_move_piece(void);                      /* run_stick */
void state_move_item(void);                       /* run_power */
void state_lock_piece(void);                      /* stage_stick_set */
void state_check_lines(void);                     /* stick_clear_check */
void state_flash_lines(void);                     /* stick_clear_sub1 */
void state_collapse_lines(void);                  /* stick_clear_sub2 */
void collapse_blocks(void);                       /* stick_clear_sub3 (unused) */
void state_check_targets(void);                   /* screen_up_check */
void state_gimmick(void);                         /* run_option */
void state_lose_life(void);                       /* subtract_stick */
void state_game_over(void);                       /* game_over */
void state_stage_clear(void);                     /* screen_clear_up */
void state_clear_anim(void);                      /* screen_up_sub */

/* ============================ system.c (first part of KOR-SUB.C) ============ */
int  load_stages(void);                           /* stage_load */
int  save_stages(void);                           /* user_stage_save */
int  get_key(int cmd);                            /* inkey */
void flush_keys(void);                            /* key_scan_init */
int  poll_key(void);                              /* key_scan */
void wait_tick(void);                             /* clock_wait */
void wait_ticks(int n);                           /* sec_wait */
void srand16(unsigned seed);                      /* Turbo C srand */
int  rand16(void);                                /* Turbo C rand (0..32767) */
void sound_on(int hz);                            /* Turbo C sound */
void sound_off(void);                             /* Turbo C nosound */

/* ============================ board.c  (rest of KOR-SUB.C) =================== */
void draw_play_screen(void);                      /* title */
void draw_board(void);                            /* put_stage */
void editor_draw_board(void);                     /* put_stage2 */
int  piece_collides(void);                        /* stage_check */
int  piece_landed(void);                          /* stage_down_check */
void board_add_piece(void);                       /* stage_store */
void board_remove_piece(void);                    /* stage_stick_clear */
void gimmick_shift_left(void);                    /* left_rotate */
void gimmick_shift_right(void);                   /* right_rotate */
void gimmick_add_block(void);                     /* make_point */
void gimmick_remove_block(void);                  /* erase_point */
void gimmick_raise_floor(void);                   /* up_stage */
void map_to_board(void);                          /* screen_to_stage */
void board_to_map(void);                          /* stage_to_screen */
void draw_status(void);                           /* grp_put_init */
void show_hi_score(void);                         /* put_hi_score */
void show_score(void);                            /* put_score */
void show_stage_no(void);                         /* put_stage_count */
void show_gimmick(void);                          /* put_option */
void show_speed(void);                            /* put_speed */
void show_bonus(void);                            /* put_bonus */
void show_gimmick_timer(void);                    /* put_timer */
void show_lives(void);                            /* put_life */
void put_number(int x, int y, int n);             /* grp_put1 */
void put_long_number(int x, int y, long n);       /* grp_put2 */
void update_status(void);                         /* put_data */
void draw_next_stage_preview(void);               /* next_stage_put */
void hard_drop(void);                             /* kor_y_end */
void item_fire(void);                             /* power_proc_set */
int  item_step(void);                             /* power_process */

#endif
