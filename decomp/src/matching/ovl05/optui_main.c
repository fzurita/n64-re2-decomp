/* Merged Pure-C TU: ovl05/ovl05_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

enum OptuiPageId {
    OPTUI_PAGE_MAIN         = 0,
    OPTUI_PAGE_KEY_CONFIG   = 1,
    OPTUI_PAGE_SOUND        = 2,
    OPTUI_PAGE_DISPLAY      = 3,
    OPTUI_PAGE_QUIT_CONFIRM = 4
};

enum OptuiSoundCursorItem {
    OPTUI_SND_CURSOR_STEREO  = 0,
    OPTUI_SND_CURSOR_BGM_VOL = 1,
    OPTUI_SND_CURSOR_SE_VOL  = 2,
    OPTUI_SND_CURSOR_MONO    = 4
};

typedef struct {
    u8 pad0[0xA];
    s16 top_v;
    u8 padC[0x5A - 0xC];
    s16 bot_v;
    u8 pad5C[0x6E - 0x5C];
    s16 left_v;
    u8 pad70[0x82 - 0x70];
    s16 right_v;
    u8 pad84[0x8C - 0x84];
} OptuiKeycfgArrowGroup;
typedef struct {
    u8 pad0[0x538];
    u8 frame_parity;
} OptuiFrameBufState;
typedef struct {
    u8 pad0[0x2C];
    s32 cam_ptr;
} OptuiCamState;
typedef struct {
    u8 pad0[0x1827C];
    OptuiCamState *cam_state;
    u8 pad1[0x18538 - 0x18280];
    u8 frame_parity;
    u8 pad2[0x215FD - 0x18539];
    u8 room_light_idx;
} OptuiInitGameState;
typedef struct {
    u8 pad0[0xE];
    s8 fade_mode;
    u8 pad1[0xCB - 0xF];
    u8 pad_cb_flag;
} OptuiInitFadeCtrl;
typedef struct {
    u8 pad0[0x1827C];
    s32 *cam_state;
    u8 pad1[0x19A3C - 0x18280];
    s32 sys_flags;
    u8 pad2[0x215FC - 0x19A40];
    s16 room_light_idx;
} OptuiExitGameState;
typedef struct {
    u8 pad0[0xE];
    s8 fade_mode;
    u8 pad1[0xCB - 0xF];
    u8 pad_cb_flag;
} OptuiExitFadeCtrl;
typedef struct {
    u8 pad[0x1825E];
    u16 pad_start_trig;
} OptuiDispatchGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 pad_rep;
        u8 pad25E[0xA];
        u32 pad_trig;
        u8 pad26C[0x2CD];
        u8 sound_mode;
        u8 pad53A[0x1502];
        s32 sys_flags;
    } s18000;
    u8 pad19A40[0x65C0];
    struct {
        u8 pad0[0x148E];
        u8 ctrl_scheme;
    } s20000;
} OptuiMainGameState;
typedef struct {
    u8 base_idx;
    u8 count;
} OptuiPageRange;
typedef struct {
    u8 flags;
    u8 pad1[7];
} OptuiLabelFlagEntry;
typedef struct {
    u8 pad[0x204];
    s32 ot_ptr;
} OptuiSprtOtState;
typedef struct {
    u8 raw[0x14];
} OptuiKeycfgSprt;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_rep;
    u8 pad1825E[0xA];
    u32 pad_trig;
    u8 pad1826C[0x17D0];
    s32 sys_flags;
    u8 pad19A40[0x7A4E];
    u8 ctrl_scheme;
    u8 pad2148F[0x19];
    u32 unlock_flags;
} OptuiKeycfgGameState;
typedef struct {
    u8 pad0[0x6E];
    s16 left_v;
    u8 pad70[0x12];
    s16 right_v;
    u8 pad84[0x8];
} OptuiKeycfgArrowHit;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x25C];
        u16 pad_rep;
        u8 pad25E[0xA];
        u32 pad_trig;
        u8 pad26C[0x2CD];
        s8 sound_mode;
        u8 pad53A[0x1502];
        s32 sys_flags;
    } s18000;
} OptuiSoundGameState;
typedef struct {
    u8 pad00[2];
    s8 slot_id;
    u8 pad03[1];
    s16 vol_l;
    s16 vol_r;
} OptuiBgmSlotState;
typedef struct {
    s8 flags;
    u8 pad01[7];
} OptuiSoundLabelEntry;
typedef struct {
    u8 pad[0x18268];
    s32 pad_trig;
} OptuiDispGameState;
typedef struct {
    u8 pad[0xCB];
    u8 pad_cb_flag;
} OptuiDispFadeCtrl;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_rep;
    u8 pad1825E[0xA];
    s32 pad_trig;
    u8 pad1826C[0x17D0];
    s32 sys_flags;
} OptuiQuitGameState;
typedef struct {
    u8 base_idx;
    u8 count;
} OptuiQuitPageRange;
typedef struct {
    s8 flags;
    u8 pad[7];
} OptuiQuitLabelEntry;
typedef struct {
    u8 pad00[0x18539];
    u8 sound_mode;
    u8 pad1853A[0x8F54];
    u8 ctrl_scheme;
} OptuiRefreshGameState;
typedef struct {
    s8 flags;
    u8 pad[7];
} OptuiRefreshLabelEntry;
typedef struct {
    u8 pad00[2];
    u8 sound_cursor;
} OptuiCursorSet;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} Glyph4;
typedef struct {
    u8 flags;
    u8 page_id;
    u8 sub_id;
    u8 str_id;
    s16 x;
    s16 y;
} OptuiLabelDesc;
typedef struct {
    u32 rgba_tag;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 pad1A;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    s16 pad22;
    void *tex;
} OptuiTextPoly;
typedef struct {
    u8 pad0[0x200];
    void *ot_ptr;
    u8 pad204[0x334];
    u8 frame_parity;
} OptuiTextOtState;
typedef struct {
    u16 v[6];
} Arr6;
typedef struct {
    u8 u, v, w, h;
} TexInfo;
typedef struct {
    u32 tag;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1A;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad22;
    void *tex_info;
} PolyFT4;
typedef struct {
    u8 pad00[0x204];
    s32 ot_ptr;
} OptuiDigitOtState;
typedef struct {
    u8 base_idx;
    u8 count;
} OptuiVolPageRange;
typedef struct {
    u8 flags;
    u8 pad[7];
} OptuiVolLabelEntry;

extern u8 g_optui_cur_page;
extern void (*k_optui_main_state_tbl[])(void);
extern u8 g_optui_poly_buffers[];
extern u8 g_optui_status_flags;
extern u8 g_optui_fade_out_phase;
extern u8 g_optui_subpage_bg_idx;
extern s32 g_arena_asset_work_buf;
extern s32 g_main_active_bg_id;
extern s32 g_optui_tex_heap_cursor;
extern s32 g_optui_saved_video_mode;
extern s32 g_optui_saved_bg_image;
extern u8 g_optui_keycfg_preset;
extern u8 g_optui_subpage_loaded_flag;
extern u8 g_optui_unused_flag;
extern u8 g_optui_vol_step_size;
extern u8 g_optui_saved_pad_cb;
extern u8 g_optui_saved_room_light_idx;
extern s32 g_optui_saved_cam_ptr;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern void (*k_optui_page_dispatch_tbl[])(void);
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern u8 g_optui_vol_repeat_timer;
extern u8 g_optui_keycfg_saved_preset;
extern u8 g_pad_control_scheme;
extern OptuiBgmSlotState g_snd_bgm_slot_states[];
extern u8 k_optui_keycfg_item_base;
extern u32 k_optui_keycfg_label_masks[];
extern u8 k_optui_menu_strings[];
extern Arr6 k_optui_vol_digit_x;
extern Arr6 k_optui_vol_digit_y;
extern u8 g_optui_vol_digit_glyphs[];
extern s32 g_gfx_bg_color_buf_0;
extern s32 g_optui_subpage_load_ctx;
extern s32 g_optui_subpage_tex_info;

extern s32 task_sleep();
extern s32 fade_is_channel_done();
extern void fade_set_channel_rect();
extern void fade_set_bg_clear_mode();
extern s32 gfx_get_video_mode_idx();
extern void main_queue_video_mode();
extern s32 prim_load_rom_tex();
extern void task_suspend();
extern void pad_ctrl_set_repeat_config();
extern void main_queue_bg_image();
extern void main_request_bg_zbuf_clear();
extern void task_exit();
extern void task_resume();
extern s32 prim_draw_sprt(s32, OptuiKeycfgSprt *, s32, s32);
extern void se_bank_apply_master_volume(s32);
extern void bgm_ctrl_set_stereo_mode(s32);
extern void bgmseq_set_slot_volume(s32, s32, s32);
extern void prim_reset_rdp_cache(void);
extern u32 camutil_bswap32(u32);
extern s32 rom_archive_load_entry();
extern void gfx_set_active_bg_image();
void optui_init(void);
void optui_dispatch_page(void);
void optui_draw_keycfg_sprites(void);
void optui_refresh_page_labels(void);
void optui_draw_menu_text(void);
void optui_draw_volume_digits(void *arg0);
void optui_format_volume_digits(s32 arg0, u32 arg1, s32 arg2);

void optui_update_keycfg_arrows(void) {
    extern OptuiKeycfgArrowGroup g_optui_keycfg_arrows[4];
    extern u8 g_optui_page_cursors[];

    g_optui_keycfg_arrows[3].left_v = 0;
    g_optui_keycfg_arrows[2].left_v = 0;
    g_optui_keycfg_arrows[1].left_v = 0;
    g_optui_keycfg_arrows[0].left_v = 0;
    g_optui_keycfg_arrows[3].right_v = 0;
    g_optui_keycfg_arrows[2].right_v = 0;
    g_optui_keycfg_arrows[1].right_v = 0;
    g_optui_keycfg_arrows[0].right_v = 0;
    if (g_optui_page_cursors[g_optui_cur_page] == 4) {
        g_optui_keycfg_arrows[3].top_v = 0;
        g_optui_keycfg_arrows[2].top_v = 0;
        g_optui_keycfg_arrows[1].top_v = 0;
        g_optui_keycfg_arrows[0].top_v = 0;
        g_optui_keycfg_arrows[3].bot_v = 0x20;
        g_optui_keycfg_arrows[2].bot_v = 0x20;
        g_optui_keycfg_arrows[1].bot_v = 0x20;
        g_optui_keycfg_arrows[0].bot_v = 0x20;
    } else {
        g_optui_keycfg_arrows[3].top_v = 0x20;
        g_optui_keycfg_arrows[2].top_v = 0x20;
        g_optui_keycfg_arrows[1].top_v = 0x20;
        g_optui_keycfg_arrows[0].top_v = 0x20;
        g_optui_keycfg_arrows[3].bot_v = 0;
        g_optui_keycfg_arrows[2].bot_v = 0;
        g_optui_keycfg_arrows[1].bot_v = 0;
        g_optui_keycfg_arrows[0].bot_v = 0;
    }
}

void optui_main(void) {
    extern OptuiFrameBufState g_game_state_hi;
    extern u8 g_optui_main_state;
    extern void *g_optui_poly_cursor;

    s32 da = 1, db = 2;
    optui_init();
    while (1) {
        g_optui_poly_cursor = &g_optui_poly_buffers[g_game_state_hi.frame_parity * 0xE10];
        k_optui_main_state_tbl[g_optui_main_state]();
        optui_refresh_page_labels();
        if (g_optui_cur_page != 1) {
            optui_draw_menu_text();
        } else {
            optui_draw_keycfg_sprites();
        }
        task_sleep(1);
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
    }
}

void optui_state_active(void) {
    optui_dispatch_page();
}

s32 optui_state_fade_in(void) {
    extern s32 fade_start_channel();
    extern s32 n64_sched_set_audio_pause();
    extern u8 g_optui_main_state;

    s32 var_v0;
    s32 pad[2];

    var_v0 = fade_is_channel_done(0);
    if (var_v0 != 0) {
        fade_start_channel(0x200, 0, 7, 1);
        g_optui_status_flags &= 0xF7;
        g_optui_main_state = 1;
        var_v0 = n64_sched_set_audio_pause(1);
    }
    return var_v0;
}

void optui_state_start_fade_out(void) {
    extern void fade_start_channel();
    extern void n64_sched_set_audio_pause();
    extern u8 g_optui_main_state;
    extern u8 g_optui_next_page;

    s32 sp10[2];

    n64_sched_set_audio_pause(0);
    if (g_optui_status_flags & 8) {
        fade_start_channel(0x200, 0xC00, 7, 1);
        if (g_optui_next_page != 3 && g_optui_cur_page != 3 && g_optui_next_page != 1 && g_optui_cur_page != 1) {
            sp10[0] = 0x3000;
            sp10[1] = 0x40018F00;
            fade_set_channel_rect(0, 0, 0xFFFF, sp10);
        } else {
            fade_set_channel_rect(0, 0, 0xFFFF, NULL);
        }
    } else {
        fade_start_channel(0x200, 0x1800, 7, 1);
        fade_set_channel_rect(0, 0, 0xFFFF, NULL);
    }
    if (g_optui_fade_out_phase != 0) {
        g_optui_main_state = 3;
        g_optui_fade_out_phase = 0;
    } else {
        g_optui_fade_out_phase = 1;
    }
}

void optui_state_finish_fade_out(void) {
    extern void fade_start_channel();
    extern u8 k_optui_page_item_ranges[];
    extern u8 g_optui_label_entries[];
    extern u8 g_optui_page_cursors[];
    extern u8 g_optui_main_state;
    extern u8 g_optui_next_page;

    s32 sp10[2];

    if (fade_is_channel_done(0) != 0) {
        g_optui_label_entries[(k_optui_page_item_ranges[g_optui_cur_page * 2] + g_optui_page_cursors[g_optui_cur_page]) * 8] = 5;
        if (g_optui_status_flags & 8) {
            fade_start_channel(0x200, -0xC00, 7, 1);
            if (g_optui_next_page == 3 || g_optui_cur_page == 3 || g_optui_next_page == 1 || g_optui_cur_page == 1) {
                if (g_optui_next_page == 3 || g_optui_next_page == 1) {
                    fade_set_bg_clear_mode(4, 1);
                    g_optui_status_flags |= 1;
                    fade_set_bg_clear_mode(3, 0);
                    if (g_optui_next_page == 3) {
                        g_optui_subpage_bg_idx = 1;
                    } else {
                        g_optui_subpage_bg_idx = 0;
                    }
                    g_optui_main_state = 5;
                } else {
                    fade_set_bg_clear_mode(4, 1);
                    g_optui_main_state = 0;
                    g_optui_status_flags &= ~1;
                }
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
            } else {
                sp10[0] = 0x3000;
                sp10[1] = 0x40018F00;
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, sp10);
                g_optui_main_state = 0;
            }
            g_optui_cur_page = g_optui_next_page;
        } else {
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 1, 0);
            g_optui_main_state = 4;
        }
    }
}

void optui_init(void) {
    extern void fade_start_channel();
    extern OptuiInitGameState g_game_state;
    extern OptuiInitFadeCtrl g_screen_fade_ctrl;
    extern s32 g_pad_menu_mode_stack;
    extern s32 g_optui_font_tex_info;
    extern u8 g_optui_page_cursors[5];
    extern u8 g_optui_main_state;
    extern u8 g_optui_highlight_phase;
    extern u8 g_optui_next_page;
    extern s32 g_optui_highlight_rgba;

    u8 saved;
    s32 pad[4];

    g_optui_subpage_loaded_flag = 0;
    g_pad_menu_mode_stack = (g_pad_menu_mode_stack << 1) | 1;
    task_suspend(0);
    g_optui_saved_bg_image = g_main_active_bg_id;
    g_optui_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    fade_set_bg_clear_mode(4, 1);
    saved = g_game_state.frame_parity;
    g_game_state.frame_parity = 0;
    fade_set_channel_rect(0, 0x7FFF, 1, 0);
    g_game_state.frame_parity = 1;
    fade_set_channel_rect(0, 0x7FFF, 1, 0);
    {
        u8 cb = g_screen_fade_ctrl.pad_cb_flag;
        g_screen_fade_ctrl.pad_cb_flag = 0;
        g_game_state.frame_parity = saved;
        g_optui_saved_pad_cb = cb;
    }
    pad_ctrl_set_repeat_config(0xF00C, 0xC04);
    g_screen_fade_ctrl.fade_mode = 0;
    g_optui_saved_room_light_idx = g_game_state.room_light_idx;
    if (g_game_state.cam_state != NULL) {
        g_optui_saved_cam_ptr = g_game_state.cam_state->cam_ptr;
    }
    g_optui_main_state = 0;
    g_optui_highlight_phase = 0;
    g_optui_highlight_rgba = 0x2C808080;
    g_optui_status_flags = 0;
    g_optui_subpage_bg_idx = 0;
    g_optui_keycfg_preset = 0;
    g_optui_next_page = 0;
    g_optui_cur_page = 0;
    g_optui_page_cursors[0] = 0;
    g_optui_page_cursors[1] = 0;
    g_optui_page_cursors[2] = 0;
    g_optui_page_cursors[3] = 0;
    g_optui_page_cursors[4] = 0;
    g_optui_fade_out_phase = 0;
    g_optui_unused_flag = 0;
    g_optui_vol_step_size = 0;
    g_optui_tex_heap_cursor = prim_load_rom_tex(g_arena_asset_work_buf + 0x3B800, &g_optui_font_tex_info, 0x14C8, 1);
    fade_start_channel(0x200, -0x1800, 7, 1);
}

void optui_exit(void) {
    extern OptuiExitGameState g_game_state;
    extern OptuiExitFadeCtrl g_screen_fade_ctrl;
    extern u32 g_pad_menu_mode_stack;

    s32 pad[2];

    g_screen_fade_ctrl.pad_cb_flag = g_optui_saved_pad_cb;
    if (g_optui_status_flags & 0x10) {
        g_game_state.sys_flags |= 0x1000;
    }
    if (!(g_game_state.sys_flags & 0x08000000)) {
        if (g_game_state.cam_state != NULL) {
            (*(s32 *)((s8 *)(g_game_state.cam_state) + (0x2C))) = g_optui_saved_cam_ptr;
        }
        g_screen_fade_ctrl.fade_mode = 2;
        g_game_state.room_light_idx = g_optui_saved_room_light_idx;
        fade_set_bg_clear_mode(0, 0);
    }
    task_resume(0);
    main_queue_video_mode(g_optui_saved_video_mode);
    g_main_cached_bg1_id = -1;
    g_main_cached_bg0_id = -1;
    g_pad_menu_mode_stack >>= 1;
    main_queue_bg_image(g_optui_saved_bg_image);
    main_request_bg_zbuf_clear();
    task_exit();
}

void optui_dispatch_page(void) {
    extern f32 sndmgr_queue_sfx_3d();
    extern OptuiDispatchGameState g_game_state;
    extern u8 g_optui_main_state;

    if ((g_optui_status_flags & 0xC) == 0) {
        if (g_game_state.pad_start_trig & 0x100) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_optui_main_state = 2;
            return;
        }
        k_optui_page_dispatch_tbl[g_optui_cur_page]();
    }
}

void optui_page_main(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern OptuiMainGameState g_game_state;
    extern OptuiPageRange k_optui_page_item_ranges[];
    extern OptuiLabelFlagEntry g_optui_label_entries[];
    extern u8 g_optui_page_cursors[];
    extern u8 g_optui_main_state;
    extern u8 g_optui_highlight_phase;
    extern u8 g_optui_next_page;
    extern u32 g_optui_highlight_rgba;

    optui_update_keycfg_arrows();
    if (g_game_state.s18000.pad_trig & 0x2000) {
        g_optui_status_flags |= 4;
        g_optui_main_state = 2;
        sndmgr_queue_sfx_3d(0x04050000, 0);
    } else if (g_game_state.s18000.pad_trig & 0x1000) {
        if (g_optui_page_cursors[g_optui_cur_page] == 4) {
            g_optui_status_flags |= 4;
            g_optui_main_state = 2;
            sndmgr_queue_sfx_3d(0x04050000, 0);
        } else {
            g_optui_status_flags |= 8;
            g_optui_main_state = 2;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            g_optui_next_page = g_optui_page_cursors[g_optui_cur_page] + 1;
            switch (g_optui_next_page) {
            case OPTUI_PAGE_MAIN:
                break;
            case OPTUI_PAGE_KEY_CONFIG:
                g_optui_keycfg_preset = g_optui_keycfg_saved_preset = g_game_state.s20000.ctrl_scheme;
                break;
            case OPTUI_PAGE_SOUND:
                g_optui_vol_step_size = 1;
                g_optui_vol_repeat_timer = 0;
                optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_next_page);
                optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_next_page);
                if (g_game_state.s18000.sound_mode != 0) {
                    g_optui_page_cursors[g_optui_next_page] = 4;
                } else {
                    g_optui_page_cursors[g_optui_next_page] = 0;
                }
                break;
            case OPTUI_PAGE_DISPLAY:
            case OPTUI_PAGE_QUIT_CONFIRM:
                g_optui_page_cursors[g_optui_next_page] = 0;
                break;
            }
        }
    } else if (g_game_state.s18000.sys_flags < 0) {
        if (g_game_state.s18000.pad_rep & 0x1000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            g_optui_page_cursors[g_optui_cur_page]--;
            if (g_optui_page_cursors[g_optui_cur_page] == 0xFF) {
                g_optui_page_cursors[g_optui_cur_page] = 0;
            } else {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.pad_rep & 0x4000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            g_optui_page_cursors[g_optui_cur_page]++;
            if (g_optui_page_cursors[g_optui_cur_page] == 5) {
                g_optui_page_cursors[g_optui_cur_page] = 4;
            } else {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
    }
}

void optui_draw_keycfg_sprites(void) {
    extern OptuiSprtOtState g_game_state_hi;
    extern OptuiKeycfgSprt g_optui_keycfg_arrows[][7];

    OptuiKeycfgSprt *p = &g_optui_keycfg_arrows[0][0];
    s32 i = 7;
    p += g_optui_keycfg_preset * 7;

    do {
        g_game_state_hi.ot_ptr = prim_draw_sprt(g_game_state_hi.ot_ptr, p, 0, 0);
        p++;
        i--;
    } while (i != 0);
}

void optui_page_key_config(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern OptuiKeycfgGameState g_game_state;
    extern OptuiKeycfgArrowHit g_optui_keycfg_arrows[4];
    extern u8 g_optui_page_cursors[];
    extern u8 g_optui_main_state;
    extern u8 g_optui_highlight_phase;
    extern u8 g_optui_next_page;
    extern u32 g_optui_highlight_rgba;

    if (g_game_state.pad_trig & 0x2000) {
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = 0x2C808080;
        g_optui_next_page = 0;
        g_optui_status_flags |= 8;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }
    if ((g_game_state.pad_trig & 0x1000) && g_optui_page_cursors[g_optui_cur_page] == 4) {
        if (g_optui_keycfg_preset & 1) {
            g_game_state.unlock_flags &= ~1;
        } else {
            g_game_state.unlock_flags |= 1;
        }
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = 0x2C808080;
        g_optui_next_page = 0;
        g_optui_status_flags |= 8;
        g_game_state.ctrl_scheme = g_optui_keycfg_preset;
        g_pad_control_scheme = g_optui_keycfg_preset;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }
    optui_update_keycfg_arrows();
    if (g_game_state.sys_flags < 0) {
        if (g_game_state.pad_rep & 0x1000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            if (g_optui_page_cursors[g_optui_cur_page] == 4) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            g_optui_page_cursors[g_optui_cur_page] = g_optui_keycfg_preset;
        }
        if (g_game_state.pad_rep & 0x4000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            if (g_optui_page_cursors[g_optui_cur_page] != 4) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            g_optui_page_cursors[g_optui_cur_page] = 4;
        }
        if ((g_game_state.pad_rep & 0x8000) && g_optui_page_cursors[g_optui_cur_page] != 4) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if (--g_optui_keycfg_preset == 0xFF) {
                g_optui_keycfg_preset = 3;
            }
            g_optui_page_cursors[g_optui_cur_page] = g_optui_keycfg_preset;
        }
        if ((g_game_state.pad_rep & 0x2000) && g_optui_page_cursors[g_optui_cur_page] != 4) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if (++g_optui_keycfg_preset == 4) {
                g_optui_keycfg_preset = 0;
            }
            g_optui_page_cursors[g_optui_cur_page] = g_optui_keycfg_preset;
        }
    }
    if ((g_game_state.pad_rep & 0x8000) && g_optui_page_cursors[g_optui_cur_page] != 4) {
        g_optui_keycfg_arrows[3].left_v = 0x20;
        g_optui_keycfg_arrows[2].left_v = 0x20;
        g_optui_keycfg_arrows[1].left_v = 0x20;
        g_optui_keycfg_arrows[0].left_v = 0x20;
    }
    if ((g_game_state.pad_rep & 0x2000) && g_optui_page_cursors[g_optui_cur_page] != 4) {
        g_optui_keycfg_arrows[3].right_v = 0x20;
        g_optui_keycfg_arrows[2].right_v = 0x20;
        g_optui_keycfg_arrows[1].right_v = 0x20;
        g_optui_keycfg_arrows[0].right_v = 0x20;
    }
    optui_draw_keycfg_sprites();
}

void optui_page_sound(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern OptuiSoundGameState g_game_state;
    extern u8 k_optui_page_item_ranges[][2];
    extern OptuiSoundLabelEntry g_optui_label_entries[];
    extern u8 g_optui_page_cursors[];
    extern s8 g_optui_main_state;
    extern s8 g_optui_highlight_phase;
    extern s8 g_optui_next_page;
    extern s32 g_optui_highlight_rgba;

    optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_cur_page);
    optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_cur_page);

    if ((g_game_state.s18000.pad_trig & 0x2000) ||
        ((g_game_state.s18000.pad_trig & 0x1000) && g_optui_page_cursors[g_optui_cur_page] == 3)) {
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = 0x2C808080;
        g_optui_next_page = 0;
        g_optui_status_flags |= 8;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }

    if (g_game_state.s18000.pad_trig & 0x1000) {
        return;
    }

    if (g_game_state.s18000.pad_rep & 0xA000) {
        if (g_optui_vol_repeat_timer >= 10) {
            g_optui_vol_repeat_timer--;
            g_optui_vol_step_size = 10;
        }
    } else {
        g_optui_vol_step_size = 1;
        g_optui_vol_repeat_timer = 0;
    }

    if (g_game_state.s18000.sys_flags < 0) {
        if (g_game_state.s18000.pad_rep & 0x1000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            if (g_optui_page_cursors[g_optui_cur_page] < 4) {
                g_optui_page_cursors[g_optui_cur_page]--;
                if (g_optui_page_cursors[g_optui_cur_page] == 0xFF) {
                    g_optui_page_cursors[g_optui_cur_page] = 0;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        if (g_game_state.s18000.pad_rep & 0x4000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            if (g_optui_page_cursors[g_optui_cur_page] == 0 || g_optui_page_cursors[g_optui_cur_page] == 4) {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + g_optui_page_cursors[g_optui_cur_page]].flags = 1;
            } else {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            }
            if (g_optui_page_cursors[g_optui_cur_page] < 4) {
                g_optui_page_cursors[g_optui_cur_page]++;
                if (g_optui_page_cursors[g_optui_cur_page] == 4) {
                    g_optui_page_cursors[g_optui_cur_page] = 3;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            } else {
                g_optui_page_cursors[g_optui_cur_page] = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.pad_rep & 0x8000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            switch (g_optui_page_cursors[g_optui_cur_page]) {
            case OPTUI_SND_CURSOR_STEREO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0]].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = 4;
                g_game_state.s18000.sound_mode = 1;
                bgm_ctrl_set_stereo_mode(1);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            case OPTUI_SND_CURSOR_BGM_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_bgm_master_vol -= g_optui_vol_step_size;
                if (g_snd_bgm_master_vol >= 101) {
                    g_snd_bgm_master_vol = 0;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 7].flags = 1;
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].slot_id, g_snd_bgm_slot_states[0].vol_l, g_snd_bgm_slot_states[0].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[1].slot_id, g_snd_bgm_slot_states[1].vol_l, g_snd_bgm_slot_states[1].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[2].slot_id, g_snd_bgm_slot_states[2].vol_l, g_snd_bgm_slot_states[2].vol_r);
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_SE_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_se_master_vol -= g_optui_vol_step_size;
                if (g_snd_se_master_vol >= 101) {
                    g_snd_se_master_vol = 0;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 11].flags = 1;
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_MONO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 4].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = 0;
                g_game_state.s18000.sound_mode = 0;
                bgm_ctrl_set_stereo_mode(0);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            }
        }
        if (g_game_state.s18000.pad_rep & 0x2000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            switch (g_optui_page_cursors[g_optui_cur_page]) {
            case OPTUI_SND_CURSOR_STEREO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0]].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = 4;
                g_game_state.s18000.sound_mode = 1;
                bgm_ctrl_set_stereo_mode(1);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            case OPTUI_SND_CURSOR_BGM_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_bgm_master_vol += g_optui_vol_step_size;
                if (g_snd_bgm_master_vol >= 101) {
                    g_snd_bgm_master_vol = 100;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 9].flags = 1;
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].slot_id, g_snd_bgm_slot_states[0].vol_l, g_snd_bgm_slot_states[0].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[1].slot_id, g_snd_bgm_slot_states[1].vol_l, g_snd_bgm_slot_states[1].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[2].slot_id, g_snd_bgm_slot_states[2].vol_l, g_snd_bgm_slot_states[2].vol_r);
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_SE_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_se_master_vol += g_optui_vol_step_size;
                if (g_snd_se_master_vol >= 101) {
                    g_snd_se_master_vol = 100;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 13].flags = 1;
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_MONO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 4].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = 0;
                g_game_state.s18000.sound_mode = 0;
                bgm_ctrl_set_stereo_mode(0);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            }
        }
    }

    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 7].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 8].flags = 1;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 9].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 10].flags = 1;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 11].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 12].flags = 1;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 13].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 14].flags = 1;

    if (g_game_state.s18000.pad_rep & 0x8000) {
        if (g_optui_page_cursors[g_optui_cur_page] == 1) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 7].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 8].flags = 0;
        }
        if (g_optui_page_cursors[g_optui_cur_page] == 2) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 11].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 12].flags = 0;
        }
    }
    if (g_game_state.s18000.pad_rep & 0x2000) {
        if (g_optui_page_cursors[g_optui_cur_page] == 1) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 9].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 10].flags = 0;
        }
        if (g_optui_page_cursors[g_optui_cur_page] == 2) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 13].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page][0] + 14].flags = 0;
        }
    }
}

void optui_page_display(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern OptuiDispGameState g_game_state;
    extern OptuiDispFadeCtrl g_screen_fade_ctrl;
    extern s8 g_optui_main_state;
    extern s8 g_optui_highlight_phase;
    extern s8 g_optui_next_page;
    extern s32 g_optui_highlight_rgba;

    s32 flags = g_game_state.pad_trig;
    if (flags & 0x3000) {
        u8 tmp;
        u8 cb;
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = 0x2C808080;
        g_optui_next_page = 0;
        tmp = g_optui_status_flags | 8;
        cb = g_screen_fade_ctrl.pad_cb_flag;
        g_optui_status_flags = tmp;
        g_screen_fade_ctrl.pad_cb_flag = cb;
        if (flags & 0x1000) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
        } else {
            sndmgr_queue_sfx_3d(0x04050000, 0);
        }
    }
}

void optui_page_quit_confirm(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern OptuiQuitGameState g_game_state;
    extern OptuiQuitPageRange k_optui_page_item_ranges[];
    extern OptuiQuitLabelEntry g_optui_label_entries[];
    extern u8 g_optui_page_cursors[];
    extern s8 g_optui_main_state;
    extern s8 g_optui_highlight_phase;
    extern s8 g_optui_next_page;
    extern s32 g_optui_highlight_rgba;

    if (g_game_state.pad_trig & 0x2000) {
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = 0x2C808080;
        g_optui_next_page = 0;
        g_optui_status_flags |= 8;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }
    if (g_game_state.pad_trig & 0x1000) {
        sndmgr_queue_sfx_3d(0x04060000, 0);
        if (g_optui_page_cursors[g_optui_cur_page] == 1) {
            g_optui_status_flags |= 0x10;
            g_optui_main_state = 2;
            return;
        }
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = 0x2C808080;
        g_optui_next_page = 0;
        g_optui_status_flags |= 8;
        return;
    }
    if (g_game_state.sys_flags < 0) {
        if (g_game_state.pad_rep & 0x1000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            if (g_optui_page_cursors[g_optui_cur_page] == 2) {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
                if (g_optui_page_cursors[g_optui_cur_page] != 0) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                g_optui_page_cursors[g_optui_cur_page] = 0;
            }
        }
        if (g_game_state.pad_rep & 0x4000) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = 0x2C808080;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            if (g_optui_page_cursors[g_optui_cur_page] != 2) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            g_optui_page_cursors[g_optui_cur_page] = 2;
        }
        if (g_optui_page_cursors[g_optui_cur_page] != 2) {
            if (g_game_state.pad_rep & 0x8000) {
                g_optui_highlight_phase = 0;
                g_optui_highlight_rgba = 0x2C808080;
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
                if (g_optui_page_cursors[g_optui_cur_page] != 1) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                g_optui_page_cursors[g_optui_cur_page] = 1;
            }
            if (g_game_state.pad_rep & 0x2000) {
                g_optui_highlight_phase = 0;
                g_optui_highlight_rgba = 0x2C808080;
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
                if (g_optui_page_cursors[g_optui_cur_page] != 0) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                g_optui_page_cursors[g_optui_cur_page] = 0;
            }
        }
    }
}

void optui_refresh_page_labels(void) {
    extern OptuiRefreshGameState g_game_state;
    extern OptuiRefreshLabelEntry g_optui_label_entries[];
    extern OptuiCursorSet g_optui_page_cursors;

    s32 i;
    s32 base;
    s32 idx;
    OptuiCursorSet *p;

    switch (g_optui_cur_page) {
    case OPTUI_PAGE_MAIN:
        g_optui_label_entries[5].flags = 0x40;
        g_optui_label_entries[6].flags = 0x40;
        g_optui_label_entries[7].flags = 0x40;
        g_optui_label_entries[8].flags = 0x40;
        g_optui_label_entries[g_game_state.ctrl_scheme + 5].flags = 0x41;
        g_optui_label_entries[9].flags = 0x40;
        g_optui_label_entries[10].flags = 0x40;
        g_optui_label_entries[g_game_state.sound_mode + 9].flags = 0x41;
        break;
    case OPTUI_PAGE_KEY_CONFIG:
        i = 18;
        base = k_optui_keycfg_item_base + 8;
        do {
            i--;
            idx = base + i;
            g_optui_label_entries[idx].flags = 0;
            g_optui_label_entries[idx].flags = (k_optui_keycfg_label_masks[g_optui_keycfg_preset] >> i) & 1;
        } while (i != 0);
        break;
    case OPTUI_PAGE_SOUND:
        p = &g_optui_page_cursors;
        if (p->sound_cursor == 0) {
            if (g_game_state.sound_mode != 0) {
                p->sound_cursor = 4;
            } else {
                p->sound_cursor = 0;
            }
        }
        optui_draw_volume_digits(p);
        break;
    }
}

void optui_draw_menu_text(void) {
    extern Glyph4 k_optui_glyph_uv_table[];
    extern void *prim_draw_poly_ft4_quad(void *, void *, s32);

    extern OptuiTextOtState g_game_state_hi;
    extern OptuiQuitPageRange k_optui_page_item_ranges[];
    extern OptuiLabelDesc g_optui_label_entries[87];
    extern u8 g_optui_font_tex_info[];
    extern u8 g_optui_page_cursors[];
    extern u8 g_optui_highlight_phase;
    extern s32 g_optui_highlight_rgba;
    extern OptuiTextPoly *g_optui_poly_cursor;

    OptuiLabelDesc *item = &g_optui_label_entries[87];
    u32 col;
    u16 pri;

    if (g_optui_highlight_phase & 0x20) {
        g_optui_highlight_rgba += 0x00020202;
    } else {
        g_optui_highlight_rgba -= 0x00020202;
    }
    g_optui_highlight_phase++;
    prim_reset_rdp_cache();
    do {
        item--;
        if (item->flags & 1) {
            pri = 0;
            if (item->page_id == g_optui_cur_page) {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags |= 0x22;
                col = 0x2C808080;
                if (item->flags & 4) {
                    col = 0x2EA07070;
                }
                if (item->flags & 0x20) {
                    col = g_optui_highlight_rgba;
                }
                if (item->flags & 0x40) {
                    col = 0x2EFF5858;
                }
                pri = (!(g_optui_status_flags & 2)) << 15;
            } else {
                if (item->page_id >= 5) {
                    col = 0x2C606060;
                    pri = 0x200;
                    if (g_game_state_hi.frame_parity != 0) {
                        if (item->page_id == 6) {
                            item->x++;
                            if (item->x > 0x168) {
                                item->x = -0x77;
                            }
                        }
                        if (item->page_id == 7) {
                            item->x--;
                            if (item->x < -0x78) {
                                item->x = 0x167;
                            }
                        }
                    }
                }
                if (g_optui_status_flags & 1) {
                    pri = 0;
                }
            }
            if (pri != 0) {
                u8 *str = k_optui_menu_strings;
                s32 cnt = 0;
                s16 x, y;
                while (item->str_id != cnt) {
                    if (*str == 0xFF) {
                        cnt++;
                    }
                    str++;
                }
                x = item->x;
                y = item->y;
                if (*str != 0xFF) {
                    do {
                        Glyph4 *g = &k_optui_glyph_uv_table[*str];
                        OptuiTextPoly *poly = g_optui_poly_cursor;
                        u8 u = g->u;
                        u8 w = g->w;
                        u8 v = g->v;
                        u8 h = g->h;
                        u8 u1 = u + w;
                        u8 v1 = v + h;
                        s16 x1 = x + w;
                        s16 y1 = y + h;
                        poly->rgba_tag = camutil_bswap32(col);
                        poly->x0 = x;
                        poly->y0 = y;
                        poly->u0 = g->u;
                        poly->v0 = g->v;
                        poly->clut = 0;
                        poly->x1 = x1;
                        poly->y1 = y;
                        poly->u1 = u1;
                        poly->v1 = g->v;
                        poly->tpage = 0x9E;
                        poly->x2 = x;
                        poly->y2 = y1;
                        poly->u2 = g->u;
                        poly->v2 = v1;
                        poly->x3 = x1;
                        poly->y3 = y1;
                        poly->u3 = u1;
                        poly->v3 = v1;
                        ((u8 *)poly)[3] = 0;
                        poly->pad1A = 0;
                        if (item < &g_optui_label_entries[63]) {
                            poly->tex = g_optui_font_tex_info;
                            str++;
                        } else {
                            poly->tex = g_optui_font_tex_info;
                            str++;
                        }
                        g_game_state_hi.ot_ptr = prim_draw_poly_ft4_quad(g_game_state_hi.ot_ptr, poly, 0);
                        x += g->w;
                        g_optui_poly_cursor++;
                    } while (*str != 0xFF);
                }
            }
        }
    } while (item != g_optui_label_entries);
}

void optui_draw_volume_digits(void *arg0) {
    extern OptuiDigitOtState g_game_state_hi;
    extern TexInfo k_optui_glyph_uv_table[];
    extern s32 g_optui_font_tex_info;
    extern PolyFT4 *g_optui_poly_cursor;
    extern s32 prim_draw_poly_ft4_quad(s32, PolyFT4 *, s32);

    s32 i = 6;
    Arr6 x = k_optui_vol_digit_x;
    Arr6 y = k_optui_vol_digit_y;

    prim_reset_rdp_cache();
    do {
        i--;
        if (g_optui_vol_digit_glyphs[i] == 0xFF) {
            i -= 2;
        } else {
            TexInfo *t = &k_optui_glyph_uv_table[g_optui_vol_digit_glyphs[i]];
            PolyFT4 *p = g_optui_poly_cursor;
            s32 x0 = x.v[i];
            s32 y0 = y.v[i];
            s32 u = t->u;
            s32 w = t->w;
            s32 v = t->v;
            s32 h = t->h;
            s32 x1, y2, u1, v2;

            p->tag = 0x2C58A058;
            p->x0 = x.v[i];
            p->y0 = y.v[i];
            p->u0 = t->u;
            p->v0 = t->v;
            p->clut = 0;
            x1 = w + x0;
            p->x1 = x1;
            p->y1 = y.v[i];
            u1 = u + w;
            p->u1 = u1;
            p->v1 = t->v;
            p->tpage = 0x9E;
            p->x2 = x.v[i];
            y2 = h + y0;
            p->y2 = y2;
            p->u2 = t->u;
            v2 = v + h;
            p->v2 = v2;
            p->x3 = x1;
            p->y3 = y2;
            p->u3 = u1;
            p->v3 = v2;
            ((u8 *)p)[3] = 0;
            p->tex_info = &g_optui_font_tex_info;
            p->pad1A = 0;
            g_game_state_hi.ot_ptr = prim_draw_poly_ft4_quad(g_game_state_hi.ot_ptr, p, 0);
            g_optui_poly_cursor++;
        }
    } while (i != 0);
}

void optui_load_subpage_gfx(void) {
    extern u8 g_optui_main_state;

    u16 sp10[2] = { 0x14CA, 0x14C9 };
    s32 ret;

    ret = rom_archive_load_entry(sp10[g_optui_subpage_bg_idx], g_gfx_bg_color_buf_0, 0x80000000, &g_optui_subpage_load_ctx);
    gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
    if (g_optui_subpage_bg_idx == 0) {
        ret = prim_load_rom_tex(g_optui_tex_heap_cursor, &g_optui_subpage_tex_info, 0x14CB, 1);
    }
    if (ret == -1) {
        g_optui_subpage_loaded_flag |= 1;
    }
    g_optui_main_state = 0;
}

void optui_format_volume_digits(s32 arg0, u32 arg1, s32 arg2) {
    extern OptuiVolPageRange k_optui_page_item_ranges[];
    extern OptuiVolLabelEntry g_optui_label_entries[];

    u32 tens;

    if (arg1 != 0) {
        if (arg1 >= 100) {
            g_optui_vol_digit_glyphs[arg0] = 23;
            g_optui_vol_digit_glyphs[arg0 + 1] = 23;
            g_optui_vol_digit_glyphs[arg0 + 2] = 24;
        } else {
            tens = arg1 / 10;
            if (tens != 0) {
                g_optui_vol_digit_glyphs[arg0 + 1] = tens + 23;
            } else {
                g_optui_vol_digit_glyphs[arg0 + 1] = 55;
            }
            g_optui_vol_digit_glyphs[arg0] = arg1 % 10 + 23;
            g_optui_vol_digit_glyphs[arg0 + 2] = 55;
        }
        if (arg0 != 0) {
            g_optui_label_entries[k_optui_page_item_ranges[arg2].base_idx + 6].flags = 0;
        } else {
            g_optui_label_entries[k_optui_page_item_ranges[arg2].base_idx + 5].flags = 0;
        }
    } else {
        g_optui_vol_digit_glyphs[arg0] = 0xFF;
        g_optui_vol_digit_glyphs[arg0 + 1] = 0xFF;
        g_optui_vol_digit_glyphs[arg0 + 2] = 0xFF;
        if (arg0 != 0) {
            g_optui_label_entries[k_optui_page_item_ranges[arg2].base_idx + 6].flags = 1;
        } else {
            g_optui_label_entries[k_optui_page_item_ranges[arg2].base_idx + 5].flags = 1;
        }
    }
}
