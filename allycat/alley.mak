# ============================================================================
#  ALLEY CAT  -  djgpp build
# ----------------------------------------------------------------------------
#  In a window opened with ..\..\..\djgpp.bat, come to this folder and run
#
#      make -f alley.mak           builds both
#      make -f alley.mak orig      ALLEY.EXE     original as is (moved to VGA)
#      make -f alley.mak vga       ALLEYVGA.EXE  enhanced build
#      make -f alley.mak clean
#
#  ---------------------------------------------------------------------------
#  ALLEY.EXE    - The 1984 original (ALLYCAT.EXE, IBM PC, assembly) disassembled and
#       moved to C.  Game rules, speed (BIOS clock and vertical retrace) and PC speaker sound
#       are as in the original, and the screen the original drew in CGA 320x200 4 colors is shown
#       identically on VGA 320x200 (mode 13h).
#       Files needed : CWSDPMI.EXE
#
#  ALLEYVGA.EXE - Enhanced build.  The same sources compiled separately with -DCATVGA; only the
#       screen and background music change (game rules and speed are the same as ALLEY.EXE).
#       - 256 colors: every sprite newly colored (ALLEY256.SPR, made by tools/mkspr256.py)
#       - Background music: AdLib (OPL2) VGMs bundled in SOUND.DAT (tools/mkmusic.py)
#         Sound effects use the PC speaker as in the original
#       Files needed : CWSDPMI.EXE, ALLEY256.SPR, SOUND.DAT
#
#  Sources (in parentheses: location in the original code segment)
#       allycat.h  shared declarations, data segment labels
#       data.c     data segment initial values        - made by tools/mkdata.py
#       main.c     main, room selection, hotkeys, input (0000..049F, 1200..13E7)
#       cat.c      the cat                            (0700..11F6, 15D0..1798)
#       clothes.c  clotheslines                       (04A0..06FF, 17AD, 2A80)
#       alley.c    windows/thrown objects, trash critter, mice (1830..1BE2, 2210..2688)
#       dog.c      bulldog                            (1E40..220A)
#       screen.c   screen changes, room palettes, fail picture (1BF0..1E3D)
#       score.c    score, bonus                       (2690..2788, 38B0..3B20)
#       draw.c     drawing the alley and rooms        (2790..2CA5, 5400)
#       broom.c    broom and footprints               (3150..349B)
#       fishbowl.c rooms 1, 2 fishbowl                (34A0..38A3)
#       spider.c   room 3 bookshelf and spider        (3B30..3E88)
#       cheese.c   room 4 cheese mouse holes          (3E90..433F)
#       birdcage.c room 5 birdcage                    (4340..47A5)
#       dogs.c     room 6 sleeping dogs               (47B0..4BF7)
#       love.c     room 7 love room                   (2E60..314E, 4C10..5051, 6100..62EA)
#       win.c      end-of-level scenes                (5060..52CC, 5313, 5BE0, 6040)
#       sound.c    PC speaker sound and music         (53B0, 5450..5BD0)
#       title.c    title, menu, pause                 (5CB0..6033)
#       gfx.c      drawing basics, random, collision  (2B24..2E50)
#       bios.c     int 10h emulation (text, palette)
#       sys_dos.c  DOS: keyboard interrupt, clock, ports
#     ALLEY.EXE only
#       vidcga.c   CGA 4 colors -> VGA
#     ALLEYVGA.EXE only
#       vid256.c   256-color screen
#       col256.c   256-color painting (ALLEY256.SPR, per-room color themes)
#       actor.c    smooth cat and bulldog (1-pixel positions, in-between frames)
#       musvgm.c   background music - AdLib VGM
#  Tools (Python, tools/)
#       mklist.py    disassembly listing -> listing.asm
#       mkdata.py    data segment -> data.c
#       emu.py       reference emulator running the original under unicorn
#       hosttest.c   runs the C version on the PC and compares it with the original event by event (build_host.sh)
#       difftest.py  comparison test (emu.py + hosttest.exe)
#       scenario.py, mkscript.py  build inputs for comparison tests
#       mkspr256.py  256-color sprites -> ALLEY256.SPR
#       mkmusic.py   AdLib songs -> SOUND.DAT
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -Wall -fno-strict-aliasing

GAME    = main.c cat.c clothes.c alley.c dog.c screen.c score.c draw.c broom.c \
          fishbowl.c spider.c cheese.c birdcage.c dogs.c love.c win.c sound.c \
          title.c gfx.c bios.c data.c sys_dos.c
ORIG    = $(GAME:.c=.o) vidcga.o
VGA     = $(GAME:.c=.vo) vid256.vo col256.vo actor.vo musvgm.vo

all: alley.exe alleyvga.exe

orig: alley.exe
vga:  alleyvga.exe

alley.exe: $(ORIG)
	$(CC) $(CFLAGS) -o alley.exe $(ORIG)
	strip alley.exe

alleyvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o alleyvga.exe $(VGA)
	strip alleyvga.exe

%.o: %.c allycat.h platform.h
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c allycat.h platform.h col256.h
	$(CC) $(CFLAGS) -DCATVGA -c $< -o $@

# Test build: feeds keys from ALLEYTST.TXT and saves the screen as BMP (CAT_TEST in sys_dos.c)
test: alleytst.exe alleyvt.exe

alleytst.exe: $(GAME) vidcga.c allycat.h platform.h
	$(CC) $(CFLAGS) -DCAT_TEST -o alleytst.exe $(GAME) vidcga.c

alleyvt.exe: $(GAME) vid256.c col256.c actor.c musvgm.c allycat.h platform.h col256.h
	$(CC) $(CFLAGS) -DCAT_TEST -DCATVGA -o alleyvt.exe $(GAME) vid256.c col256.c actor.c musvgm.c

clean:
	rm -f *.o *.vo alley.exe alleyvga.exe alleytst.exe alleyvt.exe

.PHONY: all orig vga test clean
