/* ============================================================================
 *  musvgm.c  -  Background music, AdLib (OPL2) VGM playback  ->  ALLEYVGA.EXE
 * ----------------------------------------------------------------------------
 *  The original's music used the PC speaker: the title tune, the walking bass generated randomly
 *  in the alley and rooms, and short tunes at level end/failure.  This version plays the songs
 *  made by tools/mkmusic.py (SOUND.DAT) on the AdLib, and only silences the speaker music at those spots
 *  (the waits that timed the beat stay as they are - so the game speed matches the original).
 *  Sound effects use the PC speaker as in the original.
 *
 *      SOUND.DAT   0..7 "ACSND10"+0,  8..9 song count,
 *                  20 bytes per song (name 12 / start offset 4 / length 4), then the VGM data
 *
 *  Turning sound off with Ctrl-S (sound_on = 0) stops the music too; turning it on restarts the song from the start.
 *  During pause (Esc) it stops and then continues.
 *  If there is no AdLib or no file, it silently does nothing.
 * ========================================================================== */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <pc.h>
#ifdef CAT_TEST
#include <stdio.h>
#endif

#include "allycat.h"
#include "platform.h"

uclock_t sys_uclock(void);           /* sys_dos.c: clock that only goes forward even if the BIOS clock is set back */
uclock_t sys_now(void);              /* time already read within this loop iteration */

#define OPL_ADDR    0x388
#define OPL_DATA    0x389
#define SOUND_DAT   "sound.dat"
#define SOUND_MAGIC "ACSND10"

static const char *const song_file[SONGS] = {
    NULL, "ACTITLE.VGM", "ACALLEY.VGM", "ACROOM.VGM", "ACFISH.VGM", "ACLOVE.VGM",
    "ACHEARTS.VGM", "ACWIN.VGM", "ACBONUS.VGM", "ACSAD.VGM", "ACCAUGHT.VGM"
};

typedef struct {
    unsigned char *buf;
    long           len, pos, loop;
    uclock_t       next;
    int            loaded;                  /* 0 not yet, 1 loaded, -1 missing */
} vgm_stream;

static int        opl_found = -1;
static vgm_stream track[SONGS];
static int        song = SONG_NONE;         /* song currently playing */
static int        muted;                    /* stopped because sound_on == 0 */
static int        paused;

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
    s->next = sys_uclock();
}

/* Send commands whose time has come to the chip.  0 when finished */
static int stream_poll(vgm_stream *s)
{
    uclock_t now = sys_now();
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
        now = sys_now();
    }
    return 1;
}

static void music_exit(void)
{
    if (opl_found == 1)
        opl_reset();
}

void extra_init(void)
{
    opl_found = opl_detect();
#ifdef CAT_TEST
    fprintf(stderr, "adlib %s\n", opl_found ? "found" : "not found");
#endif
    if (opl_found) {
        opl_reset();
        opl_write(0x01, 0x20);
        atexit(music_exit);
    }
}

/* ---------------------------------------------------------------------------
 *  Pick a song.  If restart is 0 and the same song is playing, leave it.
 * ------------------------------------------------------------------------- */
void music_play(int which, int restart)
{
    vgm_stream *s;

    if (opl_found != 1)
        return;
    if (which == song && !restart)
        return;
    if (song != SONG_NONE)
        opl_silence();
    song = SONG_NONE;
    if (which <= SONG_NONE || which >= SONGS)
        return;
    s = &track[which];
    if (s->loaded == 0)
        stream_load(s, song_file[which]);
    if (s->loaded < 0)
        return;
    stream_rewind(s);
    opl_write(0x01, 0x20);
    song = which;
    muted = 0;
#ifdef CAT_TEST
    fprintf(stderr, "music %s at %.2fs (%ld bytes)\n", song_file[which],
            (double)sys_uclock() / UCLOCKS_PER_SEC, s->len);
#endif
}

void music_stop(void)
{
    music_play(SONG_NONE, 1);
}

/* Pause: push the timeline back while stopped, then continue */
void music_pause(int on)
{
    static uclock_t paused_at;

    if (opl_found != 1 || song == SONG_NONE || on == paused)
        return;
    paused = on;
    if (on) {
        paused_at = sys_uclock();
        opl_silence();
    } else {
        /* the instrument volumes were cleared when stopping, so resend the song header (instrument setup, up to the first wait) */
        vgm_stream *s = &track[song];
        long keep = s->pos;
        uclock_t next = s->next + (sys_uclock() - paused_at);

        stream_rewind(s);
        while (s->pos < s->len && s->buf[s->pos] == 0x5A) {
            opl_write(s->buf[s->pos + 1], s->buf[s->pos + 2]);
            s->pos += 3;
        }
        s->pos = keep;
        s->next = next;
    }
}

/* Called at every waiting spot (sys_dos.c) */
void extra_poll(void)
{
    if (opl_found != 1 || song == SONG_NONE || paused)
        return;
    if (sound_on == 0) {
        if (!muted) {
            muted = 1;
            opl_silence();
        }
        return;
    }
    if (muted) {                                /* restart from the beginning when turned back on */
        stream_rewind(&track[song]);
        muted = 0;
    }
    if (!stream_poll(&track[song])) {
        opl_silence();
        song = SONG_NONE;
    }
}
