# ============================================================================
#  BOUNCING BABIES (Dave Baskin 1984, IBM CGA) - djgpp build
# ----------------------------------------------------------------------------
#      make -f bb.mak            BABIES.EXE  (the translated original as is, 4 CGA colors)
#      make -f bb.mak vga        BABYVGA.EXE (256-color remaster)
#      make -f bb.mak clean
#  bb_code.c / bbimg.c / bbvgatab.c are made by the Python tools in tools/ (sh regen.sh vga).
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -march=i386 -mtune=i486 -Wall -Wno-unused-label -Wno-unused-variable -Wno-unused-but-set-variable -fno-strict-aliasing
# the translated code is one huge function, so -O1
CODEFLAGS = -O1 -march=i386 -mtune=i486 -w -fno-strict-aliasing

ORIG    = bb_code.o bbimg.o bbfont.o bbrt.o sys_dos.o
VGA     = bb_code.vo bbimg.o bbfont.o bbrt.vo sys_dos.vo bbvga.vo bbvgatab.o

.PHONY: all vga clean

all: babies.exe babyvga.exe

orig: babies.exe

vga: babyvga.exe

babies.exe: $(ORIG)
	$(CC) $(CFLAGS) -o babies.exe $(ORIG)
	strip babies.exe

babyvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o babyvga.exe $(VGA)
	strip babyvga.exe

bb_code.o: bb_code.c cpu.h
	$(CC) $(CODEFLAGS) -c $< -o $@
bb_code.vo: bb_code.c cpu.h bbvga.h
	$(CC) $(CODEFLAGS) -DBBVGA -c $< -o $@

bbimg.o: bbimg.c
	$(CC) -O0 -c $< -o $@
bbvgatab.o: bbvgatab.c
	$(CC) -O0 -c $< -o $@

%.o: %.c cpu.h plat.h
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c cpu.h plat.h bbvga.h
	$(CC) $(CFLAGS) -DBBVGA -c $< -o $@

clean:
	-del *.o
	-del *.vo
	-del babies.exe
	-del babyvga.exe
