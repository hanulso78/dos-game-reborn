/* ============================================================================
 *  draw.c  -  Drawing the alley and rooms
 * ----------------------------------------------------------------------------
 *  Original code 2790..29F6 (rooms), 2A00..2CA5 (alley), 5400..5447 (window decorations).
 *
 *  Room pictures are mostly drawn with "sprite lists" (draw_list).  Adding a base position to each
 *  list puts the same furniture in different places.
 * ========================================================================== */
#include "allycat.h"

/* Original: 2945  2 lists (2384, 238C) */
static void draw_lists_2(uint16_t base)
{
    room_list_base = base;
    draw_list(0x2384, base);
    draw_list(0x238C, room_list_base);
}

/* Original: 2958  4 lists (table 2636..263C) */
static void draw_lists_a(uint16_t base)
{
    int si;

    room_list_base = base;
    for (si = 8; si; si -= 2)
        draw_list(DW(0x2634 + si), room_list_base);
}

/* Original: 2970  5 lists (table 263E..2646) */
static void draw_lists_b(uint16_t base)
{
    int si;

    room_list_base = base;
    for (si = 0x0A; si; si -= 2)
        draw_list(DW(0x263C + si), room_list_base);
}

/* Original: 2988  4 lists (table 2648..264E) */
static void draw_lists_c(uint16_t base)
{
    int si;

    room_list_base = base;
    for (si = 8; si; si -= 2)
        draw_list(DW(0x2646 + si), room_list_base);
}

/* ---------------------------------------------------------------------------
 *  Original: 29A0  room walls and floor (moved down by base)
 * ------------------------------------------------------------------------- */
static void draw_room_frame(uint16_t base)
{
    room_frame_base = base;
    draw_list(0x251C, base);
    vram_fill_word(room_frame_base + 0x284, 0, 0x24);
    vram_fill_word(room_frame_base + 0x1184, 0, 0x24);
    draw_column(room_frame_base + 0x2284, 0x2A);
    draw_column(room_frame_base + 0x22CB, 0xA8);
}

/* ---------------------------------------------------------------------------
 *  Original: 2790  draw a room.  Also sets the exit (window) position.
 * ------------------------------------------------------------------------- */
void draw_room(void)
{
    uint16_t r;

    SET_THEME(room);
    if (room == ROOM_FISHBOWL) {
        /* inside the fishbowl: water surface and ripples on the top two lines */
        vram_fill_word(0, 0xAAAA, 0x50);
        vram_fill_word(0x2000, 0xAAAA, 0x50);
        for (wave_draw_col = 0; wave_draw_col < 0x28; wave_draw_col++) {
            do {
                r = random16() & 0x18;
            } while ((uint8_t)r == wave_last);
            wave_last = (uint8_t)r;
            wave_phase(wave_draw_col) = (uint8_t)r;
            blit((uint16_t)(wave_draw_col * 2 + 0xA0), (uint16_t)(r + WAVE_SPR), 0x0401);
        }
        return;
    }
    if (room == ROOM_LOVE) {
        draw_love_room();
        return;
    }
    if (room == ROOM_DOGS) {
        draw_room_frame(0);
        draw_list(0x2570, 0x064A);
        room_exit_x = 0x48;
        room_exit_y = 0x38;
        draw_lists_a(0x0DD2);
        draw_lists_b(0x0DF6);
        blit(0x067E, 0x1FA0, 0x1002);
        draw_list(0x2344, 0x0B84);
        reset_dogs();
        return;
    }
    if (room == ROOM_BIRDCAGE) {
        draw_room_frame(0x640);
        draw_list(0x2570, 0x0CB6);
        room_exit_x = 0xF8;
        room_exit_y = 0x60;
        draw_lists_a(0x140E);
        draw_lists_b(0x1434);
        draw_lists_b(0x143E);
        draw_lists_c(0x16A0);
        draw_list(0x2344, 0x1184);
        blit(0x0DD6, 0x1FE0, 0x1002);
        return;
    }
    if (room == ROOM_MICE) {
        draw_room_frame(0x640);
        draw_list(0x2570, 0x0CBA);
        room_exit_x = 0x108;
        room_exit_y = 0x60;
        draw_lists_a(0x1439);
        draw_lists_2(0x16C0);
        draw_cheese();
        return;
    }
    if (room == ROOM_SPIDER) {
        draw_room_frame(0x640);
        draw_list(0x2570, 0x0C90);
        room_exit_x = 0x60;
        room_exit_y = 0x60;
        draw_lists_a(0x140C);
        draw_lists_b(0x1418);
        draw_list(0x2344, 0x1184);
        draw_list(0x2344, 0x11A2);
        draw_list(0x2624, 0);
        draw_bookshelf();
        return;
    }
    /* room 1: fishbowl on the table */
    draw_room_frame(0x640);
    draw_list(0x2570, 0x0CA0);
    room_exit_x = 0xA0;
    room_exit_y = 0x60;
    draw_lists_a(0x1406);
    draw_list(0x2344, 0x11C4);
    draw_lists_b(0x1422);
    draw_lists_c(0x1690);
    draw_lists_2(0x16B6);
}

/* ============================================================================
 *  Alley
 * ========================================================================== */

/* Original: 2A68  difficulty display (bottom left of the alley) */
static void draw_skill_badge(void)
{
    blit(0x1902, DW(SKILL_BADGES + ((skill & 3) << 1)), 0x0801);
}

/* Original: 2B71  a row of four windows */
static void draw_window_row(uint16_t dst)
{
    for (alley_count = 4; alley_count; alley_count--) {
        blit(dst, WINDOW_SPR, 0x1005);
        dst += 0x14;
    }
}

/* Original: 2B8B */
static void draw_windows(void)
{
    draw_window_row(0x03C5);
    draw_window_row(0x08C5);
    draw_window_row(0x0DC5);
}

/* ---------------------------------------------------------------------------
 *  Original: 2B9E  fence (top boards vary randomly), stains on the fence, bones on the floor
 * ------------------------------------------------------------------------- */
static void draw_fence(void)
{
    uint16_t r;

    for (alley_ptr = 0x1040; alley_ptr < 0x1090; alley_ptr += 2) {
        do {
            r = random16() & 0x30;
        } while ((uint8_t)r == alley_count);
        alley_count = (uint8_t)r;
        blit(alley_ptr, (uint16_t)(r + FENCE_TOP_SPR), 0x0801);
    }
    alley_ptr = 0x1090;
    vram_fill_word(0x1180, 0x5655, 0x500);
    vram_fill_word(0x3180, 0x5655, 0x500);
    for (alley_ptr = 0x2944; alley_ptr < 0x296C; alley_ptr += 0x0A) {
        for (alley_count = 9; alley_count; alley_count--)
            blit((uint16_t)((random16() & 0x776) + 0x12C0), alley_ptr, 0x0501);
    }
    for (alley_count = 5; alley_count; alley_count--)
        blit((uint16_t)((random16() & 0x3E) + 0x3A98), BONE_SPR, 0x0501);
}

/* Original: 2C3D  one trash can (lid, body 3 cells (2 on the bottom row), base) */
static void draw_trash_can(uint16_t dst)
{
    alley_ptr = dst;
    alley_count = (dst >= 0x1720) ? 2 : 3;
    alley_ptr += 0x1E0;
    blit(dst, TRASH_LID_SPR, 0x0C05);
    do {
        dst = alley_ptr;
        alley_ptr += 0x140;
        blit(dst, TRASH_BODY_SPR, 0x0804);
    } while (--alley_count);
    blit(alley_ptr, TRASH_BOTTOM_SPR, 0x0B04);
}

/* Original: 2C84  trash can layout per level */
static void draw_trash_cans(void)
{
    uint16_t i = DB(TRASH_LAYOUT_FIRST + level), dst;

    for (;;) {
        trash_draw_i = i;
        dst = DW(TRASH_LAYOUT + i);
        if (dst == 0)
            return;
        draw_trash_can(dst);
        i = trash_draw_i + 2;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 2A00  draw the alley
 * ------------------------------------------------------------------------- */
void draw_alley(void)
{
    SET_THEME(ROOM_ALLEY);
    vram_fill_word(0, 0xAAAA, 0xFA0);
    vram_fill_word(0x2000, 0xAAAA, 0xFA0);
    draw_fence();
    draw_list(0x28A0, 0);
    draw_skill_badge();
    draw_trash_cans();
    draw_windows();
    reset_clotheslines();
}

/* Original: 2A30  alley on the title screen (no windows or clotheslines, trash cans in level 1 layout) */
void draw_title_alley(void)
{
    uint16_t save;

    SET_THEME(ROOM_ALLEY);
    vram_fill_word(0, 0xAAAA, 0xFA0);
    vram_fill_word(0x2000, 0xAAAA, 0xFA0);
    draw_fence();
    draw_list(0x28A0, 0);
    draw_skill_badge();
    save = level;
    level = 1;
    draw_trash_cans();
    level = save;
}

/* ---------------------------------------------------------------------------
 *  Original: 5400  random decorations such as curtains and flowerpots for each window
 * ------------------------------------------------------------------------- */
void draw_window_decor(void)
{
    uint16_t list = DW(DECOR_LISTS + ((level & 7) << 1)), dst, k;

    decor_base = (uint16_t)((level & 7) << 4);
    for (;;) {
        dst = DW(list);
        if (dst == 0xFFFF)
            return;
        k = DW(DECOR_INDEX + (random16() & 0x0E) + decor_base);
        blit(dst, DW(DECOR_SPRITES + k), DW(DECOR_SIZES + k));
        list += 2;
    }
}
