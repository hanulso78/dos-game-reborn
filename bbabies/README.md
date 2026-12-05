# Bouncing Babies

**Bouncing Babies** (Dave Baskin, 1984, IBM PC CGA): babies are jumping from a burning building, and your
firemen must bounce them on a stretcher across to the waiting ambulance.  It comes in two editions: one that
plays exactly like the original, and a new 256-color VGA edition.

![CGA original (left) and 256-color remaster (right)](compare_cga_vga.png)

## Running

Put these files together in one folder and run one of the programs under DOS or DOSBox.

| File | Contents |
|---|---|
| `BABYVGA.EXE` | VGA 256-color remaster |
| `BABIES.EXE` | Plays exactly like the original (four CGA colors) |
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

## Credits

Bouncing Babies © 1984 Dave Baskin.
