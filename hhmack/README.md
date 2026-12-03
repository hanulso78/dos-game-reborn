# Hard Hat Mack — C Translation + VGA 256-Color Remaster

The 1984 Electronic Arts IBM PC release of *Hard Hat Mack* (`HHMACK.COM`, Dana How & Kevin Gilmore),
disassembled and translated into C, with the game rules, speed and sound left exactly as in the original and only the screen redrawn in VGA 256 colors.

![Original CGA and VGA remaster](shots/doc/cga-vga-1.png)

Left is the original CGA 4 colors, right is the VGA version at the same moment (the game side does not differ by a single byte).

![The second screen side by side too](shots/doc/cga-vga-2.png)

| | |
|---|---|
| `HHMACK.EXE` | Version that behaves exactly like the original (CGA 4 colors) |
| `HHVGA.EXE` | The same game, with only the screen in VGA 256 colors |

The build produces a release package with ready-to-run executables (keep them in one folder with `CWSDPMI.EXE`).

## Screenshots

| | |
|---|---|
| ![Title screen](shots/doc/title.png) | ![First screen](shots/doc/level1.png) |
| ![Second screen](shots/doc/level2.png) | ![Third screen](shots/doc/level3.png) |

The title screen, and the three screens that make up one round (girders / conveyor / elevator).
Each screen has a different sky and city background.

## How it was translated

The original is hand-written assembly mechanically converted to 8086 from the Apple II 6502 version.
Apple-style habits remain intact: 7-pixel cells, a 20-pixel margin added via a line table (`052D`), and timing measured by CPU speed with no timer.

* `tools/asm2c.py` — translates the whole program into **a single function** (`hh_run`).
  `call` pushes the return address onto the emulated memory `M[]`, and `ret` becomes a `switch` that jumps to the return address
  (even the push order matches the original).  Flags are computed only when needed, based on where they are used.
* 8088 clock cycles are counted into `cyc`, and `sys_dos.c` throttles against the PIT (= CPU/4).
  This reproduces the speed and speaker pitch of a 4.77MHz IBM PC exactly.
* Keys are injected only at the spot where the original reads the keyboard ([0781]).

## VGA remaster

Every time something is written to CGA video memory, **which graphic and which byte of it the data came from** is recorded per pixel (the tag layer).
Colors are chosen from those tags at composite time, so even the same CGA color comes out differently for girders, bricks, ladders and people.

* Moving graphics drawn with XOR are kept in a list and drawn separately (a visible/invisible mask per pixel).
* The model is compared with the actual CGA screen, and wherever they disagree the CGA wins.
* Flying rivets and the crane cable are kept in a separate dot layer.
* For slow machines (386/486): a static-graphics cache, redrawing only changed lines, and a per-frame line budget.
  **Lines covered by moving graphics are never deferred** — deferring them would split a character across two frames and make the body look cut off.

## Added controls

| Key | |
|---|---|
| `Ctrl+Q` | Exit to DOS at any time |
| `Alt+→` / `Alt+←` | Next / previous stage (during a game, score and lives are kept) |
| `-1` … `-8` | Given on the command line, speeds the game up by that factor |

The original controls are described in the README.TXT of the release package.

## Building

```
build.bat            DOS version (djgpp + CWSDPMI)
sh build_host.sh     version that runs on Windows/Linux (for testing)
```

## Verifying correctness

* `tools/emu.py` (runs the original `HHMACK.COM` unchanged on unicorn) and `hosttest.exe` are
  compared at every keyboard-read point, down to the registers and a memory CRC (`tools/regress.sh`).
* The VGA side must match 14 reference screens byte for byte
  (`a*` = `tools/_k7.txt`, `b*` = `tools/_k9.txt`).
* The debug build (`-DVGADEBUG`) reports ghost graphics (GHOST), model mismatches (INCONS),
  and spots missed by partial updates (HHSTALE).

## Notes

`HHMACK.COM` is a 1984 commercial game by Electronic Arts.  This repository is a study and translation of it;
the copyright still belongs to the original authors.

VGA remaster: IN-HAK MIN
