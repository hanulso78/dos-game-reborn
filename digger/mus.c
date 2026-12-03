/* mus.c - remaster (DIGVGA) background music: AdLib (OPL2) VGM playback
 *
 * The original music is PC speaker (music(0) bonus, music(1) game, music(2) death).  This build
 * plays on AdLib the songs arranged from the original melodies by tools/mkmusic.py (SOUND.DAT),
 * and meanwhile only silences the speaker music (music steps and state run exactly as in the original).
 * Sound effects stay on the speaker as in the original.
 *
 *     SOUND.DAT   0..7 "DGSND10"+0,  8..9 song count,
 *                 20 bytes per song (name 12 / start offset 4 / length 4), then VGM data
 *
 * Audibility follows the game state: during sound off (F9), music off (F7) and pause (space)
 * it stops silently and resumes afterwards (the original's music steps also stop meanwhile).
 * Without AdLib or SOUND.DAT it plays on the speaker like the original.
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
    int  loaded;                        /* 0 not yet, 1 loaded, -1 missing */
} vgm_stream;

static int        opl_found = -1;
static vgm_stream track[MUS_SONGS];
static int        song = -1;            /* song now playing */
static int        held;                 /* paused so it is not heard */
static u32        next;                 /* time of the next command (PIT clocks) */
static u32        held_at;
static u32        frac;                 /* samples -> PIT clocks remainder */
static u32        nwrites;              /* for test logging: writes sent to the chip */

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

/* Find the name in the SOUND.DAT index and load it */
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

/* Advance time by n samples at 44100 Hz */
static void wait_samples(u32 n)
{
    u64 t = (u64)n * PIT_HZ + frac;
    next += (u32)(t / 44100);
    frac = (u32)(t % 44100);
}

/* Send due commands to the chip.  0 when finished */
static int stream_poll(vgm_stream *s)
{
    u32 now = sys_pit_now();
    const u8 *b = s->buf;
    u8 c;
    if ((i32)(now - next) > (i32)(PIT_HZ / 4))       /* too far behind: start from now */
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
    for (i = 0; i < MUS_SONGS; i++)       /* use AdLib if there is at least one */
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

/* Does AdLib handle the music (then the speaker music is turned off) */
int mus_active(void)
{
    return opl_found == 1;
}

/* Original music(tune): song from the beginning */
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

/* Original musicoff() */
void mus_stop(void)
{
    mus_play(-1);
}

/* Resume a paused song: the instrument volumes were cleared on pause, so resend the song header (instrument setup) */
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

/* Test log: AdLib, current song, paused, writes sent */
void mus_status(char *buf)
{
    sprintf(buf, "opl %d song %d held %d writes %lu", opl_found, song, held, (unsigned long)nwrites);
}

/* Called at every waiting point (sys_present) */
void mus_poll(void)
{
    int audible;
    if (opl_found != 1 || song < 0)
        return;
    /* Original soundint: music advances only when sound is on (4566), not paused (45D2) and music on (F7) */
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
