# ============================================================================
#  SOKO-BAN (Spectrum HoloByte, 1988)  -  djgpp build
# ----------------------------------------------------------------------------
#      make -f skb.mak            SOKOBAN.EXE
#      make -f skb.mak clean
#
#  SOKOBAN.EXE - the original SKB.EXE translated to C (shows the CGA/Tandy screen on VGA)
#       Files needed : CWSDPMI.EXE and the original data files (INTRO1, LOBBY11, TAB*, ...)
#  SOKOVGA.EXE - remaster: same game code with a 256-color shadow (skbvga.c), AdLib music (skbopl.c)
#       Files needed : the above plus SKBVGA.DAT (tools/mkvga.py), SOUND.DAT (tools/mkmusic.py)
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -Wall -Wno-unused-label -Wno-unused-variable -fno-strict-aliasing

ORIG    = skbcode.o skbdata.o cpu.o sys_dos.o
VGA     = skbcode.vo skbdata.vo cpu.vo sys_dos.vo skbvga.vo skbopl.vo

all: sokoban.exe sokovga.exe

orig: sokoban.exe
vga:  sokovga.exe

sokovga.exe: $(VGA)
	$(CC) $(CFLAGS) -o sokovga.exe $(VGA)
	strip sokovga.exe

%.vo: %.c cpu.h skbcode.h skbvga.h skbvars.h
	$(CC) $(CFLAGS) -DSKBVGA -c $< -o $@

sokoban.exe: $(ORIG)
	$(CC) $(CFLAGS) -o sokoban.exe $(ORIG)
	strip sokoban.exe

%.o: %.c cpu.h skbcode.h skbvars.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	-del *.o
	-del *.vo
	-del sokoban.exe
	-del sokovga.exe
