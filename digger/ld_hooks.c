/* ld_hooks.c - 로더가 게임에 걸어 둔 인터럽트 처리 (원본 로더 0630:0090.., 0744:06BF..)
 *   int 61  새 판마다 "Level n" 표시, 바탕색 (0744:06BF)
 *   int 63  타이틀: 판 번호 되돌림 (0744:07C0)
 *   int 65  자판: Ctrl/Alt, ESC(도스로) F10(로더로) Ctrl+Alt+Del, F5 -> ESC, F2/F3/F4 빠르기 (0630:0090)
 *   int 66  틀마다 빠르기 늦추기 (0630:01CE)
 *   int F1  보너스 때 바탕 번쩍임, int F3 바탕 되돌림 (0744:0809, 0744:0885)
 */
#include <setjmp.h>
#include "dig.h"
#include "game.h"
#include "sys.h"
#include "ld.h"
#include "bgi.h"
#ifdef DIGVGA
#include "vga.h"
#endif

jmp_buf ld_jmp;
volatile int ld_quit = -1;
static int ld_level = -1, ld_flash, ld_ctrl, ld_alt;
static int speed_start;

void ld_int61(void)
{
    ld_flash = 0;
    ld_level++;
    ld_leveltext(ld_level);
    sys_int10_palette(0, 0x10);
}

/* 0744:06BF 의 글자: "Level n" (판 1..8), 9 판부터 "Extended play" */
static char lvdigit[2];                 /* 1c34:0024 */

void ld_leveltext(int level)
{
    if ((unsigned)level <= 7) {
        setcolor(0);
        outtextxy(0x104, 0, lvdigit);
        setcolor(3);
        outtextxy(0xdc, 0, "Level ");
        lvdigit[0] = '1' + level;
        outtextxy(0x104, 0, lvdigit);
    } else if (level == 8) {
        setcolor(0);
        outtextxy(0x104, 0, lvdigit);
        outtextxy(0xdc, 0, "Level");
        setcolor(3);
        outtextxy(0xdc, 0, "Extended play");
    }
#ifdef DIGVGA
    if (g_nplayers == 1)
        vga_leveltext(level);
#endif
}

void ld_int63(void)
{
    ld_level = -1;
    ld_flash = 0;
    sys_int10_palette(0, 0x10);
}

void ld_intf1(void)
{
    ld_flash++;
    if (ld_flash == 1)
        sys_int10_palette(0, 0x11);
    else if (ld_flash == 20) {
        sys_int10_palette(0, 0x10);
        ld_flash = 0;
    }
}

void ld_intf3(void)
{
    ld_flash = 0;
    sys_int10_palette(0, 0x10);
}

void ld_setspeed(int x10)
{
    speed_x10 = speed_start = x10;
    speed_extra_ms = 0;
}

u8 ld_int65(u8 sc, int *n)
{
    *n = 0x15;
    switch (sc) {
    case 0x1d: case 0xe0: ld_ctrl = 1; break;
    case 0x38: ld_alt = 1; break;
    case 0x9d: ld_ctrl = 0; break;
    case 0xb8: ld_alt = 0; break;
    case 0x01:                              /* ESC: 도스로 */
        ld_quit = LD_TODOS;
        return 0xff;
    case 0x53:
        if (ld_ctrl && ld_alt) {
            ld_ctrl = ld_alt = 0;
            ld_quit = LD_REBOOT;
            return 0xff;
        }
        break;
    case 0x44:                              /* F10: 로더로 */
        ld_quit = LD_TOLOADER;
        return 0xff;
    case 0x3f:                              /* F5 -> ESC (한 사람 / 두 사람) */
        g_scancode = 1;
        return 1;
    case 0x3e:                              /* F4: 빠르게 */
        if (speed_extra_ms > 0)
            speed_extra_ms -= 5;
        else if (speed_x10 < 60)
            speed_x10++;
        break;
    case 0x3c:                              /* F2: 느리게 */
        if (speed_x10 > speed_start)
            speed_x10--;
        else if (speed_extra_ms < 200)
            speed_extra_ms += 5;
        break;
    case 0x3d:                              /* F3: 처음 빠르기 */
        speed_x10 = speed_start;
        speed_extra_ms = 0;
        break;
    }
    return sc;
}

u8 ld_int66(u8 al)
{
    return al;
}

void ld_poll(void)
{
    if (ld_quit >= 0)
        longjmp(ld_jmp, 1);
}
