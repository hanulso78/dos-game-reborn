/* ============================================================================
 *  cheese.c  -  Room 4: mouse holes in a big cheese
 * ----------------------------------------------------------------------------
 *  Original code 3E90..433F.
 *
 *  The cheese has 16 holes; when the cat stands on a hole's ledge and presses the button (Alt),
 *  it goes into the hole and comes out of its paired hole (hole_link).
 *  Four mice go in and out of the holes; catch them while they are out.
 *  Catching all four clears the room.
 * ========================================================================== */
#include "allycat.h"

/* Original: 4065  did the broom touch the cat */
static int broom_on_cat(void)
{
    return rects_overlap(broom_x, 0x10, broom_y, 0x1E, cat_x, 0x18, cat_y, 0x0E);
}

/* ---------------------------------------------------------------------------
 *  Original: 3E90  going into / coming out of a hole
 *  hole_anim decreases by 2 from 0E.  At 8 or above the entry hole, below that the exit
 *  hole gets its sprite redrawn, at which point the cat is moved to the exit hole's ledge.
 * ------------------------------------------------------------------------- */
void cat_in_hole(void)
{
    uint16_t t, dst, ofs;
    int in, out;

    if (hole_anim) {
        t = (uint16_t)sys_ticks();
        if (t == hole_ticks)
            return;
        goto animate;
    }
    if (cat_bounced || fire || hole_index == 0)
        return;
    if (broom_on_cat())
        return;
    t = (uint16_t)sys_ticks();
    if ((uint16_t)(t - hole_delay_ticks) < 0x0C)
        return;
    hole_delay_ticks = t;
    cat_standing = 0;
    in = hole_index - 1;
    hole_in_scr = DW(HOLE_LIST_DST + in * 4);
    hole_in_ofs = (in < 3) ? 0x80 : 0;
    out = hole_link(in);
    hole_out_scr = DW(HOLE_LIST_DST + out * 4);
    hole_out_ofs = (out < 3) ? 0x80 : 0;
    hole_out_y = plat_y(0x27 + out);
    hole_out_x = plat_x(0x27 + out) + 8;
    restore_under_cat();
    hole_anim = 0x0E;
    fire = 0x10;

animate:
    if (dog_running == 0)
        erase_broom();
    hole_anim -= 2;
    if (hole_anim >= 8) {
        dst = hole_in_scr;
        ofs = hole_in_ofs;
    } else {
        dst = hole_out_scr;
        cat_y = hole_out_y;
        cat_foot_y = hole_out_y + 0x32;
        cat_x = hole_out_x;
        ofs = hole_out_ofs;
    }
    blit(dst, (uint16_t)(ofs + DW(HOLE_ANIM_SPRITES + hole_anim)), 0x1002);
    if (dog_running == 0)
        draw_broom();
    hole_ticks = (uint16_t)sys_ticks();
    if (hole_anim == 0)
        resave_cat();
}

/* ---------------------------------------------------------------------------
 *  Original: 3F9E  draw the cheese and holes, pair up the holes
 * ------------------------------------------------------------------------- */
void draw_cheese(void)
{
    int n, col;
    uint16_t spr;
    uint8_t r;
    int i, k;

    hole_index = 0;
    hole_anim = 0;
    cheese_row_scr = 0x0506;
    for (cheese_row = 0; cheese_row < 0x11; cheese_row++) {
        n = cheese_row_len(cheese_row);
        for (col = 0; n; n--, col += 2) {
            spr = CHEESE_SPR;
            r = (uint8_t)random16();
            if (r <= 0x30)
                spr = (r & 4) ? CHEESE_BUMP_SPR : CHEESE_PIT_SPR;
            blit((uint16_t)(cheese_row_scr + col), spr, 0x0801);
        }
        cheese_row_scr += 0x140;
    }
    draw_list(0x3C22, 0);
    draw_list(0x3C3E, 0);
    draw_list(0x3C9A, 0);
    draw_list(HOLE_LIST, 0);
    draw_sprite_and(0x08EC, 0x3CAA, SCRATCH, 0x0102);

    k = (level & 3) * 8;
    for (i = 0; i < 0x10; i += 2, k++) {
        r = hole_pairs(k);
        hole_link(i) = r >> 4;
        DB(0x3CF3 + i) = 0;
        hole_link(i + 1) = r & 0x0F;
        DB(0x3CF4 + i) = 0;
    }
}

/* ============================================================================
 *  Four mice
 *      m4_timer  14h or more: in the hole / 13h,12h: coming out / 11h..2: out and moving /
 *                1, 0: going in.  At 0, move to another hole.
 * ========================================================================== */

/* Original: 42B4  move the mouse to its hole ledge position */
static void mouse_to_hole(int m)
{
    int h = m4_hole(m);
    uint8_t lift = (h >= 3) ? 0x0A : 0;

    m4_y(m) = (uint8_t)(plat_y(0x27 + h) - lift + 3);
    m4_x(m) = plat_x(0x27 + h) + 8;
}

/* Original: 42DB  did the mouse touch the cat */
static int mouse4_touches_cat(int m)
{
    return rects_overlap(m4_x(m), 0x10, m4_y(m), 0x0C, cat_x, 0x18, cat_y, 0x0E);
}

/* Original: 42FC  did the mouse touch the broom */
static int mouse4_touches_broom(int m)
{
    return rects_overlap(m4_x(m), 0x10, m4_y(m), 0x0C, broom_x, 0x10, broom_y, 0x1E);
}

/* Original: 431C  is the mouse-cat distance (horizontal+vertical) less than limit */
static int mouse4_near_cat(int m, uint16_t limit)
{
    uint16_t dx = (uint16_t)(m4_x(m) - cat_x);
    uint8_t dy = (uint8_t)(m4_y(m) - cat_y);

    if (m4_x(m) < cat_x)
        dx = ~dx;
    if (m4_y(m) < cat_y)
        dy = ~dy;
    return (uint16_t)(dx + dy) < limit;
}

/* ---------------------------------------------------------------------------
 *  Original: 4277  new hole for mouse m (not shared with another mouse, as far from the cat as possible)
 * ------------------------------------------------------------------------- */
static void pick_mouse_hole(int m)
{
    uint16_t r;
    int o;

    m4_tries = 0x20;
    for (;;) {
retry:
        r = random16() & 0x0F;
        for (o = 0; o < 4; o++)
            if (o != m && r == m4_hole(o))
                goto retry;
        m4_hole(m) = r;
        mouse_to_hole(m);
        if (m4_tries == 0 || !mouse4_near_cat(m, 0x32))
            return;
        m4_tries--;
    }
}

/* Original: 4254  erase the mouse */
static void erase_mouse4(void)
{
    int m = m4_turn;

    if (m4_hidden(m) == 0)
        blit(m4_scr(m), m4_save(m), 0x0C02);
}

/* Original: 4090 */
void reset_cheese_mice(void)
{
    int n, m;

    for (n = 4; n > 0; n--) {
        m = n - 1;
        m4_hidden(m) = 1;
        m4_caught(m) = 0;
        pick_mouse_hole(m);
        m4_timer(m) = (uint8_t)((random16() & 0x0F) + 0x14);
    }
    m4_turn = 0;
    mice4_left = 4;
}

/* ---------------------------------------------------------------------------
 *  Original: 40C2  move the mice (two per tick)
 * ------------------------------------------------------------------------- */
void move_cheese_mice(void)
{
    uint16_t t = (uint16_t)sys_ticks(), spr;
    int m;
    uint8_t a, add;

    if (t == m4_ticks)
        return;
    m = ++m4_turn;
    if (m > 2) {
        if (m < 4)
            goto go;
        m = 0;
        m4_turn = 0;
    }
    m4_ticks = t;
go:
    if (m4_caught(m))
        return;
    if (mouse4_touches_cat(m))
        goto touched;
    if (mouse4_touches_broom(m))
        return;
    if (m4_timer(m) == 0) {
        pick_mouse_hole(m);
        m4_timer(m) = (uint8_t)((random16() & 7) + 0x14);
    }
    m4_timer(m)--;
    if (!mouse4_touches_cat(m))
        goto move;

touched:
    if (m4_hidden(m) || m4_timer(m) >= 0x14)
        return;
    /* caught */
    restore_under_cat();
    erase_mouse4();
    m = m4_turn;
    m4_caught(m) = 1;
    save_under_cat();
    cat_standing = 0;
    if (--mice4_left == 0)
        room_cleared = 1;
    draw_sprite_and((uint16_t)(((uint8_t)(4 - mice4_left) << 2) + 0x51), MOUSE4_SPR,
                    SCRATCH, 0x0C02);
    start_effect(0x3E8, 0x2EE);
    return;

move:
    mouse_to_hole(m);
    if (mouse4_near_cat(m, m4_near(level)) && m4_timer(m) >= 2) {
        /* hide if the cat is close */
        a = 1;
        if (m4_timer(m) <= 0x11 || m4_timer(m) < 0x14) {
            if (m4_timer(m) > 0x11)
                a = 0;
            m4_timer(m) = a;
        }
    }
    a = m4_timer(m);
    if (a <= 1) {
        add = (m4_hole(m) < 3) ? 3 : 1;
        m4_y(m) += add;
        spr = (m4_timer(m) >= 1) ? MOUSE4_SPR + 0x60 : MOUSE4_SPR + 0x90;
    } else if (a < 0x12) {
        spr = DW(MOUSE4_WALK + (((a << 1) & 2)));
    } else {
        add = (m4_hole(m) < 3) ? 3 : 1;
        m4_y(m) += add;
        if (m4_timer(m) < 0x13)
            spr = MOUSE4_SPR + 0x60;
        else if (m4_timer(m) == 0x13)
            spr = MOUSE4_SPR + 0x90;
        else
            spr = 0;
    }
    m4_sprite = spr;
    m4_new_scr = screen_offset(m4_x(m), m4_y(m));
    erase_mouse4();
    m = m4_turn;
    if (mouse4_touches_broom(m))
        return;
    if (m4_sprite == 0) {
        m4_hidden(m) = 1;
        return;
    }
    m4_hidden(m) = 0;
    m4_scr(m) = m4_new_scr;
    ACTOR_BEGIN(5 + m);
    draw_sprite_and(m4_new_scr, m4_sprite, m4_save(m), 0x0C02);
    ACTOR_END(5 + m, m4_new_scr, m4_x(m), m4_sprite);
}
