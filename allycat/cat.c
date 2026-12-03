/* ============================================================================
 *  cat.c  -  The cat (walking, jumping, falling, swimming, landing)
 * ----------------------------------------------------------------------------
 *  Original code 0700..11F6, 15D0..16C5 (trash cans), 16C6..1798 (room platforms).
 *
 *  Position cat_x (pixels, 0..127h), cat_y (top edge), cat_foot_y = cat_y + 32h
 *  Direction cat_hdir  -1 left, 0 stopped, 1 right
 *           cat_vdir  -1 rising, 0 standing, 1 falling
 *  Vertical speed cat_vy changes by 1 each time cat_vy_rate is subtracted from cat_vy_frac
 *  (on a borrow) (decreasing while rising, increasing up to 4 while falling).
 *
 *  Drawing  The area to be covered is saved in CAT_SAVE and the cat is drawn with AND.  Erasing restores
 *           what was saved.  If cat_hidden is set, the cat is currently not on screen.
 * ========================================================================== */
#include "allycat.h"

/* Original: 0700 */
static void reset_cat_ticks(void)
{
    cat_ticks = 0;
    cat_frame_count = 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 070D  restart at the edge of the alley floor (also after losing a life)
 *  If cat_x is right of the screen center, it comes out from the right edge facing left.
 * ------------------------------------------------------------------------- */
void reset_cat(void)
{
    uint16_t x = 0;
    uint8_t dir = 1;

    if (cat_x >= 0xA0) {
        x = 0x128;
        dir = 0xFF;
    }
    cat_hdir = dir;
    cat_enter_steps = 3;
    cat_enter_delay = 0x0C;
    cat_x = x;
    cat_y = 0xB4;
    cat_foot_y = 0xE6;
    cat_scr = screen_offset(x, 0xB4);
    cat_save_size = 0x0B03;
    save_under_cat();
    cat_vdir = 0;
    cat_speed_x = 2;
    cat_vy = 1;
    cat_jump_delay = 0;
    cat_perch = 0;
    cat_standing = 0;
    cat_knocked_down = 0;
    cat_hidden = 0;
    joy_x = 0;
    joy_y = 0;
    exit_room = 0;
    cat_bounced = 0;
    cat_caught = 0;
    fishbowl_entered = 0;
    room_cleared = 0;
    on_trash_can = 0;
    reset_cat_ticks();
}

/* ---------------------------------------------------------------------------
 *  Original: 07A1  place the cat in a room (or the alley window it entered) - as falling
 * ------------------------------------------------------------------------- */
void place_cat(void)
{
    uint16_t x;
    uint8_t y;

    if (room == ROOM_ALLEY) {
        x = alley_cat_x;
        y = alley_cat_y;
    } else {
        y = room_cat_y(room);
        x = room_cat_x(room);
    }
    cat_x = x;
    cat_y = y;
    cat_foot_y = y + 0x32;
    cat_scr = screen_offset(x, y);
    cat_jump_sprite = cat_jump_sprites(4);
    cat_jump_size = cat_jump_sizes(4);
    cat_save_size = cat_jump_size;
    save_under_cat();
    cat_vdir = 1;
    cat_hdir = 0;
    cat_vy = 1;
    cat_vy_rate = 0x40;
    cat_jump_delay = (room == ROOM_LOVE) ? 0 : 0x0A;
    cat_perch = 0;
    cat_standing = 0;
    cat_knocked_down = 0;
    cat_hidden = 0;
    joy_x = 0;
    joy_y = 0;
    exit_room = 0;
    cat_bounced = 0;
    cat_caught = 0;
    fishbowl_entered = 0;
    room_cleared = 0;
    on_trash_can = 0;
    reset_cat_ticks();
    if (room == ROOM_FISHBOWL) {
        cat_vy = 0x10;
        cat_swim_accel = 0x10;
        air_ticks = (uint16_t)sys_ticks();
        cat_drowning = 0;
        bubble_rise = 5;
        bubble_delay = 1;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 0872  get knocked away by the broom etc. (toward the room's window)
 * ------------------------------------------------------------------------- */
void bounce_cat(void)
{
    uint16_t d;
    uint8_t a, b;

    music_pitch = 0x400;
    if (cat_bounced)
        return;
    cat_vy = 8;
    cat_vdir = (cat_y < room_exit_y) ? 1 : 0xFF;
    if (cat_x > room_exit_x) {
        d = (uint16_t)(cat_x - room_exit_x);
        cat_hdir = 0xFF;
    } else {
        d = (uint16_t)~(uint16_t)(cat_x - room_exit_x);
        cat_hdir = 1;
    }
    if (d >> 8)
        d = 0xFF;
    a = (uint8_t)~(uint8_t)d;           /* the closer, the harder */
    if (a < 0x30)
        a = 0x30;
    b = a >> 2;
    a -= b;
    cat_vy_rate = a;
    cat_speed_x = a >> 5;
    cat_standing = 0;
    hole_index = 0;
    cat_vy_frac = 1;
    cat_jump_delay = 0x10;
    cat_bounced = 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 0FC9  move horizontally.  1 if blocked by a wall (originally CF)
 * ------------------------------------------------------------------------- */
int move_cat_x(void)
{
    uint16_t x;

    cat_min_x = 8;
    cat_max_x = 0x123;
    if (room == ROOM_LOVE) {
        cat_min_x = 0x24;
        cat_max_x = 0x10F;
    }
    x = cat_x;
    if (cat_hdir == 0)
        return 0;
    if (cat_hdir == 1) {
        x += cat_speed_x;
        if (x >= cat_max_x) {
            cat_x = cat_max_x - 1;
            return 1;
        }
    } else {
        if (x < cat_speed_x || (x -= cat_speed_x) < cat_min_x) {
            cat_x = cat_min_x;
            return 1;
        }
    }
    cat_x = x;
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 1020  pick the walking sprite (gradually speeding up)
 * ------------------------------------------------------------------------- */
static uint16_t cat_walk_sprite(void)
{
    uint8_t f;

    if (cat_hdir != cat_prev_hdir)
        cat_speed_x = 2;
    if (cat_speed_x < 8) {
        cat_vy_frac--;
        if (!(cat_vy_frac & 3))
            cat_speed_x++;
    }
    f = cat_walk_frame + 1;
    if (f >= 6)
        f = 0;
    cat_walk_frame = f;
    if (cat_hdir == 0xFF)
        f += 6;
    return cat_walk_sprites(f);
}

/* ---------------------------------------------------------------------------
 *  Original: 0F87  entering from the screen edge: cut the sprite to show only steps words and
 *  build it in SCRATCH
 * ------------------------------------------------------------------------- */
static void clip_entering_cat(uint8_t steps, uint8_t dir)
{
    uint16_t size = 0x0B03 - steps;

    cat_sprite_size = size;
    if (dir != 0xFF) {
        cat_sprite += (uint16_t)(steps * 2);
        cat_x = 0;
    } else {
        cat_x = (uint16_t)(steps * 8 + 0x128);
    }
    extract_rows(SCRATCH, cat_sprite, 3, size);
    cat_sprite = SCRATCH;
}

/* ---------------------------------------------------------------------------
 *  Original: 1069  when idle - occasionally redraw with a different head and tail
 * ------------------------------------------------------------------------- */
static void cat_idle(void)
{
    cat_speed_x = 2;
    cat_vy_frac = 8;
    if (cat_save_size == 0x0C02) {
        cat_idle_count++;
        if (cat_idle_count & 7)
            return;
    }
    restore_under_cat();
    if (thrown_hits_cat())
        return;
    if (dog_catches_cat())
        return;
    ACTOR_BEGIN(0);
    draw_sprite_and(cat_scr, cat_idle_heads((random16() & 0x0E) >> 1), CAT_SAVE, 0x0602);
    cat_save_size = 0x0C02;
    draw_sprite_and(cat_scr + 0xF0, cat_idle_tails((random16() & 6) >> 1), CAT_SAVE + 0x18, 0x0602);
    ACTOR_END(0, cat_scr, cat_x, 0);
    cat_hidden = 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 10DD  start falling after being hit by a thrown object
 * ------------------------------------------------------------------------- */
void knock_down_cat(void)
{
    cat_standing = 0;
    cat_vdir = 1;
    cat_vy = 2;
    cat_vy_rate = 1;
    cat_vy_frac = 0xFF;
    cat_hdir = 0;
    cat_knocked_down = 1;
    cat_jump_sprite = cat_jump_sprites(1);
    cat_jump_size = cat_jump_sizes(1);
    cat_perch = 2;
}

/* Original: 1112  reset the save position to the current position and save the background */
void resave_cat(void)
{
    cat_scr = screen_offset(cat_x, cat_y);
    save_under_cat();
}

/* Original: 1124  save the background under the cat */
void save_under_cat(void)
{
    save_rect(CAT_SAVE, cat_scr, cat_save_size);
    cat_hidden = 0;
}

/* Original: 1145  draw the cat */
void draw_cat(void)
{
    cat_save_size = cat_sprite_size;
    cat_hidden = 0;
    ACTOR_BEGIN(0);
    draw_sprite_and(cat_scr, cat_sprite, CAT_SAVE, cat_sprite_size);
    ACTOR_END(0, cat_scr, cat_x, cat_sprite);
}

/* ---------------------------------------------------------------------------
 *  Original: 1166  the cat was hit (briefly show the bang sprite; if it was a hit, lose a life)
 * ------------------------------------------------------------------------- */
void cat_hit_flash(void)
{
    uint16_t x = cat_x;

    x = (x >= 0x0C) ? x - 0x0C : 0;
    if (x >= 0x10F)
        x = 0x10E;
    splat_scr = screen_offset(x, cat_y);
    draw_sprite(splat_scr, SPLAT_SPR, SCRATCH, 0x1205);
    cat_ticks_prev = (uint16_t)sys_ticks();
    hit_sound_phase = 0;
    hit_sound_step = 0;
    do {
        hit_sound();
    } while ((uint16_t)((uint16_t)sys_ticks() - cat_ticks_prev) < 10);
    speaker_off();
    cat_hidden = 0;
    blit(splat_scr, SCRATCH, 0x1205);
    if (thrown_is_deadly && lives)
        lives--;
}

/* Original: 11E3  erase the cat (restore the saved background) */
void restore_under_cat(void)
{
    blit(cat_scr, CAT_SAVE, cat_save_size);
}

/* ---------------------------------------------------------------------------
 *  Original: 08E5  move the cat (every loop iteration)
 * ------------------------------------------------------------------------- */
static void move_cat_swim(void);
static void move_cat_normal(void);

#ifdef CATVGA
static uint16_t swim_pit;       /* enhanced build: in-between steps in the fishbowl (timer value of the last step) */
static uint8_t swim_extra;
static uint16_t quick_tick;     /* enhanced build: tick in which a step was taken immediately after a key change */
static uint8_t air_steps;       /* enhanced build: steps since a jump started (while it can still turn diagonal) */
static uint8_t step_jx, step_jy;
#endif

void move_cat(void)
{
    uint16_t t = (uint16_t)sys_ticks(), n;

#ifdef CATVGA
    /* enhanced build: in the fishbowl, two more steps every 1/3 tick between ticks (measured with timer 0) */
    if (room == ROOM_FISHBOWL && t == cat_ticks && swim_extra < 2) {
        uint16_t now = pit_counter();
        if ((uint16_t)(swim_pit - now) >= 43000) {
            swim_pit = now;
            swim_extra++;
            move_cat_swim();
            return;
        }
    }
#endif
#ifdef CATVGA
    /* enhanced build: on the ground, when the keys change (standing to walking, turning, stopping, jumping), take
       one step right away without waiting for the next tick and vertical retrace (the original lagged by up to nearly two ticks) */
    /* if only up/down is pressed, do not jump yet; wait for left/right until this tick ends
       (diagonal jumps with two arrow keys: the two keys arrive a few ms apart) */
    if (t == cat_ticks && quick_tick != t && room != ROOM_FISHBOWL && cat_vdir == 0 &&
        (joy_x != step_jx || joy_y != step_jy) && (joy_y == 0 || joy_x != 0)) {
        quick_tick = t;
        cat_frame_count = 0;
        n = 0;
        goto step;
    }
#endif
    if (t == cat_ticks) {
        if (cat_frame_count == 0)
            return;
        if (--cat_frame_count)
            return;
        n = cat_frame_count;
    } else {
        n = 0x20;
        cat_frame_count = n;
    }
    /* up to 32 times per tick.  When not moving (and when swimming), only during vertical retrace */
#ifdef CATVGA
    if (room == ROOM_FISHBOWL || ((cat_vdir | cat_hdir) == 0 && joy_x == step_jx && joy_y == step_jy)) {
#else
    if (room == ROOM_FISHBOWL || (cat_vdir | cat_hdir) == 0) {
#endif
        if (!sys_in_retrace())
            return;
    }
#ifdef CATVGA
step:
    step_jx = joy_x;                    /* input seen by this step */
    step_jy = joy_y;
#endif
    cat_ticks = t;
    cat_ticks_prev = n;
#ifdef CATVGA
    swim_pit = pit_counter();
    swim_extra = 0;
#endif
    if (room == ROOM_MICE && hole_anim)
        return;
    if (room == ROOM_DOGS && cat_drinking)
        return;
    if (room != ROOM_FISHBOWL)
        move_cat_normal();
    else
        move_cat_swim();
}

/* ---------------------------------------------------------------------------
 *  Original: 0953  swimming in the fishbowl
 *  When the breath time runs out, the background turns blue/magenta/red as a warning, and later
 *  the cat drowns.  The breathing sprite at the surface (y<=3) resets the breath time.
 * ------------------------------------------------------------------------- */
static void move_cat_swim(void)
{
    int s = level * 2;
    uint16_t air = (uint16_t)(cat_ticks - air_ticks), sp, lim, n_swim;
    uint8_t a, y, vy, bg;

    if (air >= DW(AIR_BUBBLE_TIME + s)) {
        if (air >= DW(AIR_DROWN_TIME + s))
            cat_caught = 1;
        if (--bubble_delay == 0) {
            bubble_sound();
            bubble_delay = 6;
            a = bubble_rise;
            if (cat_y >= 0xB3 && a < 0xC8) {
                a += 0x1E;
                bubble_rise = a;
            }
            y = (cat_y >= a) ? cat_y - a : 0;
#ifdef CATVGA
            {
                /* enhanced build: erase the previous "GLUB" and draw a new one (the original did not erase, leaving several) */
                static uint16_t glub_scr;
                if (cat_drowning)
                    blit(glub_scr, SCRATCH, 0x0503);
                glub_scr = screen_offset(cat_x, y & 0xF8);
            }
#endif
            draw_sprite_and(screen_offset(cat_x, y & 0xF8), BUBBLE_SPR, SCRATCH, 0x0503);
        }
        cat_hdir = 0;
        cat_vdir = 1;
        cat_drowning = 1;
        cat_vy = 0x20;
        bios_set_color(0, 0);
        goto vertical;
    }

    bg = 0;
    if (air >= DW(AIR_WARN1_TIME + s)) {
        bg = 1;
        if (air >= DW(AIR_WARN2_TIME + s)) {
            bg = 5;
            if (air >= DW(AIR_WARN3_TIME + s))
                bg = 4;
        }
    }
    bios_set_color(0, bg);
    cat_prev_hdir = cat_hdir;
    cat_prev_vdir = cat_vdir;

    /* horizontal: holding the same direction speeds up, releasing slows down */
    a = joy_x;
    if (a == 0) {
        if (cat_swim_accel >= 0x10) {
            cat_swim_accel -= SWIM_DECEL;
            goto set_speed;
        }
    } else if (a == cat_hdir) {
        if (cat_swim_accel < 0x30)
            cat_swim_accel += 3;
        goto set_speed;
    }
    cat_hdir = a;
    cat_swim_accel = 0x20;
set_speed:
    sp = cat_swim_accel >> 3;
    lim = swim_max_speed(level);
    sp = SWIM_BOOST(sp);
    lim = SWIM_BOOST(lim);
    if (sp > lim)
        sp = lim;
    cat_speed_x = sp;
    move_cat_x();

    /* vertical */
    a = joy_y;
    if (a == 0) {
        a = 0xFF;                       /* floats up when keys are released */
        if (cat_vy >= 0x10) {
            cat_vy--;
            goto vertical;
        }
    } else if (a == cat_vdir) {
        if (cat_vy < 0x40)
            cat_vy += 4;
        goto vertical;
    }
    cat_vdir = a;
    cat_vy = 0x20;

vertical:
    y = cat_y;
    vy = SWIM_BOOST(cat_vy >> 4);
    if (vy > SWIM_BOOST(swim_max_vy(level)))
        vy = SWIM_BOOST(swim_max_vy(level));
    if (cat_vdir == 1) {
        y += vy;
        if (y >= 0xB4)
            y = 0xB3;
    } else if (cat_vdir != 0) {
        if (y < vy || (uint8_t)(y - vy) <= 3) {
            if (DW(SWIM_SPRITES + 0x12) == cat_sprite)
                air_ticks = cat_ticks;          /* breathing at the surface */
            y = 2;
        } else {
            y -= vy;
        }
    }
    cat_y = y;
    cat_new_scr = screen_offset(cat_x, y);

    /* pick the sprite */
    if (cat_drowning) {
        n_swim = 0x10;
    } else if (cat_hdir != cat_prev_hdir || cat_vdir != cat_prev_vdir) {
        n_swim = 0x18;
    } else {
        cat_swim_frame++;
        n_swim = cat_swim_frame;
        if ((joy_x | joy_y) == 0)
            n_swim = (n_swim & 0xFF00) | ((uint8_t)n_swim >> 1);
        if ((cat_y >= 0xB3 && cat_vdir == 1) ||
            !((cat_y <= 4 && joy_y != 0) || (uint16_t)(cat_vy >> 1) >= cat_swim_accel)) {
            if (cat_hdir != 0) {
                n_swim &= 6;
                if (cat_hdir != 1)
                    n_swim |= 8;
                goto chosen;
            }
        }
        n_swim = (n_swim & 2) | 0x10;
        if (cat_vdir == 1)
            n_swim += 4;
    }
chosen:
    cat_sprite = DW(SWIM_SPRITES + n_swim);
    cat_sprite_size = DW(SWIM_SIZES + n_swim);
    if (cat_y <= 8) {
        /* at the surface, rest a little in step with vertical retrace */
        while (sys_in_retrace())
            ;
        while (!sys_in_retrace())
            ;
        sys_cpu_loop(1000);
    }
    restore_under_cat();
    cat_scr = cat_new_scr;
    draw_cat();
    if (fish_touch())
        draw_cat();
}

/* ---------------------------------------------------------------------------
 *  Original: 0BAC  move the cat in the alley and rooms
 * ------------------------------------------------------------------------- */
static void move_cat_normal(void)
{
    uint8_t a, bl, bh, sy;
    uint16_t sprite, size, sel;

    if (thrown_hits_cat())
        return;
    if (dog_has_cat)
        return;

    /* ---- entering from the screen edge ---- */
    if (cat_enter_steps) {
        if (cat_enter_delay) {
            if (dog_running == 0)
                cat_enter_delay--;
            return;
        }
        if (--cat_enter_steps == 0) {
            cat_speed_x = 8;
            move_cat_x();
            goto check_standing;
        }
        cat_sprite = cat_walk_sprite();
        clip_entering_cat(cat_enter_steps, cat_hdir);
        if (cat_enter_steps != 2)
            restore_under_cat();
        if (thrown_hits_cat())
            return;
        if (dog_catches_cat())
            return;
        cat_scr = screen_offset(cat_x, cat_y);
        /* enhanced build: when entering from the left, the visible part is the right piece of the body - report the body's
           true position so it slides out smoothly (from the right, the drawn position is the body position) */
        ACTOR_SHIFT(cat_hdir == 0xFF ? 0 : -(int)cat_enter_steps * 8);
        draw_cat();
        return;
    }

check_standing:
    if (cat_standing >= 1) {
        if (cat_standing == 1) {
            /* just landed: sitting sprite */
            cat_standing++;
            cat_speed_x = 6;
            cat_new_scr = screen_offset(cat_x, cat_y);
            restore_under_cat();
            if (thrown_hits_cat())
                return;
            if (dog_catches_cat())
                return;
            cat_scr = cat_new_scr;
            cat_sprite_size = 0x0E03;
            cat_sprite = SPR_CAT_CROUCH;
            draw_cat();
        }
        if (joy_y == 0)
            return;
        goto start_move;
    }

    if (cat_vdir == 0)
        goto on_ground;

    /* ---- in the air ---- */
#ifdef CATVGA
    /* enhanced build: if left/right arrives right after a jump in place (within three steps), turn it diagonal
       (pressing two arrow keys a few ms apart used to jump only in the up/down direction that arrived first) */
    if (air_steps < 3 && cat_hdir == 0 && joy_x != 0 && !cat_knocked_down && !cat_bounced) {
        bl = (uint8_t)((joy_x + 1) << 1);
        if (cat_vdir != 0xFF)
            bl += 6;
        cat_hdir = joy_x;
        cat_jump_sprite = cat_jump_sprites(bl / 2);
        cat_jump_size = cat_jump_sizes(bl / 2);
    }
    if (air_steps < 0xFF)
        air_steps++;
#endif
    if (move_cat_x()) {
        /* hits a wall and falls */
        cat_hdir = 0;
        cat_vy = 2;
        cat_vdir = 1;
        cat_jump_delay = 0;
    } else {
        a = cat_vy_frac;
        cat_vy_frac -= cat_vy_rate;
        if (a < cat_vy_rate) {
            if (cat_vdir == 1) {
                if (cat_vy < 4)
                    cat_vy++;
            } else if (cat_vy > 1) {
                cat_vy--;
            } else {
                cat_vdir = 1;
            }
        }
    }

    if (cat_knocked_down == 0) {
        if (cat_jump_delay && --cat_jump_delay)
            goto fall;
        if (cat_vdir == 1 && find_support()) {
            a = cat_foot_y;
            goto landed;
        }
    }
fall:
    a = cat_foot_y;
    if (cat_vdir != 1) {
        if (a < cat_vy) {
            a = 0;
            cat_vdir = 1;
            cat_vy = 1;
        } else {
            a -= cat_vy;
        }
        goto new_y;
    }
    a += cat_vy;
    if (a <= 0xE6)
        goto new_y;
    if (room == ROOM_LOVE) {
        if (a < 0xF8)
            goto new_y;
        a = 0xF8;
        exit_room = 1;                  /* falling to the love room floor leaves the room */
        goto new_y;
    }
    a = 0xE6;
    cat_perch = 0;
landed:
    cat_vdir = 0;
    cat_bounced = 0;
    cat_speed_x = 2;
    cat_jump_delay = 0;
    cat_knocked_down = 0;
    if (cat_standing)
        land_sound();

new_y:
    cat_foot_y = a;
    cat_y = (a >= 0x32) ? a - 0x32 : 0;
    cat_new_scr = screen_offset(cat_x, cat_y);
    if (cat_hidden == 0)
        restore_under_cat();
    if (thrown_hits_cat() || dog_catches_cat()) {
        cat_hidden = 1;
        return;
    }
    cat_scr = cat_new_scr;
    if (cat_bounced) {
        cat_bounce_frame += 2;
        sel = cat_bounce_frame & 0x0E;
        sprite = DW(CAT_BOUNCE_SPRITES + sel);
        size = DW(CAT_BOUNCE_SIZES + sel);
    } else {
        sprite = cat_jump_sprite;
        size = cat_jump_size;
    }
    cat_sprite = sprite;
    cat_sprite_size = size;

    /* if it sticks out above the screen, cut off the top lines */
    if (cat_foot_y < 0x32) {
        a = 0x32 - cat_foot_y;
        sys_cpu_loop(0x168);
        bh = size >> 8;
        bl = (uint8_t)size;
        if (bh <= a) {
            cat_hidden = 1;
            return;
        }
        bh -= a;
        cat_sprite_size = (uint16_t)((bh << 8) | bl);
        cat_sprite = (uint16_t)(a * (uint8_t)(bl << 1)) + cat_jump_sprite;
        goto draw;
    }

    /* if it sticks out below the floor, cut off the bottom lines */
    if (room == ROOM_LOVE) {
        if (cat_y < 0xBB)
            goto draw;
        sy = cat_y - 0xBB;
    } else {
        if (cat_perch != 2 || cat_y < 0x5E)
            goto draw;
        sy = cat_y - 0x5E;
    }
    bh = size >> 8;
    if (bh <= sy) {
        if (room == ROOM_LOVE) {
            exit_room = 1;
            return;
        }
        reset_cat();                    /* fell behind the fence */
        fall_sound();
        return;
    }
    cat_sprite_size = (uint16_t)(((bh - sy) << 8) | (uint8_t)size);
    cat_vy = 2;
draw:
    draw_cat();
    return;

on_ground:
    /* ---- standing or leaning ---- */
    if (room == ROOM_LOVE || cat_y < 0xB4) {
        if (!find_support()) {
            cat_hdir = 0;
            cat_vdir = 1;
            goto jump_up_or_fall;           /* nothing under the feet: fall */
        }
        if (room == ROOM_ALLEY) {
            if (!popper_hits_cat()) {
                cat_popped = 0;
            } else {
                if (cat_popped == 0)
                    popper_sound();
                joy_y = 1;
                cat_popped = 1;
                a = random16() & 1;
                joy_x = a ? a : 0xFF;
            }
        }
    }

start_move:
    cat_prev_hdir = cat_hdir;
    cat_hdir = joy_x;
    cat_vdir = joy_y;
    if (cat_vdir == 0)
        goto walk;
    if (cat_vdir == 1) {
        if (cat_y >= 0xB4) {
            cat_vdir = 0;
            cat_bounced = 0;
            joy_y = 0;
            goto walk;
        }
jump_up_or_fall:
        /* down: jump off the platform */
        bh = 1;
        a = 0x20;
        cat_jump_delay = 8;
        if (cat_perch == 1)
            cat_perch = 0;
    } else {
        /* jump up: the faster the run, the higher */
        cat_jump_delay = 0;
        bl = (uint8_t)cat_speed_x;
        if (bl > 2)
            cat_speed_x = (cat_speed_x & 0xFF00) | (uint8_t)(bl - 2);
        bh = 8;
        a = (uint8_t)((bl ^ 0x0F) << 4);
        if (cat_perch == 1)
            cat_perch++;
    }
    cat_vy_rate = a;
    cat_vy = bh;
    cat_vy_frac = 1;
    cat_standing = 0;
#ifdef CATVGA
    air_steps = 0;
#endif
    bl = (uint8_t)((cat_hdir + 1) << 1);
    if (cat_vdir != 0xFF)
        bl += 6;
    cat_jump_sprite = cat_jump_sprites(bl / 2);
    cat_jump_size = cat_jump_sizes(bl / 2);
    hole_index = 0;
    if (on_trash_can)
        leave_trash_can();
    return;

walk:
    if (room != ROOM_ALLEY && room != ROOM_LOVE)
        make_footprint();
    move_cat_x();
    cat_new_scr = screen_offset(cat_x, cat_y);
    if ((cat_hdir | cat_vdir) == 0) {
        cat_idle();
        return;
    }
    cat_sprite = cat_walk_sprite();
    restore_under_cat();
    if (thrown_hits_cat())
        return;
    if (dog_catches_cat())
        return;
    cat_scr = cat_new_scr;
    cat_sprite_size = 0x0B03;
    draw_cat();
}

/* ---------------------------------------------------------------------------
 *  Original: 1608  is there something to land on while falling (1 if so, adjusts the position)
 * ------------------------------------------------------------------------- */
int find_support(void)
{
    uint8_t y;

    if (room == ROOM_LOVE)
        return love_find_support();
    if (room != ROOM_ALLEY)
        return room_find_support();
    y = cat_y & 0xF8;
    if (y != 0x60) {
        if (land_on_trash_can())
            return 1;
        return cat_land_on_line();
    }
    /* on the fence */
    if (cat_perch >= 2)
        return 0;
    cat_y = y;
    cat_foot_y = y + 0x32;
    if (cat_perch != 1) {
        cat_perch = 1;
        perch_ticks = (uint16_t)sys_ticks();
    }
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 15D0  pick a trash can (different from the previous one) -> x, y
 * ------------------------------------------------------------------------- */
uint16_t pick_trash_can(uint8_t *y)
{
    uint8_t n = trash_count(level), i;
    uint8_t v;

    do {
        do {
            i = random16() & 7;
        } while (i > n);
        i += trash_first(level);
    } while (i == last_trash_can);
    last_trash_can = i;
    v = trash_can(i);
    *y = (v & 0x80) ? 0x88 : 0x90;
    return (uint16_t)((v & 0x7F) * 4);
}

/* ---------------------------------------------------------------------------
 *  Original: 1657  land on a trash can lid
 *  Trash can table: low 7 bits = x/4, top bit = tall can (top 88h) / short can (90h)
 * ------------------------------------------------------------------------- */
int land_on_trash_can(void)
{
    uint8_t foot = (cat_y + 2) & 0xF8, top, v;
    int i = trash_first(level);
    uint16_t x;

    for (;;) {
        v = trash_can(i);
        if (v == 0) {
            on_trash_can = 0;
            return 0;
        }
        i++;
        top = (v & 0x80) ? 0x88 : 0x90;
        if (foot != top)
            continue;
        x = (uint16_t)((v & 0x7F) * 4);
        if ((cat_x & 0xFFF8) < x)
            continue;
        if ((uint16_t)((cat_x - 0x0F) & 0xFFF8) > x)
            continue;
        top -= 2;
        cat_y = top;
        cat_foot_y = top + 0x32;
        if (on_trash_can == 0) {
            on_trash_can = 1;
            trash_can_sound();
        }
        return 1;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 16C6  things to land on in a room (exit, room 3 bookshelf, per-room platform table)
 * ------------------------------------------------------------------------- */
int room_find_support(void)
{
    uint8_t foot, py;
    int i;
    uint16_t px, dx;

    hole_index = 0;
    if (cat_vdir == 1) {
        if (rects_overlap(room_exit_x - 4, 0x0C, room_exit_y - 8, 0x10,
                          cat_x, 0x18, cat_y, 0x0E)) {
            exit_room = 1;              /* reached the exit (window) */
            return 0;
        }
    }
    if (room == ROOM_SPIDER && spider_shelf_support()) {
        cat_standing = 1;
        return 1;
    }
    foot = cat_y & 0xF8;
    i = room_plat_first(room);
    for (;;) {
        py = plat_y(i);
        if (py == 0)
            return 0;
        plat_stand_tmp = plat_stand(i);
        plat_w_tmp = plat_w(i);
        px = plat_x(i);
        i++;
        if (foot != py)
            continue;
        if ((cat_x & 0xFFF8) < px)
            continue;
        dx = (cat_x >= plat_w_tmp) ? cat_x - plat_w_tmp : 0;
        if ((dx & 0xFFFC) > px)
            continue;
        break;
    }
    cat_y = py;
    cat_foot_y = py + 0x32;
    cat_standing = plat_stand_tmp;
    if (plat_stand_tmp)
        cat_x &= 0xFFFC;
    if (room == ROOM_MICE) {
        i--;
        if (i >= 0x27 && i - 0x27 < 0x10)
            hole_index = (uint8_t)(i - 0x27 + 1);
    }
    return 1;
}
