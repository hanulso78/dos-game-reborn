/* skbvars.h - tools/asm2c.py 가 names.txt 에서 만든다 (손대지 말 것)
 *  원본 변수와 표의 이름 = 그 세그먼트 안의 오프셋.  RB(DS_, player_pos) 처럼 쓴다. */
#ifndef SKBVARS_H
#define SKBVARS_H

/* 세그먼트 (SEG(x) 의 x) */
#define SEG_CODE                     0x0000
#define SEG_DATA                     0x0a39
#define SEG_ELEV_GFX                 0x180c
#define SEG_LOBBY_GFX                0x2703
#define SEG_HUD_GFX                  0x2ca1
#define SEG_PLAYERS                  0x2cec

/* 자료 세그먼트 0A39 (DS) */
#define dos_input_char               0x021b   /* byte, INT21h AH=0Ah 버퍼(0x219: 최대 길이, 0x21a: 입력 수)의 첫 입력 문자. 시스템(c/t)과 입력 장치(j/k) 질문 응답 */
#define data_drive                   0x021d   /* byte, 데이터가 있는 DOS 드라이브 번호 */
#define video_type                   0x021e   /* byte 'c' CGA / 't' Tandy */
#define ed_map_nonempty              0x0220   /* byte: 1 if the edited map has content/was loaded, 0 after new */
#define statusbar_pass               0x0221   /* byte */
#define play_flag                    0x0222   /* byte: cleared before test play and on menu exit */
#define draw_to_bg                   0x0223   /* byte: f_47d5 target (0=back buffer 0x17ea, else 0x58cc+4) */
#define ed_backup_pending            0x0224   /* byte: 1 = map at 0x566a+2 must be restored (after test play) */
#define custom_level                 0x0225   /* byte 1=편집 레벨: 상태바/시계/기록 없음 */
#define joy_delay                    0x0226   /* byte: tick delay for f_1166 in joystick polling (5, 9 on save icon) */
#define joy_param                    0x0227   /* byte: parameter for f_1194 (6) */
#define goal_count                   0x0228   /* byte, number of goals (recounted by f_47d5) */
#define box_count                    0x0229   /* byte, number of boxes */
#define boxes_on_goals               0x022a   /* byte, win when == goal_count == box_count */
#define ed_cur_col                   0x022b   /* byte: editor cursor column 0..18 */
#define ed_cur_row                   0x022c   /* byte: editor cursor row 0..15 */
#define ed_tool                      0x022d   /* byte: editor tool 1=wall 2=box(0x14) 3=goal */
#define elev_sel_btn                 0x022e   /* 조이스틱 커서 버튼 ID */
#define title_spr_ofs                0x0233   /* word */
#define cur_level                    0x0235   /* byte: current level number (edit slot 51..100) */
#define elev_last_digit              0x0236   /* 마지막 숫자 */
#define back_to_lobby                0x023a   /* 쓰기만 함 */
#define floor_ind_addr               0x023b   /* 층 표시기 백버퍼 주소 */
#define spr_rows                     0x023d   /* word, rows for f_4b61 */
#define spr_bytes                    0x023f   /* word, bytes per row for f_4b61 */
#define spr_src_skip                 0x0241   /* word, extra source bytes skipped per row */
#define spr_plane_ofs                0x0243   /* word, offset from mask plane to image plane */
#define lvl_half_ofs                 0x0245   /* word: 0 or 0x132, which level inside 2-level file */
#define ed_cur_addr                  0x0247   /* word: cursor back-buffer address */
#define ed_cur_addr_save             0x0249   /* word: saved during test play */
#define ed_cur_col_save              0x024b   /* byte */
#define ed_cur_row_save              0x024c   /* byte */
#define dlg_sel                      0x024d   /* word: back-buffer offset of selected dialog button */
#define dlg_number                   0x024f   /* byte: typed level number */
#define ed_cur_cell                  0x0250   /* word: cursor cell index = player start */
#define ed_cur_cell_save             0x0252   /* word */
#define player_pos                   0x0254   /* word: player start cell index */
#define man_bg_ofs                   0x0256   /* word */
#define spr_dest                     0x0258   /* word */
#define lobby_man_ofs                0x025a   /* word */
#define lobby_man_addr               0x025c   /* word */
#define elev_man_ofs                 0x025e   /* word */
#define elev_man_addr                0x0260   /* word */
#define elev_man_col                 0x0264   /* 엘리베이터 사람 열 / 걷기 나머지 */
#define dlg_btn_left                 0x0266   /* word: offset of left (OK/yes) button */
#define dlg_btn_right                0x0268   /* word: offset of right (no/clear) button */
#define joy_center_x                 0x026a   /* word */
#define joy_center_y                 0x026c   /* word */
#define door_ofs                     0x026e   /* word */
#define door_addr                    0x0270   /* word, 현재 문 절대 주소 */
#define walk_tbl                     0x0272   /* word */
#define walk_final_step              0x0274   /* word */
#define walk_step                    0x0276   /* word */
#define walk_count                   0x0278   /* word */
#define lobby_exit_flag              0x027a   /* byte */
#define ed_exit_flag                 0x027b   /* byte: 1 = leave editor after icon menu */
#define title_start_flag             0x027d   /* byte */
#define tournament_mode              0x027e   /* byte */
#define resume_flag                  0x027f   /* byte */
#define time_over                    0x0280   /* byte, 1 = tournament time expired */
#define level_solved                 0x0281   /* byte: set to 1 by game loop when solved */
#define file_handle                  0x0282   /* word: DOS file handle scratch */
#define play_door_addr               0x0284   /* word */
#define travel_floors                0x0286   /* 이동할 층 수 */
#define travel_down                  0x0287   /* 1=내려감 */
#define ind_tens                     0x0288   /* 층 표시 십의 자리 */
#define ind_units                    0x0289   /* 층 표시 일의 자리 */
#define dlg_digits                   0x028e   /* byte: number of digits typed */
#define moves                        0x028f   /* word, max 9999 */
#define pushes                       0x0291   /* word, max 9999 */
#define score                        0x0293   /* word */
#define time_hours                   0x0295   /* byte */
#define time_minutes                 0x0296   /* byte */
#define time_seconds                 0x0297   /* byte */
#define tabl_names                   0x02a6   /* 8-byte file names tabl012..tab4950 */
#define edt_stat                     0x036e   /* 49 bytes: per user level 51..99, 1 = verified solvable */
#define move_records                 0x039f   /* start of move record table (follows edt_stat) */
#define best_pushes                  0x0465   /* word[99] */
#define best_time                    0x052b   /* byte[99][3] */
#define top_scores                   0x0654   /* word[99][3] */
#define top_names                    0x08a6   /* byte[99][3][10] */
#define tourn_time_limit             0x0d25   /* byte, minutes */
#define sector_buf                   0x1440   /* 512바이트 */
#define fname_edt_stat               0x1640   /* "edt_stat" 파일 이름 */
#define fname_move                   0x1649   /* "move" 파일 이름 (최소 이동 기록) */
#define fname_push                   0x164e   /* "push" 파일 이름 (최소 밀기 기록) */
#define fname_time                   0x1653   /* "time" 파일 이름 (최단 시간 기록) */
#define fname_score                  0x1658   /* "score" 파일 이름 (최고 점수 기록) */
#define fname_names                  0x165e   /* "names" 파일 이름 (기록 보유자 이름) */
#define fname_single                 0x1664   /* "single" */
#define edt_names                    0x166b   /* 8-byte file names edt5152..ed99100 */
#define tile_sprite_tab              0x1787   /* word[5]: floor, wall, box, goal, box-on-goal sprites (24x16, mask 0x60 + image) */
#define elev_nav_tbl                 0x17a9   /* 조이스틱 버튼 탐색표 13x5 */
#define backbuf                      0x17ea   /* 16000바이트 선형 CGA */
#define level_rec                    0x566a   /* 306 bytes: word player pos + 19x16 map (load/save record, map backup) */
#define level_map                    0x579c   /* 19x16 bytes: 0 floor,1 wall,3 goal,0x14 box,0x17 box on goal */
#define bg_buffer                    0x58cc   /* 16000-byte background / load area */
#define rect_save                    0x9364   /* 924 bytes: f_10af/f_10d2 save area (0x58cc+0x3a98) */
#define floor_ind_img                0x9750   /* 층 표시 6x8 이미지 */
#define ed_under_cursor              0x9780   /* 커서 아래 6x16 저장 */
#define ed_under_cursor2             0x97e0   /* 커서 아래 6x16 저장 (배치 후) */
#define player_names                 0x9840   /* 4 x 10 bytes, scan codes */
#define tour_file_buf                0x9868   /* 0xD4 bytes */
#define lvl_file_buf                 0x992b   /* 612 bytes: 2-level file buffer */
#define blocked_right                0x9b90   /* byte */
#define blocked_left                 0x9b91   /* byte */
#define blocked_up                   0x9b92   /* byte */
#define blocked_down                 0x9b93   /* byte */
#define move_dir                     0x9b94   /* byte 1 R,2 L,3 U,4 D */
#define pushing                      0x9b95   /* byte */
#define pause_quit                   0x9b96   /* byte, set by pause screen to leave level */
#define sound_off                    0x9b97   /* byte, F2 toggle */
#define blit_dcol                    0x9b98   /* byte */
#define blit_drow                    0x9b99   /* byte */
#define step_click_toggle            0x9b9a   /* byte */
#define idle_chime_min               0x9b9b   /* byte */
#define idle_chime_sec               0x9b9c   /* byte */
#define row_scr_ofs_tab              0x9b9d   /* word[16], back-buffer offset of each map row's sprite top */
#define anim_frame                   0x9bbf   /* word */
#define bg_player_scr                0x9bc1   /* word, player address in 0x58CC background buffer */
#define anim_frames_left             0x9bc3   /* word */
#define anim_phases_left             0x9bc5   /* word */
#define anim_box_ofs                 0x9bc7   /* word */
#define anim_vstep                   0x9bc9   /* word, 0xF0 (3 scanlines) */
#define blit_src                     0x9bcb   /* word */
#define tune_tempo                   0x9bd9   /* word */
#define tune_note_on_len             0x9bdb   /* word, play_tune 에서 음을 울리는 지연 길이 (= 음 길이 x 게이트 / 256) */
#define tune_note_off_len            0x9bdd   /* word, play_tune 에서 음 사이 쉼 (= 음 길이 - tune_note_on_len) */
#define note_freqs                   0x9bdf   /* word[12] */
#define win_tune                     0x9bf7   /* 승리 곡 스크립트 */
#define player_facing                0x9c6c   /* byte 0 R,2 L,4 U,6 D */
#define undo_buf                     0x9c81   /* 18 bytes */
#define player_sprites               0x9ca2   /* word[12] */
#define spr_walk_tab                 0x9caa   /* word[4] x4 dirs walk frames (32x16) */
#define spr_push_tab                 0x9cca   /* word[4] x4 dirs push frames */
#define spr_box_h                    0x9cea   /* word[4] sliding box frames */
#define spr_box_on_goal              0x9dc0   /* 24x16 box-on-goal sprite */
#define ed_cursor_spr                0xdc60   /* 편집기 커서 스프라이트 */
#define fname_tour                   0xdd20   /* "tour" */
#define tour_time_limit              0xdd25   /* minutes per turn (1..20) */
#define tsel_removed                 0xdd26   /* 1 = Enter removed level from list */
#define name_write_ptr               0xdd28   /* into 9840 */

/* BIOS 자료 영역 (절대 세그먼트 0, 0000:04xx) */
#define kbd_buf_head                 0x041a   /* word, BIOS 키보드 버퍼 머리 (0040:001A). 코드는 DS=0 으로 0000:041A 에 접근, tail 에 복사해 버퍼를 비운다 */
#define kbd_buf_tail                 0x041c   /* word, BIOS 키보드 버퍼 꼬리 (0040:001C) */

/* 코드 세그먼트 (CS) */
#define pic_name_ptr                 0x0000   /* far pointer to file name for f_0020 */
#define joystick_mode                0x0070   /* byte: nonzero = joystick input */
#define tandy_xlat_tbl               0x008a   /* word: CS offset of 256-word CGA->Tandy byte translation table */

/* 세그먼트 2CA1 (SEG_HUD_GFX) */
#define digit_ptr_table              0x0008   /* 0..9, 2x9 bytes */
#define player_num_ptr_table         0x0490   /* digits 0..4 */

/* 세그먼트 2CEC (SEG_PLAYERS) */
#define glyph_ptr_table              0x0000   /* 27 words: blank, A..Z (8x8 2bpp, 16 bytes each) */
#define glyph_scancode_table         0x0036   /* 27 bytes */
#define bmp_single_label             0x00fc   /* 18x8 bytes "Single" */
#define bmp_tournament_label         0x018c   /* 20x9 bytes "Tournament" */
#define bmp_player_panel             0x0240   /* 12x48 bytes framed figure */
#define bmp_cursor                   0x0480   /* 2x2 */
#define bmp_menu_arrow               0x064c   /* 2x9 */
#define tour_level_count             0x0670   /* byte, 토너먼트에 고른 단계 수 (tour_level_list 길이). 선수가 다 풀면 tour_last_round=1 */
#define tsel_enter_count             0x0671   /* byte, tour_select_levels 지금 칸에서 누른 Enter 수 (1=넣기/빼기, 2=되돌리기). 커서가 움직이면 0 (추정) */
#define tsel_cursor_level            0x0672   /* byte, tour_select_levels 커서가 가리키는 단계 1..99 (좌우 +-1, 상하 +-9) */
#define resume_mode                  0x0673   /* byte, players_screen 에서 첫 이름을 비우고 Enter 면 1 (이어하기 메뉴). tour_main: 1 이면 TOUR 파일 상태로 계속 */
#define tour_finished                0x0674   /* byte, 토너먼트 끝 (마지막 라운드가 한 바퀴 돈 뒤 1). TOUR 머리 5번째 바이트 */
#define tour_last_round              0x0675   /* byte, 누가 고른 단계를 다 풀면 1 (남은 선수까지 이번 라운드를 마치면 끝). TOUR 머리 4번째 바이트 */
#define tour_next_level_loaded       0x0676   /* byte, 단계를 풀고 다음 단계를 불러왔으면 1 (같은 선수가 남은 시간으로 계속) (추정) */
#define tour_list_end_ptr            0x0678   /* word, tour_level_list 에서 다음에 넣을 자리 */
#define tsel_cursor_scr              0x067a   /* word, tour_select_levels 9x11 격자 커서의 백버퍼 화면 오프셋 */
#define name_panel_scr               0x067c   /* word, players_screen 지금 선수 패널 (bmp_player_panel) 의 화면 오프셋 */
#define name_digit_scr               0x067e   /* word, players_screen 지금 선수 번호 숫자 (2x9) 의 화면 오프셋 */
#define blit_width                   0x0680   /* byte, blit_rect_opaque 의 한 줄 바이트 수 */
#define tour_time_mark_ptr           0x0681   /* word, TOUR 읽기/쓰기 루프에서 pl_time_mark 를 3바이트씩 도는 포인터 */
#define tour_time_carry_ptr          0x0683   /* word, TOUR 읽기/쓰기 루프에서 pl_time_carry 를 3바이트씩 도는 포인터 */
#define text_draw_pos                0x0685   /* word, draw_name_glyph 의 글자 화면 위치 (이름 입력, 점수판 출력) */
#define name_cursor_scr              0x0687   /* word, draw_name_cursor 밑줄 커서 화면 위치 */
#define num_players                  0x0689   /* byte, 토너먼트 선수 수 1..4 (이름 입력 중에는 입력 중인 선수 번호). TOUR 머리 첫 바이트, 0 이면 없음 */
#define name_len                     0x068a   /* byte, 입력 중인 이름 길이 0..10 */
#define menu_arrow_scr               0x068b   /* word, 메뉴 화살표 (bmp_menu_arrow) 의 화면 오프셋: 고른 항목 판정에도 쓴다 */
#define cur_player                   0x068f   /* byte, 지금 차례 선수 번호 (1부터). TOUR 머리 2번째 바이트 */
#define pl_pushes                    0x0690   /* word[4], 선수별로 하던 단계의 pushes (차례가 오면 되살린다) */
#define pl_moves                     0x0698   /* word[4], 선수별로 하던 단계의 moves */
#define pl_score_total               0x06a0   /* word[4], 선수별 확정 점수 (푼 단계 점수 합) */
#define pl_score_shown               0x06a8   /* word[4], 선수별 보이는 점수 = pl_score_total + 하던 단계의 부분 점수 */
#define pl_time_mark                 0x06b0   /* byte[4][3] 시/분/초, 선수별로 이번 차례에 단계를 시작한 시각 (추정) */
#define pl_level_idx                 0x06bc   /* byte[4], 선수별 tour_level_list 위치 (지금 단계 = tour_level_list[idx]) */
#define pl_solved_count              0x06c0   /* byte[4], 선수별 푼 단계 수 */
#define pl_time_carry                0x06c4   /* byte[4][3] 시/분/초, 선수별로 지금 단계에 앞 차례까지 쓴 시간 (추정) */
#define tour_level_list              0x06d0   /* 99 bytes, 토너먼트에 고른 단계 번호들 */
#define pl_level_state               0x0733   /* 306 bytes each, 선수별 하던 단계 판 (말 자리 + 19x16) */

#endif
