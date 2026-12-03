# -*- coding: utf-8 -*-
"""Sprite colors for ALLEY256.SPR (read by mkspr256.py)

   (name, [(offset, word count, line count), ...], settings)
     VALUE {value: color}       new color per value (missing values stay original CGA color = room theme)
     GRAD  {value: (top, bottom)}  top-to-bottom gradient
     VARY  {value: [color, ...]}   rotating per 4-pixel cell (books on the bookshelf)
     EDGE  {value: color}       top-edge pixels of that value
     ROWS  [(first line, last line, {value: color})]
     BG    {value, ...}         pixels of that value connected to the border are background (original colors as is)
     CLEAR True               outer BG pixels are not painted at all (the table etc. below shows through)
     INNER {value: color}       color of BG-value pixels enclosed inside
     INNER_ROWS (line, color)   enclosed pixels from that line down get this color instead of INNER (cat eyes)
     BYTES bytes per line (default word count x 2)
     OUTLINE (body value, color)  outer BG-side pixels touching the body (one-pixel outline)
     SMOOTH checkerboard dither to the midpoint color (default True)
"""

CAT_BODY = '#1e1a26'
# Cat: an all-black body + yellow eyes like the original (no outline, no edge highlight)
CAT = dict(VALUE={0: CAT_BODY}, BG={3}, INNER={3: '#f0d848'},
           INNER_ROWS=(5, CAT_BODY))                              # eyes are only the holes in the top 5 lines (head)
DOG_BODY = ('#c89858', '#8a6436')
DOG_COLLAR = '#d82020'


def seq(start, step, n, w, h):
    return [(start + step * i, w, h) for i in range(n)]


SPRITES = [
    # ---- cat (drawn with AND: 0 = body, 3 = see-through) ----
    ('cat_swim', [(0x06D0, 3, 12), (0x0718, 3, 13), (0x0766, 3, 10), (0x07A2, 3, 12), (0x07EA, 3, 13),
                  (0x0838, 3, 10), (0x0874, 3, 14), (0x08C8, 3, 13), (0x0916, 2, 14), (0x094E, 2, 13),
                  (0x0982, 2, 9)],
     CAT),
    ('cat_crouch', [(0x09DA, 3, 14)], CAT),
    ('cat_walk', [(0x0A2E, 3, 13), (0x0A7C, 3, 13), (0x0ACA, 3, 12), (0x0B12, 3, 12), (0x0B5A, 3, 10),
                  (0x0B96, 3, 10)] + seq(0x0BD2, 0x42, 12, 3, 11),
     CAT),
    ('cat_idle', seq(0x0EEA, 0x18, 6, 2, 6), dict(VALUE={0: CAT_BODY}, BG={3}, INNER={3: '#f0d848'},
                                                    INNER_ROWS=(5, CAT_BODY))),   # head/tail pieces are drawn over the body, so no outline
    ('drink_cat', seq(0x410C, 0x3C, 4, 3, 10), CAT),

    # ---- bulldog (transparent draw: 3 body, 1 eyes and collar) / dog carrying the cat (whole copy: 0 cat, 2 background) ----
    ('dog', seq(0x13E8, 0x78, 4, 4, 15),
     dict(GRAD={3: DOG_BODY}, VALUE={1: DOG_COLLAR}, EDGE={3: '#f0c890'})),
    ('dog_fight', seq(0x1280, 0x78, 3, 4, 15),              # dust cloud of the dog running with the cat in its mouth
     dict(GRAD={3: ('#d8ccb8', '#a89880')}, VALUE={0: '#4a4048', 1: DOG_COLLAR})),
    ('dog6', [(0x429C, 5, 13), (0x431E, 5, 13)], dict(GRAD={3: DOG_BODY}, VALUE={1: DOG_COLLAR, 0: '#2a1c10'})),
    ('dog6_eyes', [(0x4100, 5, 1)], dict(VALUE={3: '#c89858', 0: '#2a1c10', 1: '#f0f0e0'})),   # eyes opening and closing (drawn over the dog)
    ('milk_bowls', seq(0x421C, 0x20, 4, 2, 8),       # milk 1..4 (0 is erased with the floor)
     dict(BG={2}, VALUE={1: '#6080d0', 3: '#f8f4ec'}, INNER={2: '#34405c'})),
    ('portrait', [(0x1FA0, 2, 16)],
     dict(VALUE={1: '#c89838', 3: '#f0d0b0', 2: '#7a3a9a', 0: '#2a2030'})),
    ('portrait2', [(0x1FE0, 2, 16)],
     dict(VALUE={1: '#c89838', 3: '#f0d0b0', 2: '#b04020', 0: '#2a2030'})),

    # ---- alley ----
    ('window', [(0x2680, 5, 16)],
     dict(GRAD={1: ('#78c0f0', '#2a5a98')}, VALUE={3: '#e8f4ff', 0: '#2a1c14', 2: '#8a5a34'})),
    ('fence_stain', seq(0x2944, 0x0A, 3, 1, 5), dict(VALUE={2: '#34283a'})),
    ('trash_lid', [(0x2976, 5, 12)],
     dict(BG={1, 2}, VALUE={3: '#c8ccd4', 0: '#18181e'}, INNER={1: '#747c88', 2: '#4a505c'})),
    ('trash_body', [(0x29EE, 4, 8), (0x2A2E, 4, 11)],
     dict(BG={1, 2}, GRAD={3: ('#d0d4dc', '#8a909a')}, VALUE={0: '#18181e'},
          INNER={1: '#7a828e', 2: '#50566a'})),
    ('junk_fish', [(0x56E0, 3, 18)], dict(BG={2}, VALUE={3: '#dcd8cc', 0: '#282030', 1: '#6a8898'})),
    ('junk_bone', [(0x574C, 3, 8)], dict(BG={2}, VALUE={3: '#f0e8d8', 0: '#302820', 1: '#b0a898'})),
    ('junk_rat', [(0x577C, 2, 10)], dict(BG={2}, VALUE={1: '#7a6a5a', 3: '#b8a898', 0: '#201818'})),
    ('junk_spill', [(0x57A4, 2, 15)],
     dict(BG={2}, VALUE={1: '#6a9a40', 3: '#b0b8c0', 0: '#202020'}, INNER={2: '#8a6a3a'})),
    ('junk_can', [(0x57E0, 2, 12)], dict(BG={2}, VALUE={3: '#b8c0c8', 1: '#d05838', 0: '#202028'})),
    ('junk_boot', [(0x5810, 2, 15)], dict(BG={2}, VALUE={3: '#9a6a3a', 1: '#5a3a20', 0: '#1c1410'})),
    ('digits', seq(0x2720, 0x10, 10, 1, 8), dict(VALUE={0: '#f8f0c0'})),
    ('graffiti', seq(0x27C0, 0x10, 13, 1, 8), dict(VALUE={0: '#f050a0'})),
    ('skill_k', [(0x2890, 1, 8)], dict(VALUE={0: '#f050a0'})),        # difficulty K (H/T/A use graffiti letters)
    ('line_mouse', seq(0x1E30, 0x20, 5, 2, 8), dict(VALUE={0: '#a09088'}, EDGE={0: '#dcd0c4'})),
    ('mouse_points', seq(0x1DD0, 0x20, 3, 2, 8), dict(VALUE={3: '#fff4c0', 2: '#e02040'})),
    ('squeek', [(0x1D70, 6, 8)], dict(VALUE={2: '#ffd020', 3: '#a04010'})),
    ('bonk', [(0x1679, 5, 18)], dict(VALUE={2: '#ff5010', 3: '#ffe050'})),
    ('thrown_bottle', [(0x172D, 2, 12)], dict(VALUE={3: '#50b060', 1: '#e8e0c0', 2: '#206030'})),
    ('thrown_phone', [(0x175D, 2, 9)], dict(VALUE={1: '#d83030', 3: '#f0f0f0'})),
    ('thrown_stick', [(0x1781, 2, 6)], dict(VALUE={1: '#a06830', 3: '#d09050'})),
    ('thrown_boot', [(0x1799, 2, 12)], dict(VALUE={1: '#8a5428', 3: '#c09060'})),
    ('popper', [(0x1CF0, 2, 13)], dict(VALUE={2: '#e08830', 3: '#fff0d8', 1: '#50d050'})),
    ('sock', [(0x0440, 1, 8)], dict(BG={2}, VALUE={3: '#e84848', 1: '#f8f0f0'})),
    ('sock2', [(0x0450, 1, 8)], dict(BG={2}, VALUE={3: '#4890e0', 1: '#f8f0f0'})),
    ('pants', [(0x0460, 2, 8)], dict(BG={2}, VALUE={3: '#f090c0', 1: '#f8f0f0'})),
    ('sock3', [(0x0480, 1, 8)], dict(BG={2}, VALUE={3: '#e8c840', 1: '#f8f0f0'})),
    ('shirt', [(0x0490, 2, 16)], dict(BG={2}, VALUE={3: '#f0f0e8', 0: '#4060a0'}, INNER={2: '#c0c8e0'})),

    # ---- rooms in common: broom, footprints ----
    ('broom', seq(0x2EA0, 0x78, 7, 2, 30),
     dict(ROWS=[(0, 17, {3: '#9a6a34'}), (18, 29, {3: '#e8c858'})])),
    ('footprints', seq(0x32C2, 0x0A, 3, 1, 5), dict(VALUE={0: '#3a2410'})),   # mud footprints 1..3 (32B8 = none, floor as is)

    # ---- fishbowl (water is 1) ----
    ('bowl', seq(0x3530, 0x28, 4, 2, 10),                # fishbowl on the table: the 2s at the edge are where the wall shows through
     dict(BG={1, 2}, CLEAR=True, VALUE={3: '#e8f8ff', 0: '#f08020'},     # the table/wall shows through outside the glass rim
          INNER={1: '#90d0f0', 2: '#90d0f0'})),                           # inside the rim = water, black pixels = goldfish
    ('fish', seq(0x3300, 0x0C, 4, 1, 6), dict(VALUE={2: '#ff8818', 3: '#ffe080', 0: '#302010'})),
    ('eel', seq(0x3330, 0x08, 4, 2, 2), dict(VALUE={3: '#d0ff60', 2: '#60c040', 0: '#58c040'})),
    ('zap', [(0x3350, 5, 18)], dict(VALUE={0: '#ffe820', 3: '#ff8030'})),
    ('waves', seq(0x2020, 0x08, 4, 1, 4), dict(VALUE={3: '#d0f0ff'})),

    # ---- bookshelf and spider ----
    ('books', seq(0x3730, 0x10, 7, 1, 8),
     dict(VALUE={1: '#8a5a2a', 2: '#5a3418', 0: '#24160a'},
          VARY={3: ['#c83838', '#3858b0', '#e8d8a0', '#48904a', '#d8a030', '#804898']})),
    ('spider', [(0x38BC, 3, 14), (0x3910, 3, 14)],
     dict(VALUE={1: '#503858', 2: '#301828', 3: '#e02020'})),
    ('shelf_plants', [(0x25E4, 2, 16)], dict(BYTES=4, VALUE={0: '#b05a30', 1: '#3c9a48', 3: '#f07898'})),
    ('byte', [(0x37C0, 6, 21)], dict(VALUE={2: '#e82040', 3: '#ffe0e0'})),

    # ---- cheese ----
    ('mouse4', seq(0x3D20, 0x30, 4, 2, 12), dict(VALUE={0: '#a09088'}, EDGE={0: '#dcd0c4'})),

    # ---- birdcage ----
    ('cage', [(0x3FBE, 3, 16)], dict(VALUE={0: '#c89830'}, EDGE={0: '#fff080'})),
    ('broken_cage', [(0x3F36, 4, 17)], dict(VALUE={0: '#a88028'})),
    ('bird', seq(0x3EF0, 0x0A, 6, 1, 5), dict(VALUE={3: '#ffe020', 1: '#ff9010', 2: '#ff9010'})),

    # ---- love room (background is 1) ----
    ('gift', [(0x2AF0, 3, 15)], dict(VALUE={2: '#f0c040', 3: '#e02838', 0: '#401018'})),
    ('suitors', [(0x4500, 3, 12)] + seq(0x45E0, 0x48, 16, 3, 12),
     dict(GRAD={3: ('#d8d0c8', '#8a7a6a')}, EDGE={3: '#f8f0e8'})),
    ('arrows', seq(0x6F30, 0x20, 12, 2, 8), dict(VALUE={2: '#f0c040', 3: '#ff4060', 1: '#f0c040'})),
    ('floor_tiles', [(0x2DE0, 2, 8)], dict(VALUE={2: '#f03060', 3: '#ffa0b0'})),
    ('broken_tile', [(0x2E00, 2, 8)], dict(VALUE={0: '#4a1830'})),          # stepped-on cell: broken heart
    ('cupids', [(0x2C60, 4, 24), (0x2D20, 4, 24)],
     dict(BYTES=8, VALUE={2: '#ffc8a8', 3: '#f8f0ff', 0: '#402030'})),

    # ---- level end ----
    ('hearts', [(0x4AEA, 2, 8), (0x4B0A, 4, 16), (0x4B8A, 7, 32)],
     dict(GRAD={2: ('#ff6090', '#c01040')}, VALUE={3: '#ffd0e0'})),
    ('kissing_cats', [(0x4A82, 4, 13)], dict(VALUE={0: CAT_BODY, 3: '#e8e0d8'})),
    ('dance_cat', [(0x4DE0, 4, 35), (0x4EF8, 4, 35)],
     dict(VALUE={3: '#d8d0c8', 2: '#f06090', 1: '#ff3050'})),
    ('owner', [(0x5B20, 4, 68), (0x5D40, 4, 68)],           # the lady owner calling "HERE KITTY" when the cat is chased out
     dict(ROWS=[(0, 5, {3: '#f0c8a8', 2: '#f080b0', 1: '#40a8e0'}),       # hair rollers
                (6, 24, {3: '#f0c8a8', 2: '#9a4a28', 1: '#40a8e0'}),      # face, hair, glasses
                (25, 55, {3: '#a8cce8', 2: '#4a70b0', 1: '#40a8e0'}),     # striped robe
                (56, 67, {3: '#f0c8a8', 2: '#4a70b0', 1: '#40a8e0'})])),  # legs
    ('here_kitty', [(0x5F68, 4, 16), (0x5FE8, 6, 21)], dict(GRAD={1: ('#fff060', '#f09020')})),
    ('sleepy', [(0x6E10, 3, 12), (0x6E58, 6, 17)],
     dict(VALUE={3: '#c8c0b8', 2: '#50c050', 1: '#e8f0ff'})),
    ('bonus_cat', [(0x35E0, 2, 15)], dict(VALUE={3: '#f0e0c8'})),          # the back stays black
    ('failed', [(0x185B, 8, 12)] + seq(0x191B, 0xC0, 4, 8, 12), dict(GRAD={3: ('#fff080', '#f08020')})),

    # ---- title (background 2) ----
    ('ibm_presents', [(0x6152, 11, 29)], dict(VALUE={0: '#2850c8', 1: '#a0c0ff'})),
    ('logo', [(0x63D0, 14, 22)], dict(GRAD={3: ('#fff0a0', '#e09020')}, VALUE={0: '#3a1800'})),
    ('byline', [(0x6638, 3, 12), (0x6680, 14, 8)], dict(VALUE={0: '#f0d8f0'})),
    ('copyright', [(0x6760, 12, 11), (0x6868, 4, 8), (0x68A8, 10, 12), (0x6998, 10, 12)],
     dict(VALUE={0: '#f0e8d0'})),
]
