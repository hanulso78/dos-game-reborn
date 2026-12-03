# Alley Cat — C Port and 256-Color Remaster

The 1984 IBM PC game **ALLEY CAT** (Bill Williams, SynSoft), disassembled and rewritten in C,
together with a remastered edition that adds VGA 256 colors, AdLib music and smooth movement.

* **ALLEY.EXE** — the original, as is. Game rules, speed and PC speaker sound are the same as the 1984 release.
  The screen the original drew in CGA 320x200 4 colors is shown unchanged on VGA.
* **ALLEYVGA.EXE** — the remaster. A 256-color screen with every graphic recolored, AdLib (OPL2) background music,
  and smooth movement in 1-pixel steps. **Game rules and speed are the same as the original.**

| Left: original (CGA 4 colors) / Right: remaster (VGA 256 colors) |
|---|
| ![Alley](docs/cmp-alley.png) |
| ![Bookshelf room](docs/cmp-shelf.png) |
| ![Title](docs/cmp-title.png) |

Rooms in the remaster — the cheese mouse holes, the love room, inside the fishbowl, the birdcage

![Rooms](docs/rooms.png)

## What changed in the remaster

**Graphics**
* Every graphic repainted in 256 colors (ALLEY256.SPR). The cat, bulldog, mice, bird, fish, windows, laundry,
  trash cans, bookshelf, cheese, fishbowl, hearts, and even the title lettering were all painted separately.
* A different color theme for each room. The screen is split into four bands with colors shifting smoothly from top to bottom,
  and the band boundaries are blended over 16 lines with a 4x4 ordered dither.
* On the title screen, on the clotheslines and inside the rooms, the cat is drawn with a 1-pixel outline so it stands out from the background.

**Movement** (game rules unchanged; only the presentation)
* The original moves things in jerky 4-pixel steps (one CGA byte); this version moves them continuously in 1-pixel steps.
* In-between frames are generated and inserted between animation frames. The cat blends the distance fields of two frames,
  while the bulldog and mice use hand-drawn in-betweens (`tools/tweens.py`).
* Where the original moves the same distance at uneven intervals (the bulldog alternates 50 ms and 117 ms),
  this is evened out using the average speed of recent steps.
* When the clotheslines scroll, the line strip also slides continuously 1 pixel at a time.

**Controls**
* Key presses take effect immediately. The original waited for the next clock tick and vertical retrace, lagging by up to about 0.2 s.
* Two arrow keys together give a diagonal jump. It still works if the two keys are pressed a few ms apart.
* Swimming in the fishbowl takes three steps per tick (about 2.5x faster, and easier to change direction).
* `Ctrl-Q` or `Ctrl-X` quits at any time; `Alt+1`..`7` jumps straight into each room.

**Sound**
* AdLib (OPL2) background music (SOUND.DAT): title, alley, rooms, fishbowl, love room, and level-end tunes.
* Sound effects stay on the PC speaker, as in the original.

**Speed** — made to run at full speed even on slow real hardware.
* The final 256-color index is written directly when drawing, so compositing the screen is just a copy.
* Only the changed span of each line is repainted, and only that much is copied to video memory.
* If the game falls behind 8088 time, drawing is deferred (game speed comes first).

Measured with fixed DOSBox cycles (distance the cat walks in 1 second / time to draw one frame).

| Approx. CPU | Before | Now |
|---|---|---|
| about 486DX2-66 (20000) | 172 px, 75ms | **228 px (full speed), 8.8ms** |
| about 486-33 (12000) | 64 px, 123ms | **228 px (full speed), 11.2ms** |
| about 386-40 (6000) | 54 px | 180 px, 18.0ms |

Requires a 386 or better, VGA and DOS. It is built as a 32-bit protected-mode program (DJGPP), so it does not run on a 286.

## Running

The build produces a release package; copy a whole program folder and run it in DOS or DOSBox.

```
ALLEY/      ALLEY.EXE     CWSDPMI.EXE  README.TXT
ALLEYVGA/   ALLEYVGA.EXE  CWSDPMI.EXE  ALLEY256.SPR  SOUND.DAT  README.TXT
```

`CWSDPMI.EXE` must be in the same folder. Background music needs an AdLib or Sound Blaster (port 388h)
(DOSBox works with its default settings).

**Controls**

| Key | |
|---|---|
| Arrows | Move |
| PgUp PgDn Home End | Diagonal |
| Alt | Jump / get out of a trash can, special actions such as in the birdcage |
| Esc | Pause | 
| Ctrl-S | Sound on/off |
| Ctrl-M | Menu | 
| Ctrl-R | Restart |
| Ctrl-Q, Ctrl-X | Quit (remaster) |
| Alt+1..7 | Go straight to that room (remaster) |

![Menu](docs/menu.png)

## Building

Requires DJGPP (gcc).

```
build.bat all          ALLEY.EXE and ALLEYVGA.EXE
build.bat test         test build (feeds keys from ALLEYTST.TXT and saves screens as BMP)
```

There are also tools that run on the PC (Windows, MSYS2 gcc).

```
sh build_host.sh       hosttest.exe (comparison with the original), preview256.exe (256-color preview)
sh build_movie.sh      movie.exe (runs the game and extracts frames and sound)
```

## How it was made

The original `ALLYCAT.EXE` (55KB, 8086 assembly) was disassembled and translated into C line by line.
The data segment is extracted verbatim from the original by `tools/mkdata.py` into `data.c`.
Video memory and game variables are kept at the same locations as in the original, and drawing happens in the same order.

**How correctness is checked**

* `tools/emu.py` is the reference emulator that runs the original on unicorn (8086).
* `tools/difftest.py` runs the original and the C version side by side with the same input and compares video memory and
  the data segment byte for byte at every event. The test scenarios (alley, all seven rooms, the dog,
  level end) must all match without a single differing byte.
* For the remaster, `tools/movie.c` extracts 60 frames at a time and `tools/motionchk.py` measures the motion
  (how many pixels moved per frame, stalls, jumps, disappearances).
* `tools/dosshot.py` runs the test build in DOSBox and collects screens at set times as PNG.

## Files

| | |
|---|---|
| `main.c` | Main program, room selection, input |
| `cat.c` `dog.c` `alley.c` `clothes.c` | Cat, bulldog, alley and thrown objects, clotheslines |
| `fishbowl.c` `spider.c` `cheese.c` `birdcage.c` `dogs.c` `love.c` | The seven rooms |
| `draw.c` `gfx.c` `bios.c` | Drawing |
| `score.c` `win.c` `title.c` `screen.c` `broom.c` | Score, level end, title, screen transitions, broom |
| `data.c` | Original data segment (generated by mkdata.py) |
| `sys_dos.c` | DOS: keyboard interrupt, timer, ports |
| `vidcga.c` | Original screen (CGA -> VGA) |
| `vid256.c` `col256.c` `actor.c` `musvgm.c` | Remaster: 256-color screen, coloring, smooth movement, AdLib music |
| `tools/` | Disassembly, comparison, graphics, music and verification tools |

## Copyright

The original ALLEY CAT is a 1984 game created by Bill Williams and published by IBM.
The C source, 256-color graphics and music arrangements in this repository were newly written while studying the original,
but the game's rules, graphic layout and data come from the original. The original copyright belongs to its rights holders.
This was made for personal study and preservation.

VGA REMASTER — In-Hak Min
