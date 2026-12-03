/* ============================================================================
 *  musvgm.c  -  background music and sound effects, AdLib (OPL2) VGM playback  ->  KOREAVGA.EXE
 * ----------------------------------------------------------------------------
 *  Plays songs on the AdLib instead of the original's PC speaker tune.  The songs are VGMs made by
 *  tools/mkmusic.py, all bundled in a single SOUND.DAT file.
 *      SOUND.DAT   0..7 "KRSND10"+0,  8..9 song count,
 *                  20 bytes per song (name 12 / start offset 4 / length 4), then the VGM data
 *      KTITLE.VGM  title menu   Arirang (looped)
 *      KGAME.VGM   in game      Korobeiniki + Arirang medley (looped)
 *      KCLEAR.VGM  stage clear  short tune (channel 5 left free)
 *      KOVER.VGM   game over    short tune
 *      KCOUNT.VGM  effect       "ding" when converting bonus to score (uses channel 5 only)
 *  Songs and effects stream independently, so they can sound at the same time.
 *  If there is no AdLib or no file, it silently does nothing.
 *  F1 (OPT_MUSIC in option_bits) turns songs off and on; they start on.
 *
 *  Other sound effects use the PC speaker as in the original and are stopped every clock tick (bgm_tick).
 * ========================================================================== */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>                /* uclock */
#include <pc.h>                  /* inportb, outportb */

#include "korea.h"

#define OPL_ADDR   0x388
#define OPL_DATA   0x389

#define SOUND_DAT  "sound.dat"
#define SOUND_MAGIC "KRSND10"

static const char *const song_file[] = {
    NULL, "KTITLE.VGM", "KGAME.VGM", "KCLEAR.VGM", "KOVER.VGM"
};
static const char *const effect_file[] = {
    "KCOUNT.VGM"
};

/* State for streaming one piece of VGM data */
typedef struct {
    unsigned char *buf;
    long           len, pos, loop;
    uclock_t       next;
    int            on;
} vgm_stream;

static int        opl_found = -1;          /* -1 not checked yet, 0 absent, 1 present */
static int        cur_song;                /* loaded song */
static int        paused;                  /* stopped with F1 */
static vgm_stream song;
static vgm_stream effect;
static int        effect_loaded = -1;      /* effect number loaded into effect.buf */

/* OPL2 needs a short rest after a register write - read the status port a few times */
static void opl_wait(int n)
{
    int i;
    for (i = 0; i < n; i++)
        (void)inportb(OPL_ADDR);
}

static void opl_write(int reg, int val)
{
    outportb(OPL_ADDR, (unsigned char)reg);
    opl_wait(6);
    outportb(OPL_DATA, (unsigned char)val);
    opl_wait(35);
}

/* Run timer 1 and see whether the status bits change */
static int opl_detect(void)
{
    unsigned char s1, s2;

    opl_write(4, 0x60);
    opl_write(4, 0x80);
    s1 = inportb(OPL_ADDR);
    opl_write(2, 0xFF);
    opl_write(4, 0x21);
    opl_wait(400);
    s2 = inportb(OPL_ADDR);
    opl_write(4, 0x60);
    opl_write(4, 0x80);
    return (s1 & 0xE0) == 0x00 && (s2 & 0xE0) == 0xC0;
}

static int opl_ready(void)
{
    if (opl_found < 0)
        opl_found = opl_detect();
    return opl_found;
}

/* While an effect is playing, leave the effect channel (5: key B5, volume 4A/4D) alone */
static void opl_silence(void)
{
    int keep = effect.on;
    int i;

    for (i = 0xB0; i <= 0xB8; i++)
        if (!(keep && i == 0xB5))
            opl_write(i, 0x00);                     /* key off */
    opl_write(0xBD, 0x00);                          /* rhythm section off */
    for (i = 0x40; i <= 0x55; i++)
        if (!(keep && (i == 0x4A || i == 0x4D)))
            opl_write(i, 0x3F);                     /* minimum volume */
}

/* Back to the chip's power-on state - so no sound tail is left at exit */
static void opl_reset(void)
{
    int i;

    opl_silence();
    for (i = 0x60; i <= 0x75; i++)
        opl_write(i, 0xFF);
    for (i = 0x80; i <= 0x95; i++)
        opl_write(i, 0xFF);
    for (i = 0x01; i <= 0xF5; i++)
        opl_write(i, 0x00);
}

static unsigned long le32(const unsigned char *p)
{
    return p[0] | (unsigned long)p[1] << 8 | (unsigned long)p[2] << 16 | (unsigned long)p[3] << 24;
}

static uclock_t samples_to_uclock(long n)
{
    return (uclock_t)((double)n * UCLOCKS_PER_SEC / 44100.0);
}

/* Find name in the SOUND.DAT index and read that whole VGM.  0 if not found */
static int stream_load(vgm_stream *s, const char *name)
{
    unsigned char head[10], entry[20];
    unsigned long off = 0, size = 0;
    int fd, count, i, found = 0;

    free(s->buf);
    s->buf = NULL;
    s->len = 0;
    s->on  = 0;

    fd = open(SOUND_DAT, O_RDONLY | O_BINARY);
    if (fd == -1)
        return 0;
    if (read(fd, head, 10) != 10 || memcmp(head, SOUND_MAGIC, 8) != 0) {
        close(fd);
        return 0;
    }
    count = head[8] | head[9] << 8;
    for (i = 0; i < count && !found; i++) {
        if (read(fd, entry, 20) != 20)
            break;
        if (strncmp((char *)entry, name, 12) == 0) {
            off   = le32(entry + 12);
            size  = le32(entry + 16);
            found = 1;
        }
    }
    if (!found || size < 0x40 || size > 1024L * 1024L ||
        lseek(fd, off, SEEK_SET) != (off_t)off || (s->buf = malloc(size)) == NULL) {
        close(fd);
        return 0;
    }
    s->len = read(fd, s->buf, size);
    close(fd);
    if (s->len < 0x40 || memcmp(s->buf, "Vgm ", 4) != 0) {
        free(s->buf);
        s->buf = NULL;
        return 0;
    }
    return 1;
}

/* Start streaming from the beginning */
static void stream_start(vgm_stream *s)
{
    unsigned long loop, data;

    loop = le32(s->buf + 0x1C);                     /* loop start (relative) */
    s->loop = loop ? (long)(0x1C + loop) : 0;
    if (s->loop >= s->len)
        s->loop = 0;
    data = le32(s->buf + 0x34);                     /* data start (version 1.50 and later) */
    s->pos  = data ? (long)(0x34 + data) : 0x40;
    s->next = uclock();
    s->on   = 1;
}

/* Send the commands that are due to the chip.  0 when finished */
static int stream_poll(vgm_stream *s)
{
    uclock_t now;
    unsigned char c;
    const unsigned char *b = s->buf;

    now = uclock();
    if (now > s->next + UCLOCKS_PER_SEC / 4)        /* if far behind, catch up to now */
        s->next = now;

    while (now >= s->next) {
        if (s->pos >= s->len) {
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        }
        c = b[s->pos];
        if (c == 0x5A) {                            /* OPL2 register write */
            opl_write(b[s->pos + 1], b[s->pos + 2]);
            s->pos += 3;
        } else if (c == 0x61) {                     /* wait n samples */
            s->next += samples_to_uclock(b[s->pos + 1] | b[s->pos + 2] << 8);
            s->pos += 3;
        } else if (c == 0x62) {
            s->next += samples_to_uclock(735);
            s->pos++;
        } else if (c == 0x63) {
            s->next += samples_to_uclock(882);
            s->pos++;
        } else if (c >= 0x70 && c <= 0x7F) {
            s->next += samples_to_uclock((c & 15) + 1);
            s->pos++;
        } else if (c == 0x66) {                     /* end */
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        } else if (c >= 0x51 && c <= 0x5F) {        /* other chip - skip */
            s->pos += 3;
        } else {
            s->pos++;
        }
        now = uclock();
    }
    return 1;
}

static void start_song(void)
{
    int i;

    for (i = 0x20; i <= 0xF5; i++)
        opl_write(i, 0x00);
    opl_write(0x01, 0x20);                          /* allow waveform select */
    opl_silence();
    stream_start(&song);
}

static void stop_song(void)
{
    if (song.on) {
        song.on = 0;
        opl_silence();
    }
}

static void music_exit(void)
{
    song.on = effect.on = 0;
    if (opl_found == 1)
        opl_reset();
}

void music_init(void)
{
    option_bits |= OPT_MUSIC;
    atexit(music_exit);
}

/* ---------------------------------------------------------------------------
 *  Changes the song.  If the same song is already playing, leaves it alone.
 * ------------------------------------------------------------------------- */
void music_play(int which)
{
    if (!opl_ready())
        return;
    if (which == cur_song && (song.on || paused))
        return;

    stop_song();
    paused = 0;
    cur_song = which;
    if (which == SONG_NONE || !stream_load(&song, song_file[which]))
        return;
    if (option_bits & OPT_MUSIC)
        start_song();
    else
        paused = 1;
}

/* ---------------------------------------------------------------------------
 *  Sound effect - starts from the beginning independently of the song (restarts if the same effect was playing).
 *  The instruments are rewritten inside the VGM each time, so it sounds right even after a song resets the chip.
 * ------------------------------------------------------------------------- */
void music_effect(int which)
{
    if (!opl_ready())
        return;
    if (effect_loaded != which) {
        effect_loaded = -1;
        if (!stream_load(&effect, effect_file[which]))
            return;
        effect_loaded = which;
    }
    opl_write(0x01, 0x20);
    stream_start(&effect);
}

/* ---------------------------------------------------------------------------
 *  Called continuously while wait_tick / get_key wait.
 * ------------------------------------------------------------------------- */
void music_poll(void)
{
    if (song.on && !stream_poll(&song))
        stop_song();
    if (effect.on && !stream_poll(&effect))
        effect.on = 0;
}

/* ---------------------------------------------------------------------------
 *  In place of the original music_play - every clock tick.
 *  Applies F1 music on/off, and like the original stops PC speaker effects so they
 *  sound for only one tick.
 * ------------------------------------------------------------------------- */
void bgm_tick(void)
{
    sound_off();

    if (!(option_bits & OPT_MUSIC)) {
        if (song.on) {
            stop_song();
            paused = 1;
        }
    } else if (paused && song.buf) {
        paused = 0;
        start_song();
    }
}
