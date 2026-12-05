# TETRIS (Spectrum HoloByte, 1988)

The IBM PC CGA release of **TETRIS** (Alexey Pajitnov, Spectrum HoloByte, 1988), in two editions:
one that plays exactly like the original, and an enhanced edition with 256-color graphics and AdLib background music.

![Original CGA and 256-color enhanced edition](shots/cga-vs-vga.png)

*Left is the original as-is (four CGA colors), right is the 256-color enhanced edition — the same game screen.*

## Running

Put all of these files together in one folder and run under DOS or DOSBox:

| File | Contents |
|---|---|
| `TETVGA.EXE` | 256-color enhanced edition with background music |
| `TETRIS.EXE` | Original as-is (CGA black/cyan/red/white, shown on a VGA screen) |
| `TTVGA.DAT` | 256-color graphics (needed by `TETVGA.EXE`) |
| `SOUND.DAT` | Background music (needed by `TETVGA.EXE`) |
| `CWSDPMI.EXE` | 32-bit DOS runtime helper (needed by both) |
| `BKGR0`..`BKGR9`, `SLC`, `TETRIS.TTL` | Original game data (needed by both) |
| `HIGH` | High score table (updated as you play) |

A VGA card is required (DOSBox default settings work).  Background music plays only with an
AdLib/Sound Blaster; without one the game stays quiet and runs normally.
At startup the game asks whether to use a joystick: press N to play with the keyboard.

The game runs at the speed of a 4.77 MHz IBM PC, as the original intended.  To run at full speed
without waiting, enter `SET TTFAST=1` first.

## Controls

| Key | Action |
|---|---|
| Left/Right arrows, J / L | Move sideways |
| Keypad 5, K, Enter | Rotate |
| Space, keypad 2, comma | Drop |
| Keypad 8, I | Speed up the fall |
| Keypad 1, M | Show / hide the next piece |
| F1 | Help (key list) |
| F2 | Statistics (how many of each piece) |
| F3 | Current level |
| F4 | About this level's background |
| S | Sound on / off (also stops the music) |
| P | Pause (P again to resume) |
| ESC | Boss screen (statistics) |
| Q | Quit |

The title is followed by the credits and the level/height select screen: choose with the arrows and press Enter to start.

### Screens

| | |
|---|---|
| ![Title](shots/title.png) | ![Level select](shots/select.png) |
| ![In play](shots/game.png) | ![Help and statistics](shots/panels.png) |

Each time the level goes up, the background and music change to that level's.

![Background per level](shots/levels.png)

## 256-color enhanced edition

Rules, scoring, piece order and speed are exactly the original's; only the picture and the music are new.

* Twelve backgrounds repainted in 256 colors: the dotted shading of the four-color pictures becomes smooth,
  with colors chosen per picture (sky as a blue gradient, bricks in red earth tones, snow, leaves …).
* The seven piece cells are drawn like gems, with a border, highlight, shadow and sparkle.
* Text is gold.  The scoreboard lettering (SCORE/LINES/NEXT) is gold with a thin shadow so it reads on any
  background, and digits are gold or dark depending on the background brightness.

## Sound

* **Sound effects**: PC speaker, as in the original, with the same pitch and length.
* **Background music** (enhanced edition only): not in the 1988 release.  The OPL3 music of
  **Tetris Classic** (Spectrum HoloByte, 1992, music by Paul Mogg) plays on each screen:

  | Tune | When |
  |---|---|
  | TITLE | Title, menu, level select |
  | LEVEL1..LEVEL10 | In play - each time the level goes up, that level's tune (like the background picture) |
  | GAMEOVER | Once, when the game ends |

  Long tunes loop back to the start when they end.  Turning sound off with **S** also stops the music.

## Credits

TETRIS was created by Alexey Pajitnov and published by Spectrum HoloByte in 1988.
The background music is from Tetris Classic (Spectrum HoloByte, 1992), composed by Paul Mogg.
