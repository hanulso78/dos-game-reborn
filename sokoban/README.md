# SOKO-BAN (Spectrum HoloByte, 1988)

The 1988 IBM PC release of SOKO-BAN, in two editions: the original as it was, and an enhanced edition
with 256-color graphics and AdLib music. The text stays in the original English.

| Program | What |
|---|---|
| `SOKOBAN.EXE` | The original as-is (CGA / Tandy colors) |
| `SOKOVGA.EXE` | Same game with 256-color graphics and AdLib music |

![Original CGA and 256-color enhanced edition](shots/cga-vs-vga.png)

*Left is the original as-is (four CGA colors), right is the 256-color enhanced edition — the same screen in the same game.*

## Running

Both editions need `CWSDPMI.EXE` and the original data files (`INTRO1`, `LOBBY11`, `TAB*`, `ICON_DAT` …)
in the same folder. The release package has them ready:

```
SOKOVGA\SOKOVGA.EXE    256-color enhanced edition
SOKOBAN\SOKOBAN.EXE    original as-is
```

In DOSBox or DOS, go to the folder and type `SOKOVGA` (or `SOKOBAN`).
`SOKOVGA` answers the two startup questions (system type and input device) for you with CGA and keyboard;
to use a joystick, run `SOKOVGA /J`.

### Screens

| | |
|---|---|
| ![Lobby](shots/lobby.png) | ![Player select](shots/players.png) |
| ![Elevator](shots/elevator.png) | ![Editor](shots/editor.png) |

In the lobby you pick the EXIT / EDIT / PLAY elevator; inside the elevator, pressing a floor number
opens the level with that number. 1-50 are the original levels, 51-99 are levels made with the editor.

## How to play

- On the title screen press Enter, then press Enter in front of the PLAY elevator in the lobby.
- Type a player name and press Enter, then press Enter once more on an empty line to play alone.
- In the elevator, press a floor (level) number and then `A` (Accept). `C` clears, `L` returns to the lobby.
- The EDIT elevator in the lobby is the level editor (it makes levels 51-99). The EXIT door quits.

| Key | In a level |
|---|---|
| Arrow keys | Move / push a box |
| `U` | Undo one move |
| `F1` | Restart this level |
| `P` | Pause (view records, save the game) |
| `F2` | Sound on/off |
| `F3` | Clear this level's records |
| `Esc` | Leave the level |

## 256-color enhanced edition

* Every screen is repainted in 256 colors: title, lobby, player screens, elevator, levels, pause and editor.
* Levels show brick walls, stone floors, wooden barrels and a worker in a hard hat.
* Areas the original drew with dot patterns are shown as smooth, evenly colored surfaces.
* The elevator doors open and close smoothly, and the people walking in the lobby move smoothly.
* Three AdLib background music tracks: title, in a level, and level clear.

---

The original is Sokoban by Thinking Rabbit of Japan (1982), and this edition is the IBM PC release published
by Spectrum HoloByte in 1988. Rights to the original data files and executable belong to the original authors.
