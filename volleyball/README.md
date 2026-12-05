# Arcade Volleyball

**Arcade Volleyball** (1988, Rhett Anderson / COMPUTE!) is a beach volleyball game for one or two players where you hit
the ball with your head.  It comes in two editions: one that plays exactly like the original, and a newly
drawn 256-color VGA edition.

| Faithful original (VOLLEY.EXE) | VGA remaster (VOLLVGA.EXE) |
|---|---|
| ![CGA](doc/screen_cga.png) | ![VGA](doc/screen_vga.png) |

![VGA 2](doc/screen_vga2.png)

## Quick start

Put `VOLLEY.EXE`, `VOLLVGA.EXE`, `AV.DAT` and `CWSDPMI.EXE` together in one folder and run under DOS or DOSBox.
A VGA card is required (DOSBox default settings work).

```
VOLLEY        runs exactly like the original (4-color CGA)
VOLLVGA       256-color VGA remaster
```

## Menu

Select a line with `2`/`8` (or the down/up arrows) and press Enter.

| Item | |
|---|---|
| Play | Start a match |
| PL1 / PL2 | Left / right player: Keyboard, Joystick, Mouse or Computer |
| Sound On/Off | Sound effects on / off |
| Define Keys | Redefine the keyboard keys (press the six keys in turn) |
| Set Joystick | Center the joystick |
| Exit | Quit |

Joystick and mouse options appear only when the device is present.

## Controls

| | Left | Right | Jump |
|---|---|---|---|
| PL1 (left side) | `Z` | `C` | `X` |
| PL2 (right side) | keypad `1` | keypad `3` | keypad `2` |

Joystick: move left/right, button 1 jumps.  Mouse: move left/right, left button jumps.
`ESC` during a match returns to the menu.

## Rules

* Bounce the ball over the net with your head.  Hitting it while jumping hits it harder.
* A side loses the rally if the ball lands on its side, or if it touches the ball more than three times in a row.
* Only the serving side scores by winning a rally; otherwise the serve changes hands
  (the small circle next to the score marks the server).
* The first to 15 points wins, but you must lead by 2.
* In a human-vs-computer game, the human serves first.

## What changed in the VGA edition

* Sunset beach background: drifting clouds, a sea sparkling in the sunlight, waves that wash over the sand
  and recede, clouds lit by the sun as they pass in front of it
* Shaded 3D players (they blink now and then), a round volleyball, ground shadows
* A dark panel behind the menu and an orange selection bar, with "VGA REMASTER IN-HAK MIN" below the menu
* Sound is PC speaker effects only, as in the original.

Game rules, speed and computer skill are exactly the same as the original.  The decorations above exist only on screen.

## Credits

Arcade Volleyball by Rhett Anderson, © 1988 COMPUTE!
VGA remaster by In-Hak Min.
