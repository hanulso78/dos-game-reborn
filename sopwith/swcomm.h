/* ============================================================================
 *  swcomm.h  -  multiplayer (network M, serial A)
 * ----------------------------------------------------------------------------
 *  The original's network version had several PCs exchange keys by reading and writing
 *  sectors of the same disk (shared drive) directly with int 13h (code 69A1..80BA), and the serial
 *  version used COM port interrupts (80BA..8E8A, 883B..8E8A).  Both are tied to hardware
 *  unavailable in today's DOSBox, so they were not ported to this version.
 *
 *  The original also has a "boot disk edition" path (data 0010 nonzero) that hides M and A.
 *  NETPLAY is set to 0 to take that path.  Places inside the game rules that branch on
 *  multiplayer (playmode == PLAYMULT ...) are kept as in the original.
 * ========================================================================== */
#ifndef SWCOMM_H
#define SWCOMM_H

#include "sw.h"

#define NETPLAY     0

extern unsigned char multbuff[512];     /* 25EF block exchanged ([0] = number of players) */

void multupdate(void);                  /* 71DE */
void asynupdate(void);                  /* 8257 */
unsigned short multkeys(OBJECTS *ob);   /* 7109 */
unsigned short asynkeys(OBJECTS *ob);   /* 81E9 */
void initmult(int reset, const char *devname);  /* 7D2E */
void initasyn(void);                    /* 82A7 */
void createmult(void);                  /* 7E8A */
void createasyn(void);                  /* 8370 */
const char *multclos(int update);       /* 7213 */
const char *asynclos(void);             /* 829A */
int  movemult(OBJECTS *ob);             /* 68EE (swmove.c) */

#endif
