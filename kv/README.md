# King's Valley

A 1989 DOS game by APROMAN (POSTECH PPUC), in two editions: the original as it was,
and a new 256-color edition with redone graphics and sound.

![Title](docs/title.png)
![Stage 1](docs/stage1.png)

There are two executables.

| | Description |
|---|---|
| **KV.EXE** | The original as-is. Game rules, stages, sound and speed are the same as the 1989 release. The original monochrome screen is shown centered on a VGA display. |
| **KVVGA.EXE** | Enhanced edition. Only graphics and sound are changed; game rules and speed are the same as KV.EXE. |

## What changed in KVVGA.EXE

- 256-color 640x400 screen (falls back to 640x480 or 320x200 if your video card cannot show it)
- The outlines of the original monochrome graphics are kept as they are; only color and shading are added
  (explorer, mummies, golden coffin, doors, tools, soul stones ...)
- The 7 wall patterns become different stones (sandstone, lapis lazuli, jade, red granite, amethyst, gold, obsidian)
- The title picture is the original, colored in; only the title itself is redrawn in gold block letters
- AdLib background music - six newly composed Egyptian-style tunes
  (title, in-game, percussion only, stage clear, death, game over). Sound effects stay on the PC speaker as in the original
- `Esc` during play exits straight to DOS
- When arrow keys overlap and you release the earlier one, the player turns around immediately without hesitating

## The game

Wander through the rooms inside the pyramid and collect all the soul stones (SOUL STONE) to open the exit door.
If a mummy catches you, you lose a life. You can carry only one of the tools lying around at a time.

| Key | |
|---|---|
| Left / Right | Walk |
| Up / Down | Climb up / down ladders |
| Space | Jump, or use the held tool (throw a dagger, dig bricks with pickaxe/shovel/drill) |
| F1 / F2 | Pause / room map |
| F3 | Background music ↔ beat |
| F4 / F10 | Give up a life (when trapped) / end game |
| Esc | Straight to DOS (KVVGA.EXE only) |

In the first menu, `1` starts a game, `2` edits stages, `3` starts at a chosen stage, `4` quits.
There are 60 stages, and the wall pattern changes every 10 stages.

In the stage editor, move the cursor with the arrow keys; `F1` places a tile, `F3`/`F4` select the next/previous tile,
`Space` erases, `F9` clears the whole room, `a`..`i` switch rooms (a stage is 3x3 rooms),
and `ESC` saves to `KINGS-V.DAT` and exits.

## Running

In DOSBox or DOS, go to the folder and type `KV` or `KVVGA`.
Keep the following files together in one folder (the release package has them ready).

- Both editions: `CWSDPMI.EXE` (helper program needed to run the game), `KINGS-V.IFM` (title picture),
  `KINGS-V.DAT` (stages)
- Additionally needed by KVVGA: `KV256.SPR` (256-color graphics), `SOUND.DAT` (AdLib tunes)
- Music requires an AdLib or Sound Blaster (port 388h) (DOSBox works with its default settings)

## Original

The original 1989 game files are `B.EXE`, `KINGS-V.IFM` and `KINGS-V.DAT`.
The game's credits screen reads ART DESIGN AND MAIN PROGRAMMER OH JEON SEOK,
TECHNICAL ASSISTANT KIM HEA JIN, GAME DESIGNER KYEONG YEOL.
This edition brings that game to modern machines and gives it new graphics and sound.
