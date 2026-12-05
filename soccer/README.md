# MicroProse Pro Soccer (1989)

The IBM PC release of MicroProse Pro Soccer, with its indoor and outdoor games, in two editions: the original as it was,
and an enhanced edition with 256-color graphics and AdLib sound.

| Program | What |
|---|---|
| `SOCCER.EXE` | The original as-is, in its EGA 16 colors |
| `SOCVGA.EXE` | Same game with 256-color graphics and AdLib music and sound effects |

Gameplay (rules, player movement, scores) is exactly the same as the original in both editions.

| | |
|---|---|
| ![Menu](shots/menu.png) | ![Before the match](shots/pre.png) |
| ![Indoor match](shots/in.png) | ![Outdoor match](shots/out.png) |
| ![Goal](shots/goal.png) | ![Original EGA colors](shots/ega.png) |

## Running

Copy the release package as a whole into DOS or DOSBox and run it.

```
SOCVGA          256-color edition (choose 1) indoor  2) outdoor)
SOCVGA 1 / 2    go straight to indoor / outdoor
SOCCER          the original as-is
```

Environment variables for `SOCVGA`: `SOCNOSND=1` (sound off), `SOCSPK=1` (PC speaker sound), `SOCEGA=1` (original EGA colors).

### Speed

The original speed is 120 ticks/s. Measured in DOSBox:

| DOSBox cycles (approx.) | Indoor | Outdoor |
|---|---|---|
| 40000 (486DX4-100) | 112 ticks/s | 110 ticks/s |
| 26800 (486DX2-66) | 96 ticks/s | 91 ticks/s |

## Controls

| | |
|---|---|
| Player 1 | `W E R / S F / X C V` to move, `Space` to kick |
| Player 2 | numeric keypad `1..9` to move, `Enter` to kick |
| `P` | Pause |
| `Ctrl+Q` | Back to the first screen |

## 256-color enhanced edition

- The pitch has mowed stripes, grass texture and glowing lines.
- Players and the ball have rounded shading, with separate colors for uniform, skin and hair.
- The ball's shadow darkens the grass beneath it, so the grass shows through.
- Menus and matches each have their own interface colors.
- In the outdoor match, the background scrolls smoothly along with the players, and the pitch fills the whole screen
  width instead of the left and right edges the original kept hidden.
- The screen is always shown complete, without tearing or half-drawn frames.

## Sound

The original tunes are rearranged for AdLib (lead, power chords, bass and drums), 16 tunes in all.
New sound effects the original did not have were added:

| Sound | When |
|---|---|
| "Thump" | When the ball leaves a foot (not when thrown in) |
| Crowd cheer + whistle | Goal |
| Referee whistle | Kickoff, end of quarter, corner/goal kick, indoor calls (out, 3-line violation, goalkeeper time) |

The cheer, whistle and hard-kick sounds play as digital audio on a Sound Blaster; without one they are played on the AdLib.

---

The original game belongs to MicroProse / Designer Software. This edition was made so that people who
own the original can play it on modern machines.
