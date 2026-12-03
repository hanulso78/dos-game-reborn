/* ttvars.h - tools/asm2c.py 가 names.txt 에서 만든다 (손대지 말 것)
 *  원본 변수와 표의 이름 = 그 세그먼트 안의 오프셋.  RB(DS_, player_pos) 처럼 쓴다. */
#ifndef TTVARS_H
#define TTVARS_H

/* 세그먼트 (SEG(x) 의 x) */
#define SEG_CMDL                     0x0005
#define SEG_DATA                     0x000d
#define SEG_CODE                     0x0815

/* 자료 세그먼트 000D (DS) */
#define tile_blank                   0x003f   /* 8x8 칸 그림 여덟 개 (003F..00BF) */
#define tile_table                   0x00cf   /* 칸 그림 자리표 (그리기용) */
#define tile_table_erase             0x00df   /* 지우개표 (모두 빈 칸) */
#define tile_flip                    0x00ef   /* 그릴 차례인지 지울 차례인지 */
#define tile_sets                    0x00f2   /* 위 두 표의 자리 */
#define screen_buf                   0x01f2   /* 그림판 16000 바이트 (CGA 320x200, 한 줄 80 바이트) */
#define rng_state                    0x4238
#define counter                      0x4295
#define file_handle                  0x45ba
#define read_buf                     0x45bc
#define key_table                    0x5c76
#define key_jump                     0x5c8d
#define bkgr_names                   0x5d89
#define bkgr_segs                    0x5d9b   /* 배경 그림을 넣어 둔 자리(세그먼트) 아홉 개 */
#define bkgr_count                   0x5dad
#define speed_ticks                  0x5dec   /* 기계 속도 (기다림 셈) */

#endif
