# Street Sports Baseball — Faithful Edition + VGA 256-Color Remaster

Epyx's 1987/1988 IBM PC (CGA 4-color) release of **Street Sports Baseball**, in two editions: one that plays exactly
like the original, and a VGA 256-color remaster. The remaster keeps every pixel of the original screen shapes; only the colors are repainted.

![CGA original vs. 256-color remaster](compare_cga_vga.png)

Left is the original CGA, right is the 256-color remaster.

## Running

Put the whole release folder in DOS or DOSBox and run

```
BBVGA           256-color version (team selection -> game)
BBVGA BALL      skip team selection and play right away with the previous BALL.GAM
BASEBALL        version that behaves exactly like the original (CGA four colors)
```

* A VGA graphics card is required (DOSBox default settings are fine).
* Speed is locked to the original's 18.2 Hz timer.  It runs at the original speed even on a 486-class machine (DOSBox `cycles=26800`).
* The team selection music plays on the PC speaker (the original has no sound during the game either).
* Controls — team selection: left/right arrows + Enter.  Game: 1P `W A D X` + left Shift, 2P arrows + right Shift, `ESC` to quit the game, `Ctrl+Q` to exit immediately.

## 256-color remaster

Every screen is repainted in 256 colors while keeping the original shapes exactly.

* **Field 1 (vacant lot)** — textured grass, worn dirt base paths, shading on the dirt-mound pitcher's mound, a trash-can-lid home plate,
  grooved tire bases with shadows, bushes, signs, a bird bath, a stump
* **Field 2 (parking lot)** — grainy asphalt, white parking lines, chalked base paths, a manhole, weeds in the cracks
* **Players** — team uniform colors (they switch when offense and defense change), different skin and hair colors for each kid
  (blond, redhead, sunglasses, headband, team cap), wood-grain bats, white socks, sneakers, ground shadows
* **Scoreboard** — wooden fence and sky, lettering placed on the planks without a background
* **Team selection** — title logo against the night sky, a brick building with mortar lines and window reflections, gold-framed face photos, silver coins

## Credits

Original by Epyx (1987).  C port and 256-color remaster: IN-HAK MIN.
