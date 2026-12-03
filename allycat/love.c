/* ============================================================================
 *  love.c  -  Room 7: the love room
 * ----------------------------------------------------------------------------
 *  Original code 2E60..314E (floors and gifts), 4C10..5051 (other cats), 6100..62EA (arrows).
 *
 *  A 7-floor room.  Reaching the female cat (the 7th cat) on the top floor clears the level.
 *  Each floor has 18 cells, and the cat falls through cells with holes.  Cupid's arrows fly in,
 *  piercing or filling cells, and when one hits the cat, the cat falls.
 *  On each floor a tomcat paces back and forth and shoves the cat away.  As many gifts as rooms
 *  cleared in the alley lie on the floor; pick one up (by touching it) and drop it with the button,
 *  and a tomcat touching the gift vanishes for a while.
 * ========================================================================== */
#include "allycat.h"

/* Original: 30E3  draw a floor cell (tile 0 = solid, 2 = hole) */
static void draw_floor_tile(uint8_t tile, uint16_t x, uint8_t y)
{
    blit(screen_offset(x, y), DW(FLOOR_TILE_SPRITES + tile), 0x0802);
}

/* ---------------------------------------------------------------------------
 *  Original: 300F  draw the love room: walls, floors (bottom floor solid, the rest random), gifts
 * ------------------------------------------------------------------------- */
void draw_love_room(void)
{
    int n, i;
    uint16_t idx;
    uint8_t tile;

    draw_list(LOVE_ROOM_LIST, 0);
    floor_draw_y = 0xBF;
    floor_draw_i = 0;
    do {
        floor_draw_x = 0x20;
        do {
            tile = 0;
            if (floor_draw_y != 0xBF)
                tile = random16() & 2;
            draw_floor_tile(tile, floor_draw_x, floor_draw_y);
            idx = floor_draw_x >> 4;
            idx = (idx >= 2) ? idx - 2 : 0;
            if (idx >= 0x12)
                idx = 0x11;
            floor_hole(floor_row(floor_draw_i) + idx) = tile;
            floor_draw_x += 0x10;
        } while (floor_draw_x < 0x111);
        floor_draw_i++;
        floor_draw_y -= 0x18;
    } while (floor_draw_y >= 0x2F);

    gift_carried = 0xFFFF;
    gift_dropped = 0xFFFF;
    DW(GIFT_PRESENT) = 0;
    DW(GIFT_PRESENT + 2) = 0;
    DW(GIFT_PRESENT + 4) = 0;
    DW(GIFT_PRESENT + 6) = 0;
    n = rooms_won;
    if (n == 0) {
        n = 1;
        rooms_won = 1;
    }
    if (n > 8)
        n = 8;
    for (; n; n--) {
        i = n - 1;
        gift_present(i) = 1;
        gift_y(i) = 0xB0;
        gift_x(i) = gift_start_x(i);
        blit(screen_offset(gift_x(i), 0xB0), GIFT_SPR, 0x0F03);
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 30FA  floor to land on in the love room (1 if not a hole)
 * ------------------------------------------------------------------------- */
int love_find_support(void)
{
    uint8_t y = (uint8_t)((cat_y - 5) & 0xF8);
    uint16_t idx;
    int f;

    for (f = 6; f >= 0; f--)
        if (y == floor_y(f))
            break;
    if (f < 0)
        return 0;
    idx = (uint16_t)(cat_x + 7) >> 4;
    idx = (idx >= 2) ? idx - 2 : 0;
    if (idx >= 0x12)
        idx = 0x11;
    if (floor_hole(floor_row(f) + idx))
        return 0;
    y += 5;
    cat_y = y;
    cat_foot_y = y + 0x32;
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 2F66  pick up a gift (on touch, when not already holding one).  While holding, the background is blue
 * ------------------------------------------------------------------------- */
void love_gift_touch(void)
{
    uint16_t t = (uint16_t)sys_ticks();
    int n, g;

    if (t == gift_ticks)
        return;
    gift_ticks = t;
    if (gift_carried < 8)
        goto none;
    for (n = 8; n; n--) {
        g = n - 1;
        if (gift_present(g) == 0)
            continue;
        if (rects_overlap(gift_x(g), 0x18, gift_y(g), 0x0F, cat_x, 0x18, cat_y, 0x0E))
            goto touched;
    }
none:
    gift_dropped = 0xFFFF;
    return;

touched:
    if (g == gift_dropped)
        return;
    restore_under_cat();
    if (arrow_active)
        erase_arrow();
    gift_present(g) = 0;
    gift_carried = (uint16_t)g;
    blit(screen_offset(gift_x(g), gift_y(g)), GIFT_BG_SPR, 0x0F03);
    if (arrow_active)
        draw_arrow();
    draw_cat();
    bios_set_color(0, 1);
    start_effect(0x3E8, 0x349);
}

/* ---------------------------------------------------------------------------
 *  Original: 2E60  drop the gift being held (button).  On the nearest floor.
 * ------------------------------------------------------------------------- */
void love_gift_drop(void)
{
    int n, f, g;
    uint8_t dy;
    uint16_t x;

    if (gift_carried >= 8 || fire)
        return;
    gift_best_floor = 0xFFFF;
    gift_best_dy = 0xFF;
    for (n = 7; n; n--) {
        f = n - 1;
        dy = (uint8_t)(cat_y - floor_y(f));
        if (cat_y < floor_y(f))
            dy = ~dy;
        if (dy <= gift_best_dy) {
            gift_best_dy = dy;
            gift_best_floor = (uint16_t)f;
        }
    }
    if (gift_best_floor == 0xFFFF)
        gift_best_floor = 0;
    g = gift_carried;
    gift_y(g) = floor_y(gift_best_floor);
    gift_drop_y = gift_y(g);
    x = cat_x;
    if (x >= 0x108)
        x = 0x107;
    x &= 0x0FFC;
    gift_x(g) = x;
    gift_drop_x = x;
    for (n = 8; n; n--) {
        f = n - 1;
        if (f == gift_carried || gift_present(f) == 0)
            continue;
        if (rects_overlap(gift_x(f), 0x18, gift_y(f), 0x0F,
                          gift_drop_x, 0x18, gift_drop_y, 0x0F))
            return;                     /* cannot drop on top of another gift */
    }
    restore_under_cat();
    if (arrow_active)
        erase_arrow();
    g = gift_carried;
    gift_dropped = (uint16_t)g;
    gift_present(g) = 1;
    blit(screen_offset(gift_x(g), gift_y(g)), GIFT_SPR, 0x0F03);
    gift_carried = 0xFFFF;
    bios_set_color(0, 0);
    suitors_check_gifts();
    if (arrow_active)
        draw_arrow();
    draw_cat();
    start_effect(0x3E8, 0x4A5);
}

/* ============================================================================
 *  7 tomcats (one per floor; number 6 is the female cat on the top floor)
 *  Each is loaded into SUITOR (12 bytes), moved, and stored back.
 * ========================================================================== */

/* Original: 4FBB, 4FCD */
static void save_suitor(int n)
{
    ds_copy(DW(SUITOR_RECORDS + 2 * n), SUITOR, 12);
}

static void load_suitor(int n)
{
    ds_copy(SUITOR, DW(SUITOR_RECORDS + 2 * n), 12);
}

/* Original: 4FDF  OR draw (3 words x 12 lines, no background save) */
static void draw_suitor_sprite(uint16_t dst, uint16_t src)
{
    draw_sprite_or(dst, src, 0, 0x0C03);
}

/* Original: 5008  erase with the background color (1) */
static void clear_suitor_place(uint16_t dst)
{
    int rows;

    for (rows = 12; rows; rows--) {
        vram_fill_word(dst, 0x5555, 3);
        dst ^= 0x2000;
        if (!(dst & 0x2000))
            dst += 0x50;
    }
}

/* Original: 4F4A */
static void erase_suitor(void)
{
    if (suitor_hidden == 0)
        clear_suitor_place(suitor_scr);
}

/* Original: 4F10 */
static void draw_suitor(void)
{
    uint16_t spr = SUITOR_STAND_SPR, n;

    suitor_hidden = 0;
    if (suitor_dir != 0) {
        n = suitor_frame;
        if (suitor_stun)
            n = (uint16_t)((n & 0xFF00) | (uint8_t)((n & 2) + 0x0C));
        if (suitor_dir == 0xFF)
            n += 0x10;
        spr = DW(SUITOR_SPRITES + n);
    }
    suitor_scr = suitor_new_scr;
    ACTOR_BEGIN_KEY(0x30000u + suitor_turn);    /* enhanced build: tomcats are smoothed too */
    draw_suitor_sprite(suitor_new_scr, spr);
    ACTOR_END(99, suitor_new_scr, suitor_x, spr);
}

/* Original: 502D  did an arrow touch this cat */
static int arrow_hits_suitor(void)
{
    if (arrow_active == 0)
        return 0;
    return rects_overlap(arrow_x, 0x10, arrow_y, 0x08, suitor_x, 0x18, suitor_y, 0x0C);
}

/* ---------------------------------------------------------------------------
 *  Original: 4DD0  did it meet the cat (1 if so)
 *  If it is number 6 (the female cat), the room is cleared.  Otherwise it knocks the cat away and is dazed for a while.
 * ------------------------------------------------------------------------- */
static int suitor_meets_cat(void)
{
    if (!rects_overlap(cat_x, 0x18, cat_y, 0x0E, suitor_x, 0x18, suitor_y, 0x0C))
        return 0;
    if (suitor_turn == 6) {
        room_cleared = 1;
        restore_under_cat();
        erase_suitor();
        return 1;
    }
    restore_under_cat();
    erase_suitor();
    draw_cat();
    cat_jump_delay = 4;
    cat_vdir = 1;
    cat_vy = 4;
    cat_vy_rate = 8;
    suitor_stun = 4;
    suitor_dir = (suitor_x > cat_x) ? 1 : 0xFF;
    start_effect(0x0CE4, 0x123B);
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 4E75  did this cat touch a gift.  If so, the gift disappears and the cat
 *  vanishes for a while (the female cat comes back right away).
 * ------------------------------------------------------------------------- */
static void suitor_hits_gift(void)
{
    int n, g;
    uint16_t t;

    for (n = 8; n; n--) {
        g = n - 1;
        if (gift_present(g) == 0)
            continue;
        if (rects_overlap(gift_x(g), 0x18, gift_y(g), 0x0F, suitor_x, 0x18, suitor_y, 0x0C))
            goto hit;
    }
    return;
hit:
    if (suitor_quiet == 0) {
        restore_under_cat();
        if (arrow_active)
            erase_arrow();
    }
    erase_suitor();
    gift_present(g) = 0;
    blit(screen_offset(gift_x(g), gift_y(g)), GIFT_BG_SPR, 0x0F03);
    if (suitor_quiet == 0) {
        if (arrow_active)
            draw_arrow();
        draw_cat();
    }
    t = 0;
    if (suitor_turn != 6) {
        t = (uint16_t)sys_ticks();
        if (t == 0)
            t--;
    }
    suitor_wait = t;
}

/* Original: 4E3E  check all cats and gifts after a gift is dropped */
void suitors_check_gifts(void)
{
    uint16_t save;

    suitor_quiet = 1;
    save = suitor_turn;
    for (suitor_turn = 0; suitor_turn < 7; suitor_turn++) {
        load_suitor(suitor_turn);
        if (suitor_wait == 0) {
            suitor_hits_gift();
            save_suitor(suitor_turn);
        }
    }
    suitor_turn = save;
}

/* ---------------------------------------------------------------------------
 *  Original: 4F59  place the cats (only number 0 waits before coming out)
 * ------------------------------------------------------------------------- */
void reset_suitors(void)
{
    uint16_t t;

    for (suitor_turn = 0; suitor_turn < 7; suitor_turn++) {
        suitor_x = (random16() & 0x7F) + 0x60;
        suitor_dir = 0;
        suitor_hidden = 1;
        suitor_frame = 0;
        suitor_stun = 0;
        t = 0;
        if (suitor_turn == 0) {
            t = (uint16_t)sys_ticks();
            if (t == 0)
                t--;
        }
        suitor_wait = t;
        suitor_y = (uint8_t)(floor_y(suitor_turn) + 3);
        save_suitor(suitor_turn);
    }
    suitor_turn = 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 4C10  move the cats (every tick, splitting the 7 among ticks)
 * ------------------------------------------------------------------------- */
void move_suitors(void)
{
    uint16_t t = (uint16_t)sys_ticks(), x, lim, cx;
    int n;
    uint8_t d;

    if (t == suitor_ticks)
        return;
    n = ++suitor_turn;
    if (n == 1 || n == 4) {
        suitor_ticks = t;
    } else if (n >= 7) {
        n = 0;
        suitor_turn = 0;
        suitor_ticks = t;
    }
    load_suitor(n);
    if (arrow_hits_suitor())
        return;

    if (suitor_wait) {
        lim = suitor_wait_time(level);
        if (suitor_turn == 0)
            lim <<= 1;
        if ((uint16_t)((uint16_t)sys_ticks() - suitor_wait) < lim)
            return;
        suitor_wait = 0;
        suitor_hidden = 1;
        suitor_x = (cat_x <= 0xA0) ? 0x108 : 0x24;
        suitor_dir = 0;
    }
    if (suitor_meets_cat()) {
        save_suitor(suitor_turn);
        return;
    }

    if (suitor_stun) {
        if (--suitor_stun == 0)
            suitor_dir = (suitor_dir == 0xFF) ? 1 : 0xFF;
    } else if (suitor_y <= cat_y) {
        if (!(suitor_turn == 6 && cat_y < 0x28) &&
            (uint8_t)random16() > suitor_chase(level))
            goto move;
        d = 0;
        x = suitor_x & 0x0FF8;
        cx = cat_x & 0x0FF8;
        if (x != cx)
            d = (x < cx) ? 1 : 0xFF;
        suitor_dir = d;
        if (cat_y >= 0x28 && suitor_turn == 6)
            suitor_dir = (d == 0xFF) ? 1 : 0xFF;   /* the female cat runs away */
    }

move:
    suitor_speed = suitor_stun ? 4 : 8;
    x = suitor_x;
    if (suitor_dir < 1) {
        d = (uint8_t)random16();
        if (d <= 0x10) {
            d &= 1;
            suitor_dir = d ? d : 0xFF;
        }
        goto place;
    }
    if (suitor_dir == 1) {
        x += suitor_speed;
        if (x >= 0x10B) {
            x = 0x10A;
            suitor_dir = 0xFF;
            suitor_stun = 0;
        }
    } else {
        if (x < suitor_speed || (x -= suitor_speed) <= 0x24) {
            x = 0x25;
            suitor_dir = 1;
            suitor_stun = 0;
        }
    }
    suitor_x = x;
    suitor_frame += 2;
    if (suitor_frame >= 0x0C)
        suitor_frame = 0;
    if (suitor_stun == 0 && (uint8_t)random16() <= 8)
        suitor_dir = 0;

place:
    suitor_new_scr = screen_offset(suitor_x, suitor_y);
    if (arrow_hits_suitor())
        return;
    if (!suitor_meets_cat()) {
        erase_suitor();
        draw_suitor();
        suitor_quiet = 0;
        suitor_hits_gift();
    }
    save_suitor(suitor_turn);
}

/* ============================================================================
 *  Cupid's arrows
 * ========================================================================== */

/* Original: 6100 */
void reset_arrow(void)
{
    arrow_active = 0;
}

/* Original: 622B  erase the arrow */
void erase_arrow(void)
{
    if (arrow_hidden == 0)
        blit(arrow_scr, ARROW_SAVE, 0x0802);
}

/* Original: 61FA  draw the arrow (fletching changes as it flies) */
void draw_arrow(void)
{
    uint16_t spr = (uint16_t)((arrow_frame & 0x1E0) + ARROW_SPR);

    arrow_hidden = 0;
    if (arrow_dir != 0xFF)
        spr += 0xC0;
    arrow_scr = arrow_new_scr;
    draw_sprite(arrow_new_scr, spr, ARROW_SAVE, 0x0802);
}

/* Original: 62A6  did the arrow hit the cat (if so the cat falls) */
static int arrow_hits_cat(void)
{
    if (arrow_active == 0)
        return 0;
    if (!rects_overlap(arrow_x, 0x10, arrow_y, 0x08, cat_x, 0x18, cat_y, 0x0E))
        return 0;
    cat_vdir = 1;
    cat_vy = 2;
    cat_vy_rate = 0x20;
    cat_jump_delay = 8;
    start_effect(0x091D, 0x0CE4);
    return 1;
}

/* Original: 6245  pierce or fill the floor cells the arrow passes (each cell only once) */
static void arrow_hits_floor(void)
{
    uint8_t y = (uint8_t)((arrow_y - 8) & 0xF8), tile;
    int f, col;
    uint16_t idx;

    for (f = 6; f >= 0; f--)
        if (y == floor_y(f))
            break;
    if (f < 0)
        return;
    col = arrow_x >> 4;
    if (col < 2 || col - 2 >= 0x10)
        return;
    col -= 2;
    idx = (uint16_t)(col + floor_row(f));
    if (idx == arrow_last_tile)
        return;
    arrow_last_tile = idx;
    floor_hole(idx) ^= 2;
    tile = floor_hole(idx);
    erase_arrow();
    draw_floor_tile(tile, DW(FLOOR_TILE_X + 2 * col), floor_tile_y(f));
    draw_arrow();
}

/* ---------------------------------------------------------------------------
 *  Original: 6106  fly the arrow.  If none, shoot a new one - diagonally from above, or from the side.
 * ------------------------------------------------------------------------- */
void move_arrow(void)
{
    uint16_t t = (uint16_t)sys_ticks();
    uint8_t n;

    if (t == arrow_ticks)
        return;
    arrow_ticks = t;
    if (arrow_hits_cat()) {
        restore_under_cat();
        erase_arrow();
        draw_cat();
        arrow_active = 0;
        return;
    }
    if (arrow_active == 0) {
        for (;;) {
            n = (uint8_t)random16() & 0x1F;
            if (n < 0x10)
                break;
            n -= 0x10;
            if (n > 9)
                continue;
            arrow_dir = (n < 5) ? 1 : 0xFF;
            arrow_y = 6;
            arrow_x = arrow_top_x(n) + 4;
            goto shoot;
        }
        if (n & 8) {
            arrow_x = 0x120;
            arrow_dir = 0xFF;
        } else {
            arrow_x = 0x0C;
            arrow_dir = 1;
        }
        arrow_y = (uint8_t)(arrow_side_y(n & 7) + 8);
shoot:
        arrow_active = 1;
        arrow_hidden = 1;
        arrow_frame = 0;
        arrow_last_tile = 0xFFFF;
    }
    if (arrow_frame < 0xA0)
        arrow_frame += 4;
    arrow_y += 2;
    if (arrow_y > 0xBF)
        goto gone;
    if (arrow_dir != 1) {
        if (arrow_x < 5)
            goto gone_sub;
        arrow_x -= 5;
    } else {
        arrow_x += 5;
        if (arrow_x >= 0x12C)
            goto gone;
    }
    arrow_new_scr = screen_offset(arrow_x, arrow_y);
    if (arrow_hits_cat())
        goto gone;
    arrow_hits_floor();
    erase_arrow();
    draw_arrow();
    return;

gone_sub:
    arrow_x -= 5;
gone:
    arrow_active = 0;
    erase_arrow();
}
