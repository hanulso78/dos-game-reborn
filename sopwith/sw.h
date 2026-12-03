/* ============================================================================
 *  sw.h  -  SOPWITH 2 (1984-89, David L. Clark / BMB Compuscience) 공용 선언
 * ----------------------------------------------------------------------------
 *  SOPWITH2.EXE 는 이름만 .EXE 이고 MZ 머리가 없는 COM 파일이다.  C 컴파일러
 *  (C86 계열, 최적화 없음, int 16비트)로 만든 게임 코드에 어셈블리로 짠 그리기,
 *  키보드, 통신 루틴이 붙어 있다.  심볼 정보가 없어서 함수와 변수 이름은 하는
 *  일을 보고 붙였고, 함수마다 "원래: XXXX" 로 코드 오프셋(CS:XXXX)을, 변수마다
 *  데이터 세그먼트 오프셋을 적어 두었다 (listing.asm 과 대조할 때 쓴다).
 *
 *  원본의 int 는 16비트다.  이 판에서는 상태로 남는 값(구조체 필드, 전역변수)을
 *  모두 short 로 두어서 16비트로 넘치고 잘리는 것까지 원본과 같게 했다.
 *  계산 중간값은 int 로 하되 16비트에서 넘칠 수 있는 곳은 따로 표시했다.
 * ========================================================================== */
#ifndef SW_H
#define SW_H

#include <stdint.h>

/* ---- 크기 ------------------------------------------------------------------ */
#define MAX_X       3000        /* 땅 폭 (ground[]) */
#define MAX_Y       200
#define MAX_OBJS    100         /* 객체 풀 */
#define MAX_PLYR    4
#define MAX_TARG    20
#define MAX_TONES   100         /* 소리 슬롯 */
#define MAX_COLL    200         /* 한 프레임 충돌 쌍 */
#define SCR_WDTH    320
#define MAX_CRASH_S 5           /* 1인용: 목숨 */
#define MAX_CRASH_M 10          /* 여럿이: 목숨 */

/* ---- 객체 종류 (ob_type, 60) ------------------------------------------------ */
#define PLANE       1
#define BOMB        2
#define SHOT        3
#define TARGET      4
#define EXPLOSION   5
#define SMOKE       6
#define FLOCK       7
#define BIRD        8
#define OX          9

/* ---- 상태 (ob_state, 00) ------------------------------------------------------ */
#define GHOST       0x00        /* 비행기: 네트워크 상대가 빠졌다 */
#define FLYING      0x01        /* 비행기: 날고 있다 / 새떼: 날고 있다 */
#define CRASHED     0x04        /* 비행기: 땅에 부딪혀 부서졌다 */
#define FALLING     0x05        /* 비행기: 맞아서 빙글빙글 떨어진다 */
#define STANDING    0x06        /* 표적, 소: 서 있다 */
#define STALLED     0x07        /* 비행기: 실속 */
#define FINISHED    0x5B        /* 끝났다 (더 그리지 않는다) */
#define WAITING     0x5C        /* 목숨을 다 쓴 비행기 (여럿이) - 날 수는 있다 */
#define CRASHED_W   0x5D        /* 목숨을 다 쓴 비행기가 부서졌다 */
#define STALLED_W   0x5E        /* 목숨을 다 쓴 비행기의 실속 */

/* ---- 게임 방식 (playmode, 25AD) --------------------------------------------- */
#define PLAYSINGLE  0           /* S  혼자 */
#define PLAYMULT    1           /* M  네트워크 여럿이 */
#define PLAYCOMP    2           /* C  컴퓨터와 */
#define PLAYASYNCH  3           /* A  직렬선 두 사람 */

/* ---- 끝난 상태 (endsts[], 48BC) ---------------------------------------------- */
#define WINNER      1
#define LOSER       2

/* ---- 키 비트 (swgetinput 가 돌려준다) ----------------------------------------- */
#define K_ACCEL     0x0001      /* X  가속 */
#define K_DEACC     0x0002      /* Z  감속 */
#define K_FLAPU     0x0004      /* ,  기수 올리기 */
#define K_FLAPD     0x0008      /* /  기수 내리기 */
#define K_FLIP      0x0010      /* .  뒤집기 */
#define K_SHOT      0x0020      /* 스페이스  기관총 */
#define K_BOMB      0x0100      /* B  폭탄 */
#define K_HOME      0x0200      /* H  기지로 */
#define K_SOUND     0x0400      /* S  소리 켜고 끄기 */
#define K_BREAK     0x0800      /* 끝내기 (Ctrl-Break 쪽에서 온다) */

/* ---- 소리 종류 (setsound() 의 첫 인자 - 작을수록 우선) ------------------------- */
#define S_PLANE     60
#define S_BOMB      20
#define S_FALLING   40
#define S_HIT       50
#define S_EXPLOSION 10
#define S_SHOT      30
#define S_TITLE     5

/* ---- 객체 (원본 크기 6Ah 바이트, 필드 오프셋을 주석에) ------------------------ */
struct tone;

typedef struct obj {
    short ob_state;                 /* 00 상태 */
    short ob_x, ob_y;               /* 02 04 위치 (정수부) */
    short ob_dx, ob_dy;             /* 06 08 속도 (정수부) */
    short ob_angle;                 /* 0A 방향 0..15 (0=오른쪽, 반시계) */
    short ob_orient;                /* 0C 뒤집혔나 / 표적 종류 / 새 날갯짓 */
    short ob_speed;                 /* 0E 속력 */
    short ob_accel;                 /* 10 엔진 출력 0..4 */
    short ob_flaps;                 /* 12 방향 바꾸기 -1,0,1 */
    short ob_firing;                /* 14 쏘는 중 (표적은 겨눈 비행기 - 0 인지만 본다) */
    short ob_score;                 /* 16 점수 */
    short ob_rounds;                /* 18 총알 */
    short ob_hitcount;              /* 1A 여러 용도의 셈 */
    short ob_updcount;              /* 1C */
    short ob_life;                  /* 1E 연료 / 수명 */
    struct obj *ob_owner;           /* 20 주인 (색을 여기서 가져온다) */
    short ob_symhgt, ob_symwdt;     /* 22 24 그림 높이, 폭 (1x1 이면 점) */
    short ob_bombing;               /* 26 폭탄 떨구는 중 */
    short ob_bombs;                 /* 28 폭탄 */
    short ob_clr;                   /* 2A 편 (1 청록, 2 자홍) */
    unsigned short ob_lx, ob_ly;    /* 2C 2E 위치 소수부 (1/65536) */
    unsigned short ob_ldx, ob_ldy;  /* 30 32 속도 소수부 */
    struct obj *ob_next, *ob_prev;  /* 34 36 객체 목록 */
    short ob_index;                 /* 38 풀 안의 번호 */
    short ob_oldx, ob_oldy;         /* 3A 3C 지난번 그린 화면 위치 */
    short ob_drawflg, ob_delflg;    /* 3E 40 이번에 그린다 / 지난번 그렸다 */
    const unsigned char *ob_oldsym; /* 42 지난번 그림 */
    void (*ob_drawf)(struct obj *); /* 44 그린 뒤 부른다 (소리) */
    int (*ob_movef)(struct obj *);  /* 46 움직이기 - 그릴지를 돌려준다 */
    struct obj *ob_xnext, *ob_xprev;/* 48 4A x 순으로 늘어선 목록 */
    short ob_crashcnt;              /* 4C 부서진 횟수 */
    const unsigned char *ob_newsym; /* 4E 이번 그림 (1x1 이면 색 값) */
    short ob_bdelay;                /* 50 폭탄 사이 간격 */
    short ob_home;                  /* 52 기지로 가는 중 */
    short ob_unused54[6];           /* 54..5E 이 판에서는 안 쓴다 */
    short ob_type;                  /* 60 종류 */
    short ob_unused62;              /* 62 */
    short ob_athome;                /* 64 기지에 있다 */
    struct tone *ob_tone;           /* 66 소리 슬롯 (폭발은 TONE_EXPL) */
    short ob_unused68;              /* 68 */
} OBJECTS;

/* 1x1 객체(총알, 연기)는 그림 대신 색 값을 ob_newsym 에 넣는다 - 원본 그대로 */
#define SYMCLR(c)       ((const unsigned char *)(intptr_t)(c))
#define CLRSYM(p)       ((int)(intptr_t)(p))

/* ---- 소리 슬롯 (원본 8 바이트) ----------------------------------------------- */
struct tone {
    unsigned short tn_value;        /* 00 지금 음 (PIT 나눗수) */
    short tn_change;                /* 02 틱마다 바뀌는 양 */
    struct tone *tn_next;           /* 04 */
    struct tone *tn_prev;           /* 06 */
};
#define TONE_EXPL       ((struct tone *)1)

/* ---- 판 (원본 GAMES, 76h 바이트, 201B) --------------------------------------- */
typedef struct {
    short gm_x[8];                  /* 00 비행기 출발 x */
    short gm_orient[8];             /* 10 출발 방향 */
    unsigned short gm_rseed[2];     /* 20 */
    void (*gm_specf)(void);         /* 24 판마다의 초기화 (이 판에는 없다) */
    short gm_xtarg[MAX_TARG];       /* 26 표적 x */
    short gm_ttarg[MAX_TARG];       /* 4E 표적 종류 */
} GAMES;

/* ============================================================================
 *  전역변수 (괄호 안은 원래 데이터 세그먼트 오프셋)
 * ========================================================================== */
/* 초기값이 있는 것 - swdata.c */
extern const short sintab[16];                  /* 07E5 sin*256 */
extern const signed char gravity[16];           /* 099F 방향별 떨어짐 */
extern const unsigned char kbdcodes[10];        /* 0813 IBM 스캔 코드 */
extern const unsigned short kbdbits[10];        /* 081D */
extern const unsigned char asckeys[2][10];      /* 0831 083B 아스키 (IBM 이 아닌 자판) */
extern const unsigned short joybits[9];         /* 0845 조이스틱 3x3 */
extern const short compminx[4], compmaxx[4];    /* 07D1 07D9 컴퓨터 비행기가 지키는 구역 */
extern const char *const tunes[7];              /* 09BB 타이틀 곡 */
extern const unsigned short sndrnd[50];         /* 09C9 총 맞은 소리 난수 */
extern const short noteofs[7];                  /* 0A2F A..G */
extern const short notefreq[12];                /* 0A3D A..G# (Hz) */
extern const short *const plyrmap0, *const plyrmap2, *const plyrmap1; /* 0A57 0A5B 0A63 */
extern const short flockx[4], flocky[4], flockdx[4];      /* 0A73 0A7B 0A83 */
extern const short birdx[8], birdy[8], birddx[8], birddy[8]; /* 0A8B .. 0ABB */
extern const short oxx[2], oxy[2];              /* 0ACB 0ACF */
extern const short cratert[8];                  /* 0AD3 구덩이 모양 */
extern const unsigned char *const orground;     /* 0AE3 처음 땅 높이 (앞뒤로 조금 더) */
extern const unsigned char swplnsym[2][16][64]; /* 169B 비행기 (뒤집힘 x 방향) */
extern const unsigned char swhitsym[2][64];     /* 1E9B 맞아서 떨어지는 비행기 */
extern const unsigned char swwinsym[5][64];     /* 1F1B 이기고 날아가는 비행기 */
extern GAMES swgames[1];                        /* 201B */
extern const unsigned char swbmbsym[8][16];     /* 2091 폭탄 */
extern const unsigned char swtrgsym[4][64];     /* 2111 표적 */
extern const unsigned char swhtrsym[64];        /* 2211 부서진 표적 */
extern const unsigned char swexpsym[8][16];     /* 2251 파편 */
extern const unsigned char swflksym[2][64];     /* 22D1 새떼 */
extern const unsigned char swbrdsym[2][2];      /* 2351 새 */
extern const unsigned char swoxsym[2][64];      /* 2355 소 */
extern const short courseadj[3];                /* 23D5 0,-1,1 */
extern const unsigned char dslow[512];          /* 0000 데이터 세그먼트 앞부분 */
extern const unsigned char cgaxor[256];         /* 코드 0C13 - 색 2 로 바꾸는 표 */
extern const unsigned char cgamask[4];          /* 코드 0D12 */

extern short maxframes;             /* 07E3 -y 한 번에 움직이는 틱 (1) */
extern short pvalue;                /* 07CD -p */
extern OBJECTS *objsmax;           /* 07E1 가장 뒤까지 쓴 객체 */
extern const char *commfile, *semafile;   /* 23DB 23DD -f -n */

/* 실행 중 (BSS) */
extern short playmode;              /* 25AD */
extern GAMES *currgame;             /* 25AF */
extern OBJECTS *targets[MAX_TARG];  /* 25B1 */
extern short numtarg[2];            /* 25D9 편마다 남은 표적 */
extern short savemode;              /* 25DD 처음 화면 방식 */
extern short titleflg;              /* 25DF */
extern volatile short counttick;    /* 25E1 기다리기용 틱 */
extern short gamecount;             /* 25E3 swmove 횟수 */
extern volatile short movetick;     /* 25E5 주 루프용 틱 */
extern short gamenum;               /* 25E7 난이도 (-g, 이길 때마다 +1, 최대 6) */
extern short gmaxspeed, gminspeed;  /* 25E9 25EB */
extern short targrnge;              /* 25ED 표적이 쏘는 거리의 제곱 */

extern unsigned short playerkeys;   /* 4604 */
extern short tvalue;                /* 4606 -t */
extern short hires;                 /* 4608 -w 640x200 흑백 */
extern short quicktitle;            /* 460C 방식과 자판을 다 정했으면 타이틀을 건너뛴다 */
extern unsigned short lasttone;     /* 460E */
extern short soundflg;              /* 4610 */
extern short statflg;               /* 4612 -e 끝에 통계 */
extern short joystick;              /* 4614 */
extern short ibmkeybd;              /* 4616 */
extern short inplay;                /* 4618 키보드 인터럽트를 게임이 받는다 */
extern short displx, disprx;        /* 461C 461E 화면 왼쪽/오른쪽 끝 x */
extern short dispdx;                /* 4620 이번 프레임 화면이 옮겨간 양 */
extern short dispinit;              /* 4628 땅을 새로 그린다 */
extern OBJECTS *objects;            /* 462C 객체 풀 */
extern OBJECTS savepl[MAX_PLYR];    /* 462E 비행기 처음 상태 */
extern OBJECTS *objbot, *objtop;    /* 47D6 47D8 */
extern OBJECTS *objfree;            /* 47DA */
extern OBJECTS *deltop, *delbot;    /* 47DC 47DE 지울 객체 */
extern OBJECTS topobj, botobj;      /* 47E0 484A x 목록의 양 끝 */
extern OBJECTS *compnear[MAX_PLYR]; /* 48B4 컴퓨터 비행기가 노리는 적 */
extern short endsts[MAX_PLYR];      /* 48BC */
extern short endcount;              /* 48C4 */
extern short player;                /* 48C6 이 자리의 비행기 번호 */
extern short currobx;               /* 48C8 지금 움직이는 비행기 번호 */
extern short plyrplane;             /* 48CA 지금 비행기가 사람 것 */
extern short compplane;             /* 48CC 지금 비행기가 컴퓨터 것 */
extern short goingsun;              /* 4B26 이겨서 해 지는 쪽으로 */
extern short forcdisp;              /* 4B28 땅이 바뀌었다 */
extern const char *histin, *histout;/* 4B2A 4B2C -v -h */
extern unsigned short explseed;     /* 4B2E 난수 씨앗 */
extern volatile short ctlbrk1, ctlbrk2; /* 4B30 4B32 */
extern short multtick;              /* 4B34 */
extern short endstat;               /* 4B36 */
extern short maxcrash;              /* 4B38 */
extern short quitflg;               /* 4B46 */
extern short savescore;             /* 4F25 */
extern short nocrashes;             /* 4F27 목숨을 다 썼다 (계기판 대신 글) */
extern unsigned char ground[MAX_X + 16];  /* 5269 지금 땅 높이 (가장자리 넘침 여유) */

/* 지도 위의 점 (48CE, 6 바이트씩) */
struct mapobj {
    short mo_clr;                   /* 찍기 전 색 + 1 (0 이면 안 찍었다) */
    short mo_x, mo_y;
};
extern struct mapobj mapobjs[MAX_OBJS];

/* ---- 함수 ------------------------------------------------------------------ */
/* swmain.c */
int  swmain(int argc, char **argv);
/* swinit.c */
void swinit(int argc, char **argv);
int  getflags(int *argc, char ***argv, const char *fmt, ...);
int  getgame(void);
void swrestart(void);
void initdisp(int reset);
void dispscores(void);
void dispcrash(OBJECTS *ob);
void dispfuel(OBJECTS *ob);
void dispbombs(OBJECTS *ob);
void dispshots(OBJECTS *ob);
void initlists(void);
void initcomp(OBJECTS *ob);
void initplyr(OBJECTS *ob);
OBJECTS *initpln(OBJECTS *ob);
void initshot(OBJECTS *ob, OBJECTS *targ);
void initbomb(OBJECTS *ob);
void inittarg(void);
void initexpl(OBJECTS *ob);
void initsmok(OBJECTS *ob);
void initflck(void);
void initbird(OBJECTS *ob, int i);
void initoxen(void);
void initgrnd(void);
int  ctlbreak(void);
/* swmove.c */
void swmove(void);
int  moveplyr(OBJECTS *ob);
int  movecomp(OBJECTS *ob);
int  moveplane(OBJECTS *ob);
int  moveshot(OBJECTS *ob);
int  movebomb(OBJECTS *ob);
int  movetarg(OBJECTS *ob);
int  moveexpl(OBJECTS *ob);
int  movesmok(OBJECTS *ob);
int  moveflck(OBJECTS *ob);
int  movebird(OBJECTS *ob);
int  moveox(OBJECTS *ob);
void crashpln(OBJECTS *ob);
void hitpln(OBJECTS *ob);
void stallpln(OBJECTS *ob);
void insertx(OBJECTS *ob, OBJECTS *obp);
void deletex(OBJECTS *ob);
int  symangle(OBJECTS *ob);
/* swobject.c */
OBJECTS *allocobj(void);
void deallobj(OBJECTS *ob);
/* swcollsn.c */
void swcollsn(void);
void scoreobj(OBJECTS *ob, int score);
void scorepenalty(OBJECTS *ob);
void dispscore(OBJECTS *ob);
void dispd(int n, int width);
/* swauto.c */
int  swauto(OBJECTS *ob);
int  gohome(OBJECTS *ob);
int  range(int x, int y, int ax, int ay);
int  iabs(int n);
/* swend.c */
void swend(const char *msg, int update);
void endgame(int clr);
void winner(OBJECTS *ob);
void loser(OBJECTS *ob);
/* swsound.c */
void initsndt(void);
void setsound(int type, int parm, OBJECTS *ob);
void swsound(void);
void soundadj(void);
void initsound(OBJECTS *ob, int type);
void stopsound(OBJECTS *ob);
void soundoff(void);
/* swdisp.c */
void swdisp(void);
void dispplyr(OBJECTS *ob);
void dispbomb(OBJECTS *ob);
void dispexpl(OBJECTS *ob);
void dispcomp(OBJECTS *ob);
void dispmult(OBJECTS *ob);
void disptarg(OBJECTS *ob);
void dispflck(OBJECTS *ob);
void dispbird(OBJECTS *ob);
void dispmobj(OBJECTS *ob);
void swtitle(void);
void swtitlf(void);
void swtick(void);
/* swgrph.c - 원본의 어셈블리 그리기 루틴 */
void setvscreen(void);
void setvbuffer(void);
void clrbuffer(void);
void copybuffer(void);
void dispgrnd(void);
void drawsym(OBJECTS *ob, int x, int y, const unsigned char *sym, int clr);
void swpntcol(int x, int y, int clr);
int  swpixel(int x, int y, int clr);
void colldraw(int x, int y, OBJECTS *ob);
int  collsym(int x, int y, OBJECTS *ob);
void collclear(void);
void swputc(int c);
void swputs(const char *s);
void swposcur(int col, int row);
void swcolour(int c);
void swputnc(int c, int clr, int n);
void biosreset(void);
extern unsigned char cgascreen[0x10000];    /* B800 세그먼트 */
extern unsigned char dsimage[0x10000];      /* 데이터 세그먼트 흉내 (2604 부터 8K 가 버퍼) */
/* swkeys.c - 키보드, 조이스틱, 기록/재생 */
unsigned short swgetinput(void);
void swjoy(void);
void flushkeys(void);
int  swgetc(void);
void kbdisr(unsigned char code);
extern volatile unsigned char kbdevent;
void inithist(void);
void endhist(void);
/* swutil.c */
void movexy(OBJECTS *ob, int *x, int *y);
void setdxdy(OBJECTS *ob, int dx, int dy);
void intsoff(void);
void intson(void);

/* ---- 플랫폼 (sys_dos.c / 시험판) -------------------------------------------- */
void sys_starttimer(void);               /* 틱 인터럽트 */
void sys_hookkbd(void);                 /* IBM 자판이면 자판 인터럽트 */
void sys_restoreints(void);
void sys_videomode(int mode);           /* 4, 6 = CGA, 3 = 글자 */
int  sys_getvideomode(void);
int  sys_graphmode(void);               /* 지금 그림 화면인가 */
void sys_textputc(int c);               /* 글자 화면에 (끝난 뒤 메시지) */
const unsigned char *sys_font8x8(void); /* BIOS 8x8 글꼴 256 자 */
void sys_present(void);                 /* cgascreen[] 을 VGA 로 */
void sys_idle(void);                    /* 틱을 기다리는 동안 */
int  sys_kbhit(void);                   /* BIOS 자판 (IBM 이 아닌 자판, 메뉴) */
int  sys_getkey(void);
void sys_speaker(unsigned short divisor, int start);  /* start: 방식 바이트와 게이트도 */
void sys_speakeroff(void);
unsigned short sys_readpit(void);
int  sys_joyaxis(int axis);
int  sys_joybuttons(void);
void sys_exit(int code);
extern volatile unsigned short kbdstate, kbdlatch1, kbdlatch2;  /* 0806 0808 080A */

#endif
