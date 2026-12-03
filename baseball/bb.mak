# ============================================================================
#  STREET SPORTS BASEBALL (Epyx 1988 IBM CGA version) - djgpp build
# ----------------------------------------------------------------------------
#      make -f bb.mak            BASEBALL.EXE (straight port of the original, CGA 4 colors)
#      make -f bb.mak vga        BBVGA.EXE    (256-color remaster, needs BBVGA.DAT)
#      make -f bb.mak clean
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -march=i386 -mtune=i486 -Wall -Wno-unused-label -Wno-unused-variable -Wno-unused-but-set-variable -fno-strict-aliasing
# The translated code is one huge function, so -O1 (hhmack: -O2 was actually slower)
CODEFLAGS = -O1 -march=i386 -mtune=i486 -w -fno-strict-aliasing

ORIG    = bb_ball.o bb_sel.o bbimg_ball.o bbimg_sel.o bbfont.o bbrt.o sys_dos.o
VGA     = bb_ball.vo bb_sel.vo bbimg_ball.o bbimg_sel.o bbfont.o bbrt.vo sys_dos.vo bbvga.vo

.PHONY: all vga clean

all: baseball.exe

vga: bbvga.exe

baseball.exe: $(ORIG)
	$(CC) $(CFLAGS) -o baseball.exe $(ORIG)
	strip baseball.exe

bbvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o bbvga.exe $(VGA)
	strip bbvga.exe

bb_ball.o: bb_ball.c cpu.h
	$(CC) $(CODEFLAGS) -c $< -o $@
bb_sel.o: bb_sel.c cpu.h
	$(CC) $(CODEFLAGS) -c $< -o $@
bb_ball.vo: bb_ball.c cpu.h bbvga.h
	$(CC) $(CODEFLAGS) -DBBVGA -c $< -o $@
bb_sel.vo: bb_sel.c cpu.h bbvga.h
	$(CC) $(CODEFLAGS) -DBBVGA -c $< -o $@

bbimg_ball.o: bbimg_ball.c
	$(CC) -O0 -c $< -o $@
bbimg_sel.o: bbimg_sel.c
	$(CC) -O0 -c $< -o $@

%.o: %.c cpu.h plat.h
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c cpu.h plat.h bbvga.h
	$(CC) $(CFLAGS) -DBBVGA -c $< -o $@

clean:
	-del *.o
	-del *.vo
	-del baseball.exe
	-del bbvga.exe
