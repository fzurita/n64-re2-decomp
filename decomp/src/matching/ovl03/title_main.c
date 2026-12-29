/* Merged Pure-C TU: ovl03/ovl03_mod_01 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_c76b0;
typedef struct {
    u8 pad[0xCD];
    u8 fCD;
} S_e9174;
typedef struct {
    s32 w[5];
    s32 f14;
    s32 w6;
} Block28;
typedef struct {
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0;
typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 padF[0xBC];
    s8 fCB;
} S_800e9174;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    u8 pad9[3];
    s8 fC;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;
typedef struct {
    u8 pad0[0x1825E];
    u16 f1825E;
} S_c76b0_u7;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    u8 pad4[0xA];
    s16 fE;
    s16 f10;
    s16 f12;
} S_160c1c;
typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad[0x11];
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c_u8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25E];
        u16 f25E;
        u8 pad260[0x17DC];
        u32 f1A3C;
        u8 pad1A40[0xB];
        u8 f1A4B;
        u8 pad1A4C[0x10];
        u32 f1A5C;
    } s18000;
} GameState;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[8];
    u16 f0E;
    s16 f10;
    s16 f12;
} Ovl03State;
typedef struct {
    u8 pad[5];
    u8 f5;
    u8 f6;
} S_80160c1c_u10;
typedef struct {
    u8 data[0x6EC];
} SaveData;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x7835];
    SaveData f21280;
} S_800c76b0_u11;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GState;
typedef struct {
    u8 pad0[0x2];
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    s8 f09;
    u8 padA[0x2];
    s8 f0C;
} Ovl03Work;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
} S_c1c;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1[0x2];
    u16 f1825E;
    u8 pad2[0x8];
    u32 f18268;
    u8 pad3[0x19A3C - 0x1826C];
    u32 f19A3C;
} S_c76b0_u13;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x17F0];
        u32 f1A5C;
    } s18000;
} GameState_u14;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u8 f04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    s8 f0D;
} Ovl03State_u14;

extern s32 g_pad_rumble_stop_req;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_pad_menu_mode_stack;
extern s32 k_title_main_state_tbl;
extern u8 g_pause_disable_flag;
extern u8 g_title_return_mode;
extern s32 g_arena_room_scratch_buf;
extern s32 g_title_tex_heap_cursor;
extern Block28 g_title_extra_tex_info;
extern s32 g_title_logo_tex_info;
extern s32 g_title_logo_tex_buf;
extern void (*k_title_menu_substate_tbl[])(void);
extern u8 g_title_substate;
extern s32 g_title_attract_demo_buf;
extern s32 g_title_demo_load_ctx;
extern u16 k_title_demo_archive_ids[];
extern s32 g_title_default_save_load_ctx;
extern s32 g_title_diff_menu_closing;
extern s32 g_title_diff_menu_prev_sel;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern s32 g_title_char_menu_closing;
extern s32 g_title_char_menu_cursor;

extern s32 pad_ctrl_set_repeat_config();
extern s32 bgm_ctrl_stop_all_and_unload();
extern s32 bgm_ctrl_load_player_se_bank();
extern s32 fmvplay_start_movie();
extern void main_queue_bg_image(s32);
extern void main_queue_video_mode(s32);
extern void title_init_sprites(void);
extern void prim_reset_rdp_cache(void);
extern s32 mode_ovl_load_and_chain();
extern void title_draw_flash_overlay();
extern void title_menu_randomizer(void);
extern void title_menu_violence(void);
extern void title_menu_blood_color(void);
extern void title_menu_option_toggle(void);
extern s32 title_draw_blood_color_menu();
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void title_draw_difficulty_menu(s32);
extern s32 sram_read_header_word(s32);
extern void title_draw_character_menu(s32);
void title_load_menu_sprites(void);
void title_load_main_graphics(void);
void title_draw_confirm_fade(void);
void title_menu_main(void);
void title_menu_difficulty(void);
void title_menu_character(void);

void title_main(void) {
    extern s32 task_sleep();
    extern s32 title_draw_logo();
    extern u8 g_title_work;

    g_main_cached_bg0_id = -1;
    g_main_cached_bg1_id = -1;
    g_pad_menu_mode_stack = 1;
    g_pad_rumble_stop_req = 1;
    pad_ctrl_set_repeat_config(0x5000, 0xA02);
    g_title_work = 0;
    do {
        if ((u8) g_title_work >= 2U) {
            title_draw_logo();
        }
        ((s32 (*)()) (&k_title_main_state_tbl)[g_title_work])();
        task_sleep(1);
    } while (1);
}

void title_state_boot(void) {
    extern s32 task_sleep();
    extern S_c76b0 g_game_state;
    extern S_e9174 g_screen_fade_ctrl;
    extern u8 g_title_work;

    bgm_ctrl_stop_all_and_unload();
    bgm_ctrl_load_player_se_bank(0x11, 0);
    g_screen_fade_ctrl.fCD = 2;
    task_sleep(1);
    if (g_game_state.f19A3C & 2) {
        title_load_menu_sprites();
        while (g_screen_fade_ctrl.fCD != 0) {
            task_sleep(1);
        }
        title_load_main_graphics();
        fmvplay_start_movie(0);
        while (g_game_state.f19A3C & 0x200) {
            task_sleep(1);
        }
        if (g_title_return_mode == 2) {
            g_game_state.f19A3C &= ~2;
        }
    } else {
        title_load_menu_sprites();
        title_load_main_graphics();
    }
    g_pause_disable_flag = 1;
    if (g_game_state.f19A3C & 8) {
        g_title_work = 3;
        return;
    }
    g_title_work = 1;
}

void title_load_menu_sprites(void) {
    extern s32 prim_load_rom_tex();
    extern s32 g_title_menu_tex_info;

    g_title_tex_heap_cursor = prim_load_rom_tex(g_arena_room_scratch_buf, &g_title_menu_tex_info, 0x14CC, 1);
}

void title_load_main_graphics(void) {
    extern s32 prim_load_rom_tex(s32, Block28 *, s32, s32);
    extern Block28 g_title_menu_tex_info;

    s32 r = prim_load_rom_tex(g_arena_room_scratch_buf, &g_title_menu_tex_info, 0x14CC, 1);
    g_title_extra_tex_info = g_title_menu_tex_info;
    g_title_tex_heap_cursor = r;
    g_title_extra_tex_info.f14 += 0x100;
    main_queue_video_mode(0);
    main_queue_bg_image(0x14BA);
}

void title_state_init_menu(void) {
    extern void fade_set_bg_clear_mode(s32, s32);
    extern void fade_start_channel(s32, s32, s32, s32);
    extern void fade_set_channel_rect(s32, s32, s32, s32);
    extern void prim_load_rom_tex(void *, void *, s32, s32);
    extern S_800c76b0 g_game_state;
    extern S_800e9174 g_screen_fade_ctrl;
    extern S_80160c1c g_title_work;

    main_queue_video_mode(0);
    prim_load_rom_tex(&g_title_logo_tex_buf, &g_title_logo_tex_info, 0x14D7, 0);
    g_screen_fade_ctrl.fCB = 1;
    g_screen_fade_ctrl.fE = 0;
    g_title_work.f16 = -0x2E;
    g_title_work.f5 = 0;
    g_title_work.f6 = 0;
    g_title_work.f7 = 0;
    g_title_work.f8 = 1;
    g_title_work.f1 = 0;
    g_title_work.f2 = 0;
    g_title_work.f3 = 0;
    g_title_work.f4 = 0;
    g_title_work.fE = 0;
    g_title_work.fC = 0;
    g_title_work.fD = 0;
    g_title_work.f14 = 0;
    g_title_work.f18 = -1;
    if (g_game_state.f19A3C & 2) {
        g_game_state.f19A3C &= ~2;
        title_load_main_graphics();
        fade_start_channel(0x100, 0, 7, 1);
        fade_set_channel_rect(0, 0x7F80, 0, 0);
        g_title_work.f16 = 0xF0;
        g_title_work.f1 = 5;
    } else {
        fade_set_bg_clear_mode(0, 0);
        title_load_main_graphics();
        fade_start_channel(0x200, 0, 7, 1);
        fade_set_channel_rect(0, 0x7C00, 0, 0);
        g_title_work.f12 = -0x400;
        g_title_work.f10 = 0x7C00;
        g_title_work.f1 = 1;
    }
    title_init_sprites();
    g_title_work.f0++;
}

void title_state_run_menu(void) {
    prim_reset_rdp_cache();
    k_title_menu_substate_tbl[g_title_substate]();
}

void title_exit_to_game(void) {
    mode_ovl_load_and_chain(7);
}

void title_substate_fade_in(void) {
    extern s32 fade_start_channel();
    extern s32 fade_set_channel_rect();
    extern s32 fade_is_channel_done();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 title_draw_backdrop_ui();
    extern S_c76b0_u7 g_game_state;
    extern S_160c1c g_title_work;

    g_title_work.f10 += g_title_work.f12;
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, (s16)g_title_work.f10, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        g_title_work.f12 = 0;
        g_title_work.f10 = -1;
    }
    if ((g_game_state.f1825E & 0x9FF) || (fade_is_channel_done(0) != 0)) {
        if (g_game_state.f1825E & 0x9FF) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
        }
        g_title_work.f12 = -0x1000;
        g_title_work.fE = 0;
        g_title_work.f1 = 1;
        g_title_work.f2 = 0;
        g_title_work.f3 = 0;
    }
    title_draw_backdrop_ui();
}

void title_substate_logo_intro(void) {
    extern void fade_set_bg_clear_mode();
    extern S_80160c1c_u8 g_title_work;

    switch (g_title_work.f2) {
    case 0:
        fade_set_bg_clear_mode(0, 0);
        g_title_work.f14 = 0x36;
        g_title_work.f18 = 0x16;
        g_title_work.f16 = 0;
        g_title_work.f2 = 1;
    case 1:
        g_title_work.f1 = 1;
        g_title_work.f2 = 0;
        break;
    case 2:
        g_title_work.f1 = 1;
        g_title_work.f2 = 0;
        break;
    }
    title_draw_flash_overlay();
}

void title_substate_menu_loop(void) {
    extern void rom_archive_load_entry(u16, void *, u32, void *);
    extern void fade_start_channel(s32, s32, s32, s32);
    extern void fade_set_channel_rect(s32, s32, s32, s32);
    extern s32 fade_is_channel_done(s32);
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_backdrop_ui(void);
    extern void title_draw_logo(void);
    extern GameState g_game_state;
    extern Ovl03State g_title_work;

    g_title_work.f10 += g_title_work.f12;
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, g_title_work.f10, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        g_title_work.f12 = 0;
        g_title_work.f10 = -1;
    }
    g_title_work.f0E++;
    if (g_title_work.f0E >= 1800) {
        if (g_title_work.f0E == 1800) {
            g_title_work.f12 = 0x100;
            g_title_work.f10 = 0;
        } else if (fade_is_channel_done(0) != 0) {
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 0, 0);
            g_game_state.s18000.f1A3C |= 0x2000;
            if (g_game_state.s18000.f1A4B & 1) {
                g_game_state.s18000.f1A5C |= 0x80000000;
            } else {
                g_game_state.s18000.f1A5C &= 0x7FFFFFFF;
            }
            rom_archive_load_entry(k_title_demo_archive_ids[g_game_state.s18000.f1A4B], &g_title_attract_demo_buf, 0x80000000, &g_title_demo_load_ctx);
            g_game_state.s18000.f1A4B++;
            if (g_game_state.s18000.f1A4B >= 6) {
                g_game_state.s18000.f1A4B = 0;
            }
            g_title_work.f01 = 3;
        }
        if (g_game_state.s18000.f25E & 0x9FF) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.f0E = 0;
            g_title_work.f12 = -0x1000;
            g_title_work.f03 = 0;
        }
    } else {
        if (g_game_state.s18000.f25E != 0) {
            g_title_work.f0E = 0;
        }
        switch (g_title_work.f02) {
        case 0:
            title_menu_main();
            break;
        case 1:
            title_menu_difficulty();
            break;
        case 2:
            title_menu_option_toggle();
            break;
        case 3:
            title_menu_character();
            break;
        case 4:
            title_menu_violence();
            break;
        case 5:
            title_menu_blood_color();
            break;
        case 6:
            g_title_work.f01 = g_title_work.f05 + 2;
            if (g_title_work.f01 != 4) {
                sndmgr_queue_sfx_3d(0x04000000, 0);
                fade_start_channel(0x100, -0x800, 7, 1);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_confirm_fade();
                    title_draw_logo();
                    task_sleep(1);
                }
                fade_start_channel(0x200, 0x800, 7, 1);
                fade_set_channel_rect(0, 0x200, 0x1085, 0);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_confirm_fade();
                    title_draw_logo();
                    task_sleep(1);
                }
            } else {
                sndmgr_queue_sfx_3d(0x04060000, 0);
                fade_start_channel(0x200, 0x1800, 7, 1);
                fade_set_channel_rect(0, 0x200, 0x1085, 0);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_logo();
                    title_draw_confirm_fade();
                    task_sleep(1);
                }
            }
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
            task_sleep(1);
        case 7:
            title_menu_randomizer();
            break;
        }
    }
    title_draw_backdrop_ui();
}

void title_draw_confirm_fade(void) {
    extern s32 title_draw_main_menu();
    extern s32 title_draw_backdrop_ui();
    extern S_80160c1c_u10 g_title_work;

    title_draw_backdrop_ui();
    if (g_title_work.f5 == 1) {
        title_draw_blood_color_menu(g_title_work.f6);
        title_draw_main_menu(1, 1, 0x1B, 0);
    } else {
        title_draw_main_menu(g_title_work.f6, g_title_work.f6, 0, 0);
    }
}

void title_load_default_save(void) {
    extern void rom_archive_load_entry(s32, void *, s32, void *);
    extern S_800c76b0_u11 g_game_state;

    s32 raw;
    SaveData *buf;
    u8 saved;

    raw = g_arena_room_scratch_buf;
    g_game_state.f18284 = raw;
    buf = (SaveData *)((raw + 7) & ~7);
    rom_archive_load_entry(0x1F94, buf, 0, &g_title_default_save_load_ctx);
    saved = g_game_state.f21280.data[0x6E2];
    buf += g_game_state.f19A4A;
    g_game_state.f21280 = *buf;
    g_game_state.f21280.data[0x6E2] = saved;
}

void title_menu_main(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern GState g_game_state;
    extern Ovl03Work g_title_work;

    g_game_state.f19A3C &= ~0x20;
    switch (g_title_work.f03) {
    case 0:
        g_title_work.f08 = 2;
        g_title_work.f09 = 0;
        g_title_work.f07 = 0;
        g_title_work.f03 = 1;
    case 1:
        if (g_game_state.f19A3C < 0) {
            if ((g_game_state.f1825C & 0x4000) && g_title_work.f06 < 2) {
                g_title_work.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.f1825C & 0x1000) && g_title_work.f06 != 0) {
                g_title_work.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.f07 += g_title_work.f08;
        if (g_title_work.f07 == 0 || g_title_work.f07 > 0x30) {
            g_title_work.f08 *= -1;
        }
        title_draw_main_menu(g_title_work.f06, 0, 0, 0);
        if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
            switch (g_title_work.f06) {
            case 0:
                g_title_work.f05 = 0;
                g_title_work.f02 = 6;
                g_title_work.f03 = 0;
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, 0xFF, 0);
                pad_rumble_add_ramp(4, 0xFF, 0x3C, 0xA);
                break;
            case 1:
                sndmgr_queue_sfx_3d(0x04060000, 0);
                g_title_work.f06 = 0;
                g_title_work.f02 = 1;
                g_title_work.f03 = 0;
                g_title_work.f0C = 0;
                break;
            case 2:
                g_title_work.f05 = 2;
                g_title_work.f02 = 6;
                g_title_work.f03 = 0;
                break;
            }
        }
        break;
    }
}

void title_menu_difficulty(void) {
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern S_c76b0_u13 g_game_state;
    extern S_c1c g_title_work;

    switch (g_title_work.f03) {
    case 0:
        g_title_work.f0A = 0x80;
        g_title_work.f08 = 2;
        g_title_work.f09 = 0;
        g_title_work.f0B = 0;
        g_title_work.f07 = 0;
        g_title_diff_menu_closing = 0;
        g_title_work.f03 = 1;
        g_title_diff_menu_prev_sel = g_title_work.f0D;
    case 1:
        g_title_work.f0A -= 0x10;
        g_title_work.f09++;
        g_title_work.f0B += 0x10;
        if (g_title_work.f09 == 8) {
            g_title_work.f0A = 0;
            g_title_work.f0B = 0x80;
            g_title_work.f03++;
        }
        break;
    case 2:
        if ((g_game_state.f1825E & 0x4000) && g_title_work.f06 == 0) {
            g_title_work.f06++;
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
        if ((g_game_state.f1825E & 0x1000) && g_title_work.f06 != 0) {
            g_title_work.f06--;
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
        if (g_title_work.f06 == 0) {
            if ((g_game_state.f1825E & 0x8000) && g_title_work.f0D == 1) {
                g_title_work.f0D = 0;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.f1825E & 0x2000) && g_title_work.f0D == 0) {
                g_title_work.f0D = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.f07 += g_title_work.f08;
        if (g_title_work.f07 == 0 || g_title_work.f07 >= 0x31) {
            g_title_work.f08 *= -1;
        }
        if (g_game_state.f18268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.f03 = 3;
            g_title_work.f0D = g_title_diff_menu_prev_sel;
        }
        if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
            if (g_title_work.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.f03 = 3;
                g_title_work.f0D = 0;
            } else {
                if (g_title_work.f0D == 1) {
                    g_game_state.f19A3C |= 0x20;
                }
                g_title_work.f05 = 1;
                g_title_work.f02 = 3;
                sndmgr_queue_sfx_3d(0x04060000, 0);
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, 0xFF, 0);
                pad_rumble_add_ramp(4, 0xFF, 0x3C, 0xA);
            }
        }
        break;
    case 3:
        g_title_diff_menu_closing = 1;
        g_title_work.f07 = 0;
        g_title_work.f0A += 0x10;
        g_title_work.f0B -= 0x10;
        if (--g_title_work.f09 == 0) {
            g_title_work.f0A = 0x80;
            g_title_work.f0B = 0;
            g_title_work.f06 = 1;
            g_title_work.f02 = 0;
            g_title_work.f03 = 0;
        }
        break;
    }

    title_draw_difficulty_menu(g_title_work.f06);
    title_draw_main_menu(1, 1, 0x1B, g_title_diff_menu_closing);
}

void title_menu_character(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern GameState_u14 g_game_state;
    extern Ovl03State_u14 g_title_work;

    switch (g_title_work.f03) {
    case 0:
        g_title_char_menu_cursor = 0;
        g_title_work.f0A = 0x80;
        g_title_work.f08 = 2;
        g_title_work.f09 = 0;
        g_title_work.f0B = 0;
        g_title_work.f07 = 0;
        g_title_char_menu_closing = 0;
        g_title_work.f03 = 1;
    case 1:
        g_title_work.f0A -= 0x10;
        g_title_work.f09++;
        g_title_work.f0B += 0x10;
        if (g_title_work.f09 == 8) {
            g_title_work.f0A = 0;
            g_title_work.f0B = 0x80;
            g_title_work.f03++;
        }
        break;
    case 2:
        if (g_game_state.s18000.f25E & 0x4000) {
            if (g_title_work.f06 == 0) {
                g_title_work.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.f25E & 0x1000) {
            if (g_title_work.f06 != 0) {
                g_title_work.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.f06 == 0) {
            if ((g_game_state.s18000.f25E & 0x8000) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.s18000.f25E & 0x2000) && g_title_char_menu_cursor == 0) {
                g_title_char_menu_cursor = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.f07 += g_title_work.f08;
        if ((u8)(g_title_work.f07 - 1) >= 0x30) {
            g_title_work.f08 *= -1;
        }
        if (g_game_state.s18000.f268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.f03 = 3;
        }
        if ((g_game_state.s18000.f268 & 0x1000) || (g_game_state.s18000.f258 & 0x800)) {
            if (g_title_work.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.f03 = 3;
                g_title_work.f0D = 0;
            } else {
                g_title_work.f05 = 1;
                if (sram_read_header_word(g_gfx_bg_zbuf_scratch_addr) & 1) {
                    g_title_work.f02 = 7;
                } else {
                    g_title_work.f02 = 4;
                }
                if (g_title_char_menu_cursor & 1) {
                    g_game_state.s18000.f1A5C |= 0x80000000;
                } else {
                    g_game_state.s18000.f1A5C &= 0x7FFFFFFF;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case 3:
        g_title_char_menu_closing = 1;
        g_title_work.f07 = 0;
        g_title_work.f0A += 0x10;
        g_title_work.f0B -= 0x10;
        g_title_work.f09--;
        if (g_title_work.f09 == 0) {
            g_title_work.f0A = 0x80;
            g_title_work.f0B = 0;
            g_title_work.f06 = 1;
            g_title_work.f02 = 0;
            g_title_work.f03 = 0;
        }
        break;
    }
    title_draw_character_menu(g_title_work.f06);
    title_draw_main_menu(1, 1, 0x1B, g_title_char_menu_closing);
}
