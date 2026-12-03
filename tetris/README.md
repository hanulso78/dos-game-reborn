# TETRIS (Spectrum HoloByte, 1988) — disassembly → C → VGA 256 colors

The original `CTETRIS.EXE` (IBM CGA release, 8086 assembly compressed with MS EXEPACK) unpacked and
mechanically translated to C, plus an enhanced edition that puts 256-color graphics on the same game code.

| Output | What |
|---|---|
| `TETRIS.EXE` | Straight translation of the original. Shows the CGA mode 5 screen (black/cyan/red/white) in VGA mode 13h |
| `TETVGA.EXE` | Same game code + 256-color graphics (`TTVGA.DAT`) + AdLib background music (`SOUND.DAT`) |

![Original CGA and 256-color enhanced edition](shots/cga-vs-vga.png)

*Left is the original as-is (four CGA colors), right is the 256-color enhanced edition — the same screen drawn by the same game code.*

Both editions need `CWSDPMI.EXE` and the original data files (`BKGR0`..`BKGR9`, `SLC`, `TETRIS.TTL`)
in the same folder.  The build produces a ready-to-run release package:

```
TETVGA.EXE     256-color enhanced edition
TETRIS.EXE     original as-is
```

### Screens

| | |
|---|---|
| ![Title](shots/title.png) | ![Level select](shots/select.png) |
| ![In play](shots/game.png) | ![Help and statistics](shots/panels.png) |

Each time the level goes up, the background and music change to that level's.

![Background per level](shots/levels.png)

## Taking the original apart

* `CTETRIS.EXE` = MS EXEPACK. Unpacking it with `tools/unexepack.py` gives `CT_UNP.EXE`
  (data segment `000D`, code segment `0815`, 9 KB of code, hand-written assembly).
* `tools/scan.py` follows the flow from the entry point `0014` and finds 80 functions, 8425 bytes of code.
  (The remaining 760 bytes are dead code never called from anywhere — a trace of the CGA/Tandy/EGA editions sharing source.)
* Keyboard handling branches through the jump table at `15DA` (`DS:5C8D`, 23 keys).
* Graphics are drawn into the drawing buffer at `DS:01F2` (320x200 CGA, 80 bytes per line), then
  copied wholesale to `B800` at `1385`.  The piece cells are 8x8 (eight of them, 16 bytes each, starting at `DS:003F`).

## The translated C

* `tools/asm2c.py` → `ttcode.c` (one C function per function, registers are globals, memory is a 1 MB flat `M[]`).
  Only the flags that are used are computed, and flags passed in from the caller (the carry before `adc`) are tracked too.
* `ttdata.c` = the original load image (`tools/mkdata.py`), `cpu.h/cpu.c` = 8086 state and memory.
* `sys_dos.c` = DOS platform (djgpp): `int 10h/16h/1Ah/21h`, ports, files, screen output.
* Machine speed: the original reads `0040:006C` twice to measure speed and waits accordingly.  The translated C
  counts 8088 clocks (`CYC()`, string instructions by their length) to match the speed of a 4.77 MHz IBM PC
  (`TTFAST=1` disables this).  A piece drops one row every sixth frame.

### Comparison with the original

`tools/emu.py` (runs the original as-is with unicorn) and `hosttest.exe` (the translated C) are run with the same keys,
comparing registers at every interrupt, and memory/screen CRC every time a key is read.

```
sh build_host.sh              # hosttest.exe, hostvga.exe
sh tools/regress.sh           # key scenarios, both keyboard and joystick paths
python tools/difftest.py n "50:enter 300:enter 300:enter 40:left 30:space"
python tools/ftrace.py 20000 "..."   # find the first difference at function level
```

All five key scenarios (including random key mashing) match without a single differing line.

## 256-color enhanced edition

The game code is not touched.  Instead, a color table `COL[]` is kept for every memory byte, and 256 colors are written
in advance at the **source of the graphics**.  When the game moves those bytes (`movs`, `lods`/`stos`), the color table follows.

* Twelve backgrounds: `tools/vgaart.py` undoes the dot scattering (dithering) of the four-color CGA pictures to get even
  brightness, then repaints with rules set per picture (sky as a blue gradient, bricks in red earth tones …).
  The palette is `tools/pal.py` (16 CGA colors + 20 color ramps x 12 steps).
* Seven piece cells: `tools/tiles.py` draws them like gems (border, highlight, shadow, sparkle).
* Text: `1E3C` draws with AND/OR, so the color table doesn't follow; right after drawing, only the lit pixels are made gold.
* Scoreboard: the background is left as is and only the original lettering (SCORE/LINES/NEXT) is made gold, with a one-pixel
  shadow around it so it reads on any background.  Digits the game prints pick gold or a dark color based on the background brightness.
* Dithering is detected by how many of the eight surrounding pixels share the same color: dot-pattern areas are smoothed out
  evenly, while edges between areas are kept sharp.  Gradient banding caused by the color ramps having only 12 steps is removed with ordered dithering.
* Things with the same CGA color, such as sky and leaves, are told apart and colored by the 'density of surrounding black pixels' (`dmix`).
* Building the bundle file: `python tools/mkvga.py` → `TTVGA.DAT`

```
python tools/mkvga.py                                  # graphics bundle
python tools/shotvga.py "50:enter 300:enter ..." out.png   # preview on PC
python tools/dosshot.py tools/t_game.txt out.png tetvga.exe   # capture in DOSBox
```

## Sound

* **Sound effects**: PC speaker as in the original (it toggles port 61h directly).  In the translated C, `delay_loop` also
  really waits for 17 8088 clocks, so the pitch is the same — measured in DOSBox, the first half-period is 356 µs by the
  original's count and 363 µs measured (speaker toggle log `SPK.TXT`).
* **Background music** (enhanced edition only): not in the 1988 release.  The OPL3 (YMF262) music of
  **Tetris Classic** (Spectrum HoloByte, music by Paul Mogg), released by the same company in 1992, is
  laid over each screen.  The source (`vgm/`) is already an OPL3 stream, so it is stored unmodified, and
  `ttmusic.c` sends VGM `0x5E`/`0x5F` (bank 0/1) straight to AdLib ports 388/389 and 38A/38B.
  `tools/mkmusic.py` bundles sixteen tunes into `SOUND.DAT`.

  | Tune | When |
  |---|---|
  | TITLE | Title, menu, level select |
  | LEVEL1..LEVEL10 | In play - each time the level goes up, that level's tune (like the background picture) |
  | GAMEOVER | Once, when the game ends |
  | SPLASH, ADVANCE, TOP10, HIGHSC | Included in the bundle as well |

  Long tunes loop back to the start when they end.  When switching tunes, both banks are cleared completely
  so the previous tune's 4-op/NEW settings don't linger.  Turning sound off in the game with **S** also stops the music,
  and without an AdLib it quietly does nothing.
  To check by ear, render a WAV with `tools/vgmwav.c` (Nuked OPL3):
  `tools/vgmwav.exe tools/TITLE.VGM listen.wav 40`
  (the earlier route of converting the Atari version's POKEY music to OPL2 remains in `tools/vgm2opl.py`)

## Building

```
build.bat            TETRIS.EXE
build.bat vga        TETVGA.EXE
sh build_host.sh     PC comparison test builds
python tools/mkvga.py    TTVGA.DAT (256-color graphics)
python tools/mkmusic.py  SOUND.DAT (background music, Atari POKEY music in vgz/ converted to OPL2)
```
