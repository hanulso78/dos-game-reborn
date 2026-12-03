/* ============================================================================
 *  swtext.h  -  개선판(SOPVGA.EXE)이 게임 흐름을 알 수 있게 하는 자리
 *  원판(SOPWITH.EXE)에서는 아무것도 하지 않는다.
 * ========================================================================== */
#ifndef SWTEXT_H
#define SWTEXT_H

#ifdef SWVGA
#include "swvga.h"
#define VGA_TITLE()         vga_title()
#define VGA_MENU(n)         vga_menu(n)
#define VGA_GAMESTART()     vga_gamestart()
#define VGA_ALLOC(ob)       vga_alloc((ob)->ob_index)
#define VGA_MUSIC(on)       opl_music(on)
#define VGA_OPLMUSIC()      opl_playing()
#else
#define VGA_TITLE()         ((void)0)
#define VGA_MENU(n)         ((void)0)
#define VGA_GAMESTART()     ((void)0)
#define VGA_ALLOC(ob)       ((void)0)
#define VGA_MUSIC(on)       ((void)0)
#define VGA_OPLMUSIC()      0
#endif

#endif
