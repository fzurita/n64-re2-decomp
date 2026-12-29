/* Merged Pure-C TU: ovl01/game/ovl01_mod_245 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

enum PrologueScenarioMode {
    PROLOGUE_SCEN_LEON_A   = 0,
    PROLOGUE_SCEN_CLAIRE_A = 1,
    PROLOGUE_SCEN_LEON_B   = 2,
    PROLOGUE_SCEN_CLAIRE_B = 3
};

enum PrologueStageOffset {
    PROLOGUE_STAGE_SCENARIO_A = 0,
    PROLOGUE_STAGE_SCENARIO_B = 1
};

enum PrologueScenarioAStep {
    PROLOGUE_A_STEP_INIT              = 0,
    PROLOGUE_A_STEP_SLIDE0_VOICE1     = 1,
    PROLOGUE_A_STEP_SLIDE1_SCROLL     = 2,
    PROLOGUE_A_STEP_SLIDE2_VOICE3     = 3,
    PROLOGUE_A_STEP_SLIDE3_VOICE4     = 4,
    PROLOGUE_A_STEP_SLIDE4_FADE_OUT   = 5,
    PROLOGUE_A_STEP_START_FMV_OPENING = 6,
    PROLOGUE_A_STEP_WAIT_FMV_OPENING  = 7,
    PROLOGUE_A_STEP_START_FMV_INTRO   = 8,
    PROLOGUE_A_STEP_WAIT_FMV_INTRO    = 9,
    PROLOGUE_A_STEP_FINISH            = 10
};

enum PrologueLeonBStep {
    PROLOGUE_LB_STEP_INIT              = 0,
    PROLOGUE_LB_STEP_VOICE6            = 1,
    PROLOGUE_LB_STEP_VOICE7_8          = 2,
    PROLOGUE_LB_STEP_SLIDE0_VOICE9     = 3,
    PROLOGUE_LB_STEP_VOICE10           = 4,
    PROLOGUE_LB_STEP_VOICE11           = 5,
    PROLOGUE_LB_STEP_SLIDE1_FADE_OUT   = 6,
    PROLOGUE_LB_STEP_START_FMV_OPENING = 7,
    PROLOGUE_LB_STEP_WAIT_FMV_OPENING  = 8,
    PROLOGUE_LB_STEP_START_FMV_INTRO   = 9,
    PROLOGUE_LB_STEP_WAIT_FMV_INTRO    = 10,
    PROLOGUE_LB_STEP_FINISH            = 11
};

enum PrologueClaireBStep {
    PROLOGUE_CB_STEP_INIT              = 0,
    PROLOGUE_CB_STEP_VOICE6            = 1,
    PROLOGUE_CB_STEP_VOICE7            = 2,
    PROLOGUE_CB_STEP_VOICE8            = 3,
    PROLOGUE_CB_STEP_VOICE9            = 4,
    PROLOGUE_CB_STEP_SLIDE0_VOICE14    = 5,
    PROLOGUE_CB_STEP_VOICE10           = 6,
    PROLOGUE_CB_STEP_VOICE11           = 7,
    PROLOGUE_CB_STEP_VOICE12_SLIDE1    = 8,
    PROLOGUE_CB_STEP_VOICE13_FADE_OUT  = 9,
    PROLOGUE_CB_STEP_START_FMV_OPENING = 10,
    PROLOGUE_CB_STEP_WAIT_FMV_OPENING  = 11,
    PROLOGUE_CB_STEP_START_FMV_INTRO   = 12,
    PROLOGUE_CB_STEP_WAIT_FMV_INTRO    = 13,
    PROLOGUE_CB_STEP_FINISH            = 14
};

typedef struct {
    u8 pad0[0x215F8];
    s16 cur_stage_id;
} PrologueMainGameState;
typedef struct {
    u8 pad0[0x25C];
    u16 pad_trigger;
    u8 pad25E[0x17FE];
    u32 voice_status_flags;
} PrologueGameStateHi;
typedef struct {
    u8 pad0[0x96];
    s16 fade_override_flag;
} PrologueFadeCtrl;
typedef struct {
    u8 b[5];
} Blk5;
typedef struct {
    s32 w[5];
    s32 pixel_data_addr;
    s32 pal_data_addr;
} PrologueTexDesc;
typedef struct {
    s32 tex_flags;
    s32 tex_width;
    s32 tex_stride;
    s32 tex_height;
    s32 tex_format;
} PrologueBlankTexDesc;
typedef struct {
    u8 pad_0[1];
    s8 slot_flags;
    u8 pad_2[2];
    s16 vol_target;
    s16 vol_cur;
} PrologueBgmSlotState;
typedef struct {
    u8 pad_0[0x18284];
    u8 *heap_cursor;
    u8 pad_18288[0x19A3C - 0x18288];
    s32 system_flags;
    u8 pad_19A40[0x19A5C - 0x19A40];
    s32 status_flags;
    u8 pad_19A60[0x19A74 - 0x19A60];
    u8 bg_slide_idx;
    s8 bg_slide_dirty;
    u8 pad_19A76[0x2148B - 0x19A76];
    u8 stage_id;
} PrologueInitGameState;
typedef struct {
    u16 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
} PrologueFadeSlotParams;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flags;
} PrologueCleanupGameState;
typedef struct {
    u8 pad0[0x10];
    s16 chan0_alpha;
    u8 pad12[0x82];
    s16 fade_mask;
    s16 fade_override_flag;
} PrologueCleanupFadeCtrl;
typedef struct {
    u8 pad[0x10];
    s16 alpha_cur;
    s16 alpha_step;
    u8 pad2[0x18];
} PrologueFadeChannel;
typedef struct {
    u8 pad[0x14];
    s32 pixel_data_addr;
    u8 pad2[4];
} PrologueSlideTex;
typedef struct {
    u8 pad[0x19A3C];
    s32 system_flags;
    u8 pad2[0x19A5C - 0x19A40];
    s32 status_flags;
} PrologueScenAGameState;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flags;
    u8 pad19A40[0x1C];
    u32 status_flags;
} PrologueScenBGameState;
typedef struct {
    u8 state_flags;
    u8 layer_flags;
    u8 param_b;
    u8 sprite_idx;
    s32 timer_word;
    s32 rgb_color;
} PrologueScriptItem;
typedef struct {
    u16 tpage_ofs;
    u16 clut_ofs;
    u8 tex_u;
    u8 tex_v;
    u8 tex_w;
    u8 tex_h;
    u8 draw_w;
    u8 draw_h;
} PrologueSpriteDef;
typedef struct {
    union {
        s32 col;
        struct {
            u8 r, g, b, code;
        } c;
    } u0;
    s16 x0, y0;
    u8 u0_, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    s16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad26;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad34;
    void *tex;
} PrologueTextPoly;
typedef struct {
    u8 pad0[0x18204];
    s32 ot_gfx_ptr;
    u8 pad18208[0x330];
    u8 frame_buf_idx;
} PrologueRenderGameState;

extern PrologueGameStateHi g_game_state_hi;
extern void (*k_prologue_fade_handlers[])(void);
extern void (*k_prologue_scenario_handlers[])(void);
extern u8 g_prologue_fade_flags;
extern u8 g_prologue_skip_allowed;
extern u8 g_prologue_fade_state;
extern u8 g_prologue_fade_channel;
extern u8 g_prologue_skip_phase;
extern u16 g_prologue_step_idx;
extern u16 g_prologue_step_timer;
extern u16 g_prologue_scenario_mode;
extern u16 g_prologue_saved_scenario_mode;
extern s32 g_prologue_saved_video_mode;
extern s16 g_fade_channels;
extern u8 g_snd_bgm_fade_state;
extern s16 g_prologue_sprite_count;
extern s32 g_prologue_sprite_vis_mask;
extern Blk5 k_prologue_slide_counts;
extern u8 *g_arena_asset_work_buf;
extern s32 g_pad_rumble_stop_req;
extern u8 g_screen_overlay_mode;
extern s32 g_gfx_zbuf_addr;
extern PrologueBgmSlotState g_snd_bgm_slot_states;
extern s32 k_prologue_script_scenario_a;
extern s32 k_prologue_script_leon_b;
extern s32 k_prologue_script_claire_b;
extern u16 k_prologue_bg_tex_ids[];
extern u8 *g_prologue_bg_scratch_buf;
extern u8 *g_prologue_pal_scratch_buf;
extern PrologueTexDesc g_prologue_text_sheet_a_tex;
extern u16 g_prologue_scroll_slow_timer;
extern u16 g_prologue_scroll_fast_timer;
extern u8 g_rom_voice_volume;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern PrologueSpriteDef k_prologue_text_sprite_defs[];
extern s16 g_prologue_scroll_slow_delta;
extern s16 g_prologue_scroll_fast_delta;
extern PrologueTextPoly g_prologue_text_poly_bufs[][32];

extern void rom_voice_stop(void);
extern s32 gfx_get_video_mode_idx(void);
extern void n64_sched_set_audio_pause(s32);
extern void bgm_ctrl_select_stage_bgm_table(void);
extern void sndmgr_fade_out_bgm(s32, s32);
extern void main_queue_video_mode(s32);
extern void gfx_cam_set_projection(s32);
extern u32 prim_load_rom_tex(void *, PrologueTexDesc *, s32, s32);
extern void task_suspend(s32);
extern void sndmgr_load_main_bgm(void);
extern void re2_memset(void *, s32, s32);
extern void gfx_reset_bg_sprite_format(void);
extern void task_exit(void);
extern void task_resume(s32);
extern void bgm_ctrl_stop_all_se(void);
extern void sndmgr_exec_bgm_cmd(s32);
extern void rom_voice_play(s32, s32);
extern void gfx_config_bg_fade_slot(s32, s32, void *);
extern void fmvplay_start_movie(s32);
extern void prim_reset_rdp_cache(void);
extern s32 prim_draw_poly_ft4_quad(s32, PrologueTextPoly *, s32);
void prologue_init_sequence(void);
void prologue_cleanup_and_exit(void);
void prologue_step_fade_out(void);
void prologue_render_text_sprites(void);
void prologue_set_sprite_mask_state(s8 arg0, u8 arg1);
void prologue_setup_fade_channel(s32 arg0, s16 arg1, s32 arg2, void *arg3);

void prologue_main_entry(void) {
    extern PrologueFadeCtrl g_screen_fade_ctrl;

    extern void task_sleep(s32);
    extern PrologueMainGameState g_game_state;
    extern u32 g_prologue_total_frames;

    u16 saved = g_game_state.cur_stage_id;
    s32 *pa = &g_prologue_saved_video_mode;

    *pa = gfx_get_video_mode_idx();
    g_game_state.cur_stage_id = -1;
    bgm_ctrl_select_stage_bgm_table();
    g_game_state.cur_stage_id = saved;
    prologue_init_sequence();
    n64_sched_set_audio_pause(1);
    while (1) {
        if (g_prologue_total_frames >= 401U && g_prologue_skip_allowed != 0 && (g_game_state_hi.pad_trigger & 0x20)) {
            if (g_prologue_skip_phase == 0) {
                g_prologue_skip_phase = 1;
                if (g_game_state_hi.voice_status_flags & 0x20) {
                    rom_voice_stop();
                }
                sndmgr_fade_out_bgm(90, 24);
                g_prologue_fade_flags = 8;
                g_screen_fade_ctrl.fade_override_flag = 1;
                g_prologue_fade_channel = 0;
                g_prologue_fade_flags = 0;
                prologue_step_fade_out();
                g_prologue_fade_channel = 3;
                g_prologue_fade_flags = 0;
                prologue_step_fade_out();
                g_prologue_step_timer = 0;
                g_prologue_saved_scenario_mode = g_prologue_scenario_mode;
                switch (g_prologue_scenario_mode) {
                case PROLOGUE_SCEN_LEON_A:
                case PROLOGUE_SCEN_CLAIRE_A:
                    g_prologue_step_idx = 6;
                    break;
                case PROLOGUE_SCEN_LEON_B:
                    g_prologue_step_idx = 7;
                    break;
                case PROLOGUE_SCEN_CLAIRE_B:
                    g_prologue_step_idx = 10;
                    break;
                }
                g_prologue_scenario_mode = 4;
            }
            { u8 t2c = g_prologue_skip_phase; if (t2c == 2) {
                u16 four = (u16)(4 + (((u32)t2c << 1) & 1U));
                g_prologue_saved_scenario_mode = four;
                g_prologue_scenario_mode = four;
                g_prologue_skip_phase = 3;
                g_prologue_fade_state = 3;
            } }
        }
        k_prologue_fade_handlers[g_prologue_fade_state]();
        k_prologue_scenario_handlers[g_prologue_scenario_mode]();
        prologue_render_text_sprites();
        g_prologue_total_frames++;
        if (g_prologue_total_frames == 0xFFFFFFFFU) {
            g_prologue_total_frames = 401;
        }
        task_sleep(1);
    }
}

void prologue_handle_skip_fade(void) {
    extern s32 fade_is_channel_done();

    extern s32 g_prologue_total_frames;
    extern s32 g_prologue_active_script_ptr;

    s32 var_v1;
    u32 var_a0;

    var_v1 = g_prologue_active_script_ptr;
    var_a0 = 0;
    do {
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x10) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a0 += 1;
        var_v1 += 0xC;
    } while (var_a0 < (u32) g_prologue_sprite_count);
    if (g_prologue_skip_phase == 1) {
        g_prologue_total_frames = 0;
        if ((g_snd_bgm_fade_state == 0) && ((fade_is_channel_done(0) != 0) || (g_fade_channels == 0x7FFF))) {
            g_prologue_sprite_vis_mask = 0;
            prologue_set_sprite_mask_state(0, 1);
            g_prologue_skip_phase = 2;
            g_prologue_step_timer = 0x5A;
            g_prologue_scenario_mode = g_prologue_saved_scenario_mode;
        }
    }
}

void prologue_init_sequence(void) {
    extern volatile s32 g_z104_heap_base;
    extern u8 *g_arena_room_scratch_buf;
    extern s16 *g_bgm_room_track_pair_ptr;
    extern PrologueBlankTexDesc g_prologue_blank_bg_tex;
    extern PrologueTexDesc g_prologue_slide0_tex;
    extern PrologueTexDesc g_prologue_slide1_tex;
    extern PrologueTexDesc g_prologue_slide2_tex;
    extern PrologueTexDesc g_prologue_slide3_tex;
    extern PrologueTexDesc g_prologue_slide4_tex;
    extern PrologueTexDesc g_prologue_text_sheet_b_tex;
    extern PrologueTexDesc g_prologue_active_text_tex;
    extern void fade_set_bg_clear_mode(s32, s32);

    extern void task_sleep(s16);
    extern PrologueInitGameState g_game_state;
    extern s32 g_prologue_total_frames;
    extern s32 *g_prologue_active_script_ptr;

    u8 pad10[16];
    u8 sp20[8];
    Blk5 sp28;
    s16 sp30;
    u8 *p;
    u8 *saved;

    (void)pad10;
    g_z104_heap_base = g_gfx_zbuf_addr;
    p = g_arena_asset_work_buf + 0x3B800;
    task_sleep(1);

    p = (u8 *)(((u32)p + 0xF) & ~0xF);
    g_prologue_bg_scratch_buf = p;
    while (p < g_arena_asset_work_buf + 0x4E400) {
        *p++ = 0;
    }
    p = (u8 *)(((u32)p + 0xF) & ~0xF);
    g_prologue_pal_scratch_buf = p;
    while (p < g_arena_asset_work_buf + 0x4E600) {
        *p++ = 0;
    }

    g_prologue_blank_bg_tex.tex_stride = 0x140;
    g_prologue_blank_bg_tex.tex_width = 0x140;
    g_prologue_blank_bg_tex.tex_height = 0xF0;
    g_prologue_blank_bg_tex.tex_format = 1;
    re2_memset(sp20, 0, 5);
    sp28 = k_prologue_slide_counts;
    task_suspend(0);
    fade_set_bg_clear_mode(2, 1);
    g_pad_rumble_stop_req = 1;
    g_game_state.status_flags |= 0x10;
    gfx_cam_set_projection(0xD0);

    g_screen_overlay_mode = 0;
    g_prologue_skip_allowed = 1;
    g_prologue_fade_channel = 0;
    g_prologue_fade_state = 1;
    g_prologue_step_idx = 0;
    g_prologue_step_timer = 0;
    g_prologue_sprite_vis_mask = 0;
    g_prologue_scroll_slow_timer = 0;
    g_prologue_scroll_fast_timer = 0;
    g_prologue_skip_phase = 0;
    g_prologue_total_frames = 0;
    g_prologue_fade_flags = 0;
    main_queue_video_mode(0);
    task_sleep(1);

    if (g_game_state.system_flags & 0x20000) {
        if (g_game_state.system_flags & 8) {
            g_prologue_fade_state = 3;
            g_prologue_scenario_mode = 4;
        } else if (g_game_state.status_flags < 0) {
            if (g_game_state.status_flags & 0x40000000) {
                g_prologue_scenario_mode = 3;
            } else {
                g_prologue_scenario_mode = 1;
            }
        } else {
            if (g_game_state.status_flags & 0x40000000) {
                g_prologue_scenario_mode = 2;
            } else {
                g_prologue_scenario_mode = 0;
            }
        }
    } else if (g_game_state.system_flags & 8) {
        g_prologue_fade_state = 3;
        g_prologue_scenario_mode = 4;
    } else {
        sp30 = g_game_state.stage_id - 0xF;
        switch ((u16)sp30) {
        case PROLOGUE_STAGE_SCENARIO_A:
            if (g_game_state.status_flags < 0) {
                g_prologue_scenario_mode = 1;
            } else {
                g_prologue_scenario_mode = 0;
            }
            break;
        case PROLOGUE_STAGE_SCENARIO_B:
            if (g_game_state.status_flags < 0) {
                g_prologue_scenario_mode = 3;
            } else {
                g_prologue_scenario_mode = 2;
            }
            break;
        default:
            prologue_cleanup_and_exit();
            break;
        }
    }

    g_game_state.bg_slide_dirty = 0;
    sp30 = 0;
    switch (g_prologue_scenario_mode) {
    case PROLOGUE_SCEN_LEON_A:
    case PROLOGUE_SCEN_CLAIRE_A: {
        u16 *t14;
        saved = g_game_state.heap_cursor;
        sp30 = 0x2BFF;
        g_bgm_room_track_pair_ptr = &sp30;
        g_snd_bgm_slot_states.slot_flags = 0;
        g_snd_bgm_slot_states.vol_target = 0x64;
        g_snd_bgm_slot_states.vol_cur = 0x64;
        g_game_state.heap_cursor = g_arena_room_scratch_buf + 0x52C38;
        sndmgr_load_main_bgm();
        g_game_state.heap_cursor = saved;
        g_prologue_sprite_count = 0x1C;
        g_prologue_active_script_ptr = &k_prologue_script_scenario_a;
        prim_load_rom_tex(g_arena_room_scratch_buf, &g_prologue_slide0_tex, k_prologue_bg_tex_ids[0], 0);
        prim_load_rom_tex(g_arena_room_scratch_buf + 0xF230, &g_prologue_slide1_tex, k_prologue_bg_tex_ids[1], 0);
        prim_load_rom_tex(g_arena_room_scratch_buf + 0x255A8, &g_prologue_slide2_tex, k_prologue_bg_tex_ids[2], 0);
        prim_load_rom_tex(g_arena_room_scratch_buf + 0x347D8, &g_prologue_slide3_tex, k_prologue_bg_tex_ids[3], 0);
        prim_load_rom_tex(g_arena_room_scratch_buf + 0x43A08, &g_prologue_slide4_tex, k_prologue_bg_tex_ids[4], 0);
        break;
    }
    case PROLOGUE_SCEN_LEON_B: {
        saved = g_game_state.heap_cursor;
        sp30 = 0x2CFF;
        g_bgm_room_track_pair_ptr = &sp30;
        g_snd_bgm_slot_states.slot_flags = 0;
        g_snd_bgm_slot_states.vol_target = 0x64;
        g_snd_bgm_slot_states.vol_cur = 0x64;
        g_game_state.heap_cursor = g_arena_room_scratch_buf;
        sndmgr_load_main_bgm();
        g_game_state.heap_cursor = saved;
        g_prologue_sprite_count = 0xC;
        g_prologue_active_script_ptr = &k_prologue_script_leon_b;
        prim_load_rom_tex(g_arena_room_scratch_buf, &g_prologue_slide0_tex, k_prologue_bg_tex_ids[8], 0);
        prim_load_rom_tex(g_arena_room_scratch_buf + 0xF230, &g_prologue_slide1_tex, k_prologue_bg_tex_ids[9], 0);
        break;
    }
    case PROLOGUE_SCEN_CLAIRE_B: {
        g_game_state.bg_slide_dirty = -1;
        g_game_state.bg_slide_idx = sp28.b[4];
        task_sleep(1);
        saved = g_game_state.heap_cursor;
        sp30 = 0x2CFF;
        g_bgm_room_track_pair_ptr = &sp30;
        g_snd_bgm_slot_states.slot_flags = 0;
        g_snd_bgm_slot_states.vol_target = 0x64;
        g_snd_bgm_slot_states.vol_cur = 0x64;
        g_game_state.heap_cursor = g_arena_room_scratch_buf + 0x52C38;
        sndmgr_load_main_bgm();
        g_game_state.heap_cursor = saved;
        g_prologue_sprite_count = 0x12;
        g_prologue_active_script_ptr = &k_prologue_script_claire_b;
        prim_load_rom_tex(g_arena_room_scratch_buf, &g_prologue_slide0_tex, k_prologue_bg_tex_ids[7], 0);
        prim_load_rom_tex(g_arena_room_scratch_buf + 0xF230, &g_prologue_slide1_tex, k_prologue_bg_tex_ids[9], 0);
        break;
    }
    }

    prim_load_rom_tex((void *)((prim_load_rom_tex(g_arena_asset_work_buf + 0x3B800, &g_prologue_text_sheet_a_tex, 0x15BC, 1) + 7) & ~7), &g_prologue_text_sheet_b_tex, 0x15BD, 1);
    g_prologue_active_text_tex = g_prologue_text_sheet_a_tex;
    g_z104_heap_base = 0;
    g_prologue_slide0_tex.pixel_data_addr -= 0x1E00;
    g_prologue_slide1_tex.pixel_data_addr -= 0x1E00;
    g_prologue_slide2_tex.pixel_data_addr -= 0x1E00;
    g_prologue_slide3_tex.pixel_data_addr -= 0x1E00;
    g_prologue_slide4_tex.pixel_data_addr -= 0x1E00;
}

void prologue_cleanup_and_exit(void) {
    extern s32 g_z104_heap_base;
    extern u16 *g_bgm_room_track_pair_ptr;
    extern void task_sleep(s32);

    extern void fade_set_bg_clear_mode(s32, s32);
    extern s32 fade_is_channel_done(s32);
    extern PrologueCleanupGameState g_game_state;
    extern PrologueCleanupFadeCtrl g_screen_fade_ctrl;

    u16 sp10;
    s32 flag;

    g_z104_heap_base = g_gfx_bg_zbuf_scratch_addr;
    while (1) {
        flag = 0;
        if (fade_is_channel_done(0) == 0 && g_screen_fade_ctrl.chan0_alpha != 0x7FFF) {
            flag = (fade_is_channel_done(3) == 0);
        }
        if (flag == 0) {
            break;
        }
        task_sleep(1);
    }
    n64_sched_set_audio_pause(0);
    task_sleep(1);
    if (g_game_state.status_flags & 0x20) {
        rom_voice_stop();
    }
    sp10 = 0xFFFF;
    g_bgm_room_track_pair_ptr = &sp10;
    sndmgr_load_main_bgm();
    bgm_ctrl_stop_all_se();
    g_pad_rumble_stop_req = 1;
    g_game_state.status_flags &= ~0x10;
    fade_set_bg_clear_mode(2, 1);
    gfx_reset_bg_sprite_format();
    main_queue_video_mode(12);
    g_screen_fade_ctrl.fade_override_flag = 0;
    g_screen_fade_ctrl.fade_mask = -1;
    sndmgr_exec_bgm_cmd(0x01007800);
    g_rom_voice_volume = 120;
    task_resume(0);
    task_exit();
}

void prologue_step_fade_in(void) {
    extern s32 fade_set_bg_clear_mode();
    extern s32 fade_start_channel();
    extern s32 fade_is_channel_done();

    if (g_prologue_fade_flags & 1) {
        if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
            g_prologue_fade_state = 1;
            g_prologue_fade_flags ^= 1;
        }
    } else {
        fade_start_channel(g_prologue_fade_channel | 0x200, -0x100, 7, 1);
        g_prologue_fade_state = 0;
        g_prologue_fade_flags |= 1;
        fade_set_bg_clear_mode(5, 0);
    }
}

void prologue_step_fade_out(void) {
    extern s32 fade_set_bg_clear_mode(s32, s32);
    extern s32 fade_start_channel(s32, s32, s32, s32);
    extern s32 fade_is_channel_done(s32);
    extern PrologueFadeChannel g_screen_fade_ctrl[];

    u8 flags;
    PrologueFadeChannel *base;
    PrologueFadeChannel *e;

    base = g_screen_fade_ctrl;
    e = &base[g_prologue_fade_channel];
    if ((e->alpha_cur != 0x7FFF) && ((u16) e->alpha_cur != 0x8000) && (e->alpha_step != 0x100)) {
        if (g_prologue_fade_flags & 2) {
            if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                flags = g_prologue_fade_flags;
                g_prologue_fade_flags = flags & 0xFD;
                if (flags & 4) {
                    g_prologue_fade_state = 3;
                    g_prologue_sprite_vis_mask = 0;
                    prologue_set_sprite_mask_state(0, 1);
                } else {
                    if (flags & 8) {
                        g_prologue_fade_state = 1;
                    } else {
                        g_prologue_fade_state = 0;
                    }
                    g_prologue_fade_flags &= 0xF7;
                }
                fade_set_bg_clear_mode(5, 0);
            }
        } else {
            if ((((u32)e) << 1) & 1U) {
                g_prologue_fade_channel = 0;
            }
            fade_start_channel(g_prologue_fade_channel | 0x200, 0x100, 7, 1);
            g_prologue_fade_state = 2;
            g_prologue_fade_flags |= 2;
        }
    }
}

void prologue_idle_noop(void) {

}

void prologue_run_scenario_a(void) {
    extern s32 g_arena_room_scratch_buf;
    extern PrologueSlideTex g_prologue_slide2_tex;
    extern PrologueSlideTex g_prologue_slide3_tex;
    extern PrologueSlideTex g_prologue_slide4_tex;
    extern PrologueSlideTex g_prologue_text_sheet_b_tex;

    extern s32 fade_is_channel_done(s32);
    extern PrologueScenAGameState g_game_state;
    extern PrologueSlideTex g_prologue_blank_bg_tex;
    extern PrologueSlideTex g_prologue_slide0_tex;
    extern PrologueSlideTex g_prologue_slide1_tex;
    extern PrologueSlideTex g_prologue_active_text_tex;

    switch (g_prologue_step_idx) {
    case PROLOGUE_A_STEP_INIT:
        prologue_setup_fade_channel(3, 0, 0xFFFF, 0);
        sndmgr_exec_bgm_cmd(0x01006B00);
        g_rom_voice_volume = 0x6B;
        g_prologue_step_timer = 0;
        g_prologue_step_idx = 1;
        g_prologue_fade_channel = 3;
        break;
    case PROLOGUE_A_STEP_SLIDE0_VOICE1:
        if (g_prologue_step_timer == 0xF0) {
            gfx_config_bg_fade_slot(1, 2, &g_prologue_slide0_tex);
            gfx_config_bg_fade_slot(0, 2, &g_prologue_blank_bg_tex);
            prologue_step_fade_in();
        }
        if (g_prologue_step_timer == 0x1A4) {
            rom_voice_play(1, 1);
        }
        if (g_prologue_step_timer == 0x1AE) {
            g_prologue_sprite_vis_mask = 3;
            prologue_set_sprite_mask_state(7, 1);
        }
        if (g_prologue_step_timer == 0x319) {
            g_prologue_sprite_vis_mask = 3;
            prologue_set_sprite_mask_state(0xB, 0);
        }
        if (g_prologue_step_timer == 0x337) {
            g_prologue_slide0_tex.pixel_data_addr = g_arena_room_scratch_buf + 0xF230;
            gfx_config_bg_fade_slot(0, 2, &g_prologue_slide0_tex);
            prologue_step_fade_out();
            g_prologue_fade_channel = 0;
            prologue_step_fade_in();
            g_prologue_fade_flags = 8;
            g_prologue_sprite_vis_mask = 0x3C;
            prologue_set_sprite_mask_state(0x17, 0);
            g_prologue_step_idx = 2;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE1_SCROLL:
        if ((g_prologue_step_timer & 0xF) == 0) {
            g_prologue_slide1_tex.pixel_data_addr += 0x140;
            gfx_config_bg_fade_slot(0, 2, &g_prologue_slide1_tex);
        }
        if (g_prologue_step_timer == 0x40) {
            rom_voice_play(1, 2);
        }
        if (g_prologue_step_timer == 0x4A) {
            g_prologue_sprite_vis_mask = 0xC0;
            prologue_set_sprite_mask_state(7, 0);
        }
        if (g_prologue_step_timer == 0x15D) {
            g_prologue_sprite_vis_mask = 0xC0;
            prologue_set_sprite_mask_state(0xB, 0);
        }
        if (g_prologue_step_timer == 0x167) {
            g_prologue_sprite_vis_mask = 0x300;
            prologue_set_sprite_mask_state(7, 0);
        }
        if (g_prologue_step_timer == 0x36B) {
            g_prologue_sprite_vis_mask = 0x300;
            prologue_set_sprite_mask_state(0xB, 0);
            prologue_step_fade_out();
        }
        if (g_prologue_step_timer == 0x389) {
            g_prologue_sprite_vis_mask = 0x3C;
            prologue_set_sprite_mask_state(0x1B, 0);
            g_prologue_sprite_vis_mask = 0x400;
            prologue_set_sprite_mask_state(0x47, 0);
            g_prologue_step_idx = 3;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE2_VOICE3:
        if (g_prologue_step_timer == 0x5E) {
            gfx_config_bg_fade_slot(1, 2, &g_prologue_slide2_tex);
            g_prologue_fade_channel = 3;
            prologue_step_fade_in();
            g_prologue_sprite_vis_mask = 0x7800;
            prologue_set_sprite_mask_state(7, 0);
            rom_voice_play(1, 3);
        }
        if (g_prologue_step_timer == 0x68) {
            g_prologue_sprite_vis_mask = 0x18000;
            prologue_set_sprite_mask_state(7, 0);
        }
        if (g_prologue_step_timer == 0xCC) {
            g_prologue_sprite_vis_mask = 0x400;
            prologue_set_sprite_mask_state(0x4B, 0);
        }
        if (g_prologue_step_timer == 0x17D) {
            g_prologue_sprite_vis_mask = 0x18000;
            prologue_set_sprite_mask_state(0xB, 0);
        }
        if (g_prologue_step_timer == 0x19B) {
            gfx_config_bg_fade_slot(0, 2, &g_prologue_slide3_tex);
            g_prologue_fade_channel = 3;
            g_prologue_fade_flags = 0;
            prologue_step_fade_out();
            g_prologue_fade_channel = 0;
            prologue_step_fade_in();
            g_prologue_sprite_vis_mask = 0x7800;
            prologue_set_sprite_mask_state(0xB, 0);
            g_prologue_step_idx = 4;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE3_VOICE4:
        if (g_prologue_step_timer == 0x5E) {
            g_prologue_sprite_vis_mask = 0;
            prologue_set_sprite_mask_state(0, 1);
            rom_voice_play(1, 4);
        }
        if (g_prologue_step_timer == 0x68) {
            g_prologue_sprite_vis_mask = 0x60000;
            prologue_set_sprite_mask_state(7, 0);
        }
        if (g_prologue_step_timer == 0x226) {
            g_prologue_active_text_tex = g_prologue_text_sheet_b_tex;
            g_prologue_fade_flags ^= 2;
            prologue_step_fade_out();
            g_prologue_sprite_vis_mask = 0x60000;
            prologue_set_sprite_mask_state(0xB, 0);
        }
        if (g_prologue_step_timer == 0x244) {
            g_prologue_fade_flags = 8;
            g_prologue_sprite_vis_mask = 0x80000;
            prologue_set_sprite_mask_state(0x27, 0);
            g_prologue_step_idx = 5;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE4_FADE_OUT:
        if (g_prologue_step_timer == 0x60) {
            gfx_config_bg_fade_slot(1, 2, &g_prologue_slide4_tex);
            g_prologue_fade_channel = 3;
            g_prologue_fade_flags = 0;
            prologue_step_fade_in();
            g_prologue_sprite_vis_mask = 0xF00000;
            prologue_set_sprite_mask_state(7, 0);
            rom_voice_play(1, 5);
        }
        if (g_prologue_step_timer == 0x6A) {
            g_prologue_sprite_vis_mask = 0x03000000;
            prologue_set_sprite_mask_state(7, 0);
        }
        if (g_prologue_step_timer == 0xC9) {
            g_prologue_sprite_vis_mask = 0x03000000;
            prologue_set_sprite_mask_state(0xB, 0);
        }
        if (g_prologue_step_timer == 0xD3) {
            g_prologue_sprite_vis_mask = 0x0C000000;
            prologue_set_sprite_mask_state(7, 0);
        }
        if (g_prologue_step_timer == 0x105) {
            g_prologue_sprite_vis_mask = 0x80000;
            prologue_set_sprite_mask_state(0x2B, 0);
        }
        if (g_prologue_step_timer == 0x145) {
            g_prologue_sprite_vis_mask = 0x0C000000;
            prologue_set_sprite_mask_state(0xB, 0);
        }
        if (g_prologue_step_timer == 0x1BD) {
            sndmgr_fade_out_bgm(0x5A, 0x18);
            g_prologue_fade_flags = 8;
            g_prologue_skip_allowed = 0;
            g_prologue_skip_phase = 2;
            prologue_step_fade_out();
        }
        if (g_prologue_step_timer >= 0x1BE) {
            if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                g_prologue_skip_allowed = 1;
                g_prologue_sprite_vis_mask = 0;
                prologue_set_sprite_mask_state(0, 1);
                g_prologue_step_idx = 6;
                g_prologue_step_timer = 0;
            }
        }
        break;
    case PROLOGUE_A_STEP_START_FMV_OPENING:
        if (g_prologue_step_timer == 0x64 && g_snd_bgm_fade_state == 0) {
            g_pad_rumble_stop_req = 1;
            g_game_state.status_flags &= ~0x10;
            n64_sched_set_audio_pause(0);
            fmvplay_start_movie(3);
            g_prologue_step_idx = 7;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_WAIT_FMV_OPENING:
        if (!(g_game_state.system_flags & 0x200)) {
            n64_sched_set_audio_pause(1);
            g_prologue_step_idx = 8;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_START_FMV_INTRO:
        if (g_prologue_step_timer == 1) {
            n64_sched_set_audio_pause(0);
            fmvplay_start_movie(0xF);
            g_prologue_step_idx = 9;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_WAIT_FMV_INTRO:
        if (!(g_game_state.system_flags & 0x200)) {
            n64_sched_set_audio_pause(1);
            g_prologue_step_idx = 0xA;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_FINISH:
        if (g_prologue_step_timer == 0xA) {
            g_prologue_fade_state = 3;
            g_prologue_scenario_mode = 4;
        }
        break;
    }
    g_prologue_step_timer++;
}

void prologue_run_leon_b(void) {
    extern s32 fade_is_channel_done(u8);
    extern PrologueScenBGameState g_game_state;
    extern s32 g_prologue_blank_bg_tex;
    extern s32 g_prologue_slide0_tex;
    extern s32 g_prologue_slide1_tex;

    switch (g_prologue_step_idx) {
        case PROLOGUE_LB_STEP_INIT:
            prologue_setup_fade_channel(3, 0, 0xFFFF, 0);
            sndmgr_exec_bgm_cmd(0x01006B00);
            g_rom_voice_volume = 0x6B;
            g_prologue_step_timer = 0;
            g_prologue_step_idx = 1;
            g_prologue_fade_channel = 3;
            break;
        case PROLOGUE_LB_STEP_VOICE6:
            if (g_prologue_step_timer == 0xF0) {
                rom_voice_play(1, 6);
            }
            if (g_prologue_step_timer == 0xFA) {
                g_prologue_sprite_vis_mask = 3;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x20B) {
                g_prologue_sprite_vis_mask = 3;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 2;
            }
            break;
        case PROLOGUE_LB_STEP_VOICE7_8:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 7);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0xC;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0xBE) {
                rom_voice_play(1, 8);
            }
            if (g_prologue_step_timer == 0x184) {
                g_prologue_sprite_vis_mask = 0xC;
                prologue_set_sprite_mask_state(0xB, 0);
                gfx_config_bg_fade_slot(0, 2, &g_prologue_blank_bg_tex);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide0_tex);
                prologue_step_fade_in();
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 3;
            }
            break;
        case PROLOGUE_LB_STEP_SLIDE0_VOICE9:
            if (g_prologue_step_timer == 0x80) {
                rom_voice_play(1, 9);
            }
            if (g_prologue_step_timer == 0x8A) {
                g_prologue_sprite_vis_mask = 0x30;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x150) {
                g_prologue_sprite_vis_mask = 0x30;
                prologue_set_sprite_mask_state(0xB, 0);
            }
            if (g_prologue_step_timer == 0x18C) {
                prologue_step_fade_out();
                g_prologue_fade_flags = 8;
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 4;
            }
            break;
        case PROLOGUE_LB_STEP_VOICE10:
            if (g_prologue_step_timer == 0x3C) {
                rom_voice_play(1, 0xA);
            }
            if (g_prologue_step_timer == 0x46) {
                g_prologue_sprite_vis_mask = 0xC0;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x112) {
                g_prologue_sprite_vis_mask = 0xC0;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 5;
            }
            break;
        case PROLOGUE_LB_STEP_VOICE11:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 0xB);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0x300;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0xFD) {
                g_prologue_sprite_vis_mask = 0x300;
                prologue_set_sprite_mask_state(0xB, 0);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide1_tex);
                prologue_step_fade_in();
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 6;
            }
            break;
        case PROLOGUE_LB_STEP_SLIDE1_FADE_OUT:
            if (g_prologue_step_timer == 0x80) {
                rom_voice_play(1, 0xC);
            }
            if (g_prologue_step_timer == 0x8A) {
                g_prologue_sprite_vis_mask = 0xC00;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x133) {
                g_prologue_sprite_vis_mask = 0xC00;
                prologue_set_sprite_mask_state(0xB, 0);
            }
            if (g_prologue_step_timer == 0x205) {
                sndmgr_fade_out_bgm(0x5A, 0x18);
                g_prologue_fade_flags = 8;
                prologue_step_fade_out();
                g_prologue_skip_allowed = 0;
                g_prologue_skip_phase = 2;
            }
            if (g_prologue_step_timer >= 0x206U) {
                if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                    g_prologue_sprite_vis_mask = 0;
                    prologue_set_sprite_mask_state(0, 1);
                    g_prologue_skip_allowed = 1;
                    g_prologue_step_idx = 7;
                    g_prologue_step_timer = 0;
                }
            }
            break;
        case PROLOGUE_LB_STEP_START_FMV_OPENING:
            if (g_prologue_step_timer == 0x64 && g_snd_bgm_fade_state == 0) {
                g_pad_rumble_stop_req = 1;
                g_game_state.status_flags &= ~0x10;
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(3);
                g_prologue_step_idx = 8;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_WAIT_FMV_OPENING:
            if (!(g_game_state.system_flags & 0x200)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = 9;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_START_FMV_INTRO:
            if (g_prologue_step_timer == 1) {
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(0x10);
                g_prologue_step_idx = 0xA;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_WAIT_FMV_INTRO:
            if (!(g_game_state.system_flags & 0x200)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = 0xB;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_FINISH:
            if (g_prologue_step_timer == 0xA) {
                g_prologue_fade_state = 3;
                g_prologue_scenario_mode = 4;
            }
            break;
    }
    g_prologue_step_timer++;
}

void prologue_run_claire_b(void) {
    extern s32 fade_is_channel_done(u8);
    extern PrologueScenBGameState g_game_state;
    extern s32 g_prologue_blank_bg_tex;
    extern s32 g_prologue_slide0_tex;
    extern s32 g_prologue_slide1_tex;

    switch (g_prologue_step_idx) {
        case PROLOGUE_CB_STEP_INIT:
            prologue_setup_fade_channel(3, 0, 0xFFFF, 0);
            sndmgr_exec_bgm_cmd(0x01006B00);
            g_rom_voice_volume = 0x6B;
            g_prologue_step_timer = 0;
            g_prologue_step_idx = 1;
            g_prologue_fade_channel = 3;
            break;
        case PROLOGUE_CB_STEP_VOICE6:
            if (g_prologue_step_timer == 0xF0) {
                rom_voice_play(1, 6);
            }
            if (g_prologue_step_timer == 0xFA) {
                g_prologue_sprite_vis_mask = 3;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x20B) {
                g_prologue_sprite_vis_mask = 3;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 2;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE7:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 7);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0xC;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x1B6) {
                g_prologue_sprite_vis_mask = 0xC;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 3;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE8:
            if (g_prologue_step_timer == 0xA) {
                rom_voice_play(1, 8);
            }
            if (g_prologue_step_timer == 0x14) {
                g_prologue_sprite_vis_mask = 0x30;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x8C) {
                g_prologue_sprite_vis_mask = 0x30;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 4;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE9:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 9);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0xC0;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x142) {
                g_prologue_sprite_vis_mask = 0xC0;
                prologue_set_sprite_mask_state(0xB, 0);
                gfx_config_bg_fade_slot(0, 2, &g_prologue_blank_bg_tex);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide0_tex);
                prologue_step_fade_in();
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 5;
            }
            break;
        case PROLOGUE_CB_STEP_SLIDE0_VOICE14:
            if (g_prologue_step_timer == 0x80) {
                rom_voice_play(1, 0xE);
            }
            if (g_prologue_step_timer == 0x151) {
                prologue_step_fade_out();
                g_prologue_fade_flags = 8;
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 6;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE10:
            if (g_prologue_step_timer == 0x5A) {
                rom_voice_play(1, 0xA);
            }
            if (g_prologue_step_timer == 0x64) {
                g_prologue_sprite_vis_mask = 0x300;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x150) {
                g_prologue_sprite_vis_mask = 0x300;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 7;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE11:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 0xB);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0xC00;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x10A) {
                g_prologue_sprite_vis_mask = 0xC00;
                prologue_set_sprite_mask_state(0xB, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 8;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE12_SLIDE1:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 0xC);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0x3000;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x1B9) {
                g_prologue_sprite_vis_mask = 0x3000;
                prologue_set_sprite_mask_state(0xB, 0);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide1_tex);
                prologue_step_fade_in();
            }
            if (g_prologue_step_timer == 0x1C3) {
                g_prologue_sprite_vis_mask = 0xC000;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x2E2) {
                g_prologue_sprite_vis_mask = 0xC000;
                prologue_set_sprite_mask_state(0xB, 0);
            }
            if (g_prologue_step_timer == 0x300) {
                g_prologue_step_timer = 0;
                g_prologue_step_idx = 9;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE13_FADE_OUT:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 0xD);
            }
            if (g_prologue_step_timer == 0xB) {
                g_prologue_sprite_vis_mask = 0x30000;
                prologue_set_sprite_mask_state(7, 0);
            }
            if (g_prologue_step_timer == 0x181) {
                g_prologue_sprite_vis_mask = 0x30000;
                prologue_set_sprite_mask_state(0xB, 0);
            }
            if (g_prologue_step_timer == 0x253) {
                sndmgr_fade_out_bgm(0x5A, 0x18);
                g_prologue_fade_flags = 8;
                prologue_step_fade_out();
                g_prologue_skip_allowed = 0;
                g_prologue_skip_phase = 2;
            }
            if (g_prologue_step_timer >= 0x254U) {
                if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                    g_prologue_sprite_vis_mask = 0;
                    prologue_set_sprite_mask_state(0, 1);
                    g_prologue_skip_allowed = 1;
                    g_prologue_step_idx = 0xA;
                    g_prologue_step_timer = 0;
                }
            }
            break;
        case PROLOGUE_CB_STEP_START_FMV_OPENING:
            if (g_prologue_step_timer == 0x64 && g_snd_bgm_fade_state == 0) {
                g_pad_rumble_stop_req = 1;
                g_game_state.status_flags &= ~0x10;
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(3);
                g_prologue_step_idx = 0xB;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_WAIT_FMV_OPENING:
            if (!(g_game_state.system_flags & 0x200)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = 0xC;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_START_FMV_INTRO:
            if (g_prologue_step_timer == 1) {
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(0x10);
                g_prologue_step_idx = 0xD;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_WAIT_FMV_INTRO:
            if (!(g_game_state.system_flags & 0x200)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = 0xE;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_FINISH:
            if (g_prologue_step_timer == 0xA) {
                g_prologue_fade_state = 3;
                g_prologue_scenario_mode = 4;
            }
            break;
    }
    g_prologue_step_timer++;
}

void prologue_render_text_sprites(void) {
    extern PrologueRenderGameState g_game_state;
    extern s32 g_prologue_active_text_tex;
    extern PrologueScriptItem *g_prologue_active_script_ptr;

    PrologueScriptItem *item;
    PrologueTextPoly *poly;
    s32 cnt;
    PrologueSpriteDef *spr;
    s32 col;
    s16 x, y;
    s16 x2, y2;
    s16 u2;
    u8 v2;
    PrologueTextPoly *cur;

    prim_reset_rdp_cache();
    if (g_prologue_scroll_slow_timer != 0) {
        g_prologue_scroll_slow_timer--;
        g_prologue_scroll_slow_delta = 0;
    } else {
        g_prologue_scroll_slow_timer = 10;
        g_prologue_scroll_slow_delta = -1;
    }
    if (g_prologue_scroll_fast_timer != 0) {
        g_prologue_scroll_fast_timer--;
        g_prologue_scroll_fast_delta = 0;
    } else {
        g_prologue_scroll_fast_timer = 3;
        g_prologue_scroll_fast_delta = -1;
    }
    item = g_prologue_active_script_ptr;
    cnt = g_prologue_sprite_count;
    poly = g_prologue_text_poly_bufs[g_game_state.frame_buf_idx];
    do {
        cnt--;
        if (item->layer_flags & 0x10) {
            item->state_flags = 0;
        }
        if ((item->state_flags & 1) && ((item->layer_flags >> 4) == 2)) {
            spr = &k_prologue_text_sprite_defs[item->sprite_idx];
            if (item->state_flags & 4) {
                item->rgb_color += 0x20202;
                if (item->rgb_color > 0x60605F) {
                    item->rgb_color = 0x606060;
                    item->state_flags &= ~6;
                }
            }
            if (item->state_flags & 8) {
                item->rgb_color -= 0x10101;
                if (item->rgb_color <= 0) {
                    item->rgb_color = 0;
                    item->state_flags &= ~8;
                }
            }
            col = item->rgb_color + 0x2E000000;
            if (item->state_flags & 0x20) {
                spr->draw_w -= g_prologue_scroll_fast_delta * 2;
                spr->draw_h -= g_prologue_scroll_fast_delta * 2;
            }
            if (item->state_flags & 0x40) {
                spr->draw_w += g_prologue_scroll_fast_delta * 2;
                spr->draw_h += g_prologue_scroll_fast_delta * 2;
            }
            x = (0x140 - spr->draw_w) / 2;
            y = (0xF0 - spr->draw_h) / 2;
            x2 = x + spr->draw_w;
            y2 = y + spr->draw_h;
            u2 = spr->tex_u + spr->tex_w;
            v2 = spr->tex_v + spr->tex_h;
            poly->u0.col = col;
            cur = poly;
            poly->x0 = x;
            poly->y0 = y;
            poly->u0_ = spr->tex_u;
            poly->v0 = spr->tex_v;
            poly->clut = 0;
            poly->x1 = x2;
            poly->y1 = y;
            poly->u1 = u2;
            poly->v1 = spr->tex_v;
            poly->tpage = spr->tpage_ofs + 0xA0;
            poly->x2 = x;
            poly->y2 = y2;
            poly->u2 = spr->tex_u;
            poly->v2 = v2;
            poly->x3 = x2;
            poly->y3 = y2;
            poly->u3 = u2;
            poly->v3 = v2;
            poly->tex = &g_prologue_active_text_tex;
            poly->u0.c.code = 4;
            poly++;
            g_game_state.ot_gfx_ptr = prim_draw_poly_ft4_quad(g_game_state.ot_gfx_ptr, cur, 0);
        }
        item++;
    } while (cnt != 0);
}

void prologue_set_sprite_mask_state(s8 arg0, u8 arg1) {
    extern s32 g_prologue_active_script_ptr;

    s32 var_v1;
    u32 var_a2;

    var_v1 = g_prologue_active_script_ptr;
    var_a2 = 0;
    do {
        if (((u32) g_prologue_sprite_vis_mask >> var_a2) & 1) {
            (*(s8 *)(var_v1)) = arg0;
        } else if (arg1) {
            (*(s8 *)(var_v1)) = 0;
        }
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x10) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a2 += 1;
        var_v1 += 0xC;
    } while (var_a2 < (u32) g_prologue_sprite_count);
}

void prologue_setup_fade_channel(s32 arg0, s16 arg1, s32 arg2, void *arg3) {
    void *temp_v1;

    temp_v1 = (s16 *)((unsigned char *)&g_fade_channels + (arg0 * 0x2C));
    (*(s16 *)(temp_v1)) = arg1;
    (*(s32 *)((s8 *)(temp_v1) + (0x10))) = (s32) (arg2 | ((*(u8 *)((s8 *)(temp_v1) + (0x13))) << 0x18));
    if (arg3 != NULL) {
        (*(u16 *)((s8 *)(temp_v1) + (0x14))) = (u16) (*(u16 *)(arg3));
        (*(u16 *)((s8 *)(temp_v1) + (0x16))) = (u16) (*(u16 *)((s8 *)(arg3) + (2)));
        (*(u16 *)((s8 *)(temp_v1) + (0x18))) = (u16) (*(u16 *)((s8 *)(arg3) + (4)));
        (*(u16 *)((s8 *)(temp_v1) + (0x1A))) = (u16) (*(u16 *)((s8 *)(arg3) + (6)));
        return;
    }
    (*(u32 *)((s8 *)(temp_v1) + (0x14))) = 0;
    (*(u32 *)((s8 *)(temp_v1) + (0x18))) = 0x014000F0;
}
