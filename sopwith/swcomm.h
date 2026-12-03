/* ============================================================================
 *  swcomm.h  -  여럿이 하기 (네트워크 M, 직렬선 A)
 * ----------------------------------------------------------------------------
 *  원본의 네트워크 판은 여러 PC 가 같은 디스크(공유 드라이브)의 섹터를 int 13h
 *  로 직접 읽고 쓰며 키를 주고받았고(코드 69A1..80BA), 직렬선 판은 COM 포트
 *  인터럽트로 주고받았다(80BA..8E8A, 883B..8E8A).  둘 다 오늘의 도스박스에서
 *  쓸 수 없는 하드웨어에 매여 있어 이 판에는 옮기지 않았다.
 *
 *  원본에도 "부팅 디스크 판"(데이터 0010 이 0 이 아님)이 M, A 를 감추는 길이
 *  있다.  NETPLAY 를 0 으로 두어 그 길을 탄다.  게임 규칙 안에서 여럿이 판을
 *  가르는 곳(playmode == PLAYMULT ...)은 원본대로 남겨 두었다.
 * ========================================================================== */
#ifndef SWCOMM_H
#define SWCOMM_H

#include "sw.h"

#define NETPLAY     0

extern unsigned char multbuff[512];     /* 25EF 주고받는 블록 ([0] = 사람 수) */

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
