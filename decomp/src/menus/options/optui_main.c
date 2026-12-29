/* menus/options/optui_main.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define OPTUI_ARROW_ACTIVE_V           0x20
#define OPTUI_POLY_BUF_STRIDE          0xE10
#define OPTUI_FADE_CH_SUB              0x200
#define OPTUI_FADE_SPEED_SUBPAGE       0xC00
#define OPTUI_FADE_SPEED_EXIT          0x1800
#define OPTUI_SUBPAGE_FADE_XY          0x3000
#define OPTUI_SUBPAGE_FADE_WH          0x40018F00

#define OPTUI_STATUS_SUBPAGE_BG        0x01
#define OPTUI_STATUS_HIDE_TEXT         0x02
#define OPTUI_STATUS_EXITING           0x04
#define OPTUI_STATUS_TRANSITION        0x08
#define OPTUI_STATUS_BUSY_MASK         0x0C
#define OPTUI_STATUS_QUIT_TO_TITLE     0x10
#define OPTUI_STATUS_CLEAR_TRANSITION  0xF7

#define OPTUI_SYS_FLAG_RESET_TITLE     0x1000
#define OPTUI_SYS_FLAG_FROM_TITLE      0x08000000

#define OPTUI_PAD_REPEAT_MASK          0xF00C
#define OPTUI_PAD_REPEAT_TIMING        0xC04
#define OPTUI_PAD_START                0x100
#define OPTUI_PAD_UP                   0x1000
#define OPTUI_PAD_CONFIRM              0x1000
#define OPTUI_PAD_RIGHT                0x2000
#define OPTUI_PAD_CANCEL               0x2000
#define OPTUI_PAD_ACCEPT_OR_CANCEL     0x3000
#define OPTUI_PAD_DOWN                 0x4000
#define OPTUI_PAD_LEFT                 0x8000
#define OPTUI_PAD_HORIZ                0xA000

#define OPTUI_SFX_CURSOR               0x04040000
#define OPTUI_SFX_CANCEL               0x04050000
#define OPTUI_SFX_DECIDE               0x04060000

#define OPTUI_FONT_TEX_WORK_OFS        0x3B800
#define OPTUI_ROM_ID_FONT_TEX          0x14C8
#define OPTUI_ROM_ID_BG_DISPLAY        0x14C9
#define OPTUI_ROM_ID_BG_KEYCFG         0x14CA
#define OPTUI_ROM_ID_KEYCFG_TEX        0x14CB

#define OPTUI_COLOR_HIGHLIGHT_INIT     0x2C808080
#define OPTUI_COLOR_HIGHLIGHT_STEP     0x00020202
#define OPTUI_COLOR_DIM_LABEL          0x2EA07070
#define OPTUI_COLOR_SETTING_RED        0x2EFF5858
#define OPTUI_COLOR_TICKER             0x2C606060
#define OPTUI_VOL_DIGIT_RGBA_TAG       0x2C58A058
#define OPTUI_HIGHLIGHT_HALF_PERIOD    0x20

#define OPTUI_LABEL_FLAG_SELECTED      0x22
#define OPTUI_LABEL_FLAG_PULSE         0x20
#define OPTUI_LABEL_FLAG_SETTING_OFF   0x40
#define OPTUI_LABEL_FLAG_SETTING_ON    0x41
#define OPTUI_TICKER_PRI               0x200
#define OPTUI_TICKER_X_MAX             0x168
#define OPTUI_TICKER_X_WRAP_L          (-0x77)
#define OPTUI_TICKER_X_MIN             (-0x78)
#define OPTUI_TICKER_X_WRAP_R          0x167
#define OPTUI_FONT_TPAGE               0x9E

#define OPTUI_LABEL_COUNT              87
#define OPTUI_KEYCFG_LABEL_COUNT       18
#define OPTUI_VOL_MAX                  100
#define OPTUI_VOL_OOB                  101
#define OPTUI_VOL_REPEAT_THRESH        10
#define OPTUI_VOL_FAST_STEP            10
#define OPTUI_GLYPH_DIGIT_ZERO         23
#define OPTUI_GLYPH_DIGIT_ONE          24
#define OPTUI_GLYPH_SPACE              55
#define OPTUI_DECIMAL_BASE             10

enum OptuiSoundArrowLabelOffset {
    OPTUI_SND_LBL_BGM_LEFT_ON   = 7,
    OPTUI_SND_LBL_BGM_LEFT_OFF  = 8,
    OPTUI_SND_LBL_BGM_RIGHT_ON  = 9,
    OPTUI_SND_LBL_BGM_RIGHT_OFF = 10,
    OPTUI_SND_LBL_SE_LEFT_ON    = 11,
    OPTUI_SND_LBL_SE_LEFT_OFF   = 12,
    OPTUI_SND_LBL_SE_RIGHT_ON   = 13,
    OPTUI_SND_LBL_SE_RIGHT_OFF  = 14
};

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
    F5_PTR_CELL(OptuiCamState) cam_state;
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
    F5_PTR_CELL(OptuiCamState) cam_state;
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
    F5_PTR_CELL(void) tex;
} OptuiTextPoly;
typedef struct {
    u8 pad0[0x200];
    F5_PTR_CELL(void) ot_ptr;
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
    F5_PTR_CELL(void) tex_info;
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

extern u8 g_game_state[];
extern u8 g_game_state_hi[];
extern u8 g_screen_fade_ctrl[];
extern u8 g_optui_font_tex_info[];
extern u8 g_optui_highlight_phase;
extern u32 g_optui_highlight_rgba;
extern OptuiKeycfgArrowGroup g_optui_keycfg_arrows[4];
extern OptuiLabelDesc g_optui_label_entries[87];
extern u8 g_optui_main_state;
extern u8 g_optui_next_page;
extern u8 g_optui_page_cursors[5];
extern F5_PTR_CELL(OptuiTextPoly) g_optui_poly_cursor;
extern u32 g_pad_menu_mode_stack;
extern Glyph4 k_optui_glyph_uv_table[];
extern OptuiPageRange k_optui_page_item_ranges[];
extern u8 g_optui_cur_page;
typedef void (*k_optui_main_state_tbl_PcFn)(void);
extern F5_FPTR_CELL(k_optui_main_state_tbl_PcFn) k_optui_main_state_tbl[];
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
typedef void (*k_optui_page_dispatch_tbl_PcFn)(void);
extern F5_FPTR_CELL(k_optui_page_dispatch_tbl_PcFn) k_optui_page_dispatch_tbl[];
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

extern void task_sleep(s16);
extern u32 fade_is_channel_done(s32);
extern void fade_set_channel_rect(s32, s16, s32, void *);
extern void fade_set_bg_clear_mode(s8, s16);
extern s32 gfx_get_video_mode_idx(void);
extern void main_queue_video_mode(s32);
extern void *prim_load_rom_tex(void *, void *, u16, s32);
extern void task_suspend(s32);
extern void pad_ctrl_set_repeat_config(s32, s16);
extern void main_queue_bg_image(s32);
extern void main_request_bg_zbuf_clear(void);
extern void task_exit(void);
extern void task_resume(s32);
extern void *prim_draw_sprt(void *, OptuiKeycfgSprt *, u16, u16);
extern void se_bank_apply_master_volume(s32);
extern void bgm_ctrl_set_stereo_mode(s32);
extern void bgmseq_set_slot_volume(s32, s32, s32);
extern void prim_reset_rdp_cache(void);
extern u32 camutil_bswap32(u32);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void gfx_set_active_bg_image(s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void n64_sched_set_audio_pause(s32);
extern void *prim_draw_poly_ft4_quad(void *, void *, s32);
extern void sndmgr_queue_sfx_3d(u32, void *);
void optui_init(void);
void optui_dispatch_page(void);
void optui_draw_keycfg_sprites(void);
void optui_refresh_page_labels(void);
void optui_draw_menu_text(void);
void optui_draw_volume_digits(void *cursor_set);
void optui_format_volume_digits(s32 digit_base_idx, u32 volume, s32 page_idx);

void optui_update_keycfg_arrows(void) {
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
        g_optui_keycfg_arrows[3].bot_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[2].bot_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[1].bot_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[0].bot_v = OPTUI_ARROW_ACTIVE_V;
    } else {
        g_optui_keycfg_arrows[3].top_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[2].top_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[1].top_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[0].top_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[3].bot_v = 0;
        g_optui_keycfg_arrows[2].bot_v = 0;
        g_optui_keycfg_arrows[1].bot_v = 0;
        g_optui_keycfg_arrows[0].bot_v = 0;
    }
}

void optui_main(void) {
    s32 da = 1, db = 2;
    optui_init();
    while (1) {
        F5_PTR_SET(g_optui_poly_cursor, OptuiTextPoly, (OptuiTextPoly *)&g_optui_poly_buffers[((OptuiFrameBufState *)g_game_state_hi)->frame_parity * OPTUI_POLY_BUF_STRIDE]);
        F5_FPTR_GET(k_optui_main_state_tbl[g_optui_main_state], k_optui_main_state_tbl_PcFn)();
        optui_refresh_page_labels();
        if (g_optui_cur_page != OPTUI_PAGE_KEY_CONFIG) {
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

void optui_state_fade_in(void) {
    s32 done;
    s32 pad[2];

    done = fade_is_channel_done(0);
    if (done != 0) {
        fade_start_channel(OPTUI_FADE_CH_SUB, 0, 7, 1);
        g_optui_status_flags &= OPTUI_STATUS_CLEAR_TRANSITION;
        g_optui_main_state = 1;
        n64_sched_set_audio_pause(1);
    }
}

void optui_state_start_fade_out(void) {
    s32 fade_rect[2];

    n64_sched_set_audio_pause(0);
    if (g_optui_status_flags & OPTUI_STATUS_TRANSITION) {
        fade_start_channel(OPTUI_FADE_CH_SUB, OPTUI_FADE_SPEED_SUBPAGE, 7, 1);
        if (g_optui_next_page != OPTUI_PAGE_DISPLAY && g_optui_cur_page != OPTUI_PAGE_DISPLAY && g_optui_next_page != OPTUI_PAGE_KEY_CONFIG && g_optui_cur_page != OPTUI_PAGE_KEY_CONFIG) {
            fade_rect[0] = OPTUI_SUBPAGE_FADE_XY;
            fade_rect[1] = OPTUI_SUBPAGE_FADE_WH;
            fade_set_channel_rect(0, 0, HALFWORD_MASK, fade_rect);
        } else {
            fade_set_channel_rect(0, 0, HALFWORD_MASK, NULL);
        }
    } else {
        fade_start_channel(OPTUI_FADE_CH_SUB, OPTUI_FADE_SPEED_EXIT, 7, 1);
        fade_set_channel_rect(0, 0, HALFWORD_MASK, NULL);
    }
    if (g_optui_fade_out_phase != 0) {
        g_optui_main_state = 3;
        g_optui_fade_out_phase = 0;
    } else {
        g_optui_fade_out_phase = 1;
    }
}

void optui_state_finish_fade_out(void) {
    s32 fade_rect[2];

    if (fade_is_channel_done(0) != 0) {
        g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
        if (g_optui_status_flags & OPTUI_STATUS_TRANSITION) {
            fade_start_channel(OPTUI_FADE_CH_SUB, -OPTUI_FADE_SPEED_SUBPAGE, 7, 1);
            if (g_optui_next_page == OPTUI_PAGE_DISPLAY || g_optui_cur_page == OPTUI_PAGE_DISPLAY || g_optui_next_page == OPTUI_PAGE_KEY_CONFIG || g_optui_cur_page == OPTUI_PAGE_KEY_CONFIG) {
                if (g_optui_next_page == OPTUI_PAGE_DISPLAY || g_optui_next_page == OPTUI_PAGE_KEY_CONFIG) {
                    fade_set_bg_clear_mode(4, 1);
                    g_optui_status_flags |= OPTUI_STATUS_SUBPAGE_BG;
                    fade_set_bg_clear_mode(3, 0);
                    if (g_optui_next_page == OPTUI_PAGE_DISPLAY) {
                        g_optui_subpage_bg_idx = 1;
                    } else {
                        g_optui_subpage_bg_idx = 0;
                    }
                    g_optui_main_state = 5;
                } else {
                    fade_set_bg_clear_mode(4, 1);
                    g_optui_main_state = 0;
                    g_optui_status_flags &= ~OPTUI_STATUS_SUBPAGE_BG;
                }
                fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, NULL);
            } else {
                fade_rect[0] = OPTUI_SUBPAGE_FADE_XY;
                fade_rect[1] = OPTUI_SUBPAGE_FADE_WH;
                fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, fade_rect);
                g_optui_main_state = 0;
            }
            g_optui_cur_page = g_optui_next_page;
        } else {
            fade_start_channel(OPTUI_FADE_CH_SUB, 0, 7, 1);
            fade_set_channel_rect(0, S16_MAX_VAL, 1, NULL);
            g_optui_main_state = 4;
        }
    }
}

void optui_init(void) {
    u8 saved;
    s32 pad[4];

    g_optui_subpage_loaded_flag = 0;
    g_pad_menu_mode_stack = (g_pad_menu_mode_stack << 1) | 1;
    task_suspend(0);
    g_optui_saved_bg_image = g_main_active_bg_id;
    g_optui_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    fade_set_bg_clear_mode(4, 1);
    saved = ((OptuiInitGameState *)g_game_state)->frame_parity;
    ((OptuiInitGameState *)g_game_state)->frame_parity = 0;
    fade_set_channel_rect(0, S16_MAX_VAL, 1, NULL);
    ((OptuiInitGameState *)g_game_state)->frame_parity = 1;
    fade_set_channel_rect(0, S16_MAX_VAL, 1, NULL);
    {
        u8 cb = ((OptuiInitFadeCtrl *)g_screen_fade_ctrl)->pad_cb_flag;
        ((OptuiInitFadeCtrl *)g_screen_fade_ctrl)->pad_cb_flag = 0;
        ((OptuiInitGameState *)g_game_state)->frame_parity = saved;
        g_optui_saved_pad_cb = cb;
    }
    pad_ctrl_set_repeat_config(OPTUI_PAD_REPEAT_MASK, OPTUI_PAD_REPEAT_TIMING);
    ((OptuiInitFadeCtrl *)g_screen_fade_ctrl)->fade_mode = 0;
    g_optui_saved_room_light_idx = ((OptuiInitGameState *)g_game_state)->room_light_idx;
    if (F5_PTR_GET(((OptuiInitGameState *)g_game_state)->cam_state, OptuiCamState) != NULL) {
        g_optui_saved_cam_ptr = F5_PTR_GET(((OptuiInitGameState *)g_game_state)->cam_state, OptuiCamState)->cam_ptr;
    }
    g_optui_main_state = 0;
    g_optui_highlight_phase = 0;
    g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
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
    g_optui_tex_heap_cursor = F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, g_arena_asset_work_buf + OPTUI_FONT_TEX_WORK_OFS), g_optui_font_tex_info, OPTUI_ROM_ID_FONT_TEX, 1));
    fade_start_channel(OPTUI_FADE_CH_SUB, -OPTUI_FADE_SPEED_EXIT, 7, 1);
}

void optui_exit(void) {
    s32 pad[2];

    ((OptuiExitFadeCtrl *)g_screen_fade_ctrl)->pad_cb_flag = g_optui_saved_pad_cb;
    if (g_optui_status_flags & OPTUI_STATUS_QUIT_TO_TITLE) {
        ((OptuiExitGameState *)g_game_state)->sys_flags |= OPTUI_SYS_FLAG_RESET_TITLE;
    }
    if (!(((OptuiExitGameState *)g_game_state)->sys_flags & OPTUI_SYS_FLAG_FROM_TITLE)) {
        if (F5_PTR_GET(((OptuiExitGameState *)g_game_state)->cam_state, OptuiCamState) != NULL) {
            F5_PTR_GET(((OptuiExitGameState *)g_game_state)->cam_state, OptuiCamState)->cam_ptr = g_optui_saved_cam_ptr;
        }
        ((OptuiExitFadeCtrl *)g_screen_fade_ctrl)->fade_mode = 2;
        ((OptuiExitGameState *)g_game_state)->room_light_idx = g_optui_saved_room_light_idx;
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
    if ((g_optui_status_flags & OPTUI_STATUS_BUSY_MASK) == 0) {
        if (((OptuiDispatchGameState *)g_game_state)->pad_start_trig & OPTUI_PAD_START) {
            sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
            g_optui_main_state = 2;
            return;
        }
        F5_FPTR_GET(k_optui_page_dispatch_tbl[g_optui_cur_page], k_optui_page_dispatch_tbl_PcFn)();
    }
}

void optui_page_main(void) {
    optui_update_keycfg_arrows();
    if (((OptuiMainGameState *)g_game_state)->s18000.pad_trig & OPTUI_PAD_CANCEL) {
        g_optui_status_flags |= OPTUI_STATUS_EXITING;
        g_optui_main_state = 2;
        sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
    } else if (((OptuiMainGameState *)g_game_state)->s18000.pad_trig & OPTUI_PAD_CONFIRM) {
        if (g_optui_page_cursors[g_optui_cur_page] == 4) {
            g_optui_status_flags |= OPTUI_STATUS_EXITING;
            g_optui_main_state = 2;
            sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
        } else {
            g_optui_status_flags |= OPTUI_STATUS_TRANSITION;
            g_optui_main_state = 2;
            sndmgr_queue_sfx_3d(OPTUI_SFX_DECIDE, NULL);
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            g_optui_next_page = g_optui_page_cursors[g_optui_cur_page] + 1;
            switch (g_optui_next_page) {
            case OPTUI_PAGE_MAIN:
                break;
            case OPTUI_PAGE_KEY_CONFIG:
                g_optui_keycfg_preset = g_optui_keycfg_saved_preset = ((OptuiMainGameState *)g_game_state)->s20000.ctrl_scheme;
                break;
            case OPTUI_PAGE_SOUND:
                g_optui_vol_step_size = 1;
                g_optui_vol_repeat_timer = 0;
                optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_next_page);
                optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_next_page);
                if (((OptuiMainGameState *)g_game_state)->s18000.sound_mode != 0) {
                    g_optui_page_cursors[g_optui_next_page] = OPTUI_SND_CURSOR_MONO;
                } else {
                    g_optui_page_cursors[g_optui_next_page] = OPTUI_SND_CURSOR_STEREO;
                }
                break;
            case OPTUI_PAGE_DISPLAY:
            case OPTUI_PAGE_QUIT_CONFIRM:
                g_optui_page_cursors[g_optui_next_page] = 0;
                break;
            }
        }
    } else if (((OptuiMainGameState *)g_game_state)->s18000.sys_flags < 0) {
        if (((OptuiMainGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_UP) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            g_optui_page_cursors[g_optui_cur_page]--;
            if (g_optui_page_cursors[g_optui_cur_page] == INVALID_IDX_U8) {
                g_optui_page_cursors[g_optui_cur_page] = 0;
            } else {
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            }
        }
        if (((OptuiMainGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_DOWN) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            g_optui_page_cursors[g_optui_cur_page]++;
            if (g_optui_page_cursors[g_optui_cur_page] == 5) {
                g_optui_page_cursors[g_optui_cur_page] = 4;
            } else {
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            }
        }
    }
}

void optui_draw_keycfg_sprites(void) {
    OptuiKeycfgSprt *p = (OptuiKeycfgSprt *)g_optui_keycfg_arrows;
    s32 i = 7;
    p += g_optui_keycfg_preset * 7;

    do {
        ((OptuiSprtOtState *)g_game_state_hi)->ot_ptr = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((OptuiSprtOtState *)g_game_state_hi)->ot_ptr), p, 0, 0));
        p++;
        i--;
    } while (i != 0);
}

void optui_page_key_config(void) {
    if (((OptuiKeycfgGameState *)g_game_state)->pad_trig & OPTUI_PAD_CANCEL) {
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
        g_optui_next_page = OPTUI_PAGE_MAIN;
        g_optui_status_flags |= OPTUI_STATUS_TRANSITION;
        sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
        return;
    }
    if ((((OptuiKeycfgGameState *)g_game_state)->pad_trig & OPTUI_PAD_CONFIRM) && g_optui_page_cursors[g_optui_cur_page] == 4) {
        if (g_optui_keycfg_preset & 1) {
            ((OptuiKeycfgGameState *)g_game_state)->unlock_flags &= ~1;
        } else {
            ((OptuiKeycfgGameState *)g_game_state)->unlock_flags |= 1;
        }
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
        g_optui_next_page = OPTUI_PAGE_MAIN;
        g_optui_status_flags |= OPTUI_STATUS_TRANSITION;
        ((OptuiKeycfgGameState *)g_game_state)->ctrl_scheme = g_optui_keycfg_preset;
        g_pad_control_scheme = g_optui_keycfg_preset;
        sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
        return;
    }
    optui_update_keycfg_arrows();
    if (((OptuiKeycfgGameState *)g_game_state)->sys_flags < 0) {
        if (((OptuiKeycfgGameState *)g_game_state)->pad_rep & OPTUI_PAD_UP) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            if (g_optui_page_cursors[g_optui_cur_page] == 4) {
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            }
            g_optui_page_cursors[g_optui_cur_page] = g_optui_keycfg_preset;
        }
        if (((OptuiKeycfgGameState *)g_game_state)->pad_rep & OPTUI_PAD_DOWN) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            if (g_optui_page_cursors[g_optui_cur_page] != 4) {
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            }
            g_optui_page_cursors[g_optui_cur_page] = 4;
        }
        if ((((OptuiKeycfgGameState *)g_game_state)->pad_rep & OPTUI_PAD_LEFT) && g_optui_page_cursors[g_optui_cur_page] != 4) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            if (--g_optui_keycfg_preset == INVALID_IDX_U8) {
                g_optui_keycfg_preset = 3;
            }
            g_optui_page_cursors[g_optui_cur_page] = g_optui_keycfg_preset;
        }
        if ((((OptuiKeycfgGameState *)g_game_state)->pad_rep & OPTUI_PAD_RIGHT) && g_optui_page_cursors[g_optui_cur_page] != 4) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            if (++g_optui_keycfg_preset == 4) {
                g_optui_keycfg_preset = 0;
            }
            g_optui_page_cursors[g_optui_cur_page] = g_optui_keycfg_preset;
        }
    }
    if ((((OptuiKeycfgGameState *)g_game_state)->pad_rep & OPTUI_PAD_LEFT) && g_optui_page_cursors[g_optui_cur_page] != 4) {
        g_optui_keycfg_arrows[3].left_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[2].left_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[1].left_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[0].left_v = OPTUI_ARROW_ACTIVE_V;
    }
    if ((((OptuiKeycfgGameState *)g_game_state)->pad_rep & OPTUI_PAD_RIGHT) && g_optui_page_cursors[g_optui_cur_page] != 4) {
        g_optui_keycfg_arrows[3].right_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[2].right_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[1].right_v = OPTUI_ARROW_ACTIVE_V;
        g_optui_keycfg_arrows[0].right_v = OPTUI_ARROW_ACTIVE_V;
    }
    optui_draw_keycfg_sprites();
}

void optui_page_sound(void) {
    optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_cur_page);
    optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_cur_page);

    if ((((OptuiSoundGameState *)g_game_state)->s18000.pad_trig & OPTUI_PAD_CANCEL) ||
        ((((OptuiSoundGameState *)g_game_state)->s18000.pad_trig & OPTUI_PAD_CONFIRM) && g_optui_page_cursors[g_optui_cur_page] == 3)) {
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
        g_optui_next_page = OPTUI_PAGE_MAIN;
        g_optui_status_flags |= OPTUI_STATUS_TRANSITION;
        sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
        return;
    }

    if (((OptuiSoundGameState *)g_game_state)->s18000.pad_trig & OPTUI_PAD_CONFIRM) {
        return;
    }

    if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_HORIZ) {
        if (g_optui_vol_repeat_timer >= OPTUI_VOL_REPEAT_THRESH) {
            g_optui_vol_repeat_timer--;
            g_optui_vol_step_size = OPTUI_VOL_FAST_STEP;
        }
    } else {
        g_optui_vol_step_size = 1;
        g_optui_vol_repeat_timer = 0;
    }

    if (((OptuiSoundGameState *)g_game_state)->s18000.sys_flags < 0) {
        if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_UP) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            if (g_optui_page_cursors[g_optui_cur_page] < 4) {
                g_optui_page_cursors[g_optui_cur_page]--;
                if (g_optui_page_cursors[g_optui_cur_page] == INVALID_IDX_U8) {
                    g_optui_page_cursors[g_optui_cur_page] = 0;
                } else {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
            }
        }
        if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_DOWN) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            if (g_optui_page_cursors[g_optui_cur_page] == OPTUI_SND_CURSOR_STEREO || g_optui_page_cursors[g_optui_cur_page] == OPTUI_SND_CURSOR_MONO) {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 1;
            } else {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            }
            if (g_optui_page_cursors[g_optui_cur_page] < 4) {
                g_optui_page_cursors[g_optui_cur_page]++;
                if (g_optui_page_cursors[g_optui_cur_page] == 4) {
                    g_optui_page_cursors[g_optui_cur_page] = 3;
                } else {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
            } else {
                g_optui_page_cursors[g_optui_cur_page] = OPTUI_SND_CURSOR_BGM_VOL;
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            }
        }
        if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_LEFT) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            switch (g_optui_page_cursors[g_optui_cur_page]) {
            case OPTUI_SND_CURSOR_STEREO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = OPTUI_SND_CURSOR_MONO;
                ((OptuiSoundGameState *)g_game_state)->s18000.sound_mode = 1;
                bgm_ctrl_set_stereo_mode(1);
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                break;
            case OPTUI_SND_CURSOR_BGM_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_bgm_master_vol -= g_optui_vol_step_size;
                if (g_snd_bgm_master_vol >= OPTUI_VOL_OOB) {
                    g_snd_bgm_master_vol = 0;
                } else {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + 7].flags = 1;
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].slot_id, g_snd_bgm_slot_states[0].vol_l, g_snd_bgm_slot_states[0].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[1].slot_id, g_snd_bgm_slot_states[1].vol_l, g_snd_bgm_slot_states[1].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[2].slot_id, g_snd_bgm_slot_states[2].vol_l, g_snd_bgm_slot_states[2].vol_r);
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_SE_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_se_master_vol -= g_optui_vol_step_size;
                if (g_snd_se_master_vol >= OPTUI_VOL_OOB) {
                    g_snd_se_master_vol = 0;
                } else {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_LEFT_ON].flags = 1;
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_MONO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + 4].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = OPTUI_SND_CURSOR_STEREO;
                ((OptuiSoundGameState *)g_game_state)->s18000.sound_mode = 0;
                bgm_ctrl_set_stereo_mode(0);
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                break;
            }
        }
        if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_RIGHT) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            switch (g_optui_page_cursors[g_optui_cur_page]) {
            case OPTUI_SND_CURSOR_STEREO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = OPTUI_SND_CURSOR_MONO;
                ((OptuiSoundGameState *)g_game_state)->s18000.sound_mode = 1;
                bgm_ctrl_set_stereo_mode(1);
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                break;
            case OPTUI_SND_CURSOR_BGM_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_bgm_master_vol += g_optui_vol_step_size;
                if (g_snd_bgm_master_vol >= OPTUI_VOL_OOB) {
                    g_snd_bgm_master_vol = OPTUI_VOL_MAX;
                } else {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                optui_format_volume_digits(0, g_snd_bgm_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + 9].flags = 1;
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[0].slot_id, g_snd_bgm_slot_states[0].vol_l, g_snd_bgm_slot_states[0].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[1].slot_id, g_snd_bgm_slot_states[1].vol_l, g_snd_bgm_slot_states[1].vol_r);
                bgmseq_set_slot_volume(g_snd_bgm_slot_states[2].slot_id, g_snd_bgm_slot_states[2].vol_l, g_snd_bgm_slot_states[2].vol_r);
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_SE_VOL:
                g_optui_vol_repeat_timer++;
                g_snd_se_master_vol += g_optui_vol_step_size;
                if (g_snd_se_master_vol >= OPTUI_VOL_OOB) {
                    g_snd_se_master_vol = OPTUI_VOL_MAX;
                } else {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                optui_format_volume_digits(3, g_snd_se_master_vol, g_optui_cur_page);
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_RIGHT_ON].flags = 1;
                se_bank_apply_master_volume(1);
                break;
            case OPTUI_SND_CURSOR_MONO:
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + 4].flags = 5;
                g_optui_page_cursors[g_optui_cur_page] = OPTUI_SND_CURSOR_STEREO;
                ((OptuiSoundGameState *)g_game_state)->s18000.sound_mode = 0;
                bgm_ctrl_set_stereo_mode(0);
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                break;
            }
        }
    }

    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_LEFT_ON].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_LEFT_OFF].flags = 1;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_RIGHT_ON].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_RIGHT_OFF].flags = 1;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_LEFT_ON].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_LEFT_OFF].flags = 1;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_RIGHT_ON].flags = 0;
    g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_RIGHT_OFF].flags = 1;

    if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_LEFT) {
        if (g_optui_page_cursors[g_optui_cur_page] == OPTUI_SND_CURSOR_BGM_VOL) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_LEFT_ON].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_LEFT_OFF].flags = 0;
        }
        if (g_optui_page_cursors[g_optui_cur_page] == OPTUI_SND_CURSOR_SE_VOL) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_LEFT_ON].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_LEFT_OFF].flags = 0;
        }
    }
    if (((OptuiSoundGameState *)g_game_state)->s18000.pad_rep & OPTUI_PAD_RIGHT) {
        if (g_optui_page_cursors[g_optui_cur_page] == OPTUI_SND_CURSOR_BGM_VOL) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_RIGHT_ON].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_BGM_RIGHT_OFF].flags = 0;
        }
        if (g_optui_page_cursors[g_optui_cur_page] == OPTUI_SND_CURSOR_SE_VOL) {
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_RIGHT_ON].flags = 1;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + OPTUI_SND_LBL_SE_RIGHT_OFF].flags = 0;
        }
    }
}

void optui_page_display(void) {
    s32 flags = ((OptuiDispGameState *)g_game_state)->pad_trig;
    if (flags & OPTUI_PAD_ACCEPT_OR_CANCEL) {
        u8 tmp;
        u8 cb;
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
        g_optui_next_page = OPTUI_PAGE_MAIN;
        tmp = g_optui_status_flags | OPTUI_STATUS_TRANSITION;
        cb = ((OptuiDispFadeCtrl *)g_screen_fade_ctrl)->pad_cb_flag;
        g_optui_status_flags = tmp;
        ((OptuiDispFadeCtrl *)g_screen_fade_ctrl)->pad_cb_flag = cb;
        if (flags & OPTUI_PAD_CONFIRM) {
            sndmgr_queue_sfx_3d(OPTUI_SFX_DECIDE, NULL);
        } else {
            sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
        }
    }
}

void optui_page_quit_confirm(void) {
    if (((OptuiQuitGameState *)g_game_state)->pad_trig & OPTUI_PAD_CANCEL) {
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
        g_optui_next_page = OPTUI_PAGE_MAIN;
        g_optui_status_flags |= OPTUI_STATUS_TRANSITION;
        sndmgr_queue_sfx_3d(OPTUI_SFX_CANCEL, NULL);
        return;
    }
    if (((OptuiQuitGameState *)g_game_state)->pad_trig & OPTUI_PAD_CONFIRM) {
        sndmgr_queue_sfx_3d(OPTUI_SFX_DECIDE, NULL);
        if (g_optui_page_cursors[g_optui_cur_page] == 1) {
            g_optui_status_flags |= OPTUI_STATUS_QUIT_TO_TITLE;
            g_optui_main_state = 2;
            return;
        }
        g_optui_main_state = 2;
        g_optui_highlight_phase = 0;
        g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
        g_optui_next_page = OPTUI_PAGE_MAIN;
        g_optui_status_flags |= OPTUI_STATUS_TRANSITION;
        return;
    }
    if (((OptuiQuitGameState *)g_game_state)->sys_flags < 0) {
        if (((OptuiQuitGameState *)g_game_state)->pad_rep & OPTUI_PAD_UP) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            if (g_optui_page_cursors[g_optui_cur_page] == 2) {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
                if (g_optui_page_cursors[g_optui_cur_page] != 0) {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                g_optui_page_cursors[g_optui_cur_page] = 0;
            }
        }
        if (((OptuiQuitGameState *)g_game_state)->pad_rep & OPTUI_PAD_DOWN) {
            g_optui_highlight_phase = 0;
            g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
            g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
            if (g_optui_page_cursors[g_optui_cur_page] != 2) {
                sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
            }
            g_optui_page_cursors[g_optui_cur_page] = 2;
        }
        if (g_optui_page_cursors[g_optui_cur_page] != 2) {
            if (((OptuiQuitGameState *)g_game_state)->pad_rep & OPTUI_PAD_LEFT) {
                g_optui_highlight_phase = 0;
                g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
                if (g_optui_page_cursors[g_optui_cur_page] != 1) {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                g_optui_page_cursors[g_optui_cur_page] = 1;
            }
            if (((OptuiQuitGameState *)g_game_state)->pad_rep & OPTUI_PAD_RIGHT) {
                g_optui_highlight_phase = 0;
                g_optui_highlight_rgba = OPTUI_COLOR_HIGHLIGHT_INIT;
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags = 5;
                if (g_optui_page_cursors[g_optui_cur_page] != 0) {
                    sndmgr_queue_sfx_3d(OPTUI_SFX_CURSOR, NULL);
                }
                g_optui_page_cursors[g_optui_cur_page] = 0;
            }
        }
    }
}

void optui_refresh_page_labels(void) {
    s32 i;
    s32 base;
    s32 idx;
    OptuiCursorSet *p;

    switch (g_optui_cur_page) {
    case OPTUI_PAGE_MAIN:
        g_optui_label_entries[5].flags = OPTUI_LABEL_FLAG_SETTING_OFF;
        g_optui_label_entries[6].flags = OPTUI_LABEL_FLAG_SETTING_OFF;
        g_optui_label_entries[7].flags = OPTUI_LABEL_FLAG_SETTING_OFF;
        g_optui_label_entries[8].flags = OPTUI_LABEL_FLAG_SETTING_OFF;
        g_optui_label_entries[((OptuiRefreshGameState *)g_game_state)->ctrl_scheme + 5].flags = OPTUI_LABEL_FLAG_SETTING_ON;
        g_optui_label_entries[9].flags = OPTUI_LABEL_FLAG_SETTING_OFF;
        g_optui_label_entries[10].flags = OPTUI_LABEL_FLAG_SETTING_OFF;
        g_optui_label_entries[((OptuiRefreshGameState *)g_game_state)->sound_mode + 9].flags = OPTUI_LABEL_FLAG_SETTING_ON;
        break;
    case OPTUI_PAGE_KEY_CONFIG:
        i = OPTUI_KEYCFG_LABEL_COUNT;
        base = k_optui_keycfg_item_base + 8;
        do {
            i--;
            idx = base + i;
            g_optui_label_entries[idx].flags = 0;
            g_optui_label_entries[idx].flags = (k_optui_keycfg_label_masks[g_optui_keycfg_preset] >> i) & 1;
        } while (i != 0);
        break;
    case OPTUI_PAGE_SOUND:
        p = (OptuiCursorSet *)g_optui_page_cursors;
        if (p->sound_cursor == OPTUI_SND_CURSOR_STEREO) {
            if (((OptuiRefreshGameState *)g_game_state)->sound_mode != 0) {
                p->sound_cursor = OPTUI_SND_CURSOR_MONO;
            } else {
                p->sound_cursor = OPTUI_SND_CURSOR_STEREO;
            }
        }
        optui_draw_volume_digits(p);
        break;
    }
}

void optui_draw_menu_text(void) {
    OptuiLabelDesc *item = &g_optui_label_entries[OPTUI_LABEL_COUNT];
    u32 col;
    u16 pri;

    if (g_optui_highlight_phase & OPTUI_HIGHLIGHT_HALF_PERIOD) {
        g_optui_highlight_rgba += OPTUI_COLOR_HIGHLIGHT_STEP;
    } else {
        g_optui_highlight_rgba -= OPTUI_COLOR_HIGHLIGHT_STEP;
    }
    g_optui_highlight_phase++;
    prim_reset_rdp_cache();
    do {
        item--;
        if (item->flags & 1) {
            pri = 0;
            if (item->page_id == g_optui_cur_page) {
                g_optui_label_entries[k_optui_page_item_ranges[g_optui_cur_page].base_idx + g_optui_page_cursors[g_optui_cur_page]].flags |= OPTUI_LABEL_FLAG_SELECTED;
                col = OPTUI_COLOR_HIGHLIGHT_INIT;
                if (item->flags & 4) {
                    col = OPTUI_COLOR_DIM_LABEL;
                }
                if (item->flags & OPTUI_LABEL_FLAG_PULSE) {
                    col = g_optui_highlight_rgba;
                }
                if (item->flags & OPTUI_LABEL_FLAG_SETTING_OFF) {
                    col = OPTUI_COLOR_SETTING_RED;
                }
                pri = (!(g_optui_status_flags & OPTUI_STATUS_HIDE_TEXT)) << 15;
            } else {
                if (item->page_id >= 5) {
                    col = OPTUI_COLOR_TICKER;
                    pri = OPTUI_TICKER_PRI;
                    if (((OptuiTextOtState *)g_game_state_hi)->frame_parity != 0) {
                        if (item->page_id == 6) {
                            item->x++;
                            if (item->x > OPTUI_TICKER_X_MAX) {
                                item->x = OPTUI_TICKER_X_WRAP_L;
                            }
                        }
                        if (item->page_id == 7) {
                            item->x--;
                            if (item->x < OPTUI_TICKER_X_MIN) {
                                item->x = OPTUI_TICKER_X_WRAP_R;
                            }
                        }
                    }
                }
                if (g_optui_status_flags & OPTUI_STATUS_SUBPAGE_BG) {
                    pri = 0;
                }
            }
            if (pri != 0) {
                u8 *str = k_optui_menu_strings;
                s32 cnt = 0;
                s16 x, y;
                while (item->str_id != cnt) {
                    if (*str == INVALID_IDX_U8) {
                        cnt++;
                    }
                    str++;
                }
                x = item->x;
                y = item->y;
                if (*str != INVALID_IDX_U8) {
                    do {
                        Glyph4 *g = &k_optui_glyph_uv_table[*str];
                        OptuiTextPoly *poly = F5_PTR_GET(g_optui_poly_cursor, OptuiTextPoly);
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
                        poly->tpage = OPTUI_FONT_TPAGE;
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
                            F5_PTR_SET(poly->tex, void, g_optui_font_tex_info);
                            str++;
                        } else {
                            F5_PTR_SET(poly->tex, void, g_optui_font_tex_info);
                            str++;
                        }
                        F5_PTR_SET(((OptuiTextOtState *)g_game_state_hi)->ot_ptr, void, prim_draw_poly_ft4_quad(F5_PTR_GET(((OptuiTextOtState *)g_game_state_hi)->ot_ptr, void), poly, 0));
                        x += g->w;
                        F5_PTR_POSTINC(g_optui_poly_cursor, OptuiTextPoly);
                    } while (*str != INVALID_IDX_U8);
                }
            }
        }
    } while (item != g_optui_label_entries);
}

void optui_draw_volume_digits(void *cursor_set) {
    s32 i = 6;
    Arr6 x = k_optui_vol_digit_x;
    Arr6 y = k_optui_vol_digit_y;

    prim_reset_rdp_cache();
    do {
        i--;
        if (g_optui_vol_digit_glyphs[i] == INVALID_IDX_U8) {
            i -= 2;
        } else {
            Glyph4 *t = &k_optui_glyph_uv_table[g_optui_vol_digit_glyphs[i]];
            PolyFT4 *p = (PolyFT4 *)F5_PTR_GET(g_optui_poly_cursor, OptuiTextPoly);
            s32 x0 = x.v[i];
            s32 y0 = y.v[i];
            s32 u = t->u;
            s32 w = t->w;
            s32 v = t->v;
            s32 h = t->h;
            s32 x1, y2, u1, v2;

            p->tag = OPTUI_VOL_DIGIT_RGBA_TAG;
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
            p->tpage = OPTUI_FONT_TPAGE;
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
            F5_PTR_SET(p->tex_info, void, g_optui_font_tex_info);
            p->pad1A = 0;
            ((OptuiDigitOtState *)g_game_state_hi)->ot_ptr = (s32)F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((OptuiDigitOtState *)g_game_state_hi)->ot_ptr), p, 0));
            F5_PTR_POSTINC(g_optui_poly_cursor, OptuiTextPoly);
        }
    } while (i != 0);
}

void optui_load_subpage_gfx(void) {
    u16 bg_img_ids[2] = { OPTUI_ROM_ID_BG_KEYCFG, OPTUI_ROM_ID_BG_DISPLAY };
    s32 ret;

    ret = rom_archive_load_entry(bg_img_ids[g_optui_subpage_bg_idx], F5_PTR(void, g_gfx_bg_color_buf_0), S32_SIGN_BIT, &g_optui_subpage_load_ctx);
    gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
    if (g_optui_subpage_bg_idx == 0) {
        ret = F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, g_optui_tex_heap_cursor), &g_optui_subpage_tex_info, OPTUI_ROM_ID_KEYCFG_TEX, 1));
    }
    if (ret == -1) {
        g_optui_subpage_loaded_flag |= 1;
    }
    g_optui_main_state = 0;
}

void optui_format_volume_digits(s32 digit_base_idx, u32 volume, s32 page_idx) {
    u32 tens;

    if (volume != 0) {
        if (volume >= OPTUI_VOL_MAX) {
            g_optui_vol_digit_glyphs[digit_base_idx] = OPTUI_GLYPH_DIGIT_ZERO;
            g_optui_vol_digit_glyphs[digit_base_idx + 1] = OPTUI_GLYPH_DIGIT_ZERO;
            g_optui_vol_digit_glyphs[digit_base_idx + 2] = OPTUI_GLYPH_DIGIT_ONE;
        } else {
            tens = volume / OPTUI_DECIMAL_BASE;
            if (tens != 0) {
                g_optui_vol_digit_glyphs[digit_base_idx + 1] = tens + OPTUI_GLYPH_DIGIT_ZERO;
            } else {
                g_optui_vol_digit_glyphs[digit_base_idx + 1] = OPTUI_GLYPH_SPACE;
            }
            g_optui_vol_digit_glyphs[digit_base_idx] = volume % OPTUI_DECIMAL_BASE + OPTUI_GLYPH_DIGIT_ZERO;
            g_optui_vol_digit_glyphs[digit_base_idx + 2] = OPTUI_GLYPH_SPACE;
        }
        if (digit_base_idx != 0) {
            g_optui_label_entries[k_optui_page_item_ranges[page_idx].base_idx + 6].flags = 0;
        } else {
            g_optui_label_entries[k_optui_page_item_ranges[page_idx].base_idx + 5].flags = 0;
        }
    } else {
        g_optui_vol_digit_glyphs[digit_base_idx] = INVALID_IDX_U8;
        g_optui_vol_digit_glyphs[digit_base_idx + 1] = INVALID_IDX_U8;
        g_optui_vol_digit_glyphs[digit_base_idx + 2] = INVALID_IDX_U8;
        if (digit_base_idx != 0) {
            g_optui_label_entries[k_optui_page_item_ranges[page_idx].base_idx + 6].flags = 1;
        } else {
            g_optui_label_entries[k_optui_page_item_ranges[page_idx].base_idx + 5].flags = 1;
        }
    }
}
