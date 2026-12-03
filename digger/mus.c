/* mus.c - 개선판(DIGVGA) 배경음악: 애드립(OPL2) VGM 재생
 *
 * 원판 음악은 PC 스피커 (music(0) 보너스, music(1) 게임, music(2) 죽음).  이 판은
 * tools/mkmusic.py 가 원판 가락으로 편곡한 곡(SOUND.DAT)을 애드립으로 울리고,
 * 그동안 스피커 음악은 소리만 끈다 (음악 걸음과 상태는 원판 그대로 돈다).
 * 효과음은 원판 그대로 스피커.
 *
 *     SOUND.DAT   0..7 "DGSND10"+0,  8..9 곡 수,
 *                 곡마다 20바이트 (이름 12 / 시작 위치 4 / 길이 4), 그 뒤 VGM 자료
 *
 * 들리는가는 게임 상태를 그대로 따른다: 소리 끔(F9), 음악 끔(F7), 멈춤(빈칸) 동안은
 * 조용히 멈췄다가 이어서 울린다 (원판도 그동안 음악 걸음이 멈춘다).
 * 애드립이 없거나 SOUND.DAT 가 없으면 원판처럼 스피커로 울린다.
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <pc.h>
#include "dig.h"
#include "mus.h"

#define OPL_ADDR    0x388
#define OPL_DATA    0x389
#define SOUND_DAT   "SOUND.DAT"
#define SOUND_MAGIC "DGSND10"
#define PIT_HZ      1193182u

static const char *const song_file[MUS_SONGS] = { "DGBONUS.VGM", "DGGAME.VGM", "DGDEATH.VGM" };

typedef struct {
    u8  *buf;
    long len, pos, loop;
    int  loaded;                        /* 0 아직, 1 읽음, -1 없음 */
} vgm_stream;

static int        opl_found = -1;
static vgm_stream track[MUS_SONGS];
static int        song = -1;            /* 지금 울리는 곡 */
static int        held;                 /* 들리지 않게 멈춘 중 */
static u32        next;                 /* 다음 명령 시각 (PIT 클록) */
static u32        held_at;
static u32        frac;                 /* 샘플 -> PIT 클록 나머지 */
static u32        nwrites;              /* 시험 기록용: 칩에 보낸 수 */

static void opl_wait(int n)
{
    int i;
    for (i = 0; i < n; i++)
        (void)inportb(OPL_ADDR);
}

static void opl_write(int reg, int val)
{
    nwrites++;
    outportb(OPL_ADDR, (u8)reg);
    opl_wait(6);
    outportb(OPL_DATA, (u8)val);
    opl_wait(35);
}

static int opl_detect(void)
{
    u8 s1, s2;
    opl_write(4, 0x60);
    opl_write(4, 0x80);
    s1 = inportb(OPL_ADDR);
    opl_write(2, 0xff);
    opl_write(4, 0x21);
    opl_wait(400);
    s2 = inportb(OPL_ADDR);
    opl_write(4, 0x60);
    opl_write(4, 0x80);
    return (s1 & 0xe0) == 0x00 && (s2 & 0xe0) == 0xc0;
}

static void opl_silence(void)
{
    int i;
    for (i = 0xb0; i <= 0xb8; i++)
        opl_write(i, 0x00);
    opl_write(0xbd, 0x00);
    for (i = 0x40; i <= 0x55; i++)
        opl_write(i, 0x3f);
}

static void opl_reset(void)
{
    int i;
    opl_silence();
    for (i = 0x01; i <= 0xf5; i++)
        opl_write(i, 0x00);
}

static u32 le32(const u8 *p)
{
    return p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24;
}

/* SOUND.DAT 목차에서 이름을 찾아 읽어 온다 */
static int stream_load(vgm_stream *s, const char *name)
{
    u8 head[10], entry[20];
    u32 off = 0, size = 0;
    int count, i, found = 0;
    FILE *f;

    s->loaded = -1;
    if (!(f = fopen(SOUND_DAT, "rb")))
        return 0;
    if (fread(head, 1, 10, f) != 10 || memcmp(head, SOUND_MAGIC, 8) != 0) {
        fclose(f);
        return 0;
    }
    count = head[8] | head[9] << 8;
    for (i = 0; i < count && !found; i++) {
        if (fread(entry, 1, 20, f) != 20)
            break;
        if (strncmp((char *)entry, name, 12) == 0) {
            off = le32(entry + 12);
            size = le32(entry + 16);
            found = 1;
        }
    }
    if (!found || size < 0x40 || size > 1024L * 1024L || fseek(f, off, SEEK_SET) != 0 ||
        !(s->buf = malloc(size))) {
        fclose(f);
        return 0;
    }
    s->len = fread(s->buf, 1, size, f);
    fclose(f);
    if (s->len < 0x40 || memcmp(s->buf, "Vgm ", 4) != 0) {
        free(s->buf);
        s->buf = 0;
        return 0;
    }
    s->loaded = 1;
    return 1;
}

static void stream_rewind(vgm_stream *s)
{
    u32 loop = le32(s->buf + 0x1c), data = le32(s->buf + 0x34);
    s->loop = loop ? (long)(0x1c + loop) : 0;
    if (s->loop >= s->len)
        s->loop = 0;
    s->pos = data ? (long)(0x34 + data) : 0x40;
    next = sys_pit_now();
    frac = 0;
}

/* 44100 Hz 샘플 n 개만큼 시각을 민다 */
static void wait_samples(u32 n)
{
    u64 t = (u64)n * PIT_HZ + frac;
    next += (u32)(t / 44100);
    frac = (u32)(t % 44100);
}

/* 시각이 된 명령을 칩에 보낸다.  끝나면 0 */
static int stream_poll(vgm_stream *s)
{
    u32 now = sys_pit_now();
    const u8 *b = s->buf;
    u8 c;
    if ((i32)(now - next) > (i32)(PIT_HZ / 4))       /* 너무 뒤졌으면 지금부터 */
        next = now;
    while ((i32)(now - next) >= 0) {
        if (s->pos >= s->len) {
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        }
        c = b[s->pos];
        if (c == 0x5a) {
            opl_write(b[s->pos + 1], b[s->pos + 2]);
            s->pos += 3;
        } else if (c == 0x61) {
            wait_samples(b[s->pos + 1] | b[s->pos + 2] << 8);
            s->pos += 3;
        } else if (c == 0x62) {
            wait_samples(735);
            s->pos++;
        } else if (c == 0x63) {
            wait_samples(882);
            s->pos++;
        } else if (c >= 0x70 && c <= 0x7f) {
            wait_samples((c & 15) + 1);
            s->pos++;
        } else if (c == 0x66) {
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        } else if (c >= 0x51 && c <= 0x5f) {
            s->pos += 3;
        } else
            s->pos++;
    }
    return 1;
}

void mus_init(void)
{
    int i;
    opl_found = opl_detect();
    if (!opl_found)
        return;
    opl_reset();
    opl_write(0x01, 0x20);
    for (i = 0; i < MUS_SONGS; i++)       /* 하나라도 있으면 애드립으로 */
        if (stream_load(&track[i], song_file[i]))
            return;
    opl_found = 0;
}

void mus_shutdown(void)
{
    if (opl_found == 1)
        opl_reset();
    song = -1;
}

/* 애드립이 음악을 맡는가 (그러면 스피커 음악은 끈다) */
int mus_active(void)
{
    return opl_found == 1;
}

/* 원판 music(tune): 곡을 처음부터 */
void mus_play(int tune)
{
    vgm_stream *s;
    if (opl_found != 1)
        return;
    if (song >= 0)
        opl_silence();
    song = -1;
    held = 0;
    if (tune < 0 || tune >= MUS_SONGS)
        return;
    s = &track[tune];
    if (s->loaded == 0)
        stream_load(s, song_file[tune]);
    if (s->loaded < 0)
        return;
    stream_rewind(s);
    opl_write(0x01, 0x20);
    song = tune;
}

/* 원판 musicoff() */
void mus_stop(void)
{
    mus_play(-1);
}

/* 멈췄던 곡을 이어서: 멈출 때 음색 크기를 지웠으니 곡 머리(음색 설정)를 다시 보낸다 */
static void resume(void)
{
    vgm_stream *s = &track[song];
    long keep = s->pos;
    u32 nx = next + (sys_pit_now() - held_at), fr = frac;
    stream_rewind(s);
    while (s->pos < s->len && s->buf[s->pos] == 0x5a) {
        opl_write(s->buf[s->pos + 1], s->buf[s->pos + 2]);
        s->pos += 3;
    }
    s->pos = keep;
    next = nx;
    frac = fr;
}

/* 시험 기록: 애드립, 지금 곡, 멈춤, 보낸 수 */
void mus_status(char *buf)
{
    sprintf(buf, "opl %d song %d held %d writes %lu", opl_found, song, held, (unsigned long)nwrites);
}

/* 기다리는 곳마다 (sys_present) 부른다 */
void mus_poll(void)
{
    int audible;
    if (opl_found != 1 || song < 0)
        return;
    /* 원판 soundint: 소리 켬(4566) 이고 멈춤(45D2) 아니고 음악 켬(F7) 일 때만 음악이 걷는다 */
    audible = DW(0x4566) && !DW(0x45d2) && g_musicon;
    if (!audible) {
        if (!held) {
            held = 1;
            held_at = sys_pit_now();
            opl_silence();
        }
        return;
    }
    if (held) {
        held = 0;
        resume();
    }
    if (!stream_poll(&track[song])) {
        opl_silence();
        song = -1;
    }
}
