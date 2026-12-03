/* ============================================================================
 *  dogs.c  -  Room 6: sleeping dogs and milk bowls
 * ----------------------------------------------------------------------------
 *  Original code 47B0..4BF7.
 *
 *  Dogs sleep at some of the 12 floor spots, and 12 bowls hold milk.
 *  If the cat holds the button (Alt) next to a bowl, it drinks the milk.
 *  Emptying all bowls clears the room.  If the cat hangs around near a dog, the dog wakes
 *  (opens its eyes), and once fully awake it bites the cat.
 * ========================================================================== */
#include "allycat.h"

/* Original: 47B0  is the broom near the drinking cat */
int broom_near_drinking_cat(void)
{
    uint16_t x = (cat_x >= 8) ? cat_x - 8 : 0;

    return rects_overlap(broom_x, 0x10, broom_y, 0x1E, x, 0x28, (uint8_t)(cat_y + 3), 0x0E);
}

/* Original: 4B03  erase the drinking cat */
static void erase_drinking_cat(void)
{
    if (drink_hidden == 0)
        blit(drink_scr, DRINK_SAVE, 0x0A03);
}

/* Original: 4B1D  draw the drinking cat (tongue out and in) */
static void draw_drinking_cat(void)
{
    uint16_t spr = drink_sprite;

    drink_hidden = 0;
    drink_scr = drink_new_scr;
    if (drink_phase >= 0x80)
        spr += 0x3C;
    draw_sprite_and(drink_new_scr, spr, DRINK_SAVE, 0x0A03);
}

/* Original: 4BE8, 4BC8  draw a bowl (according to the amount left) */
static void draw_bowl(int b)
{
    blit(screen_offset(bowl_x(b), bowl_y(b)), (uint16_t)((bowl_level(b) << 5) + BOWL_SPR), 0x0802);
}

/* Original: 488D */
static void hide_cat_for_dog(void)
{
    if (cat_drinking) {
        erase_drinking_cat();
        cat_drinking = 0;
        return;
    }
    restore_under_cat();
}

/* Original: 48A1  fill the awakened dog's spot with the background color */
static void blank_dog_place(void)
{
    ds_fill_word(SCRATCH, 0xAAAA, 0x41);
    blit(dog6_wake_scr, SCRATCH, 0x0D05);
}

/* Original: 48C1  redraw the cat (if it was erased in 48D7) */
static void redraw_cat_after_dog(void)
{
    if (dog6_near_cat == 0)
        return;
    if (cat_drinking) {
        draw_drinking_cat();
        return;
    }
    draw_cat();
}

/* Original: 48D7  erase the cat if it overlaps before drawing the dog's eyes */
static void hide_cat_near_dog(int d)
{
    dog6_near_cat = 0;
    if (!rects_overlap((uint16_t)(dog6_x(d) - 0x14), 0x28, (uint8_t)dog6_y(d), 6,
                       cat_x, 0x18, cat_y, 0x0E))
        return;
    dog6_near_cat = 1;
    while (!sys_in_retrace())
        ;
    if (cat_drinking) {
        erase_drinking_cat();
        return;
    }
    restore_under_cat();
}

/* Original: 4916  dog eyes (how awake) */
static void draw_dog_eyes(int d)
{
    uint16_t dst = dog6_scr(d) + 0xA7;
    uint16_t src = (uint16_t)(dog6_wake(d) * 2 + DOG6_EYES_SPR);

    if (dog6_sprite(d) != 0x429C) {
        dst -= 6;
        src += 6;
    }
    blit(dst, src, 0x0101);
}

/* ---------------------------------------------------------------------------
 *  Original: 47D6  wake the dogs (every tick count set per difficulty)
 *  If the cat is near a dog at the same height, the wakefulness goes up; if far, it sometimes goes down.
 *  At 2 the dog gets up and bites the cat.
 * ------------------------------------------------------------------------- */
void dogs_wake(void)
{
    uint16_t t = (uint16_t)sys_ticks(), d;
    int n, i;

    if ((uint16_t)(t - dogs_ticks) <= dogs_wake_period(level))
        return;
    dogs_ticks = t;
    if (dog_has_cat)
        return;
    dogs_growl = 0;
    for (n = 12; n; n--) {
        i = n - 1;
        if (dog6_present(i) == 0)
            continue;
        if ((uint8_t)dog6_y(i) == cat_y) {
            d = (dog6_x(i) >= cat_x) ? dog6_x(i) - cat_x
                                     : (uint16_t)~(uint16_t)(dog6_x(i) - cat_x);
            if (d <= dog6_sense(level)) {
                if (dog6_wake(i) >= 2) {
                    dog6_wake_scr = dog6_scr(i);
                    hide_cat_for_dog();
                    blank_dog_place();
                    draw_broom();
                    draw_cat();
                    dog_grab_cat();
                    return;
                }
                dog6_wake(i)++;
                if (dog6_wake(i) >= 2)
                    dogs_growl++;
                goto eyes;
            }
        }
        if (dog6_wake(i) == 0)
            continue;
        if ((uint8_t)random16() <= 0x38)
            dog6_wake(i)--;
eyes:
        hide_cat_near_dog(i);
        draw_dog_eyes(i);
        redraw_cat_after_dog();
    }
    if (dogs_growl)
        growl_sound();
}

/* ---------------------------------------------------------------------------
 *  Original: 4943  drinking milk
 *  While the button is held, walks toward the nearest bowl (at the same height),
 *  and drinks when within 4 pixels.  Each sip (when drink_phase overflows) lowers the bowl.
 * ------------------------------------------------------------------------- */
void dogs_cat_drink(void)
{
    uint16_t t, x, d;
    int n, b;
    uint8_t y, dir;

    if (dog_has_cat)
        return;
    if (drink_dir) {
        joy_x = drink_dir;
        joy_y = 0;
    }
    t = (uint16_t)sys_ticks();
    if (t == drink_ticks)
        return;
    drink_ticks = t;
    if (cat_bounced) {
        if (cat_drinking) {
            erase_drinking_cat();
            erase_broom();
            save_under_cat();
            draw_broom();
            cat_drinking = 0;
            drink_hidden = 1;
            drink_dir = 0;
        }
        return;
    }
    if (fire)
        goto stop;

    drink_bowl = 0xFFFF;
    drink_dist = 0xFFFF;
    x = cat_x;
    y = (uint8_t)(cat_y + 8);
    for (n = 12; n; n--) {
        b = n - 1;
        if (bowl_level(b) < 1 || y != bowl_y(b))
            continue;
        if (x >= bowl_x(b)) {
            d = (uint16_t)(x - bowl_x(b));
            dir = 0xFF;
        } else {
            d = (uint16_t)~(uint16_t)(x - bowl_x(b));
            dir = 1;
        }
        if (d > drink_dist)
            continue;
        drink_dist = d;
        drink_sprite = bowl_drink_sprite(b);
        drink_bowl = (uint16_t)b;
        drink_toward = dir;
    }
    if (drink_bowl >= 12)
        goto stop;

    if (drink_dist >= 4) {
        /* walk toward the bowl */
        if (drink_dist <= 8)
            cat_speed_x = (cat_speed_x & 0xFF00) | 4;
        joy_x = drink_toward;
        cat_hdir = drink_toward;
        drink_dir = drink_toward;
        joy_y = 0;
        cat_vdir = 0;
        goto stop;
    }

    drink_dir = 0;
    if (cat_drinking == 0) {
        restore_under_cat();
        save_under_cat();
    }
    cat_drinking = 1;
    drink_gulp = 0;
    drink_phase += 0x30;
    if (drink_phase < 0x30)
        drink_gulp = 1;
    x = cat_x & 0x0FFC;
    y = (uint8_t)(cat_y + 3);
    if (drink_sprite == 0x410C) {
        x = (x >= 8) ? x - 8 : 0;
    } else {
        x += 8;
        if (x >= 0x127)
            x = 0x126;
    }
    drink_new_scr = screen_offset(x, y);
    while (!sys_in_retrace())
        ;
    erase_drinking_cat();
    if (drink_gulp) {
        b = drink_bowl;
        if (bowl_level(b)) {
            if (--bowl_level(b) == 0) {
                start_effect(0x08FD, 0x0723);
                joy_x = 0;
                drink_dir = 0;
                fire = 0x10;
                if (--bowls_left == 0)
                    room_cleared = 1;
            }
            if (broom_near_drinking_cat()) {
                erase_broom();
                draw_bowl(b);
                draw_broom();
            } else {
                draw_bowl(b);
            }
        }
    }
    draw_drinking_cat();
    return;

stop:
    if (cat_drinking) {
        erase_drinking_cat();
        draw_cat();
        fire = 0x10;
    }
    cat_drinking = 0;
    drink_hidden = 1;
    drink_phase = 0;
    drink_dir = 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 4B47  place the dogs, fill the bowls
 * ------------------------------------------------------------------------- */
void reset_dogs(void)
{
    int n, i;
    uint16_t r;

    for (i = 0; i < 12; i++)
        dog6_present(i) = 0;
    for (n = dog6_count(level); n; n--) {
        do {
            r = random16() & 0x1E;
        } while ((uint8_t)r >= 0x18 || dog6_present(r >> 1));
        i = r >> 1;
        dog6_wake(i) = 0;
        dog6_present(i) = 1;
        blit(dog6_scr(i), dog6_sprite(i), 0x0D05);
    }
    for (n = 12; n; n--) {
        i = n - 1;
        bowl_level(i) = bowl_full(level);
        draw_bowl(i);
    }
    drink_phase = 0;
    cat_drinking = 0;
    drink_hidden = 1;
    bowls_left = 12;
    drink_dir = 0;
}
