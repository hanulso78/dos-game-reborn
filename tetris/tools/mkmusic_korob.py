# -*- coding: utf-8 -*-
"""TETVGA.EXE background music - bundles three AdLib (OPL2) VGM songs into a single SOUND.DAT.

   Usage :  python tools/mkmusic.py [--vgm]     (--vgm: also keeps .VGM files for listening)

   Songs (same order as in ttmusic.c)
       TTTITLE   title, rankings, level select   'Korobeiniki' (Russian folk song, the tune everyone associates with Tetris)
       TTPLAY    during play                   the same tune, faster and livelier (drums + bouncy bass)
       TTOVER    game over                 a short descending cadence
   The original has no background music (speaker sound effects only).  Effects are left as is; only music is added on AdLib.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oplvgm import *

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')


def chords(s, t, prog, ch, dur, oct_lo=48, n=3, vel=None):
    """prog: [(start, length, chord name)] - closed chord on ch, ch+1, ch+2"""
    for st, ln, name in prog:
        for k, m in enumerate(voicing(name, oct_lo, n)):
            s.note(t + st, ln, ch + k, m, gap=0.25)


# ---------------------------------------------------------------- title ----
#  Korobeiniki (19th-century Russian folk song - the tune everyone associates with Tetris).
#  div=4, so one tick is a sixteenth note and one bar (4/4) is 16 ticks.
KOROB_A = ('E5/8 B4/4 C5/4 D5/8 C5/4 B4/4 '      # bars 1-2
           'A4/8 A4/4 C5/4 E5/8 D5/4 C5/4 '      # 3-4
           'B4/12 C5/4 D5/8 E5/8 '               # 5-6
           'C5/8 A4/8 A4/8 r/8 '                 # 7-8
           'D5/12 F5/4 A5/8 G5/4 F5/4 '          # 9-10
           'E5/12 C5/4 E5/8 D5/4 C5/4 '          # 11-12
           'B4/12 C5/4 D5/8 E5/8 '               # 13-14
           'C5/8 A4/8 A4/8 r/8 ')                # 15-16  (256 ticks total)
KOROB_B = ('E5/8 C5/8 D5/8 B4/8 '                # 17-18
           'C5/8 A4/8 G#4/8 B4/8 '               # 19-20
           'E5/8 C5/8 D5/8 B4/8 '                # 21-22
           'C5/4 E5/4 A5/8 G#5/16 ')             # 23-24  (128 ticks)
BARS_A = ['Em', 'Em', 'Am', 'Em', 'Em', 'Em', 'Am', 'E7',
          'Dm', 'Dm', 'Am', 'Am', 'Em', 'Em', 'Am', 'E7']
BARS_B = ['Am', 'Em', 'Am', 'E7', 'Am', 'Em', 'Am', 'E7']
KOROB_CH = ([(16 * i, 16, n) for i, n in enumerate(BARS_A)] +
            [(256 + 16 * i, 16, n) for i, n in enumerate(BARS_B)])
KOROB_LEN = 384


def song_title():
    s = Song(bpm=150, div=4)
    s.patch(0, 0, P_PLUCK)          # melody
    s.patch(0, 1, P_PIZZ)           # three accompanying chord voices
    s.patch(0, 2, P_PIZZ)
    s.patch(0, 3, P_PIZZ)
    s.patch(0, 4, P_BASS)
    s.melody(0, KOROB_A, 0)
    s.melody(256, KOROB_B, 0)
    for st, ln, name in KOROB_CH:
        for k, m in enumerate(voicing(name, 55, 3)):
            s.note(st + 4, 4, 1 + k, m, gap=0.3)
            s.note(st + 12, 4, 1 + k, m, gap=0.3)
        s.note(st, 8, 4, bass_root(name, 36), gap=0.15)
        s.note(st + 8, 8, 4, bass_root(name, 36) + 7, gap=0.15)
    for st in range(0, KOROB_LEN, 8):     # light rhythm
        s.drum(st, BD)
        s.drum(st + 4, HH)
        if st % 16 == 8:
            s.drum(st, SD)
    s.loop_tick = 0
    s.end_tick = KOROB_LEN
    return render(s, 'TTTITLE')


# ---------------------------------------------------------------- play ----
#  the same Korobeiniki, faster, livened up with bouncy bass and drums
def song_play():
    s = Song(bpm=178, div=4)
    s.patch(0, 0, P_PLUCK)          # melody (balalaika feel)
    s.patch(0, 1, P_MUTED)          # accompanying chords
    s.patch(0, 2, P_MUTED)
    s.patch(0, 3, P_MUTED)
    s.patch(0, 4, P_BASS)
    s.patch(0, 5, P_GLOCK)          # melody lightly an octave up
    s.melody(0, KOROB_A, 0)
    s.melody(256, KOROB_B, 0)
    s.melody(0, KOROB_A, 5, shift=12, gap=0.5)      # lightly doubled an octave up for sparkle
    s.melody(256, KOROB_B, 5, shift=12, gap=0.5)
    for st, ln, name in KOROB_CH:
        for k, m in enumerate(voicing(name, 55, 3)):
            s.note(st + 4, 3, 1 + k, m, gap=0.4)        # offbeat stabs
            s.note(st + 12, 3, 1 + k, m, gap=0.4)
        r = bass_root(name, 36)
        for k, o in enumerate((0, 12, 7, 12)):          # bouncy bass
            s.note(st + k * 4, 4, 4, r + o, gap=0.25)
    for st in range(0, KOROB_LEN, 4):                   # fast rhythm
        if st % 16 == 0:
            s.drum(st, BD)
        if st % 16 == 8:
            s.drum(st, SD)
        s.drum(st, HH)
    s.loop_tick = 0
    s.end_tick = KOROB_LEN
    return render(s, 'TTPLAY')


# ---------------------------------------------------------------- game over ----
def song_over():
    s = Song(bpm=96, div=4)
    s.patch(0, 0, P_TROMB)
    s.patch(0, 1, P_STRINGS)
    s.patch(0, 2, P_STRINGS)
    s.patch(0, 3, P_STRINGS)
    s.patch(0, 4, P_BASS)
    s.melody(0, 'E5/8 D5/8 C5/8 B4/8 A4/16 G#4/8 A4/24', 0)
    for st, ln, name in ((0, 16, 'Am'), (16, 16, 'Dm'), (32, 16, 'E7'), (48, 24, 'Am')):
        for k, m in enumerate(voicing(name, 50, 3)):
            s.note(st, ln, 1 + k, m, gap=0.1)
        s.note(st, ln, 4, bass_root(name, 33), gap=0.1)
    s.end_tick = 76
    return render(s, 'TTOVER')


def main():
    songs = [song_title(), song_play(), song_over()]
    bundle(os.path.join(ROOT, 'SOUND.DAT'), songs)
    if '--vgm' in sys.argv:
        for name, data in songs:
            open(os.path.join(ROOT, 'tools', name + '.VGM'), 'wb').write(data)
            print('tools/%s.VGM' % name)


if __name__ == '__main__':
    main()
