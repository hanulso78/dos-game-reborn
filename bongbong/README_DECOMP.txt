Bong Bong (1989, Lee T.K. / Yonsei COMSCI)  -  BONGBONG.EXE disassembly & C conversion
=====================================================================================

[Deliverables]
  bongbong.c         Decompiled C source (all 33 functions, named by what they do)
  bongbong_smooth.c  Version of the same game modified to draw smoothly
  tp.h / tp.c        Turbo Pascal Graph/Crt/Dos/System compatibility layer (for djgpp)
  bongbong.mak       djgpp build
  listing.asm        Annotated assembly (for comparison with the original, 3,556 lines)
  README_DECOMP.txt  This document


[Build]
  Open a shell with ..\..\..\djgpp.bat, then in this folder:

      make -f bongbong.mak            -> BONG.EXE   faithful to the original
      make -f bongbong.mak smooth     -> BONGS.EXE  smooth-motion version
      make -f bongbong.mak all        both
      make -f bongbong.mak clean

  (Rename bongbong.mak to makefile and plain make works too.)

  The outputs are named differently so the original BONGBONG.EXE is not overwritten.
  Files needed to run:
      BONG.EXE   : CWSDPMI.EXE, 16X16.DAT, B_ST.DAT
      BONGS.EXE  : plus HSMALL.FNT, ESMALL.FNT (Hangul fonts)
  (Programs built with djgpp need a DPMI host, so CWSDPMI.EXE goes alongside.
   CGA.BGI is no longer used.)

  * djgpp is 32-bit protected mode and cannot call the 16-bit BGI driver (CGA.BGI).
    So the Pascal runtime functions the original used were reimplemented in tp.c
    with the same names and the same semantics.  bongbong.c (game logic) needs
    no changes.

        Graph  -> Direct access to the VGA mode 13h (320x200x256) framebuffer.
                  Only DAC entries 0..3 are set to CGA palette 1 (black/light
                  cyan/light magenta/white), giving the same screen as the
                  original CGA 4 colors.
                  Text uses the BIOS ROM 8x8 font (int 10h AX=1130h).
                  GetImage/PutImage buffers keep the same header as BGI
                  (width-1, height-1) but store one byte per pixel - ImageSize
                  was adjusted to match.
        Crt    -> Keyboard via int 16h (extended keys are delivered in two
                  reads: 0 + scan code), sound via 8253 channel 2 + port 61h.
        Dos    -> GetTime/SetTime do not touch the real system clock; they are
                  emulated with a virtual clock based on uclock().  This is
                  needed because the original resets the clock every second
                  with SetTime(0,0,0,0).
        Crt.Delay -> The original (Turbo Pascal) Delay waits by an empty-loop
                  count calibrated at program start.  So the faster the
                  machine, the shorter the actual wait (effectively 0 on fast
                  machines), and the game flies by in the blink of an eye.
                  Here real time is measured with uclock(), which reads the
                  PIT, so it waits exactly that long on any machine.
        System -> Text file reading (Assign/Reset/ReadChar/ReadInt/Readln/Close),
                  GetMem, Str, Delete, Halt.
                  Like Pascal, ReadChar returns CR (#13) at end of line and
                  does not advance past the line - the way 16X16.DAT/B_ST.DAT
                  are read relies on this behavior.


[Same speed on fast machines - the only place that differs from the original]
  There are two reasons the original runs insanely fast on fast machines.

    1) Turbo Pascal Delay is an empty loop, so it gets shorter on faster machines.
       -> Delay in tp.c was changed to be based on uclock() (reads the PIT directly).
          Delay(250) is exactly 250ms on any machine.

    2) GameLoop runs at full speed with no limit at all.
       -> Added FrameSync(fps) to tp.c and call it on the first line of GameLoop.
          The loop is capped at GAME_FPS (70) times per second.  If it falls too
          far behind, it resyncs.  While waiting it yields the CPU with
          __dpmi_yield(), so it doesn't hog 100% in DOSBox.

  Enemy/platform movement and remaining time were already measured by the clock
  (GetTime) in the original, so they were left alone.  That is, the only place
  in bongbong.c that differs from the original is the one FrameSync line in
  GameLoop; the rest is a matter of the tp.c implementation.

  To change the speed, just edit GAME_FPS in tp.h.

[What the original is]
  A 16-bit real-mode DOS program written in Borland **Turbo Pascal**. (Not C.)
  Evidence: all strings are length-prefixed Pascal strings, the Graph (BGI)/Crt/
  System units are called with far calls, and the 6-byte real type is used.
  Display is 320x200 through the BGI CGA driver.  No packing (EXEPACK etc.) is applied.

[Executable layout]  (relative to the image after the MZ header 512*..., entry point CS:IP=0000:2602)
  0x0000..0x268F   main program : game code + Pascal string constants   <- the part ported to C
  0x2690 (seg 0269)  Dos    unit  GetTime / SetTime
  0x2710 (seg 0271)  Crt    unit  Sound / NoSound / Delay / ReadKey / KeyPressed
  0x2D30 (seg 02D3)  Graph  unit  BGI (InitGraph, PutImage, Bar, OutTextXY ...)
  0x60D0 (seg 060D)  System unit  runtime (file I/O, strings, Halt ...)
  The game's own code is only 9,609 bytes; the rest is runtime/library.
  Game code is 100% covered (the 263 uncovered bytes are all Pascal string constants).

[Data file formats - worked out from the code]
  16X16.DAT   Text file holding 42 16x16 pixel pictures.
              One pixel is one character ('.'=0, '1','2','3' = CGA color number),
              with spaces between pixels.
              16 lines make one picture, with a blank line between pictures.
              They are read, drawn on screen, then captured with GetImage to
              make 42 sprites.
              (V1.DAT and 16X16A.DAT appear to be replacement pictures in the same format.)
  B_ST.DAT    Maps for 10 stages.  For each stage:
                - 11 lines x 20 characters = tile map
                  '.'=1 (empty), '0'~'9'=that numbered tile, '#'=food, 'a','b','c'=28,29,30
                - 4 integers (speed/parameters of the 4 enemies)
                - 1 integer (number of food items in that stage)
              The 12th row is always filled with 3 (floor) by the code.

[Game rules - read from the code]
  The map is 20 cells x 12 rows, each tile 16x16 pixels.
  Only rows with row % 3 == 2 are walkable; you move between them by ladder (tile 6).
  Movement uses diagonal jumps - go up-left/up-right (0x0a/0x0e), then land
  down-left/down-right (0x0c/0x10).  Space is a jump in place (0x0d).
  There are 4 enemies, each fixed to row 11/8/5/2, moving back and forth.
  If the cell underfoot is empty (1), you die after a 4-frame fall animation;
  tile 7 is instant death.
  Eating all the food clears the stage.  Bonus tile 0x1c = +500, 0x1d = +1000.
  Stepping on tile 0x1e spawns a moving platform.
  When stage 11 is reached it wraps to 1 and enemy speed increases by +2 (max 0x10).
  Initial high score is 30000.

[Porting to C]
  - The original has no symbols.  Function names were **newly assigned to match
    what they do** (LoadSprites, JumpMove, StageClear ...), and the original
    offsets are kept above each function and in the [function list] table at the
    top of the file, so they can be matched against the binary.
    Globals were likewise named by what they do (player_col, stage, score,
    enemy_dir[], platform_on ...).  Each declaration carries its original DS
    offset in a comment, so if you need the g_XXXX form you can map back using
    that table.
  - The Pascal calling convention (args pushed left->right, callee cleans up)
    was unwound into C argument order.
  - Compiler-inserted stack-check/IO-check calls were removed.
  - Control flow was structured with if/while/for.  No goto is used.
  - Graph/Crt/System functions are only declared as prototypes at the top of the file.
    To actually build and run it, plug in the graphics library of your choice there.
    (In other words, it is not "source that rebuilds as is" but a port meant to
     make the behavior readable.  It passes the syntax check with gcc -fsyntax-only.)

[Verification]
  The four largest and most complex functions (proc_0B12 movement/collision,
  proc_14BF player movement, proc_1358 cell check, proc_1E5B key input) were
  re-checked against the assembly down to argument order, loop bounds, signs,
  branch directions and array indices; the bodies match the assembly.
  In the process two global declarations (6-byte reals mistakenly written as
  int) were corrected.


[Function name table]  name <-> original offset
  LoadSprites    000A  load 16X16.DAT sprites       EatBonus         1033  collect bonus
  LoadStageData  01DC  load B_ST.DAT stages         SpawnPlatform    11D1  spawn moving platform
  GridToPixel    03CC  grid->pixel                  FallAndDie       1289  fall to death
  DrawTile       03EF  sprite at grid cell          CheckCurrentCell 1358  check cell stood on
  DrawTitleRow   0430  title character row          JumpMove         14BF  jump/diagonal up
  TitleScreen    0500  title screen                 LandLeft         1927  land down-left
  DrawStage      07DB  draw whole stage             LandRight        1A87  land down-right
  DrawStatusBar  09D2  bottom status bar            ClimbUp          1BE7  ladder up
  FormatNumber   0A2F  number->6-digit string       WalkLeft         1C84  walk left
  UpdateActors   0B12  per-frame actors/time        WalkRight        1D18  walk right
  DelayAnimated  0EAC  wait while moving enemies    ClimbDown        1DBD  ladder down
  EatFood        0F06  collect food                 HandleKey        1E5B  key input
  StartNewGame   1ECB  new game init                StageClear       2309  stage clear handling
  DeathAnim      1FDC  death sequence               GameLoop         24D8  main loop
  RestartStage   20BC  restart stage                ResetGame        2540  reset state
  HandleDeath    22CB  death handling               GameOverScreen   2579  game over
  main           2602  program body

[Global variable name table]  name <-> original DS offset
  graph_driver    0286  InitGraph driver      enemy_dir[]        2B3A  enemy direction
  graph_mode      0288  InitGraph mode        enemy_col[]        2B4A  enemy cell (col)
  last_key        028A  last key read         enemy_row[]        2B52  enemy row
  file_sprites    028C  16X16.DAT             enemy_sprite[]     2B5A  enemy picture no.
  file_stages     038C  B_ST.DAT              enemy_last_move[]  2B5E  enemy move time (real)
  map_cur[]       033C  current tile map      platform_last_move 2B7C  platform move time (real)
  map_orig[]      15FC  original tile map     player_col         2B82  player cell
  sprite[]        0488  42 picture pointers   player_row         2B84  player row
  sprite_size     0534  size of one picture   platform_col       2B86  platform cell
  player_sprite   2AE0  player pose           platform_row       2B88  platform row
  platform_sprite 2AE2  platform picture no.  platform_dir       2B8A  platform direction
  stage           2AE4  current stage         move_dir           2B8C  player direction
  round_no        2AE6  overall round         time_left          2B8E  time remaining
  lives           2AE8  lives left            hi_score           2B90  high score (long)
  food_tile       2AEA  stage food tile     score              2B94  score (long)
  stage_param[]   2AEC  enemy speed etc.      now_sec            2B9A  current second
  food_left[]     2AB4  food remaining        now_csec           2B9C  current 1/100 s
  food_total[]    2AC8  total food            stage_cleared      2B9E  clear flag
                                              player_dead        2B9F  death flag
                                              platform_on        2BA0  platform alive
                                              platform_phase     2BA1  platform anim phase
                                              quit_flag          2BA6  quit flag


[Smooth-motion version - bongbong_smooth.c]
  The game logic (cell coordinates, collision checks, timing) is identical to
  bongbong.c.  Only the way things are drawn to the screen was changed.

  1) Double buffering
     Two screens are kept in RAM (back buffer / background page); drawing goes
     only to the back buffer, which is then copied to the screen in one go,
     synced to vertical retrace (GfxFlip).  No flicker or tearing.
     The "background page" always holds the screen minus the moving things,
     so each frame only the sprite trails need to be restored from the
     background (GfxRestoreRect).

  2) Per-pixel movement
     The original erased and redrew in cell (16-pixel) units, so movement was
     jerky.  Here every moving object has its own screen position and glides
     toward the target cell in proportion to time (AcMove).  The duration matches
     how long the original stays in that cell - enemies 1000/speed ms, platform
     800ms, walking 60ms, diagonal jump 100ms, falling 125ms per row.  So the
     game speed is unchanged.

  3) Sprites are drawn transparently (TransPut)
     The original overwrote the whole 16x16 square, so the sprite's black margin
     erased the ladders/food behind it.  With per-pixel movement that becomes
     noticeable, so color 0 is not drawn.

  4) Depth and color (VGA 256 colors)
     The original has only the 4 CGA colors, but the screen is already VGA mode
     13h (256 colors).  For each color, 4 extra dark-to-bright levels are created
     in the palette, and after the sprites are loaded their edges are shaded -
     assuming light from the top-left, top/left edges get brighter and
     bottom/right edges darker.  Thin 1-2 pixel lines are not shaded (they would
     turn to mush).  So that a vertical seam doesn't appear every 16 pixels when
     tiles are joined side by side, the area left/right outside the box is
     treated as "solid".

  5) Walking pose and tail (missing pictures are synthesized)
     The original contains a drawn "walking pose" (0x0b / 0x0f - a crouched
     picture), yet uses it only briefly during diagonal jumps and not when
     actually walking.  So the picture just slides along unchanged.

       Walking   : while moving, alternate standing pose <-> walking pose every
                   90ms.  Since it's an original picture, the walk is obvious
                   at a glance.
       Tail      : on top of that, a gentle wag.  The tail is a vertically long
                   blob attached behind the body, so variants are made by
                   keeping the root (bottom) and pushing (shearing) it more
                   sideways the higher it goes; two per pose are stored starting
                   at slot 43, and cycled left-center-right-center every
                   WAG_MS (120ms) - about two swishes per second.  To change
                   the rate, just edit that constant (the walking pose uses
                   POSE_MS).
                   It also wags while standing - if it wagged only while
                   walking, a single step is too short to notice.  The body
                   itself is not moved by even one pixel.

                   For the side views (standing/walking) the tail is not sheared
                   but **rotated about its root**.  Shearing or tilting makes
                   the tail look like it slides back and forth along the body,
                   whereas fixing the root and rotating it as a whole makes the
                   tip trace an arc, so it looks like it sweeps side to side.
                   Four images at about +-11 and +-22 degrees are made with
                   1/256 fixed-point sin/cos, and for each output pixel the
                   source location is looked up in reverse, so no holes appear.
                   The ladder pose (0x0d) is a view from behind, so screen
                   left/right equals real left/right and the tail hangs down
                   between the legs.  So only in that case is it sheared
                   sideways.  (the rot field of TAILSRC[])
       Blinking  : the raccoon's eyes are black pupils inside whites (color 3).
                   The white pixels in the upper half of the uncolored picture
                   locate the eyes (FindEyes); every 3.4 seconds those spots
                   are covered with skin color for 0.11 seconds and a dark line
                   is drawn through the middle.
                   Because it is painted over what was drawn rather than as
                   separate pictures, no picture is needed for each
                   (walking pose x tail phase) combination.
                   The rate is controlled by BLINK_PERIOD / BLINK_LEN.
                   The ladder pose is a view from behind with no whites, so it
                   is skipped automatically.
       Enemies (bugs): the head stays put and the body rows are shifted one
                   pixel left/right in a staggered way, giving 4 variants each
                   (8/9) where a wave flows downward.  Each enemy has a slightly
                   different phase so the four don't move in lockstep.

     The variant rules are in two tables in bongbong_smooth.c: TAILSRC[] / WAVE_TAB[].

  6) Different colors per sprite
     The original screen is all cyan/magenta, so all ten foods are the same magenta.
     For each sprite kind a theme ("what to paint colors 1/2/3 with") is defined,
     and each theme gets 3 colors x 4 shade levels = 12 palette entries
     (204 entries starting at 16).

       Platforms / ladders / text   original colors unchanged (cyan/white)
       Raccoon                      orange body + dark red ears/nose + cream belly
       Enemies                      purplish magenta  (distinct from the player)
       Cherry red / carrot orange / apple red / banana yellow / grape purple /
       ice cream cream+pink / hot dog bun color / watermelon red+green rind /
       cake pink / pineapple gold
       Bonus pot and +500/+1000     gold
       Moving platform              light purple
       Deadly pillar                ivory

     The theme tables are just two, theme_rgb[] / spr_theme[] in
     bongbong_smooth.c, so to change colors you only edit those.

     Raccoon colors - in the original CGA the raccoon has a magenta body, sky-blue
     ears and nose, and a white belly.  It was drawn that way because there were
     only four colors; carried over as is, only the body turns pink while the ears
     and nose stay sky blue and stick out as if they didn't belong.
     Theme 1 was changed to an orange raccoon.
         color 1 (ears/nose)  (44, 6, 0)   dark red
         color 2 (body)       (60,28,10)   orange
         color 3 (belly)      (60,56,44)   cream
     ShadeRamp generates the 4 shade levels automatically from these three colors,
     so to change colors you only edit these nine numbers.  Enemies are purplish
     and platforms/ladders cyan, so they contrast well with the orange raccoon.


[One original bug fixed - both versions]
  In 16X16.DAT the separator line between pictures is a blank line in the early
  part of the file, but in the later part it is a name line like
  "[ 16 * 16 ] : b1.dat", and its position also moves from after the picture to
  before it.  The original always skips exactly one line, so from the 23rd
  picture on everything is shifted by one line: a stray line was attached on top
  of pictures like the pot or the falling raccoon, and the bottom line was cut
  off.  Fixed to skip until a data line (first character . 1 2 3) appears
  (SkipToDotData).


[Korean edition - BONGS.EXE only]
  All on-screen text was changed to Korean.  It uses the two fonts in the folder.

      HSMALL.FNT  Johab 8/4/4-set Hangul font
                  360 glyphs x 32 bytes (initial 8 sets x20 + medial 4 sets x22 +
                  final 4 sets x28), drawn at 12x12 inside a 16x16 box.
      ESMALL.FNT  Latin font, 256 characters x 16 bytes (actual ink is 5x11)

  Korean strings in the source are left as UTF-8.  OutTextXY reads UTF-8,
  decomposes each Unicode syllable into initial/medial/final, takes the three
  pieces from the Johab font and draws them on top of each other.  So there is
  no need to embed Johab/Wansung codes in the source; to change wording you
  just type it in Korean.

  A text line is 12 pixels high, Latin width 6, Hangul width 12.  The original
  was 8x8, so since the text got bigger the title screen line spacing and the
  status bar positions were laid out anew.
  The status bar starts at y 186 (the floor tile only uses the top 8 lines of
  its cell, so the area below is empty).

      [Best] 030000   [Score] 000000   [Time] 100   [Stage] 16   [life icon] 3
      (labels shown in Korean on screen)

  The stage number is new; the original doesn't have it (the original only shows
  it at the bottom of the right-hand column).
  The total width was set to 292 pixels and centered with 14-pixel margins on
  each side.

  To move things around, just edit the HUD_* constants near the top of
  bongbong_smooth.c.

  On the title screen, the title was changed to "Bong Bong Korean Edition /
  VGA Enhanced" (in Korean), the credits were merged into one line
  "Made by: Lee T.K. (Yonsei Univ. Computer Science 1989)", and below it
  "Enhanced: Haneulso (DOS Museum 2026)" was added (both in Korean).  The
  raccoon row and "Press any key" were moved down accordingly.


[Sound]  * Currently identical to the original (SOFT_SOUND = 0 in tp.c)
  The description below is kept for when you want to turn it on.  Just set
  SOFT_SOUND to 1.

  The original simply switches a square wave on and off on the PC speaker, so it
  sounds harsh.  There's no gap between notes so they blur into one lump, and
  starts/ends cut off abruptly and click.

  The PC speaker has only two levels, on/off, but if the gate (bit 1 of port 61h)
  is opened and closed fast enough to be inaudible (about 3kHz), volume can be
  imitated by "the fraction of time it's on".  Using this, four things were added.

      - 4ms rest when the note changes  : notes are clearly separated
      - 4ms glide at note start         : the click disappears
      - volume decay while waiting      : takes the edge off the square wave
      - light vibrato on long notes     : less flat

  Sound identical to the original is the default (SOFT_SOUND = 0).


[Stages 11~20 added - BONGS.EXE only]
  The original B_ST.DAT has only 10 stages.  10 more were made in the same format
  and appended.  The original version (BONG.EXE) reads only the first 10, so it
  still works unchanged.

  Rules followed when making stages (read off the original 10)
      row 1            ladder row (no floor above, so all '.')
      rows 2,5,8,11    walking rows - items (# food / 7 instant death / a,b bonus /
                       c platform spawn) and ladders ('6')
      rows 3,6,9       floor rows - 2 left end / 3 right end / 4 middle / 5 single
                       (the left end of a floor starting at cell 1 and the right
                        end of a floor ending at cell 19 are '4') / 6 where a
                       ladder passes through
      rows 4,7,10      ladder rows
      row 12           always filled with floor (3) by the code
      One ladder = place '6' in three cells w, w-1, w-2 starting from the lower
      walking row w, connecting to level w-3.

  From stage 11 on there are slightly more items than in the original.
      12~16 food (original 10~13), 2~3 bonus pots, 1~2 platform spawn tiles
  If three or more items sit in a row, the middle one is turned into a deadly
  pillar to break them up.  Since a jump skips over two cells, a single pillar
  can be jumped, so to eat all the food you have to jump over it once.

  Places where a deadly pillar (tile 7) must not go
      - the cell you stand on after climbing up a ladder, or after climbing down
        (mid-climb you can't dodge, so it's certain death.  The original 10
         stages don't put pillars there either)
      - bottom level from cell 17 on (right next to the raccoon's start spot)
      - next to an existing pillar.  Two adjacent ones can't be cleared even by
        a jump (skipping two cells).  The original 10 stages have no adjacent
        pillars anywhere either.
      - spots that block an escape route on a row where ducks appear (see below)
  Bottom-level ladders are also kept to cell 15 or below, at least five cells
  away from the start spot.


  [Stage design accounting for two ducks per level]

  The movements confirmed in the game are:
      walk    one cell.  Facing the other way, it turns first (about 0.09 s)
      jump    skips two cells.  The middle cell is jumped over (about 0.25 s)
              => only a floor gap of width 1 can be crossed.  Width 2 and up can't.
      ladder  one cell up/down (about 0.08 s)
      duck    moves back and forth over cells 1~19 of its level.  Ignores gaps,
              tacks and items as it walks.  Overlapping in the same cell kills
              you, and you can't jump over it either (both cells passed are
              checked).

  So there is only one way to avoid a duck: "leave that level by ladder"
  (ducks can't reach the middle ladder cells on rows 4,7,10).  On the bottom
  level, cell 20 is itself a safe corner because the duck turns back at cell 19.
  When two ducks come from both sides on one level you can get caught in the
  middle, so stages 11~20 were built to follow the rules below and checked by
  machine.

      1. On a row where ducks appear, from any cell you must be able to reach a
         refuge (a ladder to climb / bottom-level cell 20) within 2 moves
         (walk 1, jump 2).
      2. Floors on rows where ducks appear have only width-1 gaps.  Width 2 or
         more cuts the row into pieces, creating areas with no escape.
      3. After placing tacks, rule 1 is checked again; if a tack blocks an
         escape route it is taken back.
      4. Moving platforms (tile c) only go on rows without ducks.
      5. Duck speed was lowered.  The game further slows the B_ST.DAT values
         4~7 to 2/3, so in practice it's 2~4 cells per second (the player does
         about 11 cells per second).  The original stages 1~10 have one per
         level at 3~8 cells per second.

  [Machine checks performed]
      (1) File re-read - read B_ST.DAT exactly the way the game does and verify
          that every food can be reached from the start spot (20,11) by
          walking, jumping and ladders.
          All of stages 11~20 pass, 53~60 reachable cells (original 49~61).
      (2) Escape route check - rule 1 above re-verified with a separately
          written checker.
          All of stages 11~20: "worst case 2 moves to a refuge".
      (3) Autoplay - without touching the game code (bongbong_smooth.c), an
          autopilot that only feeds keys was attached, and stages 11~20 were
          actually played from start to finish.  All 10 stages were cleared
          without losing a single life, with 45~73 seconds left (limit 100 s).
          Running the same autopilot on original stages 1~10 dies on stages
          5,7,9,10.  The original stages are about "outrunning a single duck",
          which doesn't fit this autopilot's hide-on-a-ladder approach - which
          also means the new stages provide that many more corners to escape to.
      Used for checking: mkstage.py (generation) / verify.py (reachability) /
                         safety.py (escape routes) / _djstub/play.c (autoplay).
                         Not included in the distribution.

  * The original, after clearing the last stage, went back to stage 1 with
    enemies +2 faster and looped forever.  The Korean edition ends at stage 20;
    clearing stage 20 shows a "Congratulations / You cleared all 20 stages /
    Final score" screen with a fanfare and ends the game.
    (The original rule remains intact in bongbong.c.)

  Changes made on the C side alongside
      map_cur / map_orig      [2700] -> [5100]   (20*240+20*12+12 = 5052)
      food_left / food_total  [12]   -> [22]
      stage_param             [48]   -> [88]
      last stage in LoadStageData   10 -> STAGE_MAX(20)
      '#' tile number          food_tile+stage-1 -> 0x12 + (stage-1)%10
                               (there are only 10 food pictures, so from stage 11
                                they cycle again)
      wrap stage in StageClear 11 -> STAGE_MAX+1
      number of enemies        two per level from stage 11 (see below)
      DrawStage right icons    the original lays out 16x16 icons in a single
                               vertical column, which tops out at 11.  They were
                               shrunk to 8x8 and laid out in two columns
                               (2 x 10 = 20) so all 20 stages are visible.
                               (shrunk by picking the most frequent color in
                                each 2x2 block)


[10 new foods for stages 11~20 - BONGS.EXE only]
  The original has only 10 food pictures (sprites 18~27), so from stage 11 the
  first ones were reused.  10 new ones were drawn exclusively for stages 11~20.

      43 strawberry  44 orange  45 lemon       46 pear        47 peach
      48 kiwi        49 lime    50 mangosteen  51 sapodilla   52 papaya

  The pictures are in 16X16B.DAT, in exactly the same character-picture format
  as 16X16.DAT.
  ('.' transparent / '1','2','3' are theme colors 1,2,3.  Each pixel separated
  by a space.)
  The bottom line of each picture is aligned to the 15th line like the original
  food - otherwise it looks like it's floating above the floor.

  Changes made on the C side alongside
      sprite[]                [80] -> [128].  43..52 are the new foods,
                              slots from 53 on are for tail/wiggle variants
                              (extra_next)
      LoadExtraSprites()      reads 16X16B.DAT to fill sprite[43..52].
                              If the file is missing it does nothing and
                              new_food_ok stays 0, so the original 10 are reused
                              as before.
                              (ResetTry() was added to tp.c - the program doesn't
                               stop even when the file is missing)
      FoodTile(stage)         decides the stage's food picture number in one
                              place.  Stages 1~10 0x12+stage-1, stages 11~20
                              43+stage-11.  LoadStageData / StageClear /
                              JumpStage / ResetGame all use this function.
      theme_rgb / TH_N        17 -> 19.  Added a brown theme (17) for chestnut/
                              mushroom and a purple theme (18) for eggplant.
                              The palette now uses 16..243, so the dust/sparkle
                              colors were moved from 220~222 to 244~246.
      spr_theme[]             [43] -> [53].  Themes for the 10 new foods filled in.
      icon_small[]            [10] -> [20].  From stage 11 the right-hand "stages
                              passed" icons show the new food pictures.
      PickItemCell()          the sparkle effect now also picks new food cells.

  * 16X16B.DAT must be included in the distribution (release).  The game runs
    without it, but from stage 11 the food reverts to the original 10.


[Title D key - full demo (stage 1 to the last) - BONGS.EXE only]
  Pressing D on the title makes the computer clear stages 1 through 20 in order.
  Any key stops it.

      DemoStage(stage, time limit)  plays one stage with the autopilot
                                    1 cleared / 0 not cleared / -1 user pressed a key
      DemoRun()                     the single stage that runs when the title is
                                    left idle (cycles 11/14/17/20)
      DemoAll()                     D key - stage 1 to the last

  When a stage is cleared, StageClear is called exactly as when a person clears
  it, showing the "Bonus +nnnn" score screen, the "Next food is" picture and the
  clear fanfare.  Clearing the last stage shows the congratulations screen too.
  If a stage isn't cleared, it retries up to three times with gradually smaller
  margins ("bold mode" d_bold 0 / 1 / 2 - margin 800 / 450 / 250ms).  If that
  still fails it moves on to the next stage.  It never stops anywhere and goes
  through to the end.  At the end it shows how many stages were cleared.

  Autopilot results
      All 20 stages are cleared.  Only original stage 9 needs a second attempt;
      the other 19 are cleared on the first attempt.
      Running each stage six times with slightly varied duck phases (first
      attempt): 18 stages 6/6, original stage 10 17/20, only original stage 9
      0/6.  Stage 9 is 5/6 on the second attempt and 6/6 on the third.
      Original stage 5 is 20/20 - also 6/6 with the real clock.

  Preventing fidgeting up and down on ladders
      Dodging and then stepping straight back off makes it dangerous again, so
      it climbs again, over and over.  At first this was blocked with a time
      rule like "don't step off for a while", but then it would stand still
      waiting for the duck to pass and fail to clear the stage.
      So the criterion was changed from time to "is it worth stepping off".
          d_progress_ok()   steps off only when it can move sideways right after.
                            If stepping off would just mean dodging again, it
                            doesn't step off at all.
          d_safe_ex(,,400)  allows 400ms more margin for the duck approaching
                            during the time it takes to step off.
          D_TURN_MS 250     don't immediately reverse a vertical move just made.
      With this, the up-and-down shuttling dropped noticeably while stages 11~20
      are still all cleared.

  Look at the distance to enemies first
      Originally the first question was "can it reach a ladder from the current
      cell within 0.9 s".  So on rows with few ladders (as in original stages
      1~10) it judged the whole row dangerous even when the duck was at the far
      end, and wouldn't take a single step.
      People don't play like that - if the duck is far off you go, and pull out
      when it gets close.  So distance was put first in the decision order.
          d_edist()      how many cells from that cell to the nearest enemy
          D_FAR_CELLS 3  if more than three cells away, move even if the ladder
                         is far
      2 / 3 / 4 were all tried and the number of stages cleared was the same for
      all three (ten stages 11~20, overall 19/20).  Smaller values mean less
      hesitation but cut it closer (with 2 it died once on original stage 1).
      3 is the default.
      This alone took the full demo from 18/20 -> 19/20, and most stages are
      cleared on the first attempt (stage 1 31 s -> 17 s, stage 3 38 s -> 16 s).

  Running away from the duck
      When a duck came into the adjacent cell it judged "that cell will soon be
      stepped on by the duck" and that there was nowhere to retreat, so it only
      went up and down a ladder and failed to clear the stage.
      In fact the player takes 0.09 s per cell and the duck 0.2 s, so even
      running in the same direction it stays ahead.  So when there's only one
      duck on that level, retreating one cell away from the duck was changed to
      require only "that I get there first" (away in d_flee).
      This alone raised the full demo result from 16/20 -> 18/20.

  Stepping off onto a ladder cell - original stage 5 bottom row
      "Can it step off onto the ladder" was judged by the same yardstick as
      other cells (800ms margin + 400ms while stepping off).  That ends up
      demanding as much as 1.2 s to step onto a ladder cell.  The bottom row of
      original stage 5 has only two ladders, at cells 2 and 16, and one duck
      going back and forth; the brief moment when the duck turns around at
      cell 19 (1.0 s) is the only opening, so it kept missing it and just went
      up and down on the ladder.
      A cell where the feet already touch a ladder (or the cell-20 corner the
      duck can't reach) can be escaped by climbing right there even if the duck
      comes.  So only those cells get a separate margin of 400 / 300 / 200ms
      (refm in d_safe_ex).
      With this, original stage 5 was cleared on the first attempt for the
      first time.

  Unreachable food is postponed for a while - original stage 9
      Pathfinding (d_plan) doesn't look at ducks.  So if the "nearest food"
      happens to be unreachable because of a duck, it keeps staring that way
      and shuffles back and forth in the same place.  The bottom row of
      original stage 9 is like that - to reach the cell-3 ladder you have to
      get past the duck, and you can't overtake a duck on the same row.
      If it can't eat the target within 6 s, that food is postponed for 12 s
      and other food is taken first (d_ban_add / d_banned).  If everything is
      postponed, the postponed ones are put back into the choice.
      People play like that too - leave what doesn't work and eat elsewhere first.

  Don't walk carelessly into dead-end cells - original stage 10 top row, stage 9 top row
      It judged "far enough" only by D_FAR_CELLS (three cells), but cell count
      alone wasn't enough.  Cell 14 on the top row of original stage 10 is an
      isolated cell with gaps at both 13 and 15, and the only way out is a
      two-cell jump to 12.  It judged a speed-7 duck (seven cells per second)
      six cells away as "far", jumped in, couldn't get out, and was caught
      standing there.  Cell 19 on the top row of original stage 9 is the
      same - 18 is a tack and 20 is the wall, so the only option is to jump to
      17, but the yardstick for going in (d_rtime, +340/+500) was looser than
      the one for coming out (d_movesafe, +400/+500 plus that cell's safety),
      so once in it couldn't get out.
          d_backout(c,r)   how many steps it can retreat away from the duck.
                           If it can only retreat one step, it's a "dead-end cell".
                           (one gap can be jumped over, and if there's a ladder
                            that way it's always considered fine)
          pockm            dead-end cells get 700 / 500 / 300ms extra margin.
                           The "far away" shortcut and the "can just run away"
                           path are also not used for dead-end cells.
      d_flee also doesn't flee into a dead-end cell (only when there's nowhere else).
      With this, original stage 10 went 1/6 -> 6/6 and stage 3 5/6 -> 6/6.

  Waiting on the ladder until the duck passes - original stage 5 bottom row
      You can't overtake a duck on the same row.  But the autopilot only looks
      one move ahead, so it would step off toward the duck, approach, retreat
      when it got dangerous, then approach again, over and over.  On rows like
      the bottom rows of original stages 5 and 9, with just one ladder at each
      end, this becomes running in place - it shuttled along the 20 cells until
      30 s passed and gave up on the stage.
          d_clearside(c,r)  if there's a duck "between me and the target" on the
                            row to step onto, don't step off yet.  Wait on the
                            ladder, and once the duck passes to the other side,
                            cross in one go.
      This is only considered when there's one duck on the level.  From stage 11
      there are two per level and the way is rarely clear, so applying this
      yardstick too means it never steps off at all
      (in fact stages 8, 12, 15, 16, 20 were blocked entirely).
      It only waits on the first attempt.  From the second attempt on it drops
      the waiting and squeezes in - that's what it takes to clear original stage 9.
      With this, original stage 5 became 20/20 on the first attempt (6/6 with the
      real clock too).

  Not standing still for long on a stage it can't clear
      If it doesn't eat a single food in 30 s (DEMO_STUCK_MS), it gives up on the
      stage and restarts.  Without this, on a stage that doesn't suit it, it
      would stand there for the full 100-second time limit, and the viewer
      would feel "it froze on that stage".

  No skipping - retry until cleared
      It used to try three times and skip the stage if it failed.  Then the next
      stage appears on screen, but that stage wasn't "cleared", so to the viewer
      it looks like it moved on by itself as time ran out.
      Now it retries until cleared (up to DEMO_TRY_MAX 8 times).  Each retry
      uses a different margin (bold 0 -> 1 -> 2 -> 1 -> 2 ...), so the timing of
      encounters with the duck changes, and a stage that failed once gets
      cleared next time.
      Running all 20 stages in a row, 19 are cleared on the first attempt and
      only original stage 9 on the second - no stage is skipped.


[Enemies missing a step - BONGS.EXE only]
  Every second the original reset the clock to 0 with SetTime(0,0,0,0), and also
  pushed the enemies' "last move time (enemy_last_move)" to 0 along with it.
  An enemy moves one cell when "speed x (now - last move) / 100 >= 1", so at the
  point where a second rolls over a whole step is lost.

      speed 2 cells/s -> 1 cell per second  (half!)
      speed 4 cells/s -> 3 cells per second
      speed 5 cells/s -> 4 cells per second

  The slower the enemy, the bigger the loss, so on stages 11~20 (speed 2~4
  cells/s) the enemies lurched as if taking a step and resting.  Fixed by also
  subtracting the amount the clock was turned back (100 = 1 s) from
  enemy_last_move, so the steps are now evenly spaced.

  But doing only that makes the enemies noticeably faster (faster than they
  looked in the original).  Since the dropped steps effectively defined "the
  original's real speed", one cell is subtracted on the speed side
  (ENEMY_LOSS 1) to keep the apparent speed the same.
      Result: speed same as the original, steps even.
      With ENEMY_LOSS set to 0 they run at exactly the speed written in B_ST.DAT.
  (bongbong.c, which is the faithful original, was not touched)

  When two appear on one level, the second one's start cell was also moved from
  10 (dead center) to 14.  Starting at cell 10, the two moved like mirror images,
  repeatedly meeting in the middle and parting, so it looked like they "only go
  back and forth in the middle".
  (ENEMY_ROW2_COL)

  After the fix, stages 11~20 were re-checked with autoplay.  All ten stages are
  cleared without losing a single life, with 51~88 s remaining.


[Removing the hitch when eating - BONGS.EXE only]
  When food was eaten, the original played the eight notes do-re-mi-fa-sol-la-ti-do as
      Sound(note); Delay(25);  ... x8 ; NoSound();
  Keys aren't read while Delay runs, so every time you ate, control was blocked
  for about 0.3 s.  With a dozen-plus foods per stage, it hitched every time.
  (Since it's DelayAnimated, enemies and the clock kept running - only the
  player couldn't move.)

  Solved by adding a "non-blocking melody" to tp.c.
      SoundJingle(notes, count, note length)  only schedules the notes and returns immediately
      SoundJingleStop()                       stops playback
      SoundJingleBusy()                       is it playing
  Every time FrameSync and Delay run (= every frame), jingle_poll() advances to
  the next note.  While a melody is playing, Sound/NoSound calls such as
  footstep sounds are ignored so the melody isn't cut off.  The sound itself has
  the same notes and lengths as the original.

  Places changed this way
      EatFood        only schedules the eight notes and returns immediately
      EatBonus       same melody + EatPosePoll restores the eating pose when
                     it's time (doesn't stop and wait)
      SpawnPlatform  the two-note beep-beep is scheduled too
  On death or stage end (DeathAnim / StageClear / RestartStage) any remaining
  melody is cut off.

  Measured with autoplay, the time remaining after clearing stages 11~20 rose
  from 45~73 s to 55~89 s.  That's a dozen-plus foods x 0.3 s given back.


[High score table / pause / sound off / continue / demo play - BONGS.EXE only]

  1. High score table (BONG.HI)
     The original hard-coded hi_score to 30000 and didn't even update it during
     the game.  Fixed so the "Best" field at the top of the screen follows the
     score as soon as it exceeds that value, and when the game ends it checks
     whether the score makes the top five and takes a three-letter name.
     BONG.HI is just a text file, so it can be edited with Notepad.

         TKL 30000
         SKY 24000
         ...

     If the file doesn't exist it starts with defaults like the above, and where
     it can't be written (read-only media etc.) it silently skips.
     The name is entered by choosing letters/positions with the arrows and
     finished with space.

  2. Pause (P) / sound off (S)
     During the game P pauses and any key resumes; S toggles sound off and on.
     If the game clock ran while paused, the remaining time would be cut by a
     chunk, so on resume SetTime(0,0,0,0) and the enemies' "last move time" are
     reset together (ClockResync).
     The sound switch is blocked in a single place, Sound() in tp.c
     (SetSoundOn/GetSoundOn).

  3. Continue
     When all lives are used up, it asks while counting down 10 seconds.  Pressing
     a key restarts from the stage where you died with 3 lives, keeping the
     score.  GameLoop checks continue_flag and calls only RestartStage instead of
     StartNewGame.

  4. Demo play (attract mode)
     If no key is pressed for 5 seconds on the title, the computer shows one stage.
     Pressing any key starts the game immediately.
     The autopilot used to check the stage data was moved into the game as is.
     It moves in the same order a person thinks.
         a) find the shortest path to the remaining food (one step counted in
            milliseconds)
         b) check whether the first move is OK - the criterion is "can it escape
            by ladder before the duck reaches it"
         c) if not, retreat toward a ladder, leave the level, and wait for the
            duck to pass
     The stage shown rotates 11 -> 14 -> 17 -> 20.  Original stages 1~10 are
     about "outrunning a single duck", which doesn't fit this hide-on-a-ladder
     approach well, so they weren't included.
     It calls WalkLeft/JumpMove/ClimbUp directly without going through the
     keyboard, so it doesn't mix with keys a person types.
     * Demo play runs before the game starts, so DemoRun sets enemy_row[1..4]
       itself, which StartNewGame would normally set.


[Two enemies per level from stage 11 - BONGS.EXE only]
  The original has 4 enemies, one fixed per level (rows 11/8/5/2).
  From stage 11, slots 5..8 are also used, so up to two appear per level.

      5 pairs with 1 on the same level, 6 with 2... and so on, and the four
      speed values in B_ST.DAT are shared within each pair.  However, two
      sweeping one level is too tight, so from stage 11 speed is slowed to 2/3
      (e.g. 9 -> 6).  Adjust with ENEMY_SLOW_NUM / ENEMY_SLOW_DEN.
      Instead, the second group starts from the middle (cell 10) heading left -
      1..4 start from the left end (cell 1) heading right.
      If that level's speed is 0, neither appears.

  Enemy arrays were grown [8] -> [9], and actor slots 6 -> 10.
  Collision checks for cells passed during a diagonal jump also look at both
  members of a pair.
  The two macros ENEMY_N() / ENEMY_SPEED() are all you need to read to see the rules.


[Move only as long as a movement key is held - BONGS.EXE only]
  While a movement key is held, the keyboard keeps pushing repeat input into the
  buffer (16 slots).  The original takes one per frame, so even after letting go
  it kept moving for a while by however many had piled up, often walking
  straight into a trap or an enemy.
  Now after HandleKey processes one key, whatever remains in the buffer is
  discarded.  Holding a key keeps walking at the keyboard repeat rate, and
  letting go stops immediately.
  (Only ESC is not discarded - it would be bad if you couldn't quit the game.)


[Stage skip - BONGS.EXE only]
  Alt + right arrow = next stage, Alt + left arrow = previous stage (wraps 20 -> 1).
  The stage number on the right side of the screen (round_no) also follows the
  current stage number.  The original looped stages endlessly and counted the
  total, so it kept going up 21, 22...; that doesn't fit the Korean edition,
  which ends at stage 20, so it was made equal to stage.
  To let these keys through, keyboard reading in tp.c was switched from the old
  int 16h functions (AH=00/01) to the enhanced functions (AH=10/11).  The old
  functions filter out codes that only exist on 101-key keyboards (Alt+arrow).
  In exchange, the gray arrow keys return 0xE0 instead of 0 in AL, so both are
  treated as extended keys.


[Item sparkle - BONGS.EXE only]
  Now and then a white dot flashes, grows and disappears on food, bonus pots and
  platform spawn tiles.  It sweeps the item cells on screen once, picks one by
  reservoir sampling, shows dot -> cross -> dot over 0.26 s, rests about 0.38 s,
  then picks the next cell.  Up to two sparkle at the same time.
  (Adjust with SPARK_N / SPARK_LIFE / SPARK_GAP)


[Dust underfoot when jumping - BONGS.EXE only]
  On landing, five small dots spread sideways from underfoot, rise slightly and
  fall.  For the first half they're thick at 2x2, then thin out to a single dot.
  Dust also rises when taking off (SpawnDustKick).  Compared to landing, the dots
  are reduced to 3 and spread sideways harder (74), leaving just a feeling of
  "pushed off".  The position is taken from the cell where the jump started,
  not screen coordinates, so the dust stays on the floor even after the body has
  risen.  The dust position is in cell coordinates rather than screen
  coordinates and is kept from going below floor height, so even while still
  sliding it rises exactly on the floor.  Over 0.28 s it fades from light gray
  (48,48,48) to dark gray (26,26,26) and disappears.
  Its colors have their own palette entries 220/221 (DUST_C1 / DUST_C2).  It isn't
  left on the background page, only drawn to the back buffer, so it is erased
  automatically the next frame.  (Adjust count with DUST_PUFF, time with
  DUST_LIFE, colors with DUST_C1/DUST_C2)


[Score floats up when eating - Korean edition only]
  "+100" floats up from the spot where food was eaten, fading as it goes.  Bonus
  pots show +500 / +1000.  When only the score digits at the bottom change, it's
  hard to notice what's worth how much, but showing it where it was eaten makes
  it obvious why the pots are good.
  It rises 18 pixels over 0.8 s (SCORE_LIFE / SCORE_RISE), and in the last third
  it turns dark yellow and fades out.  Up to four at once (SCORE_N).
  Like dust and sparkles, it isn't left on the background page; it's drawn only
  to the back buffer, and the next frame that spot is restored from the
  background (GfxRestoreRect).
  Eating at the leftmost/rightmost cell would clip the text off screen, so x is
  pushed inward.
  The colors use two separate palette entries, 247 (bright yellow) / 248 (fading).


[Fixed see-through eyes - Korean edition only]
  Since the original is CGA 4-color, the raccoon's pupils and mouth were drawn in
  color 0 (black).  But here color 0 is used as "transparent" (TransPut), so
  whatever was behind showed through - when hanging on a ladder, the ladder
  showed through the eyes.
      FillHoles()   flood-fills color 0 from the sprite border, separating what
                    it reaches as true outside (transparent) and what it doesn't
                    as inside the picture (pupils/mouth).  The inside is painted
                    with palette 249 (true black) so it doesn't show through.
  Applied only to things drawn transparently - the raccoon's eight poses, the
  eating pose, falling, and ducks.  Platforms, ladders and food are stamped onto
  the background whole, so there's no reason to.


[Alternating hands and feet on ladders - Korean edition only]
  The original has only one ladder pose (0x0d), so climbing up or down just slid
  the same picture along.  Two pictures were made with one hand and the opposite
  foot raised by a pixel, alternated on each cell climbed (ClimbUp/ClimbDown).
  When the left hand goes up, the right foot goes up; when the right hand goes
  up, the left foot goes up.
      arms  left x1..4  / right x11..14   (y9..11)  raised two pixels
      feet  left x2..5  / right x10..13   (y14..15) raised one pixel
  In a 16-pixel picture a one-pixel move is hard to notice, so the arms move two
  pixels.  Raising the feet two pixels made them look detached from the body,
  so they move one pixel.
  It's a view from behind, so the middle vertical strip (x6..9) is the tail -
  that is left untouched.
  The same is done for the four images made by tail wagging (TailWag), so on the
  ladder the tail wags while hands and feet alternate.
  The generated pictures go into free slots of sprite[] (20 tail + 8 duck +
  10 ladder = slots 53 through 91, array of 128).


[Fixed continue happening even on N - Korean edition only]
  At "Continue ?" any key other than ESC continued.
  Even N continued, so asking was pointless.
  Now Y / space / Enter continue, and N or ESC quit.  Other keys are ignored and
  the 10-second countdown continues.  The screen also says what to press:
  "Y = Yes    N = No".
  (When first written, main didn't call MakeClimbFrames, so nothing happened.
   It must be called alongside FindEyes/ShadeSprites/MakeTailFrames/
   MakeWaveFrames/MakeSmallIcons.)


[Ladders slower than walking - Korean edition only]
  In the original, one ladder cell and one step on flat ground are both two
  DelayAnimated(0x19) calls.  So it looked like sliding up rather than "climbing"
  the ladder.
      CLIMB_DELAY 0x32   two DelayAnimated calls per cell = twice walking (0x19)
      CLIMB_MS    176    the glide time during that (walking is WALK_MS 88)
  Increasing these two numbers in the same ratio slows it further.

  Demo play (D) needed adjusting too.  The autopilot's safety judgment compares
  "time until the duck arrives" with "time to escape by ladder", so slower
  ladders put escaping at a disadvantage.
      DEMO_STUCK_MS  30 s -> 45 s   (a stage takes longer to play)
      ladder cell cost in d_plan  80 -> 176
  Adding the ladder slowdown to the margin values (marg/refm/D_LANDV) was also
  tried, but being more cautious actually increased the stages it couldn't clear
  (original stage 9 second attempt 4/5 -> 0/5).  Better left as is.
  Starting a little later on each retry
      Retrying with the same margin meets the duck at the same moments, so the
      result is the same.  In fact original stage 9 failed eight times in a row
      at the same spot (one food left) and was skipped.  Starting each retry
      k x 83ms later to shift the duck's phase got it cleared on the third
      attempt.
  Verified by running stages 1 through 20 end to end with the real clock - 19
  stages on the first attempt, only original stage 9 on the third.  No stage
  skipped.


[AdLib tune on the title screen - Korean edition only]
  BB00.VGM is an OPL2 (YM3812) tune - 4.3 s, 287 register writes.
  VGM is a log saying "at sample N, write this value to that register", so
  writing it straight to the OPL2 ports 0x388 (address) / 0x389 (data) produces
  the sound.
      VgmPlay(file)   reads the file and starts playing.  Returns 0 if there's no
                      AdLib or no file (in that case the PC speaker melody
                      plays as before).
      VgmStop()       stops and silences the chip (key off + minimum volume).
      VgmBusy()       is it still playing
  It doesn't stop the game.  Like the short melodies (SoundJingle), each time
  FrameSync and Delay call it (vgm_poll), only the commands whose time has come
  are processed.  Commands handled are 0x5A (OPL2 write) / 0x61,0x62,0x63,0x7n,
  0x8n (wait) / 0x66 (end); commands for other chips are skipped by their length.
  If it has fallen far behind (more than 0.25 s) after visiting another screen,
  it doesn't catch up but resyncs to the current time.
  AdLib presence is detected by running timer 1 and checking whether the status
  bits change 0x00 -> 0xC0 (the long-standing method).  After a register write
  the status port is read 6/35 times to satisfy the 3.3us / 23us OPL2 requires -
  correct even on fast machines.
  Turning sound off with the S key stops the tune too.
  The title screen, even after its 12-second key wait, keeps waiting while the
  tune is still playing (the current tune is 4.3 s, so the 12 s is what counts).

  During the game BB01.VGM plays (54.9 s, 11,761 register writes).
  This tune has a loop start offset in the VGM header (0x1C), so on reaching the
  end (0x66) it jumps back there and continues forever.  It was separately
  verified that the loop point (0x2D3) is on a command boundary and that the
  loop section length matches the value in the header (2,419,200 samples).
  It's hooked in two places, StartNewGame and RestartStage, as "if the tune now
  playing isn't BB01, play it".  So the tune doesn't break when the stage
  changes or you die, and coming in from the title switches from BB00 to BB01.
  (At first it was hooked only in RestartStage, but a new game goes through
   StartNewGame without passing RestartStage, so there was no tune on the first
   stage.  This was caught by adding an OPL emulation to the test layer and
   counting "how many register writes in the first second after the stage
   starts" - it was 0.)  It stops when the game ends (GameOverScreen).
  When the game ends BB03.VGM plays (10.5 s, no loop).  The original waited for
  a key there with ReadKey, but then the tune doesn't advance meanwhile, so it
  was changed to wait running FrameSync until a key arrives.
  Since switching tunes re-reads the file, VgmPlay remembers the file name.
      title screen     BB00.VGM    4.3 s, once
      in game          BB01.VGM   54.9 s, loops forever
      stage cleared    BB02.VGM    3.6 s, once
      game over        BB03.VGM   10.5 s, once
      all cleared      BB04.VGM   15.5 s, once
      falling          BB05.VGM    1.7 s, once
      high score       BB06.VGM   17.1 s, loops forever
  Files needed: SOUND.DAT (eight tunes bundled together - see below)
  If any one is missing, that spot falls back to the PC speaker as before.


[Silencing sound on exit - Korean edition only]
  Even after the program exited, the last note the OPL was playing kept ringing.
  Key off (0xB0~0xB8) alone leaves the tail of the sound (release), and after the
  game exits there's nobody left to cut it off.
      SoundShutdown()   turns off the PC speaker (forcibly, even mid-melody),
                        and puts the OPL fully to sleep in the order key off ->
                        fastest decay/release -> minimum volume -> all
                        registers 0.
  It's called from CloseGraph, and also registered with atexit in InitGraph so it
  isn't missed whichever way the program ends (Halt, exit, error).
  Verified by having the test layer remember OPL registers and count "channels
  with key held down" - 6 channels while the tune plays, 0 after SoundShutdown.


[A "wheee~" when falling - Korean edition only]
  The original made no sound at all while falling (the death sound came only
  after the fall finished).
  If there's an AdLib, BB05.VGM plays (1.7 s, no loop).  It's a whistle sliding
  down exponentially from 1900Hz to 170Hz with a 7.5-per-second wobble on top,
  and a metallic tone layered an octave above.  It gets slightly quieter as it
  descends, so the tail sounds natural.  fnum/block is rewritten every 8ms
  (1239 times), so it's heard as a slide rather than steps.
  While falling the game tune (BB01) pauses briefly, and on hitting the bottom
  it's cut off with VgmStop.  On restart RestartStage plays the game tune from
  the beginning.

  Without AdLib (no file or no card), the PC speaker is used as before.
      SoundSlide(1800, 180, ms)   slides the PC speaker pitch
  FallAndDie sets the length according to the fall height (125ms per row), so
  the higher the fall, the longer it wails.  On hitting the bottom it's cut off
  with SoundSlideStop.
  The human ear perceives pitch logarithmically, so frequency is lowered
  exponentially - that way it slides evenly from start to end.  The timer is
  only reprogrammed when the change exceeds 1/50, so it's heard as a continuous
  sound without needlessly rewriting the PIT thousands of times (109 times per
  second).  Like the melodies and AdLib tunes, it doesn't stop the game.


[Fanfare on clearing a stage - Korean edition only]
  BB02.VGM (3.6 s, no loop).  Structured as a rising fanfare -> ta-da-dum -> a
  long held tonic chord, using four voices: lead, harmony, bass, drums.
  StageClear plays it with VgmPlay; without AdLib the PC speaker plays
  do-mi-sol-do as before.  After showing the "Next food is" picture, it waits
  until the fanfare ends (max 3.5 s) before moving to the next stage, so the
  sound isn't cut off.
  When the next stage starts, RestartStage plays the game tune (BB01) again.


[Ending tune when all cleared - Korean edition only]
  On the congratulations screen for clearing all 20 stages (AllClearScreen),
  BB04.VGM plays (15.5 s, no loop, 132 BPM, 985 register writes).
  It plays the title screen's beep melody (do mi sol mi do | la sol la ti do)
  once as is, once more an octave higher, then goes through a rising bridge and
  resolves on the tonic chord.
  Six voices - lead / harmony a third below / arpeggio / sustained chord pad /
  bass / bells - with rhythm-mode drums on top; the final bar drops the drums
  and hits big with cymbal and toms.
  It waits until the tune ends (max 20 s), but any key skips ahead.
  Without AdLib it plays the PC speaker fanfare three times and rests 1 s as
  before.

  The Python scripts that compose the tunes are in tools/ (mkvgm*.py).  The OPL2
  instrument values were extracted from the original BB01.VGM, and after
  generation pyopl was used to render WAV and measure loudness per second to
  confirm "it really makes sound".


[Game over tune newly composed - Korean edition only]
  BB03.VGM was newly composed to suit this game (10.5 s, 100 BPM, no loop,
  216 register writes).  A minor-key melody that cries out once on a high A,
  sinks down by semitones, and comes to a long rest on a low A
  (Am - E - F - Am).
  Uses lead / a doubled voice an octave below / three sustained chord channels /
  bass, with no drums - a feeling of finality seemed right.
  When N is pressed at Continue (or lives run out), GameOverScreen plays this tune.


[High score screen tune - Korean edition only]
  BB06.VGM (17.1 s, 112 BPM, loops forever, 706 register writes).
  A bright, relaxed melody cycling do-la-fa-sol / do-mi-fasol-do, with lead /
  harmony a third below / arpeggio / chords / bass plus light drums.
  The loop start in the VGM header (0x1C) is placed right after the instrument
  setup, so after one pass it continues with just the melody without rewriting
  the instruments.
      EnterName      for a new record, starts playing from when the name is entered
      RankingScreen  if already playing it's left alone, otherwise it starts here
                     a key press cuts it with VgmStop (the title tune comes on shortly)
  On both screens the original blocked with ReadKey, but then vgm_poll doesn't
  run while waiting for a key and the tune stops.  Changed to
  KeyPressed + FrameSync.


[Tunes bundled into a single SOUND.DAT - Korean edition only]
  With seven tunes, BB00.VGM ~ BB06.VGM lined up one after another in the
  distribution folder.
  A VGM is just a sequence of "at sample N, write this value to that register",
  and the player loads the whole file into memory and runs from there, so simply
  prefixing a table of contents and concatenating them into one blob works as
  is.  No compression - 27KB in total, so there's no reason to shrink it, and it's
  easy to swap out one tune and rebundle.

      0..7    "BBSND10"             signature (last byte is 0)
      8..9    tune count            2 bytes, low byte first
      10..    20 bytes per tune     name 12 / start offset 4 / length 4
      after   VGM data              the untouched originals

  tp.c
      snd_toc_load()          reads the table of contents once, the first time only
      snd_load(name, &len)    seeks to that entry and reads the whole tune
                              (also checks that the first four bytes are "Vgm ")
  VgmPlay calls snd_load(name) instead of fopen(name).  Names are the same as
  before, like "BB01.VGM", so the calling code didn't change at all.
  Case is ignored (to be safe, since the names come from DOS).

  Bundling is done by tools/mksnd.py.
      python mksnd.py [folder with tunes] [output file]
  When you compose a new tune, put BB0n.VGM in that folder and run this once.
  The game no longer looks for individual VGM files - only SOUND.DAT is needed.


[Two S (sound off) fixes - Korean edition only]
  1) The tune didn't come back when sound was turned on again.
     SetSoundOn(0) drops the tune with VgmStop, but on turning it back on nobody
     restarted it, so it stayed silent until the next stage (RestartStage).
     SoundToggle now restarts the game tune (BB01) immediately when turning on.
  2) The "Sound on / Sound off" notice box stayed on screen.
     Drawing in tp.c defaults to "draw to both the back buffer and the background
     page" (GfxStatic(1)), and each frame only the spots sprites passed over are
     restored.  So the notice box got drawn into the background too and nothing
     erased it.
     Now it's drawn with GfxStatic(0) leaving the background untouched, and after
     700ms the spot is restored from the background with GfxRestoreRect.
     The pause (P) box had the same disease and was fixed along with it.  The
     ReadKey blocking while paused was also changed to KeyPressed + FrameSync -
     previously the AdLib kept holding the last chord during the pause.
  Verified in the test layer by dumping the screen to PPM and counting pixels in
  the box area (120,98)-(200,118) - 322 pixels remained before the fix, 0 after.


[Title tune - the original beep melody as is, performed on AdLib - Korean edition only]
  For a while a 15.4-second new arrangement in six voices was used, but it lost
  the charm of the original beep melody and dragged out the title screen.  Now
  the original TitleScreen's melody[11] is played as is, without changing a
  single note or duration.
      do(400) mi(400) sol(200) mi(200) do(400)
      la(200) sol(200) la(200) ti(200) do(400) do(200)        unit ms
  Even the 30ms rest between notes matches the original - each time the note
  changes, the original swaps the character row below between pictures 10 <-> 14
  and rests 30ms, and the tune has to match that beat for the characters to look
  like they're dancing to the melody.

  On top of that melody, what the AdLib can do was layered to make it a
  "performance" (six channels).
      lead         carrier with a little feedback - resembles the beep but less harsh
      octave down  the same melody an octave below, quietly - for thickness
      three chord  a triad changing six times, do / sol / do / fa / sol / do,
                   held long as a very low pad
      bass         the root on each chord change
      drums        hi-hat on each note change, bass drum at the start of
                   phrases, snare at two spots in the middle, cymbal and tom on
                   the final do
  The last note isn't cut; it leaves a 0.9 s tail.  4.3 s in total, 287 register
  writes.
  No loop - the title screen has to move on to demo play after 12 s, but if the
  tune looped, VgmBusy would stay true and it would never move on.
  Without AdLib the PC speaker plays the same melody as before.


[Different floor colors per level + diagonal light streaks - Korean edition only]
  The original floors are all one cyan, giving no sense of thickness or levels.
  With 256 colors, a color band (gradient) was made and a floor cell (top 8
  lines) is painted with that band.
      plat_rgb[18]   almost-white sky -> original cyan (21,63,63) -> deep cyan
      plat_pal[18]   palette slots for those colors (4..15 and 250..255 - free slots)
  The colors themselves are the same cyan family as before, so the screen's
  overall impression is kept and only thickness is gained.
      - each line goes two steps darker (as if the top surface catches the light)
      - left/top edges one step brighter, right/bottom one step darker
        (the same "light from the top-left" rule as sprite shading)
      - each level starts one step further down the band (plat_off), so upper
        levels are bright and lower levels heavy.  Floors are on rows 3 / 6 / 9
        and the bottom floor.

  On top of that, diagonal light streaks like reflections on glass were added.
      sh = (x + y + ph * 16) & 31
  The horizontal position on screen is col*16 + x, but only the remainder mod 32
  is used, so only the parity of the cell number (ph) is needed.  So even when
  cells are joined side by side the streaks don't break, flowing long and slanted
  once every 32 pixels.  One wide streak (three steps brighter) and one thin
  streak (two steps) form a pair.

  MakePlatFrames builds floor pictures 2~5 as [level 4] x [parity 2] = eight sets,
  and DrawStage picks by row and cell number.  The original pictures are not touched.


[Names are typed on the keyboard - Korean edition only]
  A new record takes a three-letter name; previously you had to cycle letters
  one at a time A -> B -> C ... with the up/down arrows, so even one letter took
  a long time.  Now you just type.
      A~Z 0~9 space . -   entered as typed, moving to the next position
                          (lowercase is converted to uppercase)
      Backspace           erases one letter and goes back to that position
      Left/right arrows   move the position to edit (Del just clears that position)
      Enter / Esc         done
  After typing all three letters the position goes to the end, so Backspace
  erases the last letter.  Typing more after that doesn't overwrite.
  Whether a character is allowed is filtered by the existing HI_SET, so no stray
  characters end up in the high score file.

  [Fix] The hint text "arrows for letters, space to finish" was wider than the
  box and stuck out on both sides (one Hangul character is 12 pixels, so 168
  pixels, while the inside of the box is 160 pixels).
  The box was widened to (48,70)-(272,162) and the hint split into two lines.
      New record !
      [ K ][ I ][ M ]               each letter has a slot and an underline,
      Type your name, press Enter   only the current slot's underline is bright
      Backspace = erase one letter
      (shown in Korean on screen)
  Verified in the test layer by dumping the screen as an image that 0 pixels
  fall outside the box, and keyboard typing was tested in six cases.


[Title screen redesigned - Korean edition only]
  Eight dense lines of text and a row of ten raccoons made it cluttered.
  It was split into layers with space in between.
      Title       "Bong Bong" (in Korean) at triple size (OutTextScaled), in the
                  raccoon's color, with one layer of dark shadow offset by one
                  pixel underneath
      Raccoons    instead of a row of ten, just two on either side of the title,
                  doubled in size (PutImage2x - empty pixels are also covered
                  with black to erase the previous pose); they dance between
                  poses 10 <-> 14 on each note change
      Rules       thin lines at y 80 and y 144 - separating title / controls /
                  credits
      Controls    two columns, keys right-aligned and meanings left-aligned,
                  keys in white and meanings in cyan (six lines -> three)
      Credits     two small, dim lines at the very bottom
      Prompt      "Press any key !" blinks every 0.45 s
  OutTextScaled, which draws text enlarged by an integer factor, was newly added
  to tp.c - it draws the same font with each pixel scaled sc times and follows
  the horizontal/vertical justification as is.
  Verified in the test layer by dumping the screen as an image that 0 pixels fall
  outside the border, and that pressing D on the title enters the full demo.


[Continue screen tune - Korean edition only]
  BB07.VGM (10.3 s, 140 BPM, loops forever, 415 register writes).
  It's a countdown-to-ten screen, so an anxious melody sits on top of a beat that
  ticks like a clock.
      bars 1~2  a short motif descending in C minor (sol fa mi-flat re mi-flat do)
      bars 3~4  that motif repeated a minor third higher
      bars 5~6  climbing by semitones and stopping on the dominant chord (sol) -
                an unresolved feeling
  The bass throbs in eighth notes, from bar 5 the hi-hat gets denser, and the
  last bar drives in with toms.  The countdown is 10 s, so the tune length was
  matched to it.
  It starts at the entry of ContinueScreen and is cut with VgmStop when Y/N is
  pressed or time runs out.  On continuing, RestartStage plays its tune; on
  quitting, GameOverScreen plays its own.
