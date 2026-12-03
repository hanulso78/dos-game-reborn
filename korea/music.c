/* ============================================================================
 *  music.c  -  background music, PC speaker as in the original  (original KOR-BGM.C)  ->  KOREA.EXE
 * ========================================================================== */
#include "korea.h"

/* The original has no song switching - just one song toggled with F1 during play */
void music_init(void)       { }
void music_play(int song)   { (void)song; }
void music_poll(void)       { }

/* Sound effect - PC speaker as in the original.  200Hz for one tick when converting bonus to score */
void music_effect(int effect)
{
    if (effect == EFFECT_BONUS_COUNT)
        sound_on(200);
}

/* ---------------------------------------------------------------------------
 *  original: music_play  (KOR-BGM.C:41, 01BC)
 *  Called by wait_tick every clock tick (1/18.2 s).
 *  bgm_score is (note number, length) pairs; after length ticks it moves to the next note.
 *  Each time the sound is turned on the frequency goes up by 1Hz, so the note wavers slightly (as in the original).
 * ------------------------------------------------------------------------- */
void bgm_tick(void)
{
    if (option_bits & OPT_MUSIC)
        sound_on(bgm_freq++);
    else
        sound_off();

    if (bgm_wait-- == 0) {
        bgm_freq = note_freq[bgm_score[bgm_song][bgm_pos++]];
        bgm_wait = bgm_score[bgm_song][bgm_pos++];
        if (bgm_wait == 0)
            bgm_pos = 0;
    }
}
