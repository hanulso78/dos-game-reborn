/* ld_attr.c - 로더의 속성 화면, 새 그림, 알림 창들, 도움말 넘기기
 *
 *   0AA2  "Your disk is write protected !"      (ld_msg_wprotect)
 *   0AB0  "Picture buffer is full !"            (그림이 50 개일 때)
 *   0ABD  "This file is already exist !"        (새 이름의 파일이 이미 있을 때)
 *   0AC9  속성 (파일 이름, 디거 이름, 보너스 점수, 최고 점수 표)
 *   0B29  "Confirm save change to disk ? [y/n]"
 *   0B8E  새 그림
 *   0C9B  글자 칸 하나 그리기 (글자마다 6 점, 밑줄 커서)
 *   0CAB  속성 세 칸 고치기 (getch)
 *   0D62  도움말 (글자 모드 80x25 에 바로 쓴다)
 *
 * 화면 위치/색/글자열은 모두 원본의 값 그대로 (각 모듈의 DS 에서 떠 옴).
 */
#include <stdio.h>
#include <string.h>
#include "dig.h"
#include "ld.h"
#include "bgi.h"
#include "sys.h"

/* ---- getch ----
 * 원본은 Turbo C getch (int 21h/07): 늘림 글쇠는 먼저 0, 다음에 스캔 코드.
 * 여기서는 bioskey(0) 로 흉내낸다. */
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

/* Turbo C 의 _ctype 표 (1FF5:000A) 와 같은 판단: 0x80 이상은 모두 아님 */
static int tc_isdigit(int c) { return c >= '0' && c <= '9'; }
static int tc_isalpha(int c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
static int tc_isalnum(int c) { return tc_isdigit(c) || tc_isalpha(c); }
static int tc_toupper(int c) { return (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c; }

/* 알림 창들의 앞부분 (원본은 함수마다 같은 호출을 되풀이한다) */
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

/* 0AA2:000B  디스크 쓰기 막힘 알림 */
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

/* 0AB0:0000  그림 칸이 가득 참 (50 개) */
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

/* 0ABD:0005  같은 이름의 파일이 이미 있음 */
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

/* ---- 0C9B 모듈 (DS 1EFB) ---- */
static char fld_ch[2];              /* 0004: 한 글자 글자열 */
static u8   fld_blank[0x6a4];       /* 0006: 빈 바탕 (getimage) */
static int  fld_saved;              /* 06AA: 바탕을 떴나 */

/* 0C9B:000D  (x,y) 에 글자 len 개를 6 점 간격으로 (좁은 I i 1 l 은 한 점 오른쪽).
 * 처음 부를 때 화면 (DC,AA)-(12C,B4) 의 빈 곳을 떠 두고 늘 그것으로 칸을 지운다.
 * cursor 가 -1 이 아니면 그 자리에 색 3 밑줄. */
static void draw_field(int x, int y, const char *s, int len, int cursor)
{
    int i, xx;

    if (fld_saved == 0) {
        getimage(0xdc, 0xaa, 0x12c, 0xb4, fld_blank);
        fld_saved = 1;
    }
    putimage(x - 1, y, fld_blank, COPY_PUT);
    for (i = 1; i <= len; i++) {
        fld_ch[0] = s[i - 1];       /* NUL 이라도 len 까지 (빈 글자열이 되어 안 그려짐) */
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

/* 0CAB:0004  새 속성 세 칸 (파일 이름 8, 디거 이름 12, 보너스 5 글자) 고치기.
 * 돌려줌: 0 안 고침, 1 고침, 2 마지막으로 보너스에 숫자를 넣음.
 * ESC/Ctrl-C/F10/세 번째 칸에서 Enter 로 끝 (ESC 도 고친 것을 버리지 않는다). */
static int edit_fields(char *f0, char *f1, char *f2)
{
    char buf[3][15];
    int len[3], pos[3];
    int changed = 0, key, cur, i;
    char *f[3];

    f[0] = f0; f[1] = f1; f[2] = f2;
    memset(buf, 0, sizeof buf);     /* 원본은 초기값 없음 (len 너머는 안 보인다) */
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
            case 0x4b:                                  /* 왼쪽 */
                if (pos[cur] != 0)
                    pos[cur]--;
                break;
            case 0x4d:                                  /* 오른쪽 */
                if (pos[cur] != len[cur])
                    pos[cur]++;
                break;
            case 0x4f:                                  /* End */
                pos[cur] = len[cur];
                break;
            case 0x48: case 0x49:                       /* 위, PgUp: 커서 지우고 앞 칸 */
                draw_field(0xdc, cur * 16 + 0x74, buf[cur], len[cur], -1);
                if (cur == 0)
                    cur = 2;
                else if (cur == 1)
                    cur = 0;
                else if (cur == 2)
                    cur = 1;
                break;
            case 0x50: case 0x51:                       /* 아래, PgDn: 다음 칸 */
                draw_field(0xdc, cur * 16 + 0x74, buf[cur], len[cur], -1);
                if (cur == 0)
                    cur = 1;
                else if (cur == 1)
                    cur = 2;
                else if (cur == 2)
                    cur = 0;
                break;
            case 0x53:                                  /* Del (보너스 칸에서도 1) */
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
        case 0x0d:                                      /* Enter: 다음 칸, 마지막이면 끝 */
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
        case 0:                                         /* 파일 이름: 글자/숫자 8 */
            if (len[0] >= 8 || key == ' ' || !tc_isalnum(key))
                continue;
            changed = 1;
            break;
        case 1:                                         /* 디거 이름: 글자/빈칸 12 */
            if (len[1] >= 12)
                continue;
            if (key != ' ') {                           /* 빈칸은 changed 를 안 바꾼다 (원본 그대로) */
                if (!tc_isalpha(key))
                    continue;
                changed = 1;
            }
            break;
        case 2:                                         /* 보너스: 숫자 5 */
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

/* ---- 0AC9 모듈 (DS 1E27) ---- */
static char attr_bonus[10];         /* 0004: 보너스 점수 글자열 ("%u") */
static char attr_row[12];           /* 0012: 점수 표 한 줄 (11 글자) */

/* 0AC9:0005  속성 화면: 왼쪽에 최고 점수 표, 오른쪽에 옛 속성과 새 속성.
 * 쓸 수 있으면 새 속성을 고치고, 고쳤으면 [y/n] 을 물어 파일 이름을 바꾸고 저장한다. */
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

    /* 파일 이름에서 '.' 앞까지 (15 글자 안에 '.' 이 없으면 끝 0 도 없다) */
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
    setcolor(2);                    /* 첫 줄만 색 2, 나머지는 색 1 */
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
    /* 원본은 pic 의 먼 포인터를 DS:000E 에 두고 *(unsigned far *) 로 읽는다 */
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
    /* 이름이 같아도 rename 을 부른다 (실패해도 그만). 새 그림이면 ".pic" 가 없어 실패 */
    rename(oldname, fname);
    strcpy(names[sel], fname);
    /* sscanf(attr_bonus, "%u", pic): 빈 칸이면 그대로, 5 자리는 16 비트로 잘린다 */
    if (sscanf(attr_bonus, "%u", &bonus) == 1) {
        pic[0] = bonus & 0xff;
        pic[1] = (bonus >> 8) & 0xff;
    }
    for (i = 0; i <= 11; i++)
        pic[0x4b2 + i] = dname[i];
    if (changed == 2)               /* 보너스를 바꾸면 최고 점수 표를 비운다 */
        for (i = 0; i <= 0x6d; i++)
            pic[0x4be + i] = ' ';
    ld_savepic(sel, names, pic);
}

/* 0B29:000C  저장할까 묻기: Enter/Y 는 1, ESC/N 은 0 */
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

/* 0B8E:000B  새 그림: 목록 끝에 이름 ".pic" 를 붙이고, 빈 판(돌 'S' 두 개씩)과
 * 보너스 20000 으로 채운 뒤 속성 화면으로 (이름을 넣어야 저장된다) */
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
    pic[0] = 0x20;                  /* 보너스 0x4E20 = 20000 */
    pic[1] = 0x4e;
    for (i = 2; i <= 0x4b1; i++)
        pic[i] = ' ';
    for (i = 0x10; i < 0x4b1; i += 0x96)   /* 판마다 칸 14 */
        pic[i] = 'S';
    for (i = 0x90; i < 0x4b1; i += 0x96)   /* 판마다 칸 142 */
        pic[i] = 'S';
    pic[0x4b2] = 0;                 /* memcpy(pic+4B2, "", 1): 이름은 빈 글자열 */
    for (i = 0x4b3; i <= 0x52b; i++)
        pic[i] = ' ';
    ld_attr(n, names, pic, writable);
}

/* ---- 0D62 도움말 (DS 1F65) ----
 * 원본:
 *   int 10h/03 으로 커서 모양(CH,CL)을 읽어 두고 int 10h/01 CH=20h 로 커서를 숨긴다
 *   (REGS 는 DS:000C 의 정적 변수, BH 는 초기값 0).
 *   B800:0000..0F9F 를 0 으로, 속성 바이트를 모두 1Eh (파랑 바탕 노랑) 로.
 *   글의 줄 머리를 DS:001C 의 표(1000 줄까지, 넘치면 넘친다)에, 줄 수-25 를 DS:07EC 에.
 *   한 화면 = 25 줄, 줄마다 0 열은 비우고 1 열부터 '\n' 앞까지, 79 열까지 빈칸으로 채움
 *   (79 글자보다 긴 줄은 다음 줄로 넘친다).
 *   ESC(011B) 로 끝나면 커서 모양을 되돌리고 clrscr() (102E:0008).
 * 여기서는 같은 글자 화면을 help_scr 에 만들고, 키를 기다릴 때마다 stdout 에 25 줄을 찍는다.
 * 글은 CP866 (러시아어) 그대로 내보낸다. */
static u8       help_scr[0x8000];   /* B800:0000 글자 화면 (넘친 줄이 써도 되게 32K) */
static unsigned help_line[1000];    /* 001C */
static unsigned help_nlines;        /* 07EC */

static void help_show(void)
{
    sys_textscreen(help_scr);           /* 원본은 B800 에 바로 쓴다 */
}

/* 0D62:0003  도움말 넘기기: 위/아래 한 줄, PgUp/PgDn 24 줄, Home/End, ESC 끝.
 * 숫자판 글쇠(8 2 9 3 7 1)도 같다. */
void ld_help(const char *text)
{
    u8 attr = 0x1e;
    int top = 0, key = 0, si;
    unsigned di;

    /* int 10h/03, int 10h/01 CH=20h: 커서 숨기기 (여기서는 할 일 없음) */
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
    help_nlines -= 25;              /* 부호 없는 수: 25 줄보다 짧은 글이면 넘친다 (원본 그대로) */

    while (key != 0x11b) {
        switch (key) {
        case 0x5000: case 0x5032:   /* 아래 */
            top++;
            if ((unsigned)top > help_nlines)
                top = help_nlines;
            break;
        case 0x4800: case 0x4838:   /* 위 */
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
        ld_flushkeys();             /* 쌓인 글쇠 버리기: while (bioskey(1)) bioskey(0); */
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
    /* int 10h/01: 커서 모양 되돌리기, clrscr() */
}
