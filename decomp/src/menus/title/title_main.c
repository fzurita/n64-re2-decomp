/* menus/title/title_main.c (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define TITLE_PAD_REPEAT_MASK        0x5000
#define TITLE_PAD_REPEAT_TIMING      0xA02
#define TITLE_PAD_ANY_SKIP_MASK      0x9FF
#define TITLE_PAD_START              0x800
#define TITLE_PAD_UP                 0x1000
#define TITLE_PAD_CONFIRM            0x1000
#define TITLE_PAD_RIGHT              0x2000
#define TITLE_PAD_CANCEL             0x2000
#define TITLE_PAD_DOWN               0x4000
#define TITLE_PAD_LEFT               0x8000

#define TITLE_SE_BANK_ID             0x11
#define TITLE_FLAG_EASY_MODE         0x20
#define TITLE_FLAG_FMV_ACTIVE        0x200
#define TITLE_FLAG_ATTRACT_DEMO      0x2000

#define TITLE_ROM_ID_MAIN_BG         0x14BA
#define TITLE_ROM_ID_MENU_TEX        0x14CC
#define TITLE_ROM_ID_LOGO_TEX        0x14D7
#define TITLE_ROM_ID_DEFAULT_SAVE    0x1F94
#define TITLE_EXTRA_TPAGE_OFS        0x100
#define TITLE_SAVE_CONFIG_OFS        0x6E2

#define TITLE_LOGO_INIT_Y            (-0x2E)
#define TITLE_LOGO_INTRO_Y           0xF0
#define TITLE_FADE_CH_ADD            0x100
#define TITLE_FADE_CH_SUB            0x200
#define TITLE_FADE_WHITE_INIT        0x7F80
#define TITLE_FADE_DARK_INIT         0x7C00
#define TITLE_FADE_IN_SPEED          0x400
#define TITLE_FADE_FAST_IN_SPEED     0x1000
#define TITLE_FADE_DEMO_SPEED        0x100
#define TITLE_FADE_CONFIRM_SPEED     0x800
#define TITLE_FADE_OPTION_SPEED      0x1800
#define TITLE_FADE_CONFIRM_START     0x200
#define TITLE_FADE_CONFIRM_COLOR     0x1085

#define TITLE_FLASH_TIMER_INIT       0x36
#define TITLE_FLASH_STEP_INIT        0x16
#define TITLE_DEMO_IDLE_FRAMES       1800

#define TITLE_SFX_START_GAME         0x04000000
#define TITLE_SFX_CURSOR             0x04040000
#define TITLE_SFX_CANCEL             0x04050000
#define TITLE_SFX_DECIDE             0x04060000

#define TITLE_SUBMENU_SLIDE_OFS      0x1B
#define TITLE_SUBMENU_ALPHA_MAX      0x80
#define TITLE_SUBMENU_ALPHA_STEP     0x10
#define TITLE_PULSE_MAX              0x30
#define TITLE_PULSE_LIMIT            0x31
#define TITLE_RUMBLE_RAMP_END        0x3C
#define TITLE_RUMBLE_RAMP_STEP       10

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

typedef s32 (*TitleStateFn)(void);

extern u8 g_game_state[];
extern u8 g_screen_fade_ctrl[];
extern u8 g_title_work[];
extern TitleTexInfo g_title_menu_tex_info;
extern s32 g_pad_rumble_stop_req;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_pad_menu_mode_stack;
extern F5_FPTR_CELL(TitleStateFn) k_title_main_state_tbl;
extern u8 g_pause_disable_flag;
extern u8 g_title_return_mode;
extern s32 g_arena_room_scratch_buf;
extern s32 g_title_tex_heap_cursor;
extern TitleTexInfo g_title_extra_tex_info;
extern s32 g_title_logo_tex_info;
extern s32 g_title_logo_tex_buf;
typedef void (*k_title_menu_substate_tbl_PcFn)(void);
extern F5_FPTR_CELL(k_title_menu_substate_tbl_PcFn) k_title_menu_substate_tbl[];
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

extern void pad_ctrl_set_repeat_config(s32, s16);
extern void bgm_ctrl_stop_all_and_unload(void);
extern void bgm_ctrl_load_player_se_bank(u8, s32);
extern void fmvplay_start_movie(s32);
extern void main_queue_bg_image(s32);
extern void main_queue_video_mode(s32);
extern void title_init_sprites(void);
extern void prim_reset_rdp_cache(void);
extern void mode_ovl_load_and_chain(s32);
extern void title_draw_flash_overlay(void);
extern void title_menu_randomizer(void);
extern void title_menu_violence(void);
extern void title_menu_blood_color(void);
extern void title_menu_option_toggle(void);
extern void title_draw_blood_color_menu(s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void title_draw_difficulty_menu(s32);
extern s32 sram_read_header_word(void *);
extern void title_draw_character_menu(s32);
extern s32 fade_is_channel_done(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_set_channel_rect(s32, s32, s32, void *);
extern void fade_start_channel(s32, s32, s32, s32);
extern void *prim_load_rom_tex(void *, void *, u16, s32);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void task_sleep(s32);
extern void title_draw_backdrop_ui(void);
extern void title_draw_logo(void);
extern void title_draw_main_menu(s32, s32, s32, s32);
void title_load_menu_sprites(void);
void title_load_main_graphics(void);
void title_draw_confirm_fade(void);
void title_menu_main(void);
void title_menu_difficulty(void);
void title_menu_character(void);

void title_main(void) {
    g_main_cached_bg0_id = -1;
    g_main_cached_bg1_id = -1;
    g_pad_menu_mode_stack = 1;
    g_pad_rumble_stop_req = 1;
    pad_ctrl_set_repeat_config(TITLE_PAD_REPEAT_MASK, TITLE_PAD_REPEAT_TIMING);
    g_title_work[0] = 0;
    do {
        if (g_title_work[0] >= 2U) {
            title_draw_logo();
        }
        F5_FPTR_GET((&k_title_main_state_tbl)[g_title_work[0]], TitleStateFn)();
        task_sleep(1);
    } while (1);
}

void title_state_boot(void) {
    bgm_ctrl_stop_all_and_unload();
    bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_ID, 0);
    ((TitleBootFadeCtrl *)g_screen_fade_ctrl)->fade_state = 2;
    task_sleep(1);
    if (((TitleBootGameState *)g_game_state)->game_flags & 2) {
        title_load_menu_sprites();
        while (((TitleBootFadeCtrl *)g_screen_fade_ctrl)->fade_state != 0) {
            task_sleep(1);
        }
        title_load_main_graphics();
        fmvplay_start_movie(0);
        while (((TitleBootGameState *)g_game_state)->game_flags & TITLE_FLAG_FMV_ACTIVE) {
            task_sleep(1);
        }
        if (g_title_return_mode == 2) {
            ((TitleBootGameState *)g_game_state)->game_flags &= ~2;
        }
    } else {
        title_load_menu_sprites();
        title_load_main_graphics();
    }
    g_pause_disable_flag = 1;
    if (((TitleBootGameState *)g_game_state)->game_flags & 8) {
        g_title_work[0] = 3;
        return;
    }
    g_title_work[0] = 1;
}

void title_load_menu_sprites(void) {
    s32 r = F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, g_arena_room_scratch_buf), &g_title_menu_tex_info, TITLE_ROM_ID_MENU_TEX, 1));
    g_title_tex_heap_cursor = r;
}

void title_load_main_graphics(void) {
    s32 r = F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, g_arena_room_scratch_buf), &g_title_menu_tex_info, TITLE_ROM_ID_MENU_TEX, 1));
    g_title_extra_tex_info = g_title_menu_tex_info;
    g_title_tex_heap_cursor = r;
    g_title_extra_tex_info.tpage_offset += TITLE_EXTRA_TPAGE_OFS;
    main_queue_video_mode(0);
    main_queue_bg_image(TITLE_ROM_ID_MAIN_BG);
}

void title_state_init_menu(void) {
    main_queue_video_mode(0);
    prim_load_rom_tex(&g_title_logo_tex_buf, &g_title_logo_tex_info, TITLE_ROM_ID_LOGO_TEX, 0);
    ((TitleInitFadeCtrl *)g_screen_fade_ctrl)->fade_mode = 1;
    ((TitleInitFadeCtrl *)g_screen_fade_ctrl)->fade_timer = 0;
    ((TitleInitWork *)g_title_work)->logo_y = TITLE_LOGO_INIT_Y;
    ((TitleInitWork *)g_title_work)->exit_mode = 0;
    ((TitleInitWork *)g_title_work)->cursor = 0;
    ((TitleInitWork *)g_title_work)->pulse_val = 0;
    ((TitleInitWork *)g_title_work)->pulse_dir = 1;
    ((TitleInitWork *)g_title_work)->sub_state = 0;
    ((TitleInitWork *)g_title_work)->menu_page = 0;
    ((TitleInitWork *)g_title_work)->menu_step = 0;
    ((TitleInitWork *)g_title_work)->menu_flag = 0;
    ((TitleInitWork *)g_title_work)->idle_timer = 0;
    ((TitleInitWork *)g_title_work)->sub_cursor = 0;
    ((TitleInitWork *)g_title_work)->diff_sel = 0;
    ((TitleInitWork *)g_title_work)->flash_timer = 0;
    ((TitleInitWork *)g_title_work)->flash_step = -1;
    if (((TitleInitGameState *)g_game_state)->game_flags & 2) {
        ((TitleInitGameState *)g_game_state)->game_flags &= ~2;
        title_load_main_graphics();
        fade_start_channel(TITLE_FADE_CH_ADD, 0, 7, 1);
        fade_set_channel_rect(0, TITLE_FADE_WHITE_INIT, 0, 0);
        ((TitleInitWork *)g_title_work)->logo_y = TITLE_LOGO_INTRO_Y;
        ((TitleInitWork *)g_title_work)->sub_state = 5;
    } else {
        fade_set_bg_clear_mode(0, 0);
        title_load_main_graphics();
        fade_start_channel(TITLE_FADE_CH_SUB, 0, 7, 1);
        fade_set_channel_rect(0, TITLE_FADE_DARK_INIT, 0, 0);
        ((TitleInitWork *)g_title_work)->fade_delta = -TITLE_FADE_IN_SPEED;
        ((TitleInitWork *)g_title_work)->fade_level = TITLE_FADE_DARK_INIT;
        ((TitleInitWork *)g_title_work)->sub_state = 1;
    }
    title_init_sprites();
    ((TitleInitWork *)g_title_work)->main_state++;
}

void title_state_run_menu(void) {
    prim_reset_rdp_cache();
    F5_FPTR_GET(k_title_menu_substate_tbl[g_title_substate], k_title_menu_substate_tbl_PcFn)();
}

void title_exit_to_game(void) {
    mode_ovl_load_and_chain(7);
}

void title_substate_fade_in(void) {
    ((TitleFadeInWork *)g_title_work)->fade_level += ((TitleFadeInWork *)g_title_work)->fade_delta;
    fade_start_channel(TITLE_FADE_CH_SUB, 0, 7, 1);
    fade_set_channel_rect(0, (s16)((TitleFadeInWork *)g_title_work)->fade_level, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        ((TitleFadeInWork *)g_title_work)->fade_delta = 0;
        ((TitleFadeInWork *)g_title_work)->fade_level = -1;
    }
    if ((((TitleFadeInGameState *)g_game_state)->pad_trig & TITLE_PAD_ANY_SKIP_MASK) || (fade_is_channel_done(0) != 0)) {
        if (((TitleFadeInGameState *)g_game_state)->pad_trig & TITLE_PAD_ANY_SKIP_MASK) {
            sndmgr_queue_sfx_3d(TITLE_SFX_DECIDE, 0);
        }
        ((TitleFadeInWork *)g_title_work)->fade_delta = -TITLE_FADE_FAST_IN_SPEED;
        ((TitleFadeInWork *)g_title_work)->idle_timer = 0;
        ((TitleFadeInWork *)g_title_work)->sub_state = 1;
        ((TitleFadeInWork *)g_title_work)->menu_page = 0;
        ((TitleFadeInWork *)g_title_work)->menu_step = 0;
    }
    title_draw_backdrop_ui();
}

void title_substate_logo_intro(void) {
    switch (((TitleLogoIntroWork *)g_title_work)->menu_page) {
    case TITLE_INTRO_FLASH_INIT:
        fade_set_bg_clear_mode(0, 0);
        ((TitleLogoIntroWork *)g_title_work)->flash_timer = TITLE_FLASH_TIMER_INIT;
        ((TitleLogoIntroWork *)g_title_work)->flash_step = TITLE_FLASH_STEP_INIT;
        ((TitleLogoIntroWork *)g_title_work)->logo_y = 0;
        ((TitleLogoIntroWork *)g_title_work)->menu_page = TITLE_INTRO_TO_MENU;
    case TITLE_INTRO_TO_MENU:
        ((TitleLogoIntroWork *)g_title_work)->sub_state = 1;
        ((TitleLogoIntroWork *)g_title_work)->menu_page = 0;
        break;
    case TITLE_INTRO_SKIP:
        ((TitleLogoIntroWork *)g_title_work)->sub_state = 1;
        ((TitleLogoIntroWork *)g_title_work)->menu_page = 0;
        break;
    }
    title_draw_flash_overlay();
}

void title_substate_menu_loop(void) {
    ((TitleLoopWork *)g_title_work)->fade_level += ((TitleLoopWork *)g_title_work)->fade_delta;
    fade_start_channel(TITLE_FADE_CH_SUB, 0, 7, 1);
    fade_set_channel_rect(0, ((TitleLoopWork *)g_title_work)->fade_level, 0, 0);
    if (fade_is_channel_done(0) != 0) {
        ((TitleLoopWork *)g_title_work)->fade_delta = 0;
        ((TitleLoopWork *)g_title_work)->fade_level = -1;
    }
    ((TitleLoopWork *)g_title_work)->idle_timer++;
    if (((TitleLoopWork *)g_title_work)->idle_timer >= TITLE_DEMO_IDLE_FRAMES) {
        if (((TitleLoopWork *)g_title_work)->idle_timer == TITLE_DEMO_IDLE_FRAMES) {
            ((TitleLoopWork *)g_title_work)->fade_delta = TITLE_FADE_DEMO_SPEED;
            ((TitleLoopWork *)g_title_work)->fade_level = 0;
        } else if (fade_is_channel_done(0) != 0) {
            fade_start_channel(TITLE_FADE_CH_SUB, 0, 7, 1);
            fade_set_channel_rect(0, S16_MAX_VAL, 0, 0);
            ((TitleLoopGameState *)g_game_state)->s18000.game_flags |= TITLE_FLAG_ATTRACT_DEMO;
            if (((TitleLoopGameState *)g_game_state)->s18000.demo_idx & 1) {
                ((TitleLoopGameState *)g_game_state)->s18000.scenario_flags |= S32_SIGN_BIT;
            } else {
                ((TitleLoopGameState *)g_game_state)->s18000.scenario_flags &= S32_MAX_VAL;
            }
            rom_archive_load_entry(k_title_demo_archive_ids[((TitleLoopGameState *)g_game_state)->s18000.demo_idx], &g_title_attract_demo_buf, S32_SIGN_BIT, &g_title_demo_load_ctx);
            ((TitleLoopGameState *)g_game_state)->s18000.demo_idx++;
            if (((TitleLoopGameState *)g_game_state)->s18000.demo_idx >= 6) {
                ((TitleLoopGameState *)g_game_state)->s18000.demo_idx = 0;
            }
            ((TitleLoopWork *)g_title_work)->sub_state = 3;
        }
        if (((TitleLoopGameState *)g_game_state)->s18000.pad_trig & TITLE_PAD_ANY_SKIP_MASK) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, 0);
            ((TitleLoopWork *)g_title_work)->idle_timer = 0;
            ((TitleLoopWork *)g_title_work)->fade_delta = -TITLE_FADE_FAST_IN_SPEED;
            ((TitleLoopWork *)g_title_work)->menu_step = 0;
        }
    } else {
        if (((TitleLoopGameState *)g_game_state)->s18000.pad_trig != 0) {
            ((TitleLoopWork *)g_title_work)->idle_timer = 0;
        }
        switch (((TitleLoopWork *)g_title_work)->menu_page) {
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
            ((TitleLoopWork *)g_title_work)->sub_state = ((TitleLoopWork *)g_title_work)->exit_mode + 2;
            if (((TitleLoopWork *)g_title_work)->sub_state != 4) {
                sndmgr_queue_sfx_3d(TITLE_SFX_START_GAME, 0);
                fade_start_channel(TITLE_FADE_CH_ADD, -TITLE_FADE_CONFIRM_SPEED, 7, 1);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_confirm_fade();
                    title_draw_logo();
                    task_sleep(1);
                }
                fade_start_channel(TITLE_FADE_CH_SUB, TITLE_FADE_CONFIRM_SPEED, 7, 1);
                fade_set_channel_rect(0, TITLE_FADE_CONFIRM_START, TITLE_FADE_CONFIRM_COLOR, 0);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_confirm_fade();
                    title_draw_logo();
                    task_sleep(1);
                }
            } else {
                sndmgr_queue_sfx_3d(TITLE_SFX_DECIDE, 0);
                fade_start_channel(TITLE_FADE_CH_SUB, TITLE_FADE_OPTION_SPEED, 7, 1);
                fade_set_channel_rect(0, TITLE_FADE_CONFIRM_START, TITLE_FADE_CONFIRM_COLOR, 0);
                while (fade_is_channel_done(0) == 0) {
                    title_draw_logo();
                    title_draw_confirm_fade();
                    task_sleep(1);
                }
            }
            fade_start_channel(TITLE_FADE_CH_SUB, 0, 7, 1);
            fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, 0);
            task_sleep(1);
        case TITLE_PAGE_RANDOMIZER:
            title_menu_randomizer();
            break;
        }
    }
    title_draw_backdrop_ui();
}

void title_draw_confirm_fade(void) {
    title_draw_backdrop_ui();
    if (((TitleConfirmWork *)g_title_work)->exit_mode == 1) {
        title_draw_blood_color_menu(((TitleConfirmWork *)g_title_work)->cursor);
        title_draw_main_menu(1, 1, TITLE_SUBMENU_SLIDE_OFS, 0);
    } else {
        title_draw_main_menu(((TitleConfirmWork *)g_title_work)->cursor, ((TitleConfirmWork *)g_title_work)->cursor, 0, 0);
    }
}

void title_load_default_save(void) {
    s32 raw;
    SaveData *buf;
    u8 saved;

    raw = g_arena_room_scratch_buf;
    ((TitleSaveGameState *)g_game_state)->scratch_buf = raw;
    buf = F5_PTR(SaveData, (raw + 7) & ~7);
    rom_archive_load_entry(TITLE_ROM_ID_DEFAULT_SAVE, buf, 0, &g_title_default_save_load_ctx);
    saved = ((TitleSaveGameState *)g_game_state)->save_data.data[TITLE_SAVE_CONFIG_OFS];
    buf += ((TitleSaveGameState *)g_game_state)->char_slot;
    ((TitleSaveGameState *)g_game_state)->save_data = *buf;
    ((TitleSaveGameState *)g_game_state)->save_data.data[TITLE_SAVE_CONFIG_OFS] = saved;
}

void title_menu_main(void) {
    ((TitleMainMenuGameState *)g_game_state)->game_flags &= ~TITLE_FLAG_EASY_MODE;
    switch (((TitleMainMenuWork *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        ((TitleMainMenuWork *)g_title_work)->pulse_dir = 2;
        ((TitleMainMenuWork *)g_title_work)->slide_step = 0;
        ((TitleMainMenuWork *)g_title_work)->pulse_val = 0;
        ((TitleMainMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_OPEN;
    case TITLE_SUBMENU_OPEN:
        if (((TitleMainMenuGameState *)g_game_state)->game_flags < 0) {
            if ((((TitleMainMenuGameState *)g_game_state)->pad_repeat & TITLE_PAD_DOWN) && ((TitleMainMenuWork *)g_title_work)->cursor < 2) {
                ((TitleMainMenuWork *)g_title_work)->cursor++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
            if ((((TitleMainMenuGameState *)g_game_state)->pad_repeat & TITLE_PAD_UP) && ((TitleMainMenuWork *)g_title_work)->cursor != 0) {
                ((TitleMainMenuWork *)g_title_work)->cursor--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
        }
        ((TitleMainMenuWork *)g_title_work)->pulse_val += ((TitleMainMenuWork *)g_title_work)->pulse_dir;
        if (((TitleMainMenuWork *)g_title_work)->pulse_val == 0 || ((TitleMainMenuWork *)g_title_work)->pulse_val > TITLE_PULSE_MAX) {
            ((TitleMainMenuWork *)g_title_work)->pulse_dir *= -1;
        }
        title_draw_main_menu(((TitleMainMenuWork *)g_title_work)->cursor, 0, 0, 0);
        if ((((TitleMainMenuGameState *)g_game_state)->pad_confirm & TITLE_PAD_CONFIRM) || (((TitleMainMenuGameState *)g_game_state)->pad_hold & TITLE_PAD_START)) {
            switch (((TitleMainMenuWork *)g_title_work)->cursor) {
            case TITLE_MAIN_CURSOR_LOAD_GAME:
                ((TitleMainMenuWork *)g_title_work)->exit_mode = 0;
                ((TitleMainMenuWork *)g_title_work)->menu_page = TITLE_PAGE_CONFIRM_FADE;
                ((TitleMainMenuWork *)g_title_work)->menu_step = 0;
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, BYTE_MASK, 0);
                pad_rumble_add_ramp(4, BYTE_MASK, TITLE_RUMBLE_RAMP_END, TITLE_RUMBLE_RAMP_STEP);
                break;
            case TITLE_MAIN_CURSOR_NEW_GAME:
                sndmgr_queue_sfx_3d(TITLE_SFX_DECIDE, 0);
                ((TitleMainMenuWork *)g_title_work)->cursor = 0;
                ((TitleMainMenuWork *)g_title_work)->menu_page = TITLE_PAGE_DIFFICULTY;
                ((TitleMainMenuWork *)g_title_work)->menu_step = 0;
                ((TitleMainMenuWork *)g_title_work)->sub_cursor = 0;
                break;
            case TITLE_MAIN_CURSOR_OPTION:
                ((TitleMainMenuWork *)g_title_work)->exit_mode = 2;
                ((TitleMainMenuWork *)g_title_work)->menu_page = TITLE_PAGE_CONFIRM_FADE;
                ((TitleMainMenuWork *)g_title_work)->menu_step = 0;
                break;
            }
        }
        break;
    }
}

void title_menu_difficulty(void) {
    switch (((TitleDiffMenuWork *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        ((TitleDiffMenuWork *)g_title_work)->alpha_out = TITLE_SUBMENU_ALPHA_MAX;
        ((TitleDiffMenuWork *)g_title_work)->pulse_dir = 2;
        ((TitleDiffMenuWork *)g_title_work)->slide_step = 0;
        ((TitleDiffMenuWork *)g_title_work)->alpha_in = 0;
        ((TitleDiffMenuWork *)g_title_work)->pulse_val = 0;
        g_title_diff_menu_closing = 0;
        ((TitleDiffMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_OPEN;
        g_title_diff_menu_prev_sel = ((TitleDiffMenuWork *)g_title_work)->diff_sel;
    case TITLE_SUBMENU_OPEN:
        ((TitleDiffMenuWork *)g_title_work)->alpha_out -= TITLE_SUBMENU_ALPHA_STEP;
        ((TitleDiffMenuWork *)g_title_work)->slide_step++;
        ((TitleDiffMenuWork *)g_title_work)->alpha_in += TITLE_SUBMENU_ALPHA_STEP;
        if (((TitleDiffMenuWork *)g_title_work)->slide_step == 8) {
            ((TitleDiffMenuWork *)g_title_work)->alpha_out = 0;
            ((TitleDiffMenuWork *)g_title_work)->alpha_in = TITLE_SUBMENU_ALPHA_MAX;
            ((TitleDiffMenuWork *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_ACTIVE:
        if ((((TitleDiffMenuGameState *)g_game_state)->pad_trig & TITLE_PAD_DOWN) && ((TitleDiffMenuWork *)g_title_work)->cursor == 0) {
            ((TitleDiffMenuWork *)g_title_work)->cursor++;
            sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
        }
        if ((((TitleDiffMenuGameState *)g_game_state)->pad_trig & TITLE_PAD_UP) && ((TitleDiffMenuWork *)g_title_work)->cursor != 0) {
            ((TitleDiffMenuWork *)g_title_work)->cursor--;
            sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
        }
        if (((TitleDiffMenuWork *)g_title_work)->cursor == 0) {
            if ((((TitleDiffMenuGameState *)g_game_state)->pad_trig & TITLE_PAD_LEFT) && ((TitleDiffMenuWork *)g_title_work)->diff_sel == 1) {
                ((TitleDiffMenuWork *)g_title_work)->diff_sel = 0;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
            if ((((TitleDiffMenuGameState *)g_game_state)->pad_trig & TITLE_PAD_RIGHT) && ((TitleDiffMenuWork *)g_title_work)->diff_sel == 0) {
                ((TitleDiffMenuWork *)g_title_work)->diff_sel = 1;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
        }
        ((TitleDiffMenuWork *)g_title_work)->pulse_val += ((TitleDiffMenuWork *)g_title_work)->pulse_dir;
        if (((TitleDiffMenuWork *)g_title_work)->pulse_val == 0 || ((TitleDiffMenuWork *)g_title_work)->pulse_val >= TITLE_PULSE_LIMIT) {
            ((TitleDiffMenuWork *)g_title_work)->pulse_dir *= -1;
        }
        if (((TitleDiffMenuGameState *)g_game_state)->pad_confirm & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, 0);
            ((TitleDiffMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_CLOSE;
            ((TitleDiffMenuWork *)g_title_work)->diff_sel = g_title_diff_menu_prev_sel;
        }
        if ((((TitleDiffMenuGameState *)g_game_state)->pad_confirm & TITLE_PAD_CONFIRM) || (((TitleDiffMenuGameState *)g_game_state)->pad_hold & TITLE_PAD_START)) {
            if (((TitleDiffMenuWork *)g_title_work)->cursor == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, 0);
                ((TitleDiffMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_CLOSE;
                ((TitleDiffMenuWork *)g_title_work)->diff_sel = 0;
            } else {
                if (((TitleDiffMenuWork *)g_title_work)->diff_sel == 1) {
                    ((TitleDiffMenuGameState *)g_game_state)->game_flags |= TITLE_FLAG_EASY_MODE;
                }
                ((TitleDiffMenuWork *)g_title_work)->exit_mode = 1;
                ((TitleDiffMenuWork *)g_title_work)->menu_page = TITLE_PAGE_CHARACTER;
                sndmgr_queue_sfx_3d(TITLE_SFX_DECIDE, 0);
                pad_rumble_add_small(7, 0);
                pad_rumble_add_large(9, BYTE_MASK, 0);
                pad_rumble_add_ramp(4, BYTE_MASK, TITLE_RUMBLE_RAMP_END, TITLE_RUMBLE_RAMP_STEP);
            }
        }
        break;
    case TITLE_SUBMENU_CLOSE:
        g_title_diff_menu_closing = 1;
        ((TitleDiffMenuWork *)g_title_work)->pulse_val = 0;
        ((TitleDiffMenuWork *)g_title_work)->alpha_out += TITLE_SUBMENU_ALPHA_STEP;
        ((TitleDiffMenuWork *)g_title_work)->alpha_in -= TITLE_SUBMENU_ALPHA_STEP;
        if (--((TitleDiffMenuWork *)g_title_work)->slide_step == 0) {
            ((TitleDiffMenuWork *)g_title_work)->alpha_out = TITLE_SUBMENU_ALPHA_MAX;
            ((TitleDiffMenuWork *)g_title_work)->alpha_in = 0;
            ((TitleDiffMenuWork *)g_title_work)->cursor = 1;
            ((TitleDiffMenuWork *)g_title_work)->menu_page = TITLE_PAGE_MAIN;
            ((TitleDiffMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_INIT;
        }
        break;
    }

    title_draw_difficulty_menu(((TitleDiffMenuWork *)g_title_work)->cursor);
    title_draw_main_menu(1, 1, TITLE_SUBMENU_SLIDE_OFS, g_title_diff_menu_closing);
}

void title_menu_character(void) {
    switch (((TitleCharMenuWork *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_char_menu_cursor = 0;
        ((TitleCharMenuWork *)g_title_work)->alpha_out = TITLE_SUBMENU_ALPHA_MAX;
        ((TitleCharMenuWork *)g_title_work)->pulse_dir = 2;
        ((TitleCharMenuWork *)g_title_work)->slide_step = 0;
        ((TitleCharMenuWork *)g_title_work)->alpha_in = 0;
        ((TitleCharMenuWork *)g_title_work)->pulse_val = 0;
        g_title_char_menu_closing = 0;
        ((TitleCharMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_OPEN;
    case TITLE_SUBMENU_OPEN:
        ((TitleCharMenuWork *)g_title_work)->alpha_out -= TITLE_SUBMENU_ALPHA_STEP;
        ((TitleCharMenuWork *)g_title_work)->slide_step++;
        ((TitleCharMenuWork *)g_title_work)->alpha_in += TITLE_SUBMENU_ALPHA_STEP;
        if (((TitleCharMenuWork *)g_title_work)->slide_step == 8) {
            ((TitleCharMenuWork *)g_title_work)->alpha_out = 0;
            ((TitleCharMenuWork *)g_title_work)->alpha_in = TITLE_SUBMENU_ALPHA_MAX;
            ((TitleCharMenuWork *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_ACTIVE:
        if (((TitleCharMenuGameState *)g_game_state)->s18000.pad_trig & TITLE_PAD_DOWN) {
            if (((TitleCharMenuWork *)g_title_work)->cursor == 0) {
                ((TitleCharMenuWork *)g_title_work)->cursor++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
        }
        if (((TitleCharMenuGameState *)g_game_state)->s18000.pad_trig & TITLE_PAD_UP) {
            if (((TitleCharMenuWork *)g_title_work)->cursor != 0) {
                ((TitleCharMenuWork *)g_title_work)->cursor--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
        }
        if (((TitleCharMenuWork *)g_title_work)->cursor == 0) {
            if ((((TitleCharMenuGameState *)g_game_state)->s18000.pad_trig & TITLE_PAD_LEFT) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
            if ((((TitleCharMenuGameState *)g_game_state)->s18000.pad_trig & TITLE_PAD_RIGHT) && g_title_char_menu_cursor == 0) {
                g_title_char_menu_cursor = 1;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR, 0);
            }
        }
        ((TitleCharMenuWork *)g_title_work)->pulse_val += ((TitleCharMenuWork *)g_title_work)->pulse_dir;
        if ((u8)(((TitleCharMenuWork *)g_title_work)->pulse_val - 1) >= TITLE_PULSE_MAX) {
            ((TitleCharMenuWork *)g_title_work)->pulse_dir *= -1;
        }
        if (((TitleCharMenuGameState *)g_game_state)->s18000.pad_confirm & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, 0);
            ((TitleCharMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_CLOSE;
        }
        if ((((TitleCharMenuGameState *)g_game_state)->s18000.pad_confirm & TITLE_PAD_CONFIRM) || (((TitleCharMenuGameState *)g_game_state)->s18000.pad_hold & TITLE_PAD_START)) {
            if (((TitleCharMenuWork *)g_title_work)->cursor == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, 0);
                ((TitleCharMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_CLOSE;
                ((TitleCharMenuWork *)g_title_work)->diff_sel = 0;
            } else {
                ((TitleCharMenuWork *)g_title_work)->exit_mode = 1;
                if (sram_read_header_word(F5_PTR(void, g_gfx_bg_zbuf_scratch_addr)) & 1) {
                    ((TitleCharMenuWork *)g_title_work)->menu_page = TITLE_PAGE_RANDOMIZER;
                } else {
                    ((TitleCharMenuWork *)g_title_work)->menu_page = TITLE_PAGE_VIOLENCE;
                }
                if (g_title_char_menu_cursor & 1) {
                    ((TitleCharMenuGameState *)g_game_state)->s18000.scenario_flags |= S32_SIGN_BIT;
                } else {
                    ((TitleCharMenuGameState *)g_game_state)->s18000.scenario_flags &= S32_MAX_VAL;
                }
                sndmgr_queue_sfx_3d(TITLE_SFX_DECIDE, 0);
            }
        }
        break;
    case TITLE_SUBMENU_CLOSE:
        g_title_char_menu_closing = 1;
        ((TitleCharMenuWork *)g_title_work)->pulse_val = 0;
        ((TitleCharMenuWork *)g_title_work)->alpha_out += TITLE_SUBMENU_ALPHA_STEP;
        ((TitleCharMenuWork *)g_title_work)->alpha_in -= TITLE_SUBMENU_ALPHA_STEP;
        ((TitleCharMenuWork *)g_title_work)->slide_step--;
        if (((TitleCharMenuWork *)g_title_work)->slide_step == 0) {
            ((TitleCharMenuWork *)g_title_work)->alpha_out = TITLE_SUBMENU_ALPHA_MAX;
            ((TitleCharMenuWork *)g_title_work)->alpha_in = 0;
            ((TitleCharMenuWork *)g_title_work)->cursor = 1;
            ((TitleCharMenuWork *)g_title_work)->menu_page = TITLE_PAGE_MAIN;
            ((TitleCharMenuWork *)g_title_work)->menu_step = TITLE_SUBMENU_INIT;
        }
        break;
    }
    title_draw_character_menu(((TitleCharMenuWork *)g_title_work)->cursor);
    title_draw_main_menu(1, 1, TITLE_SUBMENU_SLIDE_OFS, g_title_char_menu_closing);
}
