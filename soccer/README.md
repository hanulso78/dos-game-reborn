# MicroProse Pro Soccer (1989) — disassembly → C → VGA 256 colors

The original IBM release (`SOCCER.COM` + the indoor/outdoor games `OPITCH.BIN` / `IPITCHC.BIN` + the EGA driver
`EGAIO.EXE`, all 8086 assembly) mechanically translated to C, plus an enhanced edition that puts 256-color graphics and
AdLib sound on the same game code.

| Output | What |
|---|---|
| `SOCCER.EXE` | Straight translation of the original. Shows the EGA 16-color screen in VGA mode 13h |
| `SOCVGA.EXE` | Same game code + 256-color graphics (`SOCVGA.DAT`) + AdLib music/sound effects (`SOUND.DAT`) |

Gameplay (rules, player movement, random numbers, scores) does not differ from the original by a single byte.
The build produces a ready-to-run release package.

| | |
|---|---|
| ![Menu](shots/menu.png) | ![Before the match](shots/pre.png) |
| ![Indoor match](shots/in.png) | ![Outdoor match](shots/out.png) |
| ![Goal](shots/goal.png) | ![Original EGA colors](shots/ega.png) |

## How it was translated

In the original, `SOCCER.COM` selects the indoor/outdoor game, loads the selected game (an EXEPACK-compressed MZ file),
then overlays the EGA driver and runs it.

1. **Unpacking** — `tools/unexepack.py` unpacks EXEPACK (`IN_UNP.EXE`, `OUT_UNP.EXE`),
   and a memory image with the driver loaded in place is built (`tools/image.py`).
2. **Scanning** — `tools/scan.py` follows the code from the entry points and collects basic blocks.
   Indirect jumps are filled in by collecting actual paths in the emulator (`tools/cover.py`), and tables/handlers
   found by hand are listed in `tools/roots_in.txt` and `tools/roots_out.txt`.
3. **Translation** — `tools/asm2c.py` translates each game into one big function (`soc_run_in` / `soc_run_out`).
   Returns and indirect jumps go through a `switch` keyed by address.
   Flags are computed only where they are used.
4. **Clock** — The original runs on a 120Hz PIT. The translated code advances one tick at a time in its wait loops
   (poll points), and under DOS it waits so that each tick takes a real 1/120 second.
5. **Comparison** — `tools/difftest.py` runs the emulator (original) and the translated C with the same key script and
   compares registers, memory CRC and EGA plane CRC at every poll. Both games match byte for byte.

## 256-color enhanced edition

What the original driver draws into the EGA planes is left untouched; a separate **shade layer** is recorded for every pixel.
Shades are assigned differently depending on 'what is being drawn right now' (known through hooks on the driver API).

| What is drawn | Shade |
|---|---|
| Pitch tiles | Whole-pitch coordinates → mowed stripes, grass texture, glowing lines (the map in `SOCVGA.DAT`) |
| Players/ball | Coordinates within the frame → rounded shading, separating uniform, skin and hair |
| Ball shadow | Darkens the grass beneath → the grass shows through |
| Text/bars/background | UI colors that differ per scene (menu/match) |

Screen color = EGA color (0..15) × 16 + shade. The palette is expanded from the EGA colors the ATC currently points to.
The graphics data is generated from the original sprites and tiles by `python tools/mkvga.py` (`SOCVGA.DAT`).

The outdoor match in the original uses horizontal fine scrolling (attribute register 13h) and a narrow display width
(CRTC 1 = 25h). The enhanced edition follows this, so the background moves smoothly along with the players, and the pitch
fills the screen width instead of the left/right edges the original kept hidden.

## Sound

The original runs a 4-channel sequencer on a single PC speaker. `python tools/mksound.py` runs that sequencer in the
emulator to capture the melodies of 16 tunes, converts them into AdLib (OPL2) arrangements and puts them in `SOUND.DAT`
(lead + power chords + bass + rhythm-mode drums). Sound effects the original did not have were also synthesized and added.

| Sound | When |
|---|---|
| "Thump" | When the ball leaves a foot (not when thrown in) |
| Crowd cheer + whistle | Goal |
| Referee whistle | Kickoff, end of quarter, corner/goal kick, indoor calls (out, 3-line violation, goalkeeper time) |

The cheer/whistle/hard-kick sounds are Sound Blaster digital audio (DMA); without one they are played on the AdLib.

## Speed

| DOSBox cycles (approx.) | Indoor | Outdoor |
|---|---|---|
| 40000 (486DX4-100) | 112 ticks/s | 110 ticks/s |
| 26800 (486DX2-66) | 96 ticks/s | 91 ticks/s |

The original speed is 120 ticks/s. EGA emulation is the heaviest part, so hot driver chunks such as sprites, tiles and
scrolling are handled in bulk in C in `socfast.c` (verified identical by emulator comparison).
The screen is composited only when the game flips pages — half-drawn screens are never composited, so it is fast and tear-free.

## Building

```
sh regen.sh           # regenerate soc_in.c / soc_out.c from the original
sh build_host.sh      # Windows test builds (hosttest.exe / hostvga.exe)
build.bat             # SOCCER.EXE   (djgpp)
build.bat vga         # SOCVGA.EXE
python tools/mkvga.py     # SOCVGA.DAT
python tools/mksound.py   # SOUND.DAT
```

djgpp and DOSBox are required (paths are set in `build.bat` and `tools/dosshot.py`).
Python uses `capstone`, `unicorn` and `pillow`.

```
python tools/difftest.py r1.txt 3000 v_in     # compare against the original
python tools/dosshot.py d_goal.txt out.png socvga.exe 1   # run in DOSBox and capture
```

(The key scripts such as `r1.txt` and `d_goal.txt` are not included in the repository.)

## Running

```
SOCVGA          256-color edition (choose 1) indoor  2) outdoor)
SOCVGA 1 / 2    go straight to indoor / outdoor
SOCCER          the original as-is
```

1P `W E R / S F / X C V` + `Space`, 2P numeric keypad `1..9` + `Enter`, `P` pause,
`Ctrl+Q` back to the first screen. Environment variables `SOCNOSND=1` (sound off), `SOCSPK=1` (PC speaker),
`SOCEGA=1` (EGA colors).

---

The original data files belong to MicroProse / Designer Software. What is here is a port made so that people who
own the original can run it on modern machines.
