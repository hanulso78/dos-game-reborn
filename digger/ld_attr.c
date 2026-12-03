/* ld_attr.c - the loader's attribute screen, new picture, message windows, help paging
 *
 *   0AA2  "Your disk is write protected !"      (ld_msg_wprotect)
 *   0AB0  "Picture buffer is full !"            (when there are 50 pictures)
 *   0ABD  "This file is already exist !"        (when a file with the new name already exists)
 *   0AC9  attributes (file name, digger name, bonus score, high score table)
 *   0B29  "Confirm save change to disk ? [y/n]"
 *   0B8E  new picture
 *   0C9B  draw one text field (6 dots per character, underline cursor)
 *   0CAB  edit the three attribute fields (getch)
 *   0D62  help (written directly to text mode 80x25)
 *
 * Screen positions/colors/strings are all the original values (taken from each module's DS).
 */
#include <stdio.h>
#include <string.h>
#include "dig.h"
#include "ld.h"
#include "bgi.h"
#include "sys.h"

/* ---- getch ----
 * The original uses Turbo C getch (int 21h/07): extended keys give 0 first, then the scan code.
 * Here it is emulated with bioskey(0). */
static int getch_pending = -1;

static int getch_emu(void)
{
    int k;
    if (getch_pending >= 0) {
        k = getch_pending;
        getch_pending = -1;
        return k;
    }
    k = bioskey(0);
    if ((k & 0xff) == 0) {
        getch_pending = (k >> 8) & 0xff;
        return 0;
    }
    return k & 0xff;
}

/* Same test as Turbo C's _ctype table (1FF5:000A): 0x80 and above are never matched */
static int tc_isdigit(int c) { return c >= '0' && c <= '9'; }
static int tc_isalpha(int c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
static int tc_isalnum(int c) { return tc_isdigit(c) || tc_isalpha(c); }
static int tc_toupper(int c) { return (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c; }

/* Common start of the message windows (the original repeats the same calls in each function) */
static void msg_frame(void)
{
    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    settextstyle(2, 0, 4);
    setcolor(3);
    rectangle(0, 0x0f, 0x13f, 0xb9);
    setcolor(1);
}

/* 0AA2:000B  disk write-protected message */
void ld_msg_wprotect(void)
{
    msg_frame();
    outtextxy(0x42, 0x50, "Sorry, You can't use this mode.");
    outtextxy(0x46, 0x5f, "Your disk is write protected !");
    outtextxy(0x22, 0x6e, "Remove protect and restart Digger's Loader.");
    setcolor(3);
    outtextxy(0x4d, 0xa0, "Press any key to continue ...");
    setvisualpage(0);
    bioskey(0);
}

/* 0AB0:0000  picture slots full (50) */
static void msg_buffull(void)
{
    msg_frame();
    outtextxy(0x42, 0x50, "Sorry, You can't use this mode.");
    outtextxy(0x46, 0x5f, "Picture buffer is full !");
    outtextxy(0x22, 0x6e, "Maximum number *.pic files is 50");
    setcolor(3);
    outtextxy(0x4d, 0xa0, "Press any key to continue ...");
    setvisualpage(0);
    bioskey(0);
}

/* 0ABD:0005  a file with the same name already exists */
static void msg_exists(void)
{
    msg_frame();
    outtextxy(0x3c, 0x50, "Sorry, You can't use this file name.");
    outtextxy(0x4b, 0x5f, "This file is already exist !");
    setcolor(3);
    outtextxy(0x4b, 0xa0, "Press any key to continue ...");
    setvisualpage(0);
    bioskey(0);
}

/* ---- 0C9B module (DS 1EFB) ---- */
static char fld_ch[2];              /* 0004: one-character string */
static u8   fld_blank[0x6a4];       /* 0006: blank background (getimage) */
static int  fld_saved;              /* 06AA: background captured yet */

/* 0C9B:000D  len characters at (x,y), 6 dots apart (narrow I i 1 l one dot to the right).
 * On the first call the blank area (DC,AA)-(12C,B4) of the screen is captured and always used to clear the field.
 * If cursor is not -1, a color 3 underline at that position. */
static void draw_field(int x, int y, const char *s, int len, int cursor)
{
    int i, xx;

    if (fld_saved == 0) {
        getimage(0xdc, 0xaa, 0x12c, 0xb4, fld_blank);
        fld_saved = 1;
    }
    putimage(x - 1, y, fld_blank, COPY_PUT);
    for (i = 1; i <= len; i++) {
        fld_ch[0] = s[i - 1];       /* up to len even if NUL (becomes an empty string, not drawn) */
        if (fld_ch[0] == 'I' || fld_ch[0] == 'i' || fld_ch[0] == '1' || fld_ch[0] == 'l')
            xx = x + 1;
        else
            xx = x;
        outtextxy((i - 1) * 6 + xx, y, fld_ch);
    }
    if (cursor != -1) {
        setcolor(3);
        line(cursor * 6 + x - 1, y + 10, cursor * 6 + x + 5, y + 10);
        setcolor(1);
    }
}

/* 0CAB:0004  edit the three new attribute fields (file name 8, digger name 12, bonus 5 characters).
 * Returns: 0 unchanged, 1 changed, 2 a digit was last entered into the bonus.
 * Ends with ESC/Ctrl-C/F10/Enter on the third field (ESC does not discard changes either). */
static int edit_fields(char *f0, char *f1, char *f2)
{
    char buf[3][15];
    int len[3], pos[3];
    int changed = 0, key, cur, i;
    char *f[3];

    f[0] = f0; f[1] = f1; f[2] = f2;
    memset(buf, 0, sizeof buf);     /* the original has no initial value (nothing beyond len is visible) */
    for (cur = 0; cur < 3; cur++) {
        len[cur] = strlen(f[cur]);
        for (i = 0; i <= len[cur]; i++)
            buf[cur][i] = f[cur][i];
    }
    for (i = 0; i <= 2; i++)
        pos[i] = 0;

    cur = 0;
    for (;;) {
        draw_field(0xdc, cur * 16 + 0x74, buf[cur], len[cur], pos[cur]);
        key = getch_emu();
        if (key == 0) {
            key = getch_emu();
            switch (key) {
            case 0x44:                                  /* F10 */
                goto done;
            case 0x47:                                  /* Home */
                pos[cur] = 0;
                break;
            case 0x4b:                                  /* left */
                if (pos[cur] != 0)
                    pos[cur]--;
                break;
            case 0x4d:                                  /* right */
                if (pos[cur] != len[cur])
                    pos[cur]++;
                break;
            case 0x4f:                                  /* End */
                pos[cur] = len[cur];
                break;
            case 0x48: case 0x49:                       /* up, PgUp: erase cursor, previous field */
                draw_field(0xdc, cur * 16 + 0x74, buf[cur], len[cur], -1);
                if (cur == 0)
                    cur = 2;
                else if (cur == 1)
                    cur = 0;
                else if (cur == 2)
                    cur = 1;
                break;
            case 0x50: case 0x51:                       /* down, PgDn: next field */
                draw_field(0xdc, cur * 16 + 0x74, buf[cur], len[cur], -1);
                if (cur == 0)
                    cur = 1;
                else if (cur == 1)
                    cur = 2;
                else if (cur == 2)
                    cur = 0;
                break;
            case 0x53:                                  /* Del (1 even in the bonus field) */
                changed = 1;
                if (pos[cur] != len[cur]) {
                    len[cur]--;
                    if (len[cur] != pos[cur])
                        for (i = pos[cur]; i <= len[cur] - 1; i++)
                            buf[cur][i] = buf[cur][i + 1];
                }
                break;
            }
            continue;
        }
        switch (key) {
        case 0x0d:                                      /* Enter: next field, end if last */
            pos[cur] = 0;
            draw_field(0xdc, cur * 16 + 0x74, buf[cur], len[cur], -1);
            if (cur == 0)
                cur = 1;
            else if (cur == 1)
                cur = 2;
            else if (cur == 2)
                goto done;
            continue;
        case 0x03:                                      /* Ctrl-C */
        case 0x1b:                                      /* ESC */
            goto done;
        case 0x08:                                      /* BS */
            changed = 1;
            if (pos[cur] == 0)
                continue;
            if (pos[cur] == len[cur]) {
                pos[cur]--;
                len[cur]--;
            } else {
                pos[cur]--;
                len[cur]--;
                for (i = pos[cur]; i <= len[cur] - 1; i++)
                    buf[cur][i] = buf[cur][i + 1];
            }
            continue;
        }
        key = tc_toupper(key);
        switch (cur) {
        case 0:                                         /* file name: letters/digits 8 */
            if (len[0] >= 8 || key == ' ' || !tc_isalnum(key))
                continue;
            changed = 1;
            break;
        case 1:                                         /* digger name: letters/spaces 12 */
            if (len[1] >= 12)
                continue;
            if (key != ' ') {                           /* a space does not change changed (as in the original) */
                if (!tc_isalpha(key))
                    continue;
                changed = 1;
            }
            break;
        case 2:                                         /* bonus: digits 5 */
            if (len[2] >= 5 || !tc_isdigit(key))
                continue;
            changed = 2;
            break;
        }
        if (pos[cur] != len[cur])
            for (i = len[cur]; i >= pos[cur] + 1; i--)
                buf[cur][i] = buf[cur][i - 1];
        buf[cur][pos[cur]] = (char)key;
        pos[cur]++;
        len[cur]++;
    }
done:
    for (i = 0; i <= 2; i++)
        buf[i][len[i]] = 0;
    for (cur = 0; cur < 3; cur++)
        for (i = 0; i <= len[cur]; i++)
            f[cur][i] = buf[cur][i];
    return changed;
}

/* ---- 0AC9 module (DS 1E27) ---- */
static char attr_bonus[10];         /* 0004: bonus score string ("%u") */
static char attr_row[12];           /* 0012: one score table row (11 characters) */

/* 0AC9:0005  attribute screen: high score table on the left, old and new attributes on the right.
 * If writable, edit the new attributes; if changed, ask [y/n], rename the file and save. */
void ld_attr(int sel, char names[][NAMELEN], u8 *pic, int writable)
{
    char fname[16], oldname[16], dname[16];
    char scores[110];
    unsigned bonus;
    int changed, i;
    FILE *fp;

    ld_cls();
    setvisualpage(1);
    setactivepage(0);
    settextstyle(2, 0, 4);
    setcolor(3);
    rectangle(0, 0x0f, 0x13f, 0xb9);
    setcolor(1);
    outtextxy(0x73, 0, "Attributes Menu");

    /* file name up to the '.' (if there is no '.' within 15 characters there is no terminating 0 either) */
    for (i = 0; i <= 14; i++) {
        fname[i] = names[sel][i];
        if (fname[i] == '.') {
            fname[i] = 0;
            break;
        }
    }
    for (i = 0; i <= 11; i++)
        dname[i] = pic[0x4b2 + i];
    dname[12] = 0;
    for (i = 0; i <= 0x6d; i++)
        scores[i] = pic[0x4be + i];

    outtextxy(0x10, 0x14, "Table High Scores");
    setcolor(3);
    rectangle(0x0f, 0x23, 0x73, 0xa5);
    setcolor(2);                    /* only the first row in color 2, the rest color 1 */
    for (i = 0; i <= 9; i++) {
        memcpy(attr_row, scores + i * 11, 11);
        draw_field(0x21, i * 12 + 0x29, attr_row, 11, -1);
        setcolor(1);
    }

    outtextxy(0xaf, 0x14, "Old Attributes");
    setcolor(3);
    rectangle(0x82, 0x23, 0x130, 0x5a);
    setcolor(1);
    draw_field(0x8c, 0x29, "File Name   :", 13, -1);
    draw_field(0x8c, 0x39, "Digger Name :", 13, -1);
    draw_field(0x8c, 0x49, "Bonus point :", 13, -1);
    /* the original keeps a far pointer to pic at DS:000E and reads it via *(unsigned far *) */
    bonus = pic[0] | (pic[1] << 8);
    sprintf(attr_bonus, "%u", bonus);
    draw_field(0xdc, 0x29, fname, strlen(fname), -1);
    draw_field(0xdc, 0x39, dname, strlen(dname), -1);
    draw_field(0xdc, 0x49, attr_bonus, strlen(attr_bonus), -1);
    outtextxy(0x28, 0xaa, "Press ESC or F10 to return the Main Menu");

    if (writable == 0) {
        outtextxy(0x82, 0x65, "Sorry, You can't use this mode");
        outtextxy(0x86, 0x71, "Your disk is write protected !");
        outtextxy(0x8c, 0x7d, "Remove protect and restart");
        outtextxy(0xaf, 0x89, "Digger's Loader");
        outtextxy(0x8c, 0x95, "Press any key to continue ...");
        setvisualpage(0);
        bioskey(0);
        return;
    }

    outtextxy(0xaf, 0x5f, "New Attributes");
    setcolor(3);
    rectangle(0x82, 0x6e, 0x130, 0xa5);
    rectangle(0x84, 0x70, 0x12e, 0xa3);
    setcolor(2);
    rectangle(0x83, 0x6f, 0x12f, 0xa4);
    setcolor(1);
    draw_field(0x8c, 0x74, "File Name   :", 13, -1);
    draw_field(0x8c, 0x84, "Digger Name :", 13, -1);
    draw_field(0x8c, 0x94, "Bonus point :", 13, -1);
    draw_field(0xdc, 0x74, fname, strlen(fname), -1);
    draw_field(0xdc, 0x84, dname, strlen(dname), -1);
    draw_field(0xdc, 0x94, attr_bonus, strlen(attr_bonus), -1);
    setvisualpage(0);

    strcpy(oldname, fname);
    changed = edit_fields(fname, dname, attr_bonus);
    if (changed == 0)
        return;
    if (strlen(fname) == 0)
        return;
    strcat(oldname, ".pic");
    strcat(fname, ".pic");
    if (strcmp(oldname, fname) != 0) {
        fp = fopen(fname, "rb");
        if (fp != NULL) {
            fclose(fp);
            msg_exists();
            return;
        }
    }
    if (ld_askclear() == 0)
        return;
    /* rename is called even if the name is the same (failure is ignored).  A new picture has no ".pic" so it fails */
    rename(oldname, fname);
    strcpy(names[sel], fname);
    /* sscanf(attr_bonus, "%u", pic): unchanged if the field is empty, 5 digits are truncated to 16 bits */
    if (sscanf(attr_bonus, "%u", &bonus) == 1) {
        pic[0] = bonus & 0xff;
        pic[1] = (bonus >> 8) & 0xff;
    }
    for (i = 0; i <= 11; i++)
        pic[0x4b2 + i] = dname[i];
    if (changed == 2)               /* changing the bonus clears the high score table */
        for (i = 0; i <= 0x6d; i++)
            pic[0x4be + i] = ' ';
    ld_savepic(sel, names, pic);
}

/* 0B29:000C  ask whether to save: Enter/Y is 1, ESC/N is 0 */
int ld_askclear(void)
{
    int k;

    msg_frame();
    outtextxy(0x3e, 0x5f, "Confirm save change to disk ? [y/n]");
    setvisualpage(0);
    for (;;) {
        k = bioskey(0);
        switch (k) {
        case 0x1c0d:                /* Enter */
        case 0x1559:                /* Y */
        case 0x1579:                /* y */
            return 1;
        case 0x011b:                /* ESC */
        case 0x314e:                /* N */
        case 0x316e:                /* n */
            return 0;
        }
    }
}

/* 0B8E:000B  new picture: append name ".pic" to the end of the list, fill with empty levels (two stones 'S' each)
 * and bonus 20000, then go to the attribute screen (saved only if a name is entered) */
void ld_newpic(int writable, char names[][NAMELEN], u8 *pic)
{
    static const char newname[11] = ".pic";    /* 1E66:0006 */
    int last, n, i;

    last = ld_listpics(names);
    if (last >= 0x31) {
        msg_buffull();
        return;
    }
    n = last + 1;
    memcpy(names[n], newname, 11);
    pic[0] = 0x20;                  /* bonus 0x4E20 = 20000 */
    pic[1] = 0x4e;
    for (i = 2; i <= 0x4b1; i++)
        pic[i] = ' ';
    for (i = 0x10; i < 0x4b1; i += 0x96)   /* cell 14 of each level */
        pic[i] = 'S';
    for (i = 0x90; i < 0x4b1; i += 0x96)   /* cell 142 of each level */
        pic[i] = 'S';
    pic[0x4b2] = 0;                 /* memcpy(pic+4B2, "", 1): name is an empty string */
    for (i = 0x4b3; i <= 0x52b; i++)
        pic[i] = ' ';
    ld_attr(n, names, pic, writable);
}

/* ---- 0D62 help (DS 1F65) ----
 * Original:
 *   reads the cursor shape (CH,CL) with int 10h/03 and hides the cursor with int 10h/01 CH=20h
 *   (REGS is a static variable at DS:000C, BH initially 0).
 *   B800:0000..0F9F set to 0, all attribute bytes to 1Eh (yellow on blue).
 *   Line starts of the text go into the table at DS:001C (up to 1000 lines, overflows beyond), line count-25 into DS:07EC.
 *   One screen = 25 lines; per line column 0 is left blank, text from column 1 up to '\n', padded with spaces to column 79
 *   (lines longer than 79 characters overflow into the next line).
 *   On ESC (011B) it restores the cursor shape and calls clrscr() (102E:0008).
 * Here the same text screen is built in help_scr and 25 lines are printed to stdout each time a key is awaited.
 * The text is output as-is in CP866 (Russian). */
static u8       help_scr[0x8000];   /* B800:0000 text screen (32K so overflowing lines can write) */
static unsigned help_line[1000];    /* 001C */
static unsigned help_nlines;        /* 07EC */

static void help_show(void)
{
    sys_textscreen(help_scr);           /* the original writes directly to B800 */
}

/* 0D62:0003  help paging: up/down one line, PgUp/PgDn 24 lines, Home/End, ESC ends.
 * Keypad keys (8 2 9 3 7 1) work the same. */
void ld_help(const char *text)
{
    u8 attr = 0x1e;
    int top = 0, key = 0, si;
    unsigned di;

    /* int 10h/03, int 10h/01 CH=20h: hide cursor (nothing to do here) */
    for (di = 0; di <= 0xf9f; di++)
        help_scr[di] = 0;
    for (di = 1; di <= 0xf9f; di += 2)
        help_scr[di] = attr;

    di = 0;
    help_nlines = 0;
    while (text[di] != 0) {
        help_line[help_nlines++] = di;
        while (text[di] != '\n')
            di++;
        di++;
        if (text[di] == 0)
            break;
    }
    help_nlines -= 25;              /* unsigned: overflows if the text is shorter than 25 lines (as in the original) */

    while (key != 0x11b) {
        switch (key) {
        case 0x5000: case 0x5032:   /* down */
            top++;
            if ((unsigned)top > help_nlines)
                top = help_nlines;
            break;
        case 0x4800: case 0x4838:   /* up */
            top--;
            if (top < 0)
                top = 0;
            break;
        case 0x4900: case 0x4939:   /* PgUp */
            top -= 0x18;
            if (top < 0)
                top = 0;
            break;
        case 0x4700: case 0x4737:   /* Home */
            top = 0;
            break;
        case 0x5100: case 0x5133:   /* PgDn */
            top += 0x18;
            if ((unsigned)top > help_nlines)
                top = help_nlines;
            break;
        case 0x4f00: case 0x4f31:   /* End */
            top = help_nlines;
            break;
        }
        ld_flushkeys();             /* discard queued keys: while (bioskey(1)) bioskey(0); */
        for (di = top; (unsigned)(top + 0x18) >= di; di++) {
            const char *p = text + help_line[di];
            for (si = 0; p[si] != '\n'; si++)
                help_scr[((di - top) * 80 + si + 1) * 2] = p[si];
            for (; si <= 0x4e; si++)
                help_scr[((di - top) * 80 + si + 1) * 2] = ' ';
        }
        help_show();
        key = bioskey(0);
    }
    /* int 10h/01: restore cursor shape, clrscr() */
}
