/* ============================================================================
 *  spider.c  -  Room 3: bookshelf and spider
 * ----------------------------------------------------------------------------
 *  Original code 3B30..3E88.
 *
 *  There are three objects on top of the bookshelf (y=18), and each disappears when the cat touches it.
 *  Removing all three clears the room.  The spider on the ceiling comes down on its thread when above the cat,
 *  and biting the cat means "BYTE!" - caught.  The cat can stand on the bookshelf shelves.
 * ========================================================================== */
#include "allycat.h"

/* Original: 3B30 */
void reset_shelf_targets(void)
{
    shelf_targets_left = 3;
    shelf_target(0) = 1;
    shelf_target(1) = 1;
    shelf_target(2) = 1;
}

/* Original: 3BA3  remove one object (cover it with the background color) */
static void remove_shelf_target(int n)
{
    shelf_target(n) = 0;
    ds_fill_word(SCRATCH, 0xAAAA, 0x20);
    blit(shelf_target_scr(n), SCRATCH, 0x1002);
    if (--shelf_targets_left == 0 && cat_caught == 0)
        room_cleared = 1;
}

/* Original: 3E38  erase the spider */
static void erase_spider(void)
{
    if (spider_hidden == 0)
        blit(spider_scr, SPIDER_SAVE, 0x0E03);
}

/* Original: 3E14  draw the spider */
static void draw_spider(void)
{
    spider_scr = spider_new_scr;
    spider_hidden = 0;
    draw_sprite(spider_new_scr, (uint16_t)(spider_frame + SPIDER_SPR), SPIDER_SAVE, 0x0E03);
}

/* ---------------------------------------------------------------------------
 *  Original: 3B42  did the cat touch an object on top of the bookshelf (every tick)
 * ------------------------------------------------------------------------- */
void touch_shelf_targets(void)
{
    uint16_t t = (uint16_t)sys_ticks();

    if (t == shelf_ticks)
        return;
    shelf_ticks = t;
    shelf_check = 4;
    for (;;) {
        if (DW(SHELF_TARGET + shelf_check) &&
            rects_overlap(DW(SHELF_TARGET_X + shelf_check), 0x10, 0x18, 0x10,
                          cat_x, 0x18, cat_y, 0x0E)) {
            start_effect(0x0C00, 0x08FD);
            restore_under_cat();
            erase_spider();
            remove_shelf_target(shelf_check / 2);
            save_under_cat();
            draw_spider();
            return;
        }
        if ((uint16_t)((shelf_check -= 2) + 2) < 2)
            return;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 3BDB  draw the bookshelf: 16 lines x 15 cells of books + end piece.  Books are chosen randomly.
 * ------------------------------------------------------------------------- */
void draw_bookshelf(void)
{
    int rows, col;
    uint8_t tile, r;

    shelf_row_scr = 0x066A;
    for (rows = 0x10; rows; rows--) {
        tile = 0;
        col = 0;
        for (;;) {
            shelf_tile = tile;
            blit((uint16_t)(shelf_row_scr + col), (uint16_t)(tile + BOOK_SPR), 0x0801);
            col += 2;
            if (col > 0x1E)
                break;
            if (col == 0x1E) {
                tile = 0x20;                    /* end of cell */
                continue;
            }
            if (shelf_tile != 0x50 && !(rows & 1) && (uint8_t)random16() >= 0x40) {
                tile = 0x10;
                continue;
            }
            r = (uint8_t)random16();
            tile = (uint8_t)(((r - col) & 0x30) + 0x30);
        }
        shelf_row_scr += 0x140;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 3C43  can the cat stand on a shelf (x 0A4..118, at each shelf height)
 * ------------------------------------------------------------------------- */
int spider_shelf_support(void)
{
    uint16_t x = cat_x & 0xFFFC;
    uint8_t y;

    if (x < 0xA4 || x > 0x118)
        return 0;
    y = (uint8_t)((cat_y - 2) & 0xF8);
    if (!(y & 8) || y < 0x28 || y > 0xA0)
        return 0;
    cat_x = x;
    y += 2;
    cat_y = y;
    cat_foot_y = y + 0x32;
    return 1;
}

/* Original: 3C90 */
void reset_spider(void)
{
    spider_y = 8;
    spider_hidden = 1;
    spider_vdir = 0;
    spider_frame_delay = 2;
    spider_x = 0x118;
    spider_frame = 0;
}

/* Original: 3E52, 3E6E */
static int spider_touches_broom(void)
{
    return rects_overlap(spider_x, 0x18, spider_y, 0x0E, broom_x, 0x10, broom_y, 0x1E);
}

static int spider_touches_cat(void)
{
    return rects_overlap(spider_x, 0x18, spider_y, 0x0E, cat_x, 0x18, cat_y, 0x0E);
}

/* ---------------------------------------------------------------------------
 *  Original: 3CB1  move the spider (every 2 ticks)
 *  On the ceiling (y=8) it crawls toward the cat's x and descends when right above the cat.
 *  When it has gone lower than the cat or the cat moved away, it climbs back up.
 * ------------------------------------------------------------------------- */
void move_spider(void)
{
    uint16_t t = (uint16_t)sys_ticks(), x, cx, d;
    uint8_t y, step;

    if ((uint16_t)(t - spider_ticks) < 2)
        return;
    spider_ticks = t;
    if (spider_touches_broom())
        return;
    if (spider_touches_cat())
        goto bite;

    spider_speed = spider_speeds(level);
    spider_old_x = spider_x;
    spider_old_y = spider_y;
    if (spider_y == 8) {
        x = spider_x & 0xFFF8;
        cx = cat_x & 0xFFF8;
        if (x == cx) {
            spider_vdir = 1;
            spider_climb = 1;
        } else {
            x = spider_x;
            if ((spider_x & 0xFFF8) < cx)
                x += spider_speed;
            else
                x = (x >= spider_speed) ? x - spider_speed : 0;
            spider_x = x;
            goto moved;
        }
    }
    y = spider_y;
    spider_climb++;
    step = (uint8_t)(((spider_climb >> 2) & 3) + 2);
    if (spider_vdir != 1) {
        if (y < step || (uint8_t)(y - step) < 9) {
            y = 8;
            spider_vdir = 0;
        } else {
            y -= step;
        }
    } else {
        y = (uint8_t)(y + step);
        if (y > cat_y)
            goto go_up;
        d = (spider_x >= cat_x) ? spider_x - cat_x : (uint16_t)~(uint16_t)(spider_x - cat_x);
        if (d > 0x30)
            goto go_up;
        if (y >= 0xA0) {
            y = 0x9F;
go_up:
            spider_vdir = 0xFF;
        }
    }
    spider_y = y;

moved:
    if (spider_touches_broom()) {
        spider_x = spider_old_x;
        spider_y = spider_old_y;
        return;
    }
    if (!spider_touches_cat()) {
        spider_new_scr = screen_offset(spider_x, spider_y);
        erase_spider();
        if (--spider_frame_delay == 0) {
            spider_frame_delay = 2;
            spider_frame ^= 0x54;
        }
        draw_spider();
        return;
    }

bite:
    if (room_cleared)
        return;
    x = (cat_x >= 0x0C) ? cat_x - 0x0C : 0;
    if (x >= 0x10F)
        x = 0x10E;
    y = (cat_y >= 4) ? cat_y - 4 : 0;
    draw_sprite(screen_offset(x, y), BYTE_SPR, SCRATCH, 0x1506);
    reset_bite_sound();
    spider_ticks = (uint16_t)sys_ticks();
    do {
        bite_sound();
    } while ((uint16_t)((uint16_t)sys_ticks() - spider_ticks) < 9);
    cat_caught = 1;
}
