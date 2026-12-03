# ============================================================================
#  Arcade Volleyball (1988)  -  djgpp build
#      make -f volley.mak          VOLLEY.EXE (same as the original), VOLLVGA.EXE (VGA 256 colors)
#      make -f volley.mak clean
#  Needed to run: AV.DAT, CWSDPMI.EXE
#  (background music avmusic.c + SOUND.DAT is left out: enable it with -DAVMUSIC and link avmusic.vo)
# ============================================================================
CC      = gcc
CFLAGS  = -O2 -Wall -fno-strict-aliasing

SRC     = av.c bgi.c avdata.c sys_dos.c
HDRS    = av.h vga.h avmusic.h
ORIG    = $(SRC:.c=.o)
VGA     = $(SRC:.c=.vo) vga.vo vgadata.vo

all: volley.exe vollvga.exe

volley.exe: $(ORIG)
	$(CC) -o $@ $(ORIG)

vollvga.exe: $(VGA)
	$(CC) -o $@ $(VGA)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c $(HDRS)
	$(CC) $(CFLAGS) -DAVVGA -c $< -o $@

clean:
	del *.o
	del *.vo
	del volley.exe
	del vollvga.exe
