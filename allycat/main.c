/* ============================================================================
 *  main.c  -  Program main, room selection, per-room loops, hotkeys, input
 * ----------------------------------------------------------------------------
 *  Original code segment 0000..049F (main and the 7 rooms), 1200..13A9 (input, hotkeys),
 *  13AA..13E7 (machine type, key table init), 5C60 (color display check).
 *
 *  Game flow
 *      Title -> (first time only) joystick/difficulty menu -> alley
 *      When the cat jumps into a window in the alley, a room is picked and entered.
 *      After finishing the room's task (room_cleared), points are awarded and the cat returns to the alley,
 *      and the next window entered leads to the love room (7).  Reaching the female cat at the
 *      top of the love room ends one level.
 * ========================================================================== */
#include "allycat.h"

static int room_fishbowl_table(void);
static int room_love(void);
static int room_dogs(void);
static int room_birdcage(void);
static int room_mice(void);
static int room_spider(void);

/* ---------------------------------------------------------------------------
 *  Original: 0000  program start
 * ------------------------------------------------------------------------- */
void game_main(void)
{
    uint16_t r;
    uint8_t pick;
    int result;

    check_color_display();
    machine_model = sys_machine_model();
    crt_hpos = 4;
    skill = 0;
    use_joystick = 0;
    sys_install_keyboard();
    reset_keys();
    esc_key_count = key_count + 0x240;
    bios_set_mode4();
    crt_hpos = 6;                               /* 6 unless PCjr */
    bios_set_color(1, 1);                       /* palette 1 (cyan/magenta/white) */
    unused_416 = 0;
    room = ROOM_ALLEY;
    set_room_palette();
    cga_color_select_out(0x20);                 /* palette 1, dark colors */
    random_seed();
    clear_high_score();
    clear_score();
    menu_done = 0;
    last_room = last_room2 = 0xFFFF;
    sound_on = 0xFF;

new_game_title:
    update_high_score();
    level = 0;
    room = ROOM_ALLEY;
    set_room_palette();
    speaker_off();
    ACTOR_TITLE(1);
    title_screen();
    ACTOR_TITLE(0);
    speaker_off();
    if (menu_done)
        goto start_game;

show_menu:
    speaker_off();
    options_menu();
    menu_done = 1;

start_game:
    level = skill;
    lives = 3;
    clear_score();
    room = ROOM_ALLEY;
    set_room_palette();
    speaker_off();
    chased_out_frame = 0;
    level_start_ticks = (uint16_t)sys_ticks();
    rooms_won = 0;
    love_room_next = 0;
    back_from_room = 0;
    menu_req = 0;
    restart_req = 0;
    speaker_off();

alley:
    if (lives == 0)
        goto new_game_title;
    if (restart_req)
        goto start_game;
    if (menu_req)
        goto show_menu;

    /* ---- Alley ---- */
    draw_alley();
    draw_window_decor();
    lives_shown = 0xFF;
    speaker_off();
    room = ROOM_ALLEY;
    if (back_from_room) {
        place_cat();                            /* at the window it entered */
        cat_perch = 2;
        cat_vy = 1;
        cat_vy_rate = 0x20;
    } else {
        cat_x = 0;
        reset_cat();
    }
    reset_dog();
    reset_thrower();
    reset_popper();
    reset_line_mice();
    draw_high_score();
    draw_score();
    reset_music();

    for (;;) {
        if (lives == 0)
            goto new_game_title;
        check_hotkeys();
        if (menu_req)
            goto show_menu;
        if (restart_req)
            goto start_game;
        read_input();
        move_cat();
        move_dog();
        if (dog_has_cat == 0) {
            /* when the dog is not chasing, the rest only once every four times */
            frame_div++;
            if (frame_div & 3)
                continue;
        }
        play_music();
        scroll_clotheslines();
        window_thrower();
        move_thrown();
        move_popper();
        move_line_mice();
        draw_lives();
        if (exit_room)
            break;
    }
    if (lives == 0)
        goto new_game_title;

    /* ---- Entered a window: pick a room ---- */
    room_start_ticks = (uint16_t)sys_ticks();
    alley_cat_x = cat_x;
    alley_cat_y = cat_y;
    back_from_room = 1;
#ifdef CATVGA
    if (warp_target) {                          /* room chosen with Alt+1..7 */
        room = warp_target;
        warp_target = 0;
        love_room_next = 0;
        last_room2 = last_room;
        last_room = room;
        goto enter;
    }
#endif
    if (love_room_next) {
        love_room_next = 0;
        room = ROOM_LOVE;
        goto enter;
    }
    for (;;) {
        r = random16();
        if ((r & 0xA0) && (level & 3) != 3) {
            /* decide by window height */
            pick = room_by_window((level & 3) * 4 + (r & 3));
        } else {
            do {
                r = random16();
            } while ((r & 7) >= 5);
            pick = random_room(r & 7);
        }
        /* pick again if it is the same room as either of the last two */
        if (pick != last_room || pick != last_room2)
            break;
    }
    room = pick;
    last_room2 = last_room;
    last_room = pick;

enter:
    prev_room = 0;
    switch (room) {
    case 2:  result = room_fishbowl();       break;
    case 3:  result = room_spider();         break;
    case 4:  result = room_mice();           break;
    case 5:  result = room_birdcage();       break;
    case 6:  result = room_dogs();           break;
    case 7:  result = room_love();           break;
    default: result = room_fishbowl_table(); break;     /* 0, 1 */
    }
    (void)result;

    /* ---- Left the room (originally 0427) ---- */
    if (restart_req)
        goto start_game;
    if (menu_req)
        goto show_menu;
    if (cat_caught)
        back_from_room = 0;
    prev_room = room;
    room = ROOM_ALLEY;
    room_transition();
    goto alley;
}

/* Has something happened that leaves the room */
#define QUIT_KEYS()     (menu_req | restart_req)

/* ---------------------------------------------------------------------------
 *  Original: 0260  room 7 - the love room (reach the female cat at the top)
 * ------------------------------------------------------------------------- */
static int room_love(void)
{
    room = ROOM_LOVE;
    room_transition();
    draw_room();
    place_cat();
    reset_dog();
    reset_broom();
    reset_arrow();
    reset_suitors();
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        move_cat();
        move_arrow();
        love_gift_touch();
        love_gift_drop();
        move_suitors();
    } while (!(exit_room | room_cleared | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 02AA  room 6 - sleeping dogs and food bowls
 * ------------------------------------------------------------------------- */
static int room_dogs(void)
{
    room = ROOM_DOGS;
    room_transition();
    draw_room();
    place_cat();
    reset_broom();
    reset_dog();
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        dogs_cat_drink();
        dogs_wake();
        move_cat();
        if (dog_has_cat)
            move_dog();
        else
            move_broom();
    } while (!(exit_room | cat_caught | room_cleared | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 02FE  room 5 - birdcage
 * ------------------------------------------------------------------------- */
static int room_birdcage(void)
{
    room = ROOM_BIRDCAGE;
    room_transition();
    draw_room();
    reset_birdcage();
    place_cat();
    reset_broom();
    reset_dog();
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        move_birdcage();
        move_bird();
        move_cat();
        move_broom();
        move_dog();
    } while (!(cat_caught | room_cleared | exit_room | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 0349  room 4 - mouse holes (cheese)
 * ------------------------------------------------------------------------- */
static int room_mice(void)
{
    room = ROOM_MICE;
    room_transition();
    draw_room();
    place_cat();
    reset_broom();
    reset_dog();
    reset_cheese_mice();
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        move_cat();
        cat_in_hole();
        move_cheese_mice();
        move_broom();
        move_dog();
    } while (!(cat_caught | room_cleared | exit_room | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 0394  room 3 - bookshelf and spider
 * ------------------------------------------------------------------------- */
static int room_spider(void)
{
    room = ROOM_SPIDER;
    room_transition();
    draw_room();
    place_cat();
    reset_broom();
    reset_dog();
    reset_shelf_targets();
    reset_spider();
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        move_cat();
        move_spider();
        touch_shelf_targets();
        move_broom();
        move_dog();
    } while (!(cat_caught | room_cleared | exit_room | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 03E2  room 1 - fishbowl on the table.  Jumping into the bowl goes straight to room 2.
 * ------------------------------------------------------------------------- */
static int room_fishbowl_table(void)
{
    room = ROOM_TABLE;
    room_transition();
    draw_room();
    place_cat();
    reset_broom();
    reset_dog();
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        move_cat();
        move_broom();
        move_dog();
        fishbowl_splash();
        if (fishbowl_entered)
            return room_fishbowl();
    } while (!(cat_caught | exit_room | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 0459  room 2 - inside the fishbowl (catching fish)
 * ------------------------------------------------------------------------- */
int room_fishbowl(void)
{
    room = ROOM_FISHBOWL;
    room_transition();
    draw_room();
    reset_fish();
    place_cat();
    dog_running = 0;
    dog_has_cat = 0;
    reset_music();
    do {
        check_hotkeys();
        read_input();
        play_music();
        move_cat();
        move_fish();
        move_waves();
    } while (!(cat_caught | room_cleared | QUIT_KEYS()));
    return 0;
}

/* ---------------------------------------------------------------------------
 *  Original: 1338  hotkeys (only on a new key press)
 *      Esc      pause            Ctrl-9  9 lives
 *      Ctrl-Y   to DOS           Ctrl-M  menu
 *      Ctrl-R   restart          Ctrl-S  sound on/off
 * ------------------------------------------------------------------------- */
#ifdef CATVGA
/* ---------------------------------------------------------------------------
 *  Enhanced build: Alt+1..7 goes straight to that room (the keyboard handler in sys_dos.c sets warp_room)
 *  In the alley it enters right away as if through a window; inside a room it first exits to the alley and then enters.
 * ------------------------------------------------------------------------- */
volatile int warp_room;
int warp_target;

static void check_warp(void)
{
    if (warp_room) {
        warp_target = warp_room;
        warp_room = 0;
    }
    if (!warp_target || exit_room || lives == 0)
        return;
    if (room != ROOM_ALLEY) {
        exit_room = 1;                          /* first out to the alley */
        return;
    }
    exit_room = 1;                              /* as if entering through a window */
}
#endif

void check_hotkeys(void)
{
#ifdef CATVGA
    check_warp();
#endif
    if (key_count == last_key_count)
        return;
    last_key_count = key_count;
    if (KEY_DOWN(KEY_ESC)) {
        if (key_count != esc_key_count)
            pause_game();
        return;
    }
    if (!KEY_DOWN(KEY_CTRL))
        return;
    if (KEY_DOWN(KEY_9)) {
        lives = 9;
        return;
    }
    if (KEY_DOWN(KEY_Y)) {
        sys_remove_keyboard();
        sys_exit();
    }
    if (KEY_DOWN(KEY_M)) {
        menu_req = 0xFF;
        return;
    }
    if (KEY_DOWN(KEY_R)) {
        restart_req = 0xFF;
        return;
    }
    if (KEY_DOWN(KEY_S)) {
        sound_on = ~sound_on;
        if (sound_on == 0)
            speaker_off();
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 1200  read input (every 2 clock ticks)
 *      joy_x   -1 left, 0, 1 right             joy_y  -1 up, 0, 1 down
 *      fire    0 if pressed (Alt or joystick button)
 * ------------------------------------------------------------------------- */
void read_input(void)
{
    uint16_t t = (uint16_t)sys_ticks(), a, b;

#ifdef CATVGA
    /* enhanced build: the keyboard is read immediately on every call (the original read every 2 ticks, idling for the joystick read time) */
    if (use_joystick == 0) {
        input_ticks = t;
        read_keyboard_dirs();
        return;
    }
#endif
    if ((uint16_t)(t - input_ticks) < 2)
        return;
    input_ticks = t;
    if (use_joystick == 0) {
        read_keyboard_dirs();
        b = pit_counter();
        do {
            a = pit_counter();
        } while ((uint16_t)(a - b) < 0xF8ED);
        return;
    }
    read_joystick();
}

/* Original: 122E  joystick (game port 201h).  Times the one-shot release with timer 0 */
void read_joystick(void)
{
    uint8_t v;
    int cx = 0x7D0;

    fire = sys_in201() & 0x10;
    joy_pending = 3;
    joy_start = pit_counter();
    sys_out201();
    do {
        v = sys_in201();
        if (!(v & 1) && (joy_pending & 1)) {
            joy_pending &= 0xFE;
            joy_x = joystick_axis();
        }
        if (!(v & 2) && (joy_pending & 2)) {
            joy_pending &= 0xFD;
            joy_y = joystick_axis();
        }
        if (!(joy_pending & 3))
            return;
    } while (--cx && (uint16_t)(pit_counter() - joy_start) != 0x1964);
    if (joy_pending & 1)
        joy_x = 0xFF;
    if (joy_pending & 2)
        joy_y = 0xFF;
}

/* Original: 12A1  one axis: -1, 0, 1 from the time taken */
uint8_t joystick_axis(void)
{
    uint16_t d = (uint16_t)(pit_counter() - joy_start);

    if (d < 0xF5E6)
        return 1;
    if (d < 0xFAFA)
        return 0;
    return 0xFF;
}

/* ---------------------------------------------------------------------------
 *  Original: 12C1  direction keys -> joy_x, joy_y, fire
 *  Diagonal keys (PgUp, PgDn, End, Home) count for both directions.
 * ------------------------------------------------------------------------- */
void read_keyboard_dirs(void)
{
    uint8_t a;

    a = (key_state(KEY_DOWN_ARROW) & key_state(KEY_PGDN) & key_state(KEY_END)) ^ 0x80;
    joy_y = a ? 1 : 0;
    a = (key_state(KEY_UP_ARROW) & key_state(KEY_PGUP) & key_state(KEY_HOME)) ^ 0x80;
    if (a)
        joy_y = 0xFF;
    a = (key_state(KEY_RIGHT_ARROW) & key_state(KEY_PGUP) & key_state(KEY_PGDN)) ^ 0x80;
    joy_x = a ? 1 : 0;
    a = (key_state(KEY_LEFT_ARROW) & key_state(KEY_END) & key_state(KEY_HOME)) ^ 0x80;
    if (a)
        joy_x = 0xFF;
    fire = key_state(KEY_ALT) >> 3;
}

/* Original: 13B7  timer 0 counter (16 bits, low byte read first) */
uint16_t pit_counter(void)
{
    uint16_t raw = sys_pit_counter_raw();          /* the byte read first is the high byte */
    return (uint16_t)((raw >> 8) | (raw << 8));
}

/* Original: 13E8  set the whole key table to "released" */
void reset_keys(void)
{
    int i;
    for (i = 0; i < KEY_COUNT; i++)
        DB(KEY_STATE + i) = 0x80;
    last_key_count = key_count - 0x70;
}

/* ---------------------------------------------------------------------------
 *  Original: 5C60  on a monochrome display, "please turn on the color display" (halts without a color card)
 *  This version is always VGA, so it does nothing.
 * ------------------------------------------------------------------------- */
void check_color_display(void)
{
}
