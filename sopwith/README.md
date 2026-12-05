# Sopwith 2 — original edition + VGA edition

**Sopwith 2** (David L. Clark / BMB Compuscience, 1989): fly a Sopwith Camel biplane over the
countryside, shoot down enemy planes and bomb the enemy targets. Two editions: one that plays
exactly like the original, and a VGA edition with 256-color graphics, smooth movement, Hangul text
and AdLib music.

![CGA original (left) and VGA edition (right)](docs/compare_cga_vga.png)

| Title screen | In flight |
|---|---|
| ![Title screen](docs/title_vga.png) | ![In flight](docs/play_vga.png) |

| Program | Edition |
|---|---|
| `SOPWITH.EXE` | Plays exactly like the original: same rules, speed, PC speaker sound and 4-color CGA screen |
| `SOPVGA.EXE` | VGA edition: the same game in 256 colors, with smooth 70 fps movement, Hangul title and menus and AdLib background music |

## Running

Run under DOS or DOSBox. Files needed in the same folder:

```
SOPWITH.EXE : CWSDPMI.EXE
SOPVGA.EXE  : CWSDPMI.EXE, HSMALL.FNT, ESMALL.FNT   (+ SOUND.DAT for background music)
```

Without an AdLib card or `SOUND.DAT`, `SOPVGA.EXE` plays only the PC speaker sounds, like the original.
In DOSBox, `cycles=4000` runs the game at the original speed.

## Controls

| Key | Action |
|---|---|
| ↑ / ↓ (or `,` / `/`) | Nose up / nose down |
| → / ← (or `X` / `Z`) | Faster / slower |
| `.` | Flip over |
| Space | Fire |
| `B` | Drop a bomb |
| `H` | Fly home |
| `S` | Sound on/off |
| Esc | Quit (Scroll Lock / Ctrl-Break also quit, as in the original) |

Land at your base to refuel and reload bullets and bombs. Destroy all 17 enemy (red) targets to win.
Hitting birds, oxen or pilots who bailed out costs points.

## Command line

| Option | Meaning |
|---|---|
| `-s` | Fly solo |
| `-c` | Play against the computer |
| `-k` / `-j` | Keyboard / joystick |
| `-i` | IBM keyboard |
| `-q` | Sound off |
| `-g N` | Difficulty (0..6) |
| `-e` | Show statistics |
| `-h file` | Record your keys to a file |
| `-v file` | Play back a recording |

Giving both a mode and an input (for example `SOPVGA -c -k -i`) skips the title and menu.

## What's new in the VGA edition

- Smooth 70 fps movement
- Sky gradient, sun, clouds and mountains that scroll with depth; grass and soil instead of a
  single ground line
- Recolored planes and targets: your side olive and khaki, the computer side Red Baron red and
  yellow
- Explosion flames
- A new instrument panel with score, fuel, bombs and bullets bars and a terrain map
- Hangul title and menus
- Four AdLib tunes: title, flight, victory and game over
- The game itself is the original: rules and timing are unchanged
