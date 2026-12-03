# ============================================================================
#  SOPWITH 2  -  djgpp 빌드
# ----------------------------------------------------------------------------
#  ..\..\..\djgpp.bat 로 연 창에서 이 폴더로 와서 (또는 build.bat)
#
#      make -f sopwith.mak           SOPWITH.EXE
#      make -f sopwith.mak clean
#
#  SOPWITH.EXE  - 원판(SOPWITH2.EXE, 1989)을 역어셈블해 C 로 옮긴 것.  게임 규칙,
#       빠르기(초당 18.2 틱, 두 틱에 한 프레임), PC 스피커 소리가 원판 그대로이고
#       CGA 320x200 4색 화면을 VGA 에 똑같이 보여 준다.
#       필요한 파일 : CWSDPMI.EXE
#
#  소스 (괄호 안은 원본 코드 위치)
#       sw.h       공용 선언, 객체 구조체, 전역변수 표
#       swmain.c   본체, 전역변수, 명령행            (025F, 86AE)
#       swinit.c   준비, 다시 시작, 계기판, 객체 만들기 (2F82..4BD5)
#       swmove.c   움직이기                          (0D15..249A, 68EE)
#       swauto.c   컴퓨터 조종사                      (5E71..68EE)
#       swcollsn.c 충돌, 점수, 구덩이                 (4BD5..562E)
#       swend.c    끝, 판의 끝, 객체 풀               (5A91..5E71)
#       swsound.c  소리                               (249A..2D52)
#       swdisp.c   타이틀, 틱, 그린 뒤 소리, 지도 점  (562E..5A2E)
#       swgrph.c   그리기, BIOS 글자                  (07B3..0D15, 053C..06AA)
#       swkeys.c   자판, 조이스틱, 기록/재생           (031A..0556, 841E..86AE)
#       swutil.c   고정소수점 움직임                   (05E1..065A)
#       swcomm.c   여럿이 하기 자리 (옮기지 않았다)    (69A1..8E8A)
#       swdata.c   데이터 세그먼트 초기값  - tools/mkdata.py 가 만든다
#       sys_dos.c  도스 플랫폼
# ============================================================================

CC      = gcc
CFLAGS  = -O2 -Wall -fno-strict-aliasing

GAME    = swmain.c swinit.c swmove.c swauto.c swcollsn.c swend.c swsound.c \
          swdisp.c swgrph.c swkeys.c swutil.c swcomm.c swdata.c
HDRS    = sw.h swcomm.h swtext.h
ORIG    = $(GAME:.c=.o) sys_dos.o

VGA     = $(GAME:.c=.vo) sys_dos.vo swvga.vo swopl.vo hanfont.vo

all: sopwith.exe sopvga.exe

orig: sopwith.exe
vga:  sopvga.exe

sopwith.exe: $(ORIG)
	$(CC) $(CFLAGS) -o sopwith.exe $(ORIG)
	strip sopwith.exe

sopvga.exe: $(VGA)
	$(CC) $(CFLAGS) -o sopvga.exe $(VGA) -lm
	strip sopvga.exe

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

%.vo: %.c $(HDRS) swvga.h hanfont.h
	$(CC) $(CFLAGS) -DSWVGA -c $< -o $@

# 시험판: SOPTEST.TXT 대로 화면을 BMP 로 저장한다 (tools/dosshot.py)
test: sopwtst.exe sopvtst.exe

sopwtst.exe: $(GAME) sys_dos.c $(HDRS)
	$(CC) $(CFLAGS) -DSW_TEST -o sopwtst.exe $(GAME) sys_dos.c

sopvtst.exe: $(GAME) sys_dos.c swvga.c swopl.c hanfont.c $(HDRS) swvga.h hanfont.h
	$(CC) $(CFLAGS) -DSW_TEST -DSWVGA -o sopvtst.exe $(GAME) sys_dos.c swvga.c swopl.c hanfont.c -lm

clean:
	rm -f *.o *.vo sopwith.exe sopvga.exe sopwtst.exe sopvtst.exe

.PHONY: all orig vga test clean
