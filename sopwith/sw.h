/* ============================================================================
 *  sw.h  -  SOPWITH 2 (1984-89, David L. Clark / BMB Compuscience) shared declarations
 * ----------------------------------------------------------------------------
 *  SOPWITH2.EXE is .EXE in name only; it is a COM file with no MZ header.  Game code
 *  built with a C compiler (C86 family, no optimization, 16-bit int) has drawing,
 *  keyboard and communication routines written in assembly attached.  There is no symbol
 *  information, so function and variable names come from what they do; each function notes
 *  its code offset (CS:XXXX) as "original: XXXX", each variable its data segment offset (used when comparing with listing.asm).
 *
 *  The original's int is 16 bits.  In this version every value that persists as state (struct fields,
 *  globals) is a short, so 16-bit overflow and truncation match the original too.
 *  Intermediate values are int, with places that can overflow at 16 bits marked separately.
 * ========================================================================== */
#ifndef SW_H
#define SW_H

#include <stdint.h>

/* ---- sizes ----------------------------------------------------------------- */
#define MAX_X       3000        /* ground width (ground[]) */
#define MAX_Y       200
#define MAX_OBJS    100         /* object pool */
#define MAX_PLYR    4
#define MAX_TARG    20
#define MAX_TONES   100         /* sound slots */
#define MAX_COLL    200         /* collision pairs per frame */
#define SCR_WDTH    320
#define MAX_CRASH_S 5           /* single player: lives */
#define MAX_CRASH_M 10          /* multiplayer: lives */

/* ---- object types (ob_type, 60) ------------------------------------------------ */
#define PLANE       1
#define BOMB        2
#define SHOT        3
#define TARGET      4
#define EXPLOSION   5
#define SMOKE       6
#define FLOCK       7
#define BIRD        8
#define OX          9

/* ---- states (ob_state, 00) ---------------------------------------------------- */
#define GHOST       0x00        /* plane: network opponent has left */
#define FLYING      0x01        /* plane: flying / flock: flying */
#define CRASHED     0x04        /* plane: hit the ground and broke */
#define FALLING     0x05        /* plane: hit, spinning down */
#define STANDING    0x06        /* target, ox: standing */
#define STALLED     0x07        /* plane: stall */
#define FINISHED    0x5B        /* finished (no longer drawn) */
#define WAITING     0x5C        /* plane out of lives (multiplayer) - can still fly */
#define CRASHED_W   0x5D        /* plane out of lives has crashed */
#define STALLED_W   0x5E        /* stall of a plane out of lives */

/* ---- game mode (playmode, 25AD) --------------------------------------------- */
#define PLAYSINGLE  0           /* S  single */
#define PLAYMULT    1           /* M  network multiplayer */
#define PLAYCOMP    2           /* C  against computer */
#define PLAYASYNCH  3           /* A  two players over serial */

/* ---- end states (endsts[], 48BC) ---------------------------------------------- */
#define WINNER      1
#define LOSER       2

/* ---- key bits (returned by swgetinput) ---------------------------------------- */
#define K_ACCEL     0x0001      /* X  accelerate */
#define K_DEACC     0x0002      /* Z  decelerate */
#define K_FLAPU     0x0004      /* ,  nose up */
#define K_FLAPD     0x0008      /* /  nose down */
#define K_FLIP      0x0010      /* .  flip over */
#define K_SHOT      0x0020      /* Space  machine gun */
#define K_BOMB      0x0100      /* B  bomb */
#define K_HOME      0x0200      /* H  go home */
#define K_SOUND     0x0400      /* S  sound on/off */
#define K_BREAK     0x0800      /* quit (comes from the Ctrl-Break side) */

/* ---- sound types (first argument of setsound() - smaller has priority) ------- */
#define S_PLANE     60
#define S_BOMB      20
#define S_FALLING   40
#define S_HIT       50
#define S_EXPLOSION 10
#define S_SHOT      30
#define S_TITLE     5

/* ---- object (original size 6Ah bytes, field offsets in comments) ------------- */
struct tone;

typedef struct obj {
    short ob_state;                 /* 00 state */
    short ob_x, ob_y;               /* 02 04 position (integer part) */
    short ob_dx, ob_dy;             /* 06 08 velocity (integer part) */
    short ob_angle;                 /* 0A direction 0..15 (0=right, counterclockwise) */
    short ob_orient;                /* 0C flipped / target type / bird wingbeat */
    short ob_speed;                 /* 0E speed */
    short ob_accel;                 /* 10 engine power 0..4 */
    short ob_flaps;                 /* 12 turning -1,0,1 */
    short ob_firing;                /* 14 firing (for targets the plane aimed at - only checked for 0) */
    short ob_score;                 /* 16 score */
    short ob_rounds;                /* 18 bullets */
    short ob_hitcount;              /* 1A multipurpose counter */
    short ob_updcount;              /* 1C */
    short ob_life;                  /* 1E fuel / lifetime */
    struct obj *ob_owner;           /* 20 owner (color is taken from here) */
    short ob_symhgt, ob_symwdt;     /* 22 24 image height, width (1x1 means a dot) */
    short ob_bombing;               /* 26 dropping bombs */
    short ob_bombs;                 /* 28 bombs */
    short ob_clr;                   /* 2A side (1 cyan, 2 magenta) */
    unsigned short ob_lx, ob_ly;    /* 2C 2E position fraction (1/65536) */
    unsigned short ob_ldx, ob_ldy;  /* 30 32 velocity fraction */
    struct obj *ob_next, *ob_prev;  /* 34 36 object list */
    short ob_index;                 /* 38 index within the pool */
    short ob_oldx, ob_oldy;         /* 3A 3C screen position last drawn */
    short ob_drawflg, ob_delflg;    /* 3E 40 draw this time / drawn last time */
    const unsigned char *ob_oldsym; /* 42 image last drawn */
    void (*ob_drawf)(struct obj *); /* 44 called after drawing (sound) */
    int (*ob_movef)(struct obj *);  /* 46 move - returns whether to draw */
    struct obj *ob_xnext, *ob_xprev;/* 48 4A list ordered by x */
    short ob_crashcnt;              /* 4C number of crashes */
    const unsigned char *ob_newsym; /* 4E image this time (color value if 1x1) */
    short ob_bdelay;                /* 50 interval between bombs */
    short ob_home;                  /* 52 heading home */
    short ob_unused54[6];           /* 54..5E unused in this version */
    short ob_type;                  /* 60 type */
    short ob_unused62;              /* 62 */
    short ob_athome;                /* 64 at home base */
    struct tone *ob_tone;           /* 66 sound slot (TONE_EXPL for explosions) */
    short ob_unused68;              /* 68 */
} OBJECTS;

/* 1x1 objects (bullets, smoke) store a color value in ob_newsym instead of an image - as in the original */
#define SYMCLR(c)       ((const unsigned char *)(intptr_t)(c))
#define CLRSYM(p)       ((int)(intptr_t)(p))

/* ---- sound slot (original 8 bytes) ------------------------------------------- */
struct tone {
    unsigned short tn_value;        /* 00 current pitch (PIT divisor) */
    short tn_change;                /* 02 change per tick */
    struct tone *tn_next;           /* 04 */
    struct tone *tn_prev;           /* 06 */
};
#define TONE_EXPL       ((struct tone *)1)

/* ---- round (original GAMES, 76h bytes, 201B) --------------------------------- */
typedef struct {
    short gm_x[8];                  /* 00 plane start x */
    short gm_orient[8];             /* 10 start direction */
    unsigned short gm_rseed[2];     /* 20 */
    void (*gm_specf)(void);         /* 24 per-round init (none in this version) */
    short gm_xtarg[MAX_TARG];       /* 26 target x */
    short gm_ttarg[MAX_TARG];       /* 4E target type */
} GAMES;

/* ============================================================================
 *  Globals (original data segment offset in parentheses)
 * ========================================================================== */
/* with initial values - swdata.c */
extern const short sintab[16];                  /* 07E5 sin*256 */
extern const signed char gravity[16];           /* 099F fall per direction */
extern const unsigned char kbdcodes[10];        /* 0813 IBM scan codes */
extern const unsigned short kbdbits[10];        /* 081D */
extern const unsigned char asckeys[2][10];      /* 0831 083B ASCII (non-IBM keyboard) */
extern const unsigned short joybits[9];         /* 0845 joystick 3x3 */
extern const short compminx[4], compmaxx[4];    /* 07D1 07D9 zone guarded by computer planes */
extern const char *const tunes[7];              /* 09BB title tune */
extern const unsigned short sndrnd[50];         /* 09C9 random values for the hit sound */
extern const short noteofs[7];                  /* 0A2F A..G */
extern const short notefreq[12];                /* 0A3D A..G# (Hz) */
extern const short *const plyrmap0, *const plyrmap2, *const plyrmap1; /* 0A57 0A5B 0A63 */
extern const short flockx[4], flocky[4], flockdx[4];      /* 0A73 0A7B 0A83 */
extern const short birdx[8], birdy[8], birddx[8], birddy[8]; /* 0A8B .. 0ABB */
extern const short oxx[2], oxy[2];              /* 0ACB 0ACF */
extern const short cratert[8];                  /* 0AD3 crater shape */
extern const unsigned char *const orground;     /* 0AE3 initial ground height (a bit extra on both ends) */
extern const unsigned char swplnsym[2][16][64]; /* 169B plane (flipped x direction) */
extern const unsigned char swhitsym[2][64];     /* 1E9B plane falling after a hit */
extern const unsigned char swwinsym[5][64];     /* 1F1B plane flying off after winning */
extern GAMES swgames[1];                        /* 201B */
extern const unsigned char swbmbsym[8][16];     /* 2091 bomb */
extern const unsigned char swtrgsym[4][64];     /* 2111 targets */
extern const unsigned char swhtrsym[64];        /* 2211 destroyed target */
extern const unsigned char swexpsym[8][16];     /* 2251 debris */
extern const unsigned char swflksym[2][64];     /* 22D1 flock */
extern const unsigned char swbrdsym[2][2];      /* 2351 bird */
extern const unsigned char swoxsym[2][64];      /* 2355 ox */
extern const short courseadj[3];                /* 23D5 0,-1,1 */
extern const unsigned char dslow[512];          /* 0000 start of the data segment */
extern const unsigned char cgaxor[256];         /* code 0C13 - table to turn into color 2 */
extern const unsigned char cgamask[4];          /* code 0D12 */

extern short maxframes;             /* 07E3 -y ticks moved at once (1) */
extern short pvalue;                /* 07CD -p */
extern OBJECTS *objsmax;           /* 07E1 furthest object used */
extern const char *commfile, *semafile;   /* 23DB 23DD -f -n */

/* runtime (BSS) */
extern short playmode;              /* 25AD */
extern GAMES *currgame;             /* 25AF */
extern OBJECTS *targets[MAX_TARG];  /* 25B1 */
extern short numtarg[2];            /* 25D9 targets left per side */
extern short savemode;              /* 25DD initial screen mode */
extern short titleflg;              /* 25DF */
extern volatile short counttick;    /* 25E1 ticks for waiting */
extern short gamecount;             /* 25E3 number of swmove calls */
extern volatile short movetick;     /* 25E5 ticks for the main loop */
extern short gamenum;               /* 25E7 difficulty (-g, +1 per win, max 6) */
extern short gmaxspeed, gminspeed;  /* 25E9 25EB */
extern short targrnge;              /* 25ED square of target firing range */

extern unsigned short playerkeys;   /* 4604 */
extern short tvalue;                /* 4606 -t */
extern short hires;                 /* 4608 -w 640x200 monochrome */
extern short quicktitle;            /* 460C skip the title once mode and keyboard are chosen */
extern unsigned short lasttone;     /* 460E */
extern short soundflg;              /* 4610 */
extern short statflg;               /* 4612 -e statistics at the end */
extern short joystick;              /* 4614 */
extern short ibmkeybd;              /* 4616 */
extern short inplay;                /* 4618 game takes the keyboard interrupt */
extern short displx, disprx;        /* 461C 461E screen left/right edge x */
extern short dispdx;                /* 4620 how far the screen moved this frame */
extern short dispinit;              /* 4628 redraw the ground */
extern OBJECTS *objects;            /* 462C object pool */
extern OBJECTS savepl[MAX_PLYR];    /* 462E initial plane state */
extern OBJECTS *objbot, *objtop;    /* 47D6 47D8 */
extern OBJECTS *objfree;            /* 47DA */
extern OBJECTS *deltop, *delbot;    /* 47DC 47DE objects to erase */
extern OBJECTS topobj, botobj;      /* 47E0 484A both ends of the x list */
extern OBJECTS *compnear[MAX_PLYR]; /* 48B4 enemy targeted by the computer plane */
extern short endsts[MAX_PLYR];      /* 48BC */
extern short endcount;              /* 48C4 */
extern short player;                /* 48C6 plane number of this station */
extern short currobx;               /* 48C8 number of the plane being moved */
extern short plyrplane;             /* 48CA current plane is the human's */
extern short compplane;             /* 48CC current plane is the computer's */
extern short goingsun;              /* 4B26 won, heading into the sunset */
extern short forcdisp;              /* 4B28 ground has changed */
extern const char *histin, *histout;/* 4B2A 4B2C -v -h */
extern unsigned short explseed;     /* 4B2E random seed */
extern volatile short ctlbrk1, ctlbrk2; /* 4B30 4B32 */
extern short multtick;              /* 4B34 */
extern short endstat;               /* 4B36 */
extern short maxcrash;              /* 4B38 */
extern short quitflg;               /* 4B46 */
extern short savescore;             /* 4F25 */
extern short nocrashes;             /* 4F27 out of lives (text instead of gauges) */
extern unsigned char ground[MAX_X + 16];  /* 5269 current ground height (slack for edge overflow) */

/* dots on the map (48CE, 6 bytes each) */
struct mapobj {
    short mo_clr;                   /* color before plotting + 1 (0 if not plotted) */
    short mo_x, mo_y;
};
extern struct mapobj mapobjs[MAX_OBJS];

/* ---- functions ------------------------------------------------------------- */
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
/* swgrph.c - the original's assembly drawing routines */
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
extern unsigned char cgascreen[0x10000];    /* B800 segment */
extern unsigned char dsimage[0x10000];      /* data segment imitation (8K buffer from 2604) */
/* swkeys.c - keyboard, joystick, record/playback */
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

/* ---- platform (sys_dos.c / test build) -------------------------------------- */
void sys_starttimer(void);               /* tick interrupt */
void sys_hookkbd(void);                 /* keyboard interrupt if IBM keyboard */
void sys_restoreints(void);
void sys_videomode(int mode);           /* 4, 6 = CGA, 3 = text */
int  sys_getvideomode(void);
int  sys_graphmode(void);               /* currently in graphics mode? */
void sys_textputc(int c);               /* to the text screen (messages after exit) */
const unsigned char *sys_font8x8(void); /* BIOS 8x8 font, 256 chars */
void sys_present(void);                 /* cgascreen[] to VGA */
void sys_idle(void);                    /* while waiting for a tick */
int  sys_kbhit(void);                   /* BIOS keyboard (non-IBM keyboard, menu) */
int  sys_getkey(void);
void sys_speaker(unsigned short divisor, int start);  /* start: also the mode byte and gate */
void sys_speakeroff(void);
unsigned short sys_readpit(void);
int  sys_joyaxis(int axis);
int  sys_joybuttons(void);
void sys_exit(int code);
extern volatile unsigned short kbdstate, kbdlatch1, kbdlatch2;  /* 0806 0808 080A */

#endif
