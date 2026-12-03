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
 *  This file holds only the game logic translated from the original assembly.
 *      make        - builds BONGBONG.EXE
 * ========================================================================== */

#include <stddef.h>
#include <string.h>

#include "tp.h"

/* ============================ Global variables ==============================
   (the original has no symbols, so these were known only by DS offset; offsets are kept in comments) */

FILE_T  file_sprites;        /* 0x028C  16X16.DAT file variable */
FILE_T  file_stages;         /* 0x038C  B_ST.DAT file variable */

void  * sprite[43];          /* 0x0488  buffer pointers for the 42 16x16 images [1..42] */
int     sprite_size;         /* 0x0534  byte size of one image */
#define SPR_FLOOR  sprite[4]    /* 0x0498  floor tile    */
#define SPR_LIFE   sprite[14]   /* 0x04C0  life icon     */

int     map_cur[2700];       /* 0x033C  current tile map  [stage*240 + col*12 + row] */
int     map_orig[2700];      /* 0x15FC  original tile map (for restarting a stage) */

int     graph_driver;        /* 0x0286  InitGraph driver */
int     graph_mode;          /* 0x0288  InitGraph mode */
byte    last_key;            /* 0x028A  last key read */

int     stage;               /* 0x2AE4  current stage 1..10 */
int     round_no;            /* 0x2AE6  total round count (keeps increasing even when stage wraps back to 1 after 10) */
int     lives;               /* 0x2AE8  lives left (starts at 3, 0 = game over) */
long    score;               /* 0x2B94  score (longint) */
long    hi_score;            /* 0x2B90  high score (longint, initially 30000) */
int     time_left;           /* 0x2B8E  time left (counts down from 100) */

int     food_tile;           /* 0x2AEA  food tile number for this round (0x12..0x1B) */
int     food_left[12];       /* 0x2AB4  food left per stage */
int     food_total[12];      /* 0x2AC8  total food per stage (original) */
int     stage_param[48];     /* array base 0x2AE2, data starts at 0x2AEC. Enemy speed per stage [stage*4+i] */

int     player_col;          /* 0x2B82  player column 1..20 */
int     player_row;          /* 0x2B84  player row 1..12 */
int     player_sprite;       /* 0x2AE0  player pose (image number) */
int     move_dir;            /* 0x2B8C  player move direction -1 left / 0 still / +1 right */

/* 4 enemies (index 1..4) */
int     enemy_col[8];        /* 0x2B4A  enemy column */
int     enemy_row[8];        /* 0x2B52  enemy row - fixed at 11/8/5/2 */
int     enemy_dir[8];        /* 0x2B3A  enemy direction (+1/-1) */
int     enemy_sprite[8];     /* 0x2B5A  enemy image number */
double  enemy_last_move[8];  /* 0x2B5E  time the enemy last moved (6-byte real in the original) */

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
void LoadSprites(void);
void LoadStageData(void);
int  GridToPixel(int idx);
void DrawTile(int col, int row, int img);
void DrawTitleRow(int img);
void TitleScreen(void);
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
                    v = food_tile + stage - 1;            /* tile depending on time+stage */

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

        if (stage == 10) break;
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
    int y = 0x82;               /* [bp-4] : 130 */
    int i;                      /* [bp-2] */
    int x;

    for (i = 0; ; i++) {
        x = ((i << 4) << 1) + 8;            /* i*32 + 8 */
        PutImage(x, y, sprite[img], 0);
        if (i == 9) break;                  /* 10 of them */
    }
}


/* TitleScreen  (original offset 0x0500)
   Role: title/intro screen - prints the title, author and controls, moves the characters
         left and right while playing a melody, then waits for a key (Esc sets the quit flag). */
void TitleScreen(void)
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

    ClearDevice();

    SetLineStyle(0, 3, 1);                  /* ? 3-arg graphics setting (line/fill style) */
    Rectangle(0, 0, 0x13f, 0xc7);           /* border around the whole screen (319,199) */

    OutTextXY(0x73, 0x1e, "[Bong Bong]");           /* 115, 30  */
    OutTextXY(0x50, 0x32, "Programed By Lee T.K."); /*  80, 50  */
    OutTextXY(0x5a, 0x3c, "Yonsei COMSCI 1989");    /*  90, 60  */
    OutTextXY(0x64, 0x50, " ==== Key ====");        /* 100, 80  */
    OutTextXY(0x64, 0x5a, " [Esc]  : Quit");        /* 100, 90  */
    OutTextXY(0x64, 0x64, " Cursor : Move");        /* 100, 100 */
    OutTextXY(0x64, 0x6e, " Space  : jump");        /* 100, 110 */

    /* Draw the character row and toggle between sprites 10 and 14 at every note change
       so they look like they are dancing (t = 24 - t). */
    t = 10;
    DrawTitleRow(t);
    NoSound();

    for (n = 0; n < 11; n++) {
        if (n > 0) {
            t = 0x18 - t;                   /* 10 <-> 14 */
            DrawTitleRow(t);
            Delay(0x1e);                    /* 30ms */
        }
        Sound(melody[n].hz);
        Delay(melody[n].ms);
        NoSound();
    }

    OutTextXY(0x64, 0xaa, "Press Any Key !");       /* 100, 170 */

    last_key = ReadKey();
    if (last_key == 0x1b)                      /* Esc */
        quit_flag = 1;                         /* quit flag */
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
                PutImage((col - 1) * 16, (row - 1) * 16, sprite[tile], 0 /*CopyPut*/);
        }
    }

    /* 3) one row of floor tiles at the bottom (y=176) */
    for (col = 1; col <= 20; col++)
        PutImage((col - 1) * 16, 0xb0, SPR_FLOOR, 0 /*CopyPut*/);

    /* 4) "stages passed" icons stacked vertically in column 20 on the right, stage-1 of them */
    col = 20;
    SetColor(3);
    row = 0;
    if (stage != 1) {
        last = stage - 1;
        if (1 <= last) {
            for (row = 1; row <= last; row++)
                DrawTile(col, row, row + 17);      /* sprites 18,19,20... */
            row = last;
        }
    }

    /* 5) vertical line separating the playfield from the info area on the right */
    Line(0x130, 0, 0x130, 0xa0);

    /* 6) print the number (round_no) just below the icons */
    Str((long)round_no, 0, s /*string[6]*/);          /* @Str */
    OutTextXY(0x130, row * 16 + 4, s);
}


/* DrawStatusBar  (original offset 0x09D2)
   Role: draws the background frame of the bottom status bar (HI-SCORE / SCORE / TIME / lives). */
void DrawStatusBar(void)
{
    static const char HUD[] = "HI-SCORE030000 SCORE000000 TIME100   3";   /* 0x09AB */

    SetTextJustify(0, 2);           /* LeftText, TopText */
    SetTextStyle(0, 0, 1);          /* default font, horizontal, size 1 */

    /* draw the life icon with XOR */
    PutImage(0x114, 0xb9, SPR_LIFE, 1 /*XORPut*/);

    OutTextXY(0, 0xbe, HUD);

    SetFillStyle(1, 0);             /* ? SolidFill, black - setting used later when erasing with Bar */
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

    /* ---------------- 4 enemies ---------------- */
    for (i = 1; i <= 4; i++) {

        /* an enemy with speed 0 does not exist in this stage */
        if (stage_param[stage * 4 + i] == 0)
            continue;

        /* move one cell once speed * (now - last move time) / 100 >= 1 */
        if ((double)stage_param[stage * 4 + i]
              * ((double)now_csec - enemy_last_move[i]) / 100.0 < 1.0)
            continue;

        enemy_last_move[i] = (double)now_csec;       /* update last move time */

        /* erase by redrawing the original tile where it was */
        DrawTile(enemy_col[i], enemy_row[i],
                  map_cur[stage * 240 + enemy_col[i] * 12 + enemy_row[i]]);

        /* move one cell left/right and redraw */
        enemy_col[i] += enemy_dir[i];
        DrawTile(enemy_col[i], enemy_row[i], enemy_sprite[i]);

        /* same cell as the player means death */
        if (enemy_col[i] == player_col && enemy_row[i] == player_row)
            player_dead = 1;

        /* at either end (1 or 19) flip the direction and the left/right sprite */
        if (enemy_col[i] == 0x13 || enemy_col[i] == 1) {
            enemy_dir[i] = -enemy_dir[i];
            enemy_sprite[i] = 0x11 - enemy_sprite[i];   /* pair of sprites (sum 17) */
        }
    }

    /* ---------------- moving platform ---------------- */
    if (platform_on != 0) {

        /* 2 * (now - last move time) / 100 >= 0.8 => one beat every 0.4 sec */
        if (2.0 * ((double)now_csec - platform_last_move) / 100.0 >= 0.8) {

            platform_last_move = (double)now_csec;

            /* erase where it was */
            DrawTile(platform_col, platform_row,
                      map_cur[stage * 240 + platform_col * 12 + platform_row]);

            /* moves one cell every two beats, alternating between 2 sprite frames */
            if (platform_phase != 0) {
                platform_sprite -= platform_dir;           /* step animation frame back */
                platform_phase  = 0;
            } else {
                platform_sprite += platform_dir;           /* advance animation frame */
                platform_col += platform_dir;           /* actually move one cell */
                platform_phase  = 1;
            }

            DrawTile(platform_col, platform_row, platform_sprite);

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

        /* since the clock was reset, each object's "last move time" goes to 0 too */
        for (i = 1; i <= 4; i++)
            enemy_last_move[i] = 0.0;
        platform_last_move = 0.0;

        time_left--;                           /* time left */

        /* clear the time display area and redraw it */
        Bar(0xf8, 0xbe, 0x110, 0xc7);
        FormatNumber((long)time_left, '0', tmp);
        strcopy(buf, tmp, 6);               /* @StrCopy */
        Delete(buf, 1, 3);                  /* drop the first 3 digits, show only 3 */
        OutTextXY(0xf8, 0xbe, buf);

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
        Delay(ms / k);          /* @LongDiv : ms div k */
        UpdateActors();
    }
}


/* EatFood  (original offset 0x0F06)
   Role: when one food is eaten - plays a rising do-re-mi, shows score +100,
         turns the cell empty, and sets the stage clear flag if no food is left. */
void EatFood(void)
{
    char tmp[0x100];    /* [bp-0x100] FormatNumber result buffer */

    /* rising scale C-D-E-F-G-A-B-C */
    Sound(0x20b); DelayAnimated(0x19);
    Sound(0x24b); DelayAnimated(0x19);
    Sound(0x293); DelayAnimated(0x19);
    Sound(0x2ba); DelayAnimated(0x19);
    Sound(0x310); DelayAnimated(0x19);
    Sound(0x370); DelayAnimated(0x19);
    Sound(0x3dc); DelayAnimated(0x19);
    Sound(0x417); DelayAnimated(0x19);
    NoSound();

    /* score +100 (in the original a longint: 0x2B94 low / 0x2B96 high) */
    score += 100;

    /* update score display */
    Bar(0xa0, 0xbe, 0xd0, 0xc7);
    FormatNumber(score, '0', tmp);
    OutTextXY(0xa0, 0xbe, tmp);

    /* change the cell the player stands on to 1 (empty platform after eating) */
    map_cur[stage * 240 + player_col * 12 + player_row] = 1;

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

    DrawTile(player_col, player_row, eat);

    /* rising scale do-re-mi-fa-sol-la-ti-do */
    Sound(0x20b); DelayAnimated(0x19);
    Sound(0x24b); DelayAnimated(0x19);
    Sound(0x293); DelayAnimated(0x19);
    Sound(0x2ba); DelayAnimated(0x19);
    Sound(0x310); DelayAnimated(0x19);
    Sound(0x370); DelayAnimated(0x19);
    Sound(0x3dc); DelayAnimated(0x19);
    Sound(0x417); DelayAnimated(0x19);
    NoSound();

    /* restore the original pose */
    DrawTile(player_col, player_row, player_sprite);

    /* add score (in the original a longint: 0x2B94 low / 0x2B96 high) */
    if (map_cur[stage * 240 + player_col * 12 + player_row] == 0x1c)
        score += 500;         /* item A */
    else
        score += 1000;        /* item B */

    /* update score display */
    Bar(0xa0, 0xbe, 0xd0, 0xc7);
    FormatNumber(score, '0', tmp);
    OutTextXY(0xa0, 0xbe, tmp);

    /* make the eaten cell empty */
    map_cur[stage * 240 + player_col * 12 + player_row] = 1;
}


/* SpawnPlatform  (original offset 0x11D1)
   Role: when tile 0x1e is stepped on - plays a sound effect, then creates a
         "moving platform" next to the player and sets its initial state (position/direction/time). */
void SpawnPlatform(void)
{
    /* two beeps */
    Sound(0x20b); DelayAnimated(0xc8);
    Sound(0x22a); DelayAnimated(0x64);
    NoSound();

    /* the spawn tile disappears after one use */
    map_cur[stage * 240 + player_col * 12 + player_row] = 1;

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

    DrawTile(platform_col, platform_row, platform_sprite);
}


/* FallAndDie  (original offset 0x1289)
   Role: falling when there is nothing underfoot - drops the player with a 4-frame animation
         down to the bottom (row 11), then sets the death flag. */
void FallAndDie(void)
{
    int row;    /* [bp-2] */

    /* erase by restoring the original tile of the cell stood on */
    DrawTile(player_col, player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);

    player_sprite = 0x27;                          /* first frame of the fall animation */

    /* one row down at a time (row+1 .. 10) */
    for (row = player_row + 1; row <= 0x0a; row++) {

        DrawTile(player_col, row, player_sprite);     /* draw the falling figure */

        player_sprite++;                           /* cycles 0x27..0x2a */
        if (player_sprite == 0x2b)
            player_sprite = 0x27;

        Delay(0x7d);                        /* 125ms */

        DrawTile(player_col, row,              /* erase */
                  map_cur[stage * 240 + player_col * 12 + row]);
    }

    /* crashes into the floor (row 11) */
    DrawTile(player_col, 0x0b, player_sprite);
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

    /* 2) same cell as any of the 4 enemies? */
    hit = 0;
    for (i = 1; i <= 4; i++) {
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

        Sound(0x417);
        DelayAnimated(0x4b);
        NoSound();

        /* erase where it was and draw one cell above */
        DrawTile(player_col, player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);
        player_row--;
        DrawTile(player_col, player_row, player_sprite);

        DelayAnimated(0x32);

        /* come back down to the original spot */
        DrawTile(player_col, player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);
        player_row++;
        DrawTile(player_col, player_row, player_sprite);

        move_dir = 0;
        break;

    /* ------------------------------------------------------------------
       [0x0a] left - one cell diagonally up-left.
       ------------------------------------------------------------------ */
    case 0x0a:
        if (player_col <= 2)                        /* left wall */
            break;

        move_dir = -1;

        Sound(0x417);
        DelayAnimated(0x32);

        /* if the responsible enemy is in either of the two cells passed (col-2, col-1), die.
           The enemy number is determined by the row: enemy = 5 - (row+1) div 3
           (row 2->4, row 5->3, row 8->2, row 11->1) */
        target = player_col - 2;
        enemy  = 5 - (player_row + 1) / 3;
        if (enemy_col[enemy] == target) {
            player_dead = 1;
        } else {
            target = player_col - 1;
            enemy  = 5 - (player_row + 1) / 3;
            if (enemy_col[enemy] == target)
                player_dead = 1;
        }

        NoSound();

        player_sprite = 0x0b;                          /* walking pose */

        /* erase where it was */
        DrawTile(player_col, player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);

        /* draw the intermediate frame half a cell (8 pixels) up-left */
        PutImage(GridToPixel(player_col) - 8, GridToPixel(player_row) - 8,
                 sprite[player_sprite], 0 /*CopyPut*/);

        DelayAnimated(0x25);

        /* restore the original tiles of the 2x2 cells the intermediate frame covered */
        DrawTile(player_col - 1, player_row - 1,
                  map_cur[stage * 240 + (player_col - 1) * 12 + (player_row - 1)]);
        DrawTile(player_col,     player_row - 1,
                  map_cur[stage * 240 + player_col * 12 + (player_row - 1)]);
        DrawTile(player_col - 1, player_row,
                  map_cur[stage * 240 + (player_col - 1) * 12 + player_row]);
        DrawTile(player_col,     player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);

        player_sprite = 0x0a;                          /* to standing pose */

        player_col--;                               /* one cell diagonally up-left */
        player_row--;

        DrawTile(player_col, player_row, player_sprite);
        break;

    /* ------------------------------------------------------------------
       [0x0e] right - one cell diagonally up-right. (mirror of 0x0a)
       ------------------------------------------------------------------ */
    case 0x0e:
        if (player_col >= 0x12)                     /* right wall */
            break;

        move_dir = 1;

        Sound(0x417);

        /* if the responsible enemy is in either of the two cells passed (col+2, col+1), die */
        target = player_col + 2;
        enemy  = 5 - (player_row + 1) / 3;
        if (enemy_col[enemy] == target) {
            player_dead = 1;
        } else {
            target = player_col + 1;
            enemy  = 5 - (player_row + 1) / 3;
            if (enemy_col[enemy] == target)
                player_dead = 1;
        }

        DelayAnimated(0x32);
        NoSound();

        player_sprite = 0x0f;                          /* walking pose */

        DrawTile(player_col, player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);

        /* intermediate frame half a cell (8 pixels) up-right */
        PutImage(GridToPixel(player_col) + 8, GridToPixel(player_row) - 8,
                 sprite[player_sprite], 0 /*CopyPut*/);

        DelayAnimated(0x25);

        /* restore the 2x2 cells it covered */
        DrawTile(player_col,     player_row - 1,
                  map_cur[stage * 240 + player_col * 12 + (player_row - 1)]);
        DrawTile(player_col + 1, player_row - 1,
                  map_cur[stage * 240 + (player_col + 1) * 12 + (player_row - 1)]);
        DrawTile(player_col,     player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);
        DrawTile(player_col + 1, player_row,
                  map_cur[stage * 240 + (player_col + 1) * 12 + player_row]);

        player_sprite = 0x0e;                          /* to standing pose */

        player_col++;                               /* one cell diagonally up-right */
        player_row--;

        DrawTile(player_col, player_row, player_sprite);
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

    /* erase where it was */
    DrawTile(player_col, player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);

    /* draw the intermediate frame half a cell (8 pixels) down-left */
    PutImage(GridToPixel(player_col) - 8, GridToPixel(player_row) + 8,
             sprite[player_sprite], 0 /*CopyPut*/);

    DelayAnimated(0x25);

    /* restore the original tiles of the 2x2 cells the intermediate frame covered */
    DrawTile(player_col - 1, player_row,
              map_cur[stage * 240 + (player_col - 1) * 12 + player_row]);
    DrawTile(player_col,     player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);
    DrawTile(player_col - 1, player_row + 1,
              map_cur[stage * 240 + (player_col - 1) * 12 + (player_row + 1)]);
    DrawTile(player_col,     player_row + 1,
              map_cur[stage * 240 + player_col * 12 + (player_row + 1)]);

    player_sprite = 0x0a;                              /* to left standing pose */

    player_col--;                                   /* one cell diagonally down-left */
    player_row++;

    DrawTile(player_col, player_row, player_sprite);

    move_dir = 0;                                 /* momentum (direction) used up */

    CheckCurrentCell();                                /* check the landing cell */
}


/* LandRight  (original offset 0x1A87)
   Role: moves one cell diagonally down-right - mirror image of LandLeft. */
void LandRight(void)
{
    player_sprite = 0x10;                              /* down-right walking pose */

    /* erase where it was */
    DrawTile(player_col, player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);

    /* draw the intermediate frame half a cell (8 pixels) down-right */
    PutImage(GridToPixel(player_col) + 8, GridToPixel(player_row) + 8,
             sprite[player_sprite], 0 /*CopyPut*/);

    DelayAnimated(0x25);

    /* restore the original tiles of the 2x2 cells the intermediate frame covered */
    DrawTile(player_col,     player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);
    DrawTile(player_col + 1, player_row,
              map_cur[stage * 240 + (player_col + 1) * 12 + player_row]);
    DrawTile(player_col,     player_row + 1,
              map_cur[stage * 240 + player_col * 12 + (player_row + 1)]);
    DrawTile(player_col + 1, player_row + 1,
              map_cur[stage * 240 + (player_col + 1) * 12 + (player_row + 1)]);

    player_sprite = 0x0e;                              /* to right standing pose */

    player_col++;                                   /* one cell diagonally down-right */
    player_row++;

    DrawTile(player_col, player_row, player_sprite);

    move_dir = 0;                                 /* momentum (direction) used up */

    CheckCurrentCell();                                /* check the landing cell */
}


/* ClimbUp  (original offset 0x1BE7)
   Role: up arrow - climbs one cell only when the current cell is a ladder (tile 6). */
void ClimbUp(void)
{
    if (map_cur[stage * 240 + player_col * 12 + player_row] != 6)
        return;                                 /* ignored if not a ladder */

    Sound(0x20b);
    DelayAnimated(0x19);

    player_sprite = 0x0d;                              /* up (ladder) pose */

    /* erase where it was and draw one cell above */
    DrawTile(player_col, player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);
    player_row--;
    DrawTile(player_col, player_row, player_sprite);

    NoSound();

    CheckCurrentCell();                                /* check the cell climbed to */
    DelayAnimated(0x19);
}


/* WalkLeft  (original offset 0x1C84)
   Role: left arrow - only on a landing (row%3==2): first turns to face left, and
         if already facing left, walks one cell left. */
void WalkLeft(void)
{
    if (player_row % 3 != 2)                        /* ignored if not at landing height */
        return;

    Sound(0x20b);
    DelayAnimated(0x19);

    if (player_col > 1) {                           /* if not at the left wall */
        /* erase where it was */
        DrawTile(player_col, player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);

        /* actually move one cell only if already facing left */
        if (player_sprite == 0x0a)
            player_col--;

        player_sprite = 0x0a;                          /* left standing pose */
    }

    /* redraw the current pose even if blocked by the wall */
    DrawTile(player_col, player_row, player_sprite);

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

    Sound(0x20b);
    DelayAnimated(0x19);

    /* right wall check: only the bottom row can go one cell further */
    if ((player_col < 0x14 && player_row == 0x0b) || player_col < 0x13) {
        /* erase where it was */
        DrawTile(player_col, player_row,
                  map_cur[stage * 240 + player_col * 12 + player_row]);

        /* actually move one cell only if already facing right */
        if (player_sprite == 0x0e)
            player_col++;

        player_sprite = 0x0e;                          /* right standing pose */
    }

    /* redraw the current pose even if blocked by the wall */
    DrawTile(player_col, player_row, player_sprite);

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

    Sound(0x20b);
    DelayAnimated(0x19);

    player_sprite = 0x0d;                              /* ladder pose */

    /* erase where it was and draw one cell below */
    DrawTile(player_col, player_row,
              map_cur[stage * 240 + player_col * 12 + player_row]);
    player_row++;
    DrawTile(player_col, player_row, player_sprite);

    NoSound();

    CheckCurrentCell();                                /* check the cell climbed down to */
    DelayAnimated(0x19);
}


/* HandleKey  (original offset 0x1E5B)
   Role: keyboard handling - space jumps, ESC quits, extended keys (prefix 0x00)
         branch to the up/down/left/right movement routines. */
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

    for (i = 1; i <= 4; i++) {

        enemy_sprite[i] = 9;                    /* right-facing enemy sprite */
        enemy_dir[i] = 1;                    /* direction = right */

        enemy_last_move[i] = 0.0;                  /* last move time (6-byte real) */

        if (stage_param[stage * 4 + i] == 0) {
            enemy_col[i] = 0;                /* speed 0 = enemy absent from this stage */
        } else {
            enemy_col[i] = 1;                /* starts from the left end (col 1) */
            DrawTile(enemy_col[i], enemy_row[i], enemy_sprite[i]);
        }
    }

    DrawTile(player_col, player_row, player_sprite);      /* draw the player */

    SetTime(0, 0, 0, 0);                    /* reset the clock */
}


/* DeathAnim  (original offset 0x1FDC)
   Role: death animation - switches to the dying pose (0x11), plays a falling scale and takes one life. */
void DeathAnim(void)
{
    DrawTile(player_col, player_row, 0x11);        /* dying pose */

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
    static const char HUD[] = "HI-SCORE       SCORE       TIME100    ";  /* 0x2095 */

    int  row;               /* [bp-0x16]  1..11 */
    int  col;               /* [bp-0x14]  1..20 */
    int  i;                 /* [bp-0x12]  enemy number 1..4 */
    char s[7];              /* [bp-0x10]  string[6] */
    char tmp[0x100];        /* [bp-0x11a] temporary buffer for the FormatNumber result */

    /* flush all keys pressed while dying */
    while (KeyPressed())
        last_key = ReadKey();

    platform_on = 0;                             /* moving platform removed */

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

    OutTextXY(0, 0xbe, HUD);

    FormatNumber(hi_score, '0', tmp);       /* high score */
    OutTextXY(0x40, 0xbe, tmp);

    FormatNumber(score, '0', tmp);       /* current score */
    OutTextXY(0xa0, 0xbe, tmp);

    Str((long)lives, 0, s);                /* @Str : lives left */
    PutImage(0x114, 0xb9, SPR_LIFE, 1 /*XORPut*/);     /* life icon */
    OutTextXY(0x128, 0xbe, s);

    /* 4) player to the start position */
    time_left = 100;                           /* time back to 100 */
    player_col = 0x14;
    player_row = 0x0b;
    player_sprite = 0x0a;

    /* 5) reposition the 4 enemies (rows in enemy_row[] are kept, only columns are reset) */
    for (i = 1; i <= 4; i++) {

        enemy_sprite[i] = 9;
        enemy_dir[i] = 1;

        enemy_last_move[i] = 0.0;

        if (stage_param[stage * 4 + i] == 0) {
            enemy_col[i] = 0;
        } else {
            enemy_col[i] = 1;
            DrawTile(enemy_col[i], enemy_row[i], enemy_sprite[i]);
        }
    }

    DrawTile(player_col, player_row, player_sprite);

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


/* StageClear  (original offset 0x2309)
   Role: stage clear handling - advances to the next food/stage (at 11 it wraps back to 1
         and the enemies speed up), shows the time-left x100 bonus and the next food image. */
void StageClear(void)
{
    int  i;                 /* [bp-0x12] */
    char s[7];              /* [bp-8]    string[6] */
    char tmp[0x100];        /* [bp-0x112] temporary buffer for FormatNumber / @Concat */

    player_dead = 0;
    stage_cleared = 0;

    ClearDevice();

    /* to the next food tile number (cycles 0x12..0x1b) */
    food_tile++;
    if (food_tile == 0x1c)
        food_tile = 0x12;

    stage++;               /* next stage */
    round_no++;               /* total round count */

    /* past stage 10 wrap back to 1, but the enemies get faster */
    if (stage == 0x0b) {

        stage = 1;

        for (i = 1; i <= 4; i++) {

            /* only existing enemies get speed +2 (capped at 0x10) */
            if (stage_param[stage * 4 + i] != 0)
                stage_param[stage * 4 + i] = stage_param[stage * 4 + i] + 2;

            if (stage_param[stage * 4 + i] > 0x10)
                stage_param[stage * 4 + i] = 0x10;
        }
    }

    /* add time left x 100 to the score (longint) */
    score += (long)time_left * 100;

    /* "BONUS is +nnnn" - build 6 digits, then cut the first 2 and show only 4 */
    FormatNumber((long)time_left * 100, '0', tmp);
    strcopy(s, tmp, 6);                     /* @StrCopy */
    Delete(s, 1, 2);                        /* @Delete  */

    strcopy(tmp, "BONUS is +", 0xff);       /* @Concat : 'BONUS is +' + s */
    strcat(tmp, s);
    OutTextXY(0x64, 0x61, tmp);

    /* clear fanfare */
    Sound(0x20b); Delay(0x64);
    Sound(0x293); Delay(0x64);
    Sound(0x310); Delay(0x64);
    Sound(0x417); Delay(0x64);
    NoSound();

    /* show a picture of the next stage's food */
    OutTextXY(0x78, 0x82, "NEXT Item is");                  /* 0x22fc */
    PutImage(0xd8, 0x7e, sprite[food_tile], 0 /*CopyPut*/);

    Delay(0x5dc);                           /* 1.5 sec */

    RestartStage();                            /* set up the new stage screen */
}


/* GameLoop  (original offset 0x24D8)
   Role: main loop of one game - handles death/clear, consumes leftover diagonal momentum or
         reads a key, and runs the enemies for one frame. Exits on ESC or 0 lives. */
void GameLoop(void)
{
    StartNewGame();                            /* new game init */

    do {
        /* [one line not in the original] caps the loop at GAME_FPS iterations per second.
           The original ran at full speed, so the game got faster on faster machines. */
        FrameSync(GAME_FPS);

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

        UpdateActors();                        /* one frame of enemies/platform/time */

    } while (last_key != 0x1b && lives != 0);  /* exit on ESC or 0 lives */
}


/* ResetGame  (original offset 0x2540)
   Role: state reset to play the game from the start - quit flag/direction/food and stage numbers. */
void ResetGame(void)
{
    quit_flag = 0;             /* clear program exit flag */
    move_dir = 0;             /* no momentum (direction) */
    food_tile = 0x12;          /* first food tile number */
    stage = 1;             /* stage 1 */
    round_no = 1;             /* total round 1 */
    platform_on = 0;             /* no moving platform */
}


/* GameOverScreen  (original offset 0x2579)
   Role: GAME OVER screen - draws a black box with a border in the middle of the screen, shows the text,
         then waits for any key. Pressing ESC ends the program. */
void GameOverScreen(void)
{
    /* flush any pending key input */
    while (KeyPressed())
        last_key = ReadKey();

    SetFillStyle(1 /*SolidFill*/, 0 /*black*/);
    Bar(0x78, 0x64, 0xc8, 0x6e);            /* clear the area where the text goes */

    SetColor(3);
    Rectangle(0x78, 0x64, 0xc8, 0x6e);      /* border */

    OutTextXY(0x7d, 0x66, "GAME OVER");     /* 0x256f */

    last_key = ReadKey();                      /* wait for any key */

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
    ClearDevice();

    hi_score = 30000L;                   /* initial high score 30000 */

    LoadSprites();                            /* load sprites from 16X16.DAT */

    food_tile = 0x12;                          /* first food tile number */

    LoadStageData();                            /* load stage data from B_ST.DAT */

    do {
        ResetGame();                        /* reset game state */
        TitleScreen();                        /* title screen */

        DrawStage(stage);                  /* draw stage 1 */
        DrawStatusBar();                        /* bottom status bar */

        GameLoop();                        /* game main loop */

        if (lives == 0)                    /* if out of lives */
            GameOverScreen();                    /* GAME OVER screen */

    } while (quit_flag == 0);                  /* repeat until quitting with ESC */

    CloseGraph();

    Halt(0);                                /* @Halt */
    return 0;
}
