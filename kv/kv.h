/* ============================================================================
 *  kv.h  -  KING'S VALLEY (King's Valley, 1989 APROMAN / POSTECH) shared declarations
 * ----------------------------------------------------------------------------
 *  B.EXE is a 16-bit DOS game written in Turbo Pascal (compressed with PKLITE).
 *  It has no debug info, so the original names are unknown.  Every name in this C source
 *  was newly given based on what the thing does, and each declaration notes its original address.
 *      functions    original segment:offset  (0000 = main program, 0777 = editor unit,
 *                                       08E2 = game unit)
 *      globals      original DS offset (DS = 1161)
 *
 *  Game overview
 *      Each pyramid (stage) has 1..9 rooms, connected in a 3x3 grid.
 *      Room = 20 cells (32 pixels) wide x 24 lines (8 pixels) high, CGA 640x200 monochrome.
 *      Collect all the soul stones around the rooms, then enter the exit door for the next stage.
 *      Touching a mummy (up to 3) kills you.  You can throw a dagger to kill a mummy,
 *      dig bricks with a pickaxe, push stones, pass revolving doors and climb ladders.
 *      Clearing 61 stages ends the game.
 *
 *  Room map cell value = number of the sprite drawn in that cell (100 = empty).
 *      value + 50*n means n daggers lie in that cell (e.g. 102 = ladder 52 + 1 dagger).
 * ========================================================================== */
#ifndef KV_H
#define KV_H

#include <stdint.h>

/* ---- Screen (CGA 640x200 monochrome) -------------------------------------------------- */
#define SCREEN_W        640
#define SCREEN_H        200
#define SCREEN_BPL      80              /* bytes per line (1bpp) */
#define CGA_MEM_SIZE    0x4000          /* B800:0000 video memory (even-line bank + odd-line bank) */

#define PUT_COPY        0               /* PutImage op */
#define PUT_XOR         1
#define PUT_OR          2

/* ---- Room map -------------------------------------------------------------------- */
#define ROOM_SIZE       0x226           /* one room = one kings-v.dat record = 22 columns x 25 lines */
#define ROOM_ROWS_ALL   25
#define MAX_ROOMS       9               /* room records 1..9 (record 0 is the stage list) */
#define ROOM_COLS       20              /* cells visible on screen */
#define ROOM_ROWS       24
#define CELL_W          32
#define CELL_H          8

/* Map index computed with 16-bit wraparound exactly like the original (map memory is 64K, so overflow is safe) */
#define MAP_INDEX(room, col, row) \
        ((uint16_t)((uint16_t)(room) * ROOM_SIZE + (uint16_t)(col) * ROOM_ROWS_ALL + (uint16_t)(row)))
#define MAP(room, col, row)     rooms[MAP_INDEX(room, col, row)]
#define ROOM_CELL(col, row)     MAP(cur_room, col, row)

/* Record 0 = list of room counts per stage: room count of stage s = rooms[(s/20)*25 + s%20] */
#define STAGE_ROOMS(s)  rooms[(uint16_t)(((int16_t)(s) / 20) * ROOM_ROWS_ALL + (int16_t)(s) % 20)]

/* The 3x3 room layout room_grid[1..9] (originally DS:B9C3) lives in column 21 of room 1's record */
#define ROOM_GRID_OFS   (0xB9C3 - 0xB590)
#define room_grid       (rooms + ROOM_GRID_OFS)

/* ---- Cell values ---------------------------------------------------------------------- */
#define T_PLAYER_START  0x00            /* only when reading the map */
#define T_PICK_DOWN     0x1E            /* pickaxe (dig down)          -> held_item 4 */
#define T_SOUL_STONE    0x21
#define T_PICK_SIDE     0x22            /* pickaxe (dig sideways)      -> held_item 6 */
#define T_PICK_SHORT    0x23            /* pickaxe (down one cell only) -> held_item 8 */
#define T_DOOR_L        0x2A            /* revolving door that turns only to the left */
#define T_DOOR_R        0x2B            /* revolving door that turns only to the right */
#define T_DOOR2_L       0x2E
#define T_DOOR2_R       0x2F
#define T_STONE         0x32            /* pushable stone */
#define T_LADDER        0x34
#define T_BRICK         0x35            /* brick that can be dug with a pickaxe */
#define T_DAGGER        0x38            /* dagger lying on the floor */
#define T_MUMMY_HOME    0x49            /* spot where a mummy appears (0x4C in the map) */
#define T_MUMMY_START   0x4C
#define T_EXIT          0x58
#define T_EMPTY         0x64
#define T_USED_LADDER   0x6F            /* ladder climbed once (0x34 + 59) - disappears after coming down */
#define T_BRIDGE        0xAF            /* collapsing bridge */
#define T_BRIDGE_USED   0xDE            /* stepped-on bridge - collapses when left */

/* ---- Held item (held_item) ------------------------------------------------------ */
#define HOLD_NOTHING    0
#define HOLD_DAGGER     2
#define HOLD_PICK_DOWN  4
#define HOLD_PICK_SIDE  6
#define HOLD_PICK_SHORT 8

/* ---- Scan codes (as received by keyboard_isr) -------------------------------------------- */
#define SC_ESC          0x01
#define SC_SPACE        0x39
#define SC_SPACE_UP     0xB9            /* Space released */
#define SC_F1           0x3B
#define SC_F2           0x3C
#define SC_F3           0x3D
#define SC_F4           0x3E
#define SC_F10          0x44
#define SC_UP           0x48
#define SC_LEFT         0x4B
#define SC_RIGHT        0x4D
#define SC_DOWN         0x50

/* ---- Sprites ------------------------------------------------------------------ */
#define SPRITE_COUNT    0xB0            /* 0..0xAF */
#define SPRITE_REC      0x54            /* BGI image record: word width-1, word height-1, bitmap 80 */
#define SPR(n)          (sprites + (uint16_t)((uint16_t)(n) * SPRITE_REC))
#define SPRITE_BITS_SIZE 8436

#define SPR_FONT        0x8A            /* font: SPR_FONT + 1..10 = '0'..'9', +11..36 = 'a'..'z' */
#define SPR_BLANK_CELL  0x33            /* blank cell that clears the screen on death (bitmap set to 0) */
#define SPR_BRIDGE      0xAF            /* bridge image, a copy of 0x33 made at game start */

/* ---- Sound effect data / music score ----------------------------------------------------------- */
struct note { uint16_t freq; uint8_t ticks; };
#define MUSIC_NOTES     0x88
#define MUSIC_TICKS     0x2C7
#define BEAT_NOTES      0x12
#define BEAT_TICKS      0x20
#define EDITOR_TILES    21
#define PCM_DIG_SIZE    90
#define PCM_DIE_SIZE    304
#define PCM_SCREAM_SIZE 391

/* ---- Pascal for loop ------------------------------------------------------------------
 *  for v := a to b  - when done, v is left at b (not b+1 as with a C for loop).
 *  The original uses globals as for variables and sometimes reuses the value afterwards, so this is emulated as is.
 *  b is evaluated only once, on entry.
 * ---------------------------------------------------------------------------------- */
#define FOR_TO(v, a, b) \
    for (int _end = (b), _run = ((v) = (a)) <= _end; _run; _run = ((v) != _end) ? ((v)++, 1) : 0)
#define FOR_DOWNTO(v, a, b) \
    for (int _end = (b), _run = ((v) = (a)) >= _end; _run; _run = ((v) != _end) ? ((v)--, 1) : 0)

/* ---- Pascal set  c in [a, b, ...] ---------------------------------------------------- */
static inline int tile_in(uint8_t c, const uint8_t *list, int n)
{
    while (n--)
        if (*list++ == c)
            return 1;
    return 0;
}
#define IN(c, ...)  tile_in((uint8_t)(c), (const uint8_t[]){ __VA_ARGS__ }, \
                            sizeof((const uint8_t[]){ __VA_ARGS__ }))

/* ---- Mummy record (originally DS:AFB8 + n*0x1E, n = 1..3) -------------------------------------- */
struct mummy {
    int16_t  x, y;              /* +00 +02  center coordinates (image at x-16, y-8) */
    int16_t  timer;             /* +04  +1 every tick.  1..0x42 appearing, ..0x2710 alive,
                                        0x2711.. dying, 0x27D9 reappears */
    int16_t  home_x, home_y;    /* +06 +08  spot where it appears */
    int16_t  dir;               /* +0A  -1 / 0 / +1 */
    int16_t  unused_0c;         /* +0C  only ever written with -1 */
    uint8_t  room;              /* +0E */
    uint8_t  home_room;         /* +0F */
    uint8_t  sprite;            /* +10  image XOR-drawn on screen */
    uint8_t  bump;              /* +11  wall bump count, 100..119 = stopped and looking around */
    uint8_t  turns_right;       /* +12 */
    uint8_t  turns_left;        /* +13 */
    uint8_t  unused_14, unused_15;
    uint8_t  stuck_right;       /* +16 */
    uint8_t  stuck_left;        /* +17 */
    uint8_t  want_down;         /* +18  wants to go down a ladder */
    uint8_t  stuck_down;        /* +19 */
    uint8_t  climbing_up;       /* +1A */
    uint8_t  climbing_down;     /* +1B */
    uint8_t  ladder_end;        /* +1C  end of ladder - stop and choose a new direction */
    uint8_t  active;            /* +1D */
} __attribute__((packed));

/* ============================ Globals (main.c) =========================== */
/*                                                              original DS offset   */
extern uint8_t   loop_i, loop_j, loop_k;        /* A3B0 A3B1 A3B2  shared for variables */
extern uint8_t   probe_col, probe_row;          /* A3B5 A3B6  cell to check          */
extern volatile uint8_t scan_code;              /* A3B7  last byte received by keyboard_isr */
extern uint8_t   mummy_i;                       /* A3B8  mummy for variable          */
extern uint8_t   lives;                         /* A3B9  lives left (REST)           */
extern uint8_t   stage;                         /* A3BC  stage number 1..            */
extern uint8_t   stones_left;                   /* A3BD  soul stones left            */
extern uint8_t   held_item;                     /* A3BE  HOLD_*                      */
extern uint8_t   facing_left;                   /* A3BF  1 = facing left             */
extern uint8_t   player_sprite;                 /* A3C0  image XOR-drawn on screen   */
extern uint8_t   scratch;                       /* A3C1  temporary byte used in many places */
extern uint8_t   ladder_col;                    /* A3C2  ladder column to remove     */
extern uint8_t   bridge_row;                    /* A3C3  row of the stepped-on bridge */
extern uint8_t   standing;                      /* A3C4  1 = was not walking         */
extern uint8_t   cur_room;                      /* A3C5  room shown on screen        */
extern uint8_t   dagger_room;                   /* A3C6  room with the flying dagger */
extern uint8_t   stone_room;                    /* A3C8  room with the falling stone */
extern uint8_t   start_room;                    /* A3C9  room where the player starts */
extern uint8_t   push_left, push_right;         /* A3CA A3CB  frames spent pushing a stone/door */
extern uint16_t  tune[MUSIC_TICKS];             /* A3CC  frequency the timer plays each tick */
extern struct mummy mummies[4];                 /* AFB8  [1..3]                      */
extern int32_t   score, hi_score;               /* B034 B038                         */
extern int16_t   player_x, player_y;            /* B058 B05A  center coordinates     */
extern int16_t   dagger_x, dagger_y;            /* B05C B05E  dagger top left        */
extern int16_t   dagger_dx, dagger_dy;          /* B060 B062                         */
extern int16_t   dagger_spin;                   /* B064                              */
extern volatile uint16_t tune_len;              /* B066                              */
extern int16_t   walk_count;                    /* B068  walk image counter 1..1000  */
extern int16_t   dagger_stopped;                /* B06A  frames stopped horizontally */
extern int16_t   dagger_hit_step;               /* B06C  step after hitting a mummy  */
extern int16_t   frame_count;                   /* B06E                              */
extern int16_t   probe_x, probe_y;              /* B070 B072  cell the mummy checks  */
extern int16_t   exit_x, exit_y;                /* B074 B076  exit                   */
extern uint16_t  exit_room;                     /* B078                              */
extern volatile uint16_t tune_pos;              /* B07E  (at startup: read position in the sprite data) */
extern int16_t   work;                          /* B080  temporary (mummy count, jump direction, dig depth, pitch) */
extern int16_t   cell_x, cell_y;                /* B082 B084  temporary coordinates  */
extern int16_t   old_x;                         /* B086  previous x for erasing (also used as a temporary) */
extern int16_t   tmp_y;                         /* B088                              */
extern int16_t   stone_col, stone_row;          /* B08A B08C  falling stone          */
extern uint8_t   last_key;                      /* B08E  discarded key               */
extern char      text_buf[256];                 /* B090  Pascal string               */
extern uint8_t   rooms[0x10000];                /* B590  [0] stage list, [1..9] rooms */
extern uint8_t   dagger_flying;                 /* CB0C */
extern uint8_t   dagger_hit;                    /* CB0D  hit a mummy                 */
extern uint8_t   player_caught;                 /* CB0E  caught by a mummy           */
extern uint8_t   stone_falling;                 /* CB0F */
extern uint8_t   show_stage_intro;              /* CB10 */
extern uint8_t   bridge_left, bridge_right;     /* CB13 CB14  direction in which the bridge was stepped on and left */
extern uint8_t   ladder_marked;                 /* CB15  ladder marked during this climb */
extern uint8_t   ladder_leave;                  /* CB16  ladder must be removed      */
extern uint8_t   bridge_latch;                  /* CB17 */
extern uint8_t   on_bridge;                     /* CB18 */
extern uint8_t   ladder_marked_up, ladder_marked_down;  /* 2964 2965 (typed const 0) */
extern uint8_t   machine_speed;                 /* 2966  PC/XT 2, AT 10              */
extern uint8_t   sprites[SPRITE_COUNT * SPRITE_REC];    /* 69EC */

/* ============================ data.c ======================================== */
extern const struct note   music_score[MUSIC_NOTES];
extern const struct note   beat_score[BEAT_NOTES];
extern const unsigned char editor_tiles[EDITOR_TILES + 1];
extern const unsigned char sprite_bits[SPRITE_BITS_SIZE];
extern const unsigned char pcm_dig[PCM_DIG_SIZE];
extern const unsigned char pcm_die[PCM_DIE_SIZE];
extern const unsigned char pcm_scream[PCM_SCREAM_SIZE];

/* ============================ main.c  (main program body) ===================== */
void load_sprites(int first, int last, int w1, int h1, int nbytes);
void select_wall_set(void);
void fill_music_tune(void);
void flush_key(void);

/* ============================ title.c ======================================= */
void title_and_menu(void);                      /* 0000:34AB */

/* ============================ player.c ====================================== */
void remove_used_ladder(void);                  /* 0000:0020 */
void collapse_bridge(void);                     /* 0000:024D */
void climb_up(void);                            /* 0000:0480 */
void climb_down(void);                          /* 0000:085C */
void walk_left(void);                           /* 0000:0CB9 */
void walk_right(void);                          /* 0000:1A2C */
void jump(void);                                /* 0000:278F */
void player_die(void);                          /* 0000:2F7A */

/* ============================ gamelib.c (game unit 08E2) ====================== */
void draw_status_number(int which);             /* 08E2:0118 */
void move_to_next_room(uint8_t *room, int16_t *x, int16_t *y);  /* 08E2:029B */
void move_dagger(void);                         /* 08E2:06C3 */
void check_room_change(void);                   /* 08E2:28F1 */
void check_pickup(void);                        /* 08E2:34E0 */
void enter_exit(void);                          /* 08E2:36D9 */
void draw_text(int col, int row, const char *s);/* 08E2:39BC */

/* ============================ mummy.c ======================================= */
void move_mummies(void);                        /* 08E2:0E48 */

/* ============================ editor.c (editor unit 0777) ====================== */
void stage_editor(void);                        /* 0777:01A7 */

/* ============================ graph.c (Graph unit + CGA.BGI emulation) ============== */
extern unsigned char screen[SCREEN_H * SCREEN_BPL];
void graph_init(void);
void graph_close(void);
void graph_present(void);
void graph_touch(void);
void graph_to_cga(unsigned char *dst, int n);
void graph_from_cga(const unsigned char *src, int n);
void graph_bios_scroll_up(int lines, int top, int left, int bottom, int right, int attr);
void graph_put_image(int x, int y, const unsigned char *img, int op);
void graph_set_color(int c);
void graph_line(int x1, int y1, int x2, int y2);
void graph_rectangle(int x1, int y1, int x2, int y2);
void graph_set_viewport(int x1, int y1, int x2, int y2, int clip);
void graph_clear_viewport(void);
void graph_clear_device(void);
void graph_dump(const char *name);
void graph_flash(int inverted);                 /* KVVGA only */
void graph_forget_moving(void);                 /* KVVGA only */

/* ============================ Background music ======================================= */
/* KV.EXE plays on the PC speaker from the timer interrupt like the original, so this does nothing.
   In KVVGA.EXE, musvgm.c plays it on the AdLib. */
enum { SONG_NONE, SONG_TITLE, SONG_GAME, SONG_CLEAR, SONG_DIE, SONG_OVER };
void music_play(int song);
void music_poll(void);

/* ============================ system.c (Crt/Dos/System unit emulation) ============== */
void system_init(void);
void system_shutdown(void);
void crt_delay(unsigned ms);
void crt_sound(uint16_t hz);
void crt_nosound(void);
int  crt_keypressed(void);
uint8_t crt_readkey(void);
void idle(void);
void hook_keyboard(int on);
void hook_timer(int on);
int  timer_is_hooked(void);
void pcm_play(const unsigned char *bits, int nbytes, int paced);
uint16_t pascal_random(uint16_t n);
uint8_t machine_id(void);
void runtime_error(int code) __attribute__((noreturn));

#endif
