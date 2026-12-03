# ============================================================================
#  KOREA  -  djgpp build
# ----------------------------------------------------------------------------
#  In a window opened with ..\..\..\djgpp.bat, go to this folder and run
#
#      make -f korea.mak            builds both
#      make -f korea.mak mono       KOREA.EXE     original as-is (mono, PC speaker)
#      make -f korea.mak vga        KOREAVGA.EXE  256-color sprites + AdLib music
#      make -f korea.mak clean
#
#  (renaming korea.mak to makefile lets plain make work too)
#
#  ---------------------------------------------------------------------------
#  KOREA.EXE    - the 1990 original (KOREA.EXE, Turbo C 2.0) disassembled and moved to C.
#       Game rules, stages, sound and speed (BIOS clock 18.2Hz) are the same as the original;
#       only the screen is drawn in VGA 640x480 (mode 12h).  The original drew on Hercules
#       (640x400 mono) or CGA; this draws exactly like the original into a buffer shaped like
#       Hercules video memory, then copies it to the middle of VGA, so it looks the same as the Hercules version.
#       Files needed : CWSDPMI.EXE, KOREA.PTN (font), KOREA.STG (100 stages)
#
#  KOREAVGA.EXE - the same game in 256 colors.
#       - VESA 640x400 256 colors (else 640x480, else 320x200)
#       - the 256 mono glyphs are drawn with the colored sprites KOREA256.SPR
#         (made from KOREA.PTN by tools/mkspr256.py)
#       - background music played as AdLib (OPL2) VGM (F1 toggles it)
#           menu - Arirang,  game - Korobeiniki+Arirang,
#           stage clear, game over, bonus count sound effects - five VGMs bundled in SOUND.DAT
#         (made by tools/mkmusic.py)
#       Files needed : CWSDPMI.EXE, KOREA256.SPR, KOREA.STG, SOUND.DAT
#
#  Sources (original source file in parentheses)
#       korea.h    shared declarations, original name table
#       korea.c    main, globals                (KOREA.C)
#       data.c     data segment initial values  (DGROUP)
#                  compiled separately with -DKOREAVGA for the 256-color version (author credit)
#       menu.c     title menu                   (KOR-TIT.C)
#       editor.c   stage editor                 (KOR-STG.C)
#       text.c     text output/window scroll    (KOR-GRP.C)
#       game.c     game state handling          (KOR-INT.C)
#       system.c   file/keyboard/clock/sound    (first part of KOR-SUB.C)
#       board.c    board/scoreboard/items       (rest of KOR-SUB.C)
#     KOREA.EXE only
#       vidmono.c  screen - Hercules emulation  (KOR-GRP.C)
#       music.c    background music - PC speaker (KOR-BGM.C)
#     KOREAVGA.EXE only
#       vid256.c   screen - VESA 256-color sprites
#       musvgm.c   background music - AdLib VGM
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -Wall

COMMON  = korea.o menu.o editor.o text.o game.o system.o board.o
MONO    = $(COMMON) data.o vidmono.o music.o
VGA     = $(COMMON) datavga.o vid256.o musvgm.o

all: korea.exe koreavga.exe

mono: korea.exe
vga:  koreavga.exe

korea.exe: $(MONO)
	$(CC) $(CFLAGS) -o korea.exe $(MONO)
	strip korea.exe

koreavga.exe: $(VGA)
	$(CC) $(CFLAGS) -o koreavga.exe $(VGA)
	strip koreavga.exe

korea.o:   korea.c   korea.h
data.o:    data.c    korea.h
menu.o:    menu.c    korea.h
editor.o:  editor.c  korea.h
text.o:    text.c    korea.h
game.o:    game.c    korea.h
system.o:  system.c  korea.h
board.o:   board.c   korea.h
vidmono.o: vidmono.c korea.h
music.o:   music.c   korea.h
vid256.o:  vid256.c  korea.h
musvgm.o:  musvgm.c  korea.h

# The 256-color version differs only in the author credit (KOREAVGA in data.c)
datavga.o: data.c    korea.h
	$(CC) $(CFLAGS) -DKOREAVGA -c data.c -o datavga.o

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(COMMON) data.o datavga.o vidmono.o music.o vid256.o musvgm.o korea.exe koreavga.exe

.PHONY: all mono vga clean
