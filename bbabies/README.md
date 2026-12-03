# Bouncing Babies — C translation + VGA 256-color remaster

The original executable `BBABIES.EXE` of **Bouncing Babies** (Dave Baskin, 1984, IBM PC CGA),
a compiled BASIC game, disassembled and translated to C, plus a newly made 256-color VGA edition.

![CGA original (left) and 256-color remaster (right)](compare_cga_vga.png)

## Running

Copy the built programs together with `CWSDPMI.EXE` into DOS or DOSBox and run one of them.

| File | Contents |
|---|---|
| `BABYVGA.EXE` | VGA 256-color remaster |
| `BABIES.EXE` | Behaves exactly like the original (four CGA colors) |
| `CWSDPMI.EXE` | 32-bit DOS runtime helper (needed by both) |

Controls (as in the original): ← → or 1 2 3 = move the firemen, SPACE = start, ESC = end,
Ctrl+Q = quit immediately.  Set `BBNOSND=1` to turn the sound off.

### Recommended specs

| | Minimum | Recommended |
|---|---|---|
| CPU | 386 | 486 or better |
| Memory | 2MB | 4MB |
| Graphics | BABIES: CGA compatible / BABYVGA: VGA | VGA |
| Sound | PC speaker | PC speaker |

The original ran as fast as the CPU allowed, so on anything newer than an IBM PC it was unplayable.
Both editions now run at the speed of a 4.77MHz IBM PC on any machine.  In DOSBox, cycles=12000
or more gives full speed for the VGA edition (cycles=8000 for the CGA edition).

## VGA enhancements

- Night sky with stars and a distant city skyline, glowing orange near the ground
- Red brick building with stone trim; the rooms behind the windows glow and flicker
- Flames hot white-yellow inside and red at the edges, flickering
- Firemen with red helmets, tan coats, gloves, blue pants and boots, holding a canvas stretcher
- Babies with skin tones and blue diapers; white ambulance with a red cross and a real tire
- Gradient title lettering, gold score digits, text with a drop shadow
- The game itself is exactly the original: shapes, timing and rules are unchanged, only colors are new

## How it was made

- The original was compiled with IBM BASIC Compiler 1.0: the program plus the BASIC runtime.
  `tools/asm2c.py` machine-translates both, instruction by instruction, into a single C function
  (`bb_code.c`).  Registers are global variables and memory is an array laid out at the same
  real-mode addresses, so even the stack contents match the original.
- Time is counted in 8088 clock cycles of the translated code (a virtual clock).  Timer and keyboard
  interrupts are delivered only where the original waits (keyboard checks and the music wait loop),
  and the DOS build paces the virtual clock to real time.
- The original run on the unicorn emulator (`tools/emu.py`) and the translated C (`hosttest.exe`)
  were run with the same key scripts, comparing registers and all of memory at every poll point
  (`tools/difftest.py`: all identical, including an auto-player run through three waves).
- The 256-color edition (`bbvga.c`) records, for every CGA screen byte, which BASIC statement drew
  it (the call site in the game code).  The scene drawn once at the start is kept apart, so the
  XOR-drawn flames, babies and firemen can be separated from it and colored as objects.
  `tools/mkvga.py` makes the palette, the backdrop and the statement table (`bbvgatab.c`).

## Building

- DOS: djgpp — `build.bat` (both), `build.bat orig` (BABIES.EXE), `build.bat vga` (BABYVGA.EXE)
- Test build (Windows, MSYS2 mingw gcc): `sh build_host.sh [vga]`
- Regenerating the translation: put the original `BBABIES.EXE` in `orig/` and run `sh regen.sh [vga]`
  (Python 3 + capstone, unicorn, Pillow).  The original executable is not included in the repository.
