# Space Commanders

**Space Commanders** (1983, Columbia Data Products, IBM PC CGA) is a space shooter: fly your ship and
shoot down waves of alien invaders.  It comes in two editions: one that plays exactly like the
original, and a new 256-color VGA edition.

![CGA original (left) and 256-color remaster (right)](compare_cga_vga.png)

## Running

Put these files together in one folder and run under DOS or DOSBox.

| File | Contents |
|---|---|
| `SCVGA.EXE` | VGA 256-color remaster |
| `SC.EXE` | Plays exactly like the original (four CGA colors) |
| `CWSDPMI.EXE` | 32-bit DOS runtime helper (needed by both) |

At startup the game asks "Are you using a color monitor? (Y or N)": answer Y for color, N for monochrome.
Sound is the PC speaker, as in the original; set `SCNOSND=1` to turn it off.

### Controls

| Key | Action |
|---|---|
| ENTER | Start a game (current difficulty) |
| 1-5 | Start at a chosen difficulty (1 = expert, 3 = normal, 5 = beginner) |
| Arrows | Move the ship |
| SPACE | Fire |
| SCROLL LOCK | Pause / resume |
| Q | Sound on / off |
| CTRL-C | End the game (from the menu: quit the program) |
| Ctrl+Q | Quit immediately |

Leave the menu alone for a while and the computer plays a demo game.

### Recommended specs

| | Minimum | Recommended |
|---|---|---|
| CPU | 386 (slightly slow) | 486 or better |
| Memory | 2MB | 4MB |
| Graphics | SC: CGA compatible / SCVGA: VGA | VGA |
| Sound | PC speaker | PC speaker |

In DOSBox, cycles=26800 (486 class) runs both editions at the original speed.

## VGA enhancements

- Space background: purple/blue nebulae + twinkling stars
- Materials and 3D shading for each of the 5 alien types, with glinting edges
- Color sets change per round as in the original; when your ship explodes, space is tinted that color
- Gold/silver player ship, fiery explosions, glowing missiles and bombs
- Chrome score digits, gold/silver menu text, a metal-plate title badge and chrome title lettering
- Choosing a monochrome monitor (N) draws everything in a single silver tone
- Sprite shapes and gameplay are exactly the original (not a single pixel changed, only new colors)

## Credits

Space Commanders © 1983 Columbia Data Products.
