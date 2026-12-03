/* ld_main.c - loader main: command line, opening picture, main menu, picture selection, speed, controls help, running the game
 *   0744:08C8 main          08AD:000A ld_splash      08D5:0001 ld_mainmenu
 *   0909:000F ld_calibrate  0915:000C ld_choosepic   091B:0006 ld_listpics   0924:000A ld_picmenu
 *   09B4:0004 ld_rungame    09D6:000C ld_keyscreen   0D5E:000D ld_cls        08D2:000E ld_flushkeys
 *   0D85:000A video detection    0C95:000F to CGA after the VGA opening picture    0744:1606, 0744:1642 write check
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dig.h"
#include "game.h"
#include "ld.h"
#include "bgi.h"
#include "sys.h"
#ifdef DIGVGA
#include "vga.h"
#include "mus.h"
#endif

int  ld_video;
long ld_calib = 1000;           /* measured in the original.  Here fixed as "2 ticks (110 ms) = 1000 iterations" */

static u8   pic[PIC_SIZE];                  /* main's [bp-0x5ac] */
static char names[MAXPICS][NAMELEN];        /* main's [bp-0x8aa] */

static void ld_exit(int code)
{
    sys_shutdown();
    exit(code);
}

void ld_beep(void)
{
    sys_beep();
}

/* The original's empty loop "for (l = 0; l < n; l++);" : ld_calib iterations = 110 ms */
void ld_delay_calib(long n)
{
    sys_delay_ms((int)(n * 110 / ld_calib));
}

/* 0D5E:000D: clear the screen in eight passes, skipping 7 bytes */
void ld_cls(void)
{
    int d, i;
    for (d = 0; d < 7; d++)
        for (i = d; i <= 0x3f48; i += 7)
            cga[i] = 0;
    scr_dirty = 1;
}

/* 08D2:000E: the original does while (bioskey(1)) bioskey(0); */
void ld_flushkeys(void)
{
    sys_kbflush();
}

/* 0D85:000A: VGA if int 10h AX=1B00 (VGA state information) works */
static int ld_detectvideo(void)
{
    return sys_is_vga() ? 2 : 1;
}

/* 0744:1642: can a file be created in the current directory.  The original creates and deletes "test",
 * and wrongly concludes it is not writable if a directory with that name exists - here a non-clashing name is used */
static int ld_testwrite(void)
{
    FILE *f = fopen("DLOAD.$$$", "wb");
    if (!f)
        return 0;
    fclose(f);
    remove("DLOAD.$$$");
    return 1;
}

/* 0744:1606 */
static void ld_needwrite(int writable, const char *mode)
{
    if (writable == 0) {
        printf("\n        Sorry, You can't use %s mode. Your disk is write protected !\n", mode);
        printf("                  Remove protect and restart Digger's Loader.\n\n");
        ld_exit(0);
    }
}

/* 08AD:000A: opening picture.  CGA scatters the cat picture, VGA fades the photo in with the palette */
static void ld_splash(int video)
{
    int d, i, s;
    if (video == 1) {
        for (d = 0; d <= 7; d++)
            for (i = d; i <= 0x3f48; i += 7)
                cga[i] = i < 16200 ? ld_splash_cga[i] : 0;
        scr_dirty = 1;
        sys_present(1);
    } else if (video == 2) {
        u8 pal[0x300];
        memset(pal, 0, sizeof pal);
        sys_int10_setmode(0x13);
        sys_setdac(pal);
        sys_vga_raw(ld_splash_vga);
        for (s = 15; s <= 63; s++) {
#define F(v) ((v) < 0 ? 0 : (v))
            for (d = 0; d <= 0x3e; d++)
                pal[d * 3] = pal[d * 3 + 1] = pal[d * 3 + 2] = F(d + s - 63);
            pal[0xbd] = 0;     pal[0xbe] = F(s - 58); pal[0xbf] = F(s - 23);  /* 63 */
            pal[0xc0] = 0;     pal[0xc1] = 0;         pal[0xc2] = F(s);       /* 64 */
            pal[0xc3] = F(s);  pal[0xc4] = 0;         pal[0xc5] = F(s - 32);  /* 65 */
            pal[0xc6] = 0;     pal[0xc7] = F(s);      pal[0xc8] = F(s - 58);  /* 66 */
            pal[0xc9] = 0;     pal[0xca] = F(s);      pal[0xcb] = F(s - 58);  /* 67 */
#undef F
            sys_setdac(pal);
            sys_delay_ms(20);          /* the original takes as long as the palette writes (about 20 ms per step on a 286) */
        }
    }
}

/* 0C95:000F: after the VGA photo, CGA mode 5, palette 0 */
static void ld_cgamode(void)
{
    sys_int10_setmode(5);
    sys_int10_palette(1, 0);
    sys_delay_ms(1);                  /* original: empty loop of 3000 iterations */
}

/* 08D5:0001: main menu.  Selected row number (1 auto speed .. 7 to DOS) */
static int menusel = 1;                               /* 1dd0:0004 */
static const int menuy[8] = { 0, 0x26, 0x35, 0x5d, 0x6c, 0x7b, 0x8a, 0xa2 };   /* 1dd0:0006 */

int ld_mainmenu(void)
{
    int k;
    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    settextstyle(2, 0, 4);
    setcolor(3);
    line(0, 0x0f, 0x13f, 0x0f);
    line(0, 0x46, 0x13f, 0x46);
    line(0, 0x9b, 0x13f, 0x9b);
    line(0, 0xb9, 0x13f, 0xb9);
    line(0, 0x0f, 0, 0xb9);
    line(0x13f, 0x0f, 0x13f, 0xb9);
    line(0, 0x23, 0x13f, 0x23);
    line(0, 0x5a, 0x13f, 0x5a);
    setfillstyle(1, 1);
    floodfill(1, 0x22, 3);
    floodfill(1, 0x59, 3);
    setcolor(0);
    outtextxy(0x66, 0x14, "Select speed to play");
    outtextxy(0x83, 0x4b, "Edit Game");
    setcolor(1);
    outtextxy(0x35, 0, "Main Menu Digger's Loader version 2.9b");
    outtextxy(0x32, 0xbc, "Use arrow to select and press <Enter>");
    outtextxy(0x57, 0x28, "Automatic slowly to 1.5 XT");
    outtextxy(0x69, 0x37, "Normal (full) speed");
    outtextxy(0x7a, 0x5f, "View picture");
    outtextxy(0x7b, 0x6e, "Edit picture");
    outtextxy(0x7d, 0x7d, "New picture");
    outtextxy(0x6e, 0x8c, "Attribute picture");
    outtextxy(0x7c, 0xa4, "Exit to DOS");
    setvisualpage(0);
    for (;;) {
        setcolor(2);
        rectangle(0x46, menuy[menusel], 0xfa, menuy[menusel] + 0x0e);
        k = bioskey(0);
        setcolor(0);
        rectangle(0x46, menuy[menusel], 0xfa, menuy[menusel] + 0x0e);
        switch (k) {
        case 0x1c0d: case 0x3920:                     /* Enter, space */
            return menusel;
        case 0: case 0x4400:                          /* F10 */
            return 7;
        case 0x4800: case 0x4838:                     /* up */
            if (--menusel == 0)
                menusel = 7;
            break;
        case 0x5000: case 0x5032:                     /* down */
            if (++menusel == 8)
                menusel = 1;
            break;
        case 0x4700: case 0x4737: case 0x4900: case 0x4939:   /* Home, PgUp */
            menusel = 1;
            break;
        case 0x4f00: case 0x4f31: case 0x5100: case 0x5133:   /* End, PgDn */
            menusel = 7;
            break;
        }
    }
}

/* 0909:000F: speed measurement.  The original counts empty loop iterations over two ticks to set the per-frame
 * slowdown of the game (loop count of int 66): 1 = "as 1.5 XT", 2 = no slowdown.
 * Here the frame time is measured with the PIT, so only the speed is set (speed_x10 in sys_dos.c). */
static int ld_calibrate(int mode)
{
    ld_setspeed(mode == 2 ? 25 : 15);
    return (int)ld_calib;
}

/* 091B:0006: find a*.pic .. z*.pic in turn and collect the names (at most 50) */
int ld_listpics(char nm[][NAMELEN])
{
    char pat[8] = "a*.pic", found[16];
    int n = -1, c, r;
    for (c = 'a'; c <= 'z'; c++) {
        pat[0] = c;
        for (r = ld_findfirst(pat, found); r == 0; r = ld_findnext(found)) {
            n++;
            strcpy(nm[n], found);
            if (n == 0x31)
                return n;
        }
    }
    return n;
}

/* 0924:000A: picture selection (laid out in five rows, chosen with arrows) */
static int picsel;                                    /* 1de0:0002 */

int ld_picmenu(int last, char nm[][NAMELEN], int mode)
{
    char s[12];
    int i, j, row, col, k;
    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    settextstyle(2, 0, 4);
    setcolor(3);
    rectangle(0, 0x0f, 0x13f, 0xb9);
    setcolor(1);
    switch (mode) {
    case 1: outtextxy(0x57, 0, "Automatic slowly to 1.5 XT"); break;
    case 2: outtextxy(0x69, 0, "Normal (full) speed"); break;
    case 3: outtextxy(0x7a, 0, "View picture"); break;
    case 4: outtextxy(0x7b, 0, "Edit picture"); break;
    case 6: outtextxy(0x6e, 0, "Attribute picture"); break;
    }
    outtextxy(0x32, 0xbc, "Use arrow to select and press <Enter>");
    for (i = 0; i <= last; i++) {
        for (j = 0; nm[i][j] != '.'; j++)             /* the original runs past the end if there is no dot */
            s[j] = nm[i][j];
        s[j] = 0;
        row = i / 5 + 1;
        col = i - (row - 1) * 5;
        outtextxy(col * 0x3c + 0x0f, row * 0x0f + 0x0a, s);
    }
    setvisualpage(0);
    for (;;) {
        row = picsel / 5 + 1;
        col = picsel - (row - 1) * 5;
        setcolor(2);
        rectangle(col * 0x3c + 8, row * 0x0f + 8, col * 0x3c + 0x44, row * 0x0f + 0x16);
        ld_flushkeys();
        k = bioskey(0);
        setcolor(0);
        rectangle(col * 0x3c + 8, row * 0x0f + 8, col * 0x3c + 0x44, row * 0x0f + 0x16);
        switch (k) {
        case 0x1c0d: case 0x3920:
            return picsel;
        case 0: case 0x11b: case 0x4400:              /* ESC, F10 */
            return -1;
        case 0x4800: case 0x4838:                     /* up */
            if (picsel >= 5)
                picsel -= 5;
            break;
        case 0x5000: case 0x5032:                     /* down */
            if (last - 5 >= picsel)
                picsel += 5;
            break;
        case 0x4b00: case 0x4b34:                     /* left */
            if (picsel < 1)
                picsel = last;
            else
                picsel--;
            break;
        case 0x4d00: case 0x4d36:                     /* right */
            if (picsel < last)
                picsel++;
            else
                picsel = 0;
            break;
        case 0x4700: case 0x4737:                     /* Home */
            picsel = 0;
            break;
        case 0x4f00: case 0x4f31:                     /* End */
            picsel = last;
            break;
        }
    }
}

/* 0915:000C */
static int npics, cursel;                             /* 1ddf:0006, 0008 */

int ld_choosepic(char nm[][NAMELEN], u8 *p, int mode, int writable)
{
    npics = ld_listpics(nm);
    cursel = ld_picmenu(npics, nm, mode);
    if (cursel == -1)
        return -1;
    ld_loadpic(p, cursel, nm, writable);
    return cursel;
}

/* 09D6:000C: controls help.  Pressing a key while the underline grows from both ends to the middle ends it */
static void ld_keyscreen(int calib)
{
    int i;
    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    settextstyle(2, 0, 4);
    setcolor(3);
    rectangle(0, 0x0f, 0x13f, 0xb9);
    setcolor(1);
    outtextxy(0x6e, 0x14, "Operating key:");
    line(0x46, 0x23, 0xfa, 0x23);
    outtextxy(0x46, 0x28, "F2  - speed down (slow)");
    outtextxy(0x46, 0x37, "F3  - restore start speed value");
    outtextxy(0x46, 0x46, "F4  - speed up (accelerate)");
    outtextxy(0x46, 0x55, "F5  - one/two players");
    setcolor(2);
    outtextxy(0x46, 0x6e, "F10 - exit to Digger's loader");
    outtextxy(0x46, 0x7d, "ESC - exit to DOS");
    setcolor(1);
    outtextxy(0x28, 0x96, "Press any key to start or ESC to abort ...");
    setvisualpage(0);
    for (i = 0; i <= 0x96; i++) {
        putpixel(0x14 + i, 0xaa, 3);
        putpixel(0x12c - i, 0xaa, 3);
        ld_delay_calib(calib / 4);
        if (bioskey(1))
            break;
    }
}

/* 09B4:0004: wait for a key and run the game.  0 = no, 1 = F10 (to loader), 2 = ESC (to DOS), 3 = Ctrl-Alt-Del */
static int ld_rungame(void)
{
    int k = bioskey(0);
    if (k == 0 || k == 0x11b || k == 0x4400)
        return 0;
    ld_newgame();
#ifdef DIGVGA
    vga_init();
#endif
    sys_cgaview(0);
    ld_quit = -1;
    if (setjmp(ld_jmp) == 0)
        game_main();
    sys_cgaview(1);
#ifdef DIGVGA
    mus_stop();                           /* when the game was interrupted with F10/ESC */
#endif
    sys_out(0x3d8, 0x0a);                 /* the game may have ended with the screen turned off */
    /* original: restore interrupt vectors, PIT 0 to BIOS rate, sound off */
    sys_hook_kbd(0);
    sys_hook_timer(0);
    sys_out(0x40, 0);
    sys_out(0x40, 0);
    sys_out(0x61, sys_in(0x61) & 0xfc);
    if (ld_quit == LD_TODOS) {
        closegraph();
        return 2;
    }
    if (ld_quit == LD_REBOOT) {
        closegraph();
        return 3;
    }
    return 1;
}

/* On return from the game (0744:1419) */
static void ld_aftergame(int r, int sel, int writable)
{
    sys_int10_palette(0, 0x10);
    if (writable == 1)
        ld_savescores(pic, sel, names);
    if (r == 2)
        ld_exit(0);
    if (r == 3) {
        sys_shutdown();
        printf("Do not press Ctrl-Alt-Del if you wath to play to Digger's Loader !!!\n");
        printf("Use key F10 for exit to Digger's Loader, or ESC for exit to DOS\n\n");
        exit(0);
    }
}

/* Show the opening picture and wait 5.5 s (100 ticks) or for a key */
static void ld_intro(int video, long t0)
{
    initgraph_cga();
    ld_splash(video);
    while (biostime0() - t0 <= 100 && !bioskey(1))
        sys_present(0);
    if (video == 2)
        ld_cgamode();
    ld_flushkeys();
}

static void usage_die(char sw)
{
    printf("Fatal error: Not input data\n");
    printf("Note:        format command line: dload -%c file.pic\n", sw);
    exit(0);
}

/* 0744:08C8 */
int main(int argc, char **argv)
{
    int writable, mode = 0, single = 0, sel, r, i;
    char sw = 0;
    const char *arg = 0;
    long t0;

    /* command line: "-x name" or "/x name" (original 0B9D reads the PSP command tail word by word) */
    if (argc > 1 && (argv[1][0] == '-' || argv[1][0] == '/')) {
        sw = argv[1][1];
        arg = argc > 2 ? argv[2] : 0;
    }
    sys_test_init();
    if (sw == '?' || sw == 'h' || sw == 'H') {
        ld_help((const char *)ld_helptext);
        return 0;
    }
    ld_video = ld_detectvideo();
    writable = ld_testwrite();
    t0 = biostime0();
    sw = tolower((u8)sw);

    /* things that finish before graphics are turned on (in the text screen) */
    switch (sw) {
    case 0: case 'p':
        break;
    case 's': case 'f': case 'v': case 'e': case 'a': case 'c':
        if (!arg)
            usage_die(sw);
        if (sw == 'e')
            ld_needwrite(writable, "edit");
        if (sw == 'c') {                  /* clear high scores */
            ld_needwrite(writable, "clear");
            strcpy(names[0], arg);
            ld_loadpic(pic, 0, names, writable);
            memset(pic + 0x4be, ' ', 0x6e);
            ld_savepic(0, names, pic);
            printf("\nClearing table high score in file %s Ok\n\n", arg);
            return 0;
        }
        strcpy(names[0], arg);
        break;
    case 'x':                             /* extract the game .COM: not in this port */
        printf("\nSorry, extract mode is not supported in this version.\n\n");
        return 0;
    default:
        printf("\nError: Invalid switch -%c\n", sw);
        printf("Note:  Use switch -? for information\n\n");
        return 0;
    }

    sys_startup();
    ld_intro(sw == 'p' ? 1 : ld_video, t0);
    sel = 0;
    switch (sw) {
    case 's':                             /* play directly with one picture (auto speed) */
    case 'f':                             /* (full speed) */
        mode = sw == 's' ? 1 : 2;
        single = 1;
        ld_loadpic(pic, sel, names, writable);
        goto play;
    case 'v':                             /* view picture */
        ld_loadpic(pic, 0, names, writable);
        ld_edit(0, pic);
        goto quit;
    case 'e':                             /* edit picture */
        single = 1;
        ld_loadpic(pic, sel, names, writable);
        goto edit;
    case 'a':                             /* attributes */
        for (i = 0; names[0][i]; i++)
            names[0][i] = toupper((u8)names[0][i]);
        ld_loadpic(pic, 0, names, writable);
        ld_attr(0, names, pic, writable);
        goto quit;
    }

    for (;;) {
        int menu = ld_mainmenu();
        if (menu == 1 || menu == 2) {
            mode = menu;
            for (;;) {
                sel = ld_choosepic(names, pic, mode, writable);
                if (sel == -1)
                    break;
play:
                ld_keyscreen(ld_calibrate(mode));
                ld_patch(pic);
                r = ld_rungame();
                if (r >= 1)
                    ld_aftergame(r, sel, writable);
                if (single)
                    goto quit;
            }
        } else if (menu == 3) {
            while ((sel = ld_choosepic(names, pic, 3, writable)) != -1)
                ld_edit(0, pic);
        } else if (menu == 6) {
            while ((sel = ld_choosepic(names, pic, 6, writable)) != -1)
                ld_attr(sel, names, pic, writable);
        } else if (menu == 7) {
            goto quit;
        } else if (writable == 0) {
            ld_msg_wprotect();
        } else if (menu == 4) {
            for (;;) {
                sel = ld_choosepic(names, pic, 4, writable);
                if (sel == -1)
                    break;
edit:
                if (ld_edit(1, pic) == 1 && ld_askclear() == 1) {
                    memset(pic + 0x4be, ' ', 0x6e);
                    ld_savepic(sel, names, pic);
                }
                if (single)
                    goto quit;
            }
        } else if (menu == 5) {
            ld_newpic(writable, names, pic);
        } else
            goto quit;
    }
quit:
    ld_cls();
    closegraph();
    ld_flushkeys();
    ld_exit(0);
    return 0;
}
