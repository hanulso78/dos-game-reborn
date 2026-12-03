/* ============================================================================
 *  title.c  -  title picture, credits screen, first menu   (original 0000:34AB)
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>

#include "kv.h"

/* ---------------------------------------------------------------------------
 *  originally 0000:34AB
 *  Reads kings-v.ifm (16384 bytes = CGA video memory dump) and shows the title,
 *  reads record 0 of kings-v.dat (room count per stage), scrolls the credits up with BIOS scrolling,
 *  then runs the menu.  Returns on '1' or '3' (choose starting stage).
 * ------------------------------------------------------------------------- */
void title_and_menu(void)
{
    static uint8_t ifm[CGA_MEM_SIZE];
    FILE *f;
    uint8_t c, hi;

    f = fopen("kings-v.ifm", "rb");
    if (f == NULL) {
        printf("!! Cannot find \"kings-v.ifm\" file.\n");
        system_shutdown();
        exit(0);
    }
    fread(ifm, 1, CGA_MEM_SIZE, f);
    fclose(f);

    /* 351C: here the original quit with DetectGraph if not CGA/MCGA/EGA/VGA */

    f = fopen("kings-v.dat", "rb");             /* {$I-} - continue even if missing */
    if (f) {
        fread(rooms, 1, ROOM_SIZE, f);
        fclose(f);
    }

    graph_init();                               /* InitGraph(CGA, CGAHi) */
    music_play(SONG_TITLE);                     /* (KVVGA) */
    graph_from_cga(ifm, CGA_MEM_SIZE);          /* Move(ifm, Mem[$B800:0], $4000) */
    crt_delay(3000);

    /* 35CC: credits, scrolling up one line (8 pixels) at a time */
    FOR_TO(scratch, 1, 25) {
        graph_bios_scroll_up(1, 0, 0, 24, 79, 0);
#ifdef KVVGA
        /* (KVVGA) scroll one line earlier to pull it up, and add the 256-color version's author at the bottom */
        switch (scratch) {
        case 5:  draw_text(10, 18, "staff");                          break;
        case 8:  draw_text(0, 18, "art design and main programmer");  break;
        case 10: draw_text(16, 18, "Oh Jeon Seok ");                  break;
        case 13: draw_text(0, 18, "technical assistant");             break;
        case 15: draw_text(16, 18, "Kim Hea Jin    ");                break;
        case 18: draw_text(0, 18, "game designer");                   break;
        case 20: draw_text(16, 18, "Kyeong yeol  ");                  break;
        case 23: draw_text(0, 18, "vga remaster");                    break;
        case 25: draw_text(16, 18, "Min In Hak");
                 crt_delay(2000);                                     break;
        }
#else
        switch (scratch) {
        case 6:  draw_text(10, 18, "staff");                          break;
        case 9:  draw_text(0, 18, "art design and main programmer");  break;
        case 11: draw_text(16, 18, "Oh Jeon Seok ");                  break;
        case 14: draw_text(0, 18, "technical assistant");             break;
        case 16: draw_text(16, 18, "Kim Hea Jin    ");                break;
        case 19: draw_text(0, 18, "game designer");                   break;
        case 21: draw_text(16, 18, "Kyeong yeol  ");                  break;
        case 25: crt_delay(2000);                                     break;
        }
#endif
        crt_delay(100);
    }
    FOR_TO(loop_i, 1, 25) {
        graph_bios_scroll_up(1, 0, 0, 24, 79, 0);
        crt_delay(100);
    }

    /* 3718: menu */
    do {
        graph_clear_device();
        stage = 1;
        draw_text(7, 6,  "1  game start");
        draw_text(7, 8,  "2  stage edit");
        draw_text(7, 10, "3  stage load");
        draw_text(7, 12, "4  exit to dos");
        last_key = crt_readkey();

        if (last_key == '2')
            stage_editor();

        if (last_key == '3') {
            char digit[2] = { 0, 0 };

            graph_clear_device();
            graph_set_color(15);
            draw_text(5, 2, "stage");
            graph_rectangle(0, 0, 0x27F, 0xC7);
            for (;;) {
                scratch = 11;                   /* input field */
                stage = 0;
                do {
                    c = crt_readkey();
                    if (c >= '0' && c <= '9') {
                        digit[0] = (char)c;
                        draw_text(scratch, 2, digit);
                        scratch++;
                        stage = (uint8_t)(stage * 10 + c - '0');
                    }
                    if (c == 8 && scratch > 11) {           /* Backspace */
                        scratch--;
                        graph_set_color(0);
                        /* 3831: truncated to a byte, so from the second digit on not a single line is cleared (as in the original) */
                        hi = (uint8_t)(scratch * 20 + 20);
                        FOR_TO(loop_j, (uint8_t)(scratch * 20), hi)
                            graph_line(loop_j, 20, loop_j, 30);
                        graph_set_color(15);
                        stage /= 10;
                    }
                } while (c != 13);

                /* 389A: OK if it is 1 or the previous stage exists */
                if (stage >= 1 && (stage <= 1 ||
                    (STAGE_ROOMS(stage - 1) >= 1 && STAGE_ROOMS(stage - 1) <= 9)))
                    break;

                graph_set_color(0);
                FOR_TO(old_x, 200, 400)
                    graph_line(old_x, 20, old_x, 30);
                graph_set_color(15);
            }
        }

        if (last_key == '4') {
            crt_nosound();
            graph_close();
            system_shutdown();
            exit(0);
        }
    } while (last_key != '1' && last_key != '3');
}
