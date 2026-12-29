/* Merged Pure-C TU: ovl01/game/ovl01_mod_003 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x1825C];
    s16 f1825c;
} S260d0;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x10];
    Gfx gfx0[1];
    u8 pad18[0x181E8];
    Gfx *f18200;
    Gfx *f18204;
    Gfx *f18208;
    u8 pad1820C[2];
    u8 f1820E;
    u8 f1820F;
    u8 pad18210[0x182C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} S_c76b0;
typedef struct {
    u8 pad0[0xF];
    u8 fF;
    s16 f10;
    u8 pad12[0xA];
    u8 f1C[0xB0];
    u8 fCC;
    u8 padCD;
    u8 fCE;
    u8 padCF;
    u16 fD0;
    u16 fD2;
} S_e9174;
typedef struct {
    u8 pad0[0x18538];
    s8 f18538;
    s8 f18539;
    u8 pad1[0x1502];
    u32 f19A3C;
    u8 pad2[0x7F22];
    s8 f21962;
} S_800c76b0;
typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    s32 fC4;
    u8 padC8[2];
    s8 fCA;
} S_800e9174;
typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} S_tile;
typedef struct {
    u8 pad0[0xC];
    S_tile sub[2];
} S_entry;
typedef struct {
    u8 pad0[0x10];
    S_entry arr[4];
    u8 padC0[0xD];
    u8 fCD;
} S_800e9174_u4;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
} S_800c76b0_u4;
typedef struct Entry28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Entry28;
typedef struct {
    u8 pad00[0x215F8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    u8 pad00[0xC8];
    u8 fC8;
} GlobalE9174;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
    u8 pad1[0x19A5C - 0x18294];
    s32 f19a5c;
    u8 pad2[0x215FC - 0x19A60];
    s16 f215fc;
    u8 pad3[2];
    s16 f21600;
} S27148G;
typedef struct {
    u8 pad0[0x18538];
    u8 f18538;
    u8 pad18539[0x19A3C - 0x18539];
    u32 f19A3C;
} GlobalC76B0_u2;
typedef struct {
    u8 pad0[0xE];
    u8 f0E;
    u8 f0F;
} S_e9174_u2;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} S_800c76b0_u2;
typedef struct {
    s16 f0;
    s16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[0x23];
} FadeSlot;
typedef struct { u8 pad0[0x18538]; u8 f18538; } S_800c76b0_u3;
typedef struct {
    s16 f0; u8 pad2[0xE]; u8 f10[3]; u8 f13;
    union { u16 h[4]; u32 w[2]; } f14; u8 pad1C[0x10];
} Slot275c0;
typedef struct M2cAutoElem_func_80027650_D_800e9174 { u8 pad_0[0x10]; s16 f_0x10; u8 pad_end[0x1A]; } M2cAutoElem_func_80027650_D_800e9174;
typedef struct M2cAutoElem_func_8002767c_D_800e9174 { u8 pad_0[0x10]; s16 f_0x10; u8 pad_end[0x1A]; } M2cAutoElem_func_8002767c_D_800e9174;
typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad8[0x18];
} Prim276a8;
typedef struct {
    u16 f0;
    u16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[4];
    Prim276a8 prim;
} Entry276a8;
typedef struct {
    u8 pad0[0x10];
    Entry276a8 entries[4];
    u8 padC0[8];
    u8 fC8;
    u8 fC9;
} S_e9174_u6;
typedef struct {
    u8 pad0[0x18208];
    s32 f18208;
    u8 pad1820C[0x1830];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
} S_c76b0_u2;
typedef struct {
    u8 pad0[0x208];
    s32 f208;
} S_df6b0;
typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x18];
} S_e909c;
typedef struct {
    u8 pad0[0x1820C]; s32 f1820C; u8 pad18210[0x20]; s32 f18230;
    u8 pad18234[0x1808]; s32 f19A3C; u8 pad19A40[0x1C]; u8 f19A5C[0x1FC4];
    u8 pad1BA20[0x5A6E]; u8 f2148E; u8 pad2148F[0x16F]; s16 f215FE; s16 f21600;
    u8 pad21602[0x360]; u8 f21962;
} S_800c76b0_u7;
typedef struct { s16 f0; u8 pad2[0x2A]; } Entry2C;
typedef struct { u8 pad0[0x10]; Entry2C entries[4]; u8 padC0[0xA]; u8 fCA; } S_800e9174_u2;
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
extern Entry28 g_gfx_video_mode_table[];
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
extern S_df6b0 g_game_state_hi;
extern S_e909c g_fade_letterbox_tiles[2];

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
    extern S260d0 g_game_state;

    g_game_state.f1825c = 0;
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

    extern S_c76b0 g_game_state;
    extern S_e9174 g_screen_fade_ctrl;

    S_c76b0 *g = &g_game_state;
    S_e9174 *e = &g_screen_fade_ctrl;
    Gfx *p0 = g->gfx0;
    Gfx *p1;
    Gfx *p2;
    s32 n;

    n = g->f18200 - p0;
    if (g_main_dl_3d_peak_len < n) {
        g_main_dl_3d_peak_len = n;
    }
    p1 = g_gfx_overlay_dl_buf_a;
    n = g->f18204 - p1;
    if (g_main_dl_ovl0_peak_len < n) {
        g_main_dl_ovl0_peak_len = n;
    }
    p2 = g_gfx_overlay_dl_buf_b;
    n = g->f18208 - p2;
    if (g_main_dl_ovl1_peak_len < n) {
        g_main_dl_ovl1_peak_len = n;
    }
    g->f18200 = p0;
    g->f18204 = p1;
    g->f18208 = p2;

    if (g->f19A3C & 0x1000) {
        main_reset_to_title();
        return;
    }
    if ((g->f19A3C & 0x40000000) && e->fF == 0 && g_gameloop_ctrl == 0 &&
        !(g->f19A60 & 0x01000000) && !(g->f19A3C & 0x02202200) &&
        !(g->f19A5C & 0x00100010) && e->fCE != 0) {
        if (e->fCC < 2) {
            if (e->fCC == 0) {
                msg_printf_large(135, 107, 0, 0x4000, &k_str_paused);
            }
            e->fCC++;
            if (e->fCE != 0) {
                sndmgr_set_bgm_paused(0);
            } else {
                goto do_5280c;
            }
        } else {
            u16 old = e->fD0;
            u16 cur;
            e->fD2 = old;
            cur = ~((g->f1820E << 8) | g->f1820F);
            e->fD0 = cur;
            e->fD2 = cur & (old ^ cur);
            if (e->fD2 & 0x800) {
                sndmgr_set_bgm_paused(1);
                e->fCE = 0;
            }
            g_n64_sched_rumble_duty[1] = 0;
            g_n64_sched_rumble_duty[0] = 0;
            n64_sched_wait_retrace(0);
            n64_sched_wait_fb_swap();
            return;
        }
    } else {
        e->fCC = 0;
        if (g_pad_skip_update_flag == 0) {
        do_5280c:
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
    g->f19A5C &= ~0x00300000;
    if (g_game_state.f19A3C & 0x10000) {
        if (fade_is_channel_done(0) != 0) {
            fade_set_channel_rect(0, 31, 0x08080800, 0);
            g_fade_ch0_color = 0x08080810;
            n64_sched_set_vi_swap_enable(0);
        }
        prim_reset_rdp_cache();
        g_game_state.f18208 = prim_draw_tile(g_game_state.f18208, e->f1C);
        e->f10 -= 2;
        if (e->f10 < 0) {
            g_game_state.f19A3C &= ~0x10000;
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
    extern S_800c76b0 g_game_state;
    extern S_800e9174 g_screen_fade_ctrl;

    S_800e9174 *e = &g_screen_fade_ctrl;
    S_800c76b0 *g = &g_game_state;
    u32 tmp_flags;

    gfx_cam_init();
    task_sched_init();
    rom_voice_reset();
    tmp_flags = g->f19A3C | 0x40;
    g->f21962 = 0;
    g->f19A3C = tmp_flags;
    main_reset_global_game_state();
    g->f18538 = 0;
    g_snd_se_master_vol = 100;
    g_snd_bgm_master_vol = 100;
    g->f18539 = 0;
    e->fCA = 0;
    e->fC0 = 0;
    e->fC4 = 0x014000F0;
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
    extern S_800c76b0_u4 g_game_state;
    extern S_800e9174_u4 g_screen_fade_ctrl;

    S_800e9174_u4 *p = &g_screen_fade_ctrl;
    s32 i;
    s32 j;

    bgm_ctrl_init_sound_engine();
    gfx_cam_init();
    camutil_clear_framebuffers(0, 0, 0x400, 0x200);
    fade_set_bg_clear_mode(2, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            S_entry *e = &p->arr[i];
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
    g_screen_fade_ctrl.fCD = 0;
    task_spawn(1, boot_intro_logo_sequence);
    while (g_screen_fade_ctrl.fCD == 0) {
        task_sleep(1);
    }
    g_game_state.f_19a3c |= 2;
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
    while (area < (u32)((g_gfx_video_mode_table[arg0].f0 - g_gfx_video_mode_table[arg0].fC - g_gfx_video_mode_table[arg0].f8) *
                        (g_gfx_video_mode_table[arg0].f4 - g_gfx_video_mode_table[arg0].f14 - g_gfx_video_mode_table[arg0].f10))) {
        arg0--;
    }
    g_main_queued_video_mode = arg0;
    main_set_screen_scale_factors(g_gfx_video_mode_table[arg0].f0, g_gfx_video_mode_table[arg0].f4, g_gfx_video_mode_table[arg0].f8,
                  g_gfx_video_mode_table[arg0].fC, g_gfx_video_mode_table[arg0].f10, g_gfx_video_mode_table[arg0].f14);
}

void main_request_bg_zbuf_clear(void) {
    g_main_bg_zbuf_clear_req = 1;
}

void main_request_bg_layout_reset(void) {
    g_main_bg_layout_reset_req = 1;
}

void main_process_bg_and_mode_queue(void) {
    extern u32 g_gfx_bg_redraw_flag;
    extern GlobalE9174 g_screen_fade_ctrl;
    extern void n64_sched_wait_gfx_task2(u32);
    extern void n64_sched_wait_gfx_task3(u32);

    extern GlobalC76B0 g_game_state;
    extern u32 g_main_queued_bg_id;
    extern u32 g_gfx_fb_addr_1;

    if (g_screen_fade_ctrl.fC8 == 0 || g_screen_fade_ctrl.fC8 == 3) {
        u16 val = k_camutil_room_bg_rom_id_ptrs[g_game_state.f215F8][g_game_state.f215FA][g_game_state.f215FC];
        if (val == 0x1112 || val == 0x14AA) {
            g_screen_fade_ctrl.fC8 = 3;
        } else {
            g_screen_fade_ctrl.fC8 = 0;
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
        case 0xFDB:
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

        case 0x1112:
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

        case 0x14AA:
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
    extern S27148G g_game_state;

    g_game_state.f21600 = g_game_state.f215fc;
    if (g_game_state.f215fc != arg0) {
        g_game_state.f215fc = arg0;
        g_cam_cut_pending_flag = 1;
        g_game_state.f19a5c |= 0x100000;
    }
    g_game_state.f18290 = camutil_find_zone_list_for_cam(g_game_state.f215fc);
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

    extern GlobalC76B0_u2 g_game_state;
    extern S_e9174_u2 g_screen_fade_ctrl;

    S_e9174_u2 *p1 = &g_screen_fade_ctrl;
    GlobalC76B0_u2 *g = &g_game_state;
    s32 mask;

    if (g_n64_sched_task_states[0] == 1) {
        main_kick_primary_rsp_task();
    }
    { s32 z = 0; if (z) { gfx_build_overlay_2d_task(); } else { mask = 0; } }
    if (!(g->f19A3C & 0x10000)) {
        fade_update_and_draw_all();
    }
    n64_sched_prof_mark(1, 0, 2);
    gfx_build_overlay_2d_task();
    if (!(g->f19A3C & 0x200)) {
        p1->f0F = 0;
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
    n64_sched_wait_retrace(p1->f0E);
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
    g->f18538 ^= 1;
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
    extern S_800c76b0_u2 g_game_state;
    extern FadeSlot g_fade_channels[];

    FadeSlot *slot;
    u16 speed;

    speed = arg1; if (g_game_state.f19A3C & 0x02000000) speed = arg1 * 2;
    slot = &g_fade_channels[arg0 & 0xFF];
    slot->f4 = (u32)arg0 >> 8;
    slot->f2 = speed;
    slot->f8 = arg3;
    if (arg2 & 4) {
        slot->f5 = 0xFF;
    } else {
        slot->f5 = 0;
    }
    if (arg2 & 2) {
        slot->f6 = 0xFF;
    } else {
        slot->f6 = 0;
    }
    if (arg2 & 1) {
        slot->f7 = 0xFF;
    } else {
        slot->f7 = 0;
    }
    if ((s16)speed < 0) {
        slot->f0 = speed + 0x8000;
    } else {
        slot->f0 = 0;
    }
}

void fade_set_channel_rect(s32 arg0, s16 arg1, s32 arg2, u16 *arg3) {
    extern S_800c76b0_u3 g_game_state;
    extern Slot275c0 g_fade_channels[];

    Slot275c0 *p;
    s32 val;
    u32 idx;
    p = &g_fade_channels[arg0];
    val = ((unsigned int)(arg2 | (p->f13 << 24)) | (((unsigned int)(arg2 | (p->f13 << 24)) << 1) & 1U));
    p->f0 = arg1;
    idx = g_game_state.f18538;
    do { *(s32 *)((u8 *)p + 0x10 + idx * 0x10) = val; } while (0);
    if (arg3 != NULL) {
        p->f14.h[0] = arg3[0];
        p->f14.h[1] = arg3[1];
        p->f14.h[2] = arg3[2];
        p->f14.h[3] = arg3[3];
        return;
    }
    p->f14.w[0] = 0;
    p->f14.w[1] = 0x014000F0;
}

void fade_stop_channel(s32 arg0) {
    extern s32 g_screen_fade_ctrl;

    ((M2cAutoElem_func_80027650_D_800e9174 *)&g_screen_fade_ctrl)[arg0].f_0x10 = -1;
}

u32 fade_is_channel_done(s32 arg0) {
    extern s32 g_screen_fade_ctrl;

    return (u32) ((M2cAutoElem_func_8002767c_D_800e9174 *)&g_screen_fade_ctrl)[arg0].f_0x10 >> 0x1F;
}

void fade_update_and_draw_all(void) {
    extern s32 prim_draw_tile(s32, void *);

    extern S_c76b0_u2 g_game_state;
    extern S_e9174_u6 g_screen_fade_ctrl;

    Entry276a8 *p = g_screen_fade_ctrl.entries;
    s32 i;
    s32 v;

    prim_reset_rdp_cache();
    i = 4;
    do {
        if ((s16)p->f0 >= 0) {
            v = (s16)p->f0 >> 7;
            if (p->f4 == 1) {
                p->prim.r = p->f5 & v;
                p->prim.g = p->f6 & v;
                p->prim.b = p->f7 & v;
            } else {
                p->prim.b = 0;
                p->prim.g = 0;
                p->prim.r = 0;
            }
            p->prim.a = p->f0 >> 7;
            p->f0 += p->f2;
            if (p->prim.a != 0 && g_screen_fade_ctrl.fC8 != 5) {
                g_game_state_hi.f208 = prim_draw_tile(g_game_state_hi.f208, &p->prim);
            }
        }
        { s32 da = i, db = (s32)p; da ^= db; db ^= da; da ^= db; db ^= da; }
        p++;
    } while (--i > 0);
    if (g_game_state.f19A5C & 0x10) {
        if (g_screen_fade_ctrl.fC9 < 0xF0) {
            g_screen_fade_ctrl.fC9 += 0x10;
        }
    } else {
        if (g_screen_fade_ctrl.fC9 >= 0x10) {
            g_screen_fade_ctrl.fC9 -= 0x10;
        }
    }
    g_fade_letterbox_tiles[1].f7 = g_screen_fade_ctrl.fC9;
    g_fade_letterbox_tiles[0].f7 = g_screen_fade_ctrl.fC9;
    if (!(g_game_state.f19A3C & 0x4000) && g_screen_fade_ctrl.fC9 != 0) {
        g_game_state.f18208 = prim_draw_tile(g_game_state.f18208, &g_fade_letterbox_tiles[0]);
        g_game_state.f18208 = prim_draw_tile(g_game_state.f18208, &g_fade_letterbox_tiles[1]);
    }
}

void main_reset_global_game_state(void) {
    extern S_800c76b0_u7 g_game_state;
    extern S_800e9174_u2 g_screen_fade_ctrl;

    S_800e9174_u2 *e = &g_screen_fade_ctrl;
    S_800c76b0_u7 *g = &g_game_state;
    u8 saved = g->f21962;
    s16 *p;
    camutil_zero_words(g->f19A5C, 0x1FC4);
    p = &e->entries[0].f0;
    *p = -1;
    *(s16 *)((u8 *)p + 0x2C) = -1;
    *(s16 *)((u8 *)p + 0x58) = -1;
    *(s16 *)((u8 *)p + 0x84) = -1;
    g->f21600 = -1;
    g->f215FE = -1;
    g->f1820C = 0xFFFF0000;
    g->f18230 = 0xFFFF0000;
    g->f21962 = saved;
    g->f19A3C &= 0xD9;
    g->f2148E = e->fCA;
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
