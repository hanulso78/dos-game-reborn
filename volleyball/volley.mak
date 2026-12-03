# ============================================================================
#  Arcade Volleyball (1988)  -  djgpp 빌드
#      make -f volley.mak          VOLLEY.EXE (원본 그대로), VOLLVGA.EXE (VGA 256색)
#      make -f volley.mak clean
#  실행에 필요한 것: AV.DAT, CWSDPMI.EXE
#  (배경음악 avmusic.c + SOUND.DAT 은 빼 두었다: -DAVMUSIC 으로 켜고 avmusic.vo 를 링크하면 된다)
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
