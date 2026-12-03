# DOS Game Reborn

Old DOS games, taken apart and put back together. Each original program was disassembled and
turned into C source that builds with djgpp, and on top of that faithful C version a remastered
edition was made with 256-color VGA graphics (most with AdLib music as well).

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

Each folder has its own README with screenshots, build steps and notes.

## What was changed

- **Original → C.** The original executable was disassembled and translated into C (by hand for
  some games, mechanically instruction by instruction for others). The C build keeps the game
  rules, speed, sound and screen of the original; host-side test tools compare it against an
  emulator run of the original.
- **Remaster.** A second build of the same game code redraws the screen in VGA 320x200 256 colors
  (the original 4-color pixels are recolored per object/material, or redrawn), and most games get
  AdLib (OPL2) music. Some add Korean text.
- **Timing.** Hardware timer and keyboard access were replaced so the games run at the right
  speed on modern machines and in DOSBox.

## Building

The games build with djgpp in the [dos-dev-system](https://github.com/hanulso78/dos-dev-system)
environment. Clone this repository into `dos-dev-system/work/dos-game-reborn`, then run
`build.bat` in a game folder where there is one, or `make -f <game>.mak` in a djgpp shell. The resulting programs
need `CWSDPMI.EXE`, which is included in each folder.
