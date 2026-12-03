# BONG BONG — Reviving a 1989 DOS Game

**BONG BONG** is a DOS game written in Turbo Pascal in 1989 by Lee T.K. of the Department of Computer Science,
Yonsei University. A raccoon climbs ladders and platforms, runs and jumps around collecting food, all on a
4-color CGA screen.

This project disassembles the original `BONGBONG.EXE` and rewrites it in C. On top of that code, a new
edition was also made with **smooth movement, 256-color graphics, Hangul (Korean) text, and AdLib music**.

| Program | Edition |
| --- | --- |
| `BONGBONG.EXE` | Faithful reproduction of the 1989 original. 4-color CGA graphics, English text, 10 stages, PC speaker sound |
| `BONGVGA.EXE` | New Korean edition. Smooth movement, 3D shading, 20 stages, high-score table, AdLib music |

Both editions run at the speed the original intended, even on modern computers.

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
| P | Pause (Korean edition) |
| S | Sound on/off (Korean edition) |
| D | On the title screen: the computer demonstrates clearing every stage from the first to the last (Korean edition) |
| Alt + ← → | Skip to the previous / next stage (Korean edition) |
| Esc | Quit |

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
  **glide one pixel at a time**, and drawing is double-buffered so nothing flickers. The time to cross a cell
  is the same as in the original, so the game speed is unchanged.
- **3D shading** was added to the original pictures (edges lightened and darkened, assuming light from the top left).
- Platforms get depth from color bands and **diagonal light streaks**; upper floors are painted bright and
  lower floors heavier.
- The raccoon moves its feet as it walks, **wags its tail, and blinks**. The ducks wriggle.
- Dust rises underfoot when jumping, scores float up when food is eaten, and items sparkle now and then.
- All on-screen text was changed to **Hangul**.

### Gameplay

- There are **20 stages**. Stages 11–20 were designed by studying the rules of the original 10 stages, and
  10 new food pictures were drawn (strawberry, orange, lemon, pear, peach, kiwi, lime, mangosteen, sapodilla,
  papaya). From stage 11 on, up to two ducks appear on one floor. The stages were designed, and machine-checked,
  so that from any position you can escape by ladder within two moves.
- Clearing all 20 stages shows a congratulations screen and the game ends (the original went back to
  stage 1 and looped forever).
- A five-entry **high-score table** is saved to `BONG.HI`. Names are three letters typed on the keyboard.
- When all lives are used up, the game offers to **continue** for 10 seconds. The score is kept and play
  resumes from the stage where you died.
- If left alone on the title screen, the computer plays one stage as a **demo**.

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

## How it was made

### Porting the original as is

The original is a 16-bit DOS program written in Borland **Turbo Pascal** (its strings are length-prefixed
Pascal strings, and it calls the Graph/Crt/System units). Of the executable, the game code is 9,609 bytes and
the rest is runtime. This game code was read line by line and moved to C, and all 33 functions were given
names that describe what they do. Each function and variable keeps its original location (offset) in a
comment so it can be compared with the original.

One bug was fixed relative to the original. The separator lines between pictures in `16X16.DAT` change form
toward the end of the file, so from the 23rd picture on the original read everything one line off, and the
jar and falling-raccoon pictures were corrupted.

### Replacing Turbo Pascal

djgpp runs in 32-bit protected mode, so it cannot call the 16-bit BGI driver (`CGA.BGI`) the original used.
Instead, the Turbo Pascal functions the original called (Graph / Crt / Dos / System) were reimplemented in
`tp.c` with the same names and meanings. Drawing is done in VGA 320×200 but uses only the 4 CGA colors, so it
looks exactly like the original.

### Speed

The original became unplayably fast on fast computers for two reasons.

1. Turbo Pascal's `Delay` waits by spinning an empty loop, so the faster the computer, the shorter the wait.
2. The game loop runs at full speed with no limit.

This version measures time with the timer chip so that `Delay` always waits the exact time, and limits the
game loop to 70 iterations per second. This is the only line changed in the original game code.

## For developers

### Build

Requires **djgpp**, the C compiler for DOS.

```
make -f bongbong.mak            # both editions
make -f bongbong.mak vga        # bongbong.exe (original)
make -f bongbong.mak hangul     # bongvga.exe  (Korean edition)
make -f bongbong.mak clean      # remove build output
```

### Source files

| File | Purpose |
| --- | --- |
| `bongbong.c` | C source ported from the original |
| `bongbong_smooth.c` | Korean edition. Same game rules, with drawing, stages, sound, demo etc. added |
| `tp.c` `tp.h` | Layer replacing Turbo Pascal Graph/Crt/Dos/System, AdLib VGM playback |
| `listing.asm` | Commented assembly of the original (for comparison) |
| `README_DECOMP.txt` | Work log detailing the disassembly and every fix |

### Tools

Data files are generated by Python scripts (PIL required).

| Command | Purpose |
| --- | --- |
| `python tools/mkstage.py` | Generates stages 11–20 of `B_ST.DAT` |
| `python tools/verify.py` | Checks that every food can be reached |
| `python tools/safety.py` | Separately checks that there is a way to avoid the ducks |
| `python tools/newfruit.py` | Builds `16X16B.DAT` from the 10 new food pictures |
| `python tools/mkvgm_*.py` | Renders each AdLib tune to `BB0n.VGM` |
| `python tools/mksnd.py` | Bundles the `BB0n.VGM` files into a single `SOUND.DAT` |
| `python tools/dosshot.py script folder` | Runs DOSBox without a window, feeds keys per the script, and takes screenshots |

`dosshot.py` passes the script file through the `BBTEST` environment variable. Without a script, the game
runs normally.

```
2500 shot title      # at 2.5 s, capture to TITLE.BMP
3000 key D           # at 3 s, the D key
6500 key 0x14D       # extended key (0x100 + scan code, 0x14D = →)
33000 quit
```

## Credits

- BONG BONG: Lee T.K., Department of Computer Science, Yonsei University, 1989
- C port and Korean edition: Hanulso (DOS Museum), 2026
