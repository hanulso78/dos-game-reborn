/* ============================================================================
 *  fishbowl.c  -  Room 1 (fishbowl on the table) and room 2 (inside the fishbowl)
 * ----------------------------------------------------------------------------
 *  Original code 34A0..384A, 3850..38A3.
 *
 *  Inside the fishbowl there are 12 fish (0..11, 1 word x 6 lines) and 12 eel segments (12..23,
 *  2 words x 2 lines).  Catching all the fish clears the room.  Touching an eel gives a
 *  "ZAP" shock - caught (cat_caught).  Breath is measured by cat.c.
 * ========================================================================== */
#include "allycat.h"

/* Original: 37C1  erase a fish (or eel) - cover it with the water pattern */
static void erase_fish(int i)
{
    if (fish_hidden(i))
        return;
    blit(fish_scr(i), WATER_SPR, (i >= 12) ? 0x0202 : 0x0601);
}

/* ---------------------------------------------------------------------------
 *  Original: 363D  send eels back in from the edge, as many as were eaten this time
 * ------------------------------------------------------------------------- */
static void respawn_eels(void)
{
    int n, i;

again:
    for (n = 12; n > 0; n--) {
        i = n + 11;
        if (fish_gone(i) == 0)
            continue;
        fish_gone(i) = 0;
        if (cat_x <= 0xA0) {
            fish_dir_x(i) = 0xFF;
            fish_x(i) = 0x12E;
        } else {
            fish_dir_x(i) = 1;
            fish_x(i) = 0;
        }
        if (--fish_eaten_now)
            goto again;
        return;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 34A0  did the cat touch a fish/eel (1 if it ate = redraw the cat)
 * ------------------------------------------------------------------------- */
int fish_touch(void)
{
    uint16_t x, flash;
    uint8_t y;
    int i, k;

    fish_check_i = 0;
    fish_eaten_now = 0;
    for (; fish_check_i < 24; fish_check_i++) {
        i = fish_check_i;
        if (fish_gone(i))
            continue;
        k = (i >= 12) ? 1 : 0;
        if (!rects_overlap(fish_x(i), fish_hit_w(k), fish_y(i), (uint8_t)fish_hit_h(k),
                           cat_x, 0x18, cat_y, 0x0E))
            continue;
        if (i >= 12 && room_cleared == 0 && cat_drowning == 0) {
            /* eel: shock */
            cat_caught = 1;
            x = (cat_x >= 8) ? cat_x - 8 : 0;
            if (x >= 0x117)
                x = 0x116;
            y = cat_y;
            if (y >= 0xB5)
                y = 0xB4;
            blit(screen_offset(x, y), ZAP_SPR, 0x1205);
            reset_zap_sound();
            fish_ticks = (uint16_t)sys_ticks();
            flash = fish_ticks;
            do {
                do {
                    zap_sound();
                } while (!sys_in_retrace());
                zap_sound();
                bios_set_color(0, (flash & 1) ? 1 : 0x0F);
                zap_sound();
                flash = (uint16_t)((uint16_t)sys_ticks() - fish_ticks);
            } while (flash < 0x0D);
            return 0;
        }
        /* eaten */
        fish_eaten_now++;
        start_effect(0x5DC, 0x425);
        if (fish_eaten_now == 1)
            restore_under_cat();
        erase_fish(i);
        fish_gone(i) = 1;
        if (i < 12) {
            if (--fish_left == 0 && cat_drowning == 0)
                room_cleared = 1;
        }
    }
    if (fish_eaten_now == 0)
        return 0;
    respawn_eels();
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 35C9  set up the fishbowl.  Depending on difficulty, some eels are removed from the start.
 * ------------------------------------------------------------------------- */
void reset_fish(void)
{
    int n, i;
    uint8_t r;

    fish_anim = 0;
    fish_turn = 0;
    fish_left = 12;
    for (n = 24; n > 0; n--) {
        i = n - 1;
        fish_hidden(i) = 1;
        fish_gone(i) = 0;
        fish_y(i) = fish_home_y(i);
        fish_dir_y(i) = 1;
        r = (uint8_t)random16() & 1;
        fish_dir_x(i) = r ? r : 0xFF;
        fish_x(i) = random16() & 0xFF;
    }
    for (n = eels_absent(level); n > 0; n--) {
        do {
            do {
                r = (uint8_t)random16() & 0x0F;
            } while (r >= 12);
            i = r + 12;
        } while (fish_gone(i));
        fish_gone(i) = 1;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 3675  move one fish (each tick in turn, resting once per round)
 * ------------------------------------------------------------------------- */
void move_fish(void)
{
    uint16_t t = (uint16_t)sys_ticks(), x, spr;
    int i;
    uint8_t step, y, r;

    if (t == fish_ticks)
        return;
    fish_ticks2 = t;
    i = ++fish_turn;
    if (i >= 24) {
        i = 0;
        fish_turn = 0;
        fish_anim ^= 0x0C;
        eel_anim += 8;
        fish_ticks = fish_ticks2;
    } else if (i == 12) {
        fish_ticks = fish_ticks2;
    }
    if (fish_gone(i))
        return;
    r = (uint8_t)random16();
    if (r <= 0x10) {
        r &= 1;                         /* low bit of the same random number */
        fish_dir_x(i) = r ? r : 0xFF;
        r = (uint8_t)random16() & 1;
        fish_dir_y(i) = r ? r : 0xFF;
    }
    step = (i >= 12) ? 2 : 4;
    x = fish_x(i);
    if (fish_dir_x(i) != 1) {
        if (x < step) {
            x = 0;
            fish_dir_x(i) = 1;
        } else {
            x -= step;
        }
    } else {
        x += step;
        if (x >= 0x12F) {
            x = 0x12E;
            fish_dir_x(i) = 0xFF;
        }
    }
    fish_x(i) = x;
    y = fish_y(i);
    if (fish_dir_y(i) != 1) {
        y--;
        if (y < fish_home_y(i)) {
            y = fish_home_y(i);
            fish_dir_y(i) = 1;
        }
    } else {
        y++;
        if (y > (uint8_t)(fish_home_y(i) + 0x18)) {
            y = (uint8_t)(fish_home_y(i) + 0x18);
            fish_dir_y(i) = 0xFF;
        }
    }
    fish_y(i) = y;
    fish_new_scr = screen_offset(fish_x(i), y);
    erase_fish(fish_turn);
    i = fish_turn;
    fish_scr(i) = fish_new_scr;
    fish_hidden(i) = 0;
    ACTOR_BEGIN_KEY(0x20000u + (uint32_t)i);   /* enhanced build: fish/eels are smoothed too */
    if (i >= 12) {
        spr = (uint16_t)((((i << 3) + eel_anim) & 0x18) + EEL_SPR);
        blit(fish_new_scr, spr, 0x0202);
        ACTOR_END(99, fish_new_scr, fish_x(i), spr);
        return;
    }
    spr = fish_anim;
    if (!(i & 1))
        spr ^= 0x0C;
    if (fish_dir_x(i) != 1)
        spr += 0x18;
    blit(fish_new_scr, (uint16_t)(spr + FISH_SPR), 0x0601);
    ACTOR_END(99, fish_new_scr, fish_x(i), (uint16_t)(spr + FISH_SPR));
}

/* ---------------------------------------------------------------------------
 *  Original: 37E5  surface ripples (change the pattern one cell at a time, skipping near the breathing cat's head)
 * ------------------------------------------------------------------------- */
void move_waves(void)
{
    uint16_t t = (uint16_t)sys_ticks(), d, col2, w;
    int col;
    uint8_t ph;

    if ((uint16_t)(t - wave_ticks) < 8)
        return;
    col = ++wave_col;
    if (col >= 0x28) {
        col = 0;
        wave_col = 0;
        wave_ticks = t;
    }
    col2 = (uint16_t)(col * 2);
    if (cat_y <= 7) {
        w = (uint16_t)((cat_x >> 2) + 1);
        d = (w >= col2) ? w - col2 : (uint16_t)~(uint16_t)(w - col2);
        if (d < 4)
            return;
    }
    ph = (uint8_t)(wave_phase(col) + 8);
    wave_phase(col) = ph;
    blit((uint16_t)(col2 + 0xA0), (uint16_t)((ph & 0x18) + WAVE_SPR), 0x0401);
}

/* ---------------------------------------------------------------------------
 *  Original: 3850  room 1: animate the fish in the bowl; the cat goes in when it touches the bowl
 * ------------------------------------------------------------------------- */
void fishbowl_splash(void)
{
    uint16_t t = (uint16_t)sys_ticks();

    if ((uint16_t)(t - bowl_ticks) < 6)
        return;
    bowl_ticks = t;
    bowl_frame += 2;
    blit(0x15C9, DW(BOWL_SPRITES + (bowl_frame & 6)), 0x0A02);
    if (rects_overlap(0xE4, 0x10, 0x8A, 0x0A, cat_x, 0x18, cat_y, 0x0E))
        fishbowl_entered = 1;
}
