# Off-Road

**OFF-ROAD** (1988, Monte Variakojis / MONTSOFT, IBM PC CGA, user-supported software), in two editions:
one that plays exactly like the original, and a newly made 256-color VGA remaster.

![CGA original (left) and 256-color remaster (right)](compare_cga_vga.png)

## Running

Copy the release package as a whole into DOS or DOSBox and run it.

| File | Contents |
|---|---|
| `ORVGA.EXE` | VGA 256-color remaster |
| `ORC.EXE` | Behaves exactly like the original (four CGA colors) |
| `CWSDPMI.EXE` | Helper program needed by both |

At startup you pick a machine as in the original (1 = IBM PC/XT … 5 = PS/2 386).  The game runs at the speed
the original had on the chosen machine — **3) IBM AT** is the normal speed the author tuned for (about 25 frames per second).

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

## Credits

OFF-ROAD is © 1988 Monte Variakojis / MONTSOFT. VGA remaster by In-Hak Min.
