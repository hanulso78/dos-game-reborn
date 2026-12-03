# ============================================================================
#  SPACE COMMANDERS (Columbia Data Products 1983, IBM CGA) - djgpp build
# ----------------------------------------------------------------------------
#      make -f sc.mak            SC.EXE    (the original translated as is, CGA 4 colors)
#      make -f sc.mak vga        SCVGA.EXE (256-color enhanced build, needs SCVGA.DAT)
#      make -f sc.mak clean
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -march=i386 -mtune=i486 -Wall -Wno-unused-label -Wno-unused-variable -Wno-unused-but-set-variable -fno-strict-aliasing
# The translated code is one huge function, so -O1 (hhmack: -O2 was actually slower)
CODEFLAGS = -O1 -march=i386 -mtune=i486 -w -fno-strict-aliasing

ORIG    = sc_code.o scimg.o scfont.o scrt.o sys_dos.o
VGA     = sc_code.vo scimg.o scfont.o scrt.vo sys_dos.vo scvga.vo scvgatab.o

.PHONY: all vga clean

all: sc.exe

vga: scvga.exe

sc.exe: $(ORIG)
	$(CC) $(CFLAGS) -o sc.exe $(ORIG)
	strip sc.exe

scvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o scvga.exe $(VGA)
	strip scvga.exe

sc_code.o: sc_code.c cpu.h
	$(CC) $(CODEFLAGS) -c $< -o $@
sc_code.vo: sc_code.c cpu.h scvga.h
	$(CC) $(CODEFLAGS) -DSCVGA -c $< -o $@

scimg.o: scimg.c
	$(CC) -O0 -c $< -o $@
scvgatab.o: scvgatab.c
	$(CC) -O0 -c $< -o $@

%.o: %.c cpu.h plat.h
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c cpu.h plat.h scvga.h
	$(CC) $(CFLAGS) -DSCVGA -c $< -o $@

clean:
	-del *.o
	-del *.vo
	-del sc.exe
	-del scvga.exe
