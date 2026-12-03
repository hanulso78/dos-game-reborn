# Off-Road — C translation + VGA 256-color remaster

The original executable `OFFROAD.EXE` of **OFF-ROAD** (1988, Monte Variakojis / MONTSOFT, IBM PC CGA, user-supported software),
disassembled and translated to C, plus a newly made 256-color VGA edition.

![CGA original (left) and 256-color remaster (right)](compare_cga_vga.png)

## Running

The build produces a release package; copy it as a whole into DOS or DOSBox and run it.

| File | Contents |
|---|---|
| `ORVGA.EXE` | VGA 256-color remaster |
| `ORC.EXE` | Behaves exactly like the original (four CGA colors) |
| `CWSDPMI.EXE` | 32-bit DOS runtime helper (needed by both) |

At startup you pick a machine as in the original (1 = IBM PC/XT … 5 = PS/2 386).  The port emulates the speed
the original ran at on the chosen machine — **3) IBM AT** is the normal speed the author tuned for (about 25 frames per second).

Controls: → accelerate, ← decelerate, ↑ jump, SPACE fire, P pause, Ctrl+R restart, ESC to DOS, Ctrl+Q quit immediately.

### Recommended specs

| | Minimum | Recommended |
|---|---|---|
| ORC (CGA edition) | 386DX-33 | 386DX-40 or better |
| ORVGA (256-color edition) | 386DX-33 (94% of original speed, choppy display) | 386DX-40 / 486 or better |
| Memory | 2MB | 4MB |

Measured in DOSBox (AT mode, original speed 25.7 frames/s):

| cycles (approx.) | ORC | ORVGA (game speed / frames shown on screen) |
|---|---|---|
| 6000 (386DX-33) | 25.1 | 24.2 / about 55% |
| 7500 (386DX-40) | 25.7 | 24.7 / about 88% |
| 9000 (386DX-40 / 486SX-25) | 25.7 | 25.1 / about 93% |
| 13000 (486DX-33) or more | 25.7 | 25.7 / nearly all |

If the PC is too slow and falls behind, game speed is kept and only screen updates are skipped (at least one frame in three is shown).

## VGA enhancements

- Sky: a different theme per level (title sunset, desert day, red canyon, sunset, moonlit night with stars, dawn mist, grassland, volcano, snowy mountains)
- Parallax scrolling with distant mountain silhouettes moving slower than the ridge line
- The original one-pixel mountain ridge → mountains with shaded texture and a glowing ridge
- Green-band ground → a dirt road with grass edges and tire tracks, scrolling at the truck's speed
- 65 sprites repainted by material: red truck (silver wheels, rubber tires, windows, headlights),
  fiery explosions, wooden crates, rocks, steel missiles, olive-drab helicopters/planes, purple monster faces …
- Truck suspension: wheels droop in the air, and the body sinks and bounces back on landing (visual only, gameplay unchanged)
- Scoreboard: gradient letters on a metal plate, "VGA REMASTER BY IN-HAK MIN" in the title
- Gameplay and sprite shapes are exactly the original (not a single pixel changed, only new colors)

## How it was made

- The original is 55KB of hand-written assembly (data segment 0020, code segment 089D).  `tools/asm2c.py` machine-translates
  the whole program into a single C function (`or_code.c`).  Registers are global variables and memory is an array laid out at
  the same real-mode addresses, so even the stack contents match the original.
- The original uses no interrupts and runs at CPU speed (`mov cx,[004C] / loop $` every frame; keys are read by peeking
  directly into the BIOS keyboard buffer).  The translated C treats the end of a frame as a 'poll point', puts keyboard scan
  codes into the BIOS buffer there, and adds an estimated 8088 clock count per block to match the timing of the chosen machine (`sys_dos.c`).
- Four frequently run original functions (XOR sprite 2455, mountain ridge 2987, random number 2A42, screen clear 30F0) run as
  hand-translated fast versions (`orfast.c`).  Even the values left in registers, memory and stack are the same as the translated
  version (verified by comparison).  ret/indirect branches in the translated code jump straight via a table of label addresses,
  and word memory accesses are done in one step.
- The original run on the unicorn emulator (`tools/emu.py`) and the translated C (`hosttest.exe`, 256-color `hostvga.exe`) were run
  with the same key scripts, comparing registers and all of memory at every poll point (`tools/difftest.py`, random scripts +
  levels 1-9 with test-only infinite lives/level warp (`INF=1 WARP=n`): all identical).
- The 256-color edition (`orvga.c`) rebuilds each frame by reading the CGA screen and game variables: XOR sprites by tracking
  draw/erase pairs in a list and using pictures pre-colored by `tools/mkvga.py`, mountains from the original's ridge height table, and text via tags.

## Building

- DOS: djgpp — `build.bat` (ORC.EXE), `build.bat vga` (ORVGA.EXE)
- Test build (Windows, MSYS2 mingw gcc): `sh build_host.sh [vga]`
- Regenerating the translation: put the original `OFFROAD.EXE` in `orig/` and run `sh regen.sh [vga]`
  (Python 3 + capstone, unicorn, Pillow).  The original executable is not included in the repository.
- Comparison: `python tools/monkey.py seed ticks > script.txt` → `EVERY=5 python tools/difftest.py script.txt ticks`
  (`HOST=hostvga.exe` for the 256-color edition), DOSBox capture: `python tools/dosshot.py script.txt result.png orvga.exe`
  (runs without opening a window; with `REAL=1 CYCLES=26800` it measures real speed)
