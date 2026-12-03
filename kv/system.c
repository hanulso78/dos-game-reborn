/* ============================================================================
 *  system.c  -  Turbo Pascal Crt / Dos / System unit emulation + interrupt handlers
 * ----------------------------------------------------------------------------
 *  Used by the original
 *      Crt     Delay, Sound, NoSound, KeyPressed, ReadKey
 *      Dos     hooking INT 9 (keyboard) and INT 8 (timer) with GetIntVec / SetIntVec
 *      System  Random (Randomize is never called, so always the same sequence)
 *  Interrupt handlers of the game unit (08E2)
 *      keyboard_isr (08E2:0016)  puts the port 60h byte in scan_code and chains to the BIOS
 *      timer_isr    (08E2:0045)  every tick sounds the next note of tune[] as f-10, f, f+10, f
 *
 *  In djgpp the protected-mode interrupt handlers are installed once at the start,
 *  and where the original hooks and unhooks vectors, only "what the vector currently points to" changes.
 *  When hooking, the original saves the current vector with GetIntVec (DS:B03C, B040) and installs
 *  its own handler with SetIntVec, and restores the saved value when unhooking.  Hooking again while already hooked
 *  makes the saved value its own handler, so from then on unhooking no longer works - this is emulated too.
 *  (This happens if the dagger hits a mummy while digging sideways with the pickaxe, and from then on
 *   the music no longer stops in the pause/map/exit scenes)
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <bios.h>                /* bioskey */
#include <crt0.h>                /* _crt0_startup_flags */
#include <dpmi.h>
#include <go32.h>
#include <pc.h>                  /* inportb, outportb */
#include <time.h>                /* uclock */
#include <sys/exceptn.h>         /* __djgpp_set_ctrl_c */
#include <sys/farptr.h>

#include "kv.h"

/* Lock all memory touched by the interrupt handlers so it is never swapped out */
int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

#define PCM_RATE    8000        /* 1-bit PCM playback rate (the original's varied with CPU speed) */

static _go32_dpmi_seginfo old_int8, new_int8, old_int9, new_int9;
static volatile int keyboard_hooked, timer_hooked;      /* does the vector currently point to the game handler */
static int saved_int9_is_game, saved_int8_is_game;      /* vectors saved at originally DS:B040, DS:B03C */
static int installed;
static int pending_scan = -1;   /* scan code of an extended key left by ReadKey (originally Crt's DS:CE0F) */

/* ---------------------------------------------------------------------------
 *  Crt.Sound (0FDD:02C6)
 *  18Hz and below are ignored (the previous sound keeps playing).  Timer 2 mode is reprogrammed
 *  only when the speaker is off; when it is on, only the divisor changes.
 * ------------------------------------------------------------------------- */
void crt_sound(uint16_t hz)
{
    unsigned div;
    unsigned char v;

    if (hz <= 18)
        return;
    div = (unsigned)(0x1234DDUL / hz);
    v = inportb(0x61);
    if ((v & 3) == 0) {
        outportb(0x61, v | 3);
        outportb(0x43, 0xB6);
    }
    outportb(0x42, (unsigned char)div);
    outportb(0x42, (unsigned char)(div >> 8));
}

/* Crt.NoSound (0FDD:02F3) */
void crt_nosound(void)
{
    outportb(0x61, inportb(0x61) & 0xFC);
}

/* ---------------------------------------------------------------------------
 *  keyboard_isr  (08E2:0016)
 * ------------------------------------------------------------------------- */
#ifdef KVVGA
/* (KVVGA) When arrow keys were held overlapping and the first was released, the original left the release code in scan_code
   and stood still until the new key's auto-repeat started (about 0.5 s).
   If an arrow key is still held, put that key in instead of the release.  The E0 extended-key prefix is discarded. */
static volatile uint8_t arrows_held[4];         /* in the order pressed */
static volatile int arrows_n;

static int translate_key(int b)
{
    int make = b & 0x7F, i, j;

    if (b == 0xE0)
        return -1;
    if (make != SC_UP && make != SC_DOWN && make != SC_LEFT && make != SC_RIGHT)
        return b;
    for (i = j = 0; i < arrows_n; i++)
        if (arrows_held[i] != make)
            arrows_held[j++] = arrows_held[i];
    arrows_n = j;
    if (!(b & 0x80))
        arrows_held[arrows_n++] = (uint8_t)make;
    else if (arrows_n)
        return arrows_held[arrows_n - 1];
    return b;
}
#else
#define translate_key(b) (b)
#endif

static void keyboard_handler(void)
{
    int b = translate_key(inportb(0x60));

    if (keyboard_hooked && b >= 0)
        scan_code = (uint8_t)b;
}

/* ---------------------------------------------------------------------------
 *  timer_isr  (08E2:0045)
 *  Back to the start when tune_pos reaches tune_len.  Calls Sound four times per tick
 *  to make the note waver slightly.
 * ------------------------------------------------------------------------- */
static void timer_handler(void)
{
    uint16_t f;

    if (!timer_hooked)
        return;
    tune_pos++;
    if (tune_pos == tune_len)
        tune_pos = 0;
#ifdef KVVGA
    /* Music is handled by the AdLib.  The original overwrote sound effects with music every tick, so
       here the speaker is turned off so that sound effects are cut at the same length */
    (void)f;
    crt_nosound();
#else
    f = tune[tune_pos];
    crt_sound((uint16_t)(f - 10));
    crt_sound(f);
    crt_sound((uint16_t)(f + 10));
    crt_sound(f);
#endif
}

int timer_is_hooked(void)
{
    return timer_hooked;
}

#ifndef KVVGA
void music_play(int song) { (void)song; }
void music_poll(void)     { }
#endif

/* ---------------------------------------------------------------------------
 *  on  : GetIntVec(9, B040); SetIntVec(9, keyboard_isr)
 *  off : SetIntVec(9, B040)
 * ------------------------------------------------------------------------- */
void hook_keyboard(int on)
{
    if (on) {
        saved_int9_is_game = keyboard_hooked;
        keyboard_hooked = 1;
    } else {
        keyboard_hooked = saved_int9_is_game;
    }
}

/* on : GetIntVec(8, B03C); SetIntVec(8, timer_isr)     off : SetIntVec(8, B03C) */
void hook_timer(int on)
{
    if (on) {
        saved_int8_is_game = timer_hooked;
        timer_hooked = 1;
    } else {
        timer_hooked = saved_int8_is_game;
    }
}

static void uninstall(void)
{
    if (!installed)
        return;
    installed = 0;
    keyboard_hooked = timer_hooked = 0;
    _go32_dpmi_set_protected_mode_interrupt_vector(8, &old_int8);
    _go32_dpmi_set_protected_mode_interrupt_vector(9, &old_int9);
    crt_nosound();
}

void system_init(void)
{
    __djgpp_set_ctrl_c(0);                      /* so Ctrl-C does not exit leaving the vectors hooked */
    signal(SIGINT, SIG_IGN);

    _go32_dpmi_get_protected_mode_interrupt_vector(8, &old_int8);
    _go32_dpmi_get_protected_mode_interrupt_vector(9, &old_int9);
    new_int8.pm_offset = (unsigned long)timer_handler;
    new_int8.pm_selector = _go32_my_cs();
    new_int9.pm_offset = (unsigned long)keyboard_handler;
    new_int9.pm_selector = _go32_my_cs();
    _go32_dpmi_chain_protected_mode_interrupt_vector(8, &new_int8);
    _go32_dpmi_chain_protected_mode_interrupt_vector(9, &new_int9);
    installed = 1;
    atexit(uninstall);
}

void system_shutdown(void)
{
    uninstall();
}


#ifdef KV_TEST
/* ---------------------------------------------------------------------------
 *  For testing (compiled only with -DKV_TEST).  Runs the lines of kvtest.txt in time order.
 *      <ms> down <scan> <ascii>   key press: changes scan_code and puts it in the BIOS key buffer
 *      <ms> up <scan>             key release
 *      <ms> shot <name>           save the screen as <name>.pbm (.ppm for KVVGA)
 *      <ms> set player <x> <y>     move the player
 *      <ms> set exit               treat all soul stones as collected and go before the exit (stage clear test)
 *      <ms> log                    write time and frame count to kvtest.log
 *      <ms> quit                  quit
 * ------------------------------------------------------------------------- */
#include <sys/farptr.h>
static FILE *test_file;
static uclock_t test_start;
static char test_line[128];
static long test_next_ms = -1;

static void test_poll(void)
{
    long now;

    if (!test_file) {
        if (test_start)
            return;
        test_start = uclock();
        test_file = fopen("kvtest.txt", "r");
        if (!test_file)
            return;
    }
    now = (long)((uclock() - test_start) * 1000 / UCLOCKS_PER_SEC);
    for (;;) {
        char cmd[16], arg[64];
        int a1, a2, n;

        if (test_next_ms < 0) {
            if (!fgets(test_line, sizeof test_line, test_file)) {
                fclose(test_file);
                test_file = NULL;
                return;
            }
            if (sscanf(test_line, "%ld", &test_next_ms) != 1) {
                test_next_ms = -1;
                continue;
            }
        }
        if (now < test_next_ms)
            return;
        test_next_ms = -1;
        cmd[0] = arg[0] = 0;
        n = sscanf(test_line, "%*s %15s %63s %x", cmd, arg, &a2);
        if (n >= 2 && !strcmp(cmd, "down")) {
            unsigned tail = _farpeekw(_dos_ds, 0x41C);
            unsigned next = tail + 2 >= 0x3E ? 0x1E : tail + 2;

            a1 = (int)strtol(arg, NULL, 16);
            if (n < 3) a2 = 0;
            scan_code = (uint8_t)translate_key(a1);
            if (next != _farpeekw(_dos_ds, 0x41A)) {
                _farpokew(_dos_ds, 0x400 + tail, (unsigned short)(a1 << 8 | (a2 & 0xFF)));
                _farpokew(_dos_ds, 0x41C, next);
            }
        } else if (n >= 2 && !strcmp(cmd, "up")) {
            scan_code = (uint8_t)translate_key((int)(strtol(arg, NULL, 16) | 0x80));
        } else if (n >= 2 && !strcmp(cmd, "shot")) {
            graph_dump(arg);
        } else if (n >= 2 && !strcmp(cmd, "set") && !strcmp(arg, "player")) {
            int px, py;                         /* move the player (redrawing the image too) */

            if (sscanf(test_line, "%*s %*s %*s %d %d", &px, &py) == 2) {
                graph_put_image(player_x - 16, player_y - 8, SPR(player_sprite), PUT_XOR);
                player_x = (int16_t)px;
                player_y = (int16_t)py;
                graph_put_image(player_x - 16, player_y - 8, SPR(player_sprite), PUT_XOR);
            }
        } else if (n >= 2 && !strcmp(cmd, "set") && !strcmp(arg, "exit")) {
            /* treat all soul stones as collected and move before the exit (when the exit is in the current room) */
            stones_left = 0;
            if (exit_room == cur_room) {
                graph_put_image(player_x - 16, player_y - 8, SPR(player_sprite), PUT_XOR);
                player_x = exit_x;
                player_y = exit_y;
                graph_put_image(player_x - 16, player_y - 8, SPR(player_sprite), PUT_XOR);
            }
        } else if (!strcmp(cmd, "log")) {
            FILE *lg = fopen("kvtest.log", "a");    /* time and frame count */
            if (lg) {
                fprintf(lg, "%ld ms  frame %d  walk %d  x %d\n", now, frame_count, walk_count, player_x);
                fclose(lg);
            }
        } else if (!strcmp(cmd, "quit")) {
            system_shutdown();
            graph_close();
            exit(0);
        }
    }
}
#else
#define test_poll()
#endif

/* ---------------------------------------------------------------------------
 *  Not in the original.  While waiting, output the screen and give time back to DPMI.
 * ------------------------------------------------------------------------- */
void idle(void)
{
    test_poll();
    music_poll();
    graph_present();
    __dpmi_yield();
}

/* ---------------------------------------------------------------------------
 *  Crt.Delay (0FDD:029E)  -  the original waited with an empty loop calibrated at startup.
 * ------------------------------------------------------------------------- */
void crt_delay(unsigned ms)
{
    uclock_t end;

    if (ms == 0)
        return;
    graph_present();
    end = uclock() + (uclock_t)ms * UCLOCKS_PER_SEC / 1000;
    while (uclock() < end) {
        test_poll();
        music_poll();
    }
}

/* Crt.KeyPressed (0FDD:02FA) */
int crt_keypressed(void)
{
    test_poll();
    if (pending_scan >= 0)
        return 1;
    return bioskey(1) != 0;
}

/* ---------------------------------------------------------------------------
 *  Crt.ReadKey (0FDD:030C)
 *  For an extended key, returns 0 first and the scan code the next time.
 * ------------------------------------------------------------------------- */
uint8_t crt_readkey(void)
{
    int key;
    uint8_t al;

    if (pending_scan >= 0) {
        al = (uint8_t)pending_scan;
        pending_scan = -1;
        return al;
    }
    graph_present();
    while (!bioskey(1))
        idle();
    key = bioskey(0);
    al = (uint8_t)key;
    if (al == 0) {
        if ((key >> 8) != 0)
            pending_scan = (key >> 8) & 0xFF;
        else
            al = 3;                             /* Ctrl-Break */
    }
    return al;
}

/* ---------------------------------------------------------------------------
 *  1-bit PCM on the PC speaker (the loops spread over original 2F7A, 56D3, 06C3)
 *      for i := 1 to n do for b := 0 to 7 do
 *          Port[$61] := Port[$61] and $FC or ((data[i] shr (7-b)) shl 1 and 2);
 *  The original set the speed with an empty loop (machine_speed) run 2 times on PC/XT and 10 times on AT
 *  (06C3 has no empty loop at all).  Here it is timed to PCM_RATE with the clock.
 * ------------------------------------------------------------------------- */
void pcm_play(const unsigned char *bits, int nbytes, int paced)
{
    uclock_t t = uclock();
    uclock_t step = UCLOCKS_PER_SEC / PCM_RATE;
    int i, b;

    (void)paced;
    graph_present();
    for (i = 0; i < nbytes; i++)
        for (b = 0; b <= 7; b++) {
            unsigned char bit = (unsigned char)(((bits[i] >> (7 - b)) << 1) & 2);
            outportb(0x61, (inportb(0x61) & 0xFC) | bit);
            t += step;
            while (uclock() < t)
                ;
        }
}

/* ---------------------------------------------------------------------------
 *  System.Random (103F:0980)
 *      RandSeed := RandSeed * $08088405 + 1;  Random(n) = (RandSeed shr 16) mod n
 *  The original never calls Randomize, so RandSeed always starts from 0.
 * ------------------------------------------------------------------------- */
static uint32_t rand_seed = 0;

uint16_t pascal_random(uint16_t n)
{
    rand_seed = rand_seed * 0x08088405UL + 1;
    if (n == 0)
        return 0;
    return (uint16_t)((rand_seed >> 16) % n);
}

/* ROM BIOS machine ID (FFFF:000E) */
uint8_t machine_id(void)
{
    return _farpeekb(_dos_ds, 0xFFFFE);
}

/* Turbo Pascal runtime error (IOCheck failure etc.) */
void runtime_error(int code)
{
    system_shutdown();
    graph_close();
    printf("Runtime error %03d.\n", code);
    exit(code);
}
