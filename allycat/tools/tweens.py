# -*- coding: utf-8 -*-
"""In-between frame sprites for the enhanced build (mkspr256.py appends them after ALLEY256.SPR)

   When the original draws animation sprite B after A, this sprite is shown briefly on screen
   while moving from A to B (actor.c).  Not used by the game rules.

   (name, from-sprite offset, to-sprite offset, paint settings name (sprite name in spr256spec), lines)
   Lines: same characters as the original ('.' = value 0, '1'..'3').  Painting uses the same rules as the original sprites, so
       for overdrawn sprites (bulldog, bird) '.' is transparent, and for AND-drawn sprites (cat, mice)
       '.' is the body and '3' is transparent.
   With mirror=True a horizontally flipped version is made too (at the offsets of the sprites facing the other way).
"""

# ---- Bulldog running ----------------------------------------------------------
# The original has only two frames: 13E8 = front/hind legs stretched out, 1460 = all four legs gathered with
# the mouth open (facing left; 14D8, 1550 facing right are mirror images).
# The in-between frame is a pose with the legs passing straight under the body.
DOG_A_TO_B = [                      # head with mouth closed (13E8), legs gathering
    "...............33333............",
    ".............333333333..........",
    ".....3333...3333333333...33..33.",
    "...3333333.333333333333.3333..33",
    "...3333331133333333333333333...3",
    ".333..33331133333333333333333.33",
    "3333333331133333333333333333333.",
    "33333333331133333333333333333...",
    "..33.333311333333333333333333...",
    "3.3.333333113333.33333333.3333..",
    "3333333333.3333.3333333..3333...",
    ".33.33.33...333.333......3333...",
    "....33......333...........333...",
    "............333...........333...",
    "............33............33....",
]
DOG_B_TO_A = [                      # head with mouth open (1460), legs stretching
    "...............33333............",
    ".....3333....333333333..........",
    "....333311..3333333333...33.....",
    ".3333..3311333333333333.3333....",
    "3333333311333333333333333333....",
    "33333333311333333333333333333...",
    ".33.33.311333333333333333333333.",
    "..3..3..31133333333333333333.33.",
    "..3.....11333333333333.333333.33",
    "....3...311333.3333333.333333..3",
    "....33.33.3333.33333333.3333..33",
    "....3333....333..33333...333..3.",
    ".....33.....333..........333....",
    "............333..........333....",
    "............33...........33.....",
]

# ---- Clothesline mice running (AND sprite: '.' = body) -------------------------------
# The original has two frames, 1E50 (front legs forward) and 1E70 (hind legs kicked back) (facing right;
# 1E90, 1EB0 facing left are mirror images).  The in-between frame has both legs passing under the body.
MOUSE_MID = [
    "3333333333333333",
    "33.333...3...333",
    "3.33..........33",
    "3333..........33",
    "3.33........3333",
    "333...........33",
    "3333.3...3.33333",
    "33333.3333.33333",
]

# ---- Cheese-room mice (front view, stepping in place) ----------------------------------------
# The original has two frames, 3D20 and 3D50 (sunk down two lines).  The in-between frame is sunk one line.
MOUSE4_MID = [
    "3333333333333333",
    "3333333333333333",
    "3333...33...3333",
    "3333........3333",
    "333333....333333",
    "333..33..33..333",
    "3333........3333",
    "333333....333333",
    "333333....333333",
    "33333......33333",
    "3333..3333..3333",
    "3333333333333333",
]

# The bird (3EF0..3F22) already has a four-beat wing flap "up, middle, down, middle" in the original, so it has none.

TWEENS = [
    # (name, from, to, paint, lines, from and to of the flipped version)
    ('dog_ab', 0x13E8, 0x1460, 'dog', DOG_A_TO_B, (0x14D8, 0x1550)),
    ('dog_ba', 0x1460, 0x13E8, 'dog', DOG_B_TO_A, (0x1550, 0x14D8)),
    ('mouse_ab', 0x1E50, 0x1E70, 'line_mouse', MOUSE_MID, (0x1E90, 0x1EB0)),
    ('mouse_ba', 0x1E70, 0x1E50, 'line_mouse', MOUSE_MID, (0x1EB0, 0x1E90)),
    ('mouse4_ab', 0x3D20, 0x3D50, 'mouse4', MOUSE4_MID, None),
    ('mouse4_ba', 0x3D50, 0x3D20, 'mouse4', MOUSE4_MID, None),
]
