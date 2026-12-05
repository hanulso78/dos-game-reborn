# DIGGER — Reviving a 1983 DOS Game

**Digger** is a DOS game made in 1983 by Windmill Software in the USA. You dig tunnels collecting emeralds
and roll gold bags to crush monsters; it is one of the signature games of the 1980s IBM PC.

This edition is based on `DLOAD.EXE`, made in Russia in 1991, which contains the original Digger together with
**Digger's Loader 2.9b**, which lets you edit the levels yourself. It comes as a faithful edition and a new
edition with **256-color graphics and AdLib music**.

| Program | Which version |
| --- | --- |
| `DIGGER.EXE` | Faithful reproduction of the 1983 original. CGA 4-color screen, PC speaker sound |
| `DIGVGA.EXE` | The new edition. 256-color graphics, natural-looking dirt, AdLib background music |

Both versions have the same game rules, monster movement, scoring and speed as the original.
The loader screens for choosing and editing levels are also included unchanged.
Unlike the original, which ran faster the faster the computer was, both **always run at the same speed, no matter how fast the CPU is**.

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
2. Prepare the `DIGVGA` (color edition) or `DIGGER` (original) folder from the release package.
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

## Credits

- Digger: Windmill Software, 1983
- Digger's Loader 2.9b: Lavrentyev Mikel, Petrov Dmitry (Mikel soft), Moscow, 1991
- Port and 256-color remaster: In-Hak Min, 2026
