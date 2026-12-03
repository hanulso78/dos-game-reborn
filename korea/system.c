/* ============================================================================
 *  system.c  -  file, keyboard, clock, sound, random numbers
 *               (original first part of KOR-SUB.C + Turbo C runtime emulation)
 * ----------------------------------------------------------------------------
 *  The original touched the BIOS data area directly.
 *      0040:001A / 001C   keyboard buffer head / tail
 *      0040:006C          clock tick (incremented 18.2 times per second)
 *  In djgpp the same places can be read and written with _farpeek/_farpoke, so it was moved as-is.
 * ========================================================================== */
#include <bios.h>                /* bioskey */
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dpmi.h>                /* __dpmi_yield */
#include <go32.h>                /* _dos_ds */
#include <sys/farptr.h>          /* _farpeekw, _farpokew, _farpeekb */
#include <pc.h>                  /* inportb, outportb */

#include "korea.h"

#define BDA_KBD_HEAD    0x41A
#define BDA_KBD_TAIL    0x41C
#define BDA_TICKS       0x46C
#define KBD_SLOT        0x30     /* buffer head/tail are reset to this slot */

#define STAGE_RECORD    205      /* one stage = 200-byte map + 5 setting bytes */

/* ---------------------------------------------------------------------------
 *  original: stage_load  (KOR-SUB.C:56, 239A)
 *  KOREA.STG (20500 bytes) = 100 stages x (20x10 map + 5 setting bytes)
 *      settings: drop interval, item, gimmick, bonus, gimmick interval
 *  After reading, copies the current stage's (stage_no) map to the board.  -1 if the file is missing.
 * ------------------------------------------------------------------------- */
int load_stages(void)
{
    signed char buf[MAP_ROWS * MAP_COLS];
    const signed char *p;
    int fd, i, j, k;

    fd = open("korea.stg", O_RDONLY | O_BINARY);
    if (fd == -1)
        return -1;

    for (i = 0; i < STAGE_COUNT; i++) {
        read(fd, buf, MAP_ROWS * MAP_COLS);
        p = buf;
        for (j = 0; j < MAP_ROWS; j++)
            for (k = 0; k < MAP_COLS; k++)
                stage_map[i][j][k] = (unsigned char)*p++;

        read(fd, buf, STAGE_RECORD - MAP_ROWS * MAP_COLS);
        stage_fall_delay[i]   = buf[0];
        stage_item[i]         = buf[1];
        stage_gimmick[i]      = buf[2];
        stage_bonus[i]        = buf[3];
        stage_gimmick_time[i] = buf[4];
    }
    close(fd);
    map_to_board();
    return 0;
}

/* ---------------------------------------------------------------------------
 *  original: user_stage_save  (KOR-SUB.C:83, 24B7)
 *  Puts the board being edited back into the map and writes all 100.
 * ------------------------------------------------------------------------- */
int save_stages(void)
{
    char buf[MAP_ROWS * MAP_COLS];
    char *p;
    int fd, i, j, k;

    fd = open("korea.stg", O_RDWR | O_CREAT | O_BINARY, S_IREAD | S_IWRITE);
    if (fd == -1)
        return -1;

    board_to_map();
    for (i = 0; i < STAGE_COUNT; i++) {
        p = buf;
        for (j = 0; j < MAP_ROWS; j++)
            for (k = 0; k < MAP_COLS; k++)
                *p++ = (char)stage_map[i][j][k];
        write(fd, buf, MAP_ROWS * MAP_COLS);

        buf[0] = (char)stage_fall_delay[i];
        buf[1] = (char)stage_item[i];
        buf[2] = (char)stage_gimmick[i];
        buf[3] = (char)stage_bonus[i];
        buf[4] = (char)stage_gimmick_time[i];
        write(fd, buf, STAGE_RECORD - MAP_ROWS * MAP_COLS);
    }
    return close(fd);
}

/* ---------------------------------------------------------------------------
 *  original: inkey  (KOR-SUB.C:142, 26ED)
 *  Reads with bioskey(cmd): ASCII if there is one, otherwise 0x100 + scan code.
 *  Not in the original: pushes the frame to the screen while waiting for a key.
 * ------------------------------------------------------------------------- */
int get_key(int cmd)
{
    int key, lo, hi;

    if (cmd == 0) {
        video_present();
        while (!bioskey(1)) {
            music_poll();
            video_idle();
            __dpmi_yield();
        }
    }
    key = bioskey(cmd);
    lo  = key & 0xFF;
    hi  = (key & 0xFF00) >> 8;
    return lo ? lo : hi + 0x100;
}

/* ---------------------------------------------------------------------------
 *  original: key_scan_init  (KOR-SUB.C:151, 2727)
 *  Empties the keyboard buffer (head = tail = 0x30).
 * ------------------------------------------------------------------------- */
void flush_keys(void)
{
    _farpokew(_dos_ds, BDA_KBD_TAIL, KBD_SLOT);
    _farpokew(_dos_ds, BDA_KBD_HEAD, KBD_SLOT);
}

/* ---------------------------------------------------------------------------
 *  original: key_scan  (KOR-SUB.C:160, 2754)
 *  Checks for a key without waiting.  0 if the buffer is empty.
 *  Otherwise empties the buffer and returns the scan code of the first key pressed after
 *  emptying (0040:0030).  So holding a key down is received only once per tick.
 * ------------------------------------------------------------------------- */
int poll_key(void)
{
    if (_farpeekw(_dos_ds, BDA_KBD_HEAD) == _farpeekw(_dos_ds, BDA_KBD_TAIL))
        return 0;
    _farpokew(_dos_ds, BDA_KBD_TAIL, KBD_SLOT);
    _farpokew(_dos_ds, BDA_KBD_HEAD, KBD_SLOT);
    return (signed char)_farpeekb(_dos_ds, 0x400 + KBD_SLOT + 1);
}

/* ---------------------------------------------------------------------------
 *  original: clock_wait  (KOR-SUB.C:174, 27A6)
 *  Waits until the BIOS clock tick changes = one game frame (1/18.2 s).
 *  Advances the animation counter and the background music by one tick.
 *  Not in the original: pushes the frame to the screen before waiting.
 * ------------------------------------------------------------------------- */
void wait_tick(void)
{
    unsigned short now;

    video_present();
    now = _farpeekw(_dos_ds, BDA_TICKS);
    while (_farpeekw(_dos_ds, BDA_TICKS) == now) {
        music_poll();
        video_idle();
        __dpmi_yield();
    }

    anim_tick = anim_tick % 127 + 1;
    bgm_tick();
}

/* ---------------------------------------------------------------------------
 *  original: sec_wait  (KOR-SUB.C:185, 27E2)   despite the name, counts ticks, not seconds
 * ------------------------------------------------------------------------- */
void wait_ticks(int n)
{
    while (n--)
        wait_tick();
}

/* ---------------------------------------------------------------------------
 *  Same random sequence as the Turbo C runtime rand / srand (code 5A5B/5A6C).
 *      seed = seed * 0x015A4E35 + 1,  result = (seed >> 16) & 0x7FFF
 *  djgpp's rand has a different range (RAND_MAX), so this is kept separate to match the original's odds.
 * ------------------------------------------------------------------------- */
static unsigned long rand_seed = 1;

void srand16(unsigned seed)
{
    rand_seed = (unsigned short)seed;
}

int rand16(void)
{
    rand_seed = (rand_seed * 0x015A4E35UL + 1) & 0xFFFFFFFFUL;
    return (int)((rand_seed >> 16) & 0x7FFF);
}

/* ---------------------------------------------------------------------------
 *  Emulates the Turbo C runtime sound / nosound (code 5ADA/5B06).
 *  Unlike djgpp's sound, frequencies of 18Hz and below are ignored (the previous sound keeps playing),
 *  and if the speaker is already on only the divisor is changed.
 * ------------------------------------------------------------------------- */
void sound_on(int hz)
{
    unsigned div;
    unsigned char v;

    if ((unsigned short)hz <= 18)
        return;
    div = (unsigned)(1193180UL / (unsigned short)hz);

    v = inportb(0x61);
    if ((v & 3) == 0) {
        outportb(0x61, v | 3);
        outportb(0x43, 0xB6);
    }
    outportb(0x42, (unsigned char)div);
    outportb(0x42, (unsigned char)(div >> 8));
}

void sound_off(void)
{
    outportb(0x61, inportb(0x61) & 0xFC);
}
