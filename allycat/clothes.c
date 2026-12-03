/* ============================================================================
 *  clothes.c  -  The three clotheslines in the alley
 * ----------------------------------------------------------------------------
 *  Original code 04A0..06FF, 17AD..1829, 2A80..2B23.
 *
 *  There are three clotheslines at the top of the screen (near rows y=08, 28, 48), and only one line
 *  at a time scrolls sideways one byte (4 pixels) at a time.  Lines 0 and 2 go right, line 1 goes left.
 *  Laundry pieces are prepared as 4-byte x 16-line sprites (data segment 04D7) and
 *  drawn one byte column at a time at the incoming edge.
 *
 *  So the cat can stand on the laundry, each line has a 40-bit (5-byte) map
 *  (line_bits, originally 1016).  One laundry piece = 2 bits (left half, right half).
 *  When a line scrolls, this map is shifted one bit too (the original rotated CF through rcr/rcl).
 *  When the line the cat is standing on scrolls, the cat is carried along.
 * ========================================================================== */
#include "allycat.h"

/* ---------------------------------------------------------------------------
 *  Original: 0658  may this line scroll
 *  Yes if the cat's feet are not at line height.  If they are at line height, only when it is standing
 *  on the line, and then cat_on_line is set so the cat moves along.
 *  (the original returned it in ZF: 1 = ZF)
 * ------------------------------------------------------------------------- */
static int line_can_scroll(int line)
{
    cat_on_line = 0;
    if (cat_foot_y < line_foot_min(line) || cat_foot_y >= line_foot_max(line))
        return 1;
    if (cat_standing < 1)
        return 0;
    cat_on_line = 1;
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 0633  push one laundry bit into the line map (bit = the original's CF)
 *  Lines scrolling right (0, 2) insert at the top bit of the first byte, the line scrolling
 *  left (1) at the low bit of the last byte, shifting the 5 bytes by one position.
 * ------------------------------------------------------------------------- */
static void push_line_bit(int bit)
{
    int i = line_bits_insert(active_line), n;
    uint8_t v;

    if (i == 9) {
        for (n = 0; n < 5; n++, i--) {
            v = line_bits(i);
            line_bits(i) = (uint8_t)((v << 1) | bit);
            bit = v >> 7;
        }
    } else {
        for (n = 0; n < 5; n++, i++) {
            v = line_bits(i);
            line_bits(i) = (uint8_t)((v >> 1) | (bit << 7));
            bit = v & 1;
        }
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 06DE  one half of a laundry piece (1 word x 8 lines, every other line) - 0 if none
 * ------------------------------------------------------------------------- */
static uint8_t make_half_item(uint16_t dst)
{
    uint16_t r = random16() & 6, src;
    int n;

    if ((uint8_t)r == 6)
        return 0;
    src = clothes_item_sprite(r / 2);
    for (n = 0; n < 8; n++) {
        ds_copy(dst, src, 2);
        src += 2;
        dst += 4;
    }
    return 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 067D  build one laundry piece -> CLOTHES_PIECE (2 words x 16 lines)
 *      chance   threshold per difficulty (originally bl)   rate  threshold per line (originally bh)
 *  Draws only the line (4444) on an empty background and hangs laundry when the random number exceeds the threshold.
 *  piece_bits = laundry hung (bit1 left half, bit0 right half)
 * ------------------------------------------------------------------------- */
static void make_clothes_piece(uint8_t chance, uint8_t rate)
{
    uint16_t dst = CLOTHES_PIECE, r;

    piece_bits = 0;
    ds_fill_word(dst, 0xAAAA, 0x20);
    ds_fill_word(dst + 4, 0x4444, 2);                   /* line */
    r = random16();
    if ((uint8_t)r < chance || (uint8_t)(r >> 8) <= rate)
        return;
    r = random16();
    if ((uint8_t)r < 0x18) {
        ds_copy(dst, CLOTHES_BIG_SPR, 0x40);            /* big laundry (blanket) */
        piece_bits = 3;
    } else if ((uint8_t)r < 0x60) {
        ds_copy(dst, CLOTHES_TOP_SPR, 0x20);            /* laundry wide only at the top */
        piece_bits = 3;
    } else {
        piece_bits = (uint8_t)(make_half_item(dst) << 1);
        piece_bits |= make_half_item(dst + 2);
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 04A0  scroll the clotheslines (every pass of the alley loop)
 * ------------------------------------------------------------------------- */
void scroll_clotheslines(void)
{
    uint16_t t, x, src, dst, col;
    int line, rows;
    uint8_t d;

    if (--line_scroll_delay)
        return;
    line_scroll_delay++;
    if (sys_in_retrace())
        return;
    if (cat_knocked_down || thrown_y)
        return;
    t = (uint16_t)sys_ticks();
    if (t == line_scroll_ticks)
        return;
    line_scroll_ticks = t;

    d = line_scroll_speed(level);
    if (cat_y <= 0x60)
        d >>= 2;                        /* faster if the cat is on it */
    line_scroll_delay = d;

    line = active_line;
    if (!line_can_scroll(line)) {
        /* the cat straddles the line so it cannot scroll: at a piece boundary switch to another line */
        if ((uint8_t)(line_column + line_column_step(line)) < 4)
            return;
        do {
            line = random16() & 3;
        } while (line == (active_line & 0xFF) || line == 3);
        goto new_line;
    }

    line_column += line_column_step(line);
    if (line_column < 4)
        goto scroll;
    /* one piece fully inserted: new piece (sometimes switch to another line) */
    if ((uint8_t)random16() > 0x40)
        goto new_piece;
    do {
        do {
            line = random16() & 3;
        } while (line == 3);
    } while (!line_can_scroll(line));

new_line:
    active_line = line;
new_piece:
    line_column = line_column_start(line);
    make_clothes_piece(clothes_rate(level), line_clothes_chance(line));
    if (active_line != 1) {
        /* insert the right half first so the left half leads */
        push_line_bit(piece_bits & 1);
        piece_bits >>= 1;
        push_line_bit(piece_bits & 1);
        piece_bits >>= 1;
    } else {
        push_line_bit((piece_bits >> 1) & 1);
        push_line_bit(piece_bits & 1);
        piece_bits >>= 1;
    }
    line = active_line;

scroll:
    if (cat_on_line) {
        /* the cat moves with the line */
        x = cat_x;
        if ((uint8_t)line == 1) {
            cat_scr--;
            if (x < 4 || (x -= 4) < 8)
                goto fall_off;
        } else {
            cat_scr++;
            x += 4;
            if (x >= 0x123)
                goto fall_off;
        }
        cat_x = x;
        goto move;
fall_off:
        cat_jump_delay = 0x11;
        cat_vdir = 1;
        cat_vy = 1;
        cat_vy_rate = 0x18;
        cat_speed_x = (cat_speed_x & 0xFF00) | 1;
        cat_standing = 0;
    }
move:
    line_entry = line_entry_offset(line);
    src = line_scroll_start(line);
    if (line == 1) {
        vram_move(src - 1, src, 0x27F, +1);
        vram_move(src + 0x2000 - 1, src + 0x2000, 0x280, +1);
        ACTOR_LINE_SCROLL(line, src, -1);       /* enhanced build: line strip smoothly 1 pixel at a time */
    } else {
        vram_move(src + 1, src, 0x27F, -1);
        vram_move(src + 0x2000 + 1, src + 0x2000, 0x280, -1);
        ACTOR_LINE_SCROLL(line, src - 0x27E, +1);  /* first byte of the strip (src is the last byte) */
    }
    /* enhanced build: a cat riding the line has its shape recaptured at the moved position (unchanged on other lines) */
    ACTOR_END(0, cat_scr, cat_x, cat_sprite);
    /* one column of the piece at the incoming edge */
    dst = line_entry;
    col = CLOTHES_PIECE + line_column;
    for (rows = 0; rows < 16; rows++) {
        vram_put(dst, col, 1);
        col += 4;
        dst ^= 0x2000;
        if (!(dst & 0x2000))
            dst += 0x50;
    }
}

/* ---------------------------------------------------------------------------
 *  Original: 2AC6  fill one line with 20 laundry pieces (when redrawing the alley)
 * ------------------------------------------------------------------------- */
static void fill_line(uint16_t dst, uint8_t rate, int bits_base)
{
    int k;

    for (alley_count = 0; alley_count < 20; alley_count++) {
        k = alley_count;
        make_clothes_piece(clothes_rate(level), rate);
        blit(dst, CLOTHES_PIECE, 0x1002);
        line_bits(bits_base + (k >> 2)) |= (uint8_t)(piece_bits << ((~k & 3) * 2));
        dst += 4;
    }
}

/* Original: 2A80  refill all three clotheslines */
void reset_clotheslines(void)
{
    int i;

    for (i = 15; i > 0; i--)
        line_bits(i - 1) = 0;
    fill_line(0x140, 0x80, 0);
    fill_line(0x640, 0x30, 5);
    fill_line(0xB40, 0x00, 10);
    line_column = 0x10;
    active_line = 0;
    line_scroll_delay = 1;
}

/* ---------------------------------------------------------------------------
 *  Original: 17AD  does the falling cat land on laundry (1 if so)
 *  When the cat's feet are at line height (08, 28, 48), checks the bit at the x position.
 *  If it is the line currently scrolling, x is corrected by the part of the piece still coming in.
 * ------------------------------------------------------------------------- */
int cat_land_on_line(void)
{
    uint8_t y = cat_y & 0xF8;
    uint16_t x, idx;
    int line;

    if (y == 0x08)
        line = 0;
    else if (y == 0x28)
        line = 1;
    else if (y == 0x48)
        line = 2;
    else
        return 0;

    x = cat_x;
    if (line == active_line && line_column <= 3) {
        if (line == 1)
            x -= (uint16_t)((line_column + 1) * 4);
        else
            x += (uint16_t)((4 - line_column) * 4);
    }
    idx = (uint16_t)(x + 10) >> 3;
    if (!(line_bits(line_bits_base(line) + (idx >> 3)) & (0x80 >> (idx & 7))))
        return 0;

    cat_y = y;
    cat_foot_y = y + 0x32;
    cat_x &= 0xFFF8;
    cat_standing = 1;
    return 1;
}
