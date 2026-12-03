/* ============================================================================
 *  BONG BONG  -  [Bong Bong] (1989)  Programed By Lee T.K. / Yonsei COMSCI
 * ----------------------------------------------------------------------------
 *  A C translation of the disassembled BONGBONG.EXE (32,064 bytes).
 *
 *  The original is a 16-bit real-mode DOS program written in Borland **Turbo Pascal**
 *  (all strings are length-prefixed Pascal strings, and the Graph(BGI)/Crt/System
 *   units are called with far calls).  Display: BGI CGA driver, 320x200.
 *
 *  Executable layout (offsets in the image after the MZ header)
 *      0x0000..0x268F  main program: game code + Pascal string constants  <- this file
 *      0x2690 (seg 0269)  Dos unit    (GetTime/SetTime)
 *      0x2710 (seg 0271)  Crt unit    (Sound/NoSound/Delay/ReadKey/KeyPressed)
 *      0x2D30 (seg 02D3)  Graph unit  (BGI)
 *      0x60D0 (seg 060D)  System unit (runtime)
 *  Entry point CS:IP = 0000:2602 = main() below.
 *
 *  The original has no symbols.  Functions were given new names that describe what
 *  they do, with the original offset noted above each (also see the [Function list] table below).
 *  Globals were likewise named after their role (player_col, stage, score ...),
 *  and each declaration keeps its original DS offset in a comment.
 *  Compiler-inserted stack checks (@StackCheck) and I/O result checks (@IOCheck) were removed.
 *
 *  The Turbo Pascal Graph(BGI)/Crt/Dos/System routines are reimplemented for djgpp
 *  in tp.h / tp.c (djgpp runs in protected mode, so the BGI drivers cannot be used).
 *
 *  NOTE: this file is the **smooth-motion edition** of bongbong.c.
 *    Game logic (cell coordinates, collision checks, timing) is kept exactly
 *    as in the original; only the drawing changed - everything is drawn to a
 *    back buffer and shown at once (no flicker), and moving things slide pixel by pixel to their target cell (no jerky steps).
 *    The faithful edition remains unchanged in bongbong.c.
 *      make -f bongbong.mak smooth   - builds BONGS.EXE
 * ========================================================================== */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tp.h"

/* ============================ Global variables ==============================
   (the original has no symbols, so these were known only by DS offset; offsets are kept in comments) */

FILE_T  file_sprites;        /* 0x028C  16X16.DAT file variable */
FILE_T  file_stages;         /* 0x038C  B_ST.DAT file variable */

void  * sprite[128];         /* 0x0488  buffer pointers for the 42 16x16 images [1..42]
                                (the original had 43 slots.  Enlarged so that
                                 tail-wag and body-wiggle variants can be added from 43 on.
                                 43..52 are the new food images for stages 11-20) */

/* [Not in original] Slots for the 10 new food images used in stages 11-20.
   Filled from 16X16B.DAT.  If the file is missing, the original 10 are reused as before. */
#define TITLE_VGM  "BB00.VGM"     /* [Not in original] title screen AdLib tune */
#define STAGE_VGM  "BB01.VGM"     /* [Not in original] in-game AdLib tune (loops) */
#define OVER_VGM   "BB03.VGM"     /* [Not in original] game over AdLib tune */
#define CLEAR_VGM  "BB02.VGM"     /* [Not in original] stage clear fanfare */
#define END_VGM    "BB04.VGM"     /* [Not in original] ending tune after clearing all 20 stages */
#define FALL_VGM   "BB05.VGM"     /* [Not in original] falling "wheee~" */
#define HISCORE_VGM "BB06.VGM"    /* [Not in original] high score screen tune (loops) */
#define CONT_VGM   "BB07.VGM"     /* [Not in original] continue screen tune (loops) */
#define NEWFOOD_BASE  0x2b       /* 43 */
#define NEWFOOD_N     10
int     new_food_ok;             /* were all 10 new food images loaded? */
int     sprite_size;         /* 0x0534  byte size of one image */
#define SPR_FLOOR  sprite[4]    /* 0x0498  floor tile    */
#define SPR_LIFE   sprite[14]   /* 0x04C0  life icon     */

/* The original had 10 stages, hence [2700].  Enlarged along with the move to 20 stages.
   (largest index needed = 20*240 + 20*12 + 12 = 5052) */
int     map_cur[5100];       /* 0x033C  current tile map  [stage*240 + col*12 + row] */
int     map_orig[5100];      /* 0x15FC  original tile map (for stage restart) */

int     graph_driver;        /* 0x0286  InitGraph driver */
int     graph_mode;          /* 0x0288  InitGraph mode */
byte    last_key;            /* 0x028A  last key read */

int     stage;               /* 0x2AE4  current stage 1..10 */
int     round_no;            /* 0x2AE6  stage number shown on the right of the screen.
                                In the original stages cycled endlessly so this was a running count,
                                but in the Korean edition, which ends at stage 20, it equals stage */
int     lives;               /* 0x2AE8  lives left (starts at 3, 0 = game over) */
long    score;               /* 0x2B94  score (longint) */
long    hi_score;            /* 0x2B90  high score (longint, initially 30000) */
int     time_left;           /* 0x2B8E  time left (counts down from 100) */

int     food_tile;           /* 0x2AEA  food tile number for this round (0x12..0x1B) */
int     food_left[22];       /* 0x2AB4  food left per stage  (original [12]) */
int     food_total[22];      /* 0x2AC8  total food per stage (original) (original [12]) */
int     stage_param[88];     /* array base 0x2AE2, data starts at 0x2AEC.  Per-stage
                                enemy speed [stage*4+i]  (original [48]) */

int     player_col;          /* 0x2B82  player column 1..20 */
int     player_row;          /* 0x2B84  player row 1..12 */
int     player_sprite;       /* 0x2AE0  player pose (image number) */
int     move_dir;            /* 0x2B8C  player move direction -1 left / 0 still / +1 right */

/* 4 enemies (index 1..4) */
/* The original has 4 enemies (1..4, one each on rows 11/8/5/2).  From stage 11
   on, 5..8 are also used so that two appear per row - 5 shares row with 1, 6 with 2,
   and so on, with the same speed as its partner.  But it starts from the
   opposite side, heading the opposite way. */
#define ENEMY_MAX   8
#define ENEMY_ROW2_COL 14        /* column where the second group starts.
                                    Starting at column 10 (the middle) made the two
                                    mirror each other, always meeting and parting in the middle.
                                    Starting at column 14 shifts the meeting point to one side
                                    so they sweep the whole row evenly. */

int     enemy_col[ENEMY_MAX + 1];        /* 0x2B4A  enemy column */
int     enemy_row[ENEMY_MAX + 1];        /* 0x2B52  enemy row - 11/8/5/2 */
int     enemy_dir[ENEMY_MAX + 1];        /* 0x2B3A  enemy direction (+1/-1) */
int     enemy_sprite[ENEMY_MAX + 1];     /* 0x2B5A  enemy sprite number */
double  enemy_last_move[ENEMY_MAX + 1];  /* 0x2B5E  time of last move
                                            (6-byte real in the original) */

/* Moving platform */
int     platform_col;        /* 0x2B86  moving platform column */
int     platform_row;        /* 0x2B88  moving platform row */
int     platform_dir;        /* 0x2B8A  platform direction */
int     platform_sprite;     /* 0x2AE2  current image number of the moving platform */
byte    platform_on;         /* 0x2BA0  is the moving platform alive */
byte    platform_phase;      /* 0x2BA1  platform animation phase */
double  platform_last_move;  /* 0x2B7C  time the platform last moved (6-byte real) */

int     now_sec;             /* 0x2B9A  current time - seconds    (GetTime) */
int     now_csec;            /* 0x2B9C  current time - 1/100 sec  (GetTime) */
byte    stage_cleared;       /* 0x2B9E  stage clear flag */
byte    player_dead;         /* 0x2B9F  death flag */
byte    quit_flag;           /* 0x2BA6  program exit flag */

/* ===== [Function list]  name <-> original offset ==========================
     LoadSprites       0x000A   load 42 sprites from 16X16.DAT
     LoadStageData     0x01DC   load 10 stages from B_ST.DAT
     GridToPixel       0x03CC   grid -> pixel ((n-1)*16)
     DrawTile          0x03EF   draw a sprite in a grid cell
     DrawTitleRow      0x0430   title character row
     TitleScreen       0x0500   title screen + melody
     DrawStage         0x07DB   restore the stage and redraw everything
     DrawStatusBar     0x09D2   bottom status bar frame
     FormatNumber      0x0A2F   longint -> 6-digit string
     UpdateActors      0x0B12   every frame: move 4 enemies + platform, count down time
     DelayAnimated     0x0EAC   wait while keeping enemies moving
     EatFood           0x0F06   pick up food (+100, check for clear)
     EatBonus          0x1033   pick up bonus (+500/+1000)
     SpawnPlatform     0x11D1   create the moving platform
     FallAndDie        0x1289   4-frame fall, then die
     CheckCurrentCell  0x1358   check the current cell -> dispatch to the right handler
     JumpMove          0x14BF   jump / diagonal move up
     LandLeft          0x1927   land down-left
     LandRight         0x1A87   land down-right
     ClimbUp           0x1BE7   climb up the ladder
     WalkLeft          0x1C84   walk left
     WalkRight         0x1D18   walk right
     ClimbDown         0x1DBD   climb down the ladder
     HandleKey         0x1E5B   key input handling
     StartNewGame      0x1ECB   new game init (3 lives / score 0 / time 100)
     DeathAnim         0x1FDC   death animation + lives -1
     RestartStage      0x20BC   restart the stage from its initial state
     HandleDeath       0x22CB   death handling
     StageClear        0x2309   clear -> next round + time bonus
     GameLoop          0x24D8   main loop of one game
     ResetGame         0x2540   reset game state
     GameOverScreen    0x2579   GAME OVER screen
     main              0x2602   program body
   ====================================================================== */


/* ============================================================================
   [Not in original]  Layer that moves things pixel by pixel
   ----------------------------------------------------------------------------
   The original worked per cell (16 pixels): "erase with the original tile, then draw in the new cell".
   So movement jumped 16 pixels at a time and flickered between the erase and the draw.

   Here,
     - game logic (cell coordinates player_col/enemy_col..., collisions, timing) is untouched,
     - only the on-screen position slides toward the target cell in proportion to time,
     - the background (tiles/text) is kept on a background page and each frame only the
       sprite footprints are restored (GfxRestoreRect).  So no eraser marks are visible.

   AcMove(id, col, row, image, ms)  changes the target cell and arrives within ms
   AcPut (id, col, row, image)      places it in that cell at once, no interpolation
   AcSprite / AcHide / AcReset
   ========================================================================== */


/* ============================================================================
   [Not in original]  Giving sprites depth
   ----------------------------------------------------------------------------
   The original has only CGA's 4 colors (0 black / 1 cyan / 2 magenta / 3 white).  The screen is
   already VGA mode 13h (256 colors), so 4 shades from dark to bright are added to the palette
   for each color, and edges of sprites are shaded after loading.

       top-left corner   -> brightest      (light is assumed to come from the top left)
       top/left edge     -> bright
       bottom/right      -> dark
       interior          -> original color

   Outside the box counts as "solid".  That way tiles placed side by side, like
   platforms, don't get a vertical seam every 16 pixels.
   ========================================================================== */

/* ---- A different color for each sprite ----------------------------------------
   The original screen has only cyan/magenta, so all ten foods are the same magenta.
   With VGA 256 colors, each sprite kind gets a theme ("which part is painted what color"),
   and each theme takes 3 colors x 4 shades = 12 palette slots.
   Platforms, ladders and text keep the original colors; only things that were dull,
   like food and pots, get their own colors. */

#define TH_N     19
#define TH_BASE  16                         /* palette 16 onward, 19*12=228 slots */
#define SH(t, c, k)  (TH_BASE + (t) * 12 + ((c) - 1) * 4 + (k))

/* RGB of color 1 / color 2 / color 3 for each theme (VGA DAC 0..63) */
static const unsigned char theme_rgb[TH_N][9] = {
/*  0 original (platform/ladder)*/ { 21,63,63,  63,21,63,  58,58,58 },
/*  1 raccoon (orange)          */ { 44, 6, 0,  60,28,10,  60,56,44 },
                       /* The three colors are ears/nose, body, belly.
                          In the original CGA the body was magenta, ears and nose cyan, the belly white
                          - drawn that way because there were only four colors.
                          Here it is dark red ears/nose + orange body + cream belly,
                          closer to a real raccoon dog.  It also stands apart from the enemies (purplish)
                          and platforms (cyan).  ShadeRamp builds the 4 shades from these three
                          colors automatically. */
/*  2 enemy (purplish)          */ { 26,52,63,  48,18,63,  56,56,56 },
/*  3 cherry                    */ { 22,52,20,  58,10,20,  58,58,58 },
/*  4 carrot                    */ { 24,54,22,  63,32, 6,  58,58,58 },
/*  5 apple                     */ { 24,52,20,  60,12,14,  58,58,58 },
/*  6 banana                    */ { 30,50,18,  56,42, 8,  61,50, 8 },
/*  7 grapes                    */ { 28,52,22,  36,16,58,  58,58,58 },
/*  8 ice cream                 */ { 52,36,16,  63,36,48,  60,52,34 },
/*  9 hot dog                   */ { 58,20,14,  56,38,18,  60,56,44 },
/* 10 watermelon                */ { 18,50,20,  58,14,26,  58,58,58 },
/* 11 cake                      */ { 26,52,24,  62,24,40,  62,60,50 },
/* 12 pineapple                 */ { 26,52,20,  58,40, 8,  62,52,16 },
/* 13 bonus pot (gold)          */ { 30,60,60,  60,42,10,  62,60,46 },
/* 14 +500 / +1000 marker       */ { 63,58,24,  63,44,12,  63,63,50 },
/* 15 moving platform           */ { 24,58,63,  52,30,63,  58,58,58 },
/* 16 deadly pillar (ivory)     */ { 30,60,63,  63,30,30,  60,56,48 }
,
/* 17 chestnut/mushroom (brown)*/ { 30,18, 8,  50,32,14,  62,56,42 },
/* 18 eggplant (purple)       */ { 24,52,20,  30,10,48,  52,34,63 }
};

/* sprite number -> theme number  (slot 0 is unused) */
static const unsigned char spr_theme[53] = {
     0,
/*  1 empty       */ 0,
/*  2..5 platform */ 0, 0, 0, 0,
/*  6 ladder      */ 0,
/*  7 deadly pillar*/ 16,
/*  8,9 enemy     */ 2, 2,
/* 10..17 player  */ 1, 1, 1, 1, 1, 1, 1, 1,
/* 18 cherry      */ 3,
/* 19 carrot      */ 4,
/* 20 apple       */ 5,
/* 21 banana      */ 6,
/* 22 grapes      */ 7,
/* 23 ice cream   */ 8,
/* 24 hot dog     */ 9,
/* 25 watermelon  */ 10,
/* 26 cake        */ 11,
/* 27 pineapple   */ 12,
/* 28,29,30 pot   */ 13, 13, 13,
/* 31..34 score   */ 14, 14, 14, 14,
/* 35..38 platform*/ 15, 15, 15, 15,
/* 39..42 falling */ 1, 1, 1, 1
,
/* --- 10 new foods for stages 11-20 (16X16B.DAT) --- */
/* 43 strawberry  */ 3,
/* 44 orange      */ 4,
/* 45 lemon       */ 12,
/* 46 pear        */ 6,
/* 47 peach       */ 11,
/* 48 kiwi        */ 10,
/* 49 lime        */ 5,
/* 50 mangosteen  */ 18,
/* 51 sapodilla   */ 17,
/* 52 papaya      */ 9
};

static void ShadeRamp(int t, int c, int r, int g, int b)
{
    /* k0 dark / k1 original color / k2 bright / k3 very bright */
    SetPaletteEntry(SH(t, c, 0), r * 40 / 100, g * 40 / 100, b * 40 / 100);
    SetPaletteEntry(SH(t, c, 1), r, g, b);
    SetPaletteEntry(SH(t, c, 2), r + (63 - r) * 30 / 100,
                                 g + (63 - g) * 30 / 100,
                                 b + (63 - b) * 30 / 100);
    SetPaletteEntry(SH(t, c, 3), r + (63 - r) * 62 / 100,
                                 g + (63 - g) * 62 / 100,
                                 b + (63 - b) * 62 / 100);
}

/* Is (x,y) empty?  Outside the box to the left/right counts as "solid"
   (so tiles placed side by side, like platforms, get no vertical seam every 16 pixels).
   Outside above/below counts as "empty" (a platform flush against the top of a cell
   still needs a lit top edge). */
static int sh_empty(const unsigned char *src, int x, int y)
{
    if (x < 0 || x > 15) return 0;              /* outside left/right = solid */
    if (y < 0 || y > 15) return 1;              /* outside above/below = empty */
    return src[y * 16 + x] == 0;
}

#define SPR_BLACK 249            /* black inside sprites (pupils) - not transparent */

/* [Not in original] Fill empty pixels "inside" an image with real black.
   The original is CGA 4-color and drew pupils and mouths in color 0 (black), but here color 0
   is used as "transparent" (TransPut), so the background shows through there - the eyes
   look like holes, and standing on a platform the platform shows through the eyes.
   Only color 0 reachable by flood fill from the border is truly outside (transparent); color 0
   that is not reached is inside the image and is painted black. */
static void FillHoles(unsigned char *buf)
{
    unsigned char *px = buf + 4;
    unsigned char seen[16 * 16];
    int st[16 * 16], sp = 0, i, k;

    memset(seen, 0, sizeof seen);
    for (i = 0; i < 16; i++) {                   /* start from the four edges */
        int e[4];
        e[0] = i;  e[1] = 15 * 16 + i;  e[2] = i * 16;  e[3] = i * 16 + 15;
        for (k = 0; k < 4; k++)
            if (!px[e[k]] && !seen[e[k]]) { seen[e[k]] = 1; st[sp++] = e[k]; }
    }
    while (sp > 0) {
        int p = st[--sp], x = p & 15, y = p >> 4;
        if (x >  0 && !px[p - 1]  && !seen[p - 1])  { seen[p - 1]  = 1; st[sp++] = p - 1;  }
        if (x < 15 && !px[p + 1]  && !seen[p + 1])  { seen[p + 1]  = 1; st[sp++] = p + 1;  }
        if (y >  0 && !px[p - 16] && !seen[p - 16]) { seen[p - 16] = 1; st[sp++] = p - 16; }
        if (y < 15 && !px[p + 16] && !seen[p + 16]) { seen[p + 16] = 1; st[sp++] = p + 16; }
    }
    for (i = 0; i < 16 * 16; i++)
        if (!px[i] && !seen[i]) px[i] = SPR_BLACK;
}

/* Only things drawn transparently (raccoon, ducks) get their inside filled.  Platforms,
   ladders and food are stamped whole onto the background, so there is no need. */
static int SprIsActor(int i)
{
    return (i == 8 || i == 9)                    /* duck */
        || (i >= 0x0a && i <= 0x11)              /* raccoon's eight poses */
        || (i >= 0x1f && i <= 0x22)              /* eating poses */
        || (i >= 0x27 && i <= 0x2a);             /* falling */
}

static void ShadeOne(unsigned char *buf, int t)
{
    unsigned char src[16 * 16];
    int x, y;

    memcpy(src, buf + 4, sizeof src);           /* first 4 bytes are width/height */

    for (y = 0; y < 16; y++) {
        for (x = 0; x < 16; x++) {
            int c = src[y * 16 + x];
            int up, lf, dn, rt, thick, k;

            if (c == 0 || c > 3) continue;      /* empty / already painted: leave as is */

            up = sh_empty(src, x, y - 1);
            lf = sh_empty(src, x - 1, y);
            dn = sh_empty(src, x, y + 1);
            rt = sh_empty(src, x + 1, y);

            /* Thin lines 1-2 pixels wide (empty on both sides) get no shading.
               Shading them would smear the original drawing and make it hard to read. */
            thick = (!dn && !rt);

            if (thick && (up || lf))
                k = 3;                          /* top/left edge of a thick blob */
            else if (thick && (sh_empty(src, x, y - 2) || sh_empty(src, x - 2, y)))
                k = 2;                          /* the row just inside it */
            else if (!up && !lf && (dn || rt))
                k = 0;                          /* bottom/right edge */
            else
                k = 1;                          /* interior / thin line - original color */

            buf[4 + y * 16 + x] = (unsigned char)SH(t, c, k);
        }
    }
}

/* Dust colors (uses free slots after 16..219 used by the themes) */
#define DUST_C1 244              /* dust - light gray */
#define DUST_C2 245              /* dust - dark gray */
#define SCORE_C1 247             /* floating score - bright yellow */
#define SCORE_C2 248             /* floating score - when fading */
#define SPARK_C 246              /* item sparkle - white */

static void ShadeSprites(void)
{
    int t, i;

    SetPaletteEntry(DUST_C1, 48, 48, 48);        /* light gray */
    SetPaletteEntry(DUST_C2, 26, 26, 26);        /* dark gray */
    SetPaletteEntry(SCORE_C1, 63, 60, 24);       /* floating score - yellow */
    SetPaletteEntry(SCORE_C2, 40, 34,  8);       /* that score as it fades */
    SetPaletteEntry(SPARK_C, 63, 63, 63);        /* sparkle (white) */
    SetPaletteEntry(SPR_BLACK, 0, 0, 0);         /* pupils - real black */

    for (t = 0; t < TH_N; t++)
        for (i = 0; i < 3; i++)
            ShadeRamp(t, i + 1, theme_rgb[t][i*3], theme_rgb[t][i*3+1], theme_rgb[t][i*3+2]);

    for (i = 1; i <= NEWFOOD_BASE + NEWFOOD_N - 1; i++)
        if (sprite[i]) {
            if (SprIsActor(i)) FillHoles((unsigned char *)sprite[i]);
            ShadeOne((unsigned char *)sprite[i], spr_theme[i]);
        }
}

/* [Not in original] Number of enemies in this stage, and the speed of enemy i.
   From stage 11 on, two appear per floor. */
#define ENEMY_N()   ((stage > 10) ? ENEMY_MAX : 4)
#define ENEMY_SLOW_NUM 2         /* with two per floor, slow them to 2/3 speed */
#define ENEMY_LOSS     1         /* the one step per second the original dropped */
#define ENEMY_SLOW_DEN 3

/* Speed of enemy i (cells per second).  A pair uses the same value from B_ST.DAT,
   but two sweeping one floor is too tight, so they are made a little slower. */
static int ENEMY_SPEED(int i)
{
    int v = stage_param[stage * 4 + ((i - 1) & 3) + 1];
    if (v == 0) return 0;                    /* no enemy on that floor */
    if (stage > 10) {
        v = v * ENEMY_SLOW_NUM / ENEMY_SLOW_DEN;
        if (v < 1) v = 1;
    }
    /* [Matching original speed] The original dropped one step every second, so it
       walked about one cell slower than the listed speed (speed 2 = 1 cell/s, speed 5 = 4 cells/s...).
       The step-dropping habit has been fixed - otherwise they dither in place -
       so one cell is subtracted from the speed to keep the speed seen on screen.
       Set ENEMY_LOSS to 0 to run at exactly the speed listed in B_ST.DAT. */
    v -= ENEMY_LOSS;
    if (v < 1) v = 1;
    return v;
}

/* Time (ms) for the player to move one cell.  Matched to the time the original
   spends on that action (two DelayAnimated calls = about 74ms, etc.).  The sprite
   slides pixel by pixel the whole time, so there is no stop-and-jump feel. */
/* [Not in original] Status bar position.  Re-laid out because Korean labels are 12 pixels.
   Floor tiles use only the top 8 rows of a cell, so below y 184 is empty. */
#define STAGE_MAX  20        /* number of stages in B_ST.DAT (original: 10) */

#define HUD_Y       186
/* Positions chosen to center it on screen.  A Korean glyph is 12 pixels and a digit 6,
   so the total width is 292 with a 14-pixel margin on each side. */
#define HUD_HI_X     14      /* "best" label    14..38   */
#define HUD_HIN_X    44      /* high score, 6 digits 44..80   */
#define HUD_SC_X     94      /* "score" label   94..118  */
#define HUD_SCN_X   124      /* score, 6 digits 124..160  */
#define HUD_TM_X    174      /* "time" label   174..198  */
#define HUD_TMN_X   204      /* time left, 3 digits 204..222  */
#define HUD_ST_X    236      /* "stage" label  236..248  */
#define HUD_STN_X   254      /* stage no., 2 digits 254..266  */
#define HUD_LIFE_X  280      /* lives icon      280..296  */
#define HUD_LV_X    300      /* lives count     300..306  */
#define NUM_W         6      /* width of one digit */

#define WALK_MS   88          /* walk : DelayAnimated(0x19) x 2 */
/* One ladder cell.  The original is the same as walking (DelayAnimated(0x19) x 2).
   To try it slower, scale these two numbers by the same ratio.  But the slower it gets,
   the worse the demo play (D) autopilot does - its safety check compares "time until the duck arrives"
   with "time to escape by ladder".  Up to double (0x32/176) it still
   clears all 20 stages if DEMO_STUCK_MS is 45 s and the pathfinding ladder cost is 176. */
#define CLIMB_DELAY 0x19
#define CLIMB_MS   88
#define DIAG_MS   78          /* diagonal : DelayAnimated(0x25) */
#define HOP_MS   110          /* jump in place : DelayAnimated(0x32) */

#define A_PLAYER    0
#define A_PLATFORM  (ENEMY_MAX + 1)
#define A_N         (ENEMY_MAX + 2)   /* 0 player, 1..8 enemies, 9 platform */
#define FP          256L           /* screen coordinates are 1/256-pixel fixed point */

static struct {
    int  on;                       /* visible? */
    int  spr;                      /* image number */
    long x, y;                     /* position currently drawn (x256) */
    long tx, ty;                   /* target position (x256) */
    long vx, vy;                   /* pixels per second (x256), always >= 0 */
    int  ox, oy, drawn;            /* position drawn in the previous frame */
} act[A_N];

static long render_last_ms = 0;

static void DustClear(void);
static void SparkClear(void);
static void ScoreClear(void);

static void AcReset(void)
{
    int i;
    for (i = 0; i < A_N; i++) { act[i].on = 0; act[i].drawn = 0; }
    DustClear();
    SparkClear();
    ScoreClear();
}

static void AcMove(int id, int col, int row, int spr, int ms)
{
    long tx = (long)(col - 1) * 16 * FP;
    long ty = (long)(row - 1) * 16 * FP;
    long dx, dy;

    act[id].spr = spr;
    if (!act[id].on) {                       /* when it first appears, start in place */
        act[id].on = 1;
        act[id].x = tx; act[id].y = ty;
    }
    act[id].tx = tx; act[id].ty = ty;
    if (ms < 1) ms = 1;
    dx = tx - act[id].x; if (dx < 0) dx = -dx;
    dy = ty - act[id].y; if (dy < 0) dy = -dy;
    act[id].vx = dx * 1000L / ms;
    act[id].vy = dy * 1000L / ms;
}

static void AcPut(int id, int col, int row, int spr)
{
    act[id].on  = 1;
    act[id].spr = spr;
    act[id].x = act[id].tx = (long)(col - 1) * 16 * FP;
    act[id].y = act[id].ty = (long)(row - 1) * 16 * FP;
    act[id].vx = act[id].vy = 0;
}

static void AcSprite(int id, int spr) { act[id].spr = spr; }
static void AcHide(int id)            { act[id].on = 0; }

static void ac_step(long *cur, long tgt, long vel, int dt)
{
    long d = tgt - *cur;
    long s;
    if (d == 0) return;
    s = vel * dt / 1000L;
    if (s <= 0) { *cur = tgt; return; }      /* speed 0: just arrive */
    if (d > 0) { *cur += s; if (*cur > tgt) *cur = tgt; }
    else       { *cur -= s; if (*cur < tgt) *cur = tgt; }
}

/* ---- Walking look + tail wag ---------------------------------------------
   The original has a "walking pose" drawn (0x0b / 0x0f - a crouched image), yet
   uses it only briefly in diagonal jumps and not when walking.  So the image just
   slides along unchanged.

     1) While moving, alternate standing pose <-> walking pose every 90ms.
        These are images from the original, so the walking is obvious at a glance.
     2) On top of that, wag the tail slightly.  The tail is a tall blob behind the body;
        two variants are made by keeping the root (bottom) fixed and shifting (shear) more
        toward the top, and they cycle left-middle-right-middle
        (one step per WAG_MS - about two swishes per second).
        Inside a 16x16 box, shifting more than one pixel makes the tail look clipped or
        detached from the body, so the amplitude is one pixel.
        It wags while standing too - wagging only while walking is not noticeable since a step is short.
   The body itself is not moved by a single pixel. */

#define TAIL_PH   4                              /* number of variants to build */
#define WAG_MS  120      /* one tail step (eight steps = one round trip) */
#define POSE_MS  90      /* interval between walking pose changes (about once per step) */

/* The side-view tail is "rotated" about its root.  Tilting (shear) or shifting makes it
   look like the tail slides back and forth on the body, but rotating it whole about a fixed root
   makes the tip trace an arc, so it looks like it is sweeping side to side.
   Angles are given as 1/256 fixed-point sin/cos (about -22, -11, +11, +22 degrees). */
static const short TAIL_COS[TAIL_PH] = { 237, 251, 251, 237 };
static const short TAIL_SIN[TAIL_PH] = { -96, -49,  49,  96 };
/* The ladder pose (back view) is simply shifted left/right */
static const signed char TAIL_DH[TAIL_PH] = { -1, -1, 1, 1 };
/* Display order.  -1 means the original image */
static const signed char WAG_SEQ[8] = { -1, 1, 0, 1, -1, 2, 3, 2 };

/* base : original image number
   c0..c1, r0..r1 : rectangle containing the tail
   tip_right : 1 if the tail is on the right (root position and shift direction are flipped)
   rot       : 1 = rotate about the root (side view), 0 = shift left/right (ladder)

   The ladder pose is seen from behind, so screen left/right is the real left/right, and the tail
   hangs down between the two legs.  So only then is it shifted sideways. */
#define TAILSRC_N 5
static const struct {
    unsigned char base, c0, c1, r0, r1, tip_right, rot;
} TAILSRC[TAILSRC_N] = {
    { 0x0a, 11, 15,  6, 15, 1, 1 },   /* standing facing left  - tail on the right */
    { 0x0b, 11, 15,  7, 15, 1, 1 },   /* walking left     */
    { 0x0e,  0,  4,  6, 15, 0, 1 },   /* standing facing right - tail on the left  */
    { 0x0f,  0,  4,  7, 15, 0, 1 },   /* walking right    */
    { 0x0d,  6,  9,  8, 15, 1, 0 }    /* ladder (seen from behind) */
};

static unsigned char tail_var[43][TAIL_PH];      /* original number -> variant number */
static int extra_next = NEWFOOD_BASE + NEWFOOD_N;/* slot where built images go */

/* Rounded division (symmetric for negatives too) */
static int div_round(int num, int den)
{
    return (num >= 0) ? (num + den / 2) / den : -((-num + den / 2) / den);
}

static void MakeTailFrames(void)
{
    int t, k, x, y;

    for (t = 0; t < TAILSRC_N; t++) {
        int b    = TAILSRC[t].base;
        int c0   = TAILSRC[t].c0, c1 = TAILSRC[t].c1;
        int r0   = TAILSRC[t].r0, r1 = TAILSRC[t].r1;
        int span = r1 - r0 + 1;
        int sgn  = TAILSRC[t].tip_right ? 1 : -1;
        int rot  = TAILSRC[t].rot;
        int px   = TAILSRC[t].tip_right ? c0 : c1;   /* tail root (pivot) */
        int py   = r1 - 1;
        unsigned char *src = (unsigned char *)sprite[b];

        if (!src) continue;

        for (k = 0; k < TAIL_PH; k++) {
            unsigned char *out = (unsigned char *)malloc((size_t)sprite_size);
            if (!out) return;
            memcpy(out, src, (size_t)sprite_size);

            /* 1) clear where the tail was */
            for (y = r0; y <= r1; y++)
                for (x = c0; x <= c1; x++)
                    out[4 + y * 16 + x] = 0;

            if (rot) {
                /* 2a) rotate about the root.  Each result pixel is traced back to its
                       source position, so no holes appear. */
                int co = TAIL_COS[k], si = TAIL_SIN[k] * sgn;
                for (y = r0 - 3; y <= r1; y++) {
                    for (x = c0 - 3; x <= c1 + 2; x++) {
                        int u, v, sx, sy, c;
                        if (x < 0 || x > 15 || y < 0 || y > 15) continue;
                        u = x - px; v = y - py;
                        sx = px + div_round( co * u - si * v, 256);
                        sy = py + div_round( si * u + co * v, 256);
                        if (sx < c0 || sx > c1 || sy < r0 || sy > r1) continue;
                        c = src[4 + sy * 16 + sx];
                        if (c) out[4 + y * 16 + x] = (unsigned char)c;
                    }
                }
            } else {
                /* 2b) root fixed, shifted further sideways toward the tip (bottom) */
                for (y = r0; y <= r1; y++) {
                    int dx = div_round(sgn * TAIL_DH[k] * (y - r0 + 1), span);
                    for (x = c0; x <= c1; x++) {
                        int c  = src[4 + y * 16 + x];
                        int nx = x + dx;
                        if (c && nx >= 0 && nx < 16)
                            out[4 + y * 16 + nx] = (unsigned char)c;
                    }
                }
            }

            sprite[extra_next] = out;
            tail_var[b][k] = (unsigned char)extra_next;
            extra_next++;
        }
    }
}

/* ---- Eye blink -----------------------------------------------------------
   The raccoon's eye is a white (color 3) with a black pupil inside.  The white
   pixels in the upper half of the uncolored image are located to find the eyes,
   and when blinking that area is covered with skin color and a dark line is drawn across the middle.
   It is drawn over the already-stamped image instead of being a separate image, so no image
   is needed for every (walking pose x tail step) combination. */

#define BLINK_PERIOD 3400        /* once every this many ms */
#define BLINK_LEN     110        /* time the eyes stay closed (ms) */

static struct { unsigned char on, x0, y0, x1, y1; } eyebox[43];

static void FindEyes(void)       /* must be called before ShadeSprites */
{
    static const unsigned char list[6] = { 0x0a, 0x0b, 0x0c, 0x0e, 0x0f, 0x10 };
    int i, x, y;

    for (i = 0; i < 6; i++) {
        int b = list[i];
        unsigned char *p = (unsigned char *)sprite[b];
        int x0 = 99, y0 = 99, x1 = -1, y1 = -1;

        if (!p) continue;
        for (y = 0; y < 8; y++) {             /* the face is in the upper half */
            for (x = 0; x < 16; x++) {
                if (p[4 + y * 16 + x] != 3) continue;
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
        }
        if (x1 < 0) continue;                 /* eyes are not visible in the ladder pose */
        eyebox[b].on = 1;
        eyebox[b].x0 = (unsigned char)x0; eyebox[b].y0 = (unsigned char)y0;
        eyebox[b].x1 = (unsigned char)x1; eyebox[b].y1 = (unsigned char)y1;
    }
}

static int EyesShut(long ms)
{
    return (ms % BLINK_PERIOD) < BLINK_LEN;
}

static void DrawClosedEye(int pose, int sx, int sy)
{
    int x, y, mid;
    if (pose < 0 || pose > 42 || !eyebox[pose].on) return;
    mid = (eyebox[pose].y0 + eyebox[pose].y1 + 1) / 2;
    for (y = eyebox[pose].y0; y <= eyebox[pose].y1; y++)
        for (x = eyebox[pose].x0; x <= eyebox[pose].x1; x++)
            PutPixel(sx + x, sy + y, (y == mid) ? SH(1, 2, 0) : SH(1, 2, 1));
}

/* While moving: standing pose <-> walking pose (images from the original) */
static int WalkPose(int spr, long ms)
{
    if (!(((ms / POSE_MS) & 1))) return spr;
    if (spr == 0x0a) return 0x0b;
    if (spr == 0x0b) return 0x0a;
    if (spr == 0x0e) return 0x0f;
    if (spr == 0x0f) return 0x0e;
    return spr;
}

/* plus a one-pixel tail wag on top */
static int TailWag(int spr, long ms)
{
    int k;
    if (spr < 0 || spr > 42 || !tail_var[spr][0]) return spr;
    k = WAG_SEQ[(int)((ms / WAG_MS) & 7)];
    return (k < 0) ? spr : tail_var[spr][k];
}

/* ---- Enemy (worm) body wiggle --------------------------------------------
   The enemy also has only two images (left, right), so it just slides.
   The head (top 5 rows) is kept and the body rows are shifted left/right by one pixel each,
   building four variants in which a wave flows downward; they are shown in turn. */

#define WAVE_PH  4
static const signed char WAVE_TAB[8] = { 0, 1, 1, 0, 0, -1, -1, 0 };
static unsigned char wave_var[43][WAVE_PH];

#define WAVE_R0  6                                /* first body row */
#define WAVE_R1 14

static void MakeWaveFrames(void)
{
    static const unsigned char base[2] = { 8, 9 };   /* the two enemy images */
    int t, ph, x, y;

    for (t = 0; t < 2; t++) {
        int b = base[t];
        if (!sprite[b]) continue;
        for (ph = 0; ph < WAVE_PH; ph++) {
            unsigned char *src = (unsigned char *)sprite[b];
            unsigned char *out = (unsigned char *)malloc((size_t)sprite_size);
            if (!out) return;
            memcpy(out, src, (size_t)sprite_size);
            for (y = WAVE_R0; y <= WAVE_R1; y++) {
                int dx = WAVE_TAB[((y - WAVE_R0) + ph * 2) & 7];
                for (x = 0; x < 16; x++) {
                    int sx = x - dx;
                    out[4 + y * 16 + x] =
                        (sx >= 0 && sx < 16) ? src[4 + sx + y * 16] : 0;
                }
            }
            sprite[extra_next] = out;
            wave_var[b][ph] = (unsigned char)extra_next;
            extra_next++;
        }
    }
}

/* ---- Alternating arms and legs on ladders ----------------------------------
   The original has only one ladder pose (0x0d), so climbing just slid the same image
   up and down.  Two images are made, each with one hand and the opposite foot raised
   by a pixel, and used alternately each cell climbed.  Left hand up goes with right foot,
   right hand up with left foot, so it looks like real ladder climbing.

   The pose is seen from behind, so the middle vertical strip (columns 6-9) is the tail - left untouched.
       arms  left x1..4  / right x11..14   (y9..11)
       feet  left x2..5  / right x10..13   (y14..15)
   The same must be built for the images made by the tail wag (TailWag) so the tail
   also swishes on ladders. */
#define CLIMB_SPR 0x0d

static unsigned char climb_var[128][2];
static int climb_phase;                      /* flipped every cell moved */

/* Shift that rectangle up by dy pixels (the vacated area is cleared) */
static void climb_lift(unsigned char *out, const unsigned char *src,
                       int x0, int x1, int y0, int y1, int dy)
{
    int x, y;
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++)
            out[4 + y * 16 + x] = 0;
    for (y = y0; y <= y1; y++)
        for (x = x0; x <= x1; x++) {
            int c = src[4 + y * 16 + x];
            if (c && y - dy >= 0) out[4 + (y - dy) * 16 + x] = (unsigned char)c;
        }
}

/* Arms two pixels, feet one pixel.  In a 16-pixel image a one-pixel move is
   hard to notice, but feet raised two pixels look detached from the body. */
#define CLIMB_ARM_DY 2
#define CLIMB_LEG_DY 1

static void climb_make(int b)
{
    const unsigned char *src = (const unsigned char *)sprite[b];
    int k;
    if (!src || b < 0 || b >= 128) return;
    for (k = 0; k < 2; k++) {
        unsigned char *out = (unsigned char *)malloc((size_t)sprite_size);
        if (!out) return;
        memcpy(out, src, (size_t)sprite_size);
        if (k == 0) {
            climb_lift(out, src,  1,  4,  9, 11, CLIMB_ARM_DY);  /* raise left hand */
            climb_lift(out, src, 10, 13, 14, 15, CLIMB_LEG_DY);  /* and right foot */
        } else {
            climb_lift(out, src, 11, 14,  9, 11, CLIMB_ARM_DY);  /* raise right hand */
            climb_lift(out, src,  2,  5, 14, 15, CLIMB_LEG_DY);  /* and left foot */
        }
        sprite[extra_next] = out;
        climb_var[b][k] = (unsigned char)extra_next;
        extra_next++;
    }
}

/* Must be called after MakeTailFrames (builds the tail variants as well) */
static void MakeClimbFrames(void)
{
    int k;
    climb_make(CLIMB_SPR);
    for (k = 0; k < TAIL_PH; k++)
        if (tail_var[CLIMB_SPR][k]) climb_make(tail_var[CLIMB_SPR][k]);
}

static int ClimbPose(int spr)
{
    if (spr < 0 || spr >= 128 || !climb_var[spr][0]) return spr;
    return climb_var[spr][climb_phase & 1];
}

static int WaveFrame(int spr, long ms)
{
    if (spr < 0 || spr > 42 || !wave_var[spr][0]) return spr;
    return wave_var[spr][(int)((ms / 90) & 3)];
}

/* ---- "Stages passed" icons on the right -----------------------------------
   The original lines up 16x16 images in one vertical column, so only 11 fit.
   Now that there are 20 stages, the images are halved (8x8) and laid out in two columns.
   2 x 10 = 20 fit within y 2..92. */

/* ============================================================================
   [Not in original]  A different platform color per floor (256 colors)
   ----------------------------------------------------------------------------
   The original platforms are all one flat cyan, with no sense of thickness or floor.  With 256 colors,
   a 12-step top-to-bottom color band is built and one platform cell (top 8 rows) is
   painted with it - the top catches the light and looks whitish, darkening downward so it looks thick.
   Each floor starts one step lower in the band, so upper floors are bright and lower ones
   heavier.  The bottom floor is darkest and looks like ground.
   Left/top edges are one step brighter and right/bottom one step darker so the light
   comes from the top left (same rule as the sprite shading).
   Outside the cell (left/right) counts as "continuing", so no vertical seam appears every 16 pixels.
   ========================================================================== */

#define PLAT_N    18             /* number of steps in the color band */
#define PLAT_H     8             /* platform thickness (top 8 of a cell's 16 rows) */
#define PLAT_STEP  2             /* two band steps per row down */
#define PLAT_LV    4             /* floor 0 (top) .. 3 (bottom ground) */
#define PLAT_T0    2             /* platform sprite numbers 2..5 */
#define PLAT_T1    5
#define PLAT_PH    2             /* period of the light-streak pattern = two cells (32 pixels) */

/* Palette slots for the color band.  4..15 and 250..255 are not used elsewhere. */
static const unsigned char plat_pal[PLAT_N] = {
    4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 250, 251, 252, 253, 254, 255
};

/* Original cyan (21,63,63) in the middle, whitish above and dark cyan below.
   The colors stay in the same cyan family as before, so the screen's look does not change. */
static const unsigned char plat_rgb[PLAT_N][3] = {
    {58,63,63}, {47,63,63}, {36,63,63},
    {28,63,63}, {21,63,63}, {20,60,60},
    {19,57,58}, {17,54,55}, {16,51,53},
    {15,48,50}, {14,45,47}, {13,42,44},
    {12,39,41}, {11,36,38}, {10,33,35},
    { 9,30,32}, { 8,27,29}, { 7,24,26}
};
/* Where each floor starts in the color band (darker for lower floors).
   Platforms sit on rows 3 / 6 / 9 and the bottom ground, so four levels are enough. */
static const unsigned char plat_off[PLAT_LV] = { 0, 1, 2, 3 };

static void *plat_spr[PLAT_LV][PLAT_T1 + 1][PLAT_PH];

/* row number -> floor number.  Platforms sit on rows 3 / 6 / 9, and the bottom is the ground. */
static int PlatLevel(int row)
{
    return (row <= 3) ? 0 : (row <= 6) ? 1 : (row <= 9) ? 2 : 3;
}

static void MakePlatFrames(void)
{
    int lv, t, x, y, ph;

    for (t = 0; t < PLAT_N; t++)
        SetPaletteEntry(plat_pal[t], plat_rgb[t][0], plat_rgb[t][1], plat_rgb[t][2]);

    for (t = PLAT_T0; t <= PLAT_T1; t++) {
        unsigned char *src = (unsigned char *)sprite[t];
        if (!src) continue;

        for (lv = 0; lv < PLAT_LV; lv++)
        for (ph = 0; ph < PLAT_PH; ph++) {
            unsigned char *out = (unsigned char *)malloc((size_t)sprite_size);
            if (!out) return;
            memcpy(out, src, (size_t)sprite_size);

            for (y = 0; y < 16; y++) {
                for (x = 0; x < 16; x++) {
                    int k, sh, up, dn, lf, rt;
                    if (!src[4 + y * 16 + x]) continue;      /* empty pixel: leave as is */

                    up = (y > 0)  && !src[4 + (y - 1) * 16 + x];
                    dn = (y < 15) && !src[4 + (y + 1) * 16 + x];
                    lf = (x > 0)  && !src[4 + y * 16 + (x - 1)];   /* outside the cell continues */
                    rt = (x < 15) && !src[4 + y * 16 + (x + 1)];

                    /* two steps per row - bright at the top, darker downward */
                    k = ((y < PLAT_H) ? y : PLAT_H - 1) * PLAT_STEP;

                    /* A slanted glint of light (like a reflection on glass).
                       The on-screen x position is col*16 + x and only its remainder mod 32
                       is used, so only the parity of the cell number (ph) is needed.  That way the streak
                       continues diagonally across cells without breaking.
                       A wide streak and a thin one form a pair every 32 pixels. */
                    sh = (x + y + ph * 16) & 31;
                    if (sh == 0 || sh == 1) k -= 3;          /* wide streak */
                    else if (sh == 2 || sh == 31) k -= 1;    /* its edge */
                    else if (sh == 6) k -= 2;                /* thin streak */
                    else if (sh == 7) k -= 1;

                    if (up || lf) k--;                        /* top/left - brighter */
                    if (dn || rt) k++;                        /* bottom/right - darker */
                    k += plat_off[lv];
                    if (k < 0) k = 0;
                    if (k > PLAT_N - 1) k = PLAT_N - 1;

                    out[4 + y * 16 + x] = plat_pal[k];
                }
            }
            plat_spr[lv][t][ph] = out;
        }
    }
}

/* Platform image to use for that cell.  The parity of the cell number keeps the streak pattern continuous.
   If it is not a platform or not built yet, the original one */
static void *PlatImage(int tile, int lv, int col)
{
    if (tile >= PLAT_T0 && tile <= PLAT_T1 && lv >= 0 && lv < PLAT_LV
        && plat_spr[lv][tile][col & 1])
        return plat_spr[lv][tile][col & 1];
    return sprite[tile];
}

#define ICON_W    8
#define ICON_STEP 9              /* vertical spacing (image 8 + gap 1) */

static void *icon_small[20];     /* 8x8 versions of the 20 food images */

static void MakeSmallIcons(void)
{
    int n, x, y;

    for (n = 0; n < 20; n++) {
        int spr = (n < 10) ? (0x12 + n)
                : (new_food_ok ? (NEWFOOD_BASE + n - 10) : (0x12 + n - 10));
        unsigned char *src = (unsigned char *)sprite[spr];
        unsigned char *out;
        if (!src) continue;
        out = (unsigned char *)malloc(4 + ICON_W * ICON_W);
        if (!out) return;
        out[0] = ICON_W - 1; out[1] = 0;          /* width-1 */
        out[2] = ICON_W - 1; out[3] = 0;          /* height-1 */
        for (y = 0; y < ICON_W; y++) {
            for (x = 0; x < ICON_W; x++) {
                /* pick the most frequent color in the 2x2 block (excluding empty pixels) */
                int cnt[256], i, best = 0, bn = 0;
                for (i = 0; i < 256; i++) cnt[i] = 0;
                for (i = 0; i < 4; i++) {
                    int c = src[4 + (y * 2 + (i >> 1)) * 16 + (x * 2 + (i & 1))];
                    if (c) cnt[c]++;
                }
                for (i = 1; i < 256; i++)
                    if (cnt[i] > bn) { bn = cnt[i]; best = i; }
                out[4 + y * ICON_W + x] = (unsigned char)best;
            }
        }
        icon_small[n] = out;
    }
}

/* ---- Dust under the feet when jumping --------------------------------------
   Not in the original.  On take-off and landing a few small dots under the feet
   spread sideways, rise a little and fall, then darken and vanish.
   Kept faint so it isn't distracting: 3 dots / 0.19 s (DUST_PUFF / DUST_LIFE).
   Drawn only to the back buffer, not the background page, so it erases itself the next frame. */

#define DUST_N     12
#define DUST_PUFF   5            /* dots per puff */
#define DUST_LIFE 280            /* lifetime of one dot (ms) */

static struct {
    int  on;
    long born;
    long x, y, vx, vy;           /* 1/256 pixel, 1/256 pixel per second */
    long gy;                     /* ground height - never goes below this */
    int  ox, oy, drawn;
} dust[DUST_N];

static unsigned long dust_seed = 12345UL;

static int dust_rand(int lo, int hi)
{
    dust_seed = dust_seed * 1103515245UL + 12345UL;
    return lo + (int)((dust_seed >> 16) % (unsigned long)(hi - lo + 1));
}

/* Raise dust under the feet.  Placed by cell coordinates, not screen position,
   so the dust rises exactly on the platform even while still sliding. */
static void SpawnDustN(int col, int row, int puff, int spread)
{
    long bx = ((long)(col - 1) * 16 + 8) * FP;   /* center of the feet */
    long by = ((long)(row - 1) * 16 + 15) * FP;  /* just above the platform */
    int  i, n = 0;

    for (i = 0; i < DUST_N && n < puff; i++) {
        if (dust[i].on) continue;
        dust[i].on    = 1;
        dust[i].born  = TicksMs();
        dust[i].x     = bx + (long)dust_rand(-3, 3) * FP;
        dust[i].y     = by;
        dust[i].gy    = by;                      /* never goes below this height */
        dust[i].vx    = (long)dust_rand(-spread, spread) * FP;
        dust[i].vy    = (long)dust_rand(-30, -10) * FP;
        dust[i].drawn = 0;
        n++;
    }
}

static void SpawnDust(int col, int row)          /* on landing */
{
    SpawnDustN(col, row, DUST_PUFF, 52);
}

/* [Not in original] Dust kicked up underfoot on take-off.  Fewer dots than on
   landing and spread harder sideways, leaving just a "push-off" feel.
   Placed at the cell where the jump started rather than at screen coordinates, so the dust
   stays on the platform even after the body has risen. */
static void SpawnDustKick(int col, int row)
{
    SpawnDustN(col, row, 3, 74);
}

static void DustClear(void)
{
    int i;
    for (i = 0; i < DUST_N; i++) { dust[i].on = 0; dust[i].drawn = 0; }
}

static void DustStep(long now, int dt)
{
    int i;
    for (i = 0; i < DUST_N; i++) {
        long age;
        int  c, x, y;
        if (!dust[i].on) continue;
        age = now - dust[i].born;
        if (age > DUST_LIFE) { dust[i].on = 0; continue; }

        dust[i].vy += 200L * FP * dt / 1000;         /* gravity */
        dust[i].x  += dust[i].vx * dt / 1000;
        dust[i].y  += dust[i].vy * dt / 1000;
        if (dust[i].y > dust[i].gy) {                /* stop once it lands on the ground */
            dust[i].y  = dust[i].gy;
            dust[i].vy = 0;
        }

        c = (age < DUST_LIFE / 2) ? DUST_C1          /* starts light gray */
                                  : DUST_C2;         /* then darkens and vanishes */
        x = (int)(dust[i].x / FP);
        y = (int)(dust[i].y / FP);
        dust[i].ox = x; dust[i].oy = y; dust[i].drawn = 1;
        PutPixel(x, y, c);
        if (age < DUST_LIFE / 2) {                    /* thick 2x2 at first */
            PutPixel(x + 1, y,     c);
            PutPixel(x,     y - 1, c);
            PutPixel(x + 1, y - 1, c);
        }
    }
}

/* ---- Item sparkle --------------------------------------------------------
   Every now and then a white dot flashes, grows and vanishes on food, bonus pots and platform tiles.
   The background is untouched and it is drawn only to the back buffer, so it erases itself the next frame. */

#define SPARK_N      2           /* number sparkling at once */
#define SPARK_LIFE 260           /* duration of one sparkle (ms) */
#define SPARK_GAP  380           /* pause before the next sparkle (ms) */
/* color SPARK_C is reserved in the palette slots above */

static struct {
    int  on;
    long born;
    int  x, y;                   /* screen coordinates */
    int  drawn;
} spark[SPARK_N];
static long spark_next[SPARK_N];

/* Pick one item cell currently on screen (reservoir sampling in a single pass) */
static int PickItemCell(int *px, int *py)
{
    int c, r, n = 0, cc = 0, rr = 0;
    for (r = 1; r <= 11; r++) {
        for (c = 1; c <= 20; c++) {
            int v = map_cur[stage * 240 + c * 12 + r];
            if (!((v >= 0x12 && v <= 0x1e) ||
                  (v >= NEWFOOD_BASE && v < NEWFOOD_BASE + NEWFOOD_N)))
                continue;
            n++;
            if (dust_rand(1, n) == 1) { cc = c; rr = r; }
        }
    }
    if (!n) return 0;
    *px = (cc - 1) * 16 + dust_rand(4, 11);
    *py = (rr - 1) * 16 + dust_rand(4, 11);
    return 1;
}

static void SparkStep(long now)
{
    int i;
    for (i = 0; i < SPARK_N; i++) {
        long age;
        if (!spark[i].on) {
            if (now < spark_next[i]) continue;
            if (!PickItemCell(&spark[i].x, &spark[i].y)) {
                spark_next[i] = now + SPARK_GAP;
                continue;
            }
            spark[i].on   = 1;
            spark[i].born = now;
        }
        age = now - spark[i].born;
        if (age > SPARK_LIFE) {
            spark[i].on = 0;
            spark_next[i] = now + SPARK_GAP + dust_rand(0, 700);
            continue;
        }
        PutPixel(spark[i].x, spark[i].y, SPARK_C);
        if (age > SPARK_LIFE / 4 && age < SPARK_LIFE * 3 / 4) {   /* grows around the middle */
            PutPixel(spark[i].x - 1, spark[i].y,     SPARK_C);
            PutPixel(spark[i].x + 1, spark[i].y,     SPARK_C);
            PutPixel(spark[i].x,     spark[i].y - 1, SPARK_C);
            PutPixel(spark[i].x,     spark[i].y + 1, SPARK_C);
        }
        spark[i].drawn = 1;
    }
}

static void SparkClear(void)
{
    int i;
    for (i = 0; i < SPARK_N; i++) {
        spark[i].on = 0; spark[i].drawn = 0; spark_next[i] = 0;
    }
}

/* ---- Score floats up when eating ----------------------------------------------
   Not in the original.  A "+100" rises from where the food was eaten, fading as it goes.
   If only the score panel at the bottom changes it is hard to see what is worth how much, but with
   the score shown at the spot, it's obvious why bonus pots (+500/+1000) are good.
   Like dust and sparkles, it is drawn only to the back buffer, never left on the background. */

#define SCORE_N      4           /* how many can float at once */
#define SCORE_LIFE 800           /* time it stays up (ms) */
#define SCORE_RISE  18           /* height it rises meanwhile (pixels) */

static struct {
    int  on;
    long born;
    int  x, y;                   /* start position (top center of the text) */
    int  ox, oy, ow, drawn;      /* position drawn in the previous frame */
    char s[8];
} spop[SCORE_N];

static void ScoreClear(void)
{
    int i;
    for (i = 0; i < SCORE_N; i++) { spop[i].on = 0; spop[i].drawn = 0; }
}

/* Float a score from that cell */
static void SpawnScore(int col, int row, int value)
{
    int i, pick = 0;
    long old = 0;
    for (i = 0; i < SCORE_N; i++) {
        if (!spop[i].on) { pick = i; break; }
        if (!old || spop[i].born < old) { old = spop[i].born; pick = i; }
    }
    spop[pick].on   = 1;
    spop[pick].born = TicksMs();
    spop[pick].x    = (col - 1) * 16 + 8;        /* center of the cell */
    spop[pick].y    = (row - 1) * 16 + 2;
    sprintf(spop[pick].s, "+%d", value);
    spop[pick].drawn = 0;
}

static void ScoreStep(long now)
{
    int i;
    for (i = 0; i < SCORE_N; i++) {
        long age;
        int  y, w;
        if (!spop[i].on) continue;
        age = now - spop[i].born;
        if (age > SCORE_LIFE) { spop[i].on = 0; continue; }

        y = spop[i].y - (int)(age * SCORE_RISE / SCORE_LIFE);
        if (y < 0) y = 0;
        w = TextWidth(spop[i].s);
        /* keep it from being clipped off screen (when eaten in the leftmost/rightmost cell) */
        if (spop[i].x - w / 2 < 1)        spop[i].x = w / 2 + 1;
        if (spop[i].x + w / 2 > 318)      spop[i].x = 318 - w / 2;

        /* darkens and vanishes over the last third */
        SetColor(age * 3 < SCORE_LIFE * 2 ? SCORE_C1 : SCORE_C2);
        SetTextJustify(1, 2);                    /* centered */
        OutTextXY(spop[i].x, y, spop[i].s);
        SetTextJustify(0, 2);
        SetColor(3);

        spop[i].ox = spop[i].x - w / 2 - 1;
        spop[i].oy = y - 1;
        spop[i].ow = w + 2;
        spop[i].drawn = 1;
    }
}

/* One frame: erase last marks -> move a little -> draw again -> to the screen */
static void RenderFrame(void)
{
    long now = TicksMs();
    int  dt  = (int)(now - render_last_ms);
    int  i;

    if (dt < 0 || dt > 200) dt = 16;         /* resuming after a pause */
    render_last_ms = now;

    for (i = 0; i < A_N; i++)
        if (act[i].drawn) {
            GfxRestoreRect(act[i].ox, act[i].oy, 16, 16);
            act[i].drawn = 0;
        }
    for (i = 0; i < DUST_N; i++)
        if (dust[i].drawn) {
            GfxRestoreRect(dust[i].ox, dust[i].oy - 1, 2, 2);
            dust[i].drawn = 0;
        }
    for (i = 0; i < SPARK_N; i++)
        if (spark[i].drawn) {
            GfxRestoreRect(spark[i].x - 1, spark[i].y - 1, 3, 3);
            spark[i].drawn = 0;
        }
    for (i = 0; i < SCORE_N; i++)
        if (spop[i].drawn) {
            GfxRestoreRect(spop[i].ox, spop[i].oy, spop[i].ow, TEXT_H + 2);
            spop[i].drawn = 0;
        }

    for (i = 0; i < A_N; i++) {
        if (!act[i].on) continue;
        ac_step(&act[i].x, act[i].tx, act[i].vx, dt);
        ac_step(&act[i].y, act[i].ty, act[i].vy, dt);
    }

    GfxStatic(0);                            /* moving things are not left on the background */
    for (i = A_N - 1; i >= 0; i--) {         /* player (0) last = on top */
        int spr, pose;
        if (!act[i].on) continue;
        spr = pose = act[i].spr;
        /* raccoon: mix in the walking pose when moving; the tail always swishes */
        if (i == A_PLAYER) {
            if (act[i].x != act[i].tx || act[i].y != act[i].ty)
                spr = WalkPose(spr, now);
            pose = spr;                          /* eye position is found by pose */
            spr  = TailWag(spr, now);
            if (pose == CLIMB_SPR) spr = ClimbPose(spr);   /* ladder arms/legs */
        }
        else if (i >= 1 && i <= ENEMY_MAX)       /* enemies always wiggle */
            spr = WaveFrame(spr, now + i * 53);
        act[i].ox = (int)(act[i].x / FP);
        act[i].oy = (int)(act[i].y / FP);
        PutImage(act[i].ox, act[i].oy, sprite[spr], TransPut);
        if (i == A_PLAYER && EyesShut(now))      /* blinks now and then */
            DrawClosedEye(pose, act[i].ox, act[i].oy);
        act[i].drawn = 1;
    }
    DustStep(now, dt);                       /* dust underfoot */
    SparkStep(now);                          /* item sparkle */
    ScoreStep(now);                          /* floating score */
    GfxStatic(1);

    GfxFlip();
}

/* Hook for verification (so the test harness can call it) */
void SmoothRenderHook(void) { RenderFrame(); }
void SmoothScoreHook(int col, int row, int v) { SpawnScore(col, row, v); }
int  SmoothClimbHook(int k) { climb_phase = k; return ClimbPose(CLIMB_SPR); }
void SmoothEyeHook(int pose, int x, int y) { DrawClosedEye(pose, x, y); }
void SmoothShadeHook(void)  { FindEyes(); ShadeSprites(); MakeTailFrames();
                              MakeWaveFrames(); MakeClimbFrames();
                              MakeSmallIcons(); MakePlatFrames(); }


/* Keep updating the screen during Delay too */
static void DelayFrames(int ms)
{
    long end = TicksMs() + ms;
    do {
        FrameSync(120);                      /* upper limit when vertical retrace can't be caught */
        RenderFrame();
    } while (TicksMs() < end);
}


void LoadSprites(void);
void LoadExtraSprites(void);      /* [Not in original] new food images */
int  FoodTile(int st);            /* [Not in original] per-stage food tile number */
void LoadStageData(void);
int  GridToPixel(int idx);
void DrawTile(int col, int row, int img);
void DrawTitleRow(int img);
int  TitleScreen(void);
void DrawStage(int stage);
void DrawStatusBar(void);
void FormatNumber(long value, char pad, char *result);
void UpdateActors(void);
void DelayAnimated(int ms);
void EatFood(void);
void EatBonus(void);
void SpawnPlatform(void);
void FallAndDie(void);
void CheckCurrentCell(void);
void JumpMove(void);
void LandLeft(void);
void LandRight(void);
void ClimbUp(void);
void WalkLeft(void);
void WalkRight(void);
void ClimbDown(void);
void HandleKey(void);
void StartNewGame(void);
void DeathAnim(void);
void RestartStage(void);
void HandleDeath(void);
void StageClear(void);
void GameLoop(void);
/* [Not in original] */
static void UpdateHiScore(void);   /* when the score beats the high score, update the top field too */
static void PauseScreen(void);
static void SoundToggle(void);
static int  ContinueScreen(void);
extern byte continue_flag;
void LoadHiScores(void);
void SaveHiScores(void);
void RankingScreen(int mark);
int  DemoRun(void);
int  DemoAll(void);
void ResetGame(void);
void GameOverScreen(void);

/* ===========================================================================
   Below are the function bodies translated from the original assembly
   Turbo Pascal 16bit real mode -> C
   ---------------------------------------------------------------------------
   Runtime helpers identified (seg 0x60d):
     0xcc8 = @Assign(f, name)      0xd38 = @Reset(f)       0xd91 = @Close(f)
     0x1059= @ReadChar  (returns 1 char in AL, leaving the file pointer on the stack)
     0x111a= @ReadInt   (returns 1 integer in AX)
     0x1033= @ReadEnd   (end of a Read statement - pops the file pointer off the stack)
     0xfeb = @ReadLnEnd (end of a Readln statement - skips to end of line and cleans up)
     0x329 = @GetMem(p, size)
   BGI (seg 0x2d3):
     0xb28 ClearDevice  0xbf3 SetLineStyle?(3 args)  0xc2f Rectangle/Bar(4 args)
     0xe00 ImageSize    0xe34 PutImage  0x1756 OutTextXY
     0x1828 PutPixel    0x183f GetImage
   @StackCheck(0x244) / @IOCheck(0x20e) are compiler-inserted code, so they are omitted.
   =========================================================================== */

/* [Original bug fix]  In 16X16.DAT the separator between images is a blank line in
   the first part, but later it is a name line like "[ 16 * 16 ] : b1.dat", and it moves
   from after the image to before it.  The original always skipped exactly one line, so
   from the 23rd image on everything was off by one line; as a result images such as
   the jar and the falling raccoon got a stray line on top and lost their bottom line.
   Here we skip until a data line (first char is . 1 2 3) appears. */
static void SkipToDotData(FILE_T *f)
{
    for (;;) {
        char c = PeekChar(f);
        if (c == '.' || (c >= '1' && c <= '3')) return;
        if (c == 26) return;                 /* end of file */
        Readln(f);
    }
}


/* LoadSprites  (original offset 0x000A)
   Role: reads 42 16x16 dot images from the "16X16.DAT" text file, draws them on screen
         and captures them with GetImage into the sprite buffers sprite[1..42]. */
void LoadSprites(void)
{
    int  i, j, k;          /* [bp-0xe], [bp-8], [bp-6] */
    int  color = 0;        /* [bp-4]  : keeps the previous value if no character matches */
    int  px = 0, py = 0;   /* [bp-0xa], [bp-0xc] */
    char ch;               /* [bp-1] */
    char sep;              /* [bp-2] : separator (space) between chars - read and discarded */

    Assign(&file_sprites, "16X16.DAT");
    Reset(&file_sprites);
    Readln(&file_sprites);                       /* skip first line (header/blank) */

    sprite_size = ImageSize(1, 1, 16, 16);      /* size of one 16x16 image */

    for (i = 1; ; i++) {                   /* 42 images */

        SkipToDotData(&file_sprites);      /* [original bug fix] skip separator/name lines */

        for (j = 1; ; j++) {               /* 16 rows */
            for (k = 1; ; k++) {           /* 16 dots across */

                if (k == 16) {
                    /* last dot of the row: read it and consume up to the newline */
                    ch = ReadChar(&file_sprites);
                    Readln(&file_sprites);
                } else {
                    /* one dot + the following separator (space) */
                    ch = ReadChar(&file_sprites);
                    sep = ReadChar(&file_sprites);
                    (void)sep;
                }

                /* char -> CGA color number */
                if (ch == '.')      color = 0;
                else if (ch == '1') color = 1;
                else if (ch == '2') color = 2;
                else if (ch == '3') color = 3;

                /* Lay out the 42 images in 3 rows on screen: #1-17 at y=0, #18-34 at y+20,
                   #35-42 at y+40, spaced 16 pixels apart. */
                if (i >= 0x12) {                   /* 18 or more */
                    px = ((i - 0x12) << 4) + k;
                    py = j + 0x14;                 /* +20 */
                } else {
                    px = ((i - 1) << 4) + k;
                    py = j;
                }
                if (i >= 0x23) {                   /* 35 or more (overwrites the row above) */
                    px = ((i - 0x23) << 4) + k;
                    py = j + 0x28;                 /* +40 */
                }

                PutPixel(px, py, color);

                if (k == 16) break;
            }
            if (j == 16) break;
        }

        /* (The original skipped one separator line here with Readln.
            SkipToDotData above does that job instead) */

        /* save the 16x16 area just drawn as a sprite */
        GetMem(&sprite[i], sprite_size);
        GetImage(px - 15, py - 15, px, py, sprite[i]);

        if (i == 0x2a) break;              /* all 42 done */
    }

    Close(&file_sprites);
}


/* [Not in original] LoadExtraSprites
   Role: read the 10 new food images for stages 11-20 from "16X16B.DAT"
         into sprite[43..52].  Same text-art format as 16X16.DAT.
         If the file is missing it does nothing, and the game reuses the original
         10 foods from stage 11 on as before. */
void LoadExtraSprites(void)
{
    FILE_T f;
    int  i, j, k, color;
    char ch;
    unsigned char *buf;

    new_food_ok = 0;

    Assign(&f, "16X16B.DAT");
    if (!ResetTry(&f))
        return;                                 /* missing: skip silently */

    for (i = 0; i < NEWFOOD_N; i++) {

        SkipToDotData(&f);                      /* skip name/blank lines */

        GetMem((void **)&buf, sprite_size);
        buf[0] = 15; buf[1] = 0;                /* width - 1  (16-bit) */
        buf[2] = 15; buf[3] = 0;                /* height - 1 */

        for (j = 0; j < 16; j++) {
            for (k = 0; k < 16; k++) {
                ch = ReadChar(&f);
                if (k < 15) ReadChar(&f);       /* space between dots */
                else        Readln(&f);
                if      (ch == '1') color = 1;
                else if (ch == '2') color = 2;
                else if (ch == '3') color = 3;
                else                color = 0;
                buf[4 + j * 16 + k] = (unsigned char)color;
            }
        }
        sprite[NEWFOOD_BASE + i] = buf;
    }

    Close(&f);
    new_food_ok = 1;
}


/* [Not in original] Food image number for that stage.
   The original had only 10 images and reused them from stage 11.  If 16X16B.DAT exists,
   stages 11-20 use the 10 new images. */
int FoodTile(int st)
{
    if (new_food_ok && st >= 11 && st <= STAGE_MAX)
        return NEWFOOD_BASE + (st - 11);
    return 0x12 + (st - 1) % 10;
}


/* LoadStageData  (original offset 0x01DC)
   Role: reads the maps (11 rows x 20 columns of tiles) and parameters of stages 1-10 from "B_ST.DAT". */
void LoadStageData(void)
{
    int  row;      /* [bp-4]  : row 1..11 - one line of the file */
    int  col;      /* [bp-2]  : column 1..20 - character position within a line */
    int  m;        /* [bp-6]  : parameter index 1..4 */
    int  v;        /* [bp-0xa]: tile code */
    char ch;       /* [bp-7]  */

    Assign(&file_stages, "B_ST.DAT");
    Reset(&file_stages);

    for (stage = 1; ; stage++) {          /* stages 1..10 */

        Readln(&file_stages);                    /* skip the stage separator line */

        for (row = 1; ; row++) {            /* rows 1..11 (11 lines of the file) */
            for (col = 1; ; col++) {        /* columns 1..20 (20 chars per line) */

                if (col == 0x14) {
                    ch = ReadChar(&file_stages); /* last char of the line + newline */
                    Readln(&file_stages);
                } else {
                    ch = ReadChar(&file_stages);
                }

                /* char -> tile (sprite number) conversion */
                if (ch == '.')
                    v = 1;                              /* empty */
                else
                    v = (unsigned char)ch - '0';        /* '0'~'9' */

                if (ch == '#')
                    v = FoodTile(stage);           /* food image for that stage
                                                      (original: food_tile+stage-1) */

                if (ch == 'a')      v = 0x1c;           /* 28 */
                else if (ch == 'b') v = 0x1d;           /* 29 */
                else if (ch == 'c') v = 0x1e;           /* 30 */

                /* write to both the current map and the original map */
                map_cur[stage * 240 + col * 12 + row] = v;
                map_orig[stage * 240 + col * 12 + row] = v;

                if (col == 0x14) break;
            }
            if (row == 0xb) break;
        }

        /* 4 stage parameters (integers) */
        for (m = 1; ; m++) {
            stage_param[stage * 4 + m] = ReadInt(&file_stages);
            if (m == 4) break;
        }

        /* fifth integer + newline, and its copy */
        food_left[stage] = ReadInt(&file_stages);
        Readln(&file_stages);
        food_total[stage] = food_left[stage];

        /* row 12 of every column (bottom of the map) is always filled with tile 3 (floor) */
        for (col = 1; ; col++) {
            map_cur[stage * 240 + col * 12 + 12] = 3;
            if (col == 0x14) break;
        }

        if (stage == STAGE_MAX) break;
    }

    Close(&file_stages);
}


/* GridToPixel  (original offset 0x03CC)
   Role: converts a tile grid coordinate (1-based) to a pixel coordinate. ((idx-1)*16) */
int GridToPixel(int idx)          /* [bp+4] = the only argument (near call, ret 2) */
{
    int px;                     /* [bp-2] */

    px = (idx - 1) << 4;
    return px;
}


/* DrawTile  (original offset 0x03EF)
   Role: draws sprite number img at grid position (col,row). */
void DrawTile(int col, int row, int img)   /* [bp+8], [bp+6], [bp+4] (ret 6) */
{
    int x;      /* [bp-2] */
    int y;      /* [bp-4] */

    x = GridToPixel(col);
    y = GridToPixel(row);

    PutImage(x, y, sprite[img], 0);         /* 0 = CopyPut */
}


/* DrawTitleRow  (original offset 0x0430)
   Role: draws sprite number img 10 times in a row, 32 pixels apart, near the bottom of the screen (y=130).
         (character row on the title screen / bottom bar) */
void DrawTitleRow(int img)         /* [bp+4] = the only argument (ret 2) */
{
    int y = 0x92;               /* [bp-4] : 146 (original 0x82=130 - lowered in the Korean
                                   edition to fit text above) */
    int i;                      /* [bp-2] */
    int x;

    for (i = 0; ; i++) {
        x = ((i << 4) << 1) + 8;            /* i*32 + 8 */
        PutImage(x, y, sprite[img], 0);
        if (i == 9) break;                  /* 10 of them */
    }
}


/* [Korean edition] Two raccoons dancing on either side of the title screen heading.
   Replaces the old row of ten (DrawTitleRow).  The title is now three times as big, so
   the raccoons are drawn twice as big (empty pixels are covered with black to erase the previous pose). */
#define TT_MASC_Y  20
static void PutImage2x(int x, int y, int img)
{
    const unsigned char *p = (const unsigned char *)sprite[img];
    int sx, sy;
    if (!p) return;
    p += 4;                                   /* first 4 bytes are width/height */
    for (sy = 0; sy < 16; sy++)
        for (sx = 0; sx < 16; sx++) {
            int c = p[sy * 16 + sx];
            PutPixel(x + sx * 2,     y + sy * 2,     c);
            PutPixel(x + sx * 2 + 1, y + sy * 2,     c);
            PutPixel(x + sx * 2,     y + sy * 2 + 1, c);
            PutPixel(x + sx * 2 + 1, y + sy * 2 + 1, c);
        }
}

static void DrawTitleMascots(int img)
{
    static const int mx[2] = { 60, 228 };
    int i;
    for (i = 0; i < 2; i++)
        PutImage2x(mx[i], TT_MASC_Y, img);
}


/* TitleScreen  (original offset 0x0500)
   Role: title/intro screen - prints the title, author and controls, moves the characters
         left and right while playing a melody, then waits for a key (Esc sets the quit flag). */
int TitleScreen(void)
{
    /* melody to play: (frequency, duration ms) */
    static const struct { int hz; int ms; } melody[11] = {
        { 0x20b, 400 },   /* 523Hz  C  */
        { 0x293, 400 },   /* 659Hz  E  */
        { 0x310, 200 },   /* 784Hz  G  */
        { 0x293, 200 },   /* 659Hz  E  */
        { 0x20b, 400 },   /* 523Hz  C  */
        { 0x370, 200 },   /* 880Hz  A  */
        { 0x310, 200 },   /* 784Hz  G  */
        { 0x370, 200 },   /* 880Hz  A  */
        { 0x3dc, 200 },   /* 988Hz  B  */
        { 0x417, 400 },   /* 1047Hz C  */
        { 0x20b, 200 }    /* 523Hz  C  */
    };
    int t;      /* [bp-2] : sprite number currently shown (alternates 10 <-> 14) */
    int n;
    int vgm_title;              /* [Not in original] is the AdLib tune playing? */

    AcReset();
    ClearDevice();

    /* [Korean edition - redesigned screen]
       It used to be cluttered, with eight dense lines of text and a row of ten raccoons.
       Now it is layered as big title / thin rule / controls in two columns / small credits,
       and only two raccoons remain, one on each side of the title. */
    SetLineStyle(0, 3, 1);
    SetColor(SH(0, 1, 0));                          /* subdued cyan */
    Rectangle(4, 4, 315, 195);

    SetTextJustify(1, 2);

    /* title - large, in raccoon colors, with one layer of shadow behind */
    SetColor(SH(1, 1, 0));
    OutTextScaled(163, 21, "봉 봉", 3);
    SetColor(SH(1, 2, 3));
    OutTextScaled(160, 18, "봉 봉", 3);

    SetColor(SH(1, 3, 2));                          /* cream */
    OutTextXY(160, 60, "VGA 한글판");

    SetColor(SH(0, 1, 0));
    Line(70, 80, 250, 80);
    Line(70, 144, 250, 144);

    /* controls - two columns: keys right-aligned, meanings left-aligned */
    for (n = 0; n < 3; n++) {
        static const char *kl[3] = { "화살표", "P", "D" };
        static const char *ll[3] = { "움직이기", "멈춤", "시범 보기" };
        static const char *kr[3] = { "스페이스", "S", "Esc" };
        static const char *lr[3] = { "뛰기", "소리 끄기", "끝내기" };
        int y = 92 + n * 16;

        SetTextJustify(2, 2);
        SetColor(3);
        OutTextXY(104, y, kl[n]);
        OutTextXY(222, y, kr[n]);
        SetTextJustify(0, 2);
        SetColor(1);
        OutTextXY(112, y, ll[n]);
        OutTextXY(230, y, lr[n]);
    }

    /* credits - small and dim at the very bottom (mid platform color band - readable but not prominent) */
    SetTextJustify(1, 2);
    SetColor(plat_pal[7]);
    OutTextXY(160, 150, "최초 만든이  Lee T.K.  1989");
    OutTextXY(160, 162, "고침  하늘소 (도스박물관)  2026");

    /* two raccoons dancing on either side of the title */
    t = 10;
    DrawTitleMascots(t);
    NoSound();
    GfxFlip();

    /* [Not in original] If AdLib (OPL2) is present, play BB00.VGM.
       Otherwise (or if the file is missing), play the PC speaker melody as before. */
    vgm_title = VgmPlay(TITLE_VGM);

    for (n = 0; n < 11; n++) {
        if (n > 0) {
            t = 0x18 - t;                   /* 10 <-> 14 */
            DrawTitleMascots(t);
            GfxFlip();
            Delay(0x1e);                    /* 30ms */
        }
        if (!vgm_title) Sound(melody[n].hz);
        Delay(melody[n].ms);
        if (!vgm_title) NoSound();
    }

    SetTextJustify(0, 2);                           /* restore */
    GfxFlip();

    /* [Not in original] After a while (12 s) with no key pressed, go to demo play.
       Pressing D gives the "full demo" that plays from stage 1 to the end.
       (5 s was too short to read the screen and press D) */
    {
        long end = TicksMs() + 12000L;
        int  blink = -1;
        /* if the tune is still playing, let it finish */
        while (TicksMs() < end || VgmBusy()) {
            /* [Korean edition] "press any key" blinks every 0.45 s */
            int want = ((TicksMs() / 450L) & 1L) ? 0 : 1;
            if (want != blink) {
                blink = want;
                SetFillStyle(1, 0);
                Bar(80, 178, 240, 194);
                if (blink) {
                    SetColor(3);
                    SetTextJustify(1, 2);
                    OutTextXY(160, 181, "아무 키나 누르세요 !");
                    SetTextJustify(0, 2);
                }
                GfxFlip();
            }
            if (KeyPressed()) {
                VgmStop();
                last_key = ReadKey();
                if (last_key == 0) { last_key = ReadKey(); return 1; }
                if (last_key == 0x1b) { quit_flag = 1; return 1; }   /* Esc */
                if (last_key == 'd' || last_key == 'D') return 2;    /* full demo */
                return 1;
            }
            FrameSync(60);
        }
    }
    VgmStop();
    return 0;                                  /* nobody pressed -> demo play */
}
/* ============================================================================
   --
   ----------------------------------------------------------------------------
   [Array notation]
   folded in. A trailing _a on a name below means "an array based at that offset", and
   the actual first element is the address noted in the comment.

     map_cur [stage*240 + col*12 + row]  : current tile map   (col 1..20, row 1..11)
     map_orig [stage*240 + col*12 + row]  : original (untouched) tile map
     sprite [tile]                      : array of far pointers to 16x16 sprites
     stage_param[stage*4 + i]              : per-stage move speed of enemy i (1..4), base 0x2ae2
     food_left[stage]                    : food left per stage
     enemy_dir[i]                        : direction of enemy i (+1/-1)  real address 0x2b3c..
     enemy_col[i]                        : column of enemy i            real address 0x2b4c..
     enemy_row[i]                        : row of enemy i               real address 0x2b54..
     enemy_sprite[i]                        : sprite number of enemy i     real address 0x2b5c..
     enemy_last_move[i]                        : time enemy i last moved (6-byte real)
                                          real address 0x2b64.. (6 bytes per i)
     platform_last_move                             : time the moving platform last moved (real,
                                          occupies 3 words 0x2B7C/7E/80)
   ============================================================================ */


/* Pascal string assignment (dst := src; truncated to string[max])  @StrCopy */
static void strcopy(char *dst, const char *src, int max)
{
    int n = (int)strlen(src);
    if (n > max) n = max;
    memmove(dst, src, (size_t)n);
    dst[n] = '\0';
}


/* Prepend one character to a Pascal string (s := c + s; at most max chars) */
static void s_prepend(char *s, char c, int max)
{
    int n = (int)strlen(s);
    if (n > max - 1) n = max - 1;
    memmove(s + 1, s, (size_t)n);
    s[0] = c;
    s[n + 1] = '\0';
}


/* DrawStage  (original offset 0x07DB)
   Role: redraws a whole stage screen - copies the original map to the working map, then
         outputs all tiles / the bottom floor row / stage icons on the right / vertical divider / numbers. */
void DrawStage(int stage)
{
    int row;        /* [bp-4]   vertical 1..11 */
    int col;        /* [bp-2]   horizontal 1..20 */
    int last;       /* [bp-0xe] number of icons to draw */
    char s[7];      /* [bp-0xc] string[6] */

    ClearDevice();

    /* 1) restore original map -> working map */
    for (row = 1; row <= 11; row++)
        for (col = 1; col <= 20; col++)
            map_cur[stage * 240 + col * 12 + row] =
                map_orig[stage * 240 + col * 12 + row];

    /* 2) draw every tile of the current stage (0 == empty cell, skipped) */
    for (row = 1; row <= 11; row++) {
        for (col = 1; col <= 20; col++) {
            int tile = map_cur[stage * 240 + col * 12 + row];
            if (tile != 0)
                PutImage((col - 1) * 16, (row - 1) * 16,
                         PlatImage(tile, PlatLevel(row), col - 1), 0 /*CopyPut*/);
        }
    }

    /* 3) one row of floor tiles at the bottom (y=176) */
    for (col = 1; col <= 20; col++)
        PutImage((col - 1) * 16, 0xb0,
                 PlatImage(4, PLAT_LV - 1, col - 1),
                 0 /*CopyPut*/);      /* the bottom ground is darkest */

    /* 4) "Stages passed" icons in column 20 on the right.  The original was one 16x16 column,
          so only 11 fit.  Shrunk to 8x8 and laid out in two columns to hold 20. */
    col = 20;
    SetColor(3);
    row = 0;
    if (stage != 1) {
        int i;
        last = stage - 1;
        if (last > 20) last = 20;
        for (i = 0; i < last; i++) {
            void *ic = icon_small[i];
            if (ic)
                PutImage(0x130 + (i & 1) * ICON_W, (i / 2) * ICON_STEP + 2,
                         ic, TransPut);
        }
        row = (last + 1) / 2;                    /* number of rows taken by icons */
    }

    /* 5) vertical line separating the playfield from the info area on the right */
    Line(0x130, 0, 0x130, 0xa0);

    /* 6) print the number (round_no) just below the icons */
    Str((long)round_no, 0, s /*string[6]*/);          /* @Str */
    OutTextXY(0x130, row * ICON_STEP + 6, s);
}


/* DrawStatusBar  (original offset 0x09D2)
   Role: draws the background frame of the bottom status bar (HI-SCORE / SCORE / TIME / lives). */
void DrawStatusBar(void)
{
    char sn[8];
    char tmp[0x100];

    SetTextJustify(0, 2);           /* LeftText, TopText */
    SetTextStyle(0, 0, 1);          /* default font, horizontal, size 1 */

    SetFillStyle(1, 0);             /* SolidFill, black */
    Bar(0, HUD_Y - 2, 0x13f, 0xc7); /* clear the status bar area */

    SetColor(3);
    OutTextXY(HUD_HI_X, HUD_Y, "최고");
    OutTextXY(HUD_SC_X, HUD_Y, "점수");
    OutTextXY(HUD_TM_X, HUD_Y, "시간");
    OutTextXY(HUD_ST_X, HUD_Y, "판");

    FormatNumber(hi_score, '0', tmp);
    OutTextXY(HUD_HIN_X, HUD_Y, tmp);

    FormatNumber(score, '0', tmp);
    OutTextXY(HUD_SCN_X, HUD_Y, tmp);

    FormatNumber((long)time_left, '0', tmp);
    strcopy(sn, tmp, 6);
    Delete(sn, 1, 3);               /* last 3 digits only */
    OutTextXY(HUD_TMN_X, HUD_Y, sn);

    Str((long)stage, 0, sn);                   /* [Not in original] stage number */
    OutTextXY(HUD_STN_X, HUD_Y, sn);

    PutImage(HUD_LIFE_X, HUD_Y - 2, SPR_LIFE, TransPut);   /* lives icon */
    Str((long)lives, 0, sn);
    OutTextXY(HUD_LV_X, HUD_Y, sn);

    SetFillStyle(1, 0);
}


/* FormatNumber  (original offset 0x0A2F)
   Role: turns a longint into a 6-digit string (missing leading digits are filled with pad).
         Being a Pascal string function, the result buffer pointer is passed as a hidden argument ([bp+0xa]). */
void FormatNumber(long value, char pad, char *result /* string[6] */)
{
    char s[7];      /* [bp-0xe]  string being built */
    int cnt;        /* [bp-4]    number of digits built */
    int digit;      /* [bp-2] */
    int nfill;      /* [bp-0x10] */
    int i;          /* [bp-6] */

    s[0] = '\0';
    cnt  = 0;

    /* prepend one digit at a time, starting from the lowest */
    do {
        digit = (int)(value % 10);          /* remainder of @LongDiv */
        value = value / 10;                 /* quotient of @LongDiv */
        s_prepend(s, (char)('0' + digit), 6);
        cnt++;
    } while (value != 0);

    /* if shorter than 6 digits, fill the front with pad */
    if (cnt != 6) {
        nfill = 6 - cnt;
        for (i = 1; i <= nfill; i++)
            s_prepend(s, pad, 6);
    }

    strcopy(result, s, 6);                  /* @StrCopy : result := s */
}


/* UpdateActors  (original offset 0x0B12)
   Role: per-frame handler for moving the "4 enemies + moving platform", collisions and the time countdown.
         Decides each object's next move time based on the system clock (1/100 sec). */
void UpdateActors(void)
{
    int  hour;      /* [bp-0xe]  GetTime result (unused) */
    int  minute;    /* [bp-0x10] GetTime result (unused) */
    int  i;         /* [bp-2]    enemy number 1..4 */
    char buf[6+1];  /* [bp-0xc]  string[6] for the time display */
    char tmp[0x100];/* [bp-0x110] temporary buffer for the FormatNumber result */

    /* seconds (now_sec) / hundredths (now_csec) go directly into globals */
    GetTime(&hour, &minute, &now_sec, &now_csec);

    /* ---------------- enemies (4 in the original, 8 from stage 11) ---------------- */
    for (i = 1; i <= ENEMY_N(); i++) {

        /* an enemy with speed 0 does not exist in this stage */
        if (ENEMY_SPEED(i) == 0)
            continue;

        /* move one cell once speed * (now - last move time) / 100 >= 1 */
        if ((double)ENEMY_SPEED(i)
              * ((double)now_csec - enemy_last_move[i]) / 100.0 < 1.0)
            continue;

        enemy_last_move[i] = (double)now_csec;       /* update last move time */

        /* Move one cell left/right.  On screen it slides into that cell over the time
           until the next move (1000/speed ms). */
        enemy_col[i] += enemy_dir[i];
        AcMove(i, enemy_col[i], enemy_row[i], enemy_sprite[i],
               1000 / ENEMY_SPEED(i));

        /* same cell as the player means death */
        if (enemy_col[i] == player_col && enemy_row[i] == player_row)
            player_dead = 1;

        /* at either end (1 or 19) flip the direction and the left/right sprite */
        if (enemy_col[i] == 0x13 || enemy_col[i] == 1) {
            enemy_dir[i] = -enemy_dir[i];
            enemy_sprite[i] = 0x11 - enemy_sprite[i];   /* pair of sprites (sum 17) */
            AcSprite(i, enemy_sprite[i]);
        }
    }

    /* ---------------- moving platform ---------------- */
    if (platform_on != 0) {

        /* 2 * (now - last move time) / 100 >= 0.8 => one beat every 0.4 sec */
        if (2.0 * ((double)now_csec - platform_last_move) / 100.0 >= 0.8) {

            platform_last_move = (double)now_csec;

            /* Moves one cell every two beats, alternating between 2 sprite frames.
               Only on the beat where it actually changes cell does it slide to the next cell
               (two beats = 0.8 s). */
            if (platform_phase != 0) {
                platform_sprite -= platform_dir;           /* step animation frame back */
                platform_phase  = 0;
                AcSprite(A_PLATFORM, platform_sprite);
            } else {
                platform_sprite += platform_dir;           /* advance animation frame */
                platform_col += platform_dir;           /* actually move one cell */
                platform_phase  = 1;
                AcMove(A_PLATFORM, platform_col, platform_row, platform_sprite, 800);
            }

            /* same cell as the player means death */
            if (platform_col == player_col && platform_row == player_row)
                player_dead = 1;

            /* at the end, reverse direction/sprite */
            if ((platform_col == 0x13 || platform_col == 1) && platform_phase == 0) {
                platform_dir = -platform_dir;
                platform_sprite = 0x49 - platform_sprite;     /* pair of sprites (sum 73) */
            }
        }
    }

    /* ---------------- after 1 second, time left -1 ---------------- */
    if (now_sec >= 1) {

        SetTime(0, 0, 0, 0);                /* reset the clock to 0 */

        /* [Original quirk fixed] The original, when resetting the clock to 0, also reset the
           "last move time" to 0.  That dropped a whole step at each second
           boundary.  An enemy with speed 2 cells/s managed only one cell per second, and on screen
           it looked like it was dithering in place.
           Subtracting the same amount the clock was rewound (100 = 1 s) keeps the step spacing continuous. */
        for (i = 1; i <= ENEMY_MAX; i++) {
            enemy_last_move[i] -= 100.0;
            if (enemy_last_move[i] < -100.0) enemy_last_move[i] = -100.0;
        }
        platform_last_move -= 100.0;
        if (platform_last_move < -100.0) platform_last_move = -100.0;

        time_left--;                           /* time left */

        /* clear the time display area and redraw it */
        Bar(HUD_TMN_X, HUD_Y, HUD_TMN_X + 3 * NUM_W, 0xc7);
        FormatNumber((long)time_left, '0', tmp);
        strcopy(buf, tmp, 6);               /* @StrCopy */
        Delete(buf, 1, 3);                  /* drop the first 3 digits, show only 3 */
        OutTextXY(HUD_TMN_X, HUD_Y, buf);

        if (time_left == 0)
            player_dead = 1;                     /* time up => death */
    }
}


/* DelayAnimated  (original offset 0x0EAC)
   Role: "waits" for ms while still running UpdateActors (enemy movement) the whole time. */
void DelayAnimated(int ms)
{
    int n;      /* [bp-2], [bp-6]  loop count */
    int k;      /* [bp-4] */

    n = ms / 12;
    for (k = 1; k <= n; k++) {
        DelayFrames(ms / k);    /* original used Delay - here the screen is also updated meanwhile */
        UpdateActors();
    }
}


/* [Not in original] Do-re-mi-fa-sol-la-ti-do when eating.
   The original played one note at a time with Sound + Delay and ignored keys until it finished
   (about 0.3 s).  With a dozen or so foods per stage, every bite felt like a hitch.
   Here the melody is only queued and control returns at once, so the player keeps moving while eating. */
static const int EAT_TUNE[8] = {
    0x20b, 0x24b, 0x293, 0x2ba, 0x310, 0x370, 0x3dc, 0x417
};
#define EAT_MS  37               /* length of one note (same as original DelayAnimated(0x19)) */

/* When to restore the bonus-eating pose (0 = none) */
long eat_pose_end;

static void EatPosePoll(void)
{
    if (!eat_pose_end) return;
    if (TicksMs() < eat_pose_end) return;
    eat_pose_end = 0;
    AcSprite(A_PLAYER, player_sprite);
}


/* EatFood  (original offset 0x0F06)
   Role: when one food is eaten - plays a rising do-re-mi, shows score +100,
         turns the cell empty, and sets the stage clear flag if no food is left. */
void EatFood(void)
{
    char tmp[0x100];    /* [bp-0x100] FormatNumber result buffer */

    /* C-D-E-F-G-A-B-C rising scale - only queued, without stopping the game */
    SoundJingle(EAT_TUNE, 8, EAT_MS);

    /* score +100 (in the original a longint: 0x2B94 low / 0x2B96 high) */
    score += 100;
    SpawnScore(player_col, player_row, 100);    /* [Not in original] floating score */
    UpdateHiScore();

    /* update score display */
    Bar(HUD_SCN_X, HUD_Y, HUD_SCN_X + 6 * NUM_W, 0xc7);
    FormatNumber(score, '0', tmp);
    OutTextXY(HUD_SCN_X, HUD_Y, tmp);

    /* change the cell the player stands on to 1 (empty platform after eating) */
    map_cur[stage * 240 + player_col * 12 + player_row] = 1;
    DrawTile(player_col, player_row, 1);    /* also erase the food from the background */

    /* decrement the food left in this stage */
    food_left[stage]--;
    if (food_left[stage] == 0)
        stage_cleared = 1;                 /* stage cleared */
}
/* ============================================================================
   --
   ----------------------------------------------------------------------------
   [Array notation]

     map_cur [stage*240 + col*12 + row]  : current tile map   (col 1..20, row 1..11)
     sprite [tile]                      : array of far pointers to 16x16 sprites
     enemy_col[i]                        : column of enemy i   real address 0x2b4c..
     enemy_row[i]                        : row of enemy i      real address 0x2b54..

   [Tile numbers - what this batch revealed]
     1     : empty cell (if the cell underfoot is 1, you fall)
     7     : instant-death tile (spikes/trap)
     food_tile: food tile number (note: earlier analysis took this for "time", but here
             it is compared as a tile number. Initial value 18 = 0x12)
     0x1c  : bonus item A (+500)
     0x1d  : bonus item B (+1000)
     0x1e  : moving-platform spawn tile

   [Player sprite numbers player_sprite]
     0x0a left standing / 0x0b left walking   0x0e right standing / 0x0f right walking
     0x0d up (jump) pose
     0x1f,0x20 left eating poses (A,B)     0x21,0x22 right eating poses (A,B)
     0x27..0x2a 4-frame falling animation
   ============================================================================ */


/* EatBonus  (original offset 0x1033)
   Role: when a bonus item (tile 0x1c/0x1d) is eaten - switches to the eating pose,
         plays a rising scale, adds 500/1000 points, redraws the score and clears the cell. */
void EatBonus(void)
{
    int  eat;           /* [bp-2]     eating pose sprite number */
    char tmp[0x100];    /* [bp-0x102] FormatNumber result buffer */

    /* pick the "eating pose" sprite matching the facing direction */
    if (player_sprite == 0x0a)
        eat = 0x1f;                 /* facing left */
    else
        eat = 0x21;                 /* facing right */

    /* item B (0x1d) uses the next sprite */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == 0x1d)
        eat++;

    AcSprite(A_PLAYER, eat);
    /* The eating pose lasts only until the melody ends.  Instead of stopping to wait,
       EatPosePoll restores the original pose when the time comes. */
    eat_pose_end = TicksMs() + 8 * EAT_MS;

    /* do-re-mi-fa-sol-la-ti-do rising scale - only queued, without stopping the game */
    SoundJingle(EAT_TUNE, 8, EAT_MS);

    /* add score (in the original a longint: 0x2B94 low / 0x2B96 high) */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == 0x1c) {
        score += 500;         /* item A */
        SpawnScore(player_col, player_row, 500);
    } else {
        score += 1000;        /* item B */
        SpawnScore(player_col, player_row, 1000);
    }
    UpdateHiScore();

    /* update score display */
    Bar(HUD_SCN_X, HUD_Y, HUD_SCN_X + 6 * NUM_W, 0xc7);
    FormatNumber(score, '0', tmp);
    OutTextXY(HUD_SCN_X, HUD_Y, tmp);

    /* make the eaten cell empty */
    map_cur[stage * 240 + player_col * 12 + player_row] = 1;
    DrawTile(player_col, player_row, 1);    /* also erase it from the background */
}


/* SpawnPlatform  (original offset 0x11D1)
   Role: when tile 0x1e is stepped on - plays a sound effect, then creates a
         "moving platform" next to the player and sets its initial state (position/direction/time). */
void SpawnPlatform(void)
{
    /* beep-beep two notes - only queued, without stopping the game */
    {
        static const int tune[2] = { 0x20b, 0x22a };
        SoundJingle(tune, 2, 150);
    }

    /* the spawn tile disappears after one use */
    map_cur[stage * 240 + player_col * 12 + player_row] = 1;
    DrawTile(player_col, player_row, 1);    /* also erase it from the background */

    platform_on = 1;                     /* activate the moving platform */

    /* send it left if on the right half of the screen, right if on the left half */
    if (player_col > 9) {
        platform_sprite = 0x23;              /* left-moving platform sprite */
        platform_col = player_col - 1;        /* platform col */
        platform_dir = -1;                /* platform direction */
    } else {
        platform_sprite = 0x26;              /* right-moving platform sprite */
        platform_col = player_col + 1;
        platform_dir = 1;
    }

    platform_row = player_row;                /* platform row = player row */

    /* last move time (6-byte real) set to 0 */
    platform_last_move = 0.0;               /* clears the 6-byte real as 3 words */

    platform_phase = 1;                     /* half-beat phase */

    AcPut(A_PLATFORM, platform_col, platform_row, platform_sprite);
}


/* FallAndDie  (original offset 0x1289)
   Role: falling when there is nothing underfoot - drops the player with a 4-frame animation
         down to the bottom (row 11), then sets the death flag. */
void FallAndDie(void)
{
    int row;    /* [bp-2] */
    int fall;   /* [Not in original] time the fall takes */
    int fall_vgm;  /* [Not in original] does the fall sound play on AdLib? */

    player_sprite = 0x27;                          /* first frame of the fall animation */

    /* [Not in original] Throughout the fall the pitch slides down: "wheeee~".
       With an AdLib, BB05.VGM plays (the game tune pauses briefly); without
       one, the PC speaker slides the pitch as before.  The length matches the
       height of the fall, so a higher fall makes a longer sound.  The sound
       does not stop the game, so it runs along with the falling animation. */
    fall = (0x0b - player_row) * 0x7d;
    fall_vgm = VgmPlay(FALL_VGM);
    if (!fall_vgm)
        SoundSlide(1800, 180, fall);

    /* One row down at a time (row+1 .. 10) - slides 125ms per row */
    for (row = player_row + 1; row <= 0x0a; row++) {

        AcMove(A_PLAYER, player_col, row, player_sprite, 0x7d);

        player_sprite++;                           /* cycles 0x27..0x2a */
        if (player_sprite == 0x2b)
            player_sprite = 0x27;

        DelayFrames(0x7d);                  /* 125ms */
    }

    /* crashes into the floor (row 11) */
    AcMove(A_PLAYER, player_col, 0x0b, player_sprite, 0x7d);
    DelayFrames(0x7d);
    SoundSlideStop();                            /* sound stops on hitting the floor */
    if (fall_vgm) VgmStop();                     /* stop the AdLib sound too
                                                    (RestartStage starts the
                                                     game tune again) */
    player_row = 0x0b;
    player_dead = 1;                             /* death */
}


/* CheckCurrentCell  (original offset 0x1358)
   Role: checks the cell the player is standing on - death from trap/enemy/platform collision,
         picking up food or bonus, platform spawn, and a fall if nothing is underfoot. */
void CheckCurrentCell(void)
{
    unsigned char hit;  /* [bp-3]  overlapping an enemy/platform? */
    int i;              /* [bp-2]  enemy number 1..4 */

    /* 1) instant-death tile */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == 7)
        player_dead = 1;

    /* 2) Same cell as an enemy? */
    hit = 0;
    for (i = 1; i <= ENEMY_N(); i++) {
        if (player_col == enemy_col[i] && player_row == enemy_row[i])
            hit = 1;
    }

    /* 3) same cell as the moving platform? */
    if (platform_on != 0) {
        if (player_col == platform_col && player_row == platform_row)
            hit = 1;
    }

    if (hit == 1)
        player_dead = 1;

    /* 4) food tile: pick it up - food_tile is used here as "the food tile number" (?) */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == food_tile)
        EatFood();

    /* 5) bonus item */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == 0x1c ||
        map_cur[stage * 240 + player_col * 12 + player_row] == 0x1d)
        EatBonus();

    /* 6) moving-platform spawn tile */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == 0x1e)
        SpawnPlatform();

    /* 7) fall if the cell underfoot (row+1) is empty */
    if (map_cur[stage * 240 + player_col * 12 + (player_row + 1)] == 1)
        FallAndDie();
}


/* JumpMove  (original offset 0x14BF, 1128 bytes - the largest routine in the game)
   Role: main player movement. Depending on the current pose (player_sprite): jump straight up (0x0d),
         move diagonally up-left (0x0a) or up-right (0x0e), animated with an intermediate
         half-cell (8-pixel) frame; colliding with an enemy on the path kills the player. */
void JumpMove(void)
{
    int enemy;      /* enemy number for the target row */
    int target;     /* column to check for collision */

    switch (player_sprite) {

    /* ------------------------------------------------------------------
       [0x0d] up - only on a landing (row mod 3 == 2): hop one cell up in place.
       ------------------------------------------------------------------ */
    case 0x0d:
        if (player_row % 3 != 2)
            break;

        move_dir = 1;                             /* direction */
        SpawnDustKick(player_col, player_row);    /* dust on takeoff */

        Sound(0x417);
        DelayAnimated(0x4b);
        NoSound();

        /* Hop up one cell (slides during the whole following wait) */
        player_row--;
        AcMove(A_PLAYER, player_col, player_row, player_sprite, HOP_MS);

        DelayAnimated(0x32);

        /* come back down to the original spot */
        player_row++;
        AcMove(A_PLAYER, player_col, player_row, player_sprite, HOP_MS);
        SpawnDust(player_col, player_row);        /* dust on landing */

        move_dir = 0;
        break;

    /* ------------------------------------------------------------------
       [0x0a] left - one cell diagonally up-left.
       ------------------------------------------------------------------ */
    case 0x0a:
        if (player_col <= 2)                        /* left wall */
            break;

        move_dir = -1;
        SpawnDustKick(player_col, player_row);    /* dust on takeoff */

        Sound(0x417);
        DelayAnimated(0x32);

        /* if the responsible enemy is in either of the two cells passed (col-2, col-1), die.
           The enemy number is determined by the row: enemy = 5 - (row+1) div 3
           (row 2->4, row 5->3, row 8->2, row 11->1) */
        enemy = 5 - (player_row + 1) / 3;
        for (target = player_col - 2; target <= player_col - 1; target++) {
            if (enemy_col[enemy] == target) player_dead = 1;
            if (stage > 10 && enemy_col[enemy + 4] == target) player_dead = 1;
        }

        NoSound();

        player_sprite = 0x0b;                          /* walking pose */

        /* The original faked the diagonal with one half-cell (8 px) in-between frame.
           Here we slide pixel by pixel to the target cell. */
        AcMove(A_PLAYER, player_col - 1, player_row - 1, player_sprite, DIAG_MS);

        DelayAnimated(0x25);

        player_sprite = 0x0a;                          /* to standing pose */

        player_col--;                               /* one cell diagonally up-left */
        player_row--;

        AcMove(A_PLAYER, player_col, player_row, player_sprite, 40);
        break;

    /* ------------------------------------------------------------------
       [0x0e] right - one cell diagonally up-right. (mirror of 0x0a)
       ------------------------------------------------------------------ */
    case 0x0e:
        if (player_col >= 0x12)                     /* right wall */
            break;

        move_dir = 1;
        SpawnDustKick(player_col, player_row);    /* dust on takeoff */

        Sound(0x417);

        /* if the responsible enemy is in either of the two cells passed (col+2, col+1), die */
        enemy = 5 - (player_row + 1) / 3;
        for (target = player_col + 1; target <= player_col + 2; target++) {
            if (enemy_col[enemy] == target) player_dead = 1;
            if (stage > 10 && enemy_col[enemy + 4] == target) player_dead = 1;
        }

        DelayAnimated(0x32);
        NoSound();

        player_sprite = 0x0f;                          /* walking pose */

        AcMove(A_PLAYER, player_col + 1, player_row - 1, player_sprite, DIAG_MS);

        DelayAnimated(0x25);

        player_sprite = 0x0e;                          /* to standing pose */

        player_col++;                               /* one cell diagonally up-right */
        player_row--;

        AcMove(A_PLAYER, player_col, player_row, player_sprite, 40);
        break;

    default:
        break;                                  /* other poses are ignored */
    }
}
/* ============================================================================
   --
               ClimbDown / HandleKey
   ----------------------------------------------------------------------------
   [Array notation]

     map_cur [stage*240 + col*12 + row]  : current tile map   (col 1..20, row 1..11)
     sprite [tile]                      : array of far pointers to 16x16 sprites

   [Newly revealed in this batch]
     tile 6  : ladder (rope) - the only tile you can climb with the up/down keys
     row % 3 == 2 : landing (on a platform) - left/right keys work only at this height
     additional player sprites
       0x0c : walking pose going down-left
       0x10 : walking pose going down-right
     scan codes : 0x48 up, 0x50 down, 0x4b left, 0x4d right
     space (0x20) = jump, ESC (0x1b) = quit

   [Role of LandLeft / LandRight]
     The main loop calls LandLeft when move_dir (direction) is -1 and LandRight when it is +1.
     That is, they consume the "momentum" JumpMove left behind after sending the player
     diagonally up, setting the player down (landing) one cell diagonally downward.
     They clear move_dir to 0 at the end, so they run only once.
   ============================================================================ */


/* LandLeft  (original offset 0x1927)
   Role: moves one cell diagonally down-left - through a half-cell (8-pixel) intermediate frame
         sets the player down at (col-1, row+1), clears the direction and checks the landing cell. */
void LandLeft(void)
{
    player_sprite = 0x0c;                              /* down-left walking pose */

    /* The original used one half-cell in-between frame - here we slide pixel by pixel */
    AcMove(A_PLAYER, player_col - 1, player_row + 1, player_sprite, DIAG_MS);

    DelayAnimated(0x25);

    player_sprite = 0x0a;                              /* to left standing pose */

    player_col--;                                   /* one cell diagonally down-left */
    player_row++;

    AcMove(A_PLAYER, player_col, player_row, player_sprite, 40);
    SpawnDust(player_col, player_row);              /* dust on landing */

    move_dir = 0;                                 /* momentum (direction) used up */

    CheckCurrentCell();                                /* check the landing cell */
}


/* LandRight  (original offset 0x1A87)
   Role: moves one cell diagonally down-right - mirror image of LandLeft. */
void LandRight(void)
{
    player_sprite = 0x10;                              /* down-right walking pose */

    AcMove(A_PLAYER, player_col + 1, player_row + 1, player_sprite, DIAG_MS);

    DelayAnimated(0x25);

    player_sprite = 0x0e;                              /* to right standing pose */

    player_col++;                                   /* one cell diagonally down-right */
    player_row++;

    AcMove(A_PLAYER, player_col, player_row, player_sprite, 40);
    SpawnDust(player_col, player_row);              /* dust on landing */

    move_dir = 0;                                 /* momentum (direction) used up */

    CheckCurrentCell();                                /* check the landing cell */
}


/* ClimbUp  (original offset 0x1BE7)
   Role: up arrow - climbs one cell only when the current cell is a ladder (tile 6). */
void ClimbUp(void)
{
    if (map_cur[stage * 240 + player_col * 12 + player_row] != 6)
        return;                                 /* ignored if not a ladder */

    climb_phase++;                          /* [Not in original] swap hands and feet */

    /* [Smooth] slide throughout the climb up */
    AcMove(A_PLAYER, player_col, player_row - 1, 0x0d, CLIMB_MS);

    Sound(0x20b);
    DelayAnimated(CLIMB_DELAY);

    player_sprite = 0x0d;                              /* up (ladder) pose */
    player_row--;                                   /* one cell up */

    NoSound();

    CheckCurrentCell();                                /* check the cell climbed to */
    DelayAnimated(CLIMB_DELAY);
}


/* WalkLeft  (original offset 0x1C84)
   Role: left arrow - only on a landing (row%3==2): first turns to face left, and
         if already facing left, walks one cell left. */
void WalkLeft(void)
{
    if (player_row % 3 != 2)                        /* ignored if not at landing height */
        return;

    /* [Smooth] The original jumped 16 pixels mid-step.  Here the target cell is
       announced at the start of the step and we slide over the whole step (about WALK_MS). */
    {
        int step = (player_col > 1 && player_sprite == 0x0a) ? 1 : 0;
        AcMove(A_PLAYER, player_col - step, player_row,
               (player_col > 1) ? 0x0a : player_sprite, WALK_MS);
    }

    Sound(0x20b);
    DelayAnimated(0x19);

    if (player_col > 1) {                           /* if not at the left wall */
        /* actually move one cell only if already facing left */
        if (player_sprite == 0x0a)
            player_col--;

        player_sprite = 0x0a;                          /* left standing pose */
    }

    NoSound();

    CheckCurrentCell();                                /* check the cell moved to */
    DelayAnimated(0x19);
}


/* WalkRight  (original offset 0x1D18)
   Role: right arrow - mirror image of WalkLeft. The right limit is
         col 19 only on the bottom row (row 11), col 18 above it. */
void WalkRight(void)
{
    if (player_row % 3 != 2)                        /* ignored if not at landing height */
        return;

    /* [Smooth] announce the target cell at the start of the step */
    {
        int wall = ((player_col < 0x14 && player_row == 0x0b) || player_col < 0x13);
        int step = (wall && player_sprite == 0x0e) ? 1 : 0;
        AcMove(A_PLAYER, player_col + step, player_row,
               wall ? 0x0e : player_sprite, WALK_MS);
    }

    Sound(0x20b);
    DelayAnimated(0x19);

    /* right wall check: only the bottom row can go one cell further */
    if ((player_col < 0x14 && player_row == 0x0b) || player_col < 0x13) {
        /* actually move one cell only if already facing right */
        if (player_sprite == 0x0e)
            player_col++;

        player_sprite = 0x0e;                          /* right standing pose */
    }

    NoSound();

    CheckCurrentCell();                                /* check the cell moved to */
    DelayAnimated(0x19);
}


/* ClimbDown  (original offset 0x1DBD)
   Role: down arrow - climbs down one cell only when the cell just below is a ladder (tile 6). */
void ClimbDown(void)
{
    if (map_cur[stage * 240 + player_col * 12 + (player_row + 1)] != 6)
        return;                                 /* ignored if not a ladder underfoot */

    climb_phase++;                          /* [Not in original] swap hands and feet */

    /* [Smooth] slide throughout the climb down */
    AcMove(A_PLAYER, player_col, player_row + 1, 0x0d, CLIMB_MS);

    Sound(0x20b);
    DelayAnimated(CLIMB_DELAY);

    player_sprite = 0x0d;                              /* ladder pose */
    player_row++;                                   /* one cell down */

    NoSound();

    CheckCurrentCell();                                /* check the cell climbed down to */
    DelayAnimated(CLIMB_DELAY);
}


/* HandleKey  (original offset 0x1E5B)
   Role: keyboard handling - space jumps, ESC quits, extended keys (prefix 0x00)
         branch to the up/down/left/right movement routines. */
/* [Not in original] Alt + Left/Right arrow skips stages (for the developer) */
static void JumpStage(int delta)
{
    stage += delta;
    if (stage > STAGE_MAX) stage = 1;          /* after 20 comes 1 again */
    if (stage < 1)         stage = STAGE_MAX;

    /* Stage number shown at the right of the screen.  The original looped stages
       endlessly and counted the total, but in the Korean edition, which ends at stage 20, it must equal the current stage. */
    round_no = stage;

    food_tile     = FoodTile(stage);           /* this stage's food picture */
    player_dead   = 0;
    stage_cleared = 0;
    move_dir      = 0;

    RestartStage();
}

void HandleKey(void)
{
    last_key = ReadKey();

    if (last_key == 0x20) {                        /* space = jump */
        /* cannot jump while diagonal movement (momentum) remains */
        if (move_dir != 1 && move_dir != -1)
            JumpMove();
    }
    else if (last_key == 0x1b) {                   /* ESC = quit game */
        quit_flag = 1;
    }
    /* [Not in original] P pause / S sound off */
    else if (last_key == 'p' || last_key == 'P') {
        PauseScreen();
    }
    else if (last_key == 's' || last_key == 'S') {
        SoundToggle();
    }
    else if (last_key == 0) {                      /* extended key: read the scan code once more */
        last_key = ReadKey();

        if (last_key == 0x48)                      /* Up    */
            ClimbUp();
        else if (last_key == 0x4b)                 /* Left  */
            WalkLeft();
        else if (last_key == 0x4d)                 /* Right */
            WalkRight();
        else if (last_key == 0x50)                 /* Down  */
            ClimbDown();
        else if (last_key == 0x9b)                 /* Alt+Left  : previous stage */
            JumpStage(-1);
        else if (last_key == 0x9d)                 /* Alt+Right : next stage */
            JumpStage(1);
    }

    /* [Not in original] Holding a movement key makes the keyboard keep pushing
       repeat input into the buffer.  The original consumed it one at a time, so after
       the key was released it kept moving for as long as input had piled up, often right into a trap.
       After handling one key the rest is discarded, so it moves "only as much as pressed".
       (ESC alone is not discarded - not being able to quit the game would be bad) */
    while (KeyPressed()) {
        char c = ReadKey();
        if (c == 0x1b) {
            last_key = 0x1b;
            quit_flag = 1;
            break;
        }
        if (c == 0)                                /* extended keys are two bytes */
            ReadKey();
    }
}
/* ============================================================================
   --
               GameLoop / ResetGame / GameOverScreen / main(0x2602)
   ----------------------------------------------------------------------------
   [Array notation]

     map_cur [stage*240 + col*12 + row]  : current tile map   (col 1..20, row 1..11)
     map_orig [stage*240 + col*12 + row]  : original (untouched) tile map
     sprite [tile]                      : array of far pointers to 16x16 sprites
     stage_param[stage*4 + i]              : per-stage move speed of enemy i (1..4), base 0x2ae2
     food_left[stage]                    : food "left" per stage
     food_total[stage]                    : "original" food count per stage (restored on restart)
     enemy_dir[i] / enemy_col[i] / enemy_row[i] / enemy_sprite[i] / enemy_last_move[i]
                                        : direction / column / row / sprite / last move time of enemy i

   [Newly revealed in this batch]
     The rows of the 4 enemies are fixed:  enemy1=11, enemy2=8, enemy3=5, enemy4=2
       (matches JumpMove's formula enemy = 5 - (row+1) div 3 exactly)
     Enemies are always initialized at col 1, facing right (+1), with sprite 9.
     enemy_col[i] == 0 means "an enemy that does not exist in this stage".
     food_tile is "this stage's food tile number" (cycles 0x12..0x1b).
     sprite 0x11 : player dying pose
     round_no : total round count (keeps increasing even when the stage wraps from 11 back to 1)
   ============================================================================ */


/* StartNewGame  (original offset 0x1ECB)
   Role: full initialization when starting a new game - 3 lives / score 0 / time 100,
         puts the player and the 4 enemies in place and resets the system clock to 0. */
void StartNewGame(void)
{
    int i;                                  /* [bp-2]  enemy number 1..4 */

    AcReset();                                     /* clear sprites left on screen */

    stage_cleared = 0;                             /* stage clear flag */
    player_dead = 0;                             /* death flag */

    lives = 3;                             /* lives left */

    score = 0L;                       /* score (longint) = 0 */

    time_left = 100;                           /* time left */

    player_col = 0x14;                          /* player: bottom-right corner */
    player_row = 0x0b;
    player_sprite = 0x0a;                          /* left standing pose */
    move_dir = 0;                             /* no momentum (direction) */

    /* the rows of the 4 enemies are fixed */
    enemy_row[1] = 0x0b;
    enemy_row[2] = 8;
    enemy_row[3] = 5;
    enemy_row[4] = 2;

    for (i = 1; i <= ENEMY_MAX; i++) {

        /* Nos. 5..8 go on the same rows as 1..4, from the opposite side in the opposite direction */
        int second = (i > 4);

        enemy_row[i]    = enemy_row[((i - 1) & 3) + 1];
        enemy_sprite[i] = second ? 8 : 9;        /* 8 faces left / 9 faces right */
        enemy_dir[i]    = second ? -1 : 1;
        enemy_last_move[i] = 0.0;                /* last move time (6-byte real) */

        if (i > ENEMY_N() || ENEMY_SPEED(i) == 0) {
            enemy_col[i] = 0;                /* enemy absent from this stage */
            AcHide(i);
        } else {
            enemy_col[i] = second ? ENEMY_ROW2_COL : 1;
            AcPut(i, enemy_col[i], enemy_row[i], enemy_sprite[i]);
        }
    }

    AcHide(A_PLATFORM);
    AcPut(A_PLAYER, player_col, player_row, player_sprite);   /* place the player */

    /* [Not in original] Start the game tune.  A new game comes here without
       going through RestartStage, so it must be started here too for the tune to play from stage 1. */
    if (!VgmIsPlaying(STAGE_VGM)) VgmPlay(STAGE_VGM);

    SetTime(0, 0, 0, 0);                    /* reset the clock */
}


/* DeathAnim  (original offset 0x1FDC)
   Role: death animation - switches to the dying pose (0x11), plays a falling scale and takes one life. */
void DeathAnim(void)
{
    SoundJingleStop();          /* stop any eating sound still playing */
    SoundSlideStop();           /* stop the falling sound too */
    AcSprite(A_PLAYER, 0x11);                      /* death pose */
    RenderFrame();                                 /* put that pose on screen */

    /* falling scale do-ti-la-sol-fa-mi-re-do (plain Delay, not DelayAnimated) */
    Sound(0x416); Delay(0x19);
    Sound(0x3dc); Delay(0x19);
    Sound(0x370); Delay(0x19);
    Sound(0x310); Delay(0x19);
    Sound(0x2ba); Delay(0x19);
    Sound(0x293); Delay(0x19);
    Sound(0x24b); Delay(0x19);
    Sound(0x20b); Delay(0x19);
    NoSound();

    lives--;                               /* one life used */
}


/* RestartStage  (original offset 0x20BC)
   Role: returns the current stage to its initial state and redraws it - restores the map/food count,
         redraws the bottom status bar, repositions player and enemies, resets the clock. */
void RestartStage(void)
{
    int  row;               /* [bp-0x16]  1..11 */
    int  col;               /* [bp-0x14]  1..20 */
    int  i;                 /* [bp-0x12]  enemy number 1..4 */

    /* flush all keys pressed while dying */
    while (KeyPressed())
        last_key = ReadKey();

    platform_on = 0;                             /* moving platform removed */
    eat_pose_end = 0;
    SoundJingleStop();
    AcReset();

    ClearDevice();

    /* 1) restore the current stage's tile map from the original */
    for (row = 1; row <= 11; row++)
        for (col = 1; col <= 20; col++)
            map_cur[stage * 240 + col * 12 + row] =
                map_orig[stage * 240 + col * 12 + row];

    /* 2) restore the food left to the original count too */
    food_left[stage] = food_total[stage];

    /* 3) redraw the stage screen + bottom status bar */
    DrawStage(stage);

    /* 4) player to the start position */
    time_left = 100;                           /* time back to 100 */

    DrawStatusBar();                           /* status bar (Korean labels + numbers) */

    player_col = 0x14;
    player_row = 0x0b;
    player_sprite = 0x0a;

    /* 5) reposition the 4 enemies (rows in enemy_row[] are kept, only columns are reset) */
    for (i = 1; i <= ENEMY_MAX; i++) {

        int second = (i > 4);

        enemy_row[i]    = enemy_row[((i - 1) & 3) + 1];
        enemy_sprite[i] = second ? 8 : 9;
        enemy_dir[i]    = second ? -1 : 1;
        enemy_last_move[i] = 0.0;

        if (i > ENEMY_N() || ENEMY_SPEED(i) == 0) {
            enemy_col[i] = 0;
            AcHide(i);
        } else {
            enemy_col[i] = second ? ENEMY_ROW2_COL : 1;
            AcPut(i, enemy_col[i], enemy_row[i], enemy_sprite[i]);
        }
    }

    AcPut(A_PLAYER, player_col, player_row, player_sprite);

    RenderFrame();                          /* present the freshly drawn screen */

    /* [Not in original] BB01.VGM keeps playing during the game.  If that tune is
       already playing, leave it - it does not cut out on death or on moving to the next stage.
       (if the title tune BB00 was playing, it switches here) */
    if (!VgmIsPlaying(STAGE_VGM)) VgmPlay(STAGE_VGM);

    SetTime(0, 0, 0, 0);
}


/* HandleDeath  (original offset 0x22CB)
   Role: handling a death - shows the death animation, pauses briefly, then restarts the stage. */
void HandleDeath(void)
{
    DeathAnim();            /* death animation + lives -1 */
    Delay(0x1f4);           /* 500ms */
    player_dead = 0;             /* clear death flag */
    RestartStage();            /* restart the stage */
}


/* [Not in original] Congratulations screen after clearing the last stage */
static void AllClearScreen(void)
{
    char tmp[0x100];
    char line[0x120];
    int  n;

    AcReset();
    ClearDevice();

    SetColor(3);
    SetTextJustify(1, 2);
    OutTextXY(160, 0x32, "축하합니다 !");
    OutTextXY(160, 0x46, "20판을 모두 깼습니다");

    FormatNumber(score, ' ', tmp);
    strcopy(line, "최종 점수 ", 0xff);
    strcat(line, tmp);
    OutTextXY(160, 0x82, line);
    SetTextJustify(0, 2);
    GfxFlip();

    /* [Differs from original] Celebration fanfare - with an AdLib the ending tune (BB04.VGM)
       plays to the end; without one the PC speaker sounds three times as before.
       Any key skips ahead even while the tune is playing. */
    if (VgmPlay(END_VGM)) {
        long end = TicksMs() + 20000L;
        while (VgmBusy() && TicksMs() < end && !KeyPressed())
            FrameSync(60);
        while (KeyPressed()) ReadKey();
        VgmStop();
    } else {
        for (n = 0; n < 3; n++) {
            Sound(0x20b); Delay(0x64);
            Sound(0x310); Delay(0x64);
            Sound(0x417); Delay(0xc8);
        }
        NoSound();
        Delay(0x3e8);
    }
}


/* StageClear  (original offset 0x2309)
   Role: stage clear handling - advances to the next food/stage (at 11 it wraps back to 1
         and the enemies speed up), shows the time-left x100 bonus and the next food image. */
void StageClear(void)
{
    char s[7];              /* [bp-8]    string[6] */
    char tmp[0x100];        /* [bp-0x112] temporary buffer for FormatNumber / @Concat */
    int  all_clear = 0;     /* [Not in original] was the last stage cleared? */
    int  clear_vgm = 0;     /* [Not in original] is the fanfare played on AdLib? */

    SoundJingleStop();          /* stop any eating sound still playing */

    player_dead = 0;
    stage_cleared = 0;

    AcReset();
    ClearDevice();

    stage++;               /* next stage */

    /* Next stage's food picture.  Stages 1-10 use the original 10, stages 11-20 the
       new 10 from 16X16B.DAT (if the file is missing, the originals are reused as before) */
    food_tile = FoodTile(stage);
    round_no = stage;      /* stage number shown on screen (the original showed the total round count) */

    /* [Differs from original] After the last stage the original went back to stage 1 with enemies
       +2 faster and looped forever.  Here stage 20 is the end, so the congratulations screen
       is shown and the game ends.  (The original rule is kept as-is in bongbong.c) */
    if (stage == STAGE_MAX + 1)
        all_clear = 1;

    /* add time left x 100 to the score (longint) */
    score += (long)time_left * 100;
    UpdateHiScore();

    /* "BONUS is +nnnn" - build 6 digits, then cut the first 2 and show only 4 */
    FormatNumber((long)time_left * 100, '0', tmp);
    strcopy(s, tmp, 6);                     /* @StrCopy */
    Delete(s, 1, 2);                        /* @Delete  */

    strcopy(tmp, "보너스 +", 0xff);         /* @Concat */
    strcat(tmp, s);
    SetTextJustify(1, 2);
    OutTextXY(160, 0x51, tmp);              /* [Differs from original] one cell (16 px) higher */
    SetTextJustify(0, 2);
    GfxFlip();

    /* Clear fanfare.  [Not in original] With an AdLib BB02.VGM plays;
       without one the PC speaker plays do-mi-sol-do as before. */
    clear_vgm = VgmPlay(CLEAR_VGM);
    if (!clear_vgm) {
        Sound(0x20b); Delay(0x64);
        Sound(0x293); Delay(0x64);
        Sound(0x310); Delay(0x64);
        Sound(0x417); Delay(0x64);
        NoSound();
    } else {
        Delay(0x190);                       /* hear the start of the fanfare before moving on */
    }

    /* [Not in original] If the last stage was cleared, show the congratulations screen and end the game */
    if (all_clear) {
        Delay(0x2bc);
        AllClearScreen();
        stage    = STAGE_MAX;               /* restore so the array bounds are not exceeded */
        lives    = 0;                       /* leaves GameLoop */
        move_dir = 0;
        return;
    }

    /* show a picture of the next stage's food */
    OutTextXY(0x90, 0x72, "다음 먹이는");   /* [Differs from original] one cell higher */
    PutImage(0xd8, 0x6e, sprite[food_tile], 0 /*CopyPut*/);
    GfxFlip();

    /* [Differs from original] Wait until the fanfare ends (without one, 1.5 s as before).
       The screen keeps running while waiting, so the tune keeps playing. */
    if (clear_vgm) {
        long end = TicksMs() + 3500L;
        while (VgmBusy() && TicksMs() < end) FrameSync(60);
    } else {
        Delay(0x5dc);                       /* 1.5 s */
    }

    RestartStage();                            /* set up the new stage screen */
}


/* ===========================================================================
   [Not in original]  high score table / pause / sound off / continue / demo play
   =========================================================================== */

/* ---- High score table (BONG.HI) ------------------------------------------- */

#define HI_N     5               /* keep up to five entries */
#define HI_CH    3               /* three-letter names */

static char hi_name[HI_N][HI_CH + 1];
static long hi_val[HI_N];
static byte hi_dirty;            /* is there something to save? */

static void HiDefault(void)
{
    static const char *nm[HI_N] = { "TKL", "SKY", "DOS", "BNG", "M89" };
    static const long sc[HI_N]  = { 30000L, 24000L, 18000L, 12000L, 6000L };
    int i, k;
    for (i = 0; i < HI_N; i++) {
        for (k = 0; k < HI_CH; k++) hi_name[i][k] = nm[i][k];
        hi_name[i][HI_CH] = '\0';
        hi_val[i] = sc[i];
    }
}

void LoadHiScores(void)
{
    FILE *fp;
    int i, k;

    HiDefault();

    fp = fopen("BONG.HI", "r");
    if (fp) {
        for (i = 0; i < HI_N; i++) {
            char nm[32];
            long v;
            if (fscanf(fp, "%8s %ld", nm, &v) != 2) break;
            for (k = 0; k < HI_CH; k++) hi_name[i][k] = nm[k] ? nm[k] : ' ';
            hi_name[i][HI_CH] = '\0';
            if (v < 0L) v = 0L;
            hi_val[i] = v;
        }
        fclose(fp);
    }
    hi_score = hi_val[0];
    hi_dirty = 0;
}

void SaveHiScores(void)
{
    FILE *fp;
    int i;
    if (!hi_dirty) return;
    fp = fopen("BONG.HI", "w");
    if (!fp) return;                        /* if it can't be written, skip silently */
    for (i = 0; i < HI_N; i++)
        fprintf(fp, "%s %ld\n", hi_name[i], hi_val[i]);
    fclose(fp);
    hi_dirty = 0;
}

/* Update the "high" field at the top of the screen with the current score (call whenever the score changes) */
static void UpdateHiScore(void)
{
    char tmp[0x100];
    if (score <= hi_score) return;
    hi_score = score;
    SetFillStyle(1, 0);
    Bar(HUD_HIN_X, HUD_Y, HUD_HIN_X + 6 * NUM_W, 0xc7);
    SetColor(3);
    FormatNumber(hi_score, '0', tmp);
    OutTextXY(HUD_HIN_X, HUD_Y, tmp);
}

/* Does this score make the table?  If so its place (0..4), else -1 */
static int HiRank(long sc)
{
    int i;
    for (i = 0; i < HI_N; i++)
        if (sc > hi_val[i]) return i;
    return -1;
}

/* Insert into the table (name left blank; EnterName fills it in) */
static void HiInsert(int rank, long sc)
{
    int i, k;
    for (i = HI_N - 1; i > rank; i--) {
        for (k = 0; k <= HI_CH; k++) hi_name[i][k] = hi_name[i-1][k];
        hi_val[i] = hi_val[i-1];
    }
    for (k = 0; k < HI_CH; k++) hi_name[rank][k] = 'A';
    hi_name[rank][HI_CH] = '\0';
    hi_val[rank] = sc;
    hi_dirty = 1;
}

/* Three-letter name entry.  Up/Down change the letter, Left/Right the position, Space or Enter finish. */
static const char HI_SET[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .-";

/* Can a typed character be used in a name? (A-Z 0-9 space . -) */
static int NameChar(char c)
{
    int i;
    if (c >= 'a' && c <= 'z') c = (char)(c - 32);
    for (i = 0; i < (int)sizeof HI_SET - 1; i++)
        if (HI_SET[i] == c) return c;
    return 0;
}

/* Three-letter name entry.
   [Fix] Previously letters had to be cycled one at a time with the arrows, which was tedious.
          Now you just type them.  Backspace deletes, Enter finishes.
          (Left/Right arrows still move the position to overwrite)
   [Fix] The prompt text overflowed the box, so the box was widened and the text split into two lines. */
#define NAME_BOX_X0  48
#define NAME_BOX_X1 272
#define NAME_BOX_Y0  70
#define NAME_BOX_Y1 162
#define NAME_CELL    24          /* width of one letter slot */
#define NAME_Y      100          /* row where the name is drawn */
#define NAME_LINE   118          /* its underline */

static void EnterName(int rank)
{
    int pos = 0, i, k;
    char buf[HI_CH + 1];

    for (i = 0; i < HI_CH; i++) buf[i] = ' ';      /* start blank */
    buf[HI_CH] = '\0';

    /* [Not in original] The high score screen tune plays while the name is entered too.
       (the same tune continues straight into the following RankingScreen) */
    if (!VgmIsPlaying(HISCORE_VGM)) VgmPlay(HISCORE_VGM);

    for (;;) {
        char c;
        int  x0 = 160 - (HI_CH * NAME_CELL) / 2;

        SetFillStyle(1, 0);
        Bar(NAME_BOX_X0, NAME_BOX_Y0, NAME_BOX_X1, NAME_BOX_Y1);
        SetColor(3);
        Rectangle(NAME_BOX_X0, NAME_BOX_Y0, NAME_BOX_X1, NAME_BOX_Y1);

        SetTextJustify(1, 2);
        OutTextXY(160, 78, "새 기록입니다 !");

        /* Three letter slots side by side.  Only the current slot's underline is bright. */
        for (i = 0; i < HI_CH; i++) {
            char s[2];
            s[0] = buf[i]; s[1] = '\0';
            SetColor(3);
            OutTextXY(x0 + i * NAME_CELL + NAME_CELL / 2, NAME_Y, s);
            SetColor(i == (pos < HI_CH ? pos : HI_CH - 1) ? 3 : 1);
            Line(x0 + i * NAME_CELL + 3, NAME_LINE,
                 x0 + i * NAME_CELL + NAME_CELL - 4, NAME_LINE);
        }

        SetColor(3);
        OutTextXY(160, 128, "이름을 치고 엔터를 누르세요");
        OutTextXY(160, 144, "백스페이스 = 한 글자 지우기");
        SetTextJustify(0, 2);
        GfxFlip();

        /* [Differs from original] Blocking in ReadKey would stop the tune meanwhile.
           Run frames while waiting for a key. */
        while (!KeyPressed())
            FrameSync(60);
        c = ReadKey();

        if (c == '\r' || c == 0x1b) break;         /* Enter / Esc = done */
        if (c == 8) {                              /* Backspace = delete */
            if (pos > 0) pos--;
            buf[pos] = ' ';
            continue;
        }
        if (c == 0) {                              /* extended key - Left/Right moves the position */
            c = ReadKey();
            if (c == 0x4b) { if (pos > 0) pos--; }
            else if (c == 0x4d) { if (pos < HI_CH) pos++; }
            else if (c == 0x53 && pos < HI_CH) buf[pos] = ' ';   /* Del */
            continue;
        }
        c = (char)NameChar(c);
        if (c && pos < HI_CH) {                    /* a typeable character */
            buf[pos] = c;
            pos++;                                 /* typing all three letters moves to the end */
        }
    }

    for (k = 0; k < HI_CH; k++) hi_name[rank][k] = buf[k];
    hi_name[rank][HI_CH] = '\0';
    hi_dirty = 1;
}

/* Verification hook (so the test harness can draw the name-entry screen) */
void SmoothNameHook(int rank) { EnterName(rank); }
const char *SmoothNameGet(int rank) { return hi_name[rank]; }

/* Show the high score table */
void RankingScreen(int mark)
{
    char s[40], num[0x100];
    int i, y;

    ClearDevice();
    SetColor(3);
    Rectangle(0, 0, 0x13f, 0xc7);
    SetTextJustify(1, 2);
    OutTextXY(160, 20, "==== 최고 기록 ====");

    y = 48;
    for (i = 0; i < HI_N; i++) {
        int n = 0;
        s[n++] = (char)('1' + i);
        s[n++] = '.';
        s[n++] = ' ';
        s[n++] = hi_name[i][0];
        s[n++] = hi_name[i][1];
        s[n++] = hi_name[i][2];
        s[n++] = ' ';
        s[n++] = ' ';
        FormatNumber(hi_val[i], '0', num);
        {
            int k;
            for (k = 0; num[k] && n < 38; k++) s[n++] = num[k];
        }
        if (i == mark) { s[n++] = ' '; s[n++] = '<'; }
        s[n] = '\0';
        OutTextXY(160, y, s);
        y += 18;
    }

    OutTextXY(160, 0xb0, "아무 키나 누르세요 !");
    SetTextJustify(0, 2);
    GfxFlip();

    while (KeyPressed()) { if (ReadKey() == 0) ReadKey(); }

    /* [Not in original] High score screen tune (BB06.VGM, loops endlessly).
       If we came here after name entry it is already playing, so it just continues.
       Frames must keep running while waiting for a key for the tune to play. */
    if (!VgmIsPlaying(HISCORE_VGM)) VgmPlay(HISCORE_VGM);
    while (!KeyPressed())
        FrameSync(60);
    if (ReadKey() == 0) ReadKey();
    VgmStop();
}


/* ---- Pause / sound off --------------------------------------------------- */

/* Roll the game clock back so it does not advance while paused */
static void ClockResync(void)
{
    int i;
    SetTime(0, 0, 0, 0);
    for (i = 1; i <= ENEMY_MAX; i++) enemy_last_move[i] = 0.0;
    platform_last_move = 0.0;
}

static void PauseScreen(void)
{
    char c;

    NoSound();

    /* [Fix] The pause box is not left on the background page either */
    GfxStatic(0);
    SetFillStyle(1, 0);
    Bar(0x78, 0x62, 0xc8, 0x76);
    SetColor(3);
    Rectangle(0x78, 0x62, 0xc8, 0x76);
    SetTextJustify(1, 2);
    OutTextXY(160, 0x67, "멈 춤");
    SetTextJustify(0, 2);
    GfxFlip();

    /* [Fix] Blocking in ReadKey stops the tune meanwhile and the AdLib keeps
       holding the last note.  Run frames until a key arrives. */
    while (!KeyPressed())
        FrameSync(60);

    for (;;) {                              /* any key resumes */
        c = ReadKey();
        if (c == 0) { ReadKey(); break; }
        if (c == 0x1b) { quit_flag = 1; last_key = 0x1b; break; }
        break;
    }

    GfxRestoreRect(0x78, 0x62, 0xc8 - 0x78 + 1, 0x76 - 0x62 + 1);  /* erase the box */
    GfxStatic(1);
    GfxFlip();
    ClockResync();
}

/* Briefly announce sound off/on at the bottom of the screen */
static void SoundToggle(void)
{
    long end;

    SetSoundOn(!GetSoundOn());
    NoSound();

    /* [Fix] Turning the sound back on restarts the game tune right away.
       (SetSoundOn(0) unloads the tune via VgmStop, so just turning it on
        left everything silent until the next stage) */
    if (GetSoundOn() && !VgmIsPlaying(STAGE_VGM))
        VgmPlay(STAGE_VGM);

    /* [Fix] The notice is not left on the background page.  Previously it was
       drawn onto the background too, so the box stayed stuck on screen. */
    GfxStatic(0);
    SetFillStyle(1, 0);
    Bar(0x78, 0x62, 0xc8, 0x76);
    SetColor(3);
    Rectangle(0x78, 0x62, 0xc8, 0x76);
    SetTextJustify(1, 2);
    OutTextXY(160, 0x67, GetSoundOn() ? "소리 켬" : "소리 끔");
    SetTextJustify(0, 2);
    GfxFlip();

    /* Keep running frames while waiting - that is what keeps the tune playing */
    end = TicksMs() + 700;
    while (TicksMs() < end)
        FrameSync(60);

    GfxRestoreRect(0x78, 0x62, 0xc8 - 0x78 + 1, 0x76 - 0x62 + 1);  /* erase the box */
    GfxStatic(1);
    GfxFlip();
    ClockResync();
}


/* ---- Continue ------------------------------------------------------------ */

byte continue_flag;              /* if 1, GameLoop continues from that stage */

/* Wait while counting down 10 seconds.  A key press gives 1 (continue), timing out gives 0 */
static int ContinueScreen(void)
{
    int n;
    char s[8];

    while (KeyPressed()) { if (ReadKey() == 0) ReadKey(); }

    /* [Not in original] A tense tune plays while counting down (looping).
       On leaving, the next screen (stage restart / game over) switches to its own tune. */
    VgmPlay(CONT_VGM);

    for (n = 9; n >= 0; n--) {
        long end = TicksMs() + 1000;

        SetFillStyle(1, 0);
        Bar(80, 88, 240, 136);
        SetColor(3);
        Rectangle(80, 88, 240, 136);
        SetTextJustify(1, 2);
        OutTextXY(160,  92, "이어서 하시겠습니까 ?");
        OutTextXY(160, 108, "Y = 예    N = 아니오");
        Str((long)n, 0, s);
        OutTextXY(160, 122, s);
        SetTextJustify(0, 2);
        GfxFlip();

        while (TicksMs() < end) {
            if (KeyPressed()) {
                char c = ReadKey();
                /* [Fix] Previously any key continued.  Even "N"
                   continued, so asking was pointless.  Now only Y/N are accepted. */
                if (c == 0) { ReadKey(); continue; }        /* ignore extended keys */
                if (c == 'n' || c == 'N' || c == 0x1b) { VgmStop(); return 0; }
                if (c == 'y' || c == 'Y' || c == ' ' || c == '\r') { VgmStop(); return 1; }
                /* any other key is ignored */
            }
            FrameSync(60);
        }
    }
    VgmStop();                          /* time ran out */
    return 0;
}


/* Verification hook */
void SmoothContHook(void) { (void)ContinueScreen(); }

/* ---- Demo play (attract mode) --------------------------------------------
   If no key is pressed on the title for a while, the computer plays to show the game.
   This is the autopilot used to build the stages, moved into the game as-is.
   It moves in the same order a person would think:
     1. find the shortest path from here to the remaining food
     2. check whether that first move is safe - whether it can escape to a ladder before a duck arrives
     3. if not, back off toward a ladder, leave the floor, and wait for the duck to pass
   -------------------------------------------------------------------------- */

enum { D_L, D_R, D_JL, D_JR, D_U, D_D, D_NONE };

#define DM(c,r)   map_cur[stage * 240 + (c) * 12 + (r)]
#define D_NN      (21 * 12)
#define D_IX(c,r) ((c) * 12 + (r))

static int d_dst[D_NN], d_prv[D_NN], d_mv[D_NN];
static int d_target = -1;

static int d_walkrow(int r) { return r == 2 || r == 5 || r == 8 || r == 11; }

static int d_stand(int c, int r)
{
    if (c < 1 || c > 20) return 0;
    if (c == 20 && r != 11) return 0;
    if (!d_walkrow(r)) return 0;
    if (DM(c, r) == 7) return 0;                /* tack */
    if (DM(c, r + 1) == 1) return 0;            /* nothing underfoot */
    return 1;
}

static int d_ladder(int c, int r) { return r >= 1 && r <= 11 && DM(c, r) == 6; }

/* Time (ms) for an enemy (or the platform) to reach that cell.  Due to the original's habit of
   rolling the clock back every second, an enemy sometimes gets a free extra cell, so assume it arrives one cell early. */
static int d_etime(int c, int r)
{
    int best = 1 << 24, i;
    if (!d_walkrow(r)) return best;
    for (i = 1; i <= ENEMY_MAX; i++) {
        int spd = ENEMY_SPEED(i), p, dd, j, step;
        if (!enemy_col[i] || enemy_row[i] != r || !spd) continue;
        p = enemy_col[i]; dd = enemy_dir[i]; step = 1000 / spd;
        if (p == c) return 0;
        for (j = 1; j <= 40; j++) {
            p += dd;
            if (p >= 19) { p = 19; dd = -1; }
            if (p <= 1)  { p = 1;  dd = 1;  }
            if (p == c) { if ((j - 1) * step < best) best = (j - 1) * step; break; }
        }
    }
    if (platform_on && platform_row == r) {
        int p = platform_col, dd = platform_dir, j;
        if (p == c) return 0;
        for (j = 1; j <= 40; j++) {
            p += dd;
            if (p >= 19) { p = 19; dd = -1; }
            if (p <= 1)  { p = 1;  dd = 1;  }
            if (p == c) { if ((j - 1) * 800 < best) best = (j - 1) * 800; break; }
        }
    }
    return best;
}

/* Is this a cell from which you can escape the duck? */
static int d_refuge(int c, int r)
{
    if (DM(c, r) == 6) return 1;                     /* ladder going up */
    if (r + 1 <= 11 && DM(c, r + 1) == 6) return 1;  /* ladder going down */
    if (r == 11 && c == 20) return 1;                /* corner the ducks can't reach */
    return 0;
}

/* Time (ms) from that cell to a refuge.  Paths blocked by enemies are excluded. */
static int d_rtime(int c, int r)
{
    int d[21], i, n, rmax = (r == 11) ? 20 : 19;
    if (!d_walkrow(r)) return 0;
    for (i = 0; i <= 20; i++) d[i] = 1 << 24;
    d[c] = 0;
    for (n = 0; n < 24; n++) {
        int ch = 0, p;
        for (p = 1; p <= 20; p++) {
            if (d[p] >= (1 << 24)) continue;
            if (p > 1 && d_stand(p-1, r) && d[p] + 90 < d[p-1]
                && d_etime(p-1, r) > d[p] + 340) { d[p-1] = d[p] + 90; ch = 1; }
            if (p < rmax && d_stand(p+1, r) && d[p] + 90 < d[p+1]
                && d_etime(p+1, r) > d[p] + 340) { d[p+1] = d[p] + 90; ch = 1; }
            if (p > 2 && d_stand(p-2, r) && d[p] + 250 < d[p-2]
                && d_etime(p-2, r) > d[p] + 500
                && d_etime(p-1, r) > d[p] + 300) { d[p-2] = d[p] + 250; ch = 1; }
            if (p <= 17 && d_stand(p+2, r) && d[p] + 250 < d[p+2]
                && d_etime(p+2, r) > d[p] + 500
                && d_etime(p+1, r) > d[p] + 300) { d[p+2] = d[p] + 250; ch = 1; }
        }
        if (!ch) break;
    }
    {
        int best = 1 << 24, p;
        for (p = 1; p <= 20; p++)
            if (d[p] < best && d_refuge(p, r)) best = d[p];
        return best;
    }
}

/* If the floor has exactly one enemy and plenty of room to run away from it, a distant
   ladder is survivable.  Original stages 1-10 have one per floor, so they play like this.
   From stage 11 there are two per floor, so this does not hold (it hides on a ladder instead). */
static int d_runaway(int c, int r)
{
    int n = 0, side = 0, i, k, room = 0, dir;

    for (i = 1; i <= ENEMY_MAX; i++) {
        if (!enemy_col[i] || enemy_row[i] != r || !ENEMY_SPEED(i)) continue;
        if (enemy_col[i] == c) return 0;
        n++;
        side = (enemy_col[i] < c) ? 1 : -1;      /* enemy on the left -> go right */
    }
    if (platform_on && platform_row == r) return 0;   /* give up if the platform is there too */
    if (n == 0) return 1;                        /* no enemies on this floor */
    if (n != 1) return 0;                        /* with two it could get caught between */

    dir = side;
    for (k = 1; k <= 5; k++) {
        if (!d_stand(c + dir * k, r)) break;
        room++;
    }
    return room >= 3;
}

/* [Not in original] A stage that failed once is tried a little bolder the second time.
   Halving the margin is riskier, but cuts the time spent standing still. */
int d_bold;

/* extra means "allow this much more margin".  Used when stepping off a ladder -
   if a duck approaches while stepping off and it has to dodge again immediately,
   it looks like it is bobbing up and down. */
/* How many cells from that cell to the nearest enemy (a large number if none) */
static int d_edist(int c, int r)
{
    int best = 99, i, d;
    if (!d_walkrow(r)) return best;
    for (i = 1; i <= ENEMY_MAX; i++) {
        if (!enemy_col[i] || enemy_row[i] != r || !ENEMY_SPEED(i)) continue;
        d = enemy_col[i] - c; if (d < 0) d = -d;
        if (d < best) best = d;
    }
    if (platform_on && platform_row == r) {
        d = platform_col - c; if (d < 0) d = -d;
        if (d < best) best = d;
    }
    return best;
}

/* Does this cell have room to back off at least one step away from the duck?
   Used to pick out "dead-end cells" with holes on both sides that can only be left
   by a two-cell jump (like cell 14 on the top row of original stage 10).  In such a cell
   you get caught even if the duck is several cells away. */
static int d_backout(int c, int r)
{
    int i, away = 0, nd = 99, n = 0, d;
    if (!d_walkrow(r)) return 1;
    for (i = 1; i <= ENEMY_MAX; i++) {
        if (!enemy_col[i] || enemy_row[i] != r || !ENEMY_SPEED(i)) continue;
        n++;
        d = enemy_col[i] - c; if (d < 0) d = -d;
        if (d < nd) { nd = d; away = (enemy_col[i] > c) ? -1 : 1; }
    }
    if (platform_on && platform_row == r) {
        d = platform_col - c; if (d < 0) d = -d;
        if (!n || d < nd) { nd = d; away = (platform_col > c) ? -1 : 1; }
        n++;
    }
    if (!n) return 1;                            /* no duck on this row */
    if (d_refuge(c, r)) return 1;                /* ladders and the corner are always fine */
    {   /* How many steps can it back away from the duck (jumping over one hole)?
           If it can only back off a single step there is no next move, so do not enter. */
        int k, p = c, steps = 0;
        for (k = 0; k < 4; k++) {
            if      (d_stand(p + away, r))     p += away;
            else if (d_stand(p + away * 2, r)) p += away * 2;
            else break;
            steps++;
            if (d_refuge(p, r)) return 1;        /* there is a ladder that way */
        }
        return steps >= 2;
    }
}

/* Beyond this many cells away, move on even if the ladder is far.
   People play like that too - if the duck is far off, just go, and get out when it comes close.
   Without this, "a row with no ladder within 900ms" is judged dangerous as a whole even
   with the duck at the far end, and it never takes a step. */
#define D_FAR_CELLS 3            /* move if more than three cells away.
                                    larger values play more cautiously
                                    (2 less hesitant / 3 normal / 4 cautious) */

static int d_safe_ex(int c, int r, int extra)
{
    static const int marg[3] = { 800, 450, 250 };
    static const int runm[3] = { 600, 400, 250 };
    /* A cell whose feet already touch a ladder (or the corner).  If a duck comes, it can
       just climb from there to dodge, so there is no reason to demand as much margin as elsewhere.
       Without this, "stepping down onto a ladder cell" would demand 1.2 s, so it would
       keep missing the brief gap while the duck turns at the far end (bottom row of original
       stage 5) and only bob up and down on the ladder. */
    static const int refm[3] = { 400, 300, 200 };
    /* A "dead-end cell" with nowhere to back off takes time just to enter and leave.
       If the test for entering is looser than the test for leaving, it goes in and
       cannot get out, standing there to be caught (cell 19 on the top row of original stage 9).
       Such cells are entered only with this much more margin. */
    static const int pockm[3] = { 700, 500, 300 };
    int rt, et, pk;
    if (!d_walkrow(r)) return 1;                /* middle ladder cells are safe */
    et = d_etime(c, r);
    pk = d_backout(c, r) ? 0 : pockm[d_bold];
    if (!pk && d_edist(c, r) > D_FAR_CELLS && et > 400 + extra)
        return 1;                               /* far enough, with room to back off */
    rt = d_rtime(c, r);
    if (rt == 0 && et > refm[d_bold] + extra) return 1;   /* a cell it can dodge from right away */
    if (rt <= 900 && et > rt + marg[d_bold] + extra + pk) return 1;
    if (!pk && et > runm[d_bold] + extra && d_runaway(c, r)) return 1;
    return 0;
}

static int d_safe(int c, int r) { return d_safe_ex(c, r, 0); }

/* Path to the remaining food (each step counted in milliseconds) */
static void d_plan(int sc, int sr)
{
    int i, n;
    for (i = 0; i < D_NN; i++) { d_dst[i] = 1 << 28; d_prv[i] = -1; d_mv[i] = D_NONE; }
    d_dst[D_IX(sc, sr)] = 0;
    for (n = 0; n < 40; n++) {
        int changed = 0, c, r;
        for (c = 1; c <= 20; c++) for (r = 1; r <= 11; r++) {
            int u = D_IX(c, r), d = d_dst[u];
            int to[6], cost[6], mv[6], k, nm = 0;
            if (d >= (1 << 28)) continue;
            if (!(d_stand(c, r) || d_ladder(c, r))) continue;
            if (d_walkrow(r)) {
                int rmax = (r == 11) ? 20 : 19;
                if (c > 1 && d_stand(c-1, r))   { to[nm]=D_IX(c-1,r); cost[nm]=75;  mv[nm]=D_L;  nm++; }
                if (c < rmax && d_stand(c+1, r)){ to[nm]=D_IX(c+1,r); cost[nm]=75;  mv[nm]=D_R;  nm++; }
                if (c > 2 && d_stand(c-2, r))   { to[nm]=D_IX(c-2,r); cost[nm]=250; mv[nm]=D_JL; nm++; }
                if (c <= 17 && d_stand(c+2, r)) { to[nm]=D_IX(c+2,r); cost[nm]=250; mv[nm]=D_JR; nm++; }
                if (DM(c, r) == 6 && r > 1)     { to[nm]=D_IX(c,r-1); cost[nm]=80;  mv[nm]=D_U;  nm++; }
                if (r < 11 && DM(c, r+1) == 6)  { to[nm]=D_IX(c,r+1); cost[nm]=80;  mv[nm]=D_D;  nm++; }
            } else {
                if (r > 1 && (DM(c,r-1) == 6 || d_stand(c, r-1)))
                    { to[nm]=D_IX(c,r-1); cost[nm]=80;  mv[nm]=D_U; nm++; }
                if (r < 11 && (DM(c,r+1) == 6 || d_stand(c, r+1)))
                    { to[nm]=D_IX(c,r+1); cost[nm]=80;  mv[nm]=D_D; nm++; }
            }
            for (k = 0; k < nm; k++) {
                int tc = to[k] / 12, tr = to[k] % 12;
                if (DM(tc, tr) == 0x1e) cost[k] += 4000;   /* avoid platform spawn tiles */
                if (d + cost[k] < d_dst[to[k]]) {
                    d_dst[to[k]] = d + cost[k];
                    d_prv[to[k]] = u; d_mv[to[k]] = mv[k];
                    changed = 1;
                }
            }
        }
        if (!changed) break;
    }
}

/* [Not in original] Path finding ignores the ducks.  So if the "nearest food"
   happens to be unreachable because of a duck, it stares that way and paces back and forth
   in place (bottom row of original stage 9).  If it eats nothing for a while, that food is
   set aside for a bit and other food is taken first - people play like that too. */
#define D_BAN_N 6
static int  d_ban_cell[D_BAN_N];
static long d_ban_till[D_BAN_N];

static void d_ban_clear(void)
{
    int i;
    for (i = 0; i < D_BAN_N; i++) { d_ban_cell[i] = -1; d_ban_till[i] = 0; }
}

static int d_banned(int u)
{
    int i;
    for (i = 0; i < D_BAN_N; i++)
        if (d_ban_cell[i] == u && TicksMs() < d_ban_till[i]) return 1;
    return 0;
}

static void d_ban_add(int u, long ms)
{
    int i, slot = 0;
    for (i = 0; i < D_BAN_N; i++) if (d_ban_cell[i] == u) { slot = i; break; }
    if (i == D_BAN_N)
        for (i = 1; i < D_BAN_N; i++)            /* use the slot that expires first */
            if (d_ban_till[i] < d_ban_till[slot]) slot = i;
    d_ban_cell[slot] = u;
    d_ban_till[slot] = TicksMs() + ms;
}

/* First move toward the target (once chosen, it doesn't change until eaten) */
static int d_first(int sc, int sr)
{
    int c, r, best = -1, bd = 1 << 28, u;

    if (d_target >= 0) {
        int tc = d_target / 12, tr = d_target % 12;
        if (DM(tc, tr) == food_tile && d_dst[d_target] < (1 << 28)
            && !d_banned(d_target))
            { best = d_target; bd = d_dst[d_target]; }
        else d_target = -1;
    }
    if (best < 0) {
        int pass;
        /* Search first without the set-aside food; if none remains, search with everything again */
        for (pass = 0; pass < 2 && best < 0; pass++)
            for (c = 1; c <= 20; c++) for (r = 1; r <= 11; r++) {
                if (DM(c, r) != food_tile) continue;
                u = D_IX(c, r);
                if (pass == 0 && d_banned(u)) continue;
                if (d_dst[u] < bd) { bd = d_dst[u]; best = u; }
            }
    }
    if (best < 0 || bd >= (1 << 28)) { d_target = -1; return D_NONE; }
    d_target = best;
    u = best;
    while (d_prv[u] >= 0 && d_prv[u] != D_IX(sc, sr)) u = d_prv[u];
    if (d_prv[u] < 0) return D_NONE;
    return d_mv[u];
}

/* When stepping back from a ladder onto a floor after hiding, demand a much larger margin.
   With the same threshold (0.4 s) the decision flips each time a duck moves one cell closer,
   and it looks like it is bobbing up and down on the ladder.  "Wait until the duck has
   passed, then step off" is also what a person does. */
#define D_LAND_MS   700
extern int d_bold;               /* 0 normal / 1 bold / 2 bolder */
#define D_LANDV()  (d_bold == 0 ? D_LAND_MS : (d_bold == 1 ? 700 : 400))

/* After dodging onto a ladder, prevent stepping straight back onto that floor.
   If it steps off, cannot move sideways and dodges again, it looks like it is
   bobbing up and down on the ladder.  It stays on long enough for the duck to pass. */
#define D_HIDE_MS   300
static int  d_hide_row;          /* floor it fled from (0 if none) */
static long d_hide_until;        /* time until which it won't step back onto that floor */

/* Do not immediately reverse the previous vertical move (prevents bobbing on a ladder) */
#define D_TURN_MS  250
static int  d_last_v;            /* last vertical move (D_U / D_D / D_NONE) */
static long d_last_v_at;

static int d_v_ok(int mv)
{
    if (mv != D_U && mv != D_D) return 1;
    if (d_last_v == D_NONE) return 1;
    if (d_last_v == mv) return 1;                    /* the same direction is always fine */
    return TicksMs() - d_last_v_at >= D_TURN_MS;     /* reversing only after a moment */
}

static int d_land_ok(int rr)
{
    if (rr != d_hide_row) return 1;
    return TicksMs() >= d_hide_until;
}

static int d_movesafe(int mv, int c, int r);

/* Can it do anything right after stepping onto that cell?
   If it can't move sideways right after stepping off it dodges onto the ladder again, and when
   that repeats it looks like bobbing up and down.  "If stepping off is pointless, don't". */
static int d_progress_ok(int c, int r)
{
    if (DM(c, r) == food_tile) return 1;             /* there is food there */
    if (d_movesafe(D_L,  c, r)) return 1;
    if (d_movesafe(D_R,  c, r)) return 1;
    if (d_movesafe(D_JL, c, r)) return 1;
    if (d_movesafe(D_JR, c, r)) return 1;
    return 0;
}

/* May this move be made now?  While moving it is still in its original cell. */
/* [Not in original] When stepping from a ladder onto a floor, if a duck is in the way
   on the side it needs to go, it does not step off yet.  It cannot overtake a duck on
   the same row, so chasing the duck only repeats being pushed to the far end and
   coming back.  It waits on the ladder for the duck to pass, then crosses in one go
   once the way is clear - the same as a person would.
   (especially on rows with only one ladder at each end, like the bottom rows of original stages 5 and 9) */
static int d_clearside(int c, int r)
{
    int tc, dir, i, n = 0, ec = 0;
    /* Wait like this only on the first attempt.  When retrying after a failure, drop the
       waiting and squeeze in (some stages only clear that way - original stage 9). */
    if (d_bold) return 1;
    if (d_target < 0) return 1;
    tc = d_target / 12;
    if (tc == c) return 1;
    for (i = 1; i <= ENEMY_MAX; i++) {
        if (!enemy_col[i] || enemy_row[i] != r || !ENEMY_SPEED(i)) continue;
        n++; ec = enemy_col[i];
    }
    if (platform_on && platform_row == r) { n++; ec = platform_col; }
    /* Checked only when there is one duck.  From stage 11 there are two per floor, so the way
       is rarely clear, and applying this test too would keep it from ever stepping off the ladder. */
    if (n != 1) return 1;
    dir = (tc > c) ? 1 : -1;
    if ((ec - c) * dir > 0 && (tc - ec) * dir > 0) return 0;
    return 1;
}

static int d_movesafe(int mv, int c, int r)
{
    if (d_walkrow(r) && d_etime(c, r) <= 320) return 0;
    switch (mv) {
    case D_L:  return d_etime(c-1, r) > 320 && d_safe(c-1, r);
    case D_R:  return d_etime(c+1, r) > 320 && d_safe(c+1, r);
    case D_JL: return d_etime(c-1, r) > 400 && d_etime(c-2, r) > 500 && d_safe(c-2, r);
    case D_JR: return d_etime(c+1, r) > 400 && d_etime(c+2, r) > 500 && d_safe(c+2, r);
    /* Moving to a ladder cell (rows 4, 7, 10) is always safe.
       Only stepping onto a floor (rows 2, 5, 8, 11) gets the larger margin. */
    /* When stepping off, allow 600ms more margin, and only step off when it can
       do something right after landing */
    case D_U:  return !d_walkrow(r-1) || (d_land_ok(r-1) &&
                      d_etime(c, r-1) > D_LANDV() && d_safe_ex(c, r-1, 400) &&
                      d_clearside(c, r-1) && d_progress_ok(c, r-1));
    case D_D:  return !d_walkrow(r+1) || (d_land_ok(r+1) &&
                      d_etime(c, r+1) > D_LANDV() && d_safe_ex(c, r+1, 400) &&
                      d_clearside(c, r+1) && d_progress_ok(c, r+1));
    }
    return 0;
}

/* Flee: back off toward a ladder, and once on it leave the floor */
static int d_flee(int c, int r)
{
    static const int dc[4]   = { -1, 1, -2, 2 };
    static const int need[4] = { 320, 320, 500, 500 };
    static const int mvv[4]  = { D_L, D_R, D_JL, D_JR };
    int rmax = (r == 11) ? 20 : 19, k, away;
    int bestmv = D_NONE, bestrt = 1 << 24, bestet = 0;
    int deadmv = D_NONE, deadet = 0;             /* when only dead-end cells remain */

    if (!d_walkrow(r)) return D_NONE;

    if (d_refuge(c, r)) {
        if (DM(c, r) == 6 && r > 1) return D_U;
        if (r < 11 && DM(c, r + 1) == 6) return D_D;
        if (r == 11 && c == 20) return D_NONE;      /* in the corner, just stay put */
    }
    /* If the floor has only one duck, backing off one cell away from it only needs
       "me to get there first".  A person takes 0.09 s per cell and a duck 0.2 s, so
       even running the same way it stays ahead.  Without this, when a duck comes alongside
       it thinks there is nowhere to flee and just bobs up and down on the ladder. */
    away = 0;
    {
        int i, n = 0, nd = 99;
        for (i = 1; i <= ENEMY_MAX; i++) {
            if (!enemy_col[i] || enemy_row[i] != r || !ENEMY_SPEED(i)) continue;
            n++;
            if (abs(enemy_col[i] - c) < nd) {
                nd = abs(enemy_col[i] - c);
                away = (enemy_col[i] > c) ? -1 : 1;
            }
        }
        if (n != 1 || (platform_on && platform_row == r)) away = 0;
    }

    for (k = 0; k < 4; k++) {
        int nc = c + dc[k], rt, et, req;
        if (nc < 1 || nc > rmax) continue;
        if ((dc[k] == -2 && c < 3) || (dc[k] == 2 && c > 17)) continue;
        if (!d_stand(nc, r)) continue;
        if (dc[k] == -2 && d_etime(c - 1, r) < 400) continue;
        if (dc[k] ==  2 && d_etime(c + 1, r) < 400) continue;
        et = d_etime(nc, r);
        req = need[k] + (d_refuge(nc, r) ? 0 : 200);
        if (away && dc[k] == away) req = 150;    /* one cell away from the duck */
        else if (away && dc[k] == away * 2 && req > 350) req = 350;  /* two cells away */
        if (et < req) continue;
        if (!d_backout(nc, r)) {                 /* a cell it can't back out of once entered */
            if (et > deadet) { deadet = et; deadmv = mvv[k]; }
            continue;
        }
        rt = d_rtime(nc, r);
        if (rt < bestrt || (rt == bestrt && et > bestet)) {
            bestrt = rt; bestet = et; bestmv = mvv[k];
        }
    }
    if (bestmv == D_NONE) return deadmv;         /* if that is all there is, so be it */
    return bestmv;
}

/* If the move was dodging onto a ladder to leave the floor, avoid that floor for a while */
static void d_mark_hide(int mv, int r)
{
    if (!d_walkrow(r)) return;
    if (mv != D_U && mv != D_D) return;
    d_hide_row = r;
    d_hide_until = TicksMs() + D_HIDE_MS;
}

/* The move to make this turn */
static int DemoThink(void)
{
    int c = player_col, r = player_row, mv, k;

    if (move_dir || stage_cleared || player_dead) return D_NONE;

    d_plan(c, r);
    mv = d_first(c, r);

    if (d_walkrow(r) && r != d_hide_row) d_hide_row = 0;   /* moved to another floor */

    if (!d_safe(c, r)) {                        /* if the current spot is dangerous, flee first */
        k = d_flee(c, r);
        if (k != D_NONE) { d_mark_hide(k, r); return k; }
    }
    if (mv != D_NONE && d_v_ok(mv) && d_movesafe(mv, c, r))
        return mv;

    k = d_flee(c, r);                           /* if it can't go, back off and wait */
    d_mark_hide(k, r);
    return k;
}

/* Actually make the chosen move (called directly, bypassing the keyboard) */
static void DemoDo(int mv)
{
    switch (mv) {
    case D_L:  WalkLeft();  break;
    case D_R:  WalkRight(); break;
    case D_JL: if (player_sprite == 0x0a) JumpMove(); else WalkLeft();  break;
    case D_JR: if (player_sprite == 0x0e) JumpMove(); else WalkRight(); break;
    case D_U:  d_last_v = D_U; d_last_v_at = TicksMs(); ClimbUp();   break;
    case D_D:  d_last_v = D_D; d_last_v_at = TicksMs(); ClimbDown(); break;
    default:   break;
    }
}

/* Write "demo play" at the top of the screen */
static void DemoBanner(void)
{
    SetTextJustify(1, 2);
    SetColor(3);
    OutTextXY(160, 2, "시범 플레이 - 아무 키나 누르면 시작");
    SetTextJustify(0, 2);
}

/* One demo play stage.  Ends on a key press, death, or when time runs out.
   Return value: 1 = a person pressed a key (the game should start) */
int demo_end;

/* One demo play stage.
   Return value: 1 cleared / 0 died or time ran out / -1 a person pressed a key */
/* If the autopilot eats nothing for this long, it gives up on that stage.
   On stages that don't suit this autopilot, like original stages 5, 6 and 9, standing still for 100 s
   makes viewers feel "it froze on stage 6". */
#ifndef DEMO_STUCK_MS
#define DEMO_STUCK_MS  30000L
#endif

int DemoStageTest(int st, long ms);
static char demo_hit;            /* key pressed during the demo ('D' means full demo) */


/* If no target is eaten for this long, that food is set aside for a while */
#define D_SWITCH_MS   6000L
#define D_BAN_MS     12000L

static int DemoStage(int st, long limit_ms)
{
    long end, last_eat, switch_at;
    int  food_was;

    demo_end = 0;
    stage = st;
    round_no = st;
    food_tile = FoodTile(stage);
    player_dead = 0; stage_cleared = 0; move_dir = 0;
    d_target = -1;
    d_ban_clear();
    d_hide_row = 0; d_hide_until = 0;
    d_last_v = D_NONE; d_last_v_at = 0;
    platform_on = 0;
    eat_pose_end = 0;

    /* Rows the enemies stand on.  StartNewGame normally sets these, but demo play
       runs before a game starts, so they are filled in directly here. */
    enemy_row[1] = 0x0b;
    enemy_row[2] = 8;
    enemy_row[3] = 5;
    enemy_row[4] = 2;

    RestartStage();
    DemoBanner();
    GfxFlip();

    end       = TicksMs() + limit_ms;
    last_eat  = TicksMs();
    switch_at = TicksMs();
    food_was  = food_left[stage];

    while (TicksMs() < end) {

        if (food_left[stage] != food_was) {      /* ate one */
            food_was  = food_left[stage];
            last_eat  = TicksMs();
            switch_at = TicksMs();
        }
        if (TicksMs() - last_eat > DEMO_STUCK_MS)
            return 0;                            /* can't eat anything - next stage */

        /* If it has just been staring for a long time, set that food aside and go elsewhere first */
        if (TicksMs() - switch_at > D_SWITCH_MS) {
            if (d_target >= 0) d_ban_add(d_target, D_BAN_MS);
            d_target  = -1;
            switch_at = TicksMs();
        }

        FrameSync(120);

        if (KeyPressed()) {                     /* a person is here */
            char c = ReadKey();
            demo_hit = 0;
            if (c == 0) c = ReadKey();
            else if (c == 0x1b) { quit_flag = 1; last_key = 0x1b; }
            else if (c == 'd' || c == 'D') demo_hit = 'D';   /* full demo */
            SoundJingleStop();
            return -1;
        }

        if (stage_cleared) return 1;
        if (player_dead)   { demo_end = (time_left <= 0) ? 3 : 1; return 0; }

        if (move_dir == -1)      LandLeft();
        else if (move_dir == 1)  LandRight();
        else {
            int mvx = DemoThink();
#ifdef DEMO_TRACE2
            {
                static long idle_since = 0; static int lc = -1, lr = -1;
                if (mvx != D_NONE || player_col != lc || player_row != lr) {
                    idle_since = TicksMs(); lc = player_col; lr = player_row;
                    if (mvx != D_NONE)
                        printf("%6ld (%2d,%2d) 수%d\n",
                               TicksMs(), player_col, player_row, mvx);
                } else if (TicksMs() - idle_since > 3000) {
                    int c = player_col, r = player_row, i;
                    idle_since = TicksMs();
                    printf("!! 멈춤 %6ld 칸(%d,%d) 계획수=%d\n", TicksMs(), c, r,
                           (d_plan(c,r), d_first(c,r)));
                    printf("   목표=(%d,%d) 안전=%d\n", d_target/12, d_target%12,
                           d_safe(c,r));
                    if (r < 11) printf("   아래(%d,%d): 땅=%d et=%d safe400=%d prog=%d land_ok=%d v_ok=%d\n",
                           c, r+1, d_stand(c,r+1), d_etime(c,r+1),
                           d_safe_ex(c,r+1,400), d_progress_ok(c,r+1),
                           d_land_ok(r+1), d_v_ok(D_D));
                    if (r > 1) printf("   위(%d,%d): 땅=%d et=%d safe400=%d prog=%d\n",
                           c, r-1, d_stand(c,r-1), d_etime(c,r-1),
                           d_safe_ex(c,r-1,400), d_progress_ok(c,r-1));
                    for (i = 1; i <= ENEMY_MAX; i++)
                        if (enemy_col[i]) printf("   적%d (%d줄 %d칸 %+d 속도%d)\n",
                              i, enemy_row[i], enemy_col[i], enemy_dir[i], ENEMY_SPEED(i));
                    fflush(stdout);
                }
            }
#endif
            DemoDo(mvx);
        }

        EatPosePoll();
        UpdateActors();
        DemoBanner();
        RenderFrame();
    }
    demo_end = 4;
    return 0;                                   /* time ran out */
}

static void DemoCleanup(void)
{
    SoundJingleStop();
    player_dead = 0; stage_cleared = 0; move_dir = 0;
    platform_on = 0;
    eat_pose_end = 0;
    AcReset();
}

/* Demo play that runs when the title is left alone - shows just one stage.
   Return value: 1 = a person pressed a key (the game should start) */
int DemoStageTest(int st, long ms) { return DemoStage(st, ms); }

int DemoRun(void)
{
    /* Pick the stage to show in rotation.  Only stages the autopilot reliably clears are used
       (original stages 1-10 are about "outrunning a single duck", which does not suit
        this autopilot's hide-on-a-ladder approach) */
    static const int demo_list[4] = { 11, 14, 17, 20 };
    static int demo_i = 0;
    int r;

    lives = 3; score = 0L;
    r = DemoStage(demo_list[demo_i], 40000L);
    demo_i = (demo_i + 1) & 3;

    DemoCleanup();
    while (KeyPressed()) { if (ReadKey() == 0) ReadKey(); }
    if (r < 0 && demo_hit == 'D') return 2;     /* D -> full demo */
    return (r < 0) ? 1 : 0;
}

/* [Not in original] The "full demo" run by pressing D on the title.
   The computer "really clears" each stage in turn, from stage 1 to the last.
   A failed stage is not simply skipped - it retries until cleared.  Each retry
   uses a different margin (bold 0 -> 1 -> 2 -> 1 -> 2 ...), so the timing of meeting
   the ducks changes and a stage that failed once clears on a later try.
   Return value: 1 = a person pressed a key to stop */
#define DEMO_TRY_MAX 8           /* if still not cleared after this many tries, move on anyway */

static int DemoBold(int k)       /* boldness to use on the k-th try */
{
    if (k == 0) return 0;
    return (k & 1) ? 1 : 2;
}

int DemoAll(void)
{
    int st, k, r, cleared = 0;
    char s[8];

    lives = 3; score = 0L;

    for (st = 1; st <= STAGE_MAX; st++) {
        r = 0;
        for (k = 0; k < DEMO_TRY_MAX && !r; k++) {
#ifdef DEMO_TRACE
            long t0 = TicksMs();
#endif
            d_bold = DemoBold(k);              /* on failure, try a different margin */
            /* [Important] Retrying with the same margin meets the ducks at exactly the same
               time, so the result is the same too (original stage 9 actually failed eight times in a row at the same spot).
               Each retry starts a little later to shift the ducks' phase. */
            if (k > 0) DelayFrames(k * 83);
            r = DemoStage(st, 115000L);
#ifdef DEMO_TRACE
            printf("판 %2d 시도 %d(대담%d) : %s  (%ld ms, 남은먹이 %d, 남은시간 %d)\n",
                   st, k + 1, d_bold, r > 0 ? "깼다" : (r < 0 ? "키눌림" : "실패"),
                   TicksMs() - t0, food_left[st], time_left);
            fflush(stdout);
#endif
            if (r < 0) { d_bold = 0; DemoCleanup(); return 1; }
        }
        d_bold = 0;
        if (r) {
            cleared++;
            /* Show the bonus score screen and the next food exactly as when a person clears it.
               (StageClear adds time left x 100 to the score, and on the last stage
                also shows the congratulations screen) */
            StageClear();
            if (KeyPressed()) {                  /* a person showed up meanwhile */
                char c = ReadKey();
                if (c == 0) ReadKey();
                else if (c == 0x1b) { quit_flag = 1; last_key = 0x1b; }
                d_bold = 0; DemoCleanup(); lives = 3;
                return 1;
            }
        }
    }

    lives = 3;                                   /* the congratulations screen sets it to 0 */

    DemoCleanup();

    /* Announce that it is over */
    ClearDevice();
    SetColor(3);
    Rectangle(0, 0, 0x13f, 0xc7);
    SetTextJustify(1, 2);
    OutTextXY(160, 60, "==== 전체 시범 끝 ====");
    Str((long)cleared, 0, s);
    {
        char line[40];
        int n = 0, i;
        for (i = 0; s[i]; i++) line[n++] = s[i];
        line[n++] = ' ';
        line[n] = '\0';
        OutTextXY(160, 84, line);
    }
    OutTextXY(160, 100, "판을 깼습니다");
    OutTextXY(160, 0xb0, "아무 키나 누르세요 !");
    SetTextJustify(0, 2);
    GfxFlip();
    while (KeyPressed()) { if (ReadKey() == 0) ReadKey(); }
    if (ReadKey() == 0) ReadKey();
    return 0;
}


/* GameLoop  (original offset 0x24D8)
   Role: main loop of one game - handles death/clear, consumes leftover diagonal momentum or
         reads a key, and runs the enemies for one frame. Exits on ESC or 0 lives. */
void GameLoop(void)
{
    /* [Not in original] On continue, keep score and stage and only refill lives */
    if (continue_flag) {
        continue_flag = 0;
        lives = 3;
        player_dead = 0;
        stage_cleared = 0;
        move_dir = 0;
        RestartStage();
    } else {
        StartNewGame();                        /* new game initialization */
    }

    do {
        /* [Not in original] Cap the loop speed.  Screen updates are synced to
           vertical retrace (70Hz) by GfxFlip, so only an upper limit is set here. */
        FrameSync(120);

        /* dead, lives left and not cleared -> handle death */
        if (player_dead != 0 && lives != 0 && stage_cleared == 0)
            HandleDeath();

        /* stage clear */
        if (stage_cleared != 0)
            StageClear();

        /* if momentum is left after a jump, consume it first */
        if (move_dir == -1) {
            LandLeft();                    /* land down-left */
        } else if (move_dir == 1) {
            LandRight();                    /* land down-right */
        } else if (KeyPressed()) {
            HandleKey();                    /* key input handling */
        }

        EatPosePoll();                         /* restore from the eating pose */
        UpdateActors();                        /* one frame of enemies/platform/time */
        RenderFrame();                         /* one screen frame */

    } while (last_key != 0x1b && lives != 0);  /* exit on ESC or 0 lives */
}


/* ResetGame  (original offset 0x2540)
   Role: state reset to play the game from the start - quit flag/direction/food and stage numbers. */
void ResetGame(void)
{
    quit_flag = 0;             /* clear program exit flag */
    move_dir = 0;             /* no momentum (direction) */
    food_tile = FoodTile(1);   /* first food tile number */
    stage = 1;             /* stage 1 */
    round_no = 1;             /* total round 1 */
    platform_on = 0;             /* no moving platform */
    AcHide(A_PLATFORM);
    /* [Not in original] The original printed the status bar as literal text ("...030000..."),
       so the starting values were right.  Here the real values are printed, so set them up first. */
    lives = 3; score = 0L; time_left = 100;
}


/* GameOverScreen  (original offset 0x2579)
   Role: GAME OVER screen - draws a black box with a border in the middle of the screen, shows the text,
         then waits for any key. Pressing ESC ends the program. */
void GameOverScreen(void)
{
    /* [Not in original] Stop the game tune and switch to the "game over" tune */
    VgmPlay(OVER_VGM);

    /* flush any pending key input */
    while (KeyPressed())
        last_key = ReadKey();

    SetFillStyle(1 /*SolidFill*/, 0 /*black*/);
    Bar(0x78, 0x62, 0xc8, 0x76);            /* clear the area for the message */

    SetColor(3);
    Rectangle(0x78, 0x62, 0xc8, 0x76);      /* border */

    SetTextJustify(1, 2);
    OutTextXY(160, 0x67, "게 임 끝");
    SetTextJustify(0, 2);
    GfxFlip();

    /* [Differs from original] Blocking in ReadKey would keep the tune from playing meanwhile.
       Run frames while waiting for a key (the tune continues in the meantime). */
    while (!KeyPressed())
        FrameSync(60);
    last_key = ReadKey();                      /* wait for any key */
    VgmStop();

    if (last_key == 0x1b)                      /* ESC = exit program */
        quit_flag = 1;
}


/* main  (original offset 0x2602 - program body)
   Role: after graphics init and loading the data files, repeats title->game->game over
         until ESC is pressed. */
int main(void)
{
    /* Turbo Pascal unit initialization (System / Graph / Crt) */

    graph_driver = 1;                              /* GraphDriver = CGA */
    graph_mode = 1;                              /* GraphMode          */
    InitGraph(&graph_driver, &graph_mode, "C:");        /* BGI path 0x25ff */

    /* [Not in original] Korean font */
    if (!LoadTextFonts("HSMALL.FNT", "ESMALL.FNT")) {
        CloseGraph();
        fprintf(stderr, "HSMALL.FNT / ESMALL.FNT 가 같은 폴더에 있어야 합니다.\n");
        return 1;
    }

    /* [Not in original] back buffer + background page (128KB) */
    if (!GfxOpenPages()) {
        CloseGraph();
        fprintf(stderr, "메모리가 모자라 화면 버퍼를 잡을 수 없습니다.\n");
        return 1;
    }

    ClearDevice();

    hi_score = 30000L;                   /* initial high score 30000 */

    LoadSprites();                            /* load sprites from 16X16.DAT */
    LoadExtraSprites();                       /* [Not in original] 16X16B.DAT */
    FindEyes();                               /* [Not in original] locate the eyes */
    ShadeSprites();                           /* [Not in original] add shading for depth */
    MakeTailFrames();                         /* [Not in original] tail-wag frames */
    MakeWaveFrames();                         /* [Not in original] enemy wiggle frames */
    MakeClimbFrames();                        /* [Not in original] ladder hand/foot frames */
    MakeSmallIcons();                         /* [Not in original] 8x8 stage icons */
    MakePlatFrames();                         /* [Not in original] different platform color per floor */

    food_tile = 0x12;                          /* first food tile number */

    LoadStageData();                            /* load stage data from B_ST.DAT */

    LoadHiScores();                           /* [Not in original] BONG.HI */

    do {
        ResetGame();                        /* reset game state */

        /* [Not in original] On the title
             - no key for 5 seconds : the computer shows one stage (attract)
             - pressing D            : full demo from stage 1 to the end
             - any other key         : start the game */
        {
            int pick = TitleScreen();
            if (quit_flag) break;
            if (pick == 0) {
                int r = DemoRun();
                if (r == 0) continue;       /* show the demo only, then back to the title */
                if (r == 2) { DemoAll(); if (quit_flag) break; continue; }
                if (quit_flag) break;
            } else if (pick == 2) {
                DemoAll();                  /* full demo - back to the title when done */
                if (quit_flag) break;
                continue;
            }
        }

        for (;;) {
            DrawStage(stage);              /* draw the stage */
            DrawStatusBar();                    /* bottom status bar */
            GfxFlip();

            GameLoop();                    /* game main loop */

            if (quit_flag) break;
            if (lives != 0) break;         /* cleared / aborted */

            /* [Not in original] continue */
            if (!ContinueScreen()) break;
            continue_flag = 1;
        }

        if (lives == 0 && !quit_flag) {    /* if all lives are gone */
            int rank;
            GameOverScreen();                    /* GAME OVER screen */
            rank = HiRank(score);          /* [Not in original] high score */
            if (rank >= 0) {
                HiInsert(rank, score);
                EnterName(rank);
                SaveHiScores();
            }
            RankingScreen(rank);
            hi_score = hi_val[0];
        }

    } while (quit_flag == 0);                  /* repeat until quitting with ESC */

    SaveHiScores();

    CloseGraph();

    Halt(0);                                /* @Halt */
    return 0;
}
