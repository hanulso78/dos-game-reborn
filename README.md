# DOS Game Reborn

Classic DOS games brought back to life. Every game comes in two editions: one that plays exactly
like the original, and a remastered edition with new 256-color VGA graphics (most with AdLib music
as well), running at the right speed on modern machines and in DOSBox.

## Games

| Folder | Game | Original |
|---|---|---|
| [allycat](allycat) | **Alley Cat** | Bill Williams / SynSoft, 1984 — IBM PC, CGA |
| [baseball](baseball) | **Street Sports Baseball** | Epyx, 1987/1988 — IBM PC, CGA |
| [bbabies](bbabies) | **Bouncing Babies** | Dave Baskin, 1984 — IBM PC, CGA (compiled BASIC) |
| [bongbong](bongbong) | **Bong Bong** | Lee T.K. (Yonsei University), 1989 — Turbo Pascal, CGA |
| [digger](digger) | **Digger** | Windmill Software, 1983 (1991 `DLOAD.EXE` release) — CGA |
| [hhmack](hhmack) | **Hard Hat Mack** | Electronic Arts, 1984 — IBM PC, CGA |
| [korea](korea) | **Korean Tetris** | PARK S.G., 1990 — Korean-made DOS game |
| [kv](kv) | **King's Valley** | APROMAN (POSTECH PPUC), 1989 — Turbo Pascal |
| [offload](offload) | **Off-Road** | Monte Variakojis / MONTSOFT, 1988 — IBM PC, CGA |
| [soccer](soccer) | **MicroProse Pro Soccer** | MicroProse, 1989 — IBM PC, CGA/EGA |
| [sokoban](sokoban) | **Soko-Ban** | Spectrum HoloByte, 1988 — IBM PC, CGA |
| [sopwith](sopwith) | **Sopwith 2** | BMB Compuscience (`SOPWITH2.EXE`) — IBM PC, CGA |
| [spacecom](spacecom) | **Space Commanders** | Columbia Data Products, 1983 — IBM PC, CGA |
| [tetris](tetris) | **Tetris** | Spectrum HoloByte, 1988 — IBM PC, CGA |
| [volleyball](volleyball) | **Arcade Volleyball** | Rhett Anderson / COMPUTE!, 1988 |

Each folder has its own README with screenshots, controls and notes.

## What's new in the remastered editions

- **256 colors.** The screen is redrawn in VGA 320x200 with 256 colors: the original 4-color
  pictures are recolored or redrawn, with new backgrounds and effects.
- **Music.** Most games get AdLib background music. Some add Korean text.
- **Same game.** Rules, timing and controls are those of the original.
- **Right speed.** The games run at their intended speed on fast PCs and in DOSBox.

## Building

The games build with djgpp in the [dos-dev-system](https://github.com/hanulso78/dos-dev-system)
environment. Clone this repository into `dos-dev-system/work/dos-game-reborn`, then run
`build.bat` in a game folder where there is one, or `make -f <game>.mak` in a djgpp shell. The resulting programs
need `CWSDPMI.EXE`, which is included in each folder.
