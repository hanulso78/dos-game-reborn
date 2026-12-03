/* ============================================================================
 *  tp.h  -  Turbo Pascal Graph / Crt / Dos / System compatibility layer  (for DJGPP)
 * ----------------------------------------------------------------------------
 *  The original BONGBONG is a Turbo Pascal 16-bit real-mode program that drew the
 *  screen with BGI (CGA.BGI).  djgpp is 32-bit protected mode (DPMI) and cannot use BGI drivers,
 *  so only the Pascal runtime functions the game calls are reimplemented, with the same names and meaning.
 *
 *      Graph  ->  draws straight to VGA mode 13h (320x200x256).
 *                 Only the 4 CGA colors (0..3) are used, so only palette entries 0..3 are set to CGA palette 1.
 *      Crt    ->  keyboard via int 16h, sound via 8253 channel 2 + port 61h.
 *      Dos    ->  GetTime/SetTime do not touch the real clock; they are emulated with a
 *                 virtual clock based on uclock() (the original does SetTime(0,0,0,0) every second).
 *      System ->  text file reading (Assign/Reset/ReadChar/ReadInt/Readln/Close) and
 *                 GetMem/Halt.
 * ========================================================================== */
#ifndef TP_H
#define TP_H

#include <stdio.h>

typedef unsigned char byte;

/* ---- Turbo Pascal Graph (BGI) unit --------------------------------------- */
void  InitGraph(int *driver, int *mode, const char *path);
void  CloseGraph(void);
void  ClearDevice(void);
void  SetColor(int color);
void  SetLineStyle(int style, unsigned pattern, int thickness);
void  SetFillStyle(int pattern, int color);
void  SetTextJustify(int horiz, int vert);
void  SetTextStyle(int font, int direction, int size);
void  Bar(int x1, int y1, int x2, int y2);
void  Line(int x1, int y1, int x2, int y2);
void  Rectangle(int x1, int y1, int x2, int y2);
void  PutPixel(int x, int y, int color);
void  OutTextXY(int x, int y, const char *s);
int   ImageSize(int x1, int y1, int x2, int y2);
void  GetImage(int x1, int y1, int x2, int y2, void *buf);
void  PutImage(int x, int y, void *buf, int mode);
#define CopyPut  0
#define XORPut   1
#define TransPut 2      /* Not in original: color 0 is treated as transparent */

/* Not in original: with VGA 256 colors any palette entry can be set freely.
   r,g,b are 0..63 (VGA DAC values). */
void  SetPaletteEntry(int idx, int r, int g, int b);

/* Not in original: Korean font.  HSMALL.FNT (Johab 8/4/4) + ESMALL.FNT (Latin).
   Once loaded, OutTextXY takes UTF-8 strings as-is and draws Hangul.
   Line height 12 pixels, Latin width 6, Hangul width 12. */
int   LoadTextFonts(const char *hangul_fnt, const char *latin_fnt);
int   TextWidth(const char *s);      /* width in pixels */
void  OutTextScaled(int x, int y, const char *s, int sc);  /* enlarged by an integer factor */
#define TEXT_H 12

/* ---- Turbo Pascal Crt unit ----------------------------------------------- */
void  Sound(int hz);
/* Not in original: a sliding (falling/rising) tone.  Used for the "wheee~" when falling.
   Does not stall the game - FrameSync/Delay keep it sounding. */
void  SoundSlide(int hz_from, int hz_to, int ms);
void  SoundSlideStop(void);
int   SoundSlideBusy(void);

/* Not in original: AdLib (OPL2) VGM music playback.  Does not stall the game.
   VgmPlay returns 0 if there is no AdLib or the file is missing. */
int   VgmPlay(const char *fname);
void  VgmStop(void);
int   VgmBusy(void);
int   VgmIsPlaying(const char *fname);

/* Not in original: on exit, silence both the PC speaker and the OPL */
void  SoundShutdown(void);

/* Not in original: sound off switch (S key) */
void  SetSoundOn(int on);
int   GetSoundOn(void);

/* Not in original: plays a short jingle without stalling the game.
   The original played note by note with Sound + Delay, blocking key input meanwhile
   (the cause of the ~0.3 s hitch every time food is eaten).  This function only queues
   the notes and returns at once; each FrameSync/Delay call advances to the next note.
   While a jingle plays, Sound/NoSound are ignored (the jingle has priority). */
void  SoundJingle(const int *hz, int n, int ms_each);
void  SoundJingleStop(void);
int   SoundJingleBusy(void);
void  NoSound(void);
void  Delay(int ms);
char  ReadKey(void);
int   KeyPressed(void);

/* Not in original.  Locks the game loop to fps iterations per second so it runs
   at the same speed regardless of machine speed. */
void  FrameSync(int fps);
#define GAME_FPS 70

long  TicksMs(void);          /* milliseconds since program start */

/* ---- Not in original: back buffer + background page -----------------------
   Used only by the smooth-motion edition (bongbong_smooth.c).  After calling
   GfxOpenPages(), all drawing goes to a back buffer in RAM and GfxFlip() copies
   it to the screen in one go (removes flicker).
   In "static" mode, drawing goes to both the back buffer and the background page.  If only
   moving things are drawn with static mode off, the background page always keeps
   "the screen without moving things", so GfxRestoreRect can erase sprite trails. */
int   GfxOpenPages(void);     /* 0 = out of memory (then draw directly as before) */
void  GfxClosePages(void);
int   GfxPaged(void);
void  GfxStatic(int on);      /* 1 = also draw to the background page */
void  GfxRestoreRect(int x, int y, int w, int h);   /* background -> back buffer */
void  GfxFlip(void);          /* back buffer -> screen */

/* ---- Turbo Pascal System / Dos units ------------------------------------- */
typedef struct {                 /* corresponds to a Pascal text file variable */
    FILE *fp;
    char  name[80];
} FILE_T;

void  Assign(FILE_T *f, const char *name);
void  Reset(FILE_T *f);
int   ResetTry(FILE_T *f);   /* Not in original: returns 0 instead of halting if missing */
void  Close(FILE_T *f);
char  ReadChar(FILE_T *f);
char  PeekChar(FILE_T *f);   /* Not in original: looks at the next char without consuming it */
int   ReadInt(FILE_T *f);
void  Readln(FILE_T *f);
void  GetMem(void **p, int size);
void  Str(long value, int width, char *result);   /* Pascal Str(value:width, result) */
void  Delete(char *s, int index, int count);      /* Pascal Delete(s, index, count) - index is 1-based */
void  GetTime(int *h, int *m, int *s, int *s100);
void  SetTime(int h, int m, int s, int s100);
void  Halt(int code);

#endif /* TP_H */
