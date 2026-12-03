# DIGGER — Reviving a 1983 DOS Game

**Digger** is a DOS game made in 1983 by Windmill Software in the USA. You dig tunnels collecting emeralds
and roll gold bags to crush monsters; it is one of the signature games of the 1980s IBM PC.

This project disassembles `DLOAD.EXE`, made in Russia in 1991, and rewrites it in C.
That file contains the original Digger together with **Digger's Loader 2.9b**, which lets you edit the levels
yourself. Based on that code, a new edition with **256-color graphics and AdLib music** was
also made.

| Program | Which version |
| --- | --- |
| `DIGGER.EXE` | Faithful reproduction of the 1983 original. CGA 4-color screen, PC speaker sound |
| `DIGVGA.EXE` | The new edition. 256-color graphics, natural-looking dirt, AdLib background music |

Both versions have the same game rules, monster movement, scoring and speed as the original.
The loader screens for choosing and editing levels are also included unchanged.

## Screenshots

| In game (color edition) | Title screen (color edition) |
| --- | --- |
| ![Game screen](docs/play_vga.png) | ![Title screen](docs/title_vga.png) |

| Loader menu (color edition) | Level viewer/editor (color edition) |
| --- | --- |
| ![Loader menu](docs/loader_vga.png) | ![Editor](docs/editor_vga.png) |

| In game (1983 original) | The loader's authors (photo shown only on a VGA card) |
| --- | --- |
| ![Original game screen](docs/play_cga.png) | ![Authors' photo](docs/splash_vga.png) |

## About the game

You dig through the ground collecting **emeralds**. Touching one of the chasing monsters (Nobbins and Hobbins) kills you.

- Push a **gold bag** so it falls and it can crush monsters; if a fallen bag breaks open, you can collect the gold.
- Eating eight emeralds **in a row** gives bonus points.
- Sometimes a **cherry** appears. Eating it lets you chase and catch the monsters for a short time (bonus mode).
- You can shoot to stop monsters briefly.
- Eight levels come around in rotation, and each full cycle gets harder.

### Controls

| Key | Action |
| --- | --- |
| ← → ↑ ↓ | Move |
| F1 | Fire (start on the title screen) |
| Space | Pause |
| F5 | Choose one / two players |
| F7 | Background music on/off |
| F9 | Sound on/off |
| F2 F3 F4 | Slower / back to initial speed / faster |
| F10 | Return to the loader menu |
| Esc | Exit to DOS |

### What you can do in the loader

When you start the program, the **loader menu** appears first.

- Choose the speed (like a slow old computer / a bit faster).
- Pick one of 36 level sets (`.PIC` files) and play it.
- **View or edit** levels. You can place dirt, tunnels, emeralds and gold bags yourself to build your own levels.
- Edit the level set's name, the digger's name, the bonus score, and the high-score table.

## How to play

DOS programs don't run directly on modern (Windows) computers, so use **DOSBox**, a free DOS emulator.

1. Install [DOSBox](https://www.dosbox.com/).
2. Prepare the `DIGVGA` (color edition) or `DIGGER` (original) folder from the release package produced by the build.
3. Start DOSBox and type the following. (Replace `C:\games\DIGVGA` with where you put the folder.)

   ```
   mount c C:\games\DIGVGA
   c:
   digvga
   ```

   For the original, type `digger` on the last line.

Keep all files in the folder together; don't delete any. In particular, `CWSDPMI.EXE` is a helper program required to run
the game, the `*.PIC` files are level data, and `SOUND.DAT` is the background music.

Background music plays on an AdLib (OPL2) sound card. DOSBox emulates this card by default, so there is nothing
to configure. Without a sound card, the music plays through the PC speaker as in the original.

## What's different in the color edition

- Digger, monsters, gold bags, emeralds, cherries and bullets are **redrawn in 256 colors**.
- The dirt is new: different on each level, a **natural-looking dirt** that flows seamlessly across the whole screen
  (red clay, moss, sand, terracotta, sandstone …), mixed with pebbles and strata, with no visible seams.
- Dug tunnels get **shadows along their edges**.
- The title screen and lettering are redrawn.
- **The loader screens are 256-color too.** Text has drop shadows, the selected line glows red, and the borders are gold.
- On a VGA card, the **authors' photo screen** hidden inside the original loader appears
  (a photo taken in Moscow in 1991; since the loader had always been run on CGA, no one had seen this screen).
- The **background music** is newly arranged for AdLib. The melodies and tempo are the same as the original.

| When | Tune |
| --- | --- |
| In game | Hot Butter's "Popcorn" — synthesizer lead with echo, octave bass, drums |
| Bonus (after eating a cherry) | Rossini's "William Tell" Overture — brass and hoofbeat drums |
| On death | Chopin's Funeral March — organ |

Sound effects play through the PC speaker, as in the original.

## How it was made

### A faithful port

`DLOAD.EXE` is compressed with PKLITE, and the 1983 Digger program inside it is compressed once more.
After unpacking, the machine code was read line by line and rewritten as C. All game variables are kept at **the same addresses**
as in the original's memory, so even the original's habit of writing past the end of variables is reproduced.

To verify the port, a separate **emulator** was built that runs the original `DLOAD.EXE` unchanged;
both were fed the same keys and **all of memory and the screen were compared at every frame**. Across 12 scenarios (two-player games, level advance,
bonus, pause, high-score entry, etc.), more than 70,000 frames matched down to every byte.
The loader screens were checked the same way and matched to the pixel.

### Speed

The original ran faster the faster the computer was. This version measures time with the timer chip and so
**always runs at the same speed, no matter how fast the CPU is**.

### Swappable graphics and sound

Screen drawing and sound output were split off so that the same game code can use either the original or the color-edition back end.

```
          ┌────────────────────────────────┐
          │ game + loader (shared by both) │
          └───────────────┬────────────────┘
          ┌───────────────┴────────────────┐
   CGA 4 colors + speaker        256 colors + AdLib music
      = DIGGER.EXE                    = DIGVGA.EXE
```

The color edition follows exactly what the original draws on the CGA screen, reads its meaning (dirt, tunnel, text, graphics),
and builds a separate 256-color screen from it. As a result, not a single line of game-rule code was touched.

## For developers

### Building

Requires **djgpp**, a C compiler for DOS.

```
make -f digger.mak          # both versions
make -f digger.mak clean    # remove build output
```

Graphics and music data are generated by Python scripts (PIL and numpy required).

| Command | What it does |
| --- | --- |
| `python tools/vgaart.py` | Builds the 256-color graphics, dirt, lettering and title screen and generates `vgadata.c` |
| `python tools/mkmusic.py` | Arranges the background music and bundles it into a single `SOUND.DAT` |
| `python tools/mkgdata.py` | Generates `gdata.c` from the clean game image inside the loader |
| `python tools/mkldata.py` | Unpacks the loader's title picture and help text and generates `lddata.c` |
| `python tools/fontcap.py` | Captures the original BGI font glyph by glyph and generates `bgifont.c` |

### Source files

| File | What it does |
| --- | --- |
| `main.c` | Game flow, running one level |
| `gfx.c` `draw.c` | CGA screen drawing, sprites |
| `digger.c` `monster.c` `bags.c` `field.c` | Digger, monsters, gold bags, level |
| `scores.c` `sound.c` `input.c` | Scores, speaker sound and music, keyboard |
| `ld_main.c` `ld_pic.c` `ld_edit.c` `ld_attr.c` | Loader (menu, level files, editor, attributes) |
| `bgi.c` `bgifont.c` | BGI drawing functions and font used by the loader |
| `vga.c` `vga_ui.c` `mus.c` | Color edition: 256-color screen, loader screen repainting, AdLib music |
| `sys_dos.c` | DOS side (screen output, timer, keyboard, speed) |

### Comparison tests

Tools for comparing against the original are included (Python, unicorn and capstone required).

| Command | What it does |
| --- | --- |
| `sh tools/regress.sh` | Compares 12 scenarios against the original (emulator) frame by frame |
| `python tools/grun.py` | Runs the original `DLOAD.EXE` in the emulator and dumps the state at every frame |
| `python tools/lshots.py` | Captures the original loader screens after each key (for pixel comparison with the port) |
| `python tools/dosshot.py` | Runs the port in DOSBox and captures screenshots |

## Credits

- Digger: Windmill Software, 1983
- Digger's Loader 2.9b: Lavrentyev Mikel, Petrov Dmitry (Mikel soft), Moscow, 1991
- Port and 256-color remaster: In-Hak Min, 2026
