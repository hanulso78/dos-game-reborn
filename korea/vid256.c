/* ============================================================================
 *  vid256.c  -  256-color video backend  ->  KOREAVGA.EXE
 * ----------------------------------------------------------------------------
 *  Draws the original's 256 mono 16x16 glyphs with colored sprites (KOREA256.SPR).
 *  KOREA256.SPR is made from KOREA.PTN by tools/mkspr256.py.
 *      0..7     "KOR256S" + 0
 *      8..775   256-color palette (VGA DAC values 0..63)
 *      776..    256 16x16 sprites, one pixel = palette index
 *
 *  Screen modes (tried in order)
 *      VESA 0x100  640x400 256 colors  - exactly the size of the game screen
 *      VESA 0x101  640x480 256 colors  - centered, 40 blank lines above and below
 *      mode 13h    320x200 256 colors  - when there is no VESA, halved both ways
 *  For VESA, the linear frame buffer (LFB) is used if present, otherwise the bank window.
 *
 *  The game draws into a 640x400 8-bit buffer (fb), and video_present copies only the changed
 *  text lines to the screen.
 *
 *  The original did the cursor/TURBO flash by XORing screen bytes with 0xFF.  The palette is
 *  built so that "palette[255-i] = inverse color(palette[i])", so XORing the same way here
 *  inverts the colors, and doing it again restores them.
 * ========================================================================== */
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <dpmi.h>                /* __dpmi_int, __dpmi_physical_address_mapping */
#include <go32.h>                /* _dos_ds, _my_ds, __tb */
#include <pc.h>                  /* outportb */
#include <sys/movedata.h>        /* movedata, dosmemget */
#include <time.h>                /* uclock */

#include "korea.h"

const char font_file_name[] = "KOREA256.SPR";

#define SPR_MAGIC       "KOR256S"
#define PREVIEW_X       16          /* inside of the next-stage preview window (pixels) */
#define PREVIEW_Y       208         /* one row (16) above the original 224 (data.c PREVIEW_13) */

static unsigned char fb[SCREEN_W * SCREEN_H];
static unsigned char sprite[256][256];
static unsigned char palette[768];
static unsigned char row_dirty[SCREEN_ROWS];

/* ---- VESA ----------------------------------------------------------------- */
typedef struct {
    unsigned short attributes;
    unsigned char  win_a_attr, win_b_attr;
    unsigned short granularity, win_size, seg_a, seg_b;
    unsigned long  func_ptr;
    unsigned short bytes_per_line, width, height;
    unsigned char  char_w, char_h, planes, bpp, banks, memory_model;
    unsigned char  bank_size, pages, reserved0;
    unsigned char  red_mask, red_pos, green_mask, green_pos;
    unsigned char  blue_mask, blue_pos, rsvd_mask, rsvd_pos, direct_color;
    unsigned long  phys_base;
    unsigned char  reserved[212];
} __attribute__((packed)) vbe_mode_info;

static int             video_mode;      /* 0x100, 0x101, 0x13 */
static int             top_margin;      /* blank lines above the screen */
static int             line_bytes;      /* bytes per screen line */

static int             lfb_sel;         /* nonzero means linear frame buffer */
static __dpmi_meminfo  lfb_map;

static int             bank_window;     /* 0 = window A, 1 = window B */
static unsigned long   bank_addr;       /* window linear address (A0000) */
static unsigned long   bank_size;       /* window size */
static unsigned long   bank_step;       /* bank granularity */
static long            bank_now = -1;

static void bios_set_mode(int mode)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof r);
    r.x.ax = mode;
    __dpmi_int(0x10, &r);
}

static int vbe_get_mode_info(int mode, vbe_mode_info *mi)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof r);
    r.x.ax = 0x4F01;
    r.x.cx = mode;
    r.x.es = (__tb >> 4) & 0xFFFF;
    r.x.di = __tb & 0x0F;
    __dpmi_int(0x10, &r);
    if (r.x.ax != 0x004F)
        return 0;
    dosmemget(__tb, sizeof *mi, mi);
    return (mi->attributes & 0x01) && mi->bpp == 8 &&
           mi->width >= SCREEN_W && mi->height >= SCREEN_H;
}

static void lfb_release(void)
{
    if (lfb_sel) {
        __dpmi_free_ldt_descriptor(lfb_sel);
        __dpmi_free_physical_address_mapping(&lfb_map);
        lfb_sel = 0;
    }
}

static int lfb_setup(const vbe_mode_info *mi)
{
    int sel;

    if (!(mi->attributes & 0x80) || mi->phys_base == 0)
        return 0;
    lfb_map.address = mi->phys_base;
    lfb_map.size    = (unsigned long)mi->bytes_per_line * mi->height;
    if (__dpmi_physical_address_mapping(&lfb_map) != 0)
        return 0;
    sel = __dpmi_allocate_ldt_descriptors(1);
    if (sel <= 0) {
        __dpmi_free_physical_address_mapping(&lfb_map);
        return 0;
    }
    __dpmi_set_segment_base_address(sel, lfb_map.address);
    __dpmi_set_segment_limit(sel, (lfb_map.size - 1) | 0xFFF);
    lfb_sel = sel;
    return 1;
}

static int try_vesa(int mode)
{
    vbe_mode_info mi;
    __dpmi_regs r;

    if (!vbe_get_mode_info(mode, &mi))
        return 0;

    if (!lfb_setup(&mi)) {                      /* bank window method */
        if ((mi.win_a_attr & 0x05) == 0x05) {
            bank_window = 0;
            bank_addr   = (unsigned long)mi.seg_a << 4;
        } else if ((mi.win_b_attr & 0x05) == 0x05) {
            bank_window = 1;
            bank_addr   = (unsigned long)mi.seg_b << 4;
        } else
            return 0;
        bank_size = (unsigned long)mi.win_size * 1024;
        bank_step = (unsigned long)mi.granularity * 1024;
        if (bank_size == 0 || bank_step == 0)
            return 0;
    }

    memset(&r, 0, sizeof r);
    r.x.ax = 0x4F02;
    r.x.bx = mode | (lfb_sel ? 0x4000 : 0);
    __dpmi_int(0x10, &r);
    if (r.x.ax != 0x004F) {
        lfb_release();
        return 0;
    }

    video_mode = mode;
    line_bytes = mi.bytes_per_line;
    top_margin = (mi.height - SCREEN_H) / 2;
    bank_now   = -1;
    return 1;
}

/* Write len bytes at screen memory offset (LFB, or switching banks) */
static void vram_write(unsigned long offset, const unsigned char *src, unsigned long len)
{
    __dpmi_regs r;
    unsigned long bank, off, n;

    if (lfb_sel) {
        movedata(_my_ds(), (unsigned)src, lfb_sel, offset, len);
        return;
    }
    while (len > 0) {
        bank = offset / bank_step;
        off  = offset - bank * bank_step;
        n    = bank_size - off;
        if (n > len)
            n = len;
        if ((long)bank != bank_now) {
            memset(&r, 0, sizeof r);
            r.x.ax = 0x4F05;
            r.x.bx = bank_window;
            r.x.dx = bank;
            __dpmi_int(0x10, &r);
            bank_now = bank;
        }
        movedata(_my_ds(), (unsigned)src, _dos_ds, bank_addr + off, n);
        src += n;
        offset += n;
        len -= n;
    }
}

static void set_palette(void)
{
    int i;

    outportb(0x3C8, 0);
    for (i = 0; i < 768; i++)
        outportb(0x3C9, palette[i]);
}

static void mark_rows(int first_line, int last_line)
{
    int r;

    for (r = first_line / 16; r <= last_line / 16 && r < SCREEN_ROWS; r++)
        if (r >= 0)
            row_dirty[r] = 1;
}

/* ---------------------------------------------------------------------------
 *  In place of the original chrinit.  Reads KOREA256.SPR.  -1 if missing or invalid.
 * ------------------------------------------------------------------------- */
int load_font(void)
{
    char magic[8];
    int fd, c, ok;

    fd = open("korea256.spr", O_RDONLY | O_BINARY);
    if (fd == -1)
        return -1;

    ok = read(fd, magic, 8) == 8 && memcmp(magic, SPR_MAGIC, 8) == 0 &&
         read(fd, palette, sizeof palette) == sizeof palette;
    for (c = 0; ok && c < 256; c++)
        ok = read(fd, sprite[c], 256) == 256;
    close(fd);
    return ok ? 0 : -1;
}

/* ---------------------------------------------------------------------------
 *  In place of the original grset.
 * ------------------------------------------------------------------------- */
void video_init(void)
{
    memset(fb, 0, sizeof fb);
    if (!try_vesa(0x100) && !try_vesa(0x101)) {
        bios_set_mode(0x13);
        video_mode = 0x13;
    }
    set_palette();
    memset(row_dirty, 1, sizeof row_dirty);
}

/* ---------------------------------------------------------------------------
 *  In place of the original textset.
 * ------------------------------------------------------------------------- */
void video_shutdown(void)
{
    memset(fb, 0, sizeof fb);
    sound_off();
    lfb_release();
    bios_set_mode(0x03);
}

/* ---------------------------------------------------------------------------
 *  Copies only the changed text lines (16 screen lines each) to the screen.
 * ------------------------------------------------------------------------- */
/* ============================ Smooth block movement ===========================
 *  draw_board stamps the falling block/item as empty cells into the board (fb) and passes it here.
 *  When pushed to the screen it is drawn on top of fb; when its cell position changes it
 *  slides pixel by pixel from the old place to the new one.  Horizontal and vertical move independently.
 *      sideways move : at constant speed over one tick (SLIDE_TIME) - holding the key
 *                    chains tick to tick so it slides smoothly without stuttering
 *      dropped to the bottom with Space : falls faster and faster with gravity DROP_GRAVITY
 *  The screen is pushed in sync with VGA vertical retrace - prevents the screen being drawn
 *  while lines are only partly written, which makes the block look misaligned and flicker (tearing).
 *      falling on its own / Down arrow : moved a whole cell at once as in the original
 *  The game rules (cell-based movement, collisions) are unchanged.
 * ========================================================================== */
#define SLIDE_TIME   (UCLOCKS_PER_SEC * 10 / 182)  /* one game tick (about 55ms) */
#define DROP_GRAVITY 3500.0                       /* acceleration when dropping to the bottom (pixels/s^2) */
#define EASE_OUT     0                             /* motion shape */
#define EASE_FALL    1                             /* speeds up */
#define EASE_LINEAR  2                             /* constant speed */
#define SLIDE_MAX    32                            /* farther than this jumps directly */
#define CLIP_X0      ((FIELD_LEFT + FIELD_X) * 16)
#define CLIP_X1      ((FIELD_RIGHT + FIELD_X + 1) * 16)
#define CLIP_Y0      (FIELD_TOP * 16)
#define CLIP_Y1      ((FIELD_BOTTOM + 1) * 16)

/* Motion along one axis (horizontal or vertical) */
typedef struct {
    int      pos;                                  /* pixel currently drawn */
    int      from, to;
    uclock_t start, time;
    int      ease;                                 /* EASE_OUT / EASE_FALL / EASE_LINEAR */
    int      moving;
} slide_axis;

static struct {
    int           n, key;
    signed char   dx[16], dy[16];
    unsigned char code[16];
    slide_axis    x, y;
} piece;

int video_smooth_piece(void)
{
    return 1;
}

int video_has_color(void)
{
    return 1;
}

/* Text lines the block was drawn on - when the block changes these must be redrawn
   or ghosting is left behind (recorded each time video_present pushes a line) */
static unsigned char piece_shown[SCREEN_ROWS];

/* Does the block at its current position overlap text line row? */
static int piece_covers(int row)
{
    int line0 = row * 16, i, top;

    for (i = 0; i < piece.n; i++) {
        top = piece.y.pos + piece.dy[i] * 16;
        if (top < CLIP_Y1 && top + 16 > CLIP_Y0 && top < line0 + 16 && top + 16 > line0)
            return 1;
    }
    return 0;
}

/* The block changed: redraw both the previously drawn lines and the newly overlapped lines */
static void piece_changed(void)
{
    int r;

    for (r = 0; r < SCREEN_ROWS; r++)
        if (piece_shown[r] || piece_covers(r))
            row_dirty[r] = 1;
}

static void axis_snap(slide_axis *a, int target)
{
    a->pos = a->from = a->to = target;
    a->moving = 0;
}

static void axis_move(slide_axis *a, int target, uclock_t now, uclock_t time, int ease)
{
    if (target == a->to)
        return;
    a->from   = a->pos;                            /* continue from where it was moving */
    a->to     = target;
    a->start  = now;
    a->time   = time;
    a->ease   = ease;
    a->moving = 1;
}

/* Move to the position for the current time.  1 if it changed */
static int axis_update(slide_axis *a, uclock_t now)
{
    int old = a->pos;
    double t;

    if (!a->moving)
        return 0;
    if (now - a->start >= a->time) {
        a->pos = a->to;
        a->moving = 0;
    } else {
        t = (double)(now - a->start) / a->time;
        if (a->ease == EASE_FALL)
            t = t * t;                             /* gravity: distance proportional to time^2 */
        else if (a->ease == EASE_OUT)
            t = 1.0 - (1.0 - t) * (1.0 - t);       /* fast at first, smooth at the end */
        a->pos = a->from + (int)((a->to - a->from) * t + (a->to > a->from ? 0.5 : -0.5));
    }
    return a->pos != old;
}

static int piece_update(uclock_t now)
{
    int cx = axis_update(&piece.x, now);
    int cy = axis_update(&piece.y, now);
    return cx || cy;
}

static void present_rows(void);

/* Time to fall d pixels from rest with acceleration DROP_GRAVITY
   d = g t^2 / 2  ->  t = sqrt(2d / g).  (position in axis_update is d * (t/T)^2) */
static uclock_t fall_time(int d)
{
    double x = 2.0 * (d > 0 ? d : 1) / DROP_GRAVITY, r = x > 1.0 ? x : 1.0;
    int i;

    for (i = 0; i < 20; i++)                       /* square root (Newton's method) */
        r = 0.5 * (r + x / r);
    return (uclock_t)(r * UCLOCKS_PER_SEC);
}

void video_set_piece(int key, int col, int row, int n,
                     const signed char *dx, const signed char *dy, const unsigned char *code,
                     int dropped)
{
    int tx = col * 16, ty = row * 16;
    uclock_t now = uclock();
    int i;

    piece_update(now);

    /* key < 0 : no moving block.  n == 0 : there is a block but it is still in the hidden
       top rows (rows 0..2) - the position must still be remembered so the fall is shown
       even when Space is pressed right after it appears */
    if (key < 0 || key != piece.key ||
        tx - piece.x.to > SLIDE_MAX || piece.x.to - tx > SLIDE_MAX) {
        axis_snap(&piece.x, tx);                   /* new block, rotation, no block */
        axis_snap(&piece.y, ty);
    } else {
        axis_move(&piece.x, tx, now, SLIDE_TIME, EASE_LINEAR);
        if (dropped && ty > piece.y.to)            /* Space: drops to the bottom */
            axis_move(&piece.y, ty, now, fall_time(ty - piece.y.pos), EASE_FALL);
        else if (ty != piece.y.to && !(piece.y.moving && piece.y.ease == EASE_FALL))
            axis_snap(&piece.y, ty);               /* on its own / Down arrow: whole cells */
        else if (ty != piece.y.to)
            axis_move(&piece.y, ty, now, SLIDE_TIME, EASE_OUT);   /* changed while falling */
    }

    piece.key = key;
    piece.n = n > 16 ? 16 : n;
    for (i = 0; i < piece.n; i++) {
        piece.dx[i] = dx[i];
        piece.dy[i] = dy[i];
        piece.code[i] = code[i];
    }
    piece_changed();                               /* erase the old place, draw the new one */
}

/* While waiting: if moving, update the position and push again */
static int retrace_was;                            /* was it in retrace last time? */

void video_idle(void)
{
    int now = inportb(0x3DA) & 0x08;               /* VGA input status: vertical retrace */
    int started = now && !retrace_was;

    retrace_was = now;
    if (!started)                                  /* only once per screen frame */
        return;
    if (piece_update(uclock()))
        piece_changed();
    present_rows();
}

/* One text line (16 screen lines) = fb + block drawn on top */
static const unsigned char *compose_row(int row)
{
    static unsigned char buf[16 * SCREEN_W];
    const unsigned char *s;
    int line0 = row * 16, i, px, py, x, y, x0, x1, y0, y1;

    if (piece.n == 0)
        return fb + line0 * SCREEN_W;
    memcpy(buf, fb + line0 * SCREEN_W, sizeof buf);
    for (i = 0; i < piece.n; i++) {
        px = piece.x.pos + piece.dx[i] * 16;
        py = piece.y.pos + piece.dy[i] * 16;
        x0 = px < CLIP_X0 ? CLIP_X0 : px;
        x1 = px + 16 > CLIP_X1 ? CLIP_X1 : px + 16;
        y0 = py < CLIP_Y0 ? CLIP_Y0 : py;
        y1 = py + 16 > CLIP_Y1 ? CLIP_Y1 : py + 16;
        if (y0 < line0)
            y0 = line0;
        if (y1 > line0 + 16)
            y1 = line0 + 16;
        s = sprite[piece.code[i]];
        for (y = y0; y < y1; y++)
            for (x = x0; x < x1; x++)
                buf[(y - line0) * SCREEN_W + x] = s[(y - py) * 16 + (x - px)];
    }
    return buf;
}

static void present_rows(void)
{
    unsigned char half[SCREEN_W / 2];
    const unsigned char *src, *rowbuf;
    int row, i, x;

    for (row = 0; row < SCREEN_ROWS; row++) {
        if (!row_dirty[row])
            continue;
        row_dirty[row] = 0;
        rowbuf = compose_row(row);
        piece_shown[row] = (unsigned char)piece_covers(row);

        if (video_mode == 0x13) {                  /* 320x200: every other pixel */
            for (i = 0; i < 8; i++) {
                src = rowbuf + i * 2 * SCREEN_W;
                for (x = 0; x < SCREEN_W / 2; x++)
                    half[x] = src[x * 2];
                movedata(_my_ds(), (unsigned)half, _dos_ds,
                         0xA0000 + (row * 8 + i) * (SCREEN_W / 2), SCREEN_W / 2);
            }
        } else if (line_bytes == SCREEN_W) {
            vram_write((unsigned long)(row * 16 + top_margin) * line_bytes,
                       rowbuf, 16 * SCREEN_W);
        } else {
            for (i = 0; i < 16; i++)
                vram_write((unsigned long)(row * 16 + i + top_margin) * line_bytes,
                           rowbuf + i * SCREEN_W, SCREEN_W);
        }
    }
}

/* ---------------------------------------------------------------------------
 *  Pushes the changed lines.  Waits until vertical retrace starts (at most 20ms)
 *  and writes them all at once so there is no tearing/flicker.
 * ------------------------------------------------------------------------- */
void video_present(void)
{
    uclock_t limit = uclock() + UCLOCKS_PER_SEC / 50;

    while ((inportb(0x3DA) & 0x08) && uclock() < limit)
        ;
    while (!(inportb(0x3DA) & 0x08) && uclock() < limit)
        ;
    retrace_was = 1;
    if (piece_update(uclock()))
        piece_changed();
    present_rows();
}

/* ---------------------------------------------------------------------------
 *  In place of the original putptn.  Draws a 16x16 sprite at character cell (x, y).
 * ------------------------------------------------------------------------- */
void put_glyph(int x, int y, int code)
{
    const unsigned char *s = sprite[code & 0xFF];
    unsigned char *d = fb + y * 16 * SCREEN_W + x * 16;
    int i;

    for (i = 0; i < 16; i++) {
        memcpy(d, s, 16);
        d += SCREEN_W;
        s += 16;
    }
    row_dirty[y] = 1;
}

void invert_cells(int x, int y, int w, int h)
{
    unsigned char *d;
    int line, i;

    for (line = y * 16; line < (y + h) * 16; line++) {
        d = fb + line * SCREEN_W + x * 16;
        for (i = 0; i < w * 16; i++)
            *d++ ^= 0xFF;
    }
    mark_rows(y * 16, (y + h) * 16 - 1);
}

/* Next-stage preview: instead of the original's 8x8 pattern, draws that cell's sprite at half size */
void put_preview_cell(int col, int row, unsigned char cell)
{
    const unsigned char *s = sprite[cell];
    int px = PREVIEW_X + col * 8;
    int py = PREVIEW_Y + row * 8;
    unsigned char *d;
    int x, y;

    for (y = 0; y < 8; y++) {
        d = fb + (py + y) * SCREEN_W + px;
        for (x = 0; x < 8; x++)
            *d++ = s[(y * 2) * 16 + x * 2];
    }
    mark_rows(py, py + 7);
}

void copy_cell_row(int dst_row, int src_row, int x, int w)
{
    if (dst_row < 0 || dst_row >= SCREEN_ROWS || src_row < 0 || src_row >= SCREEN_ROWS)
        return;
    {
        int i;
        for (i = 0; i < 16; i++)
            memcpy(fb + (dst_row * 16 + i) * SCREEN_W + x * 16,
                   fb + (src_row * 16 + i) * SCREEN_W + x * 16, w * 16);
    }
    row_dirty[dst_row] = 1;
}

void clear_cell_row(int row, int x, int w)
{
    int i;

    if (row < 0 || row >= SCREEN_ROWS)
        return;
    for (i = 0; i < 16; i++)
        memset(fb + (row * 16 + i) * SCREEN_W + x * 16, 0, w * 16);
    row_dirty[row] = 1;
}
