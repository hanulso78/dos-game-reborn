/* socsnd.h - remaster: PC speaker sound as AdLib VGM (SOUND.DAT) */
#ifndef SOCSND_H
#define SOCSND_H

extern int socsnd_on;
int socsnd_init(const char *fn);        /* 1 if AdLib + SOUND.DAT are present */
void socsnd_trigger(int ax, int si);    /* when the game starts a song (101a:02f0) */
void socsnd_tick(void);                 /* every 1/120 s */
void socsnd_stop(void);
void socsnd_kick(void);                 /* when the ball leaves the foot */
void socsnd_foul(void);                 /* when a referee call text appears */
void socsnd_restart(int type);          /* outdoor restart ball placement (corner/goal kick whistle, throw-in) */
void socsnd_game(int out);              /* at game start: 0 indoor, 1 outdoor (goal songs differ) */
extern int socsnd_hold;                 /* kickoff whistle: please freeze the screen this long (1/120 s units) */
int socsnd_pcm(void);                   /* Sound Blaster cheer is ready */
void socsnd_shutdown(void);

#endif
