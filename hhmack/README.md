# Hard Hat Mack — Faithful Edition + VGA 256-Color Remaster

The 1984 Electronic Arts IBM PC release of *Hard Hat Mack* (`HHMACK.COM`, Dana How & Kevin Gilmore),
in two editions: one that plays exactly like the original, and one with the game rules, speed and sound unchanged
and only the screen redrawn in VGA 256 colors.

![Original CGA and VGA remaster](shots/doc/cga-vga-1.png)

Left is the original CGA 4 colors, right is the VGA version at the same moment (the gameplay is identical).

![The second screen side by side too](shots/doc/cga-vga-2.png)

| | |
|---|---|
| `HHMACK.EXE` | Version that behaves exactly like the original (CGA 4 colors) |
| `HHVGA.EXE` | The same game, with only the screen in VGA 256 colors |

## Screenshots

| | |
|---|---|
| ![Title screen](shots/doc/title.png) | ![First screen](shots/doc/level1.png) |
| ![Second screen](shots/doc/level2.png) | ![Third screen](shots/doc/level3.png) |

The title screen, and the three screens that make up one round (girders / conveyor / elevator).
Each screen has a different sky and city background.

## Running

Keep `HHMACK.EXE`, `HHVGA.EXE` and `CWSDPMI.EXE` in one folder, then in DOS or DOSBox run

```
HHMACK        original edition
HHVGA         VGA edition
HHVGA -2      twice as fast (-1 .. -8)
```

* A VGA graphics card is required (DOSBox default settings are fine).
* The original game had no timer and ran at the speed of the CPU, so both editions run at the speed of a 4.77MHz IBM PC,
  with the same speaker pitch. Add `-1` … `-8` on the command line to speed the game up by that factor.
* On a 486 the VGA edition runs at almost exactly the original PC speed; on a 386 it is a little slower.
  If you need the original speed on a 386, use the CGA edition (`HHMACK.EXE`).

## Controls

| Key | |
|---|---|
| `←` / `→` | Left / right |
| `↑` or `A` | Climb up a ladder |
| `↓` or `Z` | Climb down a ladder |
| Space | Jump |

On the title screen

| Key | |
|---|---|
| `1` / `2` / `3` | Start from that screen |
| `Alt` | Redefine the control keys |
| `F10` | Calibrate the joystick (text screen) |
| `F1` | Exit to DOS |

Added in this edition

| Key | |
|---|---|
| `Ctrl+Q` | Exit to DOS at any time |
| `Alt+→` / `Alt+←` | Next / previous stage (during a game, score and lives are kept; on the title or demo screen, starts a new game at that stage) |

Pressing and releasing `Alt` alone still opens the key setup screen, as in the original.

## Notes

`HHMACK.COM` is a 1984 commercial game by Electronic Arts.  This is a study and translation of it;
the copyright still belongs to the original authors.

VGA remaster: IN-HAK MIN
