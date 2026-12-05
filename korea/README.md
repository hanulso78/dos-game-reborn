# KOREAN TETRIS

**Korean Tetris** is a Korean-made Tetris game created in 1990 by PARK S.G. It comes in two editions: a faithful
reproduction of the original, and a new edition with **256-color graphics and AdLib music**.

| Program | Which version |
| --- | --- |
| `KOREA.EXE` | Faithful edition of the 1990 original. Monochrome screen, "beep beep" sound from the PC speaker |
| `KOREAVGA.EXE` | The new edition. 256-color graphics, AdLib background music, smoothly moving blocks |

Both versions have the same game rules, 100 stages and speed as the original.

## Screenshots

| Title screen (color edition) | In game (color edition) |
| --- | --- |
| ![Title screen](docs/title_vga.png) | ![Game screen](docs/play_vga.png) |

| Stage editor (color edition) | Title screen (1990 original) |
| --- | --- |
| ![Editor](docs/editor_vga.png) | ![Original title screen](docs/title_mono.png) |

## About the game

It is **Tetris**: stack falling blocks to fill horizontal rows, and full rows disappear.
It adds one more thing.

- **People are trapped** around the board. Clear rows to rescue them all and you advance to the next stage.
- Sometimes an **item** (rocket, bomb, laser, turbo) falls instead of a block.
- As time passes, **obstacle effects** kick in, such as the board shifting sideways or bricks appearing.
- There are 100 stages, and you can edit them or create new ones with the in-game **editor**.

### Controls

| Key | Action |
| --- | --- |
| ← → | Move block |
| ↓ | Move down one row |
| ↑ or keypad 5 | Rotate block |
| Space | Drop to the bottom at once |
| F1 | Background music on/off |
| Esc | Quit |

## How to play

DOS programs don't run directly on modern (Windows) computers, so use **DOSBox**, a free DOS emulator.

1. Install [DOSBox](https://www.dosbox.com/).
2. Prepare the `KOREAVGA` (color edition) or `KOREA` (original) folder from the release package.
3. Start DOSBox and type the following. (Replace `C:\games\KOREAVGA` with where you put the folder.)

   ```
   mount c C:\games\KOREAVGA
   c:
   koreavga
   ```

   For the original, type `korea` on the last line.

Keep all files in the folder together; don't delete any. In particular, `CWSDPMI.EXE` is a helper program required to run the game.

## What's different in the color edition

- All 256 monochrome graphics were colored one by one (glass bricks, the Korean flag, gold borders, etc.).
- Each letter of the "KOREAN TETRIS" title is painted a different color.
- The background music is newly arranged. The menu plays a rock version of Arirang, and the game plays a medley of
  Korobeiniki, the Russian folk song famous as Tetris music, and Arirang. Both are public-domain folk songs.
- Blocks glide from cell to cell instead of jumping abruptly.
- Two unfinished items in the original menu were replaced with "QUIT".

## Original author

The original game is the work of PARK S.G., 1990. This edition was made to preserve old Korean-made games.
