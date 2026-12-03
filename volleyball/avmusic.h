/* avmusic.h - VGA 판 배경음악 (avmusic.c) */
#ifndef AVMUSIC_H
#define AVMUSIC_H

enum { MUS_NONE, MUS_TITLE, MUS_PLAY, MUS_WIN, MUS_COUNT };

void music_want(int which);
void music_mute(int on);
int  music_poll(void);
void music_off(void);
int  music_status(void);
#endif
