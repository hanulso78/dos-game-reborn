# -*- coding: utf-8 -*-
"""TETVGA.EXE background music - picks OPL3 (YMF262) VGMs of Tetris Classic (1992, Spectrum HoloByte, music by Paul Mogg)
   per screen and bundles them into a single SOUND.DAT.

   Usage :  python tools/mkmusic.py [--wav]      (--wav: also writes WAVs for listening)

   The sources (vgm/) are already OPL3 streams, so they are stored unchanged.  ttmusic.c
   sends the 0x5E/0x5F (bank 0/1) commands straight to AdLib ports 388/389, 38A/38B.
   (the old route converting the Atari version's POKEY music to OPL2 remains in tools/vgm2opl.py)
"""
import os, sys, gzip, struct, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oplvgm import bundle

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = os.path.join(ROOT, 'vgm')

#  (song name, source file)  - must match the MUS_* order in ttvga.h
TRACKS = [
    ('SPLASH', '01_Splash.vgm'),
    ('TITLE', '02_Title.vgm'),
    ('LEVEL1', '03_Level1.vgm'),
    ('LEVEL2', '05_Level2.vgm'),
    ('LEVEL3', '06_Level3.vgm'),
    ('LEVEL4', '07_Level4.vgm'),
    ('LEVEL5', '08_Level5.vgm'),
    ('LEVEL6', '09_Level6.vgm'),
    ('LEVEL7', '10_Level7.vgm'),
    ('LEVEL8', '11_Level8.vgm'),
    ('LEVEL9', '12_Level9.vgm'),
    ('LEVEL10', '13_Level10.vgm'),
    ('ADVANCE', '04_AdvanceLevel.vgm'),
    ('GAMEOVER', '14_GameOver.vgm'),
    ('TOP10', '15_Top10.vgm'),
    ('HIGHSC', '16_HighScore.vgm'),
]


def load(path):
    d = open(path, 'rb').read()
    if d[:2] == b'\x1f\x8b':
        d = gzip.decompress(d)
    return d


def main():
    songs = []
    for name, src in TRACKS:
        d = load(os.path.join(SRC, src))
        n = struct.unpack('<I', d[0x18:0x1c])[0]
        print('%-8s <- %-22s %6d bytes  %4.0f초' % (name, src, len(d), n / 44100.0))
        songs.append((name, d))
    bundle(os.path.join(ROOT, 'SOUND.DAT'), songs)
    if '--wav' in sys.argv:
        exe = os.path.join(ROOT, 'tools', 'vgmwav.exe')
        for name, d in songs[:3]:
            tmp = os.path.join(ROOT, 'tools', name + '.VGM')
            open(tmp, 'wb').write(d)
            subprocess.run([exe, tmp, os.path.join(ROOT, 'tools', name + '.wav'), '45'])


if __name__ == '__main__':
    main()
