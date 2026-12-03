/* ============================================================================
 *  gamelib.c  -  game unit (original segment 08E2)
 * ----------------------------------------------------------------------------
 *  Status bar, moving between rooms, thrown dagger, room redraw, picking up items, entering the exit,
 *  big text.  Mummies are in mummy.c, interrupt handlers in system.c.
 * ========================================================================== */
#include <stdio.h>
#include <string.h>

#include "kv.h"

/* ---------------------------------------------------------------------------
 *  originally 08E2:0118  (contains nested procedure 08E2:00CD - zero padding)
 *  Status bar numbers: 1 stage (2 digits), 2 score (8 digits, also updates the high score), 3 lives.
 *  Digit image = SPR(0x8B + digit).  While writing the score, scratch is used as the for variable.
 * ------------------------------------------------------------------------- */
void draw_status_number(int which)
{
    char num[16];
    int len;

    switch (which) {
    case 1:
        graph_put_image(0x78, 0xC1, SPR(stage / 10 + 0x8B), PUT_COPY);
        graph_put_image(0x8C, 0xC1, SPR(stage % 10 + 0x8B), PUT_COPY);
        break;

    case 2:
        sprintf(num, "%ld", (long)score);
        len = (int)strlen(num);
        text_buf[0] = 0;
        if (8 - len > 0)                        /* Copy('0000000', 1, 8 - Length(s)) + s */
            sprintf(text_buf, "%.*s", 8 - len > 7 ? 7 : 8 - len, "0000000");
        strcat(text_buf, num);
        if (score > hi_score)
            hi_score = score;
        FOR_TO(scratch, 1, 8)
            graph_put_image(scratch * 20 + 300, 0xC1, SPR((uint8_t)text_buf[scratch - 1] + 0x5B), PUT_COPY);
        break;

    case 3:
        graph_put_image(0x258, 0xC1, SPR(lives / 10 + 0x8B), PUT_COPY);
        graph_put_image(0x26C, 0xC1, SPR(lives % 10 + 0x8B), PUT_COPY);
        break;
    }
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:029B
 *  When anything (player, dagger, stone, mummy) crosses a screen edge, find the room
 *  adjacent on that side in the 3x3 room layout (wrapping around the row/column if none),
 *  and move the coordinate to the opposite edge.  Layout cell k (1..9): row = (k-1)/3, column = (k-1)%3.
 * ------------------------------------------------------------------------- */
void move_to_next_room(uint8_t *room, int16_t *x, int16_t *y)
{
    static uint8_t cell;        /* originally [bp-1].  If not found in the layout, the garbage value is used as is */
    uint8_t line[7];            /* [1..6] = the three rooms of the same row (or column), twice */
    uint8_t k;

    FOR_TO(k, 1, 9)
        if (room_grid[k] == *room)
            cell = k;

    if (*x < 0x14) {                            /* left off the left edge */
        FOR_TO(k, 1, 3) {
            uint8_t g = (uint8_t)(((cell - 1) / 3) * 3 + k);
            line[k] = room_grid[g];
            line[k + 3] = room_grid[g];
        }
        *x = 0x26C;
        FOR_DOWNTO(k, (uint8_t)((cell - 1) % 3 + 3), 1)
            if (line[k] >= 1 && line[k] <= 9) {
                cell = (uint8_t)(((cell - 1) / 3) * 3 + (k - 1) % 3 + 1);
                goto found;
            }
    }
    if (*x > 0x26C) {                           /* left off the right edge */
        FOR_TO(k, 1, 3) {
            uint8_t g = (uint8_t)(((cell - 1) / 3) * 3 + k);
            line[k] = room_grid[g];
            line[k + 3] = room_grid[g];
        }
        *x = 0x14;
        FOR_TO(k, (uint8_t)((cell - 1) % 3 + 2), 6)
            if (line[k] >= 1 && line[k] <= 9) {
                cell = (uint8_t)(((cell - 1) / 3) * 3 + (k - 1) % 3 + 1);
                goto found;
            }
    }
    if (*y < 0x0A) {                            /* left off the top */
        FOR_TO(k, 1, 3) {
            uint8_t g = (uint8_t)((k - 1) * 3 + (cell - 1) % 3 + 1);
            line[k] = room_grid[g];
            line[k + 3] = room_grid[g];
        }
        *y = 0xB4;
        FOR_DOWNTO(k, (uint8_t)((cell - 1) / 3 + 3), 1)
            if (line[k] >= 1 && line[k] <= 9) {
                cell = (uint8_t)((cell - 1) % 3 + ((k - 1) % 3) * 3 + 1);
                goto found;
            }
    }
    if (*y > 0xB4) {                            /* left off the bottom */
        FOR_TO(k, 1, 3) {
            uint8_t g = (uint8_t)((k - 1) * 3 + (cell - 1) % 3 + 1);
            line[k] = room_grid[g];
            line[k + 3] = room_grid[g];
        }
        *y = 0x0A;
        FOR_TO(k, (uint8_t)((cell - 1) / 3 + 2), 6)
            if (line[k] >= 1 && line[k] <= 9) {
                cell = (uint8_t)((cell - 1) % 3 + ((k - 1) % 3) * 3 + 1);
                goto found;
            }
    }
found:
    *room = room_grid[cell];
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:06C3   one step of the thrown dagger
 *  Stops horizontally when it hits a wall, and falls after being stopped for more than 20 frames.
 *  An empty-handed player touching it picks it up again.  After hitting a mummy (dagger_hit) it
 *  screams, awards points and bounces up.  When it reaches the floor it leaves a dagger in that cell.
 * ------------------------------------------------------------------------- */
static int16_t abs16(int16_t v)
{
    return v < 0 ? (int16_t)-v : v;
}

#define DAGGER_CELL(col, row)   MAP(dagger_room, col, row)

void move_dagger(void)
{
    uint8_t c;

    if (IN(DAGGER_CELL((dagger_x + 16 - dagger_dx * 21) / 32, (dagger_y - 2) / 8),
           42, 43, 46, 47, 50, 53, 54, 175, 222))
        dagger_dx = 0;
    if (dagger_dx == 0) {
        dagger_stopped++;
        if (dagger_stopped > 20)
            dagger_dy = 1;
    }

    if (cur_room == dagger_room) {
        graph_put_image(dagger_x, dagger_y, SPR(dagger_spin % 8 + 0x39), PUT_XOR);
        if (abs16(dagger_x + 16 - player_x) < 6 && abs16(dagger_y + 2 - player_y) < 8 &&
            held_item == HOLD_NOTHING) {
            dagger_flying = 0;
            dagger_hit = 0;
            held_item = HOLD_DAGGER;
            dagger_dy = 0;
            dagger_hit_step = 0;
            dagger_stopped = 0;
            return;
        }
    }

    dagger_spin++;
    if (IN(DAGGER_CELL((dagger_x + 16) / 32, (dagger_y - 2) / 8), 42, 43, 46, 47, 50, 53, 54, 175, 222))
        dagger_dy = 1;
    dagger_x -= dagger_dx * 4;
    dagger_y += dagger_dy;
    if (dagger_hit)
        dagger_x += dagger_dx * 3;

    if (dagger_x < -1 || dagger_y > 0xB4)
        move_to_next_room(&dagger_room, &dagger_x, &dagger_y);
    if (dagger_x > 0x270) {
        dagger_x = 0x281;
        move_to_next_room(&dagger_room, &dagger_x, &dagger_y);
        dagger_x = 1;
    }

    if (cur_room == dagger_room)
        graph_put_image(dagger_x, dagger_y, SPR(dagger_spin % 8 + 0x39), PUT_XOR);
    if (cur_room == dagger_room)
        crt_sound((uint16_t)((dagger_spin % 8) * 100 + 5000));

    if (dagger_hit) {
        dagger_hit_step++;
        switch (dagger_hit_step) {
        case 2:                                 /* scream - briefly re-enable interrupts */
            hook_keyboard(0);
            hook_timer(0);
            pcm_play(pcm_scream, PCM_SCREAM_SIZE, 0);
            hook_keyboard(1);
            hook_timer(1);
            if (player_caught) {
                hook_keyboard(0);
                hook_timer(0);
            }
            break;
        case 3:
            score += 100;
            draw_status_number(3);              /* redraws lives, not the score (as in the original) */
            break;
        case 4:  dagger_dx = -dagger_dx;  break;
        case 5:  dagger_dy = -1;          break;
        case 15: dagger_dy = 0;           break;
        case 20: dagger_dy = 1;           break;
        case 27: dagger_dx = 0;           break;
        case 28:
            dagger_hit_step = 0;
            dagger_hit = 0;
            break;
        }
    }

    /* 0A48: fell to the floor */
    if (IN(DAGGER_CELL((dagger_x + 16) / 32, (dagger_y + 8) / 8),
           42, 43, 46, 47, 50, 51, 52, 53, 54, 101, 102, 111, 151, 152, 161, 175, 201, 202, 222, 251, 252) &&
        dagger_dx == 0 && dagger_dy == 1) {
        int16_t col = (dagger_x + 16) / 32;
        int16_t row = dagger_y / 8;

        if (cur_room == dagger_room)
            graph_put_image(dagger_x, dagger_y, SPR(dagger_spin % 8 + 0x39), PUT_XOR);
        dagger_flying = 0;
        if (dagger_hit_step > 0) {
            dagger_hit = 0;
            dagger_hit_step = 0;
        }

        if (IN(DAGGER_CELL(col, row), 51, 52, 56, 101, 102, 106, 111, 151, 152, 156, 161, 201, 202))
            DAGGER_CELL(col, row) += 50;        /* one more dagger */
        else
            DAGGER_CELL(col, row) = T_DAGGER;
        crt_sound(30);
        crt_delay(20);

        if (cur_room == dagger_room) {
            c = DAGGER_CELL(col, row);
            if (IN(c, 56, 106, 156, 206))
                graph_put_image((col << 5) + c / 50 - 1, row << 3, SPR(T_DAGGER), PUT_XOR);
            else if (IN(c, 161, 211))
                graph_put_image((col << 5) + c / 50 - 3, row << 3, SPR(T_DAGGER), PUT_XOR);
            else
                graph_put_image((col << 5) + c / 50 - 2, row << 3, SPR(T_DAGGER), PUT_XOR);
        }
    }

    if (cur_room != dagger_room)
        crt_delay(2);
    flush_key();
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:28F1
 *  If the player crossed an edge, move to the neighboring room and redraw the whole screen.
 *  Cell values 100 and up: stepped-on ladder (111 family), cell with stacked daggers (+50*n), bridge.
 * ------------------------------------------------------------------------- */
void check_room_change(void)
{
    uint8_t before = cur_room, n;

    move_to_next_room(&cur_room, &player_x, &player_y);
    if (cur_room == before)
        return;

    graph_clear_device();
    strcpy(text_buf, "stage     score           rest");
    n = (uint8_t)strlen(text_buf);
    FOR_TO(loop_i, 1, n)
        if (text_buf[loop_i - 1] != ' ')
            graph_put_image(loop_i * 20 - 20, 0xC1, SPR((uint8_t)text_buf[loop_i - 1] + 0x34), PUT_COPY);
    draw_status_number(1);
    draw_status_number(2);
    draw_status_number(3);

    FOR_TO(loop_i, 0, ROOM_COLS - 1)
        FOR_TO(loop_j, 0, ROOM_ROWS - 1) {
            int16_t x = loop_i << 5, y = loop_j << 3;

            loop_k = ROOM_CELL(loop_i, loop_j);
            flush_key();
            if (loop_k < T_EMPTY) {
                graph_put_image(x, y, SPR(loop_k), PUT_XOR);
                continue;
            }
            switch (loop_k) {
            case 111:
                graph_put_image(x, y, SPR(T_LADDER), PUT_XOR);
                break;
            case 161:
                graph_put_image(x, y, SPR(T_LADDER), PUT_XOR);
                graph_put_image(x, y, SPR(T_DAGGER), PUT_XOR);
                break;
            case 211:
                graph_put_image(x, y, SPR(T_LADDER), PUT_XOR);
                graph_put_image(x, y, SPR(T_DAGGER), PUT_XOR);
                graph_put_image(x + 1, y, SPR(T_DAGGER), PUT_XOR);
                break;
            case 101: case 102: case 151: case 152:
            case 201: case 202: case 251: case 252:
                graph_put_image(x, y, SPR(loop_k % 50 + 50), PUT_XOR);
                n = (uint8_t)(loop_k / 50);
                FOR_TO(scratch, 2, n)
                    graph_put_image(x + scratch - 2, y, SPR(T_DAGGER), PUT_XOR);
                break;
            case 106: case 156: case 206:
                n = (uint8_t)(loop_k / 50);
                FOR_TO(scratch, 1, n)
                    graph_put_image(x + scratch - 1, y, SPR(T_DAGGER), PUT_XOR);
                break;
            case T_BRIDGE: case T_BRIDGE_USED:
                graph_put_image(x, y, SPR(SPR_BRIDGE), PUT_XOR);
                break;
            }
        }

    if (dagger_flying && cur_room == dagger_room)
        graph_put_image(dagger_x, dagger_y, SPR(dagger_spin % 8 + 0x39), PUT_XOR);

    FOR_TO(loop_i, 1, 3) {
        struct mummy *m = &mummies[loop_i];

        if (m->active && m->room == cur_room) {
            if (m->timer > 0x2711 && m->timer < 0x2727)
                graph_put_image(m->x - 16, m->y - 8, SPR(0x52), PUT_XOR);
            if (m->timer > 0x41 && m->timer < 0x2711)
                graph_put_image(m->x - 16, m->y - 8, SPR(m->sprite), PUT_XOR);
        }
    }
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:2DEB (nested procedure inside 08E2:34E0)
 *  Pick up the item in cell (col, row).
 *      three pickaxes - only when empty-handed
 *      soul stone     - 200 points.  If it is the last one, flash by inverting the screen 20 times
 *      dagger         - only when empty-handed, one of the stack
 *  Daggers and mummies keep moving between the sounds.
 * ------------------------------------------------------------------------- */
static void chime(uint8_t from, uint8_t to, int mul, int ms)
{
    FOR_TO(loop_k, from, to) {
        crt_sound((uint16_t)(loop_k * mul));
        crt_delay(ms);
        crt_nosound();
    }
}

static void pick_up_item(uint8_t col, uint8_t row)
{
    static uint8_t saved[0x3EE5], inverted[0x3EE5];     /* originally locals of 34E0 (32KB stack) */
    uint8_t c;
    int16_t i;

    if (dagger_flying)
        move_dagger();

    c = ROOM_CELL(col, row);
    switch (c) {
    case T_PICK_DOWN: case T_PICK_SIDE: case T_PICK_SHORT:
        if (held_item != HOLD_NOTHING)
            break;
        graph_put_image(col << 5, row << 3, SPR(ROOM_CELL(col, row)), PUT_XOR);
        if (dagger_flying)
            move_dagger();
        chime(20, 25, 50, 10);
        if (dagger_flying)
            move_dagger();
        chime(20, 30, 50, 10);
        if (dagger_flying)
            move_dagger();
        switch (ROOM_CELL(col, row)) {
        case T_PICK_DOWN:  held_item = HOLD_PICK_DOWN;  break;
        case T_PICK_SIDE:  held_item = HOLD_PICK_SIDE;  break;
        case T_PICK_SHORT: held_item = HOLD_PICK_SHORT; break;
        }
        ROOM_CELL(col, row) = T_EMPTY;
        break;

    case T_SOUL_STONE:
        graph_put_image(col << 5, row << 3, SPR(T_SOUL_STONE), PUT_XOR);
        stones_left--;
        score += 200;
        draw_status_number(2);
        draw_status_number(3);
        if (dagger_flying)
            move_dagger();
        chime(40, 45, 50, 7);
        if (dagger_flying)
            move_dagger();
        chime(40, 45, 60, 7);
        if (dagger_flying)
            move_dagger();
        chime(40, 50, 50, 7);
        if (dagger_flying)
            move_dagger();
        ROOM_CELL(col, row) = T_EMPTY;

        if (stones_left == 0) {
            graph_to_cga(saved, 0x3EE4);
            for (i = 0; i <= 0x3EE4; i++)
                inverted[i] = (uint8_t)~saved[i];
            for (i = 1; i <= 20; i++) {
#ifdef KVVGA
                graph_flash(i & 1);             /* 256-color inverts the palette */
                (void)inverted;
#else
                if (i & 1)
                    graph_from_cga(inverted, 0x3EE4);
                else
                    graph_from_cga(saved, 0x3EE4);
#endif
                crt_sound((uint16_t)(i * 30 + 100));
                crt_delay(5);
                crt_sound(50);
                crt_delay(3);
            }
        }
        break;

    case T_DAGGER:
    case 101: case 102: case 106: case 151: case 152: case 156:
    case 161: case 201: case 202: case 206: case 211: case 251: case 252:
        if (held_item != HOLD_NOTHING)
            break;
        if (c == 161 || c == 211)
            graph_put_image((col << 5) + ROOM_CELL(col, row) / 50 - 3, row << 3, SPR(T_DAGGER), PUT_XOR);
        else if (c == T_DAGGER || c == 106 || c == 156 || c == 206)
            graph_put_image((col << 5) + ROOM_CELL(col, row) / 50 - 1, row << 3, SPR(T_DAGGER), PUT_XOR);
        else
            graph_put_image((col << 5) + ROOM_CELL(col, row) / 50 - 2, row << 3, SPR(T_DAGGER), PUT_XOR);
        held_item = HOLD_DAGGER;
        if (dagger_flying)
            move_dagger();
        chime(20, 25, 50, 10);
        if (dagger_flying)
            move_dagger();
        chime(20, 30, 50, 10);
        if (ROOM_CELL(col, row) == T_DAGGER)
            ROOM_CELL(col, row) = T_EMPTY;
        else
            ROOM_CELL(col, row) -= 50;
        break;
    }

    move_mummies();
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:34E0   is there something to pick up in the cell at the player's upper or lower body
 * ------------------------------------------------------------------------- */
static int pickable(uint8_t c)          /* originally set CS:34C0 */
{
    return IN(c, 30, 33, 34, 35, 56, 101, 102, 106, 151, 152, 156, 161, 201, 202, 206, 211, 251, 252);
}

void check_pickup(void)
{
    uint8_t col = (uint8_t)(player_x / 32);
    uint8_t row = (uint8_t)((player_y - 6) / 8);

    if (pickable(ROOM_CELL(col, row)))
        pick_up_item(col, row);
    row = (uint8_t)((player_y + 6) / 8);
    if (pickable(ROOM_CELL(col, row)))
        pick_up_item(col, row);
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:3587, 08E2:3630 (nested procedures inside 36D9)  ba- ba ba ba ba
 * ------------------------------------------------------------------------- */
static void fanfare(uint16_t first, uint16_t rest)
{
    crt_sound(first); crt_delay(180); crt_nosound(); crt_delay(80);
    crt_sound(rest);  crt_delay(40);  crt_nosound(); crt_delay(100);
    crt_sound(rest);  crt_delay(40);  crt_nosound(); crt_delay(100);
    crt_sound(rest);  crt_delay(40);  crt_nosound(); crt_delay(200);
    crt_sound(rest);  crt_delay(40);  crt_nosound(); crt_delay(200);
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:36D9   the exit door opens, the player enters, then the screen is cleared (stage clear)
 * ------------------------------------------------------------------------- */
void enter_exit(void)
{
    hook_keyboard(0);
    hook_timer(0);
    crt_nosound();
    music_play(SONG_CLEAR);                     /* (KVVGA) */
    fanfare(50, 50);

    graph_put_image(player_x - 16, player_y - 8, SPR(player_sprite), PUT_XOR);
    graph_put_image(player_x - 17, player_y - 8, SPR(97), PUT_COPY);
    fanfare(53, 54);

    graph_put_image(exit_x - 32, exit_y - 24, SPR(89), PUT_COPY);   /* door half open */
    graph_put_image(exit_x,      exit_y - 24, SPR(90), PUT_COPY);
    graph_put_image(exit_x - 32, exit_y - 8,  SPR(91), PUT_COPY);
    graph_put_image(exit_x,      exit_y - 8,  SPR(92), PUT_COPY);
    graph_put_image(player_x - 17, player_y - 8, SPR(97), PUT_COPY);
    fanfare(50, 50);

    graph_put_image(exit_x - 32, exit_y - 24, SPR(93), PUT_COPY);   /* door fully open */
    graph_put_image(exit_x,      exit_y - 24, SPR(94), PUT_COPY);
    graph_put_image(exit_x - 32, exit_y - 8,  SPR(95), PUT_COPY);
    graph_put_image(exit_x,      exit_y - 8,  SPR(96), PUT_COPY);
    graph_put_image(player_x - 17, player_y - 8, SPR(97), PUT_XOR);
    fanfare(53, 54);

    crt_sound(50);
    crt_delay(40);
    crt_delay(500);
    crt_nosound();

    FOR_TO(loop_i, 1, 5) {                      /* walk into the door */
        crt_delay(500);
        graph_put_image(player_x - 17, player_y - 8, SPR(loop_i + 0x60), PUT_XOR);
        graph_put_image(player_x - 17, player_y - 8, SPR(loop_i + 0x61), PUT_XOR);
    }
    graph_put_image(player_x - 17, player_y - 8, SPR(102), PUT_XOR);
    crt_delay(1000);

    loop_j = 0;
    FOR_TO(loop_i, 1, 32)
        SPR(SPR_BLANK_CELL)[3 + loop_i] = 0;
    FOR_TO(loop_i, 0, 11)                       /* top to bottom and bottom to top at the same time */
        FOR_TO(loop_j, 0, 19) {
            graph_put_image(loop_j << 5, loop_i << 3, SPR(SPR_BLANK_CELL), PUT_COPY);
            crt_delay(5);
            graph_put_image((19 - loop_j) << 5, (23 - loop_i) << 3, SPR(SPR_BLANK_CELL), PUT_COPY);
        }
}

/* ---------------------------------------------------------------------------
 *  originally 08E2:39BC   big text (19x7 font, drawn with OR)
 *  x = (col + i - 1) * 20,  y = row * 10  (if row is 20, y = 192)
 *  A character missing from the font reuses the image of the preceding character (because loop_j is left over).
 * ------------------------------------------------------------------------- */
void draw_text(int col, int row, const char *s)
{
    uint8_t len = (uint8_t)strlen(s);

    FOR_TO(loop_i, 1, len) {
        uint8_t c = (uint8_t)s[loop_i - 1];

        if (c >= '0' && c <= '9')
            loop_j = (uint8_t)(c - '0' + 1);
        else if (c >= 'a' && c <= 'z')
            loop_j = (uint8_t)(c - 'a' + 11);
        else if (c >= 'A' && c <= 'Z')
            loop_j = (uint8_t)(c - 'A' + 11);

        if (c != ' ') {
            if (row == 20)
                graph_put_image((loop_i + col - 1) * 20, 0xC0, SPR(loop_j + SPR_FONT), PUT_OR);
            else
                graph_put_image((loop_i + col - 1) * 20, row * 10, SPR(loop_j + SPR_FONT), PUT_OR);
        }
    }
}
