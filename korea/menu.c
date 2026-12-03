/* ============================================================================
 *  menu.c  -  title screen menu  (original KOR-TIT.C)
 * ========================================================================== */
#include <stdlib.h>
#include <string.h>

#include "korea.h"

#define MENU_X        2         /* arrow position */
#define MENU_Y0       17        /* first item row, 2 rows per item */
#define GLYPH_ARROW   0xFD      /* 0xFD..0xFF animated arrow */

/* ---------------------------------------------------------------------------
 *  (newly added) 256-color version: the logo ("KOREAN" / "TETRIS") with a different color per letter.
 *  The logo is drawn with 'e' bricks.  For each group of rows containing 'e', letters are split
 *  at columns with no 'e' at all and redrawn with rainbow-colored bricks.
 * ------------------------------------------------------------------------- */
#define LOGO_BRICK   'e'

static void color_logo(void)
{
    int row, top, bottom, col, used, prev_used, letter = 0;

    for (row = 0; row < 25; row++) {
        if (!strchr(menu_screen[row], LOGO_BRICK))
            continue;
        top = row;                                  /* one group = consecutive rows containing 'e' */
        while (row + 1 < 25 && strchr(menu_screen[row + 1], LOGO_BRICK))
            row++;
        bottom = row;

        prev_used = 0;
        for (col = 0; col < SCREEN_COLS; col++) {
            int r;
            used = 0;
            for (r = top; r <= bottom; r++)
                if (menu_screen[r][col] == LOGO_BRICK)
                    used = 1;
            if (used && !prev_used)
                letter++;                           /* a new letter has started */
            if (used)
                for (r = top; r <= bottom; r++)
                    if (menu_screen[r][col] == LOGO_BRICK)
                        put_glyph(col, r, LOGO_GLYPH + (letter - 1) % LOGO_COLORS);
            prev_used = used;
        }
    }
}

/* ---------------------------------------------------------------------------
 *  original: select_subrutine  (KOR-TIT.C:12, 023D)
 *  Menu item number (from 1) -> game state.
 *  3 "EDIT GAME START" and 4 "INPUT PASSWORD" were left unfinished, so they do nothing.
 *  KOREAVGA.EXE puts 3 "QUIT" in their place.
 * ------------------------------------------------------------------------- */
void menu_select(int item)
{
    switch (item) {
    case 1: game_state = ST_NEW_GAME; break;
    case 2: game_state = ST_EDITOR;   break;
    case 3:                                     /* (newly added) QUIT in KOREAVGA.EXE */
        if (enhanced_rules) {
            video_shutdown();
            exit(0);
        }
        break;
    }
}

/* ---------------------------------------------------------------------------
 *  original: game_title  (KOR-TIT.C:21, 0261)
 *  Draws the KOREA logo and four menu lines, then moves the arrow and waits for a choice.
 *      locals  key, ry(previous line), j/i(arrow animation), y(current line), ss(chosen item)
 * ------------------------------------------------------------------------- */
void main_menu(void)
{
    int key, prev_sel, sub_tick, frame;
    int sel, chosen;
    int items = enhanced_rules ? 3 : 4;         /* number of menu lines (3 up to QUIT in KOREAVGA.EXE) */
    int r;

    sel = 0;
    cur_x = cur_y = 0;
    sub_tick = frame = 0;
    sound_off();
    music_play(SONG_TITLE);                 /* (newly added) */
    for (r = 0; r < 25; r++)
        print_text(menu_screen[r]);
    if (video_has_color())
        color_logo();

    flush_keys();
    for (;;) {
        key = poll_key();
        chosen = 0;
        prev_sel = sel;
        switch (key) {
        case SC_1:      sel = 0;               break;
        case SC_2:      sel = 1;               break;
        case SC_UP:     sel = (sel + items - 1) % items; break;
        case SC_DOWN:   sel = (sel + 1) % items;         break;
        case SC_ENTER:
        case SC_SPACE:  chosen = sel + 1;      break;
        case SC_ESC:    video_shutdown(); exit(1);
        }

        sub_tick = (sub_tick + 1) % 3;          /* one arrow frame every 3 ticks */
        if (sub_tick == 0)
            frame = (frame + 1) % 3;
        wait_tick();
        put_glyph(MENU_X, sel * 2 + MENU_Y0, GLYPH_ARROW + frame);
        if (prev_sel != sel)
            put_glyph(MENU_X, prev_sel * 2 + MENU_Y0, ' ');

        if (chosen) {
            menu_select(chosen);
            wait_ticks(3);
            return;
        }
    }
}
