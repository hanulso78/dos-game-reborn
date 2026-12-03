/* ============================================================================
 *  musvgm.c  -  background music, AdLib (OPL2) VGM playback  ->  KVVGA.EXE
 * ----------------------------------------------------------------------------
 *  The original repeated one tune on the PC speaker from the timer interrupt.  This version
 *  plays new tunes composed by tools/mkmusic.py (SOUND.DAT) on the AdLib.
 *      SOUND.DAT   0..7 "KVSND10"+0,  8..9 song count,
 *                  20 bytes per song (name 12 / start offset 4 / length 4), followed by VGM data
 *      KVTITLE  title/menu (looped)        KVGAME  in game (looped)
 *      KVBEAT   in game, F3 (looped)        KVCLEAR stage clear
 *      KVDIE    death                       KVOVER  game over
 *
 *  The game tune plays only when the original's music played - while the timer handler is
 *  installed.  While paused with F1, viewing the map, dying or digging sideways with the pickaxe,
 *  it stops like the original and then resumes.  Pressing F3 (original: music <-> tick-tock) switches between the tune
 *  and a percussion-only version.
 *  Sound effects are on the PC speaker as in the original.  Without an AdLib or the file, it silently does nothing.
 * ========================================================================== */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <pc.h>

#include "kv.h"

#define OPL_ADDR    0x388
#define OPL_DATA    0x389
#define SOUND_DAT   "sound.dat"
#define SOUND_MAGIC "KVSND10"

enum { TRACK_NONE, TRACK_TITLE, TRACK_GAME, TRACK_BEAT, TRACK_CLEAR, TRACK_DIE, TRACK_OVER, TRACKS };

static const char *const track_file[TRACKS] = {
    NULL, "KVTITLE.VGM", "KVGAME.VGM", "KVBEAT.VGM", "KVCLEAR.VGM", "KVDIE.VGM", "KVOVER.VGM"
};

typedef struct {
    unsigned char *buf;
    long           len, pos, loop;
    uclock_t       next;
    int            started, loaded;
} vgm_stream;

static int        opl_found = -1;
static vgm_stream track[TRACKS];
static int        song = SONG_NONE;          /* tune chosen with music_play */
static int        sounding = TRACK_NONE;     /* track currently being streamed to the chip */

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

static void opl_silence(void)
{
    int i;

    for (i = 0xB0; i <= 0xB8; i++)
        opl_write(i, 0x00);
    opl_write(0xBD, 0x00);
    for (i = 0x40; i <= 0x55; i++)
        opl_write(i, 0x3F);
}

static void opl_reset(void)
{
    int i;

    opl_silence();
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

/* Find a name in the SOUND.DAT index and load it */
static int stream_load(vgm_stream *s, const char *name)
{
    unsigned char head[10], entry[20];
    unsigned long off = 0, size = 0;
    int fd, count, i, found = 0;

    s->loaded = -1;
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
            off = le32(entry + 12);
            size = le32(entry + 16);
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
    s->loaded = 1;
    return 1;
}

static void stream_rewind(vgm_stream *s)
{
    unsigned long loop = le32(s->buf + 0x1C), data = le32(s->buf + 0x34);

    s->loop = loop ? (long)(0x1C + loop) : 0;
    if (s->loop >= s->len)
        s->loop = 0;
    s->pos = data ? (long)(0x34 + data) : 0x40;
    s->started = 1;
}

/* Send the commands that are due to the chip.  0 when finished */
static int stream_poll(vgm_stream *s)
{
    uclock_t now = uclock();
    const unsigned char *b = s->buf;
    unsigned char c;

    if (now > s->next + UCLOCKS_PER_SEC / 4)
        s->next = now;
    while (now >= s->next) {
        if (s->pos >= s->len) {
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        }
        c = b[s->pos];
        if (c == 0x5A) {
            opl_write(b[s->pos + 1], b[s->pos + 2]);
            s->pos += 3;
        } else if (c == 0x61) {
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
        } else if (c == 0x66) {
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        } else if (c >= 0x51 && c <= 0x5F) {
            s->pos += 3;
        } else {
            s->pos++;
        }
        now = uclock();
    }
    return 1;
}

static void music_exit(void)
{
    if (opl_found == 1)
        opl_reset();
}

static int ready(void)
{
    if (opl_found < 0) {
        opl_found = opl_detect();
        if (opl_found)
            atexit(music_exit);
    }
    return opl_found;
}

/* Switch to track t.  If restart, from the beginning; otherwise from where it stopped */
static void switch_to(int t, int restart)
{
    vgm_stream *s;

    if (t == sounding && !restart)
        return;
    if (sounding != TRACK_NONE)
        opl_silence();
    sounding = TRACK_NONE;
    if (t == TRACK_NONE)
        return;
    s = &track[t];
    if (s->loaded == 0 && !stream_load(s, track_file[t]))
        return;
    if (s->loaded < 0)
        return;
    /* The instruments are set only at the start of the tune, so even when resuming, replay them from the start */
    if (restart || !s->started || s->loop == 0) {
        stream_rewind(s);
    } else {
        long keep = s->pos;
        stream_rewind(s);
        s->next = uclock();
        stream_poll(s);                         /* resend only the instrument setup at the head (up to the first rest) */
        s->pos = keep;
    }
    opl_write(0x01, 0x20);
    s->next = uclock();
    sounding = t;
}

/* ---------------------------------------------------------------------------
 *  Choose a tune.  SONG_GAME plays only while the timer handler is installed.
 * ------------------------------------------------------------------------- */
void music_play(int which)
{
    if (!ready())
        return;
    song = which;
    switch (which) {
    case SONG_TITLE: switch_to(TRACK_TITLE, sounding != TRACK_TITLE); break;
    case SONG_CLEAR: switch_to(TRACK_CLEAR, 1); break;
    case SONG_DIE:   switch_to(TRACK_DIE, 1);   break;
    case SONG_OVER:  switch_to(TRACK_OVER, 1);  break;
    case SONG_GAME:  track[TRACK_GAME].started = track[TRACK_BEAT].started = 0;
                     switch_to(TRACK_NONE, 0);
                     music_poll();
                     break;
    default:         switch_to(TRACK_NONE, 0);  break;
    }
}

/* Called repeatedly from the waiting spots (Delay, key reads) */
void music_poll(void)
{
    if (opl_found != 1)
        return;
    if (song == SONG_GAME) {
        int want = !timer_is_hooked() ? TRACK_NONE
                 : tune_len == BEAT_TICKS ? TRACK_BEAT : TRACK_GAME;
        if (want != sounding)
            switch_to(want, 0);
    }
    if (sounding != TRACK_NONE && !stream_poll(&track[sounding])) {
        opl_silence();
        track[sounding].started = 0;
        sounding = TRACK_NONE;
        if (song != SONG_GAME)
            song = SONG_NONE;
    }
}
