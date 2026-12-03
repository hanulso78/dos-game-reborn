# Space Commanders — C translation + VGA 256-color remaster

The original executable `SPACECOM.EXE` of **Space Commanders** (1983, Columbia Data Products, IBM PC CGA),
disassembled and translated to C, plus a newly made 256-color VGA edition.

![CGA original (left) and 256-color remaster (right)](compare_cga_vga.png)

## Running

The build produces a release package; copy it as a whole into DOS or DOSBox and run it.

| File | Contents |
|---|---|
| `SCVGA.EXE` | VGA 256-color remaster |
| `SC.EXE` | Behaves exactly like the original (four CGA colors) |
| `CWSDPMI.EXE` | 32-bit DOS runtime helper (needed by both) |

Controls: arrows = ship, SPACE = fire, ENTER = start, 1-5 = difficulty, SCROLL LOCK = pause, Q = sound,
CTRL-C = end game, Ctrl+Q = quit immediately.

### Recommended specs

| | Minimum | Recommended |
|---|---|---|
| CPU | 386 (slightly slow) | 486 or better |
| Memory | 2MB | 4MB |
| Graphics | SC: CGA compatible / SCVGA: VGA | VGA |
| Sound | PC speaker | PC speaker |

At DOSBox cycles=26800 (486 class), both editions reach the original speed (910Hz timer).

## VGA enhancements

- Space background: purple/blue nebulae + twinkling stars
- Materials and 3D shading for each of the 5 alien types, with glinting edges
- Color sets change per round as in the original; when your ship explodes, space is tinted that color
- Gold/silver player ship, fiery explosions, glowing missiles and bombs
- Chrome score digits, gold/silver menu text, a metal-plate title badge and chrome title lettering
- Sprite shapes and gameplay are exactly the original (not a single pixel changed, only new colors)

## How it was made

- The original is 16KB of hand-written assembly.  `tools/asm2c.py` machine-translates the whole program into a single
  C function (`sc_code.c`).  Registers are global variables and memory is an array laid out at the same real-mode addresses, so even the stack contents match the original.
- The original reprograms the PIT timer to 910Hz and counts time with its own interrupt.  The translated C injects
  timer/keyboard interrupts only at the places where the original waits for time (poll points).
- The original run on the unicorn emulator (`tools/emu.py`) and the translated C (`hosttest.exe`) were run with the same
  key scripts, comparing registers and all of memory at every poll point (`tools/difftest.py`: all identical).
- The 256-color edition (`scvga.c`) tags every CGA screen byte with 'which pixel of which picture was copied here',
  and redraws it with 256-color pictures pre-colored by `tools/mkvga.py`.

## Building

- DOS: djgpp — `build.bat` (SC.EXE), `build.bat vga` (SCVGA.EXE)
- Test build (Windows, MSYS2 mingw gcc): `sh build_host.sh [vga]`
- Regenerating the translation: put the original `SPACECOM.EXE` in `orig/` and run `sh regen.sh [vga]`
  (Python 3 + capstone, unicorn, numpy, Pillow).  The original executable is not included in the repository.
