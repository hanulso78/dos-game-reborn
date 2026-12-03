# King's Valley

The 1989 DOS game `B.EXE`, written in Turbo Pascal by APROMAN (POSTECH PPUC),
disassembled and translated to C, plus a new 256-color edition with redone graphics and sound.

![Title](docs/title.png)
![Stage 1](docs/stage1.png)

There are two executables.

| | Description |
|---|---|
| **KV.EXE** | The original as-is. Game rules, stages, sound and speed are the same as the 1989 release. The CGA 640x200 monochrome screen the original drew is shown centered on VGA 640x480, with each line doubled. |
| **KVVGA.EXE** | Enhanced edition. The same source compiled separately with `-DKVVGA`; only graphics and sound are changed. Game rules and speed are the same as KV.EXE. |

## What changed in KVVGA.EXE

- VESA 256-color 640x400 screen (if unavailable, centered 640x480; if that is unavailable too, 320x200)
- The outlines of the original monochrome graphics are kept as they are; only color and shading are added
  (explorer, mummies, golden coffin, doors, tools, soul stones ...)
- The 7 wall patterns become different stones (sandstone, lapis lazuli, jade, red granite, amethyst, gold, obsidian)
- The title picture is the original, colored in; only the title itself is redrawn in gold block letters
- AdLib (OPL2) background music - six newly composed Egyptian-style tunes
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
After building, just gather the following files into one folder (the build output is not kept in the repository).

- Common: `CWSDPMI.EXE` (DPMI server for running 32-bit code under DOS), `KINGS-V.IFM` (title picture),
  `KINGS-V.DAT` (stages)
- Additionally needed by KVVGA: `KV256.SPR` (256-color graphics), `SOUND.DAT` (AdLib tunes)
- Music requires an AdLib or Sound Blaster (port 388h) (DOSBox works with its default settings)

## Building

Compile with djgpp (i586-pc-msdosdjgpp, gcc 4.9). In a window with the djgpp environment set up:

```
make -f kv.mak             both
make -f kv.mak orig        KV.EXE
make -f kv.mak vga         KVVGA.EXE
make -f kv.mak test        KVTEST.EXE, KVTESTV.EXE (automated test builds)
make -f kv.mak clean
```

## Source

| File | |
|---|---|
| `kv.h` | Shared declarations, original address cross-reference |
| `main.c` | Main, global variables, running one game, key handling |
| `title.c` | Title, credits, first menu |
| `player.c` | Walking, ladders, bridges, jumping, death |
| `gamelib.c` | Scoreboard, room transitions, daggers, pickups, exit |
| `mummy.c` | Mummies |
| `editor.c` | Stage editor |
| `system.c` | Turbo Pascal Crt/Dos emulation, interrupt handlers, automated tests |
| `data.c` | Music scores, sprites and PCM extracted from the original data segment |
| `graph.c` | Monochrome screen (KV.EXE) - Borland Graph unit + CGA driver emulation |
| `graph256.c` | 256-color screen (KVVGA.EXE) - keeps a list of what was drawn and recomposes it |
| `musvgm.c` | AdLib (OPL2) VGM playback (KVVGA.EXE) |
| `listing.asm` | Original disassembly listing (with names applied) |

For the original graphics and sound, `graph256.c` looks up the color graphics by the "content" of the monochrome bitmap,
because the original swaps wall patterns at run time and mixes them with AND.

## Tools (`tools/`, Python + PIL)

| | |
|---|---|
| `unpklite.py` | Unpacks the PKLITE-compressed `B.EXE` into `B_UNP.EXE` / `B_UNP.BIN` |
| `mklist.py`, `dis.py`, `ds.py`, `names.txt` | Disassembly listing and naming |
| `mkdata.py` | Original data segment -> `data.c` |
| `mkspr256.py` | Colors the original monochrome graphics into `KV256.SPR` (`--preview folder` for preview PNGs) |
| `mkmusic.py` | Composes the AdLib tunes and bundles them into `SOUND.DAT` |
| `pbm2png.py` | Converts screens captured by the test builds to PNG |

## Testing

`KVTEST.EXE` / `KVTESTV.EXE`, built with `make -f kv.mak test`, execute the lines of `KVTEST.TXT`
in time order (for running in DOSBox without a keyboard).

```
<ms> down <scancode> <ASCII>    key press      e.g. 12000 down 02 31
<ms> up <scancode>              key release
<ms> shot <name>                screen to <name>.PBM (.PPM for KVTESTV)
<ms> set player <x> <y>         move the player
<ms> set exit                   treat all soul stones as collected and move to the exit
<ms> quit                       end
```

`KVTESTV.EXE` also draws the original monochrome screen alongside (`graph.c` compiled in again under `shadow_*` names),
and logs to `KVCHECK.LOG` whenever graphics that the original erased remain on the color screen.
This was used to hunt down leftover artifacts in the 256-color edition.

## Original

`B.EXE`, `KINGS-V.IFM` and `KINGS-V.DAT` are the original 1989 files.
The game's credits screen reads ART DESIGN AND MAIN PROGRAMMER OH JEON SEOK,
TECHNICAL ASSISTANT KIM HEA JIN, GAME DESIGNER KYEONG YEOL.
This repository ports that game to C and gives it new graphics and sound.
