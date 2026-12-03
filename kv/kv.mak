# ============================================================================
#  KING'S VALLEY  -  djgpp build
# ----------------------------------------------------------------------------
#  In a djgpp window (dos-dev-system\djgpp.bat), go to this folder and run
#
#      make -f kv.mak             builds both
#      make -f kv.mak orig        KV.EXE     faithful to the original (moved to VGA)
#      make -f kv.mak vga         KVVGA.EXE  enhanced version
#      make -f kv.mak test        KVTEST.EXE, KVTESTV.EXE automated test builds (below)
#      make -f kv.mak clean
#
#  ---------------------------------------------------------------------------
#  KV.EXE    - the 1989 original (B.EXE, Turbo Pascal, PKLITE-compressed) disassembled and
#       translated to C.  Game rules, stages, sound and speed are the same as the original; the screen the
#       original drew in CGA 640x200 monochrome is shown in the middle of VGA 640x480 (mode 12h)
#       with every line doubled.
#       Required files : CWSDPMI.EXE, KINGS-V.IFM (title picture), KINGS-V.DAT (stages)
#
#  KVVGA.EXE - enhanced version.  The same source compiled separately with -DKVVGA; only screen/music change
#       (game rules and speed are the same as KV.EXE).
#       - 256 colors: VESA 640x400 (else centered in 640x480, else 320x200).
#         All the original monochrome sprites are colored and the vertical resolution is doubled.
#         The 7 wall patterns also differ in color (sandstone, lapis lazuli, jade, granite, amethyst, gold, obsidian).
#         Color images are in KV256.SPR (made from the original by tools/mkspr256.py)
#       - Background music: AdLib (OPL2) VGM, 6 newly composed Egyptian-style tunes bundled in SOUND.DAT
#           title, game (F3: percussion only), stage clear, death, game over
#         (made by tools/mkmusic.py).  Sound effects are on the PC speaker as in the original.
#       - ESC during the game: straight to DOS.  Holding overlapping arrow keys and releasing the first one does not stop you.
#       Required files : CWSDPMI.EXE, KINGS-V.IFM, KINGS-V.DAT, KV256.SPR, SOUND.DAT
#
#  KVTEST.EXE, KVTESTV.EXE - KV.EXE / KVVGA.EXE compiled with -DKV_TEST.  They run the lines of KVTEST.TXT
#       in time order (for running in DOSBox without a keyboard).
#           <ms> down <scancode> <ASCII>    key press   e.g.) 12000 down 02 31
#           <ms> up <scancode>              key release
#           <ms> shot <name>                save the screen as <name>.PBM (.PPM for KVTESTV)
#           <ms> set player <x> <y>         move the player
#           <ms> set exit                   treat all soul stones as collected and go before the exit (stage clear test)
#           <ms> quit                       quit
#       KVTESTV also draws the original monochrome screen (graph.c as shadow_*) alongside, and if a moving
#       image already erased in the original stays on the color screen (ghost), logs it to KVCHECK.LOG.
#
#  Sources (original segment in parentheses)
#       kv.h       shared declarations, original address table
#       main.c     main program body, globals         (0000:3B1F)
#       title.c    title, credits, first menu         (0000:34AB)
#       player.c   walking, ladders, bridges, jump, death (0000:0020..3311)
#       gamelib.c  status bar, room moves, dagger, pickups, exit (08E2)
#       mummy.c    mummies                            (08E2:0E48)
#       editor.c   stage editor                       (0777)
#       data.c     data segment initial values        (DS)  - made by tools/mkdata.py
#       system.c   Crt/Dos/System unit emulation, interrupt handlers
#     KV.EXE only
#       graph.c    Graph unit + CGA.BGI emulation -> VGA 640x480 monochrome
#     KVVGA.EXE only
#       graph256.c 256-color screen recomposed from the scene list
#       musvgm.c   background music - AdLib VGM
#  Tools (Python, tools/)
#       unpklite.py  decompress B.EXE -> B_UNP.EXE
#       mklist.py    disassembly listing -> listing.asm   (names.txt = runtime name table)
#       mkdata.py    data segment -> data.c
#       mkspr256.py  color monochrome sprites/title -> KV256.SPR   (--preview folder: PNG previews)
#       mkmusic.py   AdLib tunes -> SOUND.DAT                      (--vgm: VGM files too)
#       pbm2png.py   screens saved by KVTEST.EXE -> one PNG
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -Wall -std=gnu99

SRCS    = main.c title.c player.c gamelib.c mummy.c editor.c data.c graph.c system.c
ORIG    = $(SRCS:.c=.o)
VGASRCS = $(filter-out graph.c,$(SRCS)) graph256.c musvgm.c
VGA     = $(VGASRCS:.c=.vo)

all: kv.exe kvvga.exe

orig: kv.exe
vga:  kvvga.exe
test: kvtest.exe kvtestv.exe

kv.exe: $(ORIG)
	$(CC) $(CFLAGS) -o kv.exe $(ORIG)
	strip kv.exe

kvvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o kvvga.exe $(VGA)
	strip kvvga.exe

kvtest.exe: $(SRCS) kv.h
	$(CC) $(CFLAGS) -DKV_TEST -o kvtest.exe $(SRCS)

kvtestv.exe: $(VGASRCS) graph.c kv.h
	$(CC) $(CFLAGS) -DKV_TEST -DKV_SHADOW -c graph.c -o shadow.o
	$(CC) $(CFLAGS) -DKV_TEST -DKVVGA -o kvtestv.exe $(VGASRCS) shadow.o
	rm -f shadow.o

%.o: %.c kv.h
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c kv.h
	$(CC) $(CFLAGS) -DKVVGA -c $< -o $@

clean:
	rm -f $(ORIG) $(VGA) kv.exe kvvga.exe kvtest.exe kvtestv.exe

.PHONY: all orig vga test clean
