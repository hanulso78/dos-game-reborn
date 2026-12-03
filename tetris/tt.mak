# ============================================================================
#  TETRIS (Spectrum HoloByte, 1988)  -  djgpp build
# ----------------------------------------------------------------------------
#      make -f tt.mak            TETRIS.EXE, TETVGA.EXE
#      make -f tt.mak clean
#
#  TETRIS.EXE - the original CTETRIS.EXE translated to C (CGA screen shown on VGA)
#       Required files : CWSDPMI.EXE and the original data (BKGR0..9, TETRIS.TTL, SLC)
#  TETVGA.EXE - remaster: 256-color pictures (ttvga.c + TTVGA.DAT) and AdLib background music (ttmusic.c + SOUND.DAT)
# ============================================================================

CC      = gcc
CFLAGS  = -O1 -Wall -Wno-unused-label -Wno-unused-variable -fno-strict-aliasing

ORIG    = ttcode.o ttdata.o cpu.o sys_dos.o
VGA     = ttcode.vo ttdata.vo cpu.vo sys_dos.vo ttvga.vo ttmusic.vo

all: tetris.exe

orig: tetris.exe
vga:  tetvga.exe

tetris.exe: $(ORIG)
	$(CC) $(CFLAGS) -o tetris.exe $(ORIG)
	strip tetris.exe

tetvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o tetvga.exe $(VGA)
	strip tetvga.exe

%.o: %.c cpu.h ttcode.h ttvars.h
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c cpu.h ttcode.h ttvars.h ttvga.h
	$(CC) $(CFLAGS) -DTTVGA -c $< -o $@

clean:
	-del *.o
	-del *.vo
	-del tetris.exe
	-del tetvga.exe
