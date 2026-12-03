/* col256.h - Enhanced 256 colors (col256.c) */
#ifndef COL256_H
#define COL256_H

extern uint8_t pal256[256][3];          /* 0..63 */
extern int theme_room;                  /* room currently drawn on screen (color theme) */
extern short col256_lx[200], col256_rx[200];   /* line spans painted by col256_compose */
#define COL_SPRITE  144                 /* from 144 on: colors newly painted from sprites */
extern uint8_t theme_tab[200][16];      /* [line][ (x&3)*4 + original color ] -> palette index */
void col256_theme_refresh(void);
extern uint8_t cga_remaster[16][3];

/* In-between frame sprites ("TWEN" after ALLEY256.SPR): shown in between when the original sprite from is followed by to */
typedef struct {
    uint16_t from, to;
    uint8_t w, h;
    uint8_t *pix;               /* palette index, 0 = transparent */
} tween_t;
#define MAX_TWEENS 64
extern tween_t tweens[MAX_TWEENS];
extern int tween_count;
const tween_t *tween_find(uint16_t from, uint16_t to);

int col256_load(const char *fn);        /* 1 = loaded */
void col256_update_cga(void);           /* when port 3D9h changes */
void col256_compose(uint8_t *frame);    /* 320x200 color indices */
uint8_t col256_nearest(int r, int g, int b);   /* 0..63 components */

#endif
