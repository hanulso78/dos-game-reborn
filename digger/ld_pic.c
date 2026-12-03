/* ld_pic.c - 로더: 그림(PIC) 파일 읽기/쓰기, 게임 이미지에 넣기, 최고 점수 되받기
 *   0957:0004 ld_loadpic    098E:0007 pic_pack    098E:00A9 pic_unpack
 *   0957:02C3 옛 판 검사     0B82:0002 ld_savepic  09A2:0009 ld_patch   09C0:0008 ld_savescores
 *
 * 파일 모양 (ld.h 의 메모리 모양을 줄인 것):
 *   0000  보너스 점수
 *   0002  판 두 칸을 한 바이트로: 앞 600 칸(판 1..4)이 일의 자리, 뒤 600 칸(판 5..8)이 십의 자리
 *         (0 ' ', 1 'H', 2 'V', 3 'S', 4 'C', 5 'B')
 *   025A  이름 12 + 점수표 110 바이트, 저마다 -0x28
 *   02D4  열쇠 (= 0..2D3 을 푼 바이트들의 합), 0..2D3 은 (열쇠 + 자리) 로 XOR
 *   파일 길이 0x2D4 는 옛 판(섞지 않음), 0x2D5 는 섞었지만 검사 안 함, 0x2D6 이 지금 판.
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

/* 0957:02C3: 옛 판(0x2D4 바이트) 파일인지 본다 - 판 바이트와 글자가 모두 쓸 수 있는 값인가 */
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
        for (k = 0; k <= n; k++)                  /* <= : 끝의 0 도 받아 준다 (원본 그대로) */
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
    while (k < 7 && (u8)celltab[k] != c)          /* 원본은 끝없이 찾는다 */
        k++;
    return k;
}

/* 098E:0007: 메모리 모양 -> 파일 모양 (그 자리에서) */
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

/* 098E:00A9: 파일 모양 -> 메모리 모양 */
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

/* 0957:0004: 그림 sel 을 읽어 pic 에 (메모리 모양으로) */
void ld_loadpic(u8 *pic, int sel, char names[][NAMELEN], int writable)
{
    char fn[NAMELEN + 1], found[16];
    u8 tmp[PIC_SIZE];
    FILE *f;
    long size;
    int i;
    memset(pic, 0, PIC_SIZE);
    for (i = 0; i <= 8; i++) {                    /* 점이 없으면 ".pic" 를 붙인다 */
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
        if (writable == 1)                        /* 새 모양으로 다시 써 둔다 */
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

/* 0B82:0002: pic 을 그림 sel 로 쓴다 (pic 은 파일 모양으로 바뀐 채 남는다) */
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
    if (f) {                                      /* 원본은 열렸는지 보지 않는다 */
        fwrite(pic, PIC_FILE, 1, f);
        fclose(f);
    }
}

/* ---- 게임 이미지 ----
 * 원본은 LZW 로 푼 게임 이미지(0xE100 바이트)를 로더 메모리에 두고 판마다 그림을 덮어쓴 뒤,
 * 게임을 할 때마다 새 메모리로 베껴 돌린다.  여기서는 게임 데이터 세그먼트와
 * 코드 안의 보너스 즉치값만 두면 된다. */
static u8 image_ds[0x5390];
static u16 image_imm[4];
static int image_ok;

/* 09A2:0009 */
void ld_patch(const u8 *pic)
{
    static const char mikel[14] = "MIKEL SOFT 90";   /* 1dfd:000A, 멈춤 글자 */
    u16 bonus = pic[0] | pic[1] << 8;
    if (!image_ok) {
        memcpy(image_ds, game_ds_init, game_ds_size);
        image_ok = 1;
    }
    image_imm[0] = image_imm[1] = image_imm[2] = image_imm[3] = bonus;   /* CS:5EF4 6038 60F6 7940 */
    memcpy(image_ds + 0x4b0e, pic + 2, 0x4b0);       /* 판 8 개 */
    memcpy(image_ds + 0x5018, pic + 0x4b2, 12);      /* 이름 */
    memcpy(image_ds + 0x508b, mikel, 13);
    memcpy(image_ds + 0x47, pic + 0x4be, 0x6e);      /* 최고 점수 */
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

/* 09C0:0008: 게임이 끝난 뒤 최고 점수가 바뀌었으면 그림 파일에 써 넣는다
 * (원본은 게임이 있던 메모리에서 "Windmill" 다음의 's' 를 찾는다: 게임 DS:0047) */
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
