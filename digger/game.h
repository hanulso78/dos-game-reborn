/* game.h - functions called between game modules */
#ifndef GAME_H
#define GAME_H
#include "dig.h"

static inline i16 abs16(i16 v) { return v < 0 ? -v : v; }    /* 0227 */

/* draw.c */
void outchar(int c, i16 x, i16 y, int col);
void outtext(u16 s, i16 x, i16 y, int col);
void writenum(i16 n, i16 x, i16 y, i16 w, int col);
void writelong(i32 n, i16 x, i16 y, i16 w, int col);
i16  randno(i16 n);
void drawtitle(void);
void createsprites(void);
void initsprites(void);
i16  drawmon(i16 n, i16 nob, i16 dir, i16 x, i16 y);
i16  drawmondie(i16 n, i16 nob, i16 dir, i16 x, i16 y);
i16  drawgold(i16 n, i16 t, i16 x, i16 y);
void drawlife(i16 t, i16 x, i16 y);
void drawemerald(i16 x, i16 y);
void eraseemerald(i16 x, i16 y);
void eatright(i16 x, i16 y);
void eatleft(i16 x, i16 y);
void eatup(i16 x, i16 y);
void eatdown(i16 x, i16 y);
void eatbagdown(i16 x, i16 y);
void eatbagland(i16 x, i16 y);
void drawbackg(i16 lev);
i16  drawfire(i16 x, i16 y, i16 t);
void drawbonus(i16 x, i16 y);
i16  drawdigger(i16 dir, i16 x, i16 y, i16 f);

/* monster.c */
void initmonsters(void);
void erasemonsters(void);
void monsterupdate(void);
void mongold_turn(i16 h);
void killmon(int n);
void squashmonsters(i16 bag, i16 bits);
i16  killmonsters(i16 bits);
void squashmonster(int n, i16 death, i16 bag);
i16  monleft(void);
i16  nmononscr(void);
void incmont(i16 n);
void setmongotgold(void);

/* bags.c */
void initbags(void);
void drawbags(void);
void cleanupbags(void);
void removebag(i16 n);
i16  bagmove(i16 n, i16 dir);
void dobags(void);
i16  pushbags(i16 dir, i16 bits);
i16  pushudbags(i16 bits);
i16  bagy(i16 n);
i16  getbagdir(i16 n);
i16  bagbits(void);
void removebags(i16 bits);
i16  getnmovingbags(void);

/* digger.c */
void initdigger(void);
void erasedigger(void);
void clearfire(void);
void dodigger(void);
void createbonus(void);
void initbonusmode(void);
void endbonusmode(void);
void erasebonus(void);
void scoreeatm(void);
i16  bonusmode(void);
i16  reversedir(i16 d);
i16  checkdiggerunderbag(i16 h, i16 v);
i16  diggerx(void);
i16  diggery(void);
i16  digalive(void);
void killdigger(i16 stage, i16 bag);
void digresetwait(void);
void makeemfield(void);
void drawemeralds(void);
i16  hitemerald(i16 x, i16 y, i16 rx, i16 ry, i16 dir);
i16  countem(void);
void killemerald(i16 x, i16 y);

/* input.c */
void detectjoy(void);
void readdir(void);
i16  checkstart(void);
i16  getdir(void);
i16  getfirepflag(void);

/* scores.c */
void drawscores(void);
void loadscores(void);
void initscores(void);
void flashyscore(int col);
void addscore(i16 n);
void writecurscore(void);
void drawlives(void);
void drawplayers(void);
void showtable(void);
void flashywait(i16 n);
void endofgame(void);
void scorekill(void);
void scoreemerald(void);
void scoreoctave(void);
void scoregold(void);
void scorebonus(void);

/* field.c */
void makefield(void);
void drawstatics(void);
void savefield(void);
void eatfieldat(i16 x, i16 y, i16 dir);
i16  getfield(i16 x, i16 y);

/* sound.c */
void sound_setfreq(u16 f);
void sound_setfreq_on(u16 f);
void soundoff_(void);
void sound_settimer(void);
void sound_restoretimer(void);
void soundinit(void);
void soundfall(void);
void soundfalloff(void);
void soundbreak(void);
void soundwobble(void);
void soundwobbleoff(void);
void soundfire(void);
void soundfireoff(void);
void soundexplode(void);
void soundbonus(void);
void soundbonusoff(void);
void soundem(void);
void soundemerald(i16 emocttime);
void soundgold(void);
void soundeatm(void);
void soundddie(void);
void soundlife(void);
void musicoff(void);
void music(i16 tune);
void soundstop(void);
void soundpauseon(void);
void soundpauseoff(void);
void soundint(void);
void timer_isr(void);
void soundlevdone(void);

/* main.c */
i16  getlevch(i16 x, i16 y, i16 lev);
i16  digitval(i16 c);
i16  scan2ascii(i16 sc);
void incpenalty(void);
void cleartop(void);
i16  getlevel(void);
i16  levof10(void);
i16  levplan(void);
i16  getlives(i16 p);
void addlife(i16 p);
void setdead(i16 v);
i16  curplayer(void);
i16  nplayers(void);
void game_main(void);
void strcpy_ds(u16 d, u16 s);
void strcat_ds(u16 d, u16 s);
void strcat_dsc(u16 d, const char *s);
void utoa16(char *buf, i16 n);
i32  lmul(i32 a, i32 b);

/* platform */
void sys_idle(void);           /* inside waiting loops (interrupt emulation, test build key injection) */
void sys_delay_loop(int n);    /* empty loop inside original 66E1 (n times) */
void sys_pulse(u16 n);         /* speaker pulse width (loop n) */
#endif
