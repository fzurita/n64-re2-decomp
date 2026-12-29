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

extern volatile s32 D_80012820;
extern u8 D_800e923d;
extern s32 D_800b6a90;
extern Gfx D_800d0fe0[];
extern Gfx D_800de460[];
extern s32 D_800e90e4;
extern s32 D_800e90e8;
extern s32 D_800e90ec;
extern s32 D_800e90f0;
extern s32 D_800e90f4;
extern s32 D_800e90f8;
extern s32 D_800e90fc;
extern u32 D_800e9194;
extern u8 D_800e9242;
extern u8 D_80112974[2];
extern u8 D_80131780;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern u8 *D_800c52dc;
extern s32 D_8010b2bc;
extern u8 D_800c56f4;
extern s32 D_8010b6e0;
extern s32 D_801127e8;
extern f32 D_801127f8;
extern f32 D_801127fc;
extern Entry28 D_800c4f80[];
extern u32 D_801137f0;
extern u32 D_801137f4;
extern s32 D_800e910c;
extern s32 D_800e9110;
extern s32 D_800e9130;
extern u32 D_80000318;
extern s32 D_800e9114;
extern s32 D_800e9118;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_800e9124;
extern s32 D_800e9128;
extern s32 D_800e912c;
extern u8 D_800e9183;
extern s32 D_800e924c;
extern s32 D_800e9250;
extern u32 D_8010b6e8;
extern u32 D_8010b6ec;
extern u32 D_8010b6f8;
extern u32 D_8010b6fc;
extern u32 D_801137d8;
extern u32 D_801137dc;
extern u16 **D_8011c3b0[];
extern s32 D_800e9100;
extern s32 D_800e9104;
extern s32 D_800e9254;
extern s32 D_80112788;
extern s32 D_80112a1c;
extern s32 D_80112a24;
extern volatile s32 D_801344c0;
extern S_df6b0 D_800df6b0;
extern S_e909c D_800e909c[2];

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
extern void func_8000cb60(void *, s32, s32);
extern void func_8000e350(s32);
extern void gfx_build_overlay_2d_task(void);
extern void gfx_build_bg_zbuf_task(void);
extern void gfx_build_bg_color_task(void);
extern void mode_ovl_load_and_call(s32);
extern void sndmgr_flush_sfx_queue(void);
extern void camutil_zero_words(void *, s32);
extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);
extern void re2_memset(void *, s32, s32);
void main_boot_sequence_task(void);
void main_submit_frame_and_swap(void);
void fade_set_bg_clear_mode(s8 arg0, s16 arg1);
void fade_set_channel_rect(s32 arg0, s16 arg1, s32 arg2, u16 *arg3);
u32 fade_is_channel_done(s32 arg0);
void fade_update_and_draw_all(void);
void main_reset_global_game_state(void);

void main_reset_to_title(void) {
    extern S260d0 D_800c76b0;

    D_800c76b0.f1825c = 0;
    n64_sched_wait_gfx_task1(0);
    n64_sched_wait_retrace(0);
    fade_set_bg_clear_mode(2, 1);
    task_kill(0);
    task_kill(1);
    bgm_ctrl_stop_all_and_unload();
    bgm_ctrl_reset_channels_and_mode();
    main_reset_global_game_state();
    D_800e923d = 0;
    font_reset_sprite_pools();
    esprnd_reset_quad_cursor();
    D_80012820 = 0;
    mode_ovl_load_and_spawn(0, 1);
}

void main_frame_tick(void) {
    extern Gfx *prim_draw_tile(Gfx *, void *);

    extern S_c76b0 D_800c76b0;
    extern S_e9174 D_800e9174;

    S_c76b0 *g = &D_800c76b0;
    S_e9174 *e = &D_800e9174;
    Gfx *p0 = g->gfx0;
    Gfx *p1;
    Gfx *p2;
    s32 n;

    n = g->f18200 - p0;
    if (D_800e90e8 < n) {
        D_800e90e8 = n;
    }
    p1 = D_800d0fe0;
    n = g->f18204 - p1;
    if (D_800e90ec < n) {
        D_800e90ec = n;
    }
    p2 = D_800de460;
    n = g->f18208 - p2;
    if (D_800e90f0 < n) {
        D_800e90f0 = n;
    }
    g->f18200 = p0;
    g->f18204 = p1;
    g->f18208 = p2;

    if (g->f19A3C & 0x1000) {
        main_reset_to_title();
        return;
    }
    if ((g->f19A3C & 0x40000000) && e->fF == 0 && D_80131780 == 0 &&
        !(g->f19A60 & 0x01000000) && !(g->f19A3C & 0x02202200) &&
        !(g->f19A5C & 0x00100010) && e->fCE != 0) {
        if (e->fCC < 2) {
            if (e->fCC == 0) {
                msg_printf_large(135, 107, 0, 0x4000, &D_800b6a90);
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
            D_80112974[1] = 0;
            D_80112974[0] = 0;
            n64_sched_wait_retrace(0);
            n64_sched_wait_fb_swap();
            return;
        }
    } else {
        e->fCC = 0;
        if (D_800e9242 == 0) {
        do_5280c:
            pad_ctrl_update_state();
        }
        D_800e9242 = 0;
    }

    esprnd_reset_quad_cursor();
    font_reset_sprite_pools();
    D_800e90e4 = arena_get_free_bytes();
    task_sched_tick();

    if (D_800e90f8 != 0) {
        sipak_request_motor_stop(0);
        D_800e90fc = 0;
        D_800e90f4 = 0;
        D_800e90f8 = 0;
    } else if (D_800e90f4 != 0) {
        if (D_800e90fc >= 61) {
            sipak_request_motor_probe(0);
            D_800e90fc = 0;
        }
        D_800e90f4 = 0;
    }
    D_800e90fc++;
    g->f19A5C &= ~0x00300000;
    if (D_800c76b0.f19A3C & 0x10000) {
        if (fade_is_channel_done(0) != 0) {
            fade_set_channel_rect(0, 31, 0x08080800, 0);
            D_800e9194 = 0x08080810;
            n64_sched_set_vi_swap_enable(0);
        }
        prim_reset_rdp_cache();
        D_800c76b0.f18208 = prim_draw_tile(D_800c76b0.f18208, e->f1C);
        e->f10 -= 2;
        if (e->f10 < 0) {
            D_800c76b0.f19A3C &= ~0x10000;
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
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;

    S_800e9174 *e = &D_800e9174;
    S_800c76b0 *g = &D_800c76b0;
    u32 tmp_flags;

    gfx_cam_init();
    task_sched_init();
    rom_voice_reset();
    tmp_flags = g->f19A3C | 0x40;
    g->f21962 = 0;
    g->f19A3C = tmp_flags;
    main_reset_global_game_state();
    g->f18538 = 0;
    D_80119e73 = 100;
    D_80119e74 = 100;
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
    extern S_800c76b0_u4 D_800c76b0;
    extern S_800e9174_u4 D_800e9174;

    S_800e9174_u4 *p = &D_800e9174;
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
    prim_load_rom_tex(D_800c52dc + 0xF400, &D_8010b2bc, 5331, 0);
    D_800e9174.fCD = 0;
    task_spawn(1, boot_intro_logo_sequence);
    while (D_800e9174.fCD == 0) {
        task_sleep(1);
    }
    D_800c76b0.f_19a3c |= 2;
    mode_ovl_load_and_chain(1);
}

void main_run_rsp_stage_locked(s32 arg0, s32 arg1, s32 arg2) {
    extern u8 D_80112780;
    extern u8 D_80112968;
    extern void os_enable_interrupts();

    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_s0;

    temp_a0 = os_disable_interrupts();
    D_80112780 = (u8) arg0;
    temp_s0 = &(&D_80112968)[arg0];
    *temp_s0 = 1;
    os_enable_interrupts(temp_a0);
    ((s32 (*)()) arg1)();
    temp_a0_2 = os_disable_interrupts();
    *temp_s0 = (u8) arg2;
    os_enable_interrupts(temp_a0_2);
}

void main_mark_rsp_stage_idle(void) {
    extern volatile u8 D_80112780;

    D_80112780 = 0xA;
}

void main_set_rsp_stage_state(s32 arg0, u8 arg1) {
    extern s32 os_enable_interrupts();
    extern u8 D_80112968;

    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    (&D_80112968)[arg0] = arg1;
    os_enable_interrupts(temp_a0);
}

void main_present_active_fb(void) {
    extern s32 D_8010b6e4;

    s32 var_a0;

    if (D_800c56f4 == 0) {
        var_a0 = D_8010b6e4;
    } else {
        var_a0 = D_8010b6e0;
    }
    n64_sched_request_fb_swap(var_a0);
}

void main_present_fb_if_ready(void) {
    extern s32 D_801127e0;

    extern s32 D_8010b6e4;

    s32 var_a0;

    if (D_801127e0 == D_801127e8) {
        if (D_800c56f4 == 0) {
            var_a0 = D_8010b6e4;
        } else {
            var_a0 = D_8010b6e0;
        }
        n64_sched_request_fb_swap(var_a0);
    }
}

void main_queue_bg_image(s32 arg0) {
    extern s32 D_800e9108;

    D_800e9108 = arg0;
}

void main_set_screen_scale_factors(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    D_801127f8 = (f32) ((f64) (f32) ((arg0 - arg2) - arg3) / 320.0);
    D_801127fc = (f32) ((f64) (f32) ((arg1 - arg4) - arg5) / 240.0);
}

void main_queue_video_mode(s32 arg0) {
    u32 area;

    area = D_801137f0 * D_801137f4;
    while (area < (u32)((D_800c4f80[arg0].f0 - D_800c4f80[arg0].fC - D_800c4f80[arg0].f8) *
                        (D_800c4f80[arg0].f4 - D_800c4f80[arg0].f14 - D_800c4f80[arg0].f10))) {
        arg0--;
    }
    D_800e910c = arg0;
    main_set_screen_scale_factors(D_800c4f80[arg0].f0, D_800c4f80[arg0].f4, D_800c4f80[arg0].f8,
                  D_800c4f80[arg0].fC, D_800c4f80[arg0].f10, D_800c4f80[arg0].f14);
}

void main_request_bg_zbuf_clear(void) {
    D_800e9110 = 1;
}

void main_request_bg_layout_reset(void) {
    D_800e9130 = 1;
}

void main_process_bg_and_mode_queue(void) {
    extern u32 D_800c4f60;
    extern GlobalE9174 D_800e9174;
    extern void n64_sched_wait_gfx_task2(u32);
    extern void n64_sched_wait_gfx_task3(u32);

    extern GlobalC76B0 D_800c76b0;
    extern u32 D_800e9108;
    extern u32 D_8010b6e4;

    if (D_800e9174.fC8 == 0 || D_800e9174.fC8 == 3) {
        u16 val = D_8011c3b0[D_800c76b0.f215F8][D_800c76b0.f215FA][D_800c76b0.f215FC];
        if (val == 0x1112 || val == 0x14AA) {
            D_800e9174.fC8 = 3;
        } else {
            D_800e9174.fC8 = 0;
        }
        if (D_800e9183 != 0) {
            u8 saved[2];
            n64_sched_wait_gfx_task2(0);
            n64_sched_wait_gfx_task3(0);
            saved[0] = D_80112974[0];
            saved[1] = D_80112974[1];
            D_80112974[1] = 0;
            D_80112974[0] = 0;
            camutil_load_room_bg_image();
            D_80112974[0] = saved[0];
            D_80112974[1] = saved[1];
        }
    }

    if (D_800e910c != -1) {
        gfx_set_video_mode(D_800e910c);
        D_800e9250 = D_800e910c;
        D_800e910c = -1;
    }

    if (D_800e9108 != 0) {
        if (D_800e9108 == D_800e911c && D_800e9250 == D_800e9124) {
            gfx_set_active_bg_image(D_8010b6e8);
            D_800e924c = D_800e9108;
            D_800e9108 = 0;
        }
        if (D_800e9108 == D_800e9120 && D_800e9250 == D_800e9128) {
            gfx_set_active_bg_image(D_8010b6ec);
            D_800e924c = D_800e9108;
            D_800e9108 = 0;
        }
    }

    if ((D_800e9108 != 0 && D_800e9114 != 0) || D_800e9130 != 0) {
        n64_sched_wait_gfx_task3(0);
        if (D_800e9130 != 0) {
            u32 sz = D_801137f0 * D_801137f4 * 2;
            D_800e9130 = 0;
            D_8010b6f8 = D_8010b6e8 - sz;
            D_8010b6fc = D_8010b6e4 + sz;
        }
    }

    if (D_800e9108 != 0 && D_800e9114 != 0) {
        switch (D_800e9108) {
        case 0xFDB:
            jpeg_decode_rom_bg(D_8010b6e8, 0xFDB);
            D_800e911c = D_800e9108;
            D_800e9124 = D_800e9250;
            gfx_set_active_bg_image(D_8010b6e8);
            if (D_80000318 <= 0x7FFFFF) {
                u64 *p = (u64 *)(D_8010b6e8 + D_801137d8 * (D_801137dc - 50) * 2);
                u32 cnt = (D_801137d8 * 50 * 2) >> 3;
                while (cnt-- != 0) {
                    *p++ = 0x0000000000010001ULL;
                }
            }
            break;

        case 0x1112:
            jpeg_decode_rom_bg(D_8010b6e8 - D_801137d8 * D_801137dc * 2, 0x1113);
            jpeg_decode_rom_bg(D_8010b6e8, D_800e9108);
            D_800e9110 = 0;
            D_800e9120 = -1;
            D_800e911c = -1;
            {
                u32 sz = D_801137f0 * D_801137f4 * 2;
                D_8010b6f8 = D_8010b6e8 - sz;
                D_8010b6fc = D_8010b6e4 + sz;
                gfx_set_active_bg_image(D_8010b6e8);
            }
            break;

        case 0x14AA:
            jpeg_decode_rom_bg(D_8010b6e8 - D_801137d8 * D_801137dc * 2, 0x14AB);
            jpeg_decode_rom_bg(D_8010b6e8, D_800e9108);
            D_800e9110 = 0;
            {
                u32 sz = D_801137f0 * D_801137f4 * 2;
                D_8010b6f8 = D_8010b6e8 - sz;
                D_8010b6fc = D_8010b6e4 + sz;
                gfx_set_active_bg_image(D_8010b6e8);
            }
            break;

        default:
            D_8010b6f8 = D_8010b6e4 + D_801137f0 * D_801137f4 * 2;
            D_8010b6fc = D_8010b6e8 - D_801137f0 * D_801137f4 * 2;
            if (D_800e912c == 0) {
                jpeg_decode_rom_bg(D_8010b6e8, D_800e9108);
                D_800e911c = D_800e9108;
                D_800e9124 = D_800e9250;
                gfx_set_active_bg_image(D_8010b6e8);
            } else {
                jpeg_decode_rom_bg(D_8010b6ec, D_800e9108);
                D_800e9120 = D_800e9108;
                D_800e9128 = D_800e9250;
                gfx_set_active_bg_image(D_8010b6ec);
            }
            if (D_8010b6ec != 0) {
                D_800e912c ^= 1;
            }
            break;
        }
        D_800c4f60 = 1;
        D_800e924c = D_800e9108;
        D_800e9108 = 0;
    }

    if (D_800e9110 != 0 && D_800e9118 != 0) {
        u32 cnt;
        u64 *p;
        n64_sched_wait_gfx_task2(0);
        cnt = (D_801137f0 * D_801137f4 * 2) >> 3;
        p = (u64 *)D_8010b6f8;
        while (cnt-- != 0) {
            *p++ = 0xFFFDFFFDFFFDFFFDULL;
        }
        bg_mask_rasterize_zbuf(1);
        D_800e9110 = 0;
    }
}

void main_kick_primary_rsp_task(void) {
    extern volatile u8 D_80112780;

    extern void os_enable_interrupts(s32);
    extern u8 D_80112968[];

    s32 temp_s3;

    main_process_bg_and_mode_queue();
    gfx_build_main_3d_task();
    temp_s3 = os_disable_interrupts();
    D_80112968[0] = 4;
    n64_sched_prof_mark(0, 0, 2);
    D_80112780 = 1;
    n64_sched_prof_mark(1, 0, 1);
    D_80112968[D_80112780] = 1;
    os_enable_interrupts(temp_s3);
    n64_sched_dispatch_rsp_task();
}

void main_set_room_camera_cut(s32 arg0) {
    extern S27148G D_800c76b0;

    D_800c76b0.f21600 = D_800c76b0.f215fc;
    if (D_800c76b0.f215fc != arg0) {
        D_800c76b0.f215fc = arg0;
        D_800e9183 = 1;
        D_800c76b0.f19a5c |= 0x100000;
    }
    D_800c76b0.f18290 = camutil_find_zone_list_for_cam(D_800c76b0.f215fc);
}

void main_submit_frame_and_swap(void) {
    extern s32 D_800c4f60;
    extern s32 D_8010b6e4;
    extern volatile u8 D_80112780;
    extern volatile s32 D_801127e0;
    extern u8 D_80112968[2];
    extern void os_enable_interrupts(s32);
    extern void n64_sched_wait_gfx_task2(s32);
    extern void n64_sched_wait_gfx_task3(s32);

    extern GlobalC76B0_u2 D_800c76b0;
    extern S_e9174_u2 D_800e9174;

    S_e9174_u2 *p1 = &D_800e9174;
    GlobalC76B0_u2 *g = &D_800c76b0;
    s32 mask;

    if (D_80112968[0] == 1) {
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
    if (D_801127e0 != 0) {
        n64_sched_wait_gfx_task2(0);
        n64_sched_wait_gfx_task3(0);
    }
    mask = os_disable_interrupts();
    D_801127e0++;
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
    if (D_80112788 != 0) {
        func_8000cb60(&D_80112a24, 0, 0);
        D_80112788--;
    }
    n64_sched_wait_retrace(p1->f0E);
    n64_sched_wait_fb_swap();
    if (D_801344c0 == 1) {
        D_801344c0 = 2;
    }
    mask = os_disable_interrupts();
    if (D_801127e0 == 2) {
        func_8000e350(0);
    }
    D_800c56f4 = (D_800c56f4 == 0);
    os_enable_interrupts(mask);
    if (D_801344c0 == 2) {
        mode_ovl_load_and_call(0);
        main_request_bg_zbuf_clear();
        D_800c4f60 = 1;
        D_801344c0 = 0;
        D_800c56f4 = (D_800e9254 == D_8010b6e4);
    }
    main_set_rsp_stage_state(3, 4);
    n64_sched_dispatch_rsp_task();
    sndmgr_flush_sfx_queue();
    main_set_rsp_stage_state(5, 8);
    main_set_rsp_stage_state(6, 8);
    D_800e9104 = D_80112a1c - D_800e9100;
    D_800e9100 = D_80112a1c;
    mask = os_disable_interrupts();
    D_80112780 = 0;
    n64_sched_prof_mark(0, 0, 1);
    D_80112968[D_80112780] = 1;
    D_80112968[1] = 1;
    os_enable_interrupts(mask);
    g->f18538 ^= 1;
}

void fade_set_bg_clear_mode(s8 arg0, s16 arg1) {
    extern u8 D_800e9174[0x100];

    u8 *p = D_800e9174;
    *(s16 *)(p + 0xD6) = arg1;
    *(s8 *)(p + 0xC8) = arg0;
}

void fade_start_channel(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0_u2 D_800c76b0;
    extern FadeSlot D_800e9184[];

    FadeSlot *slot;
    u16 speed;

    speed = arg1; if (D_800c76b0.f19A3C & 0x02000000) speed = arg1 * 2;
    slot = &D_800e9184[arg0 & 0xFF];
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
    extern S_800c76b0_u3 D_800c76b0;
    extern Slot275c0 D_800e9184[];

    Slot275c0 *p;
    s32 val;
    u32 idx;
    p = &D_800e9184[arg0];
    val = ((unsigned int)(arg2 | (p->f13 << 24)) | (((unsigned int)(arg2 | (p->f13 << 24)) << 1) & 1U));
    p->f0 = arg1;
    idx = D_800c76b0.f18538;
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
    extern s32 D_800e9174;

    ((M2cAutoElem_func_80027650_D_800e9174 *)&D_800e9174)[arg0].f_0x10 = -1;
}

u32 fade_is_channel_done(s32 arg0) {
    extern s32 D_800e9174;

    return (u32) ((M2cAutoElem_func_8002767c_D_800e9174 *)&D_800e9174)[arg0].f_0x10 >> 0x1F;
}

void fade_update_and_draw_all(void) {
    extern s32 prim_draw_tile(s32, void *);

    extern S_c76b0_u2 D_800c76b0;
    extern S_e9174_u6 D_800e9174;

    Entry276a8 *p = D_800e9174.entries;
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
            if (p->prim.a != 0 && D_800e9174.fC8 != 5) {
                D_800df6b0.f208 = prim_draw_tile(D_800df6b0.f208, &p->prim);
            }
        }
        { s32 da = i, db = (s32)p; da ^= db; db ^= da; da ^= db; db ^= da; }
        p++;
    } while (--i > 0);
    if (D_800c76b0.f19A5C & 0x10) {
        if (D_800e9174.fC9 < 0xF0) {
            D_800e9174.fC9 += 0x10;
        }
    } else {
        if (D_800e9174.fC9 >= 0x10) {
            D_800e9174.fC9 -= 0x10;
        }
    }
    D_800e909c[1].f7 = D_800e9174.fC9;
    D_800e909c[0].f7 = D_800e9174.fC9;
    if (!(D_800c76b0.f19A3C & 0x4000) && D_800e9174.fC9 != 0) {
        D_800c76b0.f18208 = prim_draw_tile(D_800c76b0.f18208, &D_800e909c[0]);
        D_800c76b0.f18208 = prim_draw_tile(D_800c76b0.f18208, &D_800e909c[1]);
    }
}

void main_reset_global_game_state(void) {
    extern S_800c76b0_u7 D_800c76b0;
    extern S_800e9174_u2 D_800e9174;

    S_800e9174_u2 *e = &D_800e9174;
    S_800c76b0_u7 *g = &D_800c76b0;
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
        c = func_80006be0(arg2);
        y = pt[0];
        y *= c;
        x = y - pt[1] * func_8000d050(arg2);
        c = func_8000d050(arg2);
        y = pt[0];
        y *= c;
        y = y + pt[1] * func_80006be0(arg2);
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
