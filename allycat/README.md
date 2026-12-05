# Alley Cat — Faithful Edition and 256-Color Remaster

**ALLEY CAT** is the 1984 IBM PC game by Bill Williams (SynSoft). It comes in two editions: a faithful one
that plays exactly like the original, and a remaster with VGA 256 colors, AdLib music and smooth movement.

* **ALLEY.EXE** — the original, as is. Game rules, speed and PC speaker sound are the same as the 1984 release,
  and the CGA 4-color screen is shown unchanged on VGA.
* **ALLEYVGA.EXE** — the remaster. A 256-color screen with every graphic recolored, AdLib background music,
  and smooth movement. **Game rules and speed are the same as the original.**

| Left: original (CGA 4 colors) / Right: remaster (VGA 256 colors) |
|---|
| ![Alley](docs/cmp-alley.png) |
| ![Bookshelf room](docs/cmp-shelf.png) |
| ![Title](docs/cmp-title.png) |

Rooms in the remaster — the cheese mouse holes, the love room, inside the fishbowl, the birdcage

![Rooms](docs/rooms.png)

## Running

Copy a whole program folder and run it in DOS or DOSBox.

```
ALLEY/      ALLEY.EXE     CWSDPMI.EXE  README.TXT
ALLEYVGA/   ALLEYVGA.EXE  CWSDPMI.EXE  ALLEY256.SPR  SOUND.DAT  README.TXT
```

* `CWSDPMI.EXE` must be in the same folder.
* Requires a 386 or better, VGA and DOS. It does not run on a 286.
* Background music needs an AdLib or Sound Blaster (port 388h). DOSBox works with its default settings.
* The remaster runs at full speed on a 486-33 or faster (DOSBox `cycles=12000` or more). On a 386-40
  (about `cycles=6000`) it is a little slower.

**Controls**

| Key | |
|---|---|
| Arrows | Move |
| PgUp PgDn Home End | Diagonal |
| Alt | Jump / get out of a trash can, special actions such as in the birdcage |
| Esc | Pause | 
| Ctrl-S | Sound on/off |
| Ctrl-M | Menu | 
| Ctrl-R | Restart |
| Ctrl-Q, Ctrl-X | Quit (remaster) |
| Alt+1..7 | Go straight to that room (remaster) |

![Menu](docs/menu.png)

## What changed in the remaster

**Graphics**
* Every graphic repainted in 256 colors. The cat, bulldog, mice, bird, fish, windows, laundry,
  trash cans, bookshelf, cheese, fishbowl, hearts, and even the title lettering were all painted separately.
* A different color theme for each room, with colors shifting smoothly from the top of the screen to the bottom.
* On the title screen, on the clotheslines and inside the rooms, the cat has a thin outline so it stands out from the background.

**Movement** (game rules unchanged; only the presentation)
* The original moves things in jerky 4-pixel steps; the remaster moves them continuously, 1 pixel at a time,
  with extra in-between animation frames for the cat, bulldog and mice.
* The bulldog's uneven stop-and-go stride is smoothed into an even walk.
* When the clotheslines scroll, the line strip also slides smoothly.

**Controls**
* Key presses take effect immediately. The original could lag by up to about 0.2 s.
* Two arrow keys together give a diagonal jump, even if they are not pressed at exactly the same moment.
* Swimming in the fishbowl is about 2.5x faster and it is easier to change direction.
* `Ctrl-Q` or `Ctrl-X` quits at any time; `Alt+1`..`7` jumps straight into each room.

**Sound**
* AdLib background music: title, alley, rooms, fishbowl, love room, and level-end tunes.
* Sound effects stay on the PC speaker, as in the original.

## Copyright

The original ALLEY CAT is a 1984 game created by Bill Williams and published by IBM.
The 256-color graphics and music arrangements were newly made,
but the game's rules, graphic layout and data come from the original. The original copyright belongs to its rights holders.
This was made for personal study and preservation.

VGA REMASTER — In-Hak Min
