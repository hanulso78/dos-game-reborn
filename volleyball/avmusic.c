/* ============================================================================
 *  avmusic.c  -  background music for the VGA version (AdLib OPL2, VGM)
 * ----------------------------------------------------------------------------
 *  Reads the three songs made by tools/mkmusic.py from SOUND.DAT and plays them on the AdLib.
 *      AVTITLE  menu        relaxed beach bossa nova (loops)
 *      AVPLAY   in match    upbeat calypso, steel drum (loops)
 *      AVWIN    match end   short fanfare (once, then the menu song)
 *  SOUND.DAT : 0..7 "AVSND10"+0, 8..9 song count, 20 bytes per song (name 12 / offset 4 /
 *              length 4), followed by VGM data.
 *  Which song plays is decided by sys_dos.c (is a match on, who reached 15 points).
 *  Sound Off in the menu stops it; turning it back on restarts that song.  Sound effects stay
 *  on the PC speaker as in the original.  Without an AdLib or SOUND.DAT it silently does nothing.
 *  Same framework as sopwith/swopl.c.  Timing uses djgpp uclock().
 * ========================================================================== */
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <pc.h>
#include "avmusic.h"

#define OPL_ADDR    0x388
#define OPL_DATA    0x389
#define SOUND_DAT   "SOUND.DAT"
#define SOUND_MAGIC "AVSND10"

static const char *const songname[MUS_COUNT] = { NULL, "AVTITLE", "AVPLAY", "AVWIN" };

typedef struct {
    unsigned char *buf;
    long len, pos, loop;
    uclock_t next;
    int loaded;                     /* 0 not yet, 1 loaded, -1 missing */
} vgm_stream;

static int found = -1;              /* is there an AdLib (-1 not known yet) */
static vgm_stream track[MUS_COUNT];
static int song = MUS_NONE;         /* song playing now */
static int wanted = MUS_NONE;       /* last requested song */
static int muted;

static void wait(int n)
{
    while (n-- > 0)
        (void)inportb(OPL_ADDR);
}

static void wr(int reg, int val)
{
    outportb(OPL_ADDR, (unsigned char)reg);
    wait(6);
    outportb(OPL_DATA, (unsigned char)val);
    wait(35);
}

static int detect(void)
{
    unsigned char s1, s2;
    wr(4, 0x60);
    wr(4, 0x80);
    s1 = inportb(OPL_ADDR);
    wr(2, 0xFF);
    wr(4, 0x21);
    wait(400);
    s2 = inportb(OPL_ADDR);
    wr(4, 0x60);
    wr(4, 0x80);
    return (s1 & 0xE0) == 0x00 && (s2 & 0xE0) == 0xC0;
}

static void silence(void)
{
    int i;
    for (i = 0xB0; i <= 0xB8; i++)
        wr(i, 0x00);
    wr(0xBD, 0x00);
    for (i = 0x40; i <= 0x55; i++)
        wr(i, 0x3F);
}

static void reset(void)
{
    int i;
    silence();
    for (i = 0x01; i <= 0xF5; i++)
        wr(i, 0x00);
    wr(0x01, 0x20);
}

static unsigned long le32(const unsigned char *p)
{
    return p[0] | (unsigned long)p[1] << 8 | (unsigned long)p[2] << 16 | (unsigned long)p[3] << 24;
}

static uclock_t samples(long n)
{
    return (uclock_t)((double)n * UCLOCKS_PER_SEC / 44100.0);
}

/* find a name in the SOUND.DAT index and load it */
static int load(vgm_stream *s, const char *name)
{
    unsigned char head[10], entry[20];
    unsigned long off = 0, size = 0;
    int fd, count, i, ok = 0;

    s->loaded = -1;
    if ((fd = open(SOUND_DAT, O_RDONLY | O_BINARY)) == -1)
        return 0;
    if (read(fd, head, 10) != 10 || memcmp(head, SOUND_MAGIC, 8) != 0) {
        close(fd);
        return 0;
    }
    count = head[8] | head[9] << 8;
    for (i = 0; i < count && !ok; i++) {
        if (read(fd, entry, 20) != 20)
            break;
        if (strncmp((char *)entry, name, 12) == 0) {
            off = le32(entry + 12);
            size = le32(entry + 16);
            ok = 1;
        }
    }
    if (!ok || size < 0x40 || size > 1024L * 1024L
        || lseek(fd, off, SEEK_SET) != (off_t)off || (s->buf = malloc(size)) == NULL) {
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

static void rewind_(vgm_stream *s)
{
    unsigned long loop = le32(s->buf + 0x1C), data = le32(s->buf + 0x34);
    s->loop = loop ? (long)(0x1C + loop) : 0;
    if (s->loop >= s->len)
        s->loop = 0;
    s->pos = data ? (long)(0x34 + data) : 0x40;
    s->next = uclock();
}

/* send commands whose time has come to the chip.  0 when the song ends */
static int step(vgm_stream *s)
{
    uclock_t now = uclock();
    const unsigned char *b = s->buf;
    unsigned char c;

    if (now > s->next + UCLOCKS_PER_SEC / 4)    /* if not called for a long time, do not catch up */
        s->next = now;
    while (now >= s->next) {
        if (s->pos >= s->len) {
            if (!s->loop)
                return 0;
            s->pos = s->loop;
        }
        c = b[s->pos];
        if (c == 0x5A) {
            wr(b[s->pos + 1], b[s->pos + 2]);
            s->pos += 3;
        } else if (c == 0x61) {
            s->next += samples(b[s->pos + 1] | b[s->pos + 2] << 8);
            s->pos += 3;
        } else if (c == 0x62) {
            s->next += samples(735);
            s->pos++;
        } else if (c == 0x63) {
            s->next += samples(882);
            s->pos++;
        } else if (c >= 0x70 && c <= 0x7F) {
            s->next += samples((c & 15) + 1);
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

static void play(int which)
{
    vgm_stream *s;
    if (found < 0 && (found = detect()) != 0)
        reset();
    if (!found)
        return;
    if (song != MUS_NONE)
        silence();
    song = MUS_NONE;
    if (which <= MUS_NONE || which >= MUS_COUNT)
        return;
    s = &track[which];
    if (!s->loaded)
        load(s, songname[which]);
    if (s->loaded < 0)
        return;
    rewind_(s);
    wr(0x01, 0x20);
    song = which;
}

/* request a song - requesting the same song again leaves it alone */
void music_want(int which)
{
    if (which == wanted)
        return;
    wanted = which;
    if (!muted)
        play(which);
}

/* sound off/on (on restarts the song from the beginning) */
void music_mute(int on)
{
    if (on == muted)
        return;
    muted = on;
    if (found != 1)
        return;
    if (on) {
        silence();
        song = MUS_NONE;
    } else
        play(wanted);
}

/* at every wait point.  Returns: is the requested song still playing (0 once a song has ended) */
int music_poll(void)
{
    if (found != 1 || muted)
        return 0;
    if (song == MUS_NONE)
        return 0;
    if (!step(&track[song])) {
        silence();
        song = MUS_NONE;
        return 0;
    }
    return 1;
}

void music_off(void)
{
    if (found == 1)
        reset();
    song = wanted = MUS_NONE;
}

/* for test-mode logging: AdLib (-1 unknown, 0 none, 1 present) x 16 + current song */
int music_status(void)
{
    return found * 16 + song;
}
