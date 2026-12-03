/* ============================================================================
 *  socsnd.c  -  remaster (SOCVGA): PC speaker sound on AdLib (OPL2)
 * ----------------------------------------------------------------------------
 *  The original sound is a sequencer.  When the game starts a song via 101a:02f0 (AX = channel, SI = song) the original plays
 *  it on the speaker; here we play OPL2 VGMs (S00..S15 in SOUND.DAT) made by tools/mksound.py, which runs the original
 *  sequencer to extract the melodies and adds chorus, bass and rhythm-mode drums.
 *  The game always puts only one song at a time on channel 0, so one VGM uses the whole AdLib (swapped when a new song arrives).
 *  While the original has sound muted ([0080:00E5] = FF), no notes or drums are keyed.
 *  Added sound effects (not in the original):
 *    kick     at the code where the ball leaves the foot (indoor 03ab:23f3 / outdoor 03ab:234a), socsnd_kick -> with a Sound Blaster
 *             P01 (a loud synthesized "thump"); while the cheer is playing or without one, AdLib voice 5 (a voice the songs do not use).
 *             A single kick calls it for several frames, so only once within 10 ticks.
 *    goal cheer  when the goal song (S14) starts, P00 in SOUND.DAT (synthesized whistle + crowd cheer PCM) via Sound Blaster DMA
 *             together with the song (only when the BLASTER environment variable is set).
 *    whistle  kickoff song (S06, or S10 following the line-up S07): P02 once; end-of-quarter song (S09): P03 three times;
 *             indoor referee calls (out / line violation / goalkeeper time, 03ab:2fb1): P02.
 *             At kickoff the song and the first kick fall on the same tick, so socsnd_hold freezes the screen 0.45 s for the whistle to sound first.
 *             outdoor restart (03ab:25ad, kind [253c]): 0..9 corner/goal kick -> whistle, 12 and up is a throw-in -> no whistle,
 *             and no kick sound the next time the ball leaves the hands.
 *    goal song is S14 indoors, S08 outdoors (socsnd_game).
 *             Without a Sound Blaster, a high trill on AdLib voice 5.
 *    One PCM at a time: while whistle/cheer plays, kicks go to the AdLib.
 *  With an AdLib present and SOUND.DAT loaded, the PC speaker side stays silent (sys_dos.c plat_sound).
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pc.h>
#include <dpmi.h>
#include <go32.h>
#include <sys/movedata.h>
#include "cpu.h"
#include "socsnd.h"

#define NSONG 16

int socsnd_on;                  /* AdLib + SOUND.DAT present, sound is produced here */
static uint8_t *songs[NSONG];
static uint32_t songlen[NSONG];

static const uint8_t *vgm;      /* song being played (0 = none) */
static uint32_t vlen, vpos, vloop;
static long vwait;              /* remaining wait (samples * 2) */
static uint8_t regb0[9];        /* values written to B0..B8 (for key off and for unmuting) */
static int muted;
static uint32_t nt;             /* 1/120 s counter */
static uint32_t kick_last, kick_off;    /* last kick call, when voice 5 is released */

/* ---- Sound Blaster PCM (goal cheer) ---- */
static int sb_base, sb_dma = -1, sb_found = -1;
#define NPCM 4
static uint32_t sb_phys[NPCM];  /* P00 cheer, P01 kick, P02/P03 whistle: DMA buffers (not crossing a 64KB boundary) */
static uint32_t sb_len[NPCM];
static int sb_sel[NPCM];
static uint32_t pcm_end;        /* when the playing PCM ends (nt) */
static int last_song = -1;
static int goal_song = 14;      /* indoor 14, outdoor 8 */
int socsnd_hold;                /* kickoff whistle: the platform freezes for this long (1/120 s units) */
static int throw_in;            /* throw-in pending: the next kick is a throw, so no sound */

static void opl(uint8_t reg, uint8_t val)
{
    int i;
    outportb(0x388, reg);
    for (i = 0; i < 6; i++)
        inportb(0x388);
    outportb(0x389, val);
    for (i = 0; i < 35; i++)
        inportb(0x388);
}

static int detect(void)
{
    uint8_t s1, s2;
    int i;
    opl(4, 0x60);
    opl(4, 0x80);
    s1 = inportb(0x388);
    opl(2, 0xFF);
    opl(4, 0x21);
    for (i = 0; i < 200; i++)
        inportb(0x388);
    s2 = inportb(0x388);
    opl(4, 0x60);
    opl(4, 0x80);
    return (s1 & 0xE0) == 0 && (s2 & 0xE0) == 0xC0;
}

static void write_reg(uint8_t reg, uint8_t val)
{
    if (reg >= 0xB0 && reg <= 0xB8) {
        regb0[reg - 0xB0] = val;
        if (muted)
            val &= ~0x20;
    } else if (reg == 0xBD && muted)
        val &= ~0x1F;
    opl(reg, val);
}

static void all_off(void)
{
    int k;
    for (k = 0; k < 9; k++) {
        regb0[k] &= ~0x20;
        opl((uint8_t)(0xB0 + k), regb0[k]);
    }
    opl(0xBD, 0x00);
}

static int dsp_write(uint8_t v)
{
    int i;
    for (i = 0; i < 100000; i++)
        if (!(inportb(sb_base + 0xC) & 0x80)) {
            outportb(sb_base + 0xC, v);
            return 1;
        }
    return 0;
}

static int sb_detect(void)
{
    const char *b = getenv("BLASTER");
    int i;
    if (!b)
        return 0;
    for (; *b; b++) {
        if (*b == 'A' || *b == 'a')
            sb_base = (int)strtol(b + 1, 0, 16);
        else if (*b == 'D' || *b == 'd')
            sb_dma = (int)strtol(b + 1, 0, 10);
    }
    if (!sb_base || sb_dma < 0 || sb_dma > 3)
        return 0;
    outportb(sb_base + 6, 1);
    for (i = 0; i < 100; i++)
        inportb(sb_base + 6);
    outportb(sb_base + 6, 0);
    for (i = 0; i < 100000; i++)
        if (inportb(sb_base + 0xE) & 0x80)
            return inportb(sb_base + 0xA) == 0xAA;
    return 0;
}

/* PCM from SOUND.DAT into DOS memory (DMA needs below 1MB, within a 64KB boundary) */
static void pcm_load(FILE *f, int k, uint32_t off, uint32_t len)
{
    static uint8_t buf[0x10000];
    long here = ftell(f);
    int seg;
    if (sb_found < 0)
        sb_found = sb_detect();
    if (!sb_found)
        return;
    seg = __dpmi_allocate_dos_memory((int)((len * 2 + 15) >> 4), &sb_sel[k]);
    if (seg == -1)
        return;
    sb_phys[k] = (uint32_t)seg << 4;
    if ((sb_phys[k] >> 16) != ((sb_phys[k] + len - 1) >> 16))
        sb_phys[k] = (sb_phys[k] + 0xFFFF) & ~0xFFFFu;
    fseek(f, (long)off, SEEK_SET);
    if (fread(buf, 1, len, f) == len) {
        dosmemput(buf, len, sb_phys[k]);
        sb_len[k] = len;
        dsp_write(0xD1);        /* speaker on */
    }
    fseek(f, here, SEEK_SET);
}

static void pcm_play(int k)
{
    static const uint8_t page_port[4] = {0x87, 0x83, 0x81, 0x82};
    uint32_t n = sb_len[k] - 1, ph = sb_phys[k];
    if (!sb_len[k])
        return;
    dsp_write(0xD0);            /* stop the previous sound */
    inportb(sb_base + 0xE);     /* acknowledge the completion interrupt */
    outportb(0x0A, (uint8_t)(4 | sb_dma));
    outportb(0x0C, 0);
    outportb(0x0B, (uint8_t)(0x48 | sb_dma));   /* single, memory -> device */
    outportb((uint16_t)(sb_dma * 2), (uint8_t)ph);
    outportb((uint16_t)(sb_dma * 2), (uint8_t)(ph >> 8));
    outportb(page_port[sb_dma], (uint8_t)(ph >> 16));
    outportb((uint16_t)(sb_dma * 2 + 1), (uint8_t)n);
    outportb((uint16_t)(sb_dma * 2 + 1), (uint8_t)(n >> 8));
    outportb(0x0A, (uint8_t)sb_dma);
    dsp_write(0x40);
    dsp_write(165);             /* 256 - 1000000 / 11025 */
    dsp_write(0x14);
    dsp_write((uint8_t)n);
    dsp_write((uint8_t)(n >> 8));
    pcm_end = nt + sb_len[k] * 120u / 11025u + 1;
}

/* kick "thump": voice 5 (songs only use 0..4 and rhythm 6..8) */
static const uint8_t kick_patch[][2] = {
    {0x2A, 0x02}, {0x4A, 0x00}, {0x6A, 0xF7}, {0x8A, 0xF6}, {0xEA, 0x00},   /* first operator (0Ah): click (feedback 7, heard directly) */
    {0x2D, 0x01}, {0x4D, 0x00}, {0x6D, 0xF5}, {0x8D, 0xF5}, {0xED, 0x00},   /* second operator (0Dh): thud */
    {0xC5, 0x0F},               /* feedback 7, additive (both operators sound) */
};

static void kick_setup(void)
{
    unsigned i;
    for (i = 0; i < sizeof kick_patch / sizeof kick_patch[0]; i++)
        opl(kick_patch[i][0], kick_patch[i][1]);
}

void socsnd_kick(void)
{
    uint32_t last = kick_last;
    if (!socsnd_on)
        return;
    kick_last = nt + 1;
    if (last && nt + 1 - last < 10)
        return;                 /* the same kick called again */
    if (throw_in) {
        throw_in = 0;           /* throw-in: thrown by hand */
        return;
    }
    if (muted)
        return;
    if (sb_len[1] && nt >= pcm_end) {
        pcm_play(1);            /* Sound Blaster: loud */
        return;
    }
    kick_setup();
    opl(0xB5, 0x00);
    opl(0xA5, 0x60);
    opl(0xB5, 0x20 | (3 << 2) | 0x01);     /* block 3, fnum 0x160: about 130 Hz */
    kick_off = nt + 14;
}

/* whistle: P02/P03 with a Sound Blaster, otherwise a high trill on AdLib voice 5 (length matched only) */
static const uint8_t whistle_patch[][2] = {
    {0x2A, 0xE4}, {0x4A, 0x3F}, {0x6A, 0xF0}, {0x8A, 0x0F}, {0xEA, 0x00},   /* first: unused (silent, since additive) */
    {0x2D, 0xE4}, {0x4D, 0x04}, {0x6D, 0xF0}, {0x8D, 0x06}, {0xED, 0x00},   /* second: tremolo+vibrato, multiplier 4 */
    {0xC5, 0x01},
};

static void whistle(int k)
{
    unsigned i;
    if (sb_len[k]) {
        pcm_play(k);
        return;
    }
    for (i = 0; i < sizeof whistle_patch / sizeof whistle_patch[0]; i++)
        opl(whistle_patch[i][0], whistle_patch[i][1]);
    opl(0xB5, 0x00);
    opl(0xA5, 0xAC);
    opl(0xB5, 0x20 | (5 << 2) | 0x01);     /* block 5, fnum 0x1AC (about 650 Hz) x multiplier 4: about 2.6 kHz */
    kick_off = nt + (k == 3 ? 150 : 80);
}

void socsnd_game(int out)
{
    goal_song = out ? 8 : 14;
    last_song = -1;
    socsnd_hold = 0;
    throw_in = 0;
}

/* outdoor restart ball placement: kind 0..9 corner/goal kick, 10/11 kickoff (from the song), 12.. throw-in */
void socsnd_restart(int type)
{
    if (!socsnd_on)
        return;
    if (type >= 12) {
        throw_in = 1;
        return;
    }
    throw_in = 0;
    if (type < 10 && !muted)
        whistle(2);
}

/* referee call text (indoor: out / line violation / goalkeeper time) */
void socsnd_foul(void)
{
    if (!socsnd_on || muted)
        return;
    whistle(2);
}

int socsnd_init(const char *fn)
{
    FILE *f;
    uint8_t hdr[10];
    uint16_t n, i;
    if (!detect())
        return 0;
    if (!(f = fopen(fn, "rb")))
        return 0;
    if (fread(hdr, 1, 10, f) != 10 || memcmp(hdr, "SOCSND1", 7)) {
        fclose(f);
        return 0;
    }
    n = (uint16_t)(hdr[8] | hdr[9] << 8);
    for (i = 0; i < n; i++) {
        uint8_t e[16];
        long here;
        uint32_t off, len;
        int id;
        if (fread(e, 1, 16, f) != 16)
            break;
        memcpy(&off, e + 8, 4);
        memcpy(&len, e + 12, 4);
        id = (e[1] - '0') * 10 + (e[2] - '0');
        if (e[0] == 'P' && id >= 0 && id < NPCM && len <= 0xFFF0u) {
            pcm_load(f, id, off, len);
            continue;
        }
        if (e[0] != 'S' || id < 0 || id >= NSONG)
            continue;
        here = ftell(f);
        songs[id] = malloc(len);
        fseek(f, (long)off, SEEK_SET);
        if (fread(songs[id], 1, len, f) != len) {
            free(songs[id]);
            songs[id] = 0;
        } else
            songlen[id] = len;
        fseek(f, here, SEEK_SET);
    }
    fclose(f);
    for (i = 1; i < 0xF6; i++)
        opl((uint8_t)i, 0);
    opl(0x01, 0x20);
    socsnd_on = 1;
    return 1;
}

void socsnd_stop(void)
{
    if (!socsnd_on)
        return;
    vgm = 0;
    all_off();
    if (sb_found > 0)
        dsp_write(0xD0);
    pcm_end = 0;
}

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* when the game starts a song (101a:02f0): AX = channel (0..9: start song, 10: stop all), SI = song number */
void socsnd_trigger(int ax, int si)
{
    if (!socsnd_on)
        return;
    if (ax == 10) {
        socsnd_stop();
        return;
    }
    if (ax < 0 || ax > 9 || si < 0 || si >= NSONG || !songs[si])
        return;
    if (!muted) {
        if (si == goal_song)
            pcm_play(0);        /* goal: whistle + crowd cheer */
        else if (si == 6 || (si == 10 && last_song == 7)) {
            whistle(2);         /* kickoff: whistle first, then the ball */
            socsnd_hold = 54;
        }
        else if (si == 9)
            whistle(3);         /* end of quarter */
    }
    last_song = si;
    all_off();
    vgm = songs[si];
    vlen = songlen[si];
    vpos = 0x34 + le32(vgm + 0x34);
    vloop = le32(vgm + 0x1C) ? 0x1C + le32(vgm + 0x1C) : 0;
    vwait = 0;
}

/* every 1/120 s (platform tick): 367.5 samples of VGM */
void socsnd_tick(void)
{
    int m, k;
    if (!socsnd_on)
        return;
    nt++;
    if (kick_off && nt >= kick_off) {
        opl(0xB5, 0x00);
        kick_off = 0;
    }
    m = M[(LOADSEG + 0x80) * 16 + 0xE5] == 0xFF;       /* while the original has sound muted */
    if (m != muted) {
        muted = m;
        for (k = 0; k < 9; k++)
            opl((uint8_t)(0xB0 + k), muted ? (regb0[k] & ~0x20) : regb0[k]);
        if (muted)
            opl(0xBD, 0x20);
    }
    if (!vgm)
        return;
    vwait -= 735;               /* samples * 2 : 44100 / 120 = 367.5 */
    while (vgm && vwait <= 0) {
        uint8_t c;
        if (vpos >= vlen) {
            socsnd_stop();
            break;
        }
        c = vgm[vpos];
        if (c == 0x5A) {
            write_reg(vgm[vpos + 1], vgm[vpos + 2]);
            vpos += 3;
        } else if (c == 0x61) {
            vwait += 2L * (vgm[vpos + 1] | vgm[vpos + 2] << 8);
            vpos += 3;
        } else if (c == 0x62) {
            vwait += 2L * 735;
            vpos++;
        } else if (c == 0x63) {
            vwait += 2L * 882;
            vpos++;
        } else if (c >= 0x70 && c <= 0x7F) {
            vwait += 2L * ((c & 15) + 1);
            vpos++;
        } else if (c == 0x66) {
            if (vloop)
                vpos = vloop;
            else
                socsnd_stop();
        } else
            vpos++;             /* skip unknown commands */
    }
}

void socsnd_shutdown(void)
{
    if (!socsnd_on)
        return;
    socsnd_stop();
    opl(0xB5, 0x00);
    opl(0x01, 0x00);
    if (sb_found > 0) {
        int k;
        dsp_write(0xD3);        /* speaker off */
        for (k = 0; k < NPCM; k++)
            if (sb_len[k]) {
                __dpmi_free_dos_memory(sb_sel[k]);
                sb_len[k] = 0;
            }
    }
}

int socsnd_pcm(void)
{
    return sb_len[0] != 0 || sb_len[1] != 0;
}
