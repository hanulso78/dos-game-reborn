/* input.c - keyboard interrupt and joystick  (original in assembly, CS:0DBB..117A, 117B..11A3)
 *
 * The keyboard interrupt (9) stores the scan code at DS:0658, passes it through the loader's intercept (int 65),
 * then looks it up in the table at DS:0676 (scan code, handler address) and handles it.
 * For direction keys, the one being held (g_dir) and the last one pressed (g_dirlatch) are kept separately.
 */
#include "dig.h"
#include "game.h"

#define k_left   DB(0x64b)
#define k_right  DB(0x64c)
#define k_up     DB(0x64d)
#define k_down   DB(0x64e)
#define k_diag1  DB(0x64f)     /* diagonal keys in the original (unused: the loader cut the table to 21 entries) */
#define k_diag3  DB(0x650)
#define k_diag7  DB(0x651)
#define k_diag5  DB(0x652)
#define k_ctrl   DB(0x653)
#define k_alt    DB(0x654)
#define k_del    DB(0x655)
#define k_f9     DB(0x656)
#define k_f7     DB(0x657)

/* 1128: Ctrl + left/right arrow = shift the screen sideways (CRTC horizontal sync position) */
static void hpos_adjust(void)
{
    if (k_ctrl != 0xff)
        return;
    if (k_left == 0xff) {
        g_hpos++;
        if (g_hpos == 0x2f)
            g_hpos = 0x2e;
    } else if (k_right == 0xff) {
        g_hpos--;
        if (g_hpos == 0x29)
            g_hpos = 0x2a;
    } else
        return;
    sys_out(0x3d4, 2);
    sys_out(0x3d5, g_hpos);
}

/* 1061: when a direction key is released, switch to another direction still held */
static void dir_release(void)
{
    g_dir = -1;
    if (k_up)    { g_dir = 2; g_dirlatch = 2; }
    if (k_down)  { g_dir = 6; g_dirlatch = 6; }
    if (k_left)  { g_dir = 4; g_dirlatch = 4; }
    if (k_right) { g_dir = 0; g_dirlatch = 0; }
    if (k_diag1) { g_dir = 1; g_dirlatch = 1; }
    if (k_diag3) { g_dir = 3; g_dirlatch = 3; }
    if (k_diag7) { g_dir = 7; g_dirlatch = 7; }
    if (k_diag5) { g_dir = 5; g_dirlatch = 5; }
}

/* 1100: Ctrl+Alt+Del = reboot */
static void check_reboot(void)
{
    if (k_ctrl != 0xff || k_alt != 0xff || k_del != 0xff)
        return;
    sys_reboot();
}

/* table handler address -> handling */
static void key_handler(u16 addr)
{
    switch (addr) {
    case 0x0e8a:                            /* left press */
        k_left = 0xff;
        g_dir = 4; g_dirlatch = 4;
        g_horzdir = 1; DW(0x65f) = 1;
        hpos_adjust();
        break;
    case 0x0eab:                            /* left release */
        k_left = 0;
        if (g_dir == 4)
            dir_release();
        if (g_horzdir != 1)
            break;
        g_horzdir = (k_right == 0xff) ? 2 : 0;
        break;
    case 0x0ed7:                            /* right press */
        k_right = 0xff;
        g_dir = 0; g_dirlatch = 0;
        g_horzdir = 2; DW(0x65f) = 2;
        hpos_adjust();
        break;
    case 0x0ef8:                            /* right release */
        k_right = 0;
        if (g_dir == 0)
            dir_release();
        if (g_horzdir != 2)
            break;
        g_horzdir = (k_left == 0xff) ? 1 : 0;
        break;
    case 0x0f24:                            /* up */
        k_up = 0xff;
        g_dir = 2; g_dirlatch = 2;
        break;
    case 0x0f36:
        k_up = 0;
        if (g_dir == 2)
            dir_release();
        break;
    case 0x0f46:                            /* down */
        k_down = 0xff;
        g_dir = 6; g_dirlatch = 6;
        break;
    case 0x0f58:
        k_down = 0;
        if (g_dir == 6)
            dir_release();
        break;
    case 0x0ff0:                            /* F1 (fire) */
        g_firelatch = -1;
        g_firekey = -1;
        break;
    case 0x0ffd:
        g_firekey = 0;
        break;
    case 0x1004: k_ctrl = 0xff; break;
    case 0x100a: k_ctrl = 0; break;
    case 0x1010: k_alt = 0xff; break;
    case 0x1016: k_alt = 0; break;
    case 0x101c:
        k_del = 0xff;
        check_reboot();
        break;
    case 0x1024: k_del = 0; break;
    case 0x102a:                            /* F7 release: toggle music */
        if (k_f7 == 0xff) {
            g_musicon = ~g_musicon;
            k_f7 = 0;
        }
        break;
    case 0x103c: k_f7 = 0xff; break;
    case 0x1042:                            /* F9 release: toggle sound */
        if (k_f9 == 0xff) {
            g_soundon = ~g_soundon;
            k_f9 = 0;
        }
        break;
    case 0x1054: k_f9 = 0xff; break;
    case 0x105a:                            /* ESC (the loader maps F5 to this) */
        g_esckey = -1;
        break;
    }
}

/* 0E48, 0E74: keyboard interrupt.  sc = value read from port 60 */
void kbd_isr(u8 sc)
{
    int n, k;
    u16 si = 0x676;
    g_scancode = sc;
    sc = ld_int65(g_scancode, &n);      /* does not return if the loader sees ESC/F10 */
    for (k = 0; k < n; k++, si += 3)
        if (sc == DB(si)) {
            key_handler(DU(si + 1));
            return;
        }
}

/* 0E06 / 0E2F */
void kbd_install(void)
{
    sys_hook_kbd(1);
}

void kbd_restore(void)
{
    sys_hook_kbd(0);
}

/* 0DBB: read joystick.  Two buttons; the two axes are the count of 1s over 256 reads */
void joy_read(void)
{
    u8 al, bl = 0, cl = 0, ch = 0;
    g_joyb1 = 0;
    g_joyb2 = 0;
    al = sys_in(0x201);
    if (!(al & 0x10))
        g_joyb1 = -1;
    if (!(al & 0x20))
        g_joyb2 = -1;
    sys_out(0x201, al);
    do {
        al = sys_in(0x201);
        bl += al & 1;
        cl += (al >> 1) & 1;
        ch++;
    } while (ch != 0);
    g_joyx = bl;
    g_joyy = cl;
}

/* 117B / 118F: read and write another segment (segment is g_peekseg) */
int peekb(u16 off)
{
    switch (g_peekseg) {
    case 0xb800:
        return cga[off];
    case 0x0040:
        if (off == 0x6c)
            return sys_bios_tick();
        if (off == 0x3f)
            return sys_getbios3f();
        return 0;
    }
    return 0;
}

void pokeb(u16 off, int v)
{
    switch (g_peekseg) {
    case 0xb800:
        cga[off] = v;
        break;
    case 0x0040:
        if (off == 0x3f)
            sys_setbios3f(v);
        break;
    }
}

/* ---------------- game-side input (original CS:5B3F..5DE0) ---------------- */

#define joyflag     DW(0x40ba)
#define keydir      DW(0x40b0)
#define joyl        DW(0x40b2)
#define joyu        DW(0x40b4)
#define joyr        DW(0x40b6)
#define joyd        DW(0x40b8)
#define firepflag   DW(0x40bc)
#define joysx       DW(0x40be)
#define joysy       DW(0x40c0)

/* 5B3F: is there a joystick */
void detectjoy(void)
{
    i16 i, j;
    joyflag = 1;
    g_dirlatch = -1;
    g_dir = -1;
    i = 0;
    firepflag = 0;
    for (; i < 10; i++) {
        sys_out(0x201, 0);
        if ((sys_in(0x201) & 3) == 0)
            joyflag = 0;
        j = 0;
        while ((sys_in(0x201) & 3) != 0 && j < 255)
            j++;
        if (j > 250)
            joyflag = 0;
    }
}

/* 5BB9: this frame's direction and fire */
void readdir(void)
{
    i16 i;
    keydir = g_dirlatch;
    if (g_dir != -1)
        keydir = g_dir;
    g_dirlatch = -1;
    if (g_firekey != 0 || g_firelatch != 0)
        firepflag = 1;
    else
        firepflag = 0;
    g_firelatch = 0;
    if (joyflag == 0)
        return;
    incpenalty();
    incpenalty();
    joysy = 0;
    joysx = 0;
    for (i = 0; i < 4; i++) {
        joy_read();
        joysx += g_joyx;
        joysy += g_joyy;
    }
    g_joyx = (joysx >> 1) >> 1;
    g_joyy = (joysy >> 1) >> 1;
    firepflag = g_joyb1 ? 1 : 0;
}

/* 5C5E: start from the title (any key except ESC) */
i16 checkstart(void)
{
    i16 start = 0, i;
    sys_point('t');
    if (joyflag) {
        joy_read();
        if (g_joyb1)
            start = 1;
    }
    if (g_scancode != 0 && !(g_scancode & 0x80) && g_scancode != 1) {
        start = 1;
        joyflag = 0;
        g_scancode = 0;
    }
    if (!start)
        return 0;
    if (joyflag) {
        joysy = 0;
        joysx = 0;
        for (i = 0; i < 50; i++) {
            joy_read();
            joysx += g_joyx;
            joysy += g_joyy;
        }
        g_joyx = joysx / 50;
        g_joyy = joysy / 50;
        joyl = g_joyx - 35;
        if (joyl < 0)
            joyl = 0;
        joyl += 10;
        joyu = g_joyy - 35;
        if (joyu < 0)
            joyu = 0;
        joyu += 10;
        joyr = g_joyx + 35;
        if (joyr > 255)
            joyr = 255;
        joyr -= 10;
        joyd = g_joyy + 35;
        if (joyd > 255)
            joyd = 255;
        joyd -= 10;
        joysx = g_joyx;
        joysy = g_joyy;
    }
    return 1;
}

/* 5D71 */
i16 getdir(void)
{
    i16 d = keydir;
    if (joyflag) {
        d = -1;
        if (g_joyx < joyl)
            d = 4;
        if (g_joyx > joyr)
            d = 0;
        if (g_joyx >= joyl && g_joyx <= joyr) {
            if (g_joyy < joyu)
                d = 2;
            if (g_joyy > joyd)
                d = 6;
        }
    }
    return d;
}

/* 5DD8 */
i16 getfirepflag(void)
{
    return firepflag;
}
