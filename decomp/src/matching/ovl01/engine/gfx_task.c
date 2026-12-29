/* Merged Pure-C TU: ovl01/game/ovl01_mod_001 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x21270];
    s16 f21270;
} Sys24784;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0x82];
    s16 f94;
} Cam24784;
typedef struct {
    u8 pad0[0x16];
    u8 f16;
} Tex24784;
typedef struct {
    u16 v;
} WrapU16;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[8];
    void *f10;
    u8 pad14[4];
    void *f18;
    u8 pad1c[0x14];
    Gfx *f30;
    s32 f34;
} Task24d60;
typedef struct {
    u8 pad0[0x10];
    Gfx dl[0x2FFE];
    u8 pad18000[0x200];
    Gfx *f18200;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[8];
    void *f10;
    u8 pad14[4];
    void *f18;
    u8 pad1C[0x14];
    Gfx *f30;
    s32 f34;
} Task25130;
typedef struct {
    u8 pad0[0x18204];
    Gfx *f18204;
    Gfx *f18208;
} GlobalC76B0_u5;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x28];
    Gfx *f30;
    s32 f34;
} Task25350;
typedef struct {
    u32 f0;
    u32 f4;
    u64 *f8;
    u32 fC;
    u64 *f10;
    u32 f14;
    u64 *f18;
    u32 f1C;
    u64 *f20;
    u32 f24;
    u64 *f28;
    u64 *f2C;
    u64 *f30;
    u32 f34;
    u64 *f38;
    u32 f3C;
} Task;
typedef struct {
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    void *f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S254f4;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x28];
    Gfx *f30;
    s32 f34;
} Task25600;
typedef struct {
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    void *f10;
    s32 f14;
    void *f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S2584c;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s32 f10;
} S25a60;
typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} G800c76b0;
typedef struct {
    s32 v[10];
} Elem25b1c;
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
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    s32 f_0xC;
    s32 f_0x10;
    s32 f_0x14;
    s32 f_0x18;
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
} S_28;
typedef struct {
    u8 pad[0x28];
    u64 *f28;
    u64 *f2C;
} Task_u1;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Unk25ef0B;
typedef struct {
    s32 f0;
    Unk25ef0B *f4;
} Unk25ef0A;
typedef struct { s32 f0; u8 pad[0x10]; s32 f14; } S_768c;
typedef struct { s32 f0; S_768c *f4; } S_7678;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s32 f10;
    u8 pad0[2];
    s8 f16;
    s8 f17;
    u8 pad1[4];
    s16 f1C;
    s16 f1E;
    s32 f20;
} S_buf;
typedef struct {
    u8 pad[0x14];
    s32 f14;
    s32 f18;
} Arg2;
typedef struct { u8 pad[0x16]; s8 f16; s8 f17; } S_4eb8;
typedef struct {
    u8 pad[0x21270];
    s16 f21270;
} Unk2607c;

extern u32 g_n64_sched_vi_height;
extern u8 g_bg_clear_mode;
extern u32 g_gfx_zbuf_addr;
extern s32 g_gfx_bg_color_img_ptr;
extern s32 g_gfx_bg_color_tlut_cmd;
extern s32 g_gfx_bg_alt_tlut_cmd;
extern s32 g_gfx_active_bg_img_addr;
extern Cam24784 g_screen_fade_ctrl;
extern WrapU16 g_bg_clear_color_rgba5551;
extern s32 k_rsp_ucode_overlay2d_text_phys;
extern s32 k_rsp_ucode_overlay2d_data_phys;
extern s32 g_gfx_bg_strip_rows;
extern s32 g_gfx_bg_redraw_flag;
extern s32 g_gfx_bg_clear_pending;
extern u8 g_gfx_cur_fb_idx;
extern s32 k_rsp_ucode_overlay2d_text;
extern s32 k_rsp_ucode_overlay2d_data;
extern s32 g_gfx_overlay_dl_buf_a;
extern s32 g_gfx_overlay_dl_buf_b;
extern s32 k_gfx_dl_rdp_init_2d;
extern s32 g_fmvplay_display_mode;
extern u8 k_rsp_boot_ucode_start[];
extern u8 k_rsp_boot_ucode_end[];
extern u64 g_gfx_main_3d_dl_buf[];
extern s32 g_gfx_overlay_2d_dl_buf;
extern u64 g_gfx_bg_zbuf_dl_buf[];
extern s32 g_gfx_bg_color_dl_buf;
extern s32 g_main_queued_video_mode;
extern s32 g_gfx_bg_color_buf_0;
extern s32 g_pad_ring_mgr;
extern s32 g_arena_room_scratch_buf;
extern s32 g_arena_asset_work_buf;
extern u16 g_gfx_bg_strip_rows_u16;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern s32 g_gfx_video_mode_idx;
extern s32 g_gfx_vi_aa_mode;
extern s32 g_gfx_vi_filter_mode;
extern s32 g_gfx_saved_video_mode_idx;
extern s32 g_gfx_vidmode_width;
extern s32 g_gfx_vidmode_height;
extern s32 g_gfx_vidmode_crop_left;
extern s32 g_gfx_vidmode_crop_right;
extern s32 g_gfx_vidmode_crop_top;
extern s32 g_gfx_vidmode_crop_bottom;
extern s32 g_gfx_vidmode_hstart_left;
extern s32 g_gfx_vidmode_hstart_right;
extern s32 g_gfx_vidmode_vstart_top;
extern s32 g_gfx_vidmode_vstart_bottom;
extern s32 g_gfx_allow_screen_reset;
extern s32 g_main_active_bg_id;
extern s32 g_gfx_vi_prof_limit;
extern u32 g_gfx_rsp_fifo_size;
extern s32 g_gfx_pak_port_idx;
extern Unk25ef0B g_gfx_pak_read_cmd;
extern S_768c g_gfx_pak_write_cmd;
extern s32 g_gfx_bg_color_tlut_ptr;
extern s32 g_gfx_bg_alt_tlut_ptr;

extern void rom_archive_init(void);
extern void n64_sched_apply_vi_features(void);
extern void osViBlack(s32);
extern void arena_set_align_mode(s32);
extern s32 arena_malloc_wrap(s32);
extern void t64rq_init_bucket_pool(void);
extern s32 arena_alloc_intsafe(s32);
extern s32 pad_ring_init_all(s32);
extern s32 arena_alloc_top_down(s32);
extern void guS2DInitBg(S25a60 *);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gfx_cam_update_viewport(void);
extern s32 main_queue_bg_image();
extern s32 main_request_bg_zbuf_clear();
extern s32 n64_sched_set_prof_limit();
void gfx_set_video_mode(s32 arg0);

Gfx *gfx_clear_framebuffers(Gfx *gdl) {
    extern u32 g_gfx_fb_addr_0;
    extern u32 g_gfx_fb_addr_1;
    extern u32 g_gfx_fb_width;
    extern u32 g_gfx_fb_height;

    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFF100000 | ((g_gfx_fb_width - 1) & 0xFFF);
        _g->w1 = g_gfx_fb_addr_0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_gfx_fb_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_gfx_fb_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0x00300000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x0F0A4000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | (((g_gfx_fb_width - 1) & 0x3FF) << 14) | (((g_gfx_fb_height - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFF100000 | ((g_gfx_fb_width - 1) & 0xFFF);
        _g->w1 = g_gfx_fb_addr_1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | (((g_gfx_fb_width - 1) & 0x3FF) << 14) | (((g_gfx_fb_height - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    return gdl;
}

Gfx *gfx_clear_zbuffer(Gfx *g) {
    extern u32 g_gfx_bg_zbuf_img_ptr[1];

    extern u32 g_n64_sched_vi_width;

    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((g_n64_sched_vi_width - 1) & 0xFFF);
        _g->w1 = g_gfx_bg_zbuf_img_ptr[0];
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0x00300000;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x0F0A4000;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xF7000000;
        _g->w1 = 0xFFFDFFFD;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xF6000000 | (((g_n64_sched_vi_width - 1) & 0x3FF) << 14) | (((g_n64_sched_vi_height - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    return g;
}

Gfx *gfx_draw_bg_zbuffer(Gfx *gdl) {
    extern u32 g_n64_sched_vi_width;

    extern s32 g_gfx_bg_zbuf_sprite;

    switch (g_bg_clear_mode) {
        case 0:
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3001001;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE200001C;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3000A01;
                _g->w1 = 0x00200000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0x0A000000;
                _g->w1 = (u32)&g_gfx_bg_zbuf_sprite;
            }
            break;
        case 3:
        case 4:
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE7000000;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xFF100000 | ((g_n64_sched_vi_width - 1) & 0xFFF);
                _g->w1 = g_gfx_zbuf_addr;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xED000000;
                _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) |
                         ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3000A01;
                _g->w1 = 0x00300000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xFCFFFFFF;
                _g->w1 = 0xFFFE793C;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE200001C;
                _g->w1 = 0x0F0A4000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xF7000000;
                _g->w1 = 0xFFFCFFFC;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xF6000000 | (((g_n64_sched_vi_width - 1) & 0x3FF) << 14) |
                         (((g_n64_sched_vi_height - 1) & 0x3FF) << 2);
                _g->w1 = 0;
            }
            break;
        case 1:
        case 2:
        case 5:
            break;
    }
    return gdl;
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
Gfx *gfx_draw_bg_color(Gfx *gdl, u32 arg1) {
    extern u32 g_n64_sched_vi_width;
    extern Tex24784 g_gfx_bg_color_sprite;

    extern Tex24784 g_gfx_bg_zbuf_sprite;
    extern Sys24784 g_game_state;

    g_gfx_bg_color_img_ptr = g_gfx_active_bg_img_addr - (g_game_state.f21270 * (s32)(g_n64_sched_vi_width << 1));
    switch (g_bg_clear_mode) {
    case 2:
    case 4:
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xFF100000 | ((g_n64_sched_vi_width - 1) & 0xFFF), arg1);
        GBI(gdl++, 0xED000000, (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF));
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, (g_bg_clear_color_rgba5551.v << 16) | g_bg_clear_color_rgba5551.v);
        GBI(gdl++, 0xF6000000 | (((g_n64_sched_vi_width - 1) & 0x3FF) << 14) | (((g_n64_sched_vi_height - 1) & 0x3FF) << 2), 0);
        break;
    case 0:
    case 3:
        GBI(gdl++, 0xE200001C, 0);
        GBI(gdl++, 0xE3000A01, 0x200000);
        GBI(gdl++, 0x0A000000, (u32)&g_gfx_bg_color_sprite);
        break;
    case 5:
        GBI(gdl++, 0xED000000, 0x5003C0);
        GBI(gdl++, 0xFF10013F, arg1);
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, 0);
        GBI(gdl++, 0xF6000000 | (((g_n64_sched_vi_width - 1) & 0x3FF) << 14) | (((g_n64_sched_vi_height - 1) & 0x3FF) << 2), 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE200001C, 0x504240);
        GBI(gdl++, 0xFCFF97FF, 0xFF2CFE7F);
        GBI(gdl++, 0xE3000A01, 0);
        if (g_screen_fade_ctrl.f10 != -32768 && g_screen_fade_ctrl.f10 != 32767) {
            if (g_screen_fade_ctrl.f10 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (g_screen_fade_ctrl.f10 >> 7)) & 0xFF);
            }
            if (g_gfx_bg_color_sprite.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&g_gfx_bg_color_tlut_cmd);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&g_gfx_bg_color_sprite);
        }
        GBI(gdl++, 0xE7000000, 0);
        if (g_screen_fade_ctrl.f94 != -32768 && g_screen_fade_ctrl.f94 != 32767) {
            if (g_screen_fade_ctrl.f94 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (g_screen_fade_ctrl.f94 >> 7)) & 0xFF);
            }
            if (g_gfx_bg_zbuf_sprite.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&g_gfx_bg_alt_tlut_cmd);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&g_gfx_bg_zbuf_sprite);
        }
        GBI(gdl++, 0xE7000000, 0);
        break;
    }
    return gdl;
}

void gfx_build_main_3d_task(void) {
    extern u32 g_gfx_fb_addr_0;
    extern u32 g_gfx_fb_addr_1;
    extern u32 g_n64_sched_vi_width;
    extern s32 k_rsp_ucode_main3d_text;
    extern s32 k_rsp_ucode_main3d_data;
    extern Task24d60 *g_gfx_main_3d_ostask_ptr;

    extern GlobalC76B0 g_game_state;
    extern s32 k_gfx_dl_rdp_init_3d;
    extern s32 k_gfx_dl_rsp_init_3d;

    Gfx *g;
    u32 fb;

    g_gfx_main_3d_ostask_ptr->f10 = &k_rsp_ucode_main3d_text;
    g_gfx_main_3d_ostask_ptr->f18 = &k_rsp_ucode_main3d_data;
    g = g_gfx_main_3d_ostask_ptr->f30;
    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rdp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rsp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & 0xFFF);
    }
    if (g_gfx_bg_redraw_flag != 0) {
        g = gfx_draw_bg_zbuffer(g);
        {
            Gfx *_g = g++;
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_0 : g_gfx_fb_addr_1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & 0xFFF);
    }
    if (g_gfx_bg_redraw_flag != 0 || g_bg_clear_mode == 2 || g_bg_clear_mode == 3) {
        if (g_gfx_cur_fb_idx == 0) {
            fb = g_gfx_fb_addr_1;
        } else {
            fb = g_gfx_fb_addr_0;
        }
        g = gfx_draw_bg_color(g, fb);
        {
            Gfx *_g = g++;
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
        g_gfx_bg_redraw_flag = 0;
        g_gfx_bg_clear_pending = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((g_n64_sched_vi_width - 1) & 0xFFF);
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_0 : g_gfx_fb_addr_1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE1000000;
        _g->w1 = (u32)&k_rsp_ucode_overlay2d_data_phys;
        _g = g++;
        _g->w0 = 0xDD0007FF;
        _g->w1 = (u32)&k_rsp_ucode_overlay2d_text_phys;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rdp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFE000000;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)g_game_state.dl;
    }
    {
        Gfx *_g = g_game_state.f18200++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g_game_state.f18200++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    g_gfx_main_3d_ostask_ptr->f04 = 6;
    g_gfx_main_3d_ostask_ptr->f34 = 0;
}

void gfx_build_overlay_2d_task(void) {
    extern u32 g_n64_sched_vi_width;
    extern Task25130 *g_gfx_overlay_2d_ostask_ptr;

    extern GlobalC76B0_u5 g_game_state;
    extern s32 k_gfx_dl_rdp_init_3d;

    Gfx *g;

    g_gfx_overlay_2d_ostask_ptr->f10 = &k_rsp_ucode_overlay2d_text;
    g_gfx_overlay_2d_ostask_ptr->f18 = &k_rsp_ucode_overlay2d_data;
    g = g_gfx_overlay_2d_ostask_ptr->f30;

    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rdp_init_2d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFE000000;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&g_gfx_overlay_dl_buf_a;
    }
    {
        Gfx *_g = g_game_state.f18204++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rdp_init_3d;
    }
    {
        Gfx *_g = g_game_state.f18204++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g_game_state.f18204++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&g_gfx_overlay_dl_buf_b;
    }
    {
        Gfx *_g = g_game_state.f18208++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g_game_state.f18208++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }

    g_gfx_overlay_2d_ostask_ptr->f04 = 6;
    g_gfx_overlay_2d_ostask_ptr->f34 = 0;
}

void gfx_build_bg_zbuf_task(void) {
    extern Task25350 *g_gfx_bg_zbuf_ostask_ptr;

    extern Gfx k_gfx_dl_rdp_init_3d[];
    extern Gfx k_gfx_dl_rsp_init_3d[];

    Gfx *g = g_gfx_bg_zbuf_ostask_ptr->f30;

    {
        Gfx *_g = g;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)k_gfx_dl_rdp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)k_gfx_dl_rsp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & 0xFFF) | 0x800000);
    }

    if (g_fmvplay_display_mode == 0) {
        g = gfx_draw_bg_zbuffer(g);
    }

    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }

    g_gfx_bg_zbuf_ostask_ptr->f04 = 6;
    g_gfx_bg_zbuf_ostask_ptr->f34 = 0;
}

void gfx_init_main_3d_ostask(Task *arg0) {
    extern Task *g_gfx_main_3d_ostask_ptr;

    extern u64 *g_gfx_rsp_fifo_base;
    extern u64 g_gfx_rsp_dram_stack[];
    extern u64 *g_gfx_rsp_fifo_end;

    g_gfx_main_3d_ostask_ptr = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)k_rsp_boot_ucode_start;
    arg0->fC = (u32)(k_rsp_boot_ucode_end - k_rsp_boot_ucode_start);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f20 = g_gfx_rsp_dram_stack;
    arg0->f24 = 0x400;
    arg0->f28 = g_gfx_rsp_fifo_base;
    arg0->f2C = g_gfx_rsp_fifo_end;
    arg0->f30 = g_gfx_main_3d_dl_buf;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}

void gfx_init_overlay_2d_ostask(S254f4 *arg0) {
    extern S254f4 *g_gfx_overlay_2d_ostask_ptr;

    extern s32 g_gfx_rsp_fifo_base;
    extern s32 g_gfx_rsp_dram_stack;
    extern s32 g_gfx_rsp_fifo_end;

    u8 *p = k_rsp_boot_ucode_start;
    g_gfx_overlay_2d_ostask_ptr = arg0;
    arg0->f00 = 1;
    arg0->f0c = k_rsp_boot_ucode_end - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f20 = &g_gfx_rsp_dram_stack;
    arg0->f08 = p;
    arg0->f24 = 0x400;
    arg0->f28 = g_gfx_rsp_fifo_base;
    arg0->f2c = g_gfx_rsp_fifo_end;
    arg0->f30 = &g_gfx_overlay_2d_dl_buf;
    arg0->f38 = 0;
    arg0->f3c = 0;
}

void gfx_init_bg_zbuf_ostask(Task *arg0) {
    extern u64 k_rsp_ucode_main3d_text[];
    extern u64 k_rsp_ucode_main3d_data[];
    extern Task *g_gfx_bg_zbuf_ostask_ptr;

    extern u64 *g_gfx_rsp_fifo_base;
    extern u64 *g_gfx_rsp_fifo_end;

    g_gfx_bg_zbuf_ostask_ptr = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)k_rsp_boot_ucode_start;
    arg0->fC = (u32)(k_rsp_boot_ucode_end - k_rsp_boot_ucode_start);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f10 = k_rsp_ucode_main3d_text;
    arg0->f18 = k_rsp_ucode_main3d_data;
    arg0->f20 = NULL;
    arg0->f24 = 0;
    arg0->f28 = g_gfx_rsp_fifo_base;
    arg0->f2C = g_gfx_rsp_fifo_end;
    arg0->f30 = g_gfx_bg_zbuf_dl_buf;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}

void gfx_build_bg_color_task(void) {
    extern Task25600 *g_gfx_bg_color_ostask_ptr;
    extern s32 k_gfx_dl_rdp_init_3d;
    extern s32 k_gfx_dl_rsp_init_3d;
    extern u32 g_gfx_fb_addr_0;
    extern u32 g_gfx_fb_addr_1;
    extern u32 g_n64_sched_vi_width;

    Gfx *g = g_gfx_bg_color_ostask_ptr->f30;
    u32 fb;

    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rdp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rsp_init_3d;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_1 : g_gfx_fb_addr_0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & 0xFFF);
    }
    if (g_fmvplay_display_mode == 0) {
        if (g_gfx_cur_fb_idx == 0) {
            fb = g_gfx_fb_addr_0;
        } else {
            fb = g_gfx_fb_addr_1;
        }
        g = gfx_draw_bg_color(g, fb);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((g_n64_sched_vi_width - 1) & 0xFFF);
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_1 : g_gfx_fb_addr_0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    g_gfx_bg_color_ostask_ptr->f04 = 6;
    g_gfx_bg_color_ostask_ptr->f34 = 0;
}

void gfx_init_bg_color_ostask(S2584c *arg0) {
    extern s32 k_rsp_ucode_main3d_text;
    extern s32 k_rsp_ucode_main3d_data;
    extern s32 g_gfx_rsp_fifo_base;
    extern s32 g_gfx_rsp_fifo_end;
    extern S2584c *g_gfx_bg_color_ostask_ptr;

    u8 *p = k_rsp_boot_ucode_start;
    g_gfx_bg_color_ostask_ptr = arg0;
    arg0->f00 = 1;
    arg0->f0c = k_rsp_boot_ucode_end - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f10 = &k_rsp_ucode_main3d_text;
    arg0->f08 = p;
    arg0->f18 = &k_rsp_ucode_main3d_data;
    arg0->f28 = g_gfx_rsp_fifo_base;
    arg0->f2c = g_gfx_rsp_fifo_end;
    arg0->f20 = 0;
    arg0->f24 = 0;
    arg0->f30 = &g_gfx_bg_color_dl_buf;
    arg0->f38 = 0;
    arg0->f3c = 0;
}

void gfx_task_system_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 g_gfx_rsp_fifo_base;
    extern s32 g_gfx_rsp_fifo_end;
    extern s16 *g_gfx_fb_addr_0;
    extern s16 *g_gfx_fb_addr_1;

    extern void main_queue_video_mode(s32);
    extern s32 g_gfx_fb_width;
    extern s32 g_gfx_fb_height;

    s32 i;
    s16 *p;
    s32 tmp;

    rom_archive_init();
    main_queue_video_mode(0xC);
    g_main_queued_video_mode = -1;
    g_gfx_active_bg_img_addr = g_gfx_bg_color_buf_0;
    gfx_set_video_mode(0xC);
    n64_sched_apply_vi_features();
    osViBlack(1);

    i = g_gfx_fb_width * g_gfx_fb_height * 2;
    if (g_gfx_fb_addr_0 > g_gfx_fb_addr_1) p = g_gfx_fb_addr_1; else p = g_gfx_fb_addr_0;
    while (--i != -1) {
        *p++ = 0;
    }

    arena_set_align_mode(3);
    tmp = arena_malloc_wrap(0x3A98);
    g_gfx_rsp_fifo_base = tmp;
    g_gfx_rsp_fifo_end = tmp + 0x3A98;
    arena_set_align_mode(1);
    gfx_init_main_3d_ostask(arg0);
    gfx_init_overlay_2d_ostask(arg1);
    gfx_init_bg_zbuf_ostask(arg2);
    gfx_init_bg_color_ostask(arg3);
    t64rq_init_bucket_pool();
    g_pad_ring_mgr = pad_ring_init_all(arena_alloc_intsafe(1));
    arena_set_align_mode(3);
    g_arena_room_scratch_buf = arena_alloc_top_down(0xAF800);
    g_arena_asset_work_buf = arena_alloc_top_down(0x5C000);
    arena_set_align_mode(1);
}

void gfx_init_bg_sprites(void) {
    extern S25a60 g_gfx_bg_color_sprite;
    extern S25a60 g_gfx_bg_zbuf_sprite;
    extern G800c76b0 g_game_state;

    extern s32 g_n64_sched_vi_width;

    s16 v;

    g_gfx_bg_color_sprite.f02 = 0x800;
    g_gfx_bg_color_sprite.f06 = 0x800;
    g_gfx_bg_zbuf_sprite.f02 = 0x800;
    g_gfx_bg_zbuf_sprite.f06 = 0x800;
    g_gfx_bg_zbuf_sprite.f10 = g_gfx_bg_zbuf_scratch_addr;
    g_gfx_bg_color_sprite.f10 = g_gfx_active_bg_img_addr - (g_game_state.f21270 * (g_n64_sched_vi_width << 1));
    v = g_gfx_bg_strip_rows_u16 << 2;
    g_gfx_bg_color_sprite.f0a = v;
    g_gfx_bg_color_sprite.f0e = v;
    g_gfx_bg_zbuf_sprite.f0a = v;
    g_gfx_bg_zbuf_sprite.f0e = v;
    guS2DInitBg(&g_gfx_bg_color_sprite);
    guS2DInitBg(&g_gfx_bg_zbuf_sprite);
}

s32 gfx_get_video_mode_idx(void) {
    return g_gfx_video_mode_idx;
}

void gfx_apply_video_mode_entry(s32 arg0) {
    extern Elem25b1c g_gfx_video_mode_table[];

    n64_sched_vi_configure_mode(
        g_gfx_video_mode_table[arg0].v[0],
        g_gfx_video_mode_table[arg0].v[1],
        g_gfx_video_mode_table[arg0].v[2],
        g_gfx_video_mode_table[arg0].v[3],
        g_gfx_video_mode_table[arg0].v[4],
        g_gfx_video_mode_table[arg0].v[5],
        g_gfx_video_mode_table[arg0].v[6],
        g_gfx_video_mode_table[arg0].v[7],
        g_gfx_video_mode_table[arg0].v[8],
        g_gfx_video_mode_table[arg0].v[9],
        g_gfx_vi_aa_mode,
        g_gfx_vi_filter_mode
    );
}

void gfx_set_video_mode(s32 arg0) {
    extern Entry28 g_gfx_video_mode_table[];
    extern u32 g_gfx_fb_width;
    extern u32 g_gfx_fb_height;
    extern u32 g_n64_sched_vi_width;

    u32 area;
    Entry28 *p;

    area = g_gfx_fb_width * g_gfx_fb_height;
    while (area < (u32)((g_gfx_video_mode_table[arg0].f0 - g_gfx_video_mode_table[arg0].fC - g_gfx_video_mode_table[arg0].f8) *
                        (g_gfx_video_mode_table[arg0].f4 - g_gfx_video_mode_table[arg0].f14 - g_gfx_video_mode_table[arg0].f10))) {
        arg0--;
    }
    g_gfx_video_mode_idx = arg0;
    gfx_apply_video_mode_entry(arg0);
    gfx_cam_update_viewport();
    g_gfx_bg_redraw_flag = 1;
    g_gfx_bg_strip_rows = ((g_n64_sched_vi_width * g_n64_sched_vi_height) + 0x1FF) >> 9;
    gfx_init_bg_sprites();
    g_gfx_saved_video_mode_idx = g_gfx_video_mode_idx;
    g_gfx_vidmode_width = g_gfx_video_mode_table[g_gfx_video_mode_idx].f0;
    g_gfx_vidmode_height = g_gfx_video_mode_table[g_gfx_video_mode_idx].f4;
    g_gfx_vidmode_crop_left = g_gfx_video_mode_table[g_gfx_video_mode_idx].f8;
    g_gfx_vidmode_crop_right = g_gfx_video_mode_table[g_gfx_video_mode_idx].fC;
    g_gfx_vidmode_crop_top = g_gfx_video_mode_table[g_gfx_video_mode_idx].f10;
    g_gfx_vidmode_crop_bottom = g_gfx_video_mode_table[g_gfx_video_mode_idx].f14;
    g_gfx_vidmode_hstart_left = g_gfx_video_mode_table[g_gfx_video_mode_idx].f18;
    g_gfx_vidmode_hstart_right = g_gfx_video_mode_table[g_gfx_video_mode_idx].f1C;
    g_gfx_vidmode_vstart_top = g_gfx_video_mode_table[g_gfx_video_mode_idx].f20;
    g_gfx_vidmode_vstart_bottom = g_gfx_video_mode_table[g_gfx_video_mode_idx].f24;
}

void gfx_request_screen_reset(void) {
    if (g_gfx_allow_screen_reset != 0) {
        g_fmvplay_display_mode = 1;
    }
}

void gfx_reload_video_and_bg(void *arg0) {
    extern s32 main_queue_video_mode();

    main_queue_video_mode(g_gfx_saved_video_mode_idx);
    main_queue_bg_image(g_main_active_bg_id);
    main_request_bg_zbuf_clear();
}

void gfx_commit_custom_video_mode(void) {
    extern S_28 g_gfx_video_mode_table[];

    S_28 *base = g_gfx_video_mode_table;
    S_28 *temp_v0;

    temp_v0 = &base[g_gfx_video_mode_idx];
    temp_v0->f_0x0 = g_gfx_vidmode_width;
    temp_v0->f_0x4 = g_gfx_vidmode_height;
    temp_v0->f_0x8 = g_gfx_vidmode_crop_left;
    temp_v0->f_0xC = g_gfx_vidmode_crop_right;
    temp_v0->f_0x10 = g_gfx_vidmode_crop_top;
    temp_v0->f_0x14 = g_gfx_vidmode_crop_bottom;
    temp_v0->f_0x18 = g_gfx_vidmode_hstart_left;
    temp_v0->f_0x1C = g_gfx_vidmode_hstart_right;
    temp_v0->f_0x20 = g_gfx_vidmode_vstart_top;
    temp_v0->f_0x24 = g_gfx_vidmode_vstart_bottom;
    gfx_reload_video_and_bg(base);
}

void gfx_apply_vi_frame_rate(void) {
    n64_sched_set_prof_limit(g_gfx_vi_prof_limit);
}

void gfx_update_rsp_fifo_ptrs(void) {
    extern u32 g_gfx_rsp_fifo_base;
    extern u32 g_gfx_rsp_fifo_end;
    extern Task_u1 *g_gfx_main_3d_ostask_ptr;
    extern Task_u1 *g_gfx_overlay_2d_ostask_ptr;
    extern Task_u1 *g_gfx_bg_color_ostask_ptr;
    extern Task_u1 *g_gfx_bg_zbuf_ostask_ptr;

    g_gfx_rsp_fifo_end = g_gfx_rsp_fifo_base + g_gfx_rsp_fifo_size;
    g_gfx_main_3d_ostask_ptr->f28 = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_main_3d_ostask_ptr->f2C = (u64 *)g_gfx_rsp_fifo_end;
    g_gfx_overlay_2d_ostask_ptr->f28 = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_overlay_2d_ostask_ptr->f2C = (u64 *)g_gfx_rsp_fifo_end;
    g_gfx_bg_zbuf_ostask_ptr->f28 = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_bg_zbuf_ostask_ptr->f2C = (u64 *)g_gfx_rsp_fifo_end;
    g_gfx_bg_color_ostask_ptr->f28 = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_bg_color_ostask_ptr->f2C = (u64 *)g_gfx_rsp_fifo_end;
}

void gfx_submit_pak_cmd_read(void) {
    extern void sipak_send_request_msg(Unk25ef0A *);
    extern Unk25ef0A g_gfx_pak_req_msg;

    g_gfx_pak_read_cmd.f8 = 0;
    g_gfx_pak_req_msg.f0 = 2;
    g_gfx_pak_req_msg.f4 = &g_gfx_pak_read_cmd;
    g_gfx_pak_read_cmd.f0 = g_gfx_pak_port_idx;
    sipak_send_request_msg(&g_gfx_pak_req_msg);
}

void gfx_submit_pak_cmd_write(void) {
    extern void sipak_send_request_msg(S_7678 *);
    extern S_7678 g_gfx_pak_req_msg;

    g_gfx_pak_write_cmd.f14 = 0;
    g_gfx_pak_req_msg.f0 = 3;
    g_gfx_pak_req_msg.f4 = &g_gfx_pak_write_cmd;
    g_gfx_pak_write_cmd.f0 = g_gfx_pak_port_idx;
    sipak_send_request_msg(&g_gfx_pak_req_msg);
}

void gfx_config_bg_fade_slot(u16 arg0, u16 arg1, Arg2 *arg2) {
    extern S_buf g_gfx_bg_color_sprite;
    extern S_buf g_gfx_bg_zbuf_sprite;

    S_buf *p;

    if (arg0 != 0) {
        p = &g_gfx_bg_zbuf_sprite;
        g_gfx_bg_alt_tlut_ptr = arg2->f18;
    } else {
        p = &g_gfx_bg_color_sprite;
        g_gfx_bg_color_tlut_ptr = arg2->f18;
        g_gfx_active_bg_img_addr = arg2->f14;
    }
    p->f10 = arg2->f14;
    p->f16 = arg1;
    if (arg1 == 0) {
        p->f17 = 2;
    } else if (arg1 == 2) {
        p->f17 = 1;
    }
    g_gfx_bg_zbuf_sprite.f1E = 0x400;
    g_gfx_bg_color_sprite.f1E = 0x400;
    g_gfx_bg_zbuf_sprite.f1C = 0x400;
    g_gfx_bg_color_sprite.f1C = 0x400;
    g_gfx_bg_zbuf_sprite.f20 = 0;
    g_gfx_bg_color_sprite.f20 = 0;
    g_gfx_bg_zbuf_sprite.f2 = 0x500;
    g_gfx_bg_color_sprite.f2 = 0x500;
    g_gfx_bg_zbuf_sprite.fE = 0x3C0;
    g_gfx_bg_color_sprite.fE = 0x3C0;
    g_gfx_bg_zbuf_sprite.fA = 0x3C0;
    g_gfx_bg_color_sprite.fA = 0x3C0;
    g_gfx_bg_zbuf_sprite.f6 = 0x500;
    g_gfx_bg_color_sprite.f6 = 0x500;
}

void gfx_reset_bg_sprite_format(void) {
    extern S_4eb8 g_gfx_bg_color_sprite;
    extern S_4eb8 g_gfx_bg_zbuf_sprite;

    g_gfx_bg_zbuf_sprite.f17 = 2;
    g_gfx_bg_color_sprite.f17 = 2;
    g_gfx_bg_zbuf_sprite.f16 = 0;
    g_gfx_bg_color_sprite.f16 = 0;
    gfx_init_bg_sprites();
}

void gfx_set_active_bg_image(s32 arg0) {
    extern s32 g_gfx_bg_zbuf_img_ptr;
    extern Unk2607c g_game_state;
    extern s32 g_n64_sched_vi_width;

    g_gfx_active_bg_img_addr = arg0;
    g_gfx_bg_color_img_ptr = arg0 - g_game_state.f21270 * (g_n64_sched_vi_width << 1);
    g_gfx_bg_zbuf_img_ptr = g_gfx_bg_zbuf_scratch_addr;
}
