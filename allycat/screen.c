/* ============================================================================
 *  screen.c  -  Screen changes (a rectangle spreading from the cat's position), room palettes,
 *               the picture shown on failing a room
 * ----------------------------------------------------------------------------
 *  Original code 1BF0..1E3D.
 * ========================================================================== */
#include "allycat.h"

/* ---------------------------------------------------------------------------
 *  Original: 1C67  paint with wipe_fill while growing a rectangle from the cat's position
 * ------------------------------------------------------------------------- */
static void wipe_from_cat(void)
{
    uint16_t x, dst;
    uint8_t y, rows, a;
    int n;

    wipe_stub();
    wipe_width = 1;
    wipe_rows = 8;
    x = (uint16_t)((cat_x + 0x0C) & 0xFFF0);
    y = (uint8_t)(cat_y + 8);
    wipe_edges = 0;
    for (;;) {
        wipe_sound();
        wipe_x = x;
        wipe_y = y;
        dst = screen_offset(x, y);
        for (rows = wipe_rows; rows; rows--) {
            vram_fill_word(dst, wipe_fill, wipe_width >> 3);
            n = (wipe_width >> 2) & 0xFE;
            dst = (uint16_t)(dst + ((wipe_width >> 3) * 2) - n);
            dst ^= 0x2000;
            if (!(dst & 0x2000))
                dst += 0x50;
        }
        if (wipe_edges == 0x0F)
            return;
        wipe_width += 0x20;
        wipe_rows += 0x10;
        x = wipe_x;
        y = wipe_y;
        if (x < 0x10) {
            x = 0;
            wipe_edges |= 1;
        } else {
            x -= 0x10;
        }
        if ((uint16_t)(wipe_width + x) >= 0x140) {
            wipe_width = 0x140 - x;
            wipe_edges |= 2;
        }
        if (y < 8) {
            y = 0;
            wipe_edges |= 4;
        } else {
            y -= 8;
        }
        a = (uint8_t)(wipe_rows + y);
        if (a < y || a >= 0xC8) {
            wipe_rows = 0xC8 - y;
            wipe_edges |= 8;
        }
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 1BF0  when entering and leaving rooms
 *  Clears to black, changes the palette, shows the result if returning to the alley, and then
 *  repaints with the new room's background color (alley 2, fishbowl and love room 1).
 * ------------------------------------------------------------------------- */
void room_transition(void)
{
    MUSIC_STOP();
    bios_set_color(0, 0);
    if (prev_room == ROOM_LOVE && room_cleared) {
        level_won();
        cat_x = 0x98;
        cat_y = 0x5F;
    }
    wipe_fill = 0;
    wipe_from_cat();
    speaker_off();
    set_room_palette();
    SET_THEME(ROOM_ALLEY);                      /* result screens (bonus, failure) use the alley colors */
    if (room == ROOM_ALLEY) {
        if (room_cleared) {
            if (prev_room == ROOM_LOVE)
                love_won_tune();
            else
                room_bonus();
        } else {
            room_failed();
        }
    }
    wipe_fill = (room == ROOM_LOVE || room == ROOM_FISHBOWL) ? 0x5555 : 0xAAAA;
    SET_THEME(room);
    wipe_from_cat();
    speaker_off();
}

/* ---------------------------------------------------------------------------
 *  Original: 1D31  per-room palette (unless PCjr, only picks the palette number and the background is black)
 * ------------------------------------------------------------------------- */
void set_room_palette(void)
{
    bios_set_color(1, room_palette(room));
    bios_set_color(0, 0);
}

/* Original: 1E17  filter the failure picture with mask into the screen center */
static void draw_failed_frame(void)
{
    ds_and_words(SCRATCH, failed_sprite, failed_mask, 0x60);
    blit(0x0ED0, SCRATCH, 0x0C08);
}

/* ---------------------------------------------------------------------------
 *  Original: 1D76  when simply leaving a room or failing
 *  If simply left, the default picture; if caught (cat_caught), one of four pictures in turn is
 *  revealed from the left and a life is lost.
 *  If chased out by the dog, a separate chased-out scene is shown when the level is not 0.
 * ------------------------------------------------------------------------- */
void room_failed(void)
{
    uint16_t spr;

    if (prev_room == ROOM_LOVE) {
        love_failed();
        return;
    }
    reset_sad_tune();
    MUSIC(cat_caught ? SONG_CAUGHT : SONG_SAD, 1);
    spr = FAILED_DEFAULT_SPR;
    if (cat_caught) {
        spr = failed_sprites((chased_out_frame & 6) >> 1);
        chased_out_frame += 2;
        if (lives)
            lives--;
        if (cat_caught == 0xDD && level != 0 && lives >= 1) {
            chased_out_scene();
            speaker_off();
            return;
        }
    }
    failed_sprite = spr;
    failed_mask = 0x8080;
    failed_count = 0x1C;
    do {
        draw_failed_frame();
        failed_ticks = (uint16_t)sys_ticks();
        do {
            sad_tune();
        } while ((uint16_t)sys_ticks() == failed_ticks);
        if (failed_count <= 0x14) {
            failed_mask = failed_masks((failed_count & 6) >> 1);
        } else {
            uint8_t a = (uint8_t)((failed_mask >> 1) | 0x80);
            failed_mask = (uint16_t)((a << 8) | a);
        }
    } while (--failed_count);
    speaker_off();
}
