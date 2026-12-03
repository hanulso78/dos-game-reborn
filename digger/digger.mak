# ============================================================================
#  Digger (Windmill Software 1983, Digger's Loader 2.9b)  -  djgpp build
#      make -f digger.mak           DIGGER.EXE, DIGVGA.EXE
#      make -f digger.mak clean
# ============================================================================
CC      = gcc
CFLAGS  = -O2 -Wall -Wno-unused-function -Wno-unused-variable -fno-strict-aliasing

GAME    = gfx.c input.c draw.c monster.c bags.c digger.c scores.c field.c sound.c main.c gdata.c
HDRS    = dig.h game.h sys.h ld.h vga.h bgi.h mus.h
LDR     = ld_main.c ld_pic.c ld_edit.c ld_attr.c ld_hooks.c bgi.c bgifont.c lddata.c
ORIG    = $(GAME:.c=.o) $(LDR:.c=.o) sys_dos.o
VGA     = $(GAME:.c=.vo) $(LDR:.c=.vo) sys_dos.vo vga.vo vga_ui.vo vgadata.vo mus.vo

all: digger.exe digvga.exe

digger.exe: $(ORIG)
	$(CC) -o $@ $(ORIG)

digvga.exe: $(VGA)
	$(CC) -o $@ $(VGA)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c $(HDRS)
	$(CC) $(CFLAGS) -DDIGVGA -c $< -o $@

clean:
	del *.o
	del *.vo
	del digger.exe
	del digvga.exe
