# SOKO-BAN (Spectrum HoloByte, 1988) — disassembly → C → VGA 256 colors

The original `SKB.EXE` (IBM CGA release, 188 KB of hand-written 8086 assembly) mechanically translated to C,
plus an enhanced edition that puts 256-color graphics and AdLib music on the same game code.
The text stays in the original English.

| Output | What |
|---|---|
| `SOKOBAN.EXE` | Straight translation of the original. Shows the CGA mode 4 / Tandy mode 9 screen in VGA mode 13h |
| `SOKOVGA.EXE` | Same game code + 256-color graphics (`SKBVGA.DAT`) + AdLib music (`SOUND.DAT`) |

![Original CGA and 256-color enhanced edition](shots/cga-vs-vga.png)

*Left is the original as-is (four CGA colors), right is the 256-color enhanced edition — the same screen drawn by the same game code.*

Both editions need `CWSDPMI.EXE` and the original data files (`INTRO1`, `LOBBY11`, `TAB*`, `ICON_DAT` …)
in the same folder. The build produces a ready-to-run release package:

```
SOKOVGA\SOKOVGA.EXE    256-color enhanced edition
SOKOBAN\SOKOBAN.EXE    original as-is
```

### Screens

| | |
|---|---|
| ![Lobby](shots/lobby.png) | ![Player select](shots/players.png) |
| ![Elevator](shots/elevator.png) | ![Editor](shots/editor.png) |

In the lobby you pick the EXIT / EDIT / PLAY elevator; inside the elevator, pressing a floor number
opens the level with that number. 1-50 are the original levels, 51-99 are levels made with the editor.

## Taking the original apart

* `SKB.EXE` is an uncompressed MZ executable. A single code segment holds about 14,700 instructions of
  hand-written assembly, with no indirect jumps, so the control flow can be followed all the way through.
* `tools/scan.py` follows the flow from the entry point and finds 63 functions, and `tools/asm2c.py`
  translates the instructions one by one into C. Registers are global variables (`AX`, `DS_` …), memory is a flat
  1 MB array `M[]`, and return addresses are stacked explicitly. Flags are computed only where they are used.
* Names are collected in `tools/names_parts/*.txt`, and `tools/mknames.py` merges them into `tools/names.txt`.
  The translator uses these to name functions and variables (`skbvars.h`).
  Segment register values are inferred along the flow, so that even at the same offset it can tell which segment's
  variable is meant when naming.

### How correctness is checked

* `tools/emu.py` runs the original machine code as-is with unicorn, and the translated C runs as
  `hosttest.exe`. The **registers and memory CRC at every interrupt** of the two are compared side by side
  (`tools/difftest.py`).
* Keyboard input scenarios drive `tools/regress.sh`, which runs each scenario through the
  original builds (CGA/Tandy) and the enhanced build and checks they all match.
* Capturing the real screen in DOSBox is done with `tools/dosshot.py` and key scripts.

## 256-color enhanced edition

The game code is not touched. The original draws to B800 in four CGA colors, so alongside it sits a
**color shadow** (`COL[]`, palette indices for the four pixels of each byte).

* When a picture file is unpacked (`load_pic`), when sprites are drawn (masked blit hook),
  and when memory is moved (`movs`), the colors follow along. Pixels without color get the per-screen theme color.
* Colors are baked in advance by `tools/mkvga.py` into `SKBVGA.DAT`. The coloring rules are in
  `tools/scenes.py` (screen pictures) and `tools/sprites_art.py` (sprites, tiles and font inside the EXE).
  Areas the original rendered with dot patterns (dithering) are grouped into one surface and colored evenly.
* Only in the enhanced edition: the elevator doors' in-between opening/closing frames and the people walking in the lobby
  are filled in over time to make them smooth, plus three AdLib (OPL2) background music tracks (`SOUND.DAT`).

## Building

The DOS builds use djgpp, the comparison test builds use MSYS2 mingw gcc, and the tools use python (capstone, unicorn, PIL).

```
python tools/mklist.py     listing.asm
python tools/mknames.py    tools/names.txt
python tools/asm2c.py      skbcode.c, skbcode.h, skbvars.h
python tools/mkdata.py     skbdata.c
python tools/mkvga.py      SKBVGA.DAT
python tools/mkmusic.py    SOUND.DAT
build.bat                  SOKOBAN.EXE, SOKOVGA.EXE  (djgpp)
sh build_host.sh           hosttest.exe, hostvga.exe (for comparison testing)
sh tools/regress.sh        regression test
```

## Folders

```
*.c *.h          translated code (generated files such as skbcode.c are not in the repository)
tools/           disassembly, translation, graphics, music and comparison test tools
tools/names_parts/  function and variable names assigned per section
shots/           screenshots
```

The original is Sokoban by Thinking Rabbit of Japan (1982), and this edition is the IBM PC release published
by Spectrum HoloByte in 1988. Rights to the original data files and executable belong to the original authors.
