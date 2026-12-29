/* Merged Pure-C TU: ovl03/ovl03_mod_01 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum TitleLogoIntroStep {
    TITLE_INTRO_FLASH_INIT = 0,
    TITLE_INTRO_TO_MENU    = 1,
    TITLE_INTRO_SKIP       = 2
} TitleLogoIntroStep;

typedef enum TitleMenuPage {
    TITLE_PAGE_MAIN          = 0,
    TITLE_PAGE_DIFFICULTY    = 1,
    TITLE_PAGE_OPTION_TOGGLE = 2,
    TITLE_PAGE_CHARACTER     = 3,
    TITLE_PAGE_VIOLENCE      = 4,
    TITLE_PAGE_BLOOD_COLOR   = 5,
    TITLE_PAGE_CONFIRM_FADE  = 6,
    TITLE_PAGE_RANDOMIZER    = 7
} TitleMenuPage;

typedef enum TitleMainCursor {
    TITLE_MAIN_CURSOR_LOAD_GAME = 0,
    TITLE_MAIN_CURSOR_NEW_GAME  = 1,
    TITLE_MAIN_CURSOR_OPTION    = 2
} TitleMainCursor;

typedef enum TitleSubmenuStep {
    TITLE_SUBMENU_INIT   = 0,
    TITLE_SUBMENU_OPEN   = 1,
    TITLE_SUBMENU_ACTIVE = 2,
    TITLE_SUBMENU_CLOSE  = 3
} TitleSubmenuStep;

typedef struct {
    u8 pad[0x19A3C];
    s32 game_flags;
} TitleBootGameState;
typedef struct {
    u8 pad[0xCD];
    u8 fade_state;
} TitleBootFadeCtrl;
typedef struct {
    s32 w[5];
    s32 tpage_offset;
    s32 w6;
} TitleTexInfo;
typedef struct {
    u8 pad[0x19A3C];
    u32 game_flags;
} TitleInitGameState;
typedef struct {
    u8 pad0[0xE];
    s8 fade_timer;
    u8 padF[0xBC];
    s8 fade_mode;
} TitleInitFadeCtrl;
typedef struct {
    u8 main_state;
    s8 sub_state;
    s8 menu_page;
    s8 menu_step;
    s8 menu_flag;
    s8 exit_mode;
    s8 cursor;
    s8 pulse_val;
    s8 pulse_dir;
    u8 pad9[3];
    s8 sub_cursor;
    s8 diff_sel;
    s16 idle_timer;
    s16 fade_level;
    s16 fade_delta;
    s16 flash_timer;
    s16 logo_y;
    s32 flash_step;
} TitleInitWork;
typedef struct {
    u8 pad0[0x1825E];
    u16 pad_trig;
} TitleFadeInGameState;
typedef struct {
    u8 main_state;
    s8 sub_state;
    s8 menu_page;
    s8 menu_step;
    u8 pad4[0xA];
    s16 idle_timer;
    s16 fade_level;
    s16 fade_delta;
} TitleFadeInWork;
typedef struct {
    u8 main_state;
    s8 sub_state;
    u8 menu_page;
    u8 pad[0x11];
    s16 flash_timer;
    s16 logo_y;
    s32 flash_step;
} TitleLogoIntroWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25E];
        u16 pad_trig;
        u8 pad260[0x17DC];
        u32 game_flags;
        u8 pad1A40[0xB];
        u8 demo_idx;
        u8 pad1A4C[0x10];
        u32 scenario_flags;
    } s18000;
} TitleLoopGameState;
typedef struct {
    u8 main_state;
    u8 sub_state;
    u8 menu_page;
    s8 menu_step;
    u8 menu_flag;
    u8 exit_mode;
    u8 pad06[8];
    u16 idle_timer;
    s16 fade_level;
    s16 fade_delta;
} TitleLoopWork;
typedef struct {
    u8 pad[5];
    u8 exit_mode;
    u8 cursor;
} TitleConfirmWork;
typedef struct {
    u8 data[0x6EC];
} SaveData;
typedef struct {
    u8 pad0[0x18284];
    s32 scratch_buf;
    u8 pad18288[0x17C2];
    u8 char_slot;
    u8 pad19A4B[0x7835];
    SaveData save_data;
} TitleSaveGameState;
typedef struct {
    u8 pad0[0x18258];
    u32 pad_hold;
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_confirm;
    u8 pad1826C[0x17D0];
    s32 game_flags;
} TitleMainMenuGameState;
typedef struct {
    u8 pad0[0x2];
    u8 menu_page;
    u8 menu_step;
    u8 menu_flag;
    u8 exit_mode;
    u8 cursor;
    u8 pulse_val;
    u8 pulse_dir;
    s8 slide_step;
    u8 padA[0x2];
    s8 sub_cursor;
} TitleMainMenuWork;
typedef struct {
    u8 main_state;
    u8 sub_state;
    u8 menu_page;
    u8 menu_step;
    u8 menu_flag;
    u8 exit_mode;
    u8 cursor;
    u8 pulse_val;
    u8 pulse_dir;
    u8 slide_step;
    u8 alpha_out;
    u8 alpha_in;
    u8 sub_cursor;
    u8 diff_sel;
} TitleDiffMenuWork;
typedef struct {
    u8 pad0[0x18258];
    u32 pad_hold;
    u8 pad1[0x2];
    u16 pad_trig;
    u8 pad2[0x8];
    u32 pad_confirm;
    u8 pad3[0x19A3C - 0x1826C];
    u32 game_flags;
} TitleDiffMenuGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 pad_hold;
        u8 pad25C[2];
        u16 pad_trig;
        u8 pad260[8];
        u32 pad_confirm;
        u8 pad26C[0x17F0];
        u32 scenario_flags;
    } s18000;
} TitleCharMenuGameState;
typedef struct {
    u8 main_state;
    u8 sub_state;
    s8 menu_page;
    u8 menu_step;
    u8 menu_flag;
    s8 exit_mode;
    u8 cursor;
    u8 pulse_val;
    u8 pulse_dir;
    u8 slide_step;
    u8 alpha_out;
    u8 alpha_in;
    u8 sub_cursor;
    s8 diff_sel;
} TitleCharMenuWork;

extern s32 g_pad_rumble_stop_req;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_pad_menu_mode_stack;
extern s32 k_title_main_state_tbl;
extern u8 g_pause_disable_flag;
extern u8 g_title_return_mode;
extern s32 g_arena_room_scratch_buf;
extern s32 g_title_tex_heap_cursor;
extern TitleTexInfo g_title_extra_tex_info;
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
    extern TitleBootGameState g_game_state;
    extern TitleBootFadeCtrl g_screen_fade_ctrl;
    extern u8 g_title_work;

    bgm_ctrl_stop_all_and_unload();
    bgm_ctrl_load_player_se_bank(0x11, 0);
    g_screen_fade_ctrl.fade_state = 2;
    task_sleep(1);
    if (g_game_state.game_flags & 2) {
        title_load_menu_sprites();
        while (g_screen_fade_ctrl.fade_state != 0) {
            task_sleep(1);
        }
        title_load_main_graphics();
        fmvplay_start_movie(0);
        while (g_game_state.game_flags & 0x200) {
            task_sleep(1);
        }
        if (g_title_return_mode == 2) {
            g_game_state.game_flags &= ~2;
        }
    } else {
        title_load_menu_sprites();
        title_load_main_graphics();
    }
    g_pause_disable_flag = 1;
    if (g_game_state.game_flags & 8) {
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
    extern s32 prim_load_rom_tex(s32, TitleTexInfo *, s32, s32);
    extern TitleTexInfo g_title_menu_tex_info;

    s32 r = prim_load_rom_tex(g_arena_room_scratch_buf, &g_title_menu_tex_info, 0x14CC, 1);
    g_title_extra_tex_info = g_title_menu_tex_info;
    g_title_tex_heap_cursor = r;
    g_title_extra_tex_info.tpage_offset += 0x100;
    main_queue_video_mode(0);
    main_queue_bg_image(0x14BA);
}

void title_state_init_menu(void) {
    extern void fade_set_bg_clear_mode(s32, s32);
    extern void fade_start_channel(s32, s32, s32, s32);
    extern void fade_set_channel_rect(s32, s32, s32, s32);
    extern void prim_load_rom_tex(void *, void *, s32, s32);
    extern TitleInitGameState g_game_state;
    extern TitleInitFadeCtrl g_screen_fade_ctrl;
    extern TitleInitWork g_title_work;

    main_queue_video_mode(0);
    prim_load_rom_tex(&g_title_logo_tex_buf, &g_title_logo_tex_info, 0x14D7, 0);
    g_screen_fade_ctrl.fade_mode = 1;
    g_screen_fade_ctrl.fade_timer = 0;
    g_title_work.logo_y = -0x2E;
    g_title_work.exit_mode = 0;
    g_title_work.cursor = 0;
    g_title_work.pulse_val = 0;
    g_title_work.pulse_dir = 1;
    g_title_work.sub_state = 0;
    g_title_work.menu_page = 0;
    g_title_work.menu_step = 0;
    g_title_work.menu_flag = 0;
    g_title_work.idle_timer = 0;
    g_title_work.sub_cursor = 0;
    g_title_work.diff_sel = 0;
    g_title_work.flash_timer = 0;
    g_title_work.flash_step = -1;
    if (g_game_state.game_flags & 2) {
        g_game_state.game_flags &= ~2;
        title_load_main_graphics();
        fade_start_channel(0x100, 0, 7, 1);
        fade_set_channel_rect(0, 0x7F80, 0, 0);
        g_title_work.logo_y = 0xF0;
        g_title_work.sub_state = 5;
    } else {
        fade_set_bg_clear_mode(0, 0);
        title_load_main_graphics();
        fade_start_channel(0x200, 0, 7, 1);
        fade_set_channel_rect(0, 0x7C00, 0, 0);
        g_title_work.fade_delta = -0x400;
        g_title_work.fade_level = 0x7C00;
        g_title_work.sub_state = 1;
    }
    title_init_sprites();
    g_title_work.main_state++;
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
    extern TitleFadeInGameState g_game_state;
    extern TitleFadeInWork g_title_work;

    g_title_work.fade_level += g_title_work.fade_delta;
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, (s16)g_title_work.fade_level, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        g_title_work.fade_delta = 0;
        g_title_work.fade_level = -1;
    }
    if ((g_game_state.pad_trig & 0x9FF) || (fade_is_channel_done(0) != 0)) {
        if (g_game_state.pad_trig & 0x9FF) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
        }
        g_title_work.fade_delta = -0x1000;
        g_title_work.idle_timer = 0;
        g_title_work.sub_state = 1;
        g_title_work.menu_page = 0;
        g_title_work.menu_step = 0;
    }
    title_draw_backdrop_ui();
}

void title_substate_logo_intro(void) {
    extern void fade_set_bg_clear_mode();
    extern TitleLogoIntroWork g_title_work;

    switch (g_title_work.menu_page) {
    case TITLE_INTRO_FLASH_INIT:
        fade_set_bg_clear_mode(0, 0);
        g_title_work.flash_timer = 0x36;
        g_title_work.flash_step = 0x16;
        g_title_work.logo_y = 0;
        g_title_work.menu_page = 1;
    case TITLE_INTRO_TO_MENU:
        g_title_work.sub_state = 1;
        g_title_work.menu_page = 0;
        break;
    case TITLE_INTRO_SKIP:
        g_title_work.sub_state = 1;
        g_title_work.menu_page = 0;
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
    extern TitleLoopGameState g_game_state;
    extern TitleLoopWork g_title_work;

    g_title_work.fade_level += g_title_work.fade_delta;
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, g_title_work.fade_level, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        g_title_work.fade_delta = 0;
        g_title_work.fade_level = -1;
    }
    g_title_work.idle_timer++;
    if (g_title_work.idle_timer >= 1800) {
        if (g_title_work.idle_timer == 1800) {
            g_title_work.fade_delta = 0x100;
            g_title_work.fade_level = 0;
        } else if (fade_is_channel_done(0) != 0) {
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 0, 0);
            g_game_state.s18000.game_flags |= 0x2000;
            if (g_game_state.s18000.demo_idx & 1) {
                g_game_state.s18000.scenario_flags |= 0x80000000;
            } else {
                g_game_state.s18000.scenario_flags &= 0x7FFFFFFF;
            }
            rom_archive_load_entry(k_title_demo_archive_ids[g_game_state.s18000.demo_idx], &g_title_attract_demo_buf, 0x80000000, &g_title_demo_load_ctx);
            g_game_state.s18000.demo_idx++;
            if (g_game_state.s18000.demo_idx >= 6) {
                g_game_state.s18000.demo_idx = 0;
            }
            g_title_work.sub_state = 3;
        }
        if (g_game_state.s18000.pad_trig & 0x9FF) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.idle_timer = 0;
            g_title_work.fade_delta = -0x1000;
            g_title_work.menu_step = 0;
        }
    } else {
        if (g_game_state.s18000.pad_trig != 0) {
            g_title_work.idle_timer = 0;
        }
        switch (g_title_work.menu_page) {
        case TITLE_PAGE_MAIN:
            title_menu_main();
            break;
        case TITLE_PAGE_DIFFICULTY:
            title_menu_difficulty();
            break;
        case TITLE_PAGE_OPTION_TOGGLE:
            title_menu_option_toggle();
            break;
        case TITLE_PAGE_CHARACTER:
            title_menu_character();
            break;
        case TITLE_PAGE_VIOLENCE:
            title_menu_violence();
            break;
        case TITLE_PAGE_BLOOD_COLOR:
            title_menu_blood_color();
            break;
        case TITLE_PAGE_CONFIRM_FADE:
            g_title_work.sub_state = g_title_work.exit_mode + 2;
            if (g_title_work.sub_state != 4) {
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
        case TITLE_PAGE_RANDOMIZER:
            title_menu_randomizer();
            break;
        }
    }
    title_draw_backdrop_ui();
}

void title_draw_confirm_fade(void) {
    extern s32 title_draw_main_menu();
    extern s32 title_draw_backdrop_ui();
    extern TitleConfirmWork g_title_work;

    title_draw_backdrop_ui();
    if (g_title_work.exit_mode == 1) {
        title_draw_blood_color_menu(g_title_work.cursor);
        title_draw_main_menu(1, 1, 0x1B, 0);
    } else {
        title_draw_main_menu(g_title_work.cursor, g_title_work.cursor, 0, 0);
    }
}

void title_load_default_save(void) {
    extern void rom_archive_load_entry(s32, void *, s32, void *);
    extern TitleSaveGameState g_game_state;

    s32 raw;
    SaveData *buf;
    u8 saved;

    raw = g_arena_room_scratch_buf;
    g_game_state.scratch_buf = raw;
    buf = (SaveData *)((raw + 7) & ~7);
    rom_archive_load_entry(0x1F94, buf, 0, &g_title_default_save_load_ctx);
    saved = g_game_state.save_data.data[0x6E2];
    buf += g_game_state.char_slot;
    g_game_state.save_data = *buf;
    g_game_state.save_data.data[0x6E2] = saved;
}

void title_menu_main(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern TitleMainMenuGameState g_game_state;
    extern TitleMainMenuWork g_title_work;

    g_game_state.game_flags &= ~0x20;
    switch (g_title_work.menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_work.pulse_dir = 2;
        g_title_work.slide_step = 0;
        g_title_work.pulse_val = 0;
        g_title_work.menu_step = 1;
    case TITLE_SUBMENU_OPEN:
        if (g_game_state.game_flags < 0) {
            if ((g_game_state.pad_repeat & 0x4000) && g_title_work.cursor < 2) {
                g_title_work.cursor++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.pad_repeat & 0x1000) && g_title_work.cursor != 0) {
                g_title_work.cursor--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.pulse_val += g_title_work.pulse_dir;
        if (g_title_work.pulse_val == 0 || g_title_work.pulse_val > 0x30) {
            g_title_work.pulse_dir *= -1;
        }
        title_draw_main_menu(g_title_work.cursor, 0, 0, 0);
        if ((g_game_state.pad_confirm & 0x1000) || (g_game_state.pad_hold & 0x800)) {
            switch (g_title_work.cursor) {
            case TITLE_MAIN_CURSOR_LOAD_GAME:
                g_title_work.exit_mode = 0;
                g_title_work.menu_page = 6;
                g_title_work.menu_step = 0;
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, 0xFF, 0);
                pad_rumble_add_ramp(4, 0xFF, 0x3C, 0xA);
                break;
            case TITLE_MAIN_CURSOR_NEW_GAME:
                sndmgr_queue_sfx_3d(0x04060000, 0);
                g_title_work.cursor = 0;
                g_title_work.menu_page = 1;
                g_title_work.menu_step = 0;
                g_title_work.sub_cursor = 0;
                break;
            case TITLE_MAIN_CURSOR_OPTION:
                g_title_work.exit_mode = 2;
                g_title_work.menu_page = 6;
                g_title_work.menu_step = 0;
                break;
            }
        }
        break;
    }
}

void title_menu_difficulty(void) {
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern TitleDiffMenuGameState g_game_state;
    extern TitleDiffMenuWork g_title_work;

    switch (g_title_work.menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_work.alpha_out = 0x80;
        g_title_work.pulse_dir = 2;
        g_title_work.slide_step = 0;
        g_title_work.alpha_in = 0;
        g_title_work.pulse_val = 0;
        g_title_diff_menu_closing = 0;
        g_title_work.menu_step = 1;
        g_title_diff_menu_prev_sel = g_title_work.diff_sel;
    case TITLE_SUBMENU_OPEN:
        g_title_work.alpha_out -= 0x10;
        g_title_work.slide_step++;
        g_title_work.alpha_in += 0x10;
        if (g_title_work.slide_step == 8) {
            g_title_work.alpha_out = 0;
            g_title_work.alpha_in = 0x80;
            g_title_work.menu_step++;
        }
        break;
    case TITLE_SUBMENU_ACTIVE:
        if ((g_game_state.pad_trig & 0x4000) && g_title_work.cursor == 0) {
            g_title_work.cursor++;
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
        if ((g_game_state.pad_trig & 0x1000) && g_title_work.cursor != 0) {
            g_title_work.cursor--;
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
        if (g_title_work.cursor == 0) {
            if ((g_game_state.pad_trig & 0x8000) && g_title_work.diff_sel == 1) {
                g_title_work.diff_sel = 0;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.pad_trig & 0x2000) && g_title_work.diff_sel == 0) {
                g_title_work.diff_sel = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.pulse_val += g_title_work.pulse_dir;
        if (g_title_work.pulse_val == 0 || g_title_work.pulse_val >= 0x31) {
            g_title_work.pulse_dir *= -1;
        }
        if (g_game_state.pad_confirm & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.menu_step = 3;
            g_title_work.diff_sel = g_title_diff_menu_prev_sel;
        }
        if ((g_game_state.pad_confirm & 0x1000) || (g_game_state.pad_hold & 0x800)) {
            if (g_title_work.cursor == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.menu_step = 3;
                g_title_work.diff_sel = 0;
            } else {
                if (g_title_work.diff_sel == 1) {
                    g_game_state.game_flags |= 0x20;
                }
                g_title_work.exit_mode = 1;
                g_title_work.menu_page = 3;
                sndmgr_queue_sfx_3d(0x04060000, 0);
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, 0xFF, 0);
                pad_rumble_add_ramp(4, 0xFF, 0x3C, 0xA);
            }
        }
        break;
    case TITLE_SUBMENU_CLOSE:
        g_title_diff_menu_closing = 1;
        g_title_work.pulse_val = 0;
        g_title_work.alpha_out += 0x10;
        g_title_work.alpha_in -= 0x10;
        if (--g_title_work.slide_step == 0) {
            g_title_work.alpha_out = 0x80;
            g_title_work.alpha_in = 0;
            g_title_work.cursor = 1;
            g_title_work.menu_page = 0;
            g_title_work.menu_step = 0;
        }
        break;
    }

    title_draw_difficulty_menu(g_title_work.cursor);
    title_draw_main_menu(1, 1, 0x1B, g_title_diff_menu_closing);
}

void title_menu_character(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void title_draw_main_menu(s32, s32, s32, s32);
    extern TitleCharMenuGameState g_game_state;
    extern TitleCharMenuWork g_title_work;

    switch (g_title_work.menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_char_menu_cursor = 0;
        g_title_work.alpha_out = 0x80;
        g_title_work.pulse_dir = 2;
        g_title_work.slide_step = 0;
        g_title_work.alpha_in = 0;
        g_title_work.pulse_val = 0;
        g_title_char_menu_closing = 0;
        g_title_work.menu_step = 1;
    case TITLE_SUBMENU_OPEN:
        g_title_work.alpha_out -= 0x10;
        g_title_work.slide_step++;
        g_title_work.alpha_in += 0x10;
        if (g_title_work.slide_step == 8) {
            g_title_work.alpha_out = 0;
            g_title_work.alpha_in = 0x80;
            g_title_work.menu_step++;
        }
        break;
    case TITLE_SUBMENU_ACTIVE:
        if (g_game_state.s18000.pad_trig & 0x4000) {
            if (g_title_work.cursor == 0) {
                g_title_work.cursor++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.pad_trig & 0x1000) {
            if (g_title_work.cursor != 0) {
                g_title_work.cursor--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.cursor == 0) {
            if ((g_game_state.s18000.pad_trig & 0x8000) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.s18000.pad_trig & 0x2000) && g_title_char_menu_cursor == 0) {
                g_title_char_menu_cursor = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.pulse_val += g_title_work.pulse_dir;
        if ((u8)(g_title_work.pulse_val - 1) >= 0x30) {
            g_title_work.pulse_dir *= -1;
        }
        if (g_game_state.s18000.pad_confirm & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.menu_step = 3;
        }
        if ((g_game_state.s18000.pad_confirm & 0x1000) || (g_game_state.s18000.pad_hold & 0x800)) {
            if (g_title_work.cursor == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.menu_step = 3;
                g_title_work.diff_sel = 0;
            } else {
                g_title_work.exit_mode = 1;
                if (sram_read_header_word(g_gfx_bg_zbuf_scratch_addr) & 1) {
                    g_title_work.menu_page = 7;
                } else {
                    g_title_work.menu_page = 4;
                }
                if (g_title_char_menu_cursor & 1) {
                    g_game_state.s18000.scenario_flags |= 0x80000000;
                } else {
                    g_game_state.s18000.scenario_flags &= 0x7FFFFFFF;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case TITLE_SUBMENU_CLOSE:
        g_title_char_menu_closing = 1;
        g_title_work.pulse_val = 0;
        g_title_work.alpha_out += 0x10;
        g_title_work.alpha_in -= 0x10;
        g_title_work.slide_step--;
        if (g_title_work.slide_step == 0) {
            g_title_work.alpha_out = 0x80;
            g_title_work.alpha_in = 0;
            g_title_work.cursor = 1;
            g_title_work.menu_page = 0;
            g_title_work.menu_step = 0;
        }
        break;
    }
    title_draw_character_menu(g_title_work.cursor);
    title_draw_main_menu(1, 1, 0x1B, g_title_char_menu_closing);
}
