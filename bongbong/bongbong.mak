# ============================================================================
#  BONG BONG  -  djgpp build
# ----------------------------------------------------------------------------
#  From a window opened with ..\..\..\djgpp.bat, come to this folder and run
#
#      make -f bongbong.mak            builds both
#      make -f bongbong.mak vga        BONGBONG.EXE  original + VGA + steady speed
#      make -f bongbong.mak hangul     BONGVGA.EXE   improved Korean edition
#      make -f bongbong.mak clean
#
#  (renaming bongbong.mak to makefile lets plain make work too)
#
#  ---------------------------------------------------------------------------
#  BONGBONG.EXE - the 1989 original as-is.  Only two things differ.
#       1) The screen is drawn in VGA mode 13h.
#          djgpp is 32-bit protected mode and cannot use BGI (CGA.BGI).  The Turbo Pascal
#          Graph/Crt/Dos/System calls are reimplemented for VGA in tp.c.
#          Only the same 4 CGA palette colors as the original are used (black/cyan/magenta/white),
#          so the screen looks exactly like the original.
#       2) It runs at the same speed however fast the machine is.
#          The original ran its game loop at full speed, so on fast PCs it became
#          too fast to play.  Here time is measured with uclock(), which reads the PIT, and
#          the loop is locked to GAME_FPS (70) per second (FrameSync).  Delay also uses the
#          real clock instead of an empty loop.
#       Everything else - 10 stages, English text, movement that jumps 16 pixels at a time,
#       the original sound - is exactly as in the original.
#       Required files : CWSDPMI.EXE, 16X16.DAT, B_ST.DAT
#
#  BONGVGA.EXE  - improved Korean edition.  Smooth movement, 3D shading, Korean text, 20 stages,
#       saved high scores, pause/sound off, continue, demo play and more.
#       Required files : CWSDPMI.EXE, 16X16.DAT, 16X16B.DAT, B_ST.DAT,
#                     HSMALL.FNT, ESMALL.FNT,
#                     SOUND.DAT (bundle of seven AdLib songs)
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -Wall
LDLIBS  = -lm

all: bongbong.exe bongvga.exe

vga:    bongbong.exe
hangul: bongvga.exe

# ---- original + VGA + steady speed ----------------------------------------
bongbong.exe: bongbong.o tp.o
	$(CC) $(CFLAGS) -o bongbong.exe bongbong.o tp.o $(LDLIBS)
	strip bongbong.exe

# ---- improved Korean edition ----------------------------------------------
bongvga.exe: bongsmth.o tp.o
	$(CC) $(CFLAGS) -o bongvga.exe bongsmth.o tp.o $(LDLIBS)
	strip bongvga.exe

bongbong.o: bongbong.c tp.h
	$(CC) $(CFLAGS) -c bongbong.c -o bongbong.o

bongsmth.o: bongbong_smooth.c tp.h
	$(CC) $(CFLAGS) -c bongbong_smooth.c -o bongsmth.o

tp.o: tp.c tp.h
	$(CC) $(CFLAGS) -c tp.c -o tp.o

clean:
	rm -f bongbong.o bongsmth.o tp.o bongbong.exe bongvga.exe

.PHONY: all vga hangul clean
