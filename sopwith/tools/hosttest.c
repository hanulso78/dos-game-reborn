/* ============================================================================
 *  hosttest.c  -  C 판을 PC 에서 돌려 원본(tools/emu.py)과 프레임마다 대조한다
 * ----------------------------------------------------------------------------
 *  tools/build_host.sh 로 만든다 (게임 소스를 -Dstatic= 으로 같이 컴파일해서
 *  모듈 안의 변수도 여기서 읽는다).
 *
 *      hosttest 기록.his 프레임수 출력.bin [게임 인자...]
 *
 *  규칙 (emu.py 와 같다)
 *      틱은 게임이 틱을 기다릴 때(sys_idle)만 하나씩 넣는다.
 *      자판, 조이스틱은 없다 - 키는 -v 기록에서만 온다.
 *      매 프레임 시작(주 루프가 틱을 다 기다린 뒤)에 상태 한 벌을 적는다.
 *      이 판은 주 루프 끝(sys_present)과 판 준비 직후(setjmp 뒤)에 적는데,
 *      그 사이에 바뀌는 것은 틱이 건드리는 소리 상태뿐이라 그것은 틱 뒤에 적는다.
 *
 *  한 프레임 기록 = 32비트 정수 배열 (tools/state.py 가 원본 쪽을 같은 순서로)
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sw.h"
#include "../swcomm.h"

/* ---- 모듈 안의 변수 (-Dstatic= 로 밖에서 보인다) ----------------------------- */
extern struct tone tones[MAX_TONES];
extern struct tone *toneact, *tonefree;
extern unsigned short soundtick, curtone, savetone, expltone, titltone;
extern short numexpls, sndtype, sndparm, rndidx, explpos, expline, expltick, exploct;
extern short titleplay, titlpos, titlline, titldur, titloct;
extern OBJECTS *sndobj, *lastsobj;
extern void (*tickfunc)(void);
extern void adjcont(void), tikshot(void);
extern short correction, homeflg, altadj, targfirst, targlast;
extern short cdist[3], ccrash[3], calt[3];
extern OBJECTS tempobj, shotobj, targobj;
extern unsigned char savegrnd[SCR_WDTH];

static const unsigned char *font;
static long frames, maxframes_run;
static FILE *out;
static int graph;
static unsigned char textout[4096];
static int ntext;

/* ---- 플랫폼 --------------------------------------------------------------- */
void intsoff(void) {}
void intson(void) {}
void sys_starttimer(void) {}
static int kbdhooked;
void sys_hookkbd(void) { kbdhooked = ibmkeybd; }
void sys_restoreints(void) {}
void sys_videomode(int mode)
{
    graph = mode == 4 || mode == 6;
    if (graph)
        biosreset();
}
int sys_getvideomode(void) { return 3; }
int sys_graphmode(void) { return graph; }
void sys_textputc(int c)
{
    if (ntext < (int)sizeof textout - 1)
        textout[ntext++] = (unsigned char)c;
}
const unsigned char *sys_font8x8(void) { return font; }
/* 시험 키 (SW_KEYS 파일: "프레임 down|up|bios 16진값") - emu.py 와 같은 자리에서 넣는다 */
static struct { long f; int kind; unsigned v; } keys[4096];
static int nkeys, kp;
static unsigned biosq[256];
static int nbq;

int sys_kbhit(void) { return nbq > 0; }
int sys_getkey(void)
{
    unsigned k;
    int i;

    if (!nbq)
        return 0;
    k = biosq[0];
    for (i = 1; i < nbq; ++i)
        biosq[i - 1] = biosq[i];
    --nbq;
    return (int)k;
}

static void loadkeys(void)
{
    FILE *f;
    char kind[16];
    long fr;
    unsigned v;

    if (!getenv("SW_KEYS") || (f = fopen(getenv("SW_KEYS"), "r")) == NULL)
        return;
    while (nkeys < 4096 && fscanf(f, "%ld %15s %x", &fr, kind, &v) == 3) {
        keys[nkeys].f = fr;
        keys[nkeys].kind = kind[0] == 'b' ? 2 : kind[0] == 'u' ? 1 : 0;
        keys[nkeys].v = v;
        ++nkeys;
    }
    fclose(f);
}

static void feedkeys(void)
{
    while (kp < nkeys && keys[kp].f <= frames) {
        if (keys[kp].kind == 2) {
            if (nbq < 256)
                biosq[nbq++] = keys[kp].v;
        } else if (kbdhooked)
            kbdisr((unsigned char)(keys[kp].v | (keys[kp].kind == 1 ? 0x80 : 0)));
        ++kp;
    }
}
void sys_speaker(unsigned short divisor, int start) { (void)divisor; (void)start; }
void sys_speakeroff(void) {}
unsigned short sys_readpit(void) { return 0x5A5A; }
int sys_joyaxis(int axis) { (void)axis; return 0; }   /* emu.py: PIT 가 멈춰 있어 0 */
int sys_joybuttons(void) { return 0xF0; }

static void dump(void);

void sys_exit(int code)
{
    fprintf(stderr, "exit %d after %ld frames: %.*s\n", code, frames, ntext, textout);
    if (out)
        fclose(out);
    exit(0);
}

void sys_idle(void)
{
    feedkeys();
    swtick();
}

void sys_present(void)
{
    dump();
}

/* ---- 캡처 ----------------------------------------------------------------- */
static unsigned rec[40000];
static int nrec;

static void put(unsigned v) { rec[nrec++] = v; }

static unsigned objref(const OBJECTS *p)
{
    if (!p)
        return 0;
    if (p >= objects && p < objects + MAX_OBJS)
        return 0x10000 + (unsigned)(p - objects);
    if (p == &topobj)
        return 0x20001;
    if (p == &botobj)
        return 0x20002;
    if (p >= savepl && p < savepl + MAX_PLYR)
        return 0x30000 + (unsigned)(p - savepl);
    return 0xDEAD0000;
}

static const struct { const void *p; unsigned n, orig; } syms[] = {
    { swplnsym, sizeof swplnsym, 0x169B }, { swhitsym, sizeof swhitsym, 0x1E9B },
    { swwinsym, sizeof swwinsym, 0x1F1B }, { swbmbsym, sizeof swbmbsym, 0x2091 },
    { swtrgsym, sizeof swtrgsym, 0x2111 }, { swhtrsym, sizeof swhtrsym, 0x2211 },
    { swexpsym, sizeof swexpsym, 0x2251 }, { swflksym, sizeof swflksym, 0x22D1 },
    { swbrdsym, sizeof swbrdsym, 0x2351 }, { swoxsym, sizeof swoxsym, 0x2355 },
};

static unsigned symref(const unsigned char *p)
{
    unsigned i;

    if ((uintptr_t)p < 0x100)
        return (unsigned)(uintptr_t)p;
    for (i = 0; i < sizeof syms / sizeof syms[0]; ++i)
        if (p >= (const unsigned char *)syms[i].p && p < (const unsigned char *)syms[i].p + syms[i].n)
            return syms[i].orig + (unsigned)(p - (const unsigned char *)syms[i].p);
    return 0xDEAD0000;
}

static const struct { const void *f; unsigned orig; } fns[] = {
    { (void *)dispplyr, 0x5747 }, { (void *)dispbomb, 0x5757 }, { (void *)dispexpl, 0x577F },
    { (void *)dispcomp, 0x57A3 }, { (void *)dispmult, 0x57B3 }, { (void *)disptarg, 0x57C3 },
    { (void *)dispflck, 0x57E4 }, { (void *)dispbird, 0x57EB },
    { (void *)moveplyr, 0x0DED }, { (void *)movecomp, 0x120F }, { (void *)moveshot, 0x1B1D },
    { (void *)movebomb, 0x1BBE }, { (void *)movetarg, 0x1DBE }, { (void *)moveexpl, 0x1EAE },
    { (void *)movesmok, 0x201C }, { (void *)moveflck, 0x2077 }, { (void *)movebird, 0x2153 },
    { (void *)moveox, 0x227D }, { (void *)movemult, 0x68EE },
    { (void *)adjcont, 0x26F4 }, { (void *)tikshot, 0x2722 },
};

static unsigned fnref(const void *f)
{
    unsigned i;

    if (!f)
        return 0;
    for (i = 0; i < sizeof fns / sizeof fns[0]; ++i)
        if (fns[i].f == f)
            return fns[i].orig;
    return 0xDEAD0000;
}

static unsigned toneref(const struct tone *t)
{
    if (!t)
        return 0;
    if (t == TONE_EXPL)
        return 1;
    if (t >= tones && t < tones + MAX_TONES)
        return 0x50000 + (unsigned)(t - tones);
    return 0xDEAD0000;
}

#define W(v)    put((unsigned)(unsigned short)(v))

/* 객체 하나 (원본 필드 순서 그대로 53 워드) */
static void putobj(const OBJECTS *ob)
{
    int i;

    W(ob->ob_state); W(ob->ob_x); W(ob->ob_y); W(ob->ob_dx); W(ob->ob_dy);
    W(ob->ob_angle); W(ob->ob_orient); W(ob->ob_speed); W(ob->ob_accel); W(ob->ob_flaps);
    put(ob->ob_firing != 0); W(ob->ob_score); W(ob->ob_rounds); W(ob->ob_hitcount);
    W(ob->ob_updcount); W(ob->ob_life); put(objref(ob->ob_owner)); W(ob->ob_symhgt);
    W(ob->ob_symwdt); W(ob->ob_bombing); W(ob->ob_bombs); W(ob->ob_clr); W(ob->ob_lx);
    W(ob->ob_ly); W(ob->ob_ldx); W(ob->ob_ldy); put(objref(ob->ob_next));
    put(objref(ob->ob_prev)); W(ob->ob_index); W(ob->ob_oldx); W(ob->ob_oldy);
    W(ob->ob_drawflg); W(ob->ob_delflg); put(symref(ob->ob_oldsym)); put(fnref((void *)ob->ob_drawf));
    put(fnref((void *)ob->ob_movef)); put(objref(ob->ob_xnext)); put(objref(ob->ob_xprev));
    W(ob->ob_crashcnt); put(symref(ob->ob_newsym)); W(ob->ob_bdelay); W(ob->ob_home);
    for (i = 0; i < 6; ++i)
        put(0);                     /* 안 쓰는 자리 - state.py 도 0 으로 */
    W(ob->ob_type); put(0); W(ob->ob_athome); put(toneref(ob->ob_tone));
    put(0);
}

static unsigned crc32(const unsigned char *p, long n)
{
    unsigned c = 0xFFFFFFFFu;
    int k;

    while (n-- > 0) {
        c ^= *p++;
        for (k = 0; k < 8; ++k)
            c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
    }
    return ~c;
}

static void dump(void)
{
    int i;

    ++frames;
    nrec = 0;
    /* 전역 (tools/state.py 의 GLOBALS 와 같은 순서) */
    W(playmode); W(gamecount); W(gamenum); W(gmaxspeed); W(gminspeed); W(targrnge);
    W(numtarg[0]); W(numtarg[1]); W(playerkeys); W(soundflg); W(displx); W(disprx);
    W(dispdx); W(dispinit); put(objref(objbot)); put(objref(objtop)); put(objref(objfree));
    put(objref(deltop)); put(objref(delbot));
    for (i = 0; i < MAX_PLYR; ++i)
        put(objref(compnear[i]));
    for (i = 0; i < MAX_PLYR; ++i)
        W(endsts[i]);
    W(endcount); W(player); W(currobx); W(plyrplane); W(compplane); W(goingsun);
    W(forcdisp); W(explseed); W(multtick); W(endstat); W(maxcrash); W(quitflg);
    W(savescore); W(nocrashes); put(objref(objsmax));
    for (i = 0; i < MAX_TARG; ++i)
        put(objref(targets[i]));
    for (i = 0; i < MAX_OBJS; ++i) {
        W(mapobjs[i].mo_clr); W(mapobjs[i].mo_x); W(mapobjs[i].mo_y);
    }
    W(topobj.ob_x); put(objref(topobj.ob_xnext)); put(objref(topobj.ob_next));
    W(botobj.ob_x); put(objref(botobj.ob_xprev)); put(objref(botobj.ob_prev));
    /* 소리 */
    W(sndtype); W(sndparm); put(objref(sndobj)); W(curtone); put(objref(lastsobj));
    put(fnref((void *)tickfunc)); put(toneref(toneact)); put(toneref(tonefree));
    W(numexpls); W(explpos); W(expline); W(expltone); W(expltick); W(exploct);
    W(rndidx);
    for (i = 0; i < MAX_TONES; ++i) {
        W(tones[i].tn_value); W(tones[i].tn_change);
        put(toneref(tones[i].tn_next)); put(toneref(tones[i].tn_prev));
    }
    /* 컴퓨터 조종사 */
    W(correction); W(homeflg); W(altadj); W(targfirst); W(targlast);
    for (i = 0; i < 3; ++i) {
        W(cdist[i]); W(ccrash[i]); W(calt[i]);
    }
    /* 객체 */
    for (i = 0; i < MAX_PLYR; ++i)
        putobj(&savepl[i]);
    for (i = 0; i < MAX_OBJS; ++i)
        putobj(&objects[i]);
    /* 메모리 */
    put(crc32(ground, MAX_X));
    put(crc32(cgascreen, 0x4000));
    put(crc32(dsimage + 0x2604, 0x2000));
    put(crc32(savegrnd, SCR_WDTH));

    fwrite(&nrec, sizeof nrec, 1, out);
    fwrite(rec, sizeof rec[0], nrec, out);
    if (getenv("SW_FULL") && frames == atol(getenv("SW_FULL"))) {
        FILE *f = fopen("host_mem.bin", "wb");
        fwrite(ground, 1, MAX_X, f);
        fwrite(cgascreen, 1, 0x4000, f);
        fwrite(dsimage + 0x2604, 1, 0x2000, f);
        fclose(f);
    }
    if (getenv("SW_POKE") && frames == atol(getenv("SW_POKE")))
        numtarg[1] = 1;             /* 시험: 이 프레임 뒤로 표적 하나만 남긴다 */
    if (frames >= maxframes_run)
        sys_exit(0);
}

int main(int argc, char **argv)
{
    static char *args[64];
    static unsigned char fontbuf[2048];
    FILE *f;
    int n = 0, i;

    if (argc < 4) {
        fprintf(stderr, "hosttest hist frames out.bin [args]\n");
        return 1;
    }
    f = fopen("test/font.bin", "rb");
    if (f) {
        fread(fontbuf, 1, sizeof fontbuf, f);
        fclose(f);
    }
    font = fontbuf;
    maxframes_run = atol(argv[2]);
    loadkeys();
    out = fopen(argv[3], "wb");
    args[n++] = "sopwith";
    if (argc > 4)
        for (i = 4; i < argc; ++i)
            args[n++] = argv[i];
    else {
        args[n++] = "-c";
        args[n++] = "-k";
        args[n++] = "-i";
    }
    args[n++] = "-v";
    args[n++] = argv[1];
    args[n] = NULL;
    return swmain(n, args);
}
