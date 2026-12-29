/* Merged Pure-C TU: ovl01/game/ovl01_mod_003 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x1825C];
    s16 reset_flag;
} MainResetGameState;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x10];
    Gfx gfx0[1];
    u8 pad18[0x181E8];
    Gfx *dl_3d_cur;
    Gfx *dl_ovl0_cur;
    Gfx *dl_ovl1_cur;
    u8 pad1820C[2];
    u8 pad_hi;
    u8 pad_lo;
    u8 pad18210[0x182C];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 status_flags;
    u32 sys_flags_b;
} MainTickGameState;
typedef struct {
    u8 pad0[0xF];
    u8 vi_hold_flag;
    s16 ch0_level;
    u8 pad12[0xA];
    u8 ch0_tile_buf[0xB0];
    u8 pause_step;
    u8 padCD;
    u8 pause_req;
    u8 padCF;
    u16 pause_pad_cur;
    u16 pause_pad_trg;
} MainTickFadeCtrl;
typedef struct {
    u8 pad0[0x18538];
    s8 fb_toggle;
    s8 sound_mode;
    u8 pad1[0x1502];
    u32 sys_flags;
    u8 pad2[0x7F22];
    s8 game_config_flags;
} MainInitGameState;
typedef struct {
    u8 pad0[0xC0];
    s32 viewport_xy;
    s32 viewport_wh;
    u8 padC8[2];
    s8 default_ctrl_mode;
} MainInitFadeCtrl;
typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} FadeTilePrim;
typedef struct {
    u8 pad0[0xC];
    FadeTilePrim sub[2];
} FadeChannelTiles;
typedef struct {
    u8 pad0[0x10];
    FadeChannelTiles arr[4];
    u8 padC0[0xD];
    u8 intro_done_flag;
} MainBootFadeCtrl;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
} MainBootGameState;
typedef struct MainVideoModeEntry {
    s32 width;
    s32 height;
    s32 crop_l;
    s32 crop_r;
    s32 crop_t;
    s32 crop_b;
    s32 vi_h0;
    s32 vi_h1;
    s32 vi_v0;
    s32 vi_v1;
} MainVideoModeEntry;
typedef struct {
    u8 pad00[0x215F8];
    s16 stage;
    s16 room;
    s16 cut;
} MainBgQueueGameState;
typedef struct {
    u8 pad00[0xC8];
    u8 bg_clear_mode;
} MainBgQueueFadeCtrl;
typedef struct {
    u8 pad0[0x18290];
    s32 zone_list_ptr;
    u8 pad1[0x19A5C - 0x18294];
    s32 status_flags;
    u8 pad2[0x215FC - 0x19A60];
    s16 cut;
    u8 pad3[2];
    s16 prev_cut;
} MainCamCutGameState;
typedef struct {
    u8 pad0[0x18538];
    u8 fb_toggle;
    u8 pad18539[0x19A3C - 0x18539];
    u32 sys_flags;
} MainSubmitGameState;
typedef struct {
    u8 pad0[0xE];
    u8 retrace_interval;
    u8 vi_hold_flag;
} MainSubmitFadeCtrl;
typedef struct {
    u8 pad0[0x19A3C];
    s32 sys_flags;
} FadeStartGameState;
typedef struct {
    s16 level;
    s16 step;
    u8 blend_mode;
    u8 mask_r;
    u8 mask_g;
    u8 mask_b;
    u8 priority;
    u8 pad9[0x23];
} FadeChannelWork;
typedef struct { u8 pad0[0x18538]; u8 fb_toggle; } FadeRectGameState;
typedef struct {
    s16 level; u8 pad2[0xE]; u8 rgb_pad[3]; u8 prim_code;
    union { u16 h[4]; u32 w[2]; } rect; u8 pad1C[0x10];
} FadeRectSlot;
typedef struct FadeStopChannelElem { u8 pad_0[0x10]; s16 level; u8 pad_end[0x1A]; } FadeStopChannelElem;
typedef struct FadeQueryChannelElem { u8 pad_0[0x10]; s16 level; u8 pad_end[0x1A]; } FadeQueryChannelElem;
typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad8[0x18];
} FadeDrawPrim;
typedef struct {
    u16 level;
    u16 step;
    u8 blend_mode;
    u8 mask_r;
    u8 mask_g;
    u8 mask_b;
    u8 pad8[4];
    FadeDrawPrim prim;
} FadeDrawChannel;
typedef struct {
    u8 pad0[0x10];
    FadeDrawChannel entries[4];
    u8 padC0[8];
    u8 bg_clear_mode;
    u8 letterbox_alpha;
} FadeUpdateCtrl;
typedef struct {
    u8 pad0[0x18208];
    s32 dl_ovl1_cur;
    u8 pad1820C[0x1830];
    s32 sys_flags;
    u8 pad19A40[0x1C];
    s32 status_flags;
} FadeUpdateGameState;
typedef struct {
    u8 pad0[0x208];
    s32 dl_ovl1_cur;
} MainGameStateHi;
typedef struct {
    u8 pad0[7];
    u8 alpha;
    u8 pad8[0x18];
} FadeLetterboxTile;
typedef struct {
    u8 pad0[0x1820C]; s32 pad_cur; u8 pad18210[0x20]; s32 pad_prev;
    u8 pad18234[0x1808]; s32 sys_flags; u8 pad19A40[0x1C]; u8 clear_region[0x1FC4];
    u8 pad1BA20[0x5A6E]; u8 control_mode; u8 pad2148F[0x16F]; s16 prev_room_cut; s16 prev_cut;
    u8 pad21602[0x360]; u8 game_config_flags;
} MainResetStateLayout;
typedef struct { s16 level; u8 pad2[0x2A]; } FadeResetChannel;
typedef struct { u8 pad0[0x10]; FadeResetChannel entries[4]; u8 padC0[0xA]; u8 default_ctrl_mode; } MainResetFadeCtrl;
typedef struct {
    u16 x;
    u16 y;
} Pt16;

extern volatile s32 g_z104_heap_base;
extern u8 g_letterbox_bar_height;
extern s32 k_str_paused;
extern Gfx g_gfx_overlay_dl_buf_a[];
extern Gfx g_gfx_overlay_dl_buf_b[];
extern s32 g_main_arena_free_bytes;
extern s32 g_main_dl_3d_peak_len;
extern s32 g_main_dl_ovl0_peak_len;
extern s32 g_main_dl_ovl1_peak_len;
extern s32 g_pad_rumble_active_flag;
extern s32 g_pad_rumble_stop_req;
extern s32 g_pad_rumble_probe_timer;
extern u32 g_fade_ch0_color;
extern u8 g_pad_skip_update_flag;
extern u8 g_n64_sched_rumble_duty[2];
extern u8 g_gameloop_ctrl;
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern u8 *g_arena_asset_work_buf;
extern s32 g_font_atlas_tex;
extern u8 g_gfx_cur_fb_idx;
extern s32 g_gfx_fb_addr_0;
extern s32 g_n64_sched_gfx_task1_done_cnt;
extern f32 g_main_screen_scale_x;
extern f32 g_main_screen_scale_y;
extern MainVideoModeEntry g_gfx_video_mode_table[];
extern u32 g_gfx_fb_width;
extern u32 g_gfx_fb_height;
extern s32 g_main_queued_video_mode;
extern s32 g_main_bg_zbuf_clear_req;
extern s32 g_main_bg_layout_reset_req;
extern u32 g_os_mem_size;
extern s32 g_main_bg_decode_enable;
extern s32 g_main_bg_zbuf_enable;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_main_cached_bg0_mode;
extern s32 g_main_cached_bg1_mode;
extern s32 g_main_bg_cache_toggle;
extern u8 g_cam_cut_pending_flag;
extern s32 g_main_active_bg_id;
extern s32 g_main_active_video_mode;
extern u32 g_gfx_bg_color_buf_0;
extern u32 g_gfx_bg_color_buf_1;
extern u32 g_gfx_bg_zbuf_scratch_addr;
extern u32 g_gfx_zbuf_addr;
extern u32 g_n64_sched_vi_width;
extern u32 g_n64_sched_vi_height;
extern u16 **k_camutil_room_bg_rom_id_ptrs[];
extern s32 g_main_last_vi_tick;
extern s32 g_main_frame_vi_delta;
extern s32 g_mpeg_last_fb_addr;
extern s32 g_n64_sched_audio_deferred_ticks;
extern s32 g_n64_sched_retrace_count;
extern s32 g_n64_sched_audio_tick_mq;
extern volatile s32 g_fmvplay_display_mode;
extern MainGameStateHi g_game_state_hi;
extern FadeLetterboxTile g_fade_letterbox_tiles[2];

extern void font_reset_sprite_pools(void);
extern void mode_ovl_load_and_spawn(s32, s32);
extern void task_kill(s32);
extern void n64_sched_wait_retrace(s32);
extern void n64_sched_wait_gfx_task1(s32);
extern void bgm_ctrl_reset_channels_and_mode(void);
extern void bgm_ctrl_stop_all_and_unload(void);
extern void esprnd_reset_quad_cursor(void);
extern void rom_voice_update(void);
extern void prim_reset_rdp_cache(void);
extern void msg_printf_large(s32, s32, s32, s32, void *);
extern void msg_update_all(void);
extern void task_sched_tick(void);
extern void pad_ctrl_update_state(void);
extern void n64_sched_set_vi_swap_enable(s32);
extern void n64_sched_wait_fb_swap(void);
extern void sndmgr_set_bgm_paused(s32);
extern void sipak_request_motor_probe(s32);
extern void sipak_request_motor_stop(s32);
extern s32 arena_get_free_bytes(void);
extern void rom_voice_reset(void);
extern void gfx_cam_init(void);
extern void font_init_sprite_pools(void);
extern void task_sched_init(void);
extern void se_bank_apply_master_volume(s32);
extern void bgm_ctrl_clear_bank_slots(void);
extern void esprnd_init_quad_pool(void);
extern s32 task_exit();
extern void boot_intro_logo_sequence(void);
extern void asset_tag_load_table(void);
extern void prim_set_rgb0_tile(void *, s32, s32, s32);
extern void prim_load_rom_tex(void *, void *, s32, s32);
extern void mode_ovl_load_and_chain(s32);
extern void task_sleep(s32);
extern void bgm_ctrl_init_sound_engine(void);
extern void camutil_clear_framebuffers(s32, s32, s32, s32);
extern s32 os_disable_interrupts(void);
extern s32 n64_sched_request_fb_swap();
void camutil_load_room_bg_image(void);
void gfx_set_video_mode(s32);
void gfx_set_active_bg_image(u32);
void jpeg_decode_rom_bg(u32, s32);
void bg_mask_rasterize_zbuf(u32);
extern void gfx_build_main_3d_task(void);
extern void n64_sched_prof_mark(s32, s32, s32);
extern void n64_sched_dispatch_rsp_task(void);
extern s32 camutil_find_zone_list_for_cam(s16);
extern void osSendMesg(void *, s32, s32);
extern void osViBlack(s32);
extern void gfx_build_overlay_2d_task(void);
extern void gfx_build_bg_zbuf_task(void);
extern void gfx_build_bg_color_task(void);
extern void mode_ovl_load_and_call(s32);
extern void sndmgr_flush_sfx_queue(void);
extern void camutil_zero_words(void *, s32);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void re2_memset(void *, s32, s32);
void main_boot_sequence_task(void);
void main_submit_frame_and_swap(void);
void fade_set_bg_clear_mode(s8 arg0, s16 arg1);
void fade_set_channel_rect(s32 arg0, s16 arg1, s32 arg2, u16 *arg3);
u32 fade_is_channel_done(s32 arg0);
void fade_update_and_draw_all(void);
void main_reset_global_game_state(void);

void main_reset_to_title(void) {
    extern MainResetGameState g_game_state;

    g_game_state.reset_flag = 0;
    n64_sched_wait_gfx_task1(0);
    n64_sched_wait_retrace(0);
    fade_set_bg_clear_mode(2, 1);
    task_kill(0);
    task_kill(1);
    bgm_ctrl_stop_all_and_unload();
    bgm_ctrl_reset_channels_and_mode();
    main_reset_global_game_state();
    g_letterbox_bar_height = 0;
    font_reset_sprite_pools();
    esprnd_reset_quad_cursor();
    g_z104_heap_base = 0;
    mode_ovl_load_and_spawn(0, 1);
}

void main_frame_tick(void) {
    extern Gfx *prim_draw_tile(Gfx *, void *);

    extern MainTickGameState g_game_state;
    extern MainTickFadeCtrl g_screen_fade_ctrl;

    MainTickGameState *g = &g_game_state;
    MainTickFadeCtrl *e = &g_screen_fade_ctrl;
    Gfx *p0 = g->gfx0;
    Gfx *p1;
    Gfx *p2;
    s32 n;

    n = g->dl_3d_cur - p0;
    if (g_main_dl_3d_peak_len < n) {
        g_main_dl_3d_peak_len = n;
    }
    p1 = g_gfx_overlay_dl_buf_a;
    n = g->dl_ovl0_cur - p1;
    if (g_main_dl_ovl0_peak_len < n) {
        g_main_dl_ovl0_peak_len = n;
    }
    p2 = g_gfx_overlay_dl_buf_b;
    n = g->dl_ovl1_cur - p2;
    if (g_main_dl_ovl1_peak_len < n) {
        g_main_dl_ovl1_peak_len = n;
    }
    g->dl_3d_cur = p0;
    g->dl_ovl0_cur = p1;
    g->dl_ovl1_cur = p2;

    if (g->sys_flags & 0x1000) {
        main_reset_to_title();
        return;
    }
    if ((g->sys_flags & 0x40000000) && e->vi_hold_flag == 0 && g_gameloop_ctrl == 0 &&
        !(g->sys_flags_b & 0x01000000) && !(g->sys_flags & 0x02202200) &&
        !(g->status_flags & 0x00100010) && e->pause_req != 0) {
        if (e->pause_step < 2) {
            if (e->pause_step == 0) {
                msg_printf_large(135, 107, 0, 0x4000, &k_str_paused);
            }
            e->pause_step++;
            if (e->pause_req != 0) {
                sndmgr_set_bgm_paused(0);
            } else {
                goto update_pad_input;
            }
        } else {
            u16 old = e->pause_pad_cur;
            u16 cur;
            e->pause_pad_trg = old;
            cur = ~((g->pad_hi << 8) | g->pad_lo);
            e->pause_pad_cur = cur;
            e->pause_pad_trg = cur & (old ^ cur);
            if (e->pause_pad_trg & 0x800) {
                sndmgr_set_bgm_paused(1);
                e->pause_req = 0;
            }
            g_n64_sched_rumble_duty[1] = 0;
            g_n64_sched_rumble_duty[0] = 0;
            n64_sched_wait_retrace(0);
            n64_sched_wait_fb_swap();
            return;
        }
    } else {
        e->pause_step = 0;
        if (g_pad_skip_update_flag == 0) {
        update_pad_input:
            pad_ctrl_update_state();
        }
        g_pad_skip_update_flag = 0;
    }

    esprnd_reset_quad_cursor();
    font_reset_sprite_pools();
    g_main_arena_free_bytes = arena_get_free_bytes();
    task_sched_tick();

    if (g_pad_rumble_stop_req != 0) {
        sipak_request_motor_stop(0);
        g_pad_rumble_probe_timer = 0;
        g_pad_rumble_active_flag = 0;
        g_pad_rumble_stop_req = 0;
    } else if (g_pad_rumble_active_flag != 0) {
        if (g_pad_rumble_probe_timer >= 61) {
            sipak_request_motor_probe(0);
            g_pad_rumble_probe_timer = 0;
        }
        g_pad_rumble_active_flag = 0;
    }
    g_pad_rumble_probe_timer++;
    g->status_flags &= ~0x00300000;
    if (g_game_state.sys_flags & 0x10000) {
        if (fade_is_channel_done(0) != 0) {
            fade_set_channel_rect(0, 31, 0x08080800, 0);
            g_fade_ch0_color = 0x08080810;
            n64_sched_set_vi_swap_enable(0);
        }
        prim_reset_rdp_cache();
        g_game_state.dl_ovl1_cur = prim_draw_tile(g_game_state.dl_ovl1_cur, e->ch0_tile_buf);
        e->ch0_level -= 2;
        if (e->ch0_level < 0) {
            g_game_state.sys_flags &= ~0x10000;
            n64_sched_set_vi_swap_enable(1);
        }
        main_submit_frame_and_swap();
    } else {
        msg_update_all();
        main_submit_frame_and_swap();
        rom_voice_update();
    }
}

void main_system_init(void) {
    extern void task_spawn(s32, void (*)(void));
    extern MainInitGameState g_game_state;
    extern MainInitFadeCtrl g_screen_fade_ctrl;

    MainInitFadeCtrl *e = &g_screen_fade_ctrl;
    MainInitGameState *g = &g_game_state;
    u32 tmp_flags;

    gfx_cam_init();
    task_sched_init();
    rom_voice_reset();
    tmp_flags = g->sys_flags | 0x40;
    g->game_config_flags = 0;
    g->sys_flags = tmp_flags;
    main_reset_global_game_state();
    g->fb_toggle = 0;
    g_snd_se_master_vol = 100;
    g_snd_bgm_master_vol = 100;
    g->sound_mode = 0;
    e->default_ctrl_mode = 0;
    e->viewport_xy = 0;
    e->viewport_wh = 0x014000F0;
    se_bank_apply_master_volume(1);
    bgm_ctrl_clear_bank_slots();
    font_init_sprite_pools();
    esprnd_init_quad_pool();
    task_spawn(0, main_boot_sequence_task);
}

void main_exit_current_task(void) {
    task_exit();
}

void main_boot_sequence_task(void) {
    extern void task_spawn(s32, void *);
    extern MainBootGameState g_game_state;
    extern MainBootFadeCtrl g_screen_fade_ctrl;

    MainBootFadeCtrl *p = &g_screen_fade_ctrl;
    s32 i;
    s32 j;

    bgm_ctrl_init_sound_engine();
    gfx_cam_init();
    camutil_clear_framebuffers(0, 0, 0x400, 0x200);
    fade_set_bg_clear_mode(2, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            FadeChannelTiles *e = &p->arr[i];
            p->arr[i].sub[j].x = 0;
            p->arr[i].sub[j].y = 0;
            p->arr[i].sub[j].w = 320;
            p->arr[i].sub[j].h = 240;
            prim_set_rgb0_tile(&e->sub[j], 0, 0, 0);
        }
    }
    asset_tag_load_table();
    task_sleep(1);
    prim_load_rom_tex(g_arena_asset_work_buf + 0xF400, &g_font_atlas_tex, 5331, 0);
    g_screen_fade_ctrl.intro_done_flag = 0;
    task_spawn(1, boot_intro_logo_sequence);
    while (g_screen_fade_ctrl.intro_done_flag == 0) {
        task_sleep(1);
    }
    g_game_state.sys_flags |= 2;
    mode_ovl_load_and_chain(1);
}

void main_run_rsp_stage_locked(s32 arg0, s32 arg1, s32 arg2) {
    extern u8 g_main_rsp_stage_cur;
    extern u8 g_n64_sched_task_states;
    extern void os_enable_interrupts();

    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_s0;

    temp_a0 = os_disable_interrupts();
    g_main_rsp_stage_cur = (u8) arg0;
    temp_s0 = &(&g_n64_sched_task_states)[arg0];
    *temp_s0 = 1;
    os_enable_interrupts(temp_a0);
    ((s32 (*)()) arg1)();
    temp_a0_2 = os_disable_interrupts();
    *temp_s0 = (u8) arg2;
    os_enable_interrupts(temp_a0_2);
}

void main_mark_rsp_stage_idle(void) {
    extern volatile u8 g_main_rsp_stage_cur;

    g_main_rsp_stage_cur = 0xA;
}

void main_set_rsp_stage_state(s32 arg0, u8 arg1) {
    extern s32 os_enable_interrupts();
    extern u8 g_n64_sched_task_states;

    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    (&g_n64_sched_task_states)[arg0] = arg1;
    os_enable_interrupts(temp_a0);
}

void main_present_active_fb(void) {
    extern s32 g_gfx_fb_addr_1;

    s32 var_a0;

    if (g_gfx_cur_fb_idx == 0) {
        var_a0 = g_gfx_fb_addr_1;
    } else {
        var_a0 = g_gfx_fb_addr_0;
    }
    n64_sched_request_fb_swap(var_a0);
}

void main_present_fb_if_ready(void) {
    extern s32 g_n64_sched_frame_submit_cnt;

    extern s32 g_gfx_fb_addr_1;

    s32 var_a0;

    if (g_n64_sched_frame_submit_cnt == g_n64_sched_gfx_task1_done_cnt) {
        if (g_gfx_cur_fb_idx == 0) {
            var_a0 = g_gfx_fb_addr_1;
        } else {
            var_a0 = g_gfx_fb_addr_0;
        }
        n64_sched_request_fb_swap(var_a0);
    }
}

void main_queue_bg_image(s32 arg0) {
    extern s32 g_main_queued_bg_id;

    g_main_queued_bg_id = arg0;
}

void main_set_screen_scale_factors(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    g_main_screen_scale_x = (f32) ((f64) (f32) ((arg0 - arg2) - arg3) / 320.0);
    g_main_screen_scale_y = (f32) ((f64) (f32) ((arg1 - arg4) - arg5) / 240.0);
}

void main_queue_video_mode(s32 arg0) {
    u32 area;

    area = g_gfx_fb_width * g_gfx_fb_height;
    while (area < (u32)((g_gfx_video_mode_table[arg0].width - g_gfx_video_mode_table[arg0].crop_r - g_gfx_video_mode_table[arg0].crop_l) *
                        (g_gfx_video_mode_table[arg0].height - g_gfx_video_mode_table[arg0].crop_b - g_gfx_video_mode_table[arg0].crop_t))) {
        arg0--;
    }
    g_main_queued_video_mode = arg0;
    main_set_screen_scale_factors(g_gfx_video_mode_table[arg0].width, g_gfx_video_mode_table[arg0].height, g_gfx_video_mode_table[arg0].crop_l,
                  g_gfx_video_mode_table[arg0].crop_r, g_gfx_video_mode_table[arg0].crop_t, g_gfx_video_mode_table[arg0].crop_b);
}

void main_request_bg_zbuf_clear(void) {
    g_main_bg_zbuf_clear_req = 1;
}

void main_request_bg_layout_reset(void) {
    g_main_bg_layout_reset_req = 1;
}

typedef enum MainSpecialBgRomId {
    MAIN_BG_ROM_BOTTOM_STRIP_CLEAR = 0x0FDB,
    MAIN_BG_ROM_DUAL_LAYER_A       = 0x1112,
    MAIN_BG_ROM_DUAL_LAYER_B       = 0x14AA
} MainSpecialBgRomId;

void main_process_bg_and_mode_queue(void) {
    extern u32 g_gfx_bg_redraw_flag;
    extern MainBgQueueFadeCtrl g_screen_fade_ctrl;
    extern void n64_sched_wait_gfx_task2(u32);
    extern void n64_sched_wait_gfx_task3(u32);

    extern MainBgQueueGameState g_game_state;
    extern u32 g_main_queued_bg_id;
    extern u32 g_gfx_fb_addr_1;

    if (g_screen_fade_ctrl.bg_clear_mode == 0 || g_screen_fade_ctrl.bg_clear_mode == 3) {
        u16 val = k_camutil_room_bg_rom_id_ptrs[g_game_state.stage][g_game_state.room][g_game_state.cut];
        if (val == 0x1112 || val == 0x14AA) {
            g_screen_fade_ctrl.bg_clear_mode = 3;
        } else {
            g_screen_fade_ctrl.bg_clear_mode = 0;
        }
        if (g_cam_cut_pending_flag != 0) {
            u8 saved[2];
            n64_sched_wait_gfx_task2(0);
            n64_sched_wait_gfx_task3(0);
            saved[0] = g_n64_sched_rumble_duty[0];
            saved[1] = g_n64_sched_rumble_duty[1];
            g_n64_sched_rumble_duty[1] = 0;
            g_n64_sched_rumble_duty[0] = 0;
            camutil_load_room_bg_image();
            g_n64_sched_rumble_duty[0] = saved[0];
            g_n64_sched_rumble_duty[1] = saved[1];
        }
    }

    if (g_main_queued_video_mode != -1) {
        gfx_set_video_mode(g_main_queued_video_mode);
        g_main_active_video_mode = g_main_queued_video_mode;
        g_main_queued_video_mode = -1;
    }

    if (g_main_queued_bg_id != 0) {
        if (g_main_queued_bg_id == g_main_cached_bg0_id && g_main_active_video_mode == g_main_cached_bg0_mode) {
            gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            g_main_active_bg_id = g_main_queued_bg_id;
            g_main_queued_bg_id = 0;
        }
        if (g_main_queued_bg_id == g_main_cached_bg1_id && g_main_active_video_mode == g_main_cached_bg1_mode) {
            gfx_set_active_bg_image(g_gfx_bg_color_buf_1);
            g_main_active_bg_id = g_main_queued_bg_id;
            g_main_queued_bg_id = 0;
        }
    }

    if ((g_main_queued_bg_id != 0 && g_main_bg_decode_enable != 0) || g_main_bg_layout_reset_req != 0) {
        n64_sched_wait_gfx_task3(0);
        if (g_main_bg_layout_reset_req != 0) {
            u32 sz = g_gfx_fb_width * g_gfx_fb_height * 2;
            g_main_bg_layout_reset_req = 0;
            g_gfx_bg_zbuf_scratch_addr = g_gfx_bg_color_buf_0 - sz;
            g_gfx_zbuf_addr = g_gfx_fb_addr_1 + sz;
        }
    }

    if (g_main_queued_bg_id != 0 && g_main_bg_decode_enable != 0) {
        switch (g_main_queued_bg_id) {
        case MAIN_BG_ROM_BOTTOM_STRIP_CLEAR:
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, 0xFDB);
            g_main_cached_bg0_id = g_main_queued_bg_id;
            g_main_cached_bg0_mode = g_main_active_video_mode;
            gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            if (g_os_mem_size <= 0x7FFFFF) {
                u64 *p = (u64 *)(g_gfx_bg_color_buf_0 + g_n64_sched_vi_width * (g_n64_sched_vi_height - 50) * 2);
                u32 cnt = (g_n64_sched_vi_width * 50 * 2) >> 3;
                while (cnt-- != 0) {
                    *p++ = 0x0000000000010001ULL;
                }
            }
            break;

        case MAIN_BG_ROM_DUAL_LAYER_A:
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0 - g_n64_sched_vi_width * g_n64_sched_vi_height * 2, 0x1113);
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, g_main_queued_bg_id);
            g_main_bg_zbuf_clear_req = 0;
            g_main_cached_bg1_id = -1;
            g_main_cached_bg0_id = -1;
            {
                u32 sz = g_gfx_fb_width * g_gfx_fb_height * 2;
                g_gfx_bg_zbuf_scratch_addr = g_gfx_bg_color_buf_0 - sz;
                g_gfx_zbuf_addr = g_gfx_fb_addr_1 + sz;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            }
            break;

        case MAIN_BG_ROM_DUAL_LAYER_B:
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0 - g_n64_sched_vi_width * g_n64_sched_vi_height * 2, 0x14AB);
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, g_main_queued_bg_id);
            g_main_bg_zbuf_clear_req = 0;
            {
                u32 sz = g_gfx_fb_width * g_gfx_fb_height * 2;
                g_gfx_bg_zbuf_scratch_addr = g_gfx_bg_color_buf_0 - sz;
                g_gfx_zbuf_addr = g_gfx_fb_addr_1 + sz;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            }
            break;

        default:
            g_gfx_bg_zbuf_scratch_addr = g_gfx_fb_addr_1 + g_gfx_fb_width * g_gfx_fb_height * 2;
            g_gfx_zbuf_addr = g_gfx_bg_color_buf_0 - g_gfx_fb_width * g_gfx_fb_height * 2;
            if (g_main_bg_cache_toggle == 0) {
                jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, g_main_queued_bg_id);
                g_main_cached_bg0_id = g_main_queued_bg_id;
                g_main_cached_bg0_mode = g_main_active_video_mode;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            } else {
                jpeg_decode_rom_bg(g_gfx_bg_color_buf_1, g_main_queued_bg_id);
                g_main_cached_bg1_id = g_main_queued_bg_id;
                g_main_cached_bg1_mode = g_main_active_video_mode;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_1);
            }
            if (g_gfx_bg_color_buf_1 != 0) {
                g_main_bg_cache_toggle ^= 1;
            }
            break;
        }
        g_gfx_bg_redraw_flag = 1;
        g_main_active_bg_id = g_main_queued_bg_id;
        g_main_queued_bg_id = 0;
    }

    if (g_main_bg_zbuf_clear_req != 0 && g_main_bg_zbuf_enable != 0) {
        u32 cnt;
        u64 *p;
        n64_sched_wait_gfx_task2(0);
        cnt = (g_gfx_fb_width * g_gfx_fb_height * 2) >> 3;
        p = (u64 *)g_gfx_bg_zbuf_scratch_addr;
        while (cnt-- != 0) {
            *p++ = 0xFFFDFFFDFFFDFFFDULL;
        }
        bg_mask_rasterize_zbuf(1);
        g_main_bg_zbuf_clear_req = 0;
    }
}

void main_kick_primary_rsp_task(void) {
    extern volatile u8 g_main_rsp_stage_cur;

    extern void os_enable_interrupts(s32);
    extern u8 g_n64_sched_task_states[];

    s32 temp_s3;

    main_process_bg_and_mode_queue();
    gfx_build_main_3d_task();
    temp_s3 = os_disable_interrupts();
    g_n64_sched_task_states[0] = 4;
    n64_sched_prof_mark(0, 0, 2);
    g_main_rsp_stage_cur = 1;
    n64_sched_prof_mark(1, 0, 1);
    g_n64_sched_task_states[g_main_rsp_stage_cur] = 1;
    os_enable_interrupts(temp_s3);
    n64_sched_dispatch_rsp_task();
}

void main_set_room_camera_cut(s32 arg0) {
    extern MainCamCutGameState g_game_state;

    g_game_state.prev_cut = g_game_state.cut;
    if (g_game_state.cut != arg0) {
        g_game_state.cut = arg0;
        g_cam_cut_pending_flag = 1;
        g_game_state.status_flags |= 0x100000;
    }
    g_game_state.zone_list_ptr = camutil_find_zone_list_for_cam(g_game_state.cut);
}

void main_submit_frame_and_swap(void) {
    extern s32 g_gfx_bg_redraw_flag;
    extern s32 g_gfx_fb_addr_1;
    extern volatile u8 g_main_rsp_stage_cur;
    extern volatile s32 g_n64_sched_frame_submit_cnt;
    extern u8 g_n64_sched_task_states[2];
    extern void os_enable_interrupts(s32);
    extern void n64_sched_wait_gfx_task2(s32);
    extern void n64_sched_wait_gfx_task3(s32);

    extern MainSubmitGameState g_game_state;
    extern MainSubmitFadeCtrl g_screen_fade_ctrl;

    MainSubmitFadeCtrl *p1 = &g_screen_fade_ctrl;
    MainSubmitGameState *g = &g_game_state;
    s32 mask;

    if (g_n64_sched_task_states[0] == 1) {
        main_kick_primary_rsp_task();
    }
    { s32 z = 0; if (z) { gfx_build_overlay_2d_task(); } else { mask = 0; } }
    if (!(g->sys_flags & 0x10000)) {
        fade_update_and_draw_all();
    }
    n64_sched_prof_mark(1, 0, 2);
    gfx_build_overlay_2d_task();
    if (!(g->sys_flags & 0x200)) {
        p1->vi_hold_flag = 0;
    }
    main_mark_rsp_stage_idle();
    if (g_n64_sched_frame_submit_cnt != 0) {
        n64_sched_wait_gfx_task2(0);
        n64_sched_wait_gfx_task3(0);
    }
    mask = os_disable_interrupts();
    g_n64_sched_frame_submit_cnt++;
    os_enable_interrupts(mask);
    main_set_rsp_stage_state(1, 4);
    n64_sched_dispatch_rsp_task();
    n64_sched_prof_mark(2, 0, 1);
    main_run_rsp_stage_locked(2, gfx_build_bg_zbuf_task, 4);
    n64_sched_prof_mark(2, 0, 2);
    n64_sched_dispatch_rsp_task();
    n64_sched_prof_mark(3, 0, 1);
    main_run_rsp_stage_locked(3, gfx_build_bg_color_task, 3);
    n64_sched_prof_mark(3, 0, 2);
    main_mark_rsp_stage_idle();
    n64_sched_wait_gfx_task1(0);
    if (g_n64_sched_audio_deferred_ticks != 0) {
        osSendMesg(&g_n64_sched_audio_tick_mq, 0, 0);
        g_n64_sched_audio_deferred_ticks--;
    }
    n64_sched_wait_retrace(p1->retrace_interval);
    n64_sched_wait_fb_swap();
    if (g_fmvplay_display_mode == 1) {
        g_fmvplay_display_mode = 2;
    }
    mask = os_disable_interrupts();
    if (g_n64_sched_frame_submit_cnt == 2) {
        osViBlack(0);
    }
    g_gfx_cur_fb_idx = (g_gfx_cur_fb_idx == 0);
    os_enable_interrupts(mask);
    if (g_fmvplay_display_mode == 2) {
        mode_ovl_load_and_call(0);
        main_request_bg_zbuf_clear();
        g_gfx_bg_redraw_flag = 1;
        g_fmvplay_display_mode = 0;
        g_gfx_cur_fb_idx = (g_mpeg_last_fb_addr == g_gfx_fb_addr_1);
    }
    main_set_rsp_stage_state(3, 4);
    n64_sched_dispatch_rsp_task();
    sndmgr_flush_sfx_queue();
    main_set_rsp_stage_state(5, 8);
    main_set_rsp_stage_state(6, 8);
    g_main_frame_vi_delta = g_n64_sched_retrace_count - g_main_last_vi_tick;
    g_main_last_vi_tick = g_n64_sched_retrace_count;
    mask = os_disable_interrupts();
    g_main_rsp_stage_cur = 0;
    n64_sched_prof_mark(0, 0, 1);
    g_n64_sched_task_states[g_main_rsp_stage_cur] = 1;
    g_n64_sched_task_states[1] = 1;
    os_enable_interrupts(mask);
    g->fb_toggle ^= 1;
}

typedef struct {
    u8 pad00[0xC8];
    s8 bg_clear_mode;
    u8 padC9[0x0D];
    s16 bg_clear_param;
} ScreenFadeBgCtrl;

void fade_set_bg_clear_mode(s8 arg0, s16 arg1) {
    extern ScreenFadeBgCtrl g_screen_fade_ctrl;

    ScreenFadeBgCtrl *ctrl = &g_screen_fade_ctrl;
    ctrl->bg_clear_param = arg1;
    ctrl->bg_clear_mode = arg0;
}

void fade_start_channel(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern FadeStartGameState g_game_state;
    extern FadeChannelWork g_fade_channels[];

    FadeChannelWork *slot;
    u16 speed;

    speed = arg1; if (g_game_state.sys_flags & 0x02000000) speed = arg1 * 2;
    slot = &g_fade_channels[arg0 & 0xFF];
    slot->blend_mode = (u32)arg0 >> 8;
    slot->step = speed;
    slot->priority = arg3;
    if (arg2 & 4) {
        slot->mask_r = 0xFF;
    } else {
        slot->mask_r = 0;
    }
    if (arg2 & 2) {
        slot->mask_g = 0xFF;
    } else {
        slot->mask_g = 0;
    }
    if (arg2 & 1) {
        slot->mask_b = 0xFF;
    } else {
        slot->mask_b = 0;
    }
    if ((s16)speed < 0) {
        slot->level = speed + 0x8000;
    } else {
        slot->level = 0;
    }
}

void fade_set_channel_rect(s32 arg0, s16 arg1, s32 arg2, u16 *arg3) {
    extern FadeRectGameState g_game_state;
    extern FadeRectSlot g_fade_channels[];

    FadeRectSlot *p;
    s32 val;
    u32 idx;
    p = &g_fade_channels[arg0];
    val = ((unsigned int)(arg2 | (p->prim_code << 24)) | (((unsigned int)(arg2 | (p->prim_code << 24)) << 1) & 1U));
    p->level = arg1;
    idx = g_game_state.fb_toggle;
    do { *(s32 *)((u8 *)p + 0x10 + idx * 0x10) = val; } while (0);
    if (arg3 != NULL) {
        p->rect.h[0] = arg3[0];
        p->rect.h[1] = arg3[1];
        p->rect.h[2] = arg3[2];
        p->rect.h[3] = arg3[3];
        return;
    }
    p->rect.w[0] = 0;
    p->rect.w[1] = 0x014000F0;
}

void fade_stop_channel(s32 arg0) {
    extern s32 g_screen_fade_ctrl;

    ((FadeStopChannelElem *)&g_screen_fade_ctrl)[arg0].level = -1;
}

u32 fade_is_channel_done(s32 arg0) {
    extern s32 g_screen_fade_ctrl;

    return (u32) ((FadeQueryChannelElem *)&g_screen_fade_ctrl)[arg0].level >> 0x1F;
}

void fade_update_and_draw_all(void) {
    extern s32 prim_draw_tile(s32, void *);

    extern FadeUpdateGameState g_game_state;
    extern FadeUpdateCtrl g_screen_fade_ctrl;

    FadeDrawChannel *p = g_screen_fade_ctrl.entries;
    s32 i;
    s32 v;

    prim_reset_rdp_cache();
    i = 4;
    do {
        if ((s16)p->level >= 0) {
            v = (s16)p->level >> 7;
            if (p->blend_mode == 1) {
                p->prim.r = p->mask_r & v;
                p->prim.g = p->mask_g & v;
                p->prim.b = p->mask_b & v;
            } else {
                p->prim.b = 0;
                p->prim.g = 0;
                p->prim.r = 0;
            }
            p->prim.a = p->level >> 7;
            p->level += p->step;
            if (p->prim.a != 0 && g_screen_fade_ctrl.bg_clear_mode != 5) {
                g_game_state_hi.dl_ovl1_cur = prim_draw_tile(g_game_state_hi.dl_ovl1_cur, &p->prim);
            }
        }
        { s32 da = i, db = (s32)p; da ^= db; db ^= da; da ^= db; db ^= da; }
        p++;
    } while (--i > 0);
    if (g_game_state.status_flags & 0x10) {
        if (g_screen_fade_ctrl.letterbox_alpha < 0xF0) {
            g_screen_fade_ctrl.letterbox_alpha += 0x10;
        }
    } else {
        if (g_screen_fade_ctrl.letterbox_alpha >= 0x10) {
            g_screen_fade_ctrl.letterbox_alpha -= 0x10;
        }
    }
    g_fade_letterbox_tiles[1].alpha = g_screen_fade_ctrl.letterbox_alpha;
    g_fade_letterbox_tiles[0].alpha = g_screen_fade_ctrl.letterbox_alpha;
    if (!(g_game_state.sys_flags & 0x4000) && g_screen_fade_ctrl.letterbox_alpha != 0) {
        g_game_state.dl_ovl1_cur = prim_draw_tile(g_game_state.dl_ovl1_cur, &g_fade_letterbox_tiles[0]);
        g_game_state.dl_ovl1_cur = prim_draw_tile(g_game_state.dl_ovl1_cur, &g_fade_letterbox_tiles[1]);
    }
}

void main_reset_global_game_state(void) {
    extern MainResetStateLayout g_game_state;
    extern MainResetFadeCtrl g_screen_fade_ctrl;

    MainResetFadeCtrl *e = &g_screen_fade_ctrl;
    MainResetStateLayout *g = &g_game_state;
    u8 saved = g->game_config_flags;
    s16 *p;
    camutil_zero_words(g->clear_region, 0x1FC4);
    p = &e->entries[0].level;
    *p = -1;
    *(s16 *)((u8 *)p + 0x2C) = -1;
    *(s16 *)((u8 *)p + 0x58) = -1;
    *(s16 *)((u8 *)p + 0x84) = -1;
    g->prev_cut = -1;
    g->prev_room_cut = -1;
    g->pad_cur = 0xFFFF0000;
    g->pad_prev = 0xFFFF0000;
    g->game_config_flags = saved;
    g->sys_flags &= 0xD9;
    g->control_mode = e->default_ctrl_mode;
}

void main_frame_hook_noop(void) {

}

void main_rotate_sprite_quad_2d(s16 *arg0, Pt16 *arg1, f32 arg2) {
    f32 pt[2];
    s32 i;
    s16 *out;

    re2_memset(pt, 0, sizeof(pt));
    out = arg0 + 2;
    i = 0;
    while (1) {
        u16 sx;
        u16 sy;
        f32 y;
        f32 x;
        f32 c;
        if (i >= 4) {
            break;
        }
        sx = arg1->x;
        sy = arg1->y;
        pt[0] = (f32)(sx - 160);
        pt[1] = (f32)(sy - 120);
        c = __cosf(arg2);
        y = pt[0];
        y *= c;
        x = y - pt[1] * __sinf(arg2);
        c = __sinf(arg2);
        y = pt[0];
        y *= c;
        y = y + pt[1] * __cosf(arg2);
        if (x > 0.0f) {
            x += 0.5f;
        }
        if (y > 0.0f) {
            y += 0.5f;
        }
        out[0] = (s32)x + 160;
        out[1] = (s32)y + 120;
        out += 4;
        arg1++;
        i++;
    }
}
