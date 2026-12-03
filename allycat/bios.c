/* ============================================================================
 *  bios.c  -  Emulation of the BIOS video functions (int 10h) used by the original
 * ----------------------------------------------------------------------------
 *      AH=00h  mode 4 (320x200 4 colors)     -> bios_set_mode4
 *      AH=0Bh  background (BH=0) / palette (BH=1) -> bios_set_color
 *      AH=02h  cursor                        -> bios_set_cursor
 *      AH=0Eh  teletype (graphics screen, BL=color) -> bios_putc
 *
 *  CGA color select register (port 3D9h): bits 0-3 background, bit 4 bright, bit 5 palette.
 *  The BIOS remembers the last value written (0040:0066) and changes bits from there.
 *  The original first writes 20h directly to 3D9h to select the dark palette 1.
 * ========================================================================== */
#include <string.h>
#include "allycat.h"

uint8_t cga_color_select = 0x30;        /* actual value of port 3D9h */
static uint8_t bios_palette = 0x30;     /* value remembered by the BIOS (0040:0066) */
static uint8_t cursor_row, cursor_col;

void cga_color_select_out(uint8_t value)
{
    cga_color_select = value;
    sys_cga_port_changed();
}

void bios_set_mode4(void)
{
    memset(vram, 0, VRAM_SIZE);
#ifdef CATVGA
    {
        extern uint8_t vram_col[VRAM_SIZE * 4];
        memset(vram_col, 0, sizeof vram_col);
        actor_reset_all();
        vram_dirty_all();
    }
#endif
    vram_dirty = 1;
    bios_palette = 0x30;
    cursor_row = cursor_col = 0;
    cga_color_select_out(0x30);
}

#ifdef CATVGA
uint8_t text_col256;
#endif

void bios_set_color(uint8_t bh, uint8_t bl)
{
    uint8_t v = bios_palette;

    if (bh == 0)
        v = (uint8_t)((v & 0xE0) | (bl & 0x1F));
    else
        v = (uint8_t)((v & 0xDF) | ((bl & 1) ? 0x20 : 0));
    bios_palette = v;
    cga_color_select_out(v);
}

void bios_set_cursor(uint8_t row, uint8_t col)
{
    cursor_row = row;
    cursor_col = col;
}

/* One character at the cursor position (8x8 character cell) */
static void draw_char(uint8_t ch, uint8_t color)
{
    const uint8_t *glyph = sys_font8x8() + ch * 8;
    uint8_t c = color & 3;
    uint16_t off, row;
    int y, x;

    for (y = 0; y < 8; y++) {
        int py = cursor_row * 8 + y;
        off = (uint16_t)((py / 2) * 80 + ((py & 1) ? 0x2000 : 0) + cursor_col * 2);
        row = 0;
        for (x = 0; x < 8; x++)
            row = (uint16_t)((row << 2) | ((glyph[y] & (0x80 >> x)) ? c : 0));
        if (color & 0x80) {
            vram_set(off, vram[off & 0x3FFF] ^ (uint8_t)(row >> 8));
            vram_set(off + 1, vram[(off + 1) & 0x3FFF] ^ (uint8_t)row);
        } else {
            vram_set(off, (uint8_t)(row >> 8));
            vram_set(off + 1, (uint8_t)row);
#ifdef CATVGA
            /* enhanced build: only the glyph pixels get a readable color (background unchanged) */
            if (text_col256) {
                extern uint8_t vram_col[VRAM_SIZE * 4];
                uint8_t *vc = vram_col + (unsigned)(off & 0x3FFF) * 4;
                for (x = 0; x < 8; x++)
                    if (glyph[y] & (0x80 >> x))
                        vc[x] = text_col256;
            }
#endif
        }
    }
}

/* Scroll the screen up one text line (8 pixels) */
static void scroll_up(void)
{
    int plane;

    for (plane = 0; plane < 2; plane++) {
        uint16_t base = plane ? 0x2000 : 0;
        vram_move(base, base + 4 * 80, 96 * 80, +1);
        vram_fill_word(base + 96 * 80, 0, 160);
    }
}

void bios_putc(uint8_t ch, uint8_t color)
{
    switch (ch) {
    case 13:
        cursor_col = 0;
        return;
    case 10:
        cursor_row++;
        break;
    case 8:
        if (cursor_col)
            cursor_col--;
        return;
    case 7:
        return;
    default:
        draw_char(ch, color);
        if (++cursor_col >= 40) {
            cursor_col = 0;
            cursor_row++;
        }
    }
    if (cursor_row >= 25) {
        scroll_up();
        cursor_row = 24;
    }
}
