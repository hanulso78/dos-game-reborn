/* ============================================================================
 *  dog.c  -  The bulldog
 * ----------------------------------------------------------------------------
 *  Original code 1E40..220A.
 *
 *  The bulldog runs along the alley floor.  When the cat is on the floor it sometimes comes in
 *  from the edge (dog_entering), runs (dog_running), and leaves when it reaches the edge
 *  (dog_leaving).  When it bites the cat (dog_has_cat = direction it runs off) it carries the cat
 *  to the edge; in the alley that costs a life, in a room the cat is chased out of the room.
 *  In rooms it sometimes appears instead of the broom (room 6).
 *
 *  While carrying the cat, the sprite is copied whole instead of being drawn transparently.
 * ========================================================================== */
#include "allycat.h"

/* Original: 1E40 */
void reset_dog(void)
{
    dog_running = 0;
    dog_steps = 0;
    dog_entering = 0;
    dog_leaving = 0;
    dog_has_cat = 0;
    dog_y = 0xB1;
    reset_dog_sound();
}

/* ---------------------------------------------------------------------------
 *  Original: 2022  pick the running sprite
 * ------------------------------------------------------------------------- */
static void pick_dog_sprite(void)
{
    uint8_t n;

    if (dog_has_cat) {
        dog_frame++;
        n = (dog_frame & 6) | 8;
    } else {
        dog_frame += 2;
        n = dog_frame & 2;
        if (dog_dir == 1)
            n |= 4;
    }
    dog_sprite = dog_sprites(n >> 1);
}

/* ---------------------------------------------------------------------------
 *  Original: 2059  dog straddling the edge: cut to show only steps words, into SCRATCH
 * ------------------------------------------------------------------------- */
static void clip_dog(uint8_t steps, uint8_t dir)
{
    uint16_t size = 0x0F04 - steps;

    dog_size = size;
    if (dir != 0xFF) {
        dog_sprite += (uint16_t)(steps * 2);
        dog_x = 0;
    } else {
        dog_x = (uint16_t)(steps * 8 + 0x120);
    }
    extract_rows(SCRATCH, dog_sprite, 4, size);
    dog_sprite = SCRATCH;
}

/* Original: 209B  draw the dog */
static void draw_dog(void)
{
    dog_save_size = dog_size;
    if (dog_has_cat == 0) {
        ACTOR_BEGIN(1);
        draw_sprite(dog_scr, dog_sprite, DOG_SAVE, dog_size);
        ACTOR_END(1, dog_scr, dog_x, dog_sprite);
        return;
    }
    save_rect(DOG_SAVE, dog_scr, dog_size);
    ACTOR_BEGIN(1);
    blit(dog_scr, dog_sprite, dog_size);
    ACTOR_END(1, dog_scr, dog_x, dog_sprite);
}

/* Original: 20E1  erase the dog */
void erase_dog(void)
{
    blit(dog_scr, DOG_SAVE, dog_save_size);
}

/* ---------------------------------------------------------------------------
 *  Original: 1E63  move the dog
 * ------------------------------------------------------------------------- */
void move_dog(void)
{
    uint16_t t = (uint16_t)sys_ticks(), x;
    uint8_t d;

    if ((uint16_t)(t - dog_ticks) < (uint16_t)((dog_steps & 1) + 1))
        return;
    if (!sys_in_retrace())
        return;
    dog_ticks = t;
    dog_steps++;

    if (dog_leaving) {
        if (--dog_leaving == 0) {
            speaker_off();
            if (dog_has_cat) {
                if (room != ROOM_ALLEY) {
                    /* chased out of the room */
                    cat_caught = 0xDD;
                    cat_x = 0xA0;
                    cat_y = 0x60;
                    return;
                }
                if (lives)
                    lives--;
            }
            erase_dog();
            reset_dog();
            return;
        }
        pick_dog_sprite();
        d = (dog_dir != 0xFF) ? 0xFF : 1;
        clip_dog((uint8_t)(4 - dog_leaving), d);
        goto draw;
    }

    if (dog_has_cat) {
        /* carry the cat to the edge (briefly shaking it back and forth) */
        d = dog_has_cat;
        if (dog_wiggle) {
            dog_wiggle--;
            d = (random16() & 1) ? 1 : 0xFF;
        }
        dog_dir = d;
        x = dog_x;
        goto run;
    }

    if (dog_running)
        goto running;
    if (dog_entering == 0) {
        if (popper_woke_dog == 0) {
            if (cat_y < 0xB4 || cat_enter_steps)
                return;
            if ((uint8_t)random16() >= dog_start_chance(level))
                return;
        }
        /* comes in from the edge opposite the cat */
        dog_bark_step = 0;
        dog_dir = (cat_x < 0xA0) ? 0xFF : 1;
        dog_entering = 4;
    }
    if (--dog_entering == 0) {
        dog_running = 1;
        goto running;
    }
    pick_dog_sprite();
    clip_dog(dog_entering, dog_dir);
    goto draw;

running:
    popper_woke_dog = 0;
    x = dog_x;
    if (cat_y >= 0xB4 && cat_enter_steps == 0) {
        if ((uint8_t)random16() <= dog_turn_chance(level))
            dog_dir = (x <= cat_x) ? 1 : 0xFF;
    }
run:
    if (dog_dir == 0)
        goto moved;
    if (dog_dir == 1) {
        x += 8;
        if (x < 0x11E)
            goto moved;
        x = 0x11E;
    } else {
        if (x >= 8) {
            x -= 8;
            goto moved;
        }
        x = 0;
    }
    /* reached the edge */
    if (dog_has_cat) {
        if (dog_wiggle)
            goto moved;
    } else if (cat_y >= 0xB4 && cat_enter_steps == 0) {
        goto moved;
    }
    dog_leaving = 4;
moved:
    dog_x = x;
    pick_dog_sprite();
    dog_size = 0x0F04;

draw:
    dog_new_scr = screen_offset(dog_x, dog_y);
    if (dog_entering != 3)
        erase_dog();
    if (dog_catches_cat())
        return;
    dog_scr = dog_new_scr;
    draw_dog();
}

/* ---------------------------------------------------------------------------
 *  Original: 20F5  does the dog bite the cat (1 if so)
 * ------------------------------------------------------------------------- */
int dog_catches_cat(void)
{
    uint16_t x;

    if (dog_has_cat)
        return 0;
    if ((dog_running | dog_entering | dog_leaving) == 0)
        return 0;
    if (cat_y < 0xA3 || cat_enter_steps)
        return 0;
    x = dog_x + 0x20;
    if (x < cat_x)
        return 0;
    x = (x >= 0x38) ? x - 0x38 : 0;
    if (x > cat_x)
        return 0;
    dog_grab_cat();
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 2136  the dog bit the cat
 *  Moves the dog between the cat and the dog, and makes it run off to the nearest edge.
 *  In room 6 (the dog room) the dog gets up where the cat is.
 * ------------------------------------------------------------------------- */
void dog_grab_cat(void)
{
    uint16_t x, d;
    uint8_t save;

    if (room == ROOM_DOGS) {
        dog_y = cat_y;
        dog_x = cat_x;
    }
    x = (uint16_t)((uint16_t)(dog_x + cat_x) >> 1);
    if (x >= 0x118)
        x = 0x117;
    dog_x = x;
    if (x <= 0xA0) {
        dog_has_cat = 0xFF;
        d = (uint16_t)(0xA1 - x);
    } else {
        dog_has_cat = 1;
        d = (uint16_t)(x - 0x9F);
    }
    dog_running = 1;
    dog_leaving = 0;
    dog_wiggle = d >> 3;
    if (room == ROOM_DOGS) {
        restore_under_cat();
        save = dog_has_cat;
        dog_has_cat = 0;
        dog_size = 0x0F04;
        dog_sprite = dog_sprites(0);
        dog_scr = screen_offset(dog_x, dog_y);
        draw_dog();
        dog_has_cat = save;
    }
    erase_dog();
    restore_under_cat();
    cat_x = (cat_x < 0xA0) ? 0x122 : 0;
    if (room == ROOM_ALLEY)
        reset_cat();
#ifdef CATVGA
    /* enhanced build: draw the cat-carrying sprite right away (in the original, neither the cat nor the dog
       was visible until the dog took its next step) */
    pick_dog_sprite();
    dog_size = 0x0F04;
    dog_scr = screen_offset(dog_x, dog_y);
    draw_dog();
#endif
}

/* Original: 21E0  did the dog touch the broom */
int dog_touches_broom(void)
{
    if ((dog_running | dog_entering | dog_leaving) == 0)
        return 0;
    return rects_overlap(broom_x, 0x10, broom_y, 0x1E, dog_x, 0x20, dog_y, 0x0F);
}
