/* ============================================================================
 *  vidmono.c  -  mono video backend (as in the original)  ->  KOREA.EXE
 *                (original Hercules part of KOR-GRP.C)
 * ----------------------------------------------------------------------------
 *  What the original did
 *      get_graph_driver  told Hercules/CGA apart by the mono bit of the int 11h equipment list.
 *      mode_set          wrote tables (gtable/ttable) to the Hercules 6845 CRTC to switch to
 *                        640x400 graphics (80 bytes per line, 4-bank interlace)
 *                        or text mode.
 *                            gtable = 31 28 29 08 68 02 64 65 02 03 02 01
 *                            ttable = 61 50 52 0F 19 06 19 19 02 0D 0B 0C
 *      grset             yad[i] = B000:0 + (i>>2)*80 + ((i&3)<<13)  (i = screen line)
 *                        mode_set(1) on Hercules, otherwise BIOS mode 5 (CGA 320x200)
 *      putptn_herc       drew a 16x16 glyph as its 16 lines unchanged.
 *      putptn_cga        drew only the 8 odd lines of the same glyph, 16 bits as 2-bit x 8 pixels.
 *                        (the font was drawn for Hercules, so colors get mixed up on CGA)
 *
 *  This version
 *      Draws like the original into a buffer shaped like Hercules video memory (640x400, 1bpp,
 *      80 bytes per line), and video_present copies it to the middle of VGA mode 12h (640x480 16 colors).
 *      In the default mode 12h state (write mode 0, map mask 0Fh) writing bytes as-is makes
 *      1 bits white (15) and 0 bits black.
 * ========================================================================== */
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <dpmi.h>                /* __dpmi_int */
#include <go32.h>                /* _dos_ds, _my_ds */
#include <sys/movedata.h>        /* movedata */

#include "korea.h"

#define VGA_ADDR      0xA0000
#define VGA_TOP       40         /* 400 lines in the middle of 480 */

const char font_file_name[] = "KOREA.PTN";

static unsigned char   vram[SCREEN_H * BYTES_PER_LINE];   /* original HVRAM (B000:0000) */
static unsigned char  *scanline[SCREEN_H];                /* original yad */
static unsigned short  font[256][16];                     /* original chr */

static void bios_set_mode(int mode)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof r);
    r.x.ax = mode;
    __dpmi_int(0x10, &r);
}

/* ---------------------------------------------------------------------------
 *  original: chrinit  (KOR-GRP.C:327, 15C5)
 *  KOREA.PTN (8192 bytes) = 256 16x16 glyphs, 16 lines x 2 bytes per glyph.
 *  Reads 512 bytes (16 glyphs) 16 times.  -1 if the file is missing.
 * ------------------------------------------------------------------------- */
int load_font(void)
{
    unsigned char buf[512];
    int fd, block, ch, row;

    fd = open("korea.PTN", O_RDONLY | O_BINARY);
    if (fd == -1)
        return -1;

    for (block = 0; block < 16; block++) {
        read(fd, buf, sizeof buf);
        for (ch = 0; ch < 16; ch++)
            for (row = 0; row < 16; row++) {
                unsigned char *p = buf + (ch * 16 + row) * 2;
                font[block * 16 + ch][row] = (unsigned short)(p[0] | p[1] << 8);
            }
    }
    close(fd);
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: grset  (KOR-GRP.C:70, 0F1A)
 * ------------------------------------------------------------------------- */
void video_init(void)
{
    int i;

    for (i = 0; i < SCREEN_H; i++)
        scanline[i] = vram + i * BYTES_PER_LINE;
    memset(vram, 0, sizeof vram);

    bios_set_mode(0x12);
}

/* ---------------------------------------------------------------------------
 *  original: textset  (KOR-GRP.C:88, 0F9F)
 *  The original returned to mode 7 on Hercules, otherwise mode 3.
 * ------------------------------------------------------------------------- */
void video_shutdown(void)
{
    memset(vram, 0, sizeof vram);
    sound_off();                        /* not in the original: so no beep is left playing */
    bios_set_mode(0x03);
}

/* ---------------------------------------------------------------------------
 *  Not in the original.  The original wrote to video memory directly, so there was nothing to do.
 *  Called by wait_tick and get_key before waiting.
 * ------------------------------------------------------------------------- */
void video_present(void)
{
    movedata(_my_ds(), (unsigned)vram,
             _dos_ds, VGA_ADDR + VGA_TOP * BYTES_PER_LINE, sizeof vram);
}

/* ---------------------------------------------------------------------------
 *  original: putptn  (KOR-GRP.C:185, 1220)  ->  putptn_herc  (KOR-GRP.C:102, 0FD2)
 *  Draws a 16x16 glyph at character cell (x, y).  16 bits per line = 2 screen bytes.
 * ------------------------------------------------------------------------- */
void put_glyph(int x, int y, int code)
{
    const unsigned short *glyph = font[code & 0xFF];
    int i;

    for (i = 0; i < 16; i++) {
        unsigned char *p = scanline[y * 16 + i] + x * 2;
        p[0] = (unsigned char)(glyph[i]);
        p[1] = (unsigned char)(glyph[i] >> 8);
    }
}

/* ---------------------------------------------------------------------------
 *  Gathers the places where the original XORed video memory directly (editor cursor put_cursor,
 *  TURBO item power_turbo_proc).
 * ------------------------------------------------------------------------- */
void invert_cells(int x, int y, int w, int h)
{
    int line, i;

    for (line = y * 16; line < (y + h) * 16; line++) {
        unsigned char *p = scanline[line] + x * 2;
        for (i = 0; i < w * 2; i++)
            *p++ ^= 0xFF;
    }
}

/* ---------------------------------------------------------------------------
 *  The part where the original next_stage_put wrote to video memory directly.
 *  At cell (col, row) inside the preview window = pixel (16 + col*8, 224 + row*8),
 *  writes 8 lines of one 8x8-pattern byte each.
 * ------------------------------------------------------------------------- */
void put_preview_cell(int col, int row, unsigned char cell)
{
    const unsigned char *pat;
    int top = (row + 28) * 8;
    int line;

    pat = preview_pattern[cell ? (cell == CELL_TARGET ? 1 : 0) : 2];
    for (line = top; line < top + 8; line++)
        scanline[line][col + 2] = *pat++;
}

/* ---------------------------------------------------------------------------
 *  For window scrolling (text.c).  One text line = 16 screen lines.
 *  (in the original the window bottom was 26, so it could read past yad[] -> off-screen lines are skipped)
 * ------------------------------------------------------------------------- */
void copy_cell_row(int dst_row, int src_row, int x, int w)
{
    int i;

    if (dst_row < 0 || dst_row >= SCREEN_ROWS || src_row < 0 || src_row >= SCREEN_ROWS)
        return;
    for (i = 0; i < 16; i++)
        memcpy(scanline[dst_row * 16 + i] + x * 2, scanline[src_row * 16 + i] + x * 2, w * 2);
}

void clear_cell_row(int row, int x, int w)
{
    int i;

    if (row < 0 || row >= SCREEN_ROWS)
        return;
    for (i = 0; i < 16; i++)
        memset(scanline[row * 16 + i] + x * 2, 0, w * 2);
}

/* ---------------------------------------------------------------------------
 *  Smooth block movement exists only in the 256-color version.  The mono version stamps into the board as in the original.
 * ------------------------------------------------------------------------- */
int  video_smooth_piece(void) { return 0; }
int  video_has_color(void)    { return 0; }
void video_idle(void)         { }

void video_set_piece(int key, int col, int row, int n,
                     const signed char *dx, const signed char *dy, const unsigned char *code,
                     int dropped)
{
    (void)key; (void)col; (void)row; (void)n; (void)dx; (void)dy; (void)code; (void)dropped;
}
