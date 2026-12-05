# BONG BONG — Reviving a 1989 DOS Game

**BONG BONG** is a DOS game written in Turbo Pascal in 1989 by Lee T.K. of the Department of Computer Science,
Yonsei University. A raccoon climbs ladders and platforms, runs and jumps around collecting food, all on a
4-color CGA screen.

It comes in two editions: a faithful reproduction of the original, and a new Korean edition with
**smooth movement, 256-color graphics, Hangul (Korean) text, and AdLib music**.

| Program | Edition |
| --- | --- |
| `BONGBONG.EXE` | Faithful reproduction of the 1989 original. 4-color CGA graphics, English text, 10 stages, PC speaker sound |
| `BONGVGA.EXE` | New Korean edition. Smooth movement, 3D shading, 20 stages, high-score table, AdLib music |

Both editions run at the speed the original intended, even on modern computers (the original became
unplayably fast on fast machines). In both, the jar and falling-raccoon pictures, which the original showed
garbled, now display correctly.

## Screenshots

| Title screen (Korean edition) | In game (Korean edition) |
| --- | --- |
| ![Title screen](docs/title_vga.png) | ![Game screen](docs/play_vga.png) |

| Stage 4 (Korean edition) | New stage 18 (Korean edition) |
| --- | --- |
| ![Stage 4](docs/play_vga2.png) | ![Stage 18](docs/stage18_vga.png) |

| Title screen (1989 original) | In game (1989 original) |
| --- | --- |
| ![Original title screen](docs/title_orig.png) | ![Original game screen](docs/play_orig.png) |

## The game

Move the raccoon to eat all the **food** scattered around the stage to advance to the next stage.

- On each floor a **duck (enemy)** walks back and forth. Touching it kills you. To avoid it, leave that floor by ladder.
- The raccoon walks one cell at a time, or **jumps diagonally** two cells to cross holes.
- Falling through a hole in a platform or stepping on a **tack** kills you.
- Eating a **? jar** gives bonus points (500 / 1000).
- Stepping on certain cells creates a **moving platform**.
- Each stage must be cleared within the 100-second time limit. The remaining time becomes bonus points.

### Controls

| Key | Action |
| --- | --- |
| ← → ↑ ↓ | Walk, climb up/down ladders |
| Space | Jump |
| P | Pause; any key resumes (Korean edition) |
| S | Sound on/off (Korean edition) |
| D | On the title screen: the computer demonstrates clearing every stage from the first to the last; any key stops it (Korean edition) |
| Alt + ← → | Skip to the previous / next stage (Korean edition) |
| Esc | Quit |

In the Korean edition the raccoon walks only while a movement key is held and stops as soon as you let go.

## How to play

DOS programs do not run directly on modern computers (Windows), so use **DOSBox**, a free DOS emulator.

1. Install [DOSBox](https://www.dosbox.com/).
2. Prepare a folder with `BONGVGA.EXE` (Korean edition) or `BONGBONG.EXE` (original) and the files listed below.
3. Start DOSBox and type the following. (Replace `C:\games\BONGVGA` with the folder you used.)

   ```
   mount c C:\games\BONGVGA
   c:
   bongvga
   ```

   For the original, type `bongbong` on the last line.

Keep the files in the folder together; do not delete any. In particular, `CWSDPMI.EXE` is a helper program
required to run the game.

| File | Contents |
| --- | --- |
| `16X16.DAT` | 42 pictures (original 1989 file) |
| `16X16B.DAT` | 10 new foods used in stages 11–20 (Korean edition) |
| `B_ST.DAT` | Stage data. The first 10 stages are the originals unchanged; the last 10 are new |
| `SOUND.DAT` | Eight AdLib tunes (Korean edition) |
| `HSMALL.FNT` `ESMALL.FNT` | Hangul and English fonts (Korean edition) |
| `BONG.HI` | High-score table. Created by the game itself (Korean edition) |

Background music plays on an AdLib (OPL2) sound card. DOSBox emulates this card by default, so nothing
needs to be configured.

## What changed in the Korean edition

### Visuals

- The original moved in jerky 16-pixel cell steps. In the Korean edition the raccoon, ducks and platforms
  **glide one pixel at a time** without flicker. The time to cross a cell is the same as in the original,
  so the game speed is unchanged.
- **3D shading** was added to the original pictures (edges lightened and darkened, assuming light from the top left).
- Platforms get depth from color bands and **diagonal light streaks**; upper floors are painted bright and
  lower floors heavier.
- The raccoon moves its feet as it walks, **wags its tail, and blinks**. The ducks wriggle.
- Dust rises underfoot when jumping, scores float up when food is eaten, and items sparkle now and then.
- All on-screen text was changed to **Hangul**.

### Gameplay

- There are **20 stages**. Stages 11–20 were designed by studying the rules of the original 10 stages, and
  10 new food pictures were drawn (strawberry, orange, lemon, pear, peach, kiwi, lime, mangosteen, sapodilla,
  papaya). From stage 11 on, up to two ducks appear on one floor. The stages are designed so that from any
  position you can escape by ladder within two moves.
- Clearing all 20 stages shows a congratulations screen and the game ends (the original went back to
  stage 1 and looped forever).
- A five-entry **high-score table** is saved to `BONG.HI`. Type a three-letter name (letters, digits, space,
  `.` and `-`); Backspace erases, the left/right arrows move between letters, and Enter or Esc finishes.
- When all lives are used up, the game offers to **continue** for 10 seconds: `Y`, Space or Enter continues,
  `N` or Esc quits. The score is kept and play resumes from the stage where you died.
- If left alone on the title screen for 5 seconds, the computer plays one stage as a **demo**. Any key starts the game.

### Sound

Eight AdLib tunes are included. The title tune is the original's beep melody moved to AdLib without
changing a single note; the rest are newly composed.

| When | Tune |
| --- | --- |
| Title screen | The original beep melody on AdLib |
| In game | Background music |
| Stage cleared | Fanfare |
| Falling | A sliding "beeeep~" sound |
| Game over | A slowly descending minor-key melody |
| All stages cleared | A grand version of the title melody |
| High score | A relaxed, proud tune |
| Continue | An anxious melody over a ticking beat |

## Credits

- BONG BONG: Lee T.K., Department of Computer Science, Yonsei University, 1989
- C port and Korean edition: Hanulso (DOS Museum), 2026
