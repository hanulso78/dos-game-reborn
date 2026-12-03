/* ld_pic.c - loader: read/write picture (PIC) files, put into the game image, take back high scores
 *   0957:0004 ld_loadpic    098E:0007 pic_pack    098E:00A9 pic_unpack
 *   0957:02C3 old format check     0B82:0002 ld_savepic  09A2:0009 ld_patch   09C0:0008 ld_savescores
 *
 * File layout (a compacted form of the memory layout in ld.h):
 *   0000  bonus score
 *   0002  two level cells per byte: the first 600 cells (levels 1..4) are the ones digit, the last 600 cells (levels 5..8) the tens digit
 *         (0 ' ', 1 'H', 2 'V', 3 'S', 4 'C', 5 'B')
 *   025A  name 12 + score table 110 bytes, each -0x28
 *   02D4  key (= sum of the decoded bytes 0..2D3); 0..2D3 are XORed with (key + position)
 *   File length 0x2D4 is the old format (not scrambled), 0x2D5 is scrambled but not checked, 0x2D6 is the current format.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dig.h"
#include "ld.h"
#include "bgi.h"
#include "sys.h"

extern const u16 game_bonus_imm_init[4];

static const char celltab[8] = " HVSCB";          /* 1dfc:000C */

/* 0957:02C3: check whether it is an old-format (0x2D4 bytes) file - are the level bytes and characters all valid values */
static int oldpic_valid(const u8 *pic)
{
    static const u8 packed[36] = {                /* 1de8:0006 */
        0, 1, 2, 3, 4, 5, 10, 11, 12, 13, 14, 15, 20, 21, 22, 23, 24, 25,
        30, 31, 32, 33, 34, 35, 40, 41, 42, 43, 44, 45, 50, 51, 52, 53, 54, 55
    };
    static const char chars[39] = ".ABCDEFGHIJKLMNOPQRSTUVWXYZ 1234567890";   /* 1de8:002A */
    int n = strlen(chars), i, k, ok;
    for (i = 2; i <= 0x259; i++) {
        ok = 0;
        for (k = 0; k <= 0x23; k++)
            if (pic[i] == packed[k])
                ok = 1;
        if (!ok)
            return 0;
    }
    for (i = 0x25a; i <= 0x2d3; i++) {
        ok = 0;
        for (k = 0; k <= n; k++)                  /* <= : also accepts the terminating 0 (as in the original) */
            if ((u8)(pic[i] + 0x28) == (u8)chars[k])
                ok = 1;
        if (!ok)
            return 0;
    }
    return 1;
}

static int cellidx(u8 c)
{
    int k = 0;
    while (k < 7 && (u8)celltab[k] != c)          /* the original searches endlessly */
        k++;
    return k;
}

/* 098E:0007: memory layout -> file layout (in place) */
void pic_pack(u8 *pic)
{
    int i;
    for (i = 0; i <= 0x257; i++) {
        int lo = cellidx(pic[2 + i]), hi = cellidx(pic[0x25a + i]);
        pic[2 + i] = hi * 10 + lo;
    }
    for (i = 0x4b2; i <= 0x52b; i++)
        pic[i - 0x258] = pic[i] - 0x28;
    for (i = 0x2d4; i <= 0x52b; i++)
        pic[i] = 0;
}

/* 098E:00A9: file layout -> memory layout */
void pic_unpack(u8 *pic)
{
    int i;
    for (i = 0x4b2; i <= 0x52b; i++)
        pic[i] = pic[i - 0x258] + 0x28;
    for (i = 0; i <= 0x257; i++) {
        int v = pic[2 + i], hi = v / 10, lo = v - hi * 10;
        pic[2 + i] = celltab[lo & 7];
        pic[0x25a + i] = celltab[hi & 7];
    }
}

static void fatal(const char *fmt, const char *fn, int term)
{
    closegraph();
    sys_shutdown();
    printf(fmt, fn);
    if (term)
        printf("Termination ...\n\n");
    exit(0);
}

/* 0957:0004: read picture sel into pic (in memory layout) */
void ld_loadpic(u8 *pic, int sel, char names[][NAMELEN], int writable)
{
    char fn[NAMELEN + 1], found[16];
    u8 tmp[PIC_SIZE];
    FILE *f;
    long size;
    int i;
    memset(pic, 0, PIC_SIZE);
    for (i = 0; i <= 8; i++) {                    /* append ".pic" if there is no dot */
        if (names[sel][i] == '.')
            break;
        if (names[sel][i] == 0) {
            strcat(names[sel] + i, ".pic");
            break;
        }
    }
    memcpy(fn, names[sel], NAMELEN);
    fn[NAMELEN] = 0;
    if (ld_findfirst(fn, found) != 0)
        fatal("\nError: File not found %s\n\n", fn, 0);
    f = fopen(fn, "rb");
    size = 0;
    if (f) {
        fread(pic, PIC_FILE, 1, f);
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fclose(f);
    }
    if (size == 0x2d4) {
        if (!oldpic_valid(pic))
            fatal("\nError checking picture file %s (for old version Digger's Loader)\n", fn, 1);
        pic_unpack(pic);
        memcpy(tmp, pic, PIC_SIZE);
        if (writable == 1)                        /* rewrite it in the new format */
            ld_savepic(sel, names, tmp);
    } else if (size == 0x2d5) {
        u8 key = pic[0x2d4];
        for (i = 0; i <= 0x2d3; i++)
            pic[i] ^= (u8)(key + i);
        pic_unpack(pic);
    } else if (size == 0x2d6) {
        u8 key = pic[0x2d4], sum = 0;
        for (i = 0; i <= 0x2d3; i++)
            pic[i] ^= (u8)(key + i);
        for (i = 0; i <= 0x2d3; i++)
            sum += pic[i];
        if (sum != key)
            fatal("\nError check summa picture file %s\n", fn, 1);
        pic_unpack(pic);
    } else
        fatal("\nFile %s is not a valid picture file for Digger's Loader\n", fn, 1);
}

/* 0B82:0002: write pic as picture sel (pic is left converted to the file layout) */
void ld_savepic(int sel, char names[][NAMELEN], u8 *pic)
{
    char fn[NAMELEN + 1];
    u8 sum = 0;
    FILE *f;
    int i;
    pic_pack(pic);
    for (i = 0; i <= 0x2d3; i++)
        sum += pic[i];
    for (i = 0; i <= 0x2d3; i++)
        pic[i] ^= (u8)(sum + i);
    pic[0x2d4] = sum;
    pic[0x2d5] = 0;
    memcpy(fn, names[sel], NAMELEN);
    fn[NAMELEN] = 0;
    f = fopen(fn, "wb");
    if (f) {                                      /* the original does not check whether it opened */
        fwrite(pic, PIC_FILE, 1, f);
        fclose(f);
    }
}

/* ---- game image ----
 * The original keeps the LZW-decompressed game image (0xE100 bytes) in loader memory, overwrites the picture into it per level,
 * and copies it into fresh memory to run each time the game is played.  Here only the game data segment and
 * the bonus immediates in the code are needed. */
static u8 image_ds[0x5390];
static u16 image_imm[4];
static int image_ok;

/* 09A2:0009 */
void ld_patch(const u8 *pic)
{
    static const char mikel[14] = "MIKEL SOFT 90";   /* 1dfd:000A, pause text */
    u16 bonus = pic[0] | pic[1] << 8;
    if (!image_ok) {
        memcpy(image_ds, game_ds_init, game_ds_size);
        image_ok = 1;
    }
    image_imm[0] = image_imm[1] = image_imm[2] = image_imm[3] = bonus;   /* CS:5EF4 6038 60F6 7940 */
    memcpy(image_ds + 0x4b0e, pic + 2, 0x4b0);       /* 8 levels */
    memcpy(image_ds + 0x5018, pic + 0x4b2, 12);      /* name */
    memcpy(image_ds + 0x508b, mikel, 13);
    memcpy(image_ds + 0x47, pic + 0x4be, 0x6e);      /* high scores */
}

void ld_newgame(void)
{
    if (!image_ok) {
        memcpy(image_ds, game_ds_init, game_ds_size);
        memcpy(image_imm, game_bonus_imm_init, sizeof image_imm);
        image_ok = 1;
    }
    memcpy(D, image_ds, game_ds_size);
    memcpy(bonus_imm, image_imm, sizeof bonus_imm);
}

/* 09C0:0008: after the game ends, write the high scores into the picture file if they changed
 * (the original searches for the 's' after "Windmill" in the memory where the game was: game DS:0047) */
void ld_savescores(u8 *pic, int sel, char names[][NAMELEN])
{
    char fn[NAMELEN + 1];
    const u8 *sc = D + 0x47;
    int i, changed = 0;
    u8 sum = 0;
    FILE *f;
    for (i = 0; i <= 0x6d; i++)
        if (pic[0x4be + i] != sc[i])
            changed = 1;
    if (!changed)
        return;
    for (i = 0; i <= 0x6d; i++)
        pic[0x4be + i] = sc[i];
    pic_pack(pic);
    for (i = 0; i <= 0x2d3; i++)
        sum += pic[i];
    for (i = 0; i <= 0x2d3; i++)
        pic[i] ^= (u8)(sum + i);
    pic[0x2d4] = sum;
    pic[0x2d5] = 0;
    memcpy(fn, names[sel], NAMELEN);
    fn[NAMELEN] = 0;
    f = fopen(fn, "wb");
    if (f) {
        fwrite(pic, PIC_FILE, 1, f);
        fclose(f);
    }
}
