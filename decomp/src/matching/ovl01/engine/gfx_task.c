/* Merged Pure-C TU: ovl01/game/ovl01_mod_001 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum GfxBgClearMode {
    GFX_BG_MODE_SPRITE_ZBUF       = 0,
    GFX_BG_MODE_SKIP_ZBUF         = 1,
    GFX_BG_MODE_SOLID_FILL        = 2,
    GFX_BG_MODE_CLEAR_ZBUF_SPRITE = 3,
    GFX_BG_MODE_CLEAR_ZBUF_FILL   = 4,
    GFX_BG_MODE_CROSSFADE         = 5
} GfxBgClearMode;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x21270];
    s16 bg_scroll_y;
} BgScrollGameState;
typedef struct {
    u8 pad0[0x10];
    s16 bg_ch0_level;
    u8 pad12[0x82];
    s16 bg_ch3_level;
} ScreenFadeChannels;
typedef struct {
    u8 pad0[0x16];
    u8 img_fmt;
} BgSpriteFormat;
typedef struct {
    u16 v;
} WrapU16;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[8];
    void *ucode;
    u8 pad14[4];
    void *ucode_data;
    u8 pad1c[0x14];
    Gfx *data_ptr;
    s32 data_size;
} Main3dOsTask;
typedef struct {
    u8 pad0[0x10];
    Gfx dl[0x2FFE];
    u8 pad18000[0x200];
    Gfx *dl_head;
} Main3dGameState;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[8];
    void *ucode;
    u8 pad14[4];
    void *ucode_data;
    u8 pad1C[0x14];
    Gfx *data_ptr;
    s32 data_size;
} Overlay2dOsTask;
typedef struct {
    u8 pad0[0x18204];
    Gfx *dl_ovl_a_head;
    Gfx *dl_ovl_b_head;
} Overlay2dGameState;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[0x28];
    Gfx *data_ptr;
    s32 data_size;
} BgZbufOsTask;
typedef struct {
    u32 type;
    u32 flags;
    u64 *ucode_boot;
    u32 ucode_boot_size;
    u64 *ucode;
    u32 ucode_size;
    u64 *ucode_data;
    u32 ucode_data_size;
    u64 *dram_stack;
    u32 dram_stack_size;
    u64 *output_buff;
    u64 *output_buff_size;
    u64 *data_ptr;
    u32 data_size;
    u64 *yield_data_ptr;
    u32 yield_data_size;
} GfxOsTask;
typedef struct {
    s32 type;
    s32 flags;
    void *ucode_boot;
    s32 ucode_boot_size;
    s32 ucode;
    s32 ucode_size;
    s32 ucode_data;
    s32 ucode_data_size;
    void *dram_stack;
    s32 dram_stack_size;
    s32 output_buff;
    s32 output_buff_size;
    void *data_ptr;
    s32 data_size;
    s32 yield_data_ptr;
    s32 yield_data_size;
} Overlay2dTaskInit;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[0x28];
    Gfx *data_ptr;
    s32 data_size;
} BgColorOsTask;
typedef struct {
    s32 type;
    s32 flags;
    void *ucode_boot;
    s32 ucode_boot_size;
    void *ucode;
    s32 ucode_size;
    void *ucode_data;
    s32 ucode_data_size;
    s32 dram_stack;
    s32 dram_stack_size;
    s32 output_buff;
    s32 output_buff_size;
    void *data_ptr;
    s32 data_size;
    s32 yield_data_ptr;
    s32 yield_data_size;
} BgColorTaskInit;
typedef struct {
    s16 image_x;
    s16 image_w;
    s16 frame_x;
    s16 frame_w;
    s16 image_y;
    s16 image_h;
    s16 frame_y;
    s16 frame_h;
    s32 image_ptr;
} BgSpriteObj;
typedef struct {
    u8 pad[0x21270];
    s16 bg_scroll_y;
} BgSpriteGameState;
typedef struct {
    s32 v[10];
} VideoModeRow;
typedef struct VideoModeParams {
    s32 width;
    s32 height;
    s32 crop_left;
    s32 crop_right;
    s32 crop_top;
    s32 crop_bottom;
    s32 hstart_left;
    s32 hstart_right;
    s32 vstart_top;
    s32 vstart_bottom;
} VideoModeParams;
typedef struct {
    s32 width;
    s32 height;
    s32 crop_left;
    s32 crop_right;
    s32 crop_top;
    s32 crop_bottom;
    s32 hstart_left;
    s32 hstart_right;
    s32 vstart_top;
    s32 vstart_bottom;
} VideoModeCustomParams;
typedef struct {
    u8 pad[0x28];
    u64 *output_buff;
    u64 *output_buff_size;
} GfxTaskFifoView;
typedef struct {
    s32 port_idx;
    s32 buf_ptr;
    s32 status;
} PakReadCmdParam;
typedef struct {
    s32 cmd;
    PakReadCmdParam *param;
} PakReadReqMsg;
typedef struct { s32 port_idx; u8 pad[0x10]; s32 status; } PakWriteCmdParam;
typedef struct { s32 cmd; PakWriteCmdParam *param; } PakWriteReqMsg;
typedef struct {
    s16 image_x;
    s16 image_w;
    s16 frame_x;
    s16 frame_w;
    s16 image_y;
    s16 image_h;
    s16 frame_y;
    s16 frame_h;
    s32 image_ptr;
    u8 pad0[2];
    s8 image_fmt;
    s8 image_siz;
    u8 pad1[4];
    s16 scale_w;
    s16 scale_h;
    s32 image_y_orig;
} BgFadeSpriteObj;
typedef struct {
    u8 pad[0x14];
    s32 img_addr;
    s32 tlut_addr;
} BgFadeTexDesc;
typedef struct { u8 pad[0x16]; s8 image_fmt; s8 image_siz; } BgSpriteResetView;
typedef struct {
    u8 pad[0x21270];
    s16 bg_scroll_y;
} BgActiveGameState;

extern u32 g_n64_sched_vi_height;
extern u8 g_bg_clear_mode;
extern u32 g_gfx_zbuf_addr;
extern s32 g_gfx_bg_color_img_ptr;
extern s32 g_gfx_bg_color_tlut_cmd;
extern s32 g_gfx_bg_alt_tlut_cmd;
extern s32 g_gfx_active_bg_img_addr;
extern ScreenFadeChannels g_screen_fade_ctrl;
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
extern PakReadCmdParam g_gfx_pak_read_cmd;
extern PakWriteCmdParam g_gfx_pak_write_cmd;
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
extern void guS2DInitBg(BgSpriteObj *);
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
        case GFX_BG_MODE_SPRITE_ZBUF:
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
        case GFX_BG_MODE_CLEAR_ZBUF_SPRITE:
        case GFX_BG_MODE_CLEAR_ZBUF_FILL:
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
        case GFX_BG_MODE_SKIP_ZBUF:
        case GFX_BG_MODE_SOLID_FILL:
        case GFX_BG_MODE_CROSSFADE:
            break;
    }
    return gdl;
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
Gfx *gfx_draw_bg_color(Gfx *gdl, u32 arg1) {
    extern u32 g_n64_sched_vi_width;
    extern BgSpriteFormat g_gfx_bg_color_sprite;

    extern BgSpriteFormat g_gfx_bg_zbuf_sprite;
    extern BgScrollGameState g_game_state;

    g_gfx_bg_color_img_ptr = g_gfx_active_bg_img_addr - (g_game_state.bg_scroll_y * (s32)(g_n64_sched_vi_width << 1));
    switch (g_bg_clear_mode) {
    case GFX_BG_MODE_SOLID_FILL:
    case GFX_BG_MODE_CLEAR_ZBUF_FILL:
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xFF100000 | ((g_n64_sched_vi_width - 1) & 0xFFF), arg1);
        GBI(gdl++, 0xED000000, (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF));
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, (g_bg_clear_color_rgba5551.v << 16) | g_bg_clear_color_rgba5551.v);
        GBI(gdl++, 0xF6000000 | (((g_n64_sched_vi_width - 1) & 0x3FF) << 14) | (((g_n64_sched_vi_height - 1) & 0x3FF) << 2), 0);
        break;
    case GFX_BG_MODE_SPRITE_ZBUF:
    case GFX_BG_MODE_CLEAR_ZBUF_SPRITE:
        GBI(gdl++, 0xE200001C, 0);
        GBI(gdl++, 0xE3000A01, 0x200000);
        GBI(gdl++, 0x0A000000, (u32)&g_gfx_bg_color_sprite);
        break;
    case GFX_BG_MODE_CROSSFADE:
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
        if (g_screen_fade_ctrl.bg_ch0_level != -32768 && g_screen_fade_ctrl.bg_ch0_level != 32767) {
            if (g_screen_fade_ctrl.bg_ch0_level == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (g_screen_fade_ctrl.bg_ch0_level >> 7)) & 0xFF);
            }
            if (g_gfx_bg_color_sprite.img_fmt == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&g_gfx_bg_color_tlut_cmd);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&g_gfx_bg_color_sprite);
        }
        GBI(gdl++, 0xE7000000, 0);
        if (g_screen_fade_ctrl.bg_ch3_level != -32768 && g_screen_fade_ctrl.bg_ch3_level != 32767) {
            if (g_screen_fade_ctrl.bg_ch3_level == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (g_screen_fade_ctrl.bg_ch3_level >> 7)) & 0xFF);
            }
            if (g_gfx_bg_zbuf_sprite.img_fmt == 2) {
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
    extern Main3dOsTask *g_gfx_main_3d_ostask_ptr;

    extern Main3dGameState g_game_state;
    extern s32 k_gfx_dl_rdp_init_3d;
    extern s32 k_gfx_dl_rsp_init_3d;

    Gfx *g;
    u32 fb;

    g_gfx_main_3d_ostask_ptr->ucode = &k_rsp_ucode_main3d_text;
    g_gfx_main_3d_ostask_ptr->ucode_data = &k_rsp_ucode_main3d_data;
    g = g_gfx_main_3d_ostask_ptr->data_ptr;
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
        Gfx *_g = g_game_state.dl_head++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g_game_state.dl_head++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    g_gfx_main_3d_ostask_ptr->flags = 6;
    g_gfx_main_3d_ostask_ptr->data_size = 0;
}

void gfx_build_overlay_2d_task(void) {
    extern u32 g_n64_sched_vi_width;
    extern Overlay2dOsTask *g_gfx_overlay_2d_ostask_ptr;

    extern Overlay2dGameState g_game_state;
    extern s32 k_gfx_dl_rdp_init_3d;

    Gfx *g;

    g_gfx_overlay_2d_ostask_ptr->ucode = &k_rsp_ucode_overlay2d_text;
    g_gfx_overlay_2d_ostask_ptr->ucode_data = &k_rsp_ucode_overlay2d_data;
    g = g_gfx_overlay_2d_ostask_ptr->data_ptr;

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
        Gfx *_g = g_game_state.dl_ovl_a_head++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_gfx_dl_rdp_init_3d;
    }
    {
        Gfx *_g = g_game_state.dl_ovl_a_head++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & 0xFFF) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g_game_state.dl_ovl_a_head++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&g_gfx_overlay_dl_buf_b;
    }
    {
        Gfx *_g = g_game_state.dl_ovl_b_head++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g_game_state.dl_ovl_b_head++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }

    g_gfx_overlay_2d_ostask_ptr->flags = 6;
    g_gfx_overlay_2d_ostask_ptr->data_size = 0;
}

void gfx_build_bg_zbuf_task(void) {
    extern BgZbufOsTask *g_gfx_bg_zbuf_ostask_ptr;

    extern Gfx k_gfx_dl_rdp_init_3d[];
    extern Gfx k_gfx_dl_rsp_init_3d[];

    Gfx *g = g_gfx_bg_zbuf_ostask_ptr->data_ptr;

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

    g_gfx_bg_zbuf_ostask_ptr->flags = 6;
    g_gfx_bg_zbuf_ostask_ptr->data_size = 0;
}

void gfx_init_main_3d_ostask(GfxOsTask *arg0) {
    extern GfxOsTask *g_gfx_main_3d_ostask_ptr;

    extern u64 *g_gfx_rsp_fifo_base;
    extern u64 g_gfx_rsp_dram_stack[];
    extern u64 *g_gfx_rsp_fifo_end;

    g_gfx_main_3d_ostask_ptr = arg0;
    arg0->type = 1;
    arg0->ucode_boot = (u64 *)k_rsp_boot_ucode_start;
    arg0->ucode_boot_size = (u32)(k_rsp_boot_ucode_end - k_rsp_boot_ucode_start);
    arg0->ucode_size = 0x1000;
    arg0->ucode_data_size = 0x800;
    arg0->dram_stack = g_gfx_rsp_dram_stack;
    arg0->dram_stack_size = 0x400;
    arg0->output_buff = g_gfx_rsp_fifo_base;
    arg0->output_buff_size = g_gfx_rsp_fifo_end;
    arg0->data_ptr = g_gfx_main_3d_dl_buf;
    arg0->yield_data_ptr = NULL;
    arg0->yield_data_size = 0;
}

void gfx_init_overlay_2d_ostask(Overlay2dTaskInit *arg0) {
    extern Overlay2dTaskInit *g_gfx_overlay_2d_ostask_ptr;

    extern s32 g_gfx_rsp_fifo_base;
    extern s32 g_gfx_rsp_dram_stack;
    extern s32 g_gfx_rsp_fifo_end;

    u8 *p = k_rsp_boot_ucode_start;
    g_gfx_overlay_2d_ostask_ptr = arg0;
    arg0->type = 1;
    arg0->ucode_boot_size = k_rsp_boot_ucode_end - p;
    arg0->ucode_size = 0x1000;
    arg0->ucode_data_size = 0x800;
    arg0->dram_stack = &g_gfx_rsp_dram_stack;
    arg0->ucode_boot = p;
    arg0->dram_stack_size = 0x400;
    arg0->output_buff = g_gfx_rsp_fifo_base;
    arg0->output_buff_size = g_gfx_rsp_fifo_end;
    arg0->data_ptr = &g_gfx_overlay_2d_dl_buf;
    arg0->yield_data_ptr = 0;
    arg0->yield_data_size = 0;
}

void gfx_init_bg_zbuf_ostask(GfxOsTask *arg0) {
    extern u64 k_rsp_ucode_main3d_text[];
    extern u64 k_rsp_ucode_main3d_data[];
    extern GfxOsTask *g_gfx_bg_zbuf_ostask_ptr;

    extern u64 *g_gfx_rsp_fifo_base;
    extern u64 *g_gfx_rsp_fifo_end;

    g_gfx_bg_zbuf_ostask_ptr = arg0;
    arg0->type = 1;
    arg0->ucode_boot = (u64 *)k_rsp_boot_ucode_start;
    arg0->ucode_boot_size = (u32)(k_rsp_boot_ucode_end - k_rsp_boot_ucode_start);
    arg0->ucode_size = 0x1000;
    arg0->ucode_data_size = 0x800;
    arg0->ucode = k_rsp_ucode_main3d_text;
    arg0->ucode_data = k_rsp_ucode_main3d_data;
    arg0->dram_stack = NULL;
    arg0->dram_stack_size = 0;
    arg0->output_buff = g_gfx_rsp_fifo_base;
    arg0->output_buff_size = g_gfx_rsp_fifo_end;
    arg0->data_ptr = g_gfx_bg_zbuf_dl_buf;
    arg0->yield_data_ptr = NULL;
    arg0->yield_data_size = 0;
}

void gfx_build_bg_color_task(void) {
    extern BgColorOsTask *g_gfx_bg_color_ostask_ptr;
    extern s32 k_gfx_dl_rdp_init_3d;
    extern s32 k_gfx_dl_rsp_init_3d;
    extern u32 g_gfx_fb_addr_0;
    extern u32 g_gfx_fb_addr_1;
    extern u32 g_n64_sched_vi_width;

    Gfx *g = g_gfx_bg_color_ostask_ptr->data_ptr;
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
    g_gfx_bg_color_ostask_ptr->flags = 6;
    g_gfx_bg_color_ostask_ptr->data_size = 0;
}

void gfx_init_bg_color_ostask(BgColorTaskInit *arg0) {
    extern s32 k_rsp_ucode_main3d_text;
    extern s32 k_rsp_ucode_main3d_data;
    extern s32 g_gfx_rsp_fifo_base;
    extern s32 g_gfx_rsp_fifo_end;
    extern BgColorTaskInit *g_gfx_bg_color_ostask_ptr;

    u8 *p = k_rsp_boot_ucode_start;
    g_gfx_bg_color_ostask_ptr = arg0;
    arg0->type = 1;
    arg0->ucode_boot_size = k_rsp_boot_ucode_end - p;
    arg0->ucode_size = 0x1000;
    arg0->ucode_data_size = 0x800;
    arg0->ucode = &k_rsp_ucode_main3d_text;
    arg0->ucode_boot = p;
    arg0->ucode_data = &k_rsp_ucode_main3d_data;
    arg0->output_buff = g_gfx_rsp_fifo_base;
    arg0->output_buff_size = g_gfx_rsp_fifo_end;
    arg0->dram_stack = 0;
    arg0->dram_stack_size = 0;
    arg0->data_ptr = &g_gfx_bg_color_dl_buf;
    arg0->yield_data_ptr = 0;
    arg0->yield_data_size = 0;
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
    extern BgSpriteObj g_gfx_bg_color_sprite;
    extern BgSpriteObj g_gfx_bg_zbuf_sprite;
    extern BgSpriteGameState g_game_state;

    extern s32 g_n64_sched_vi_width;

    s16 v;

    g_gfx_bg_color_sprite.image_w = 0x800;
    g_gfx_bg_color_sprite.frame_w = 0x800;
    g_gfx_bg_zbuf_sprite.image_w = 0x800;
    g_gfx_bg_zbuf_sprite.frame_w = 0x800;
    g_gfx_bg_zbuf_sprite.image_ptr = g_gfx_bg_zbuf_scratch_addr;
    g_gfx_bg_color_sprite.image_ptr = g_gfx_active_bg_img_addr - (g_game_state.bg_scroll_y * (g_n64_sched_vi_width << 1));
    v = g_gfx_bg_strip_rows_u16 << 2;
    g_gfx_bg_color_sprite.image_h = v;
    g_gfx_bg_color_sprite.frame_h = v;
    g_gfx_bg_zbuf_sprite.image_h = v;
    g_gfx_bg_zbuf_sprite.frame_h = v;
    guS2DInitBg(&g_gfx_bg_color_sprite);
    guS2DInitBg(&g_gfx_bg_zbuf_sprite);
}

s32 gfx_get_video_mode_idx(void) {
    return g_gfx_video_mode_idx;
}

void gfx_apply_video_mode_entry(s32 arg0) {
    extern VideoModeRow g_gfx_video_mode_table[];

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
    extern VideoModeParams g_gfx_video_mode_table[];
    extern u32 g_gfx_fb_width;
    extern u32 g_gfx_fb_height;
    extern u32 g_n64_sched_vi_width;

    u32 area;
    VideoModeParams *p;

    area = g_gfx_fb_width * g_gfx_fb_height;
    while (area < (u32)((g_gfx_video_mode_table[arg0].width - g_gfx_video_mode_table[arg0].crop_right - g_gfx_video_mode_table[arg0].crop_left) *
                        (g_gfx_video_mode_table[arg0].height - g_gfx_video_mode_table[arg0].crop_bottom - g_gfx_video_mode_table[arg0].crop_top))) {
        arg0--;
    }
    g_gfx_video_mode_idx = arg0;
    gfx_apply_video_mode_entry(arg0);
    gfx_cam_update_viewport();
    g_gfx_bg_redraw_flag = 1;
    g_gfx_bg_strip_rows = ((g_n64_sched_vi_width * g_n64_sched_vi_height) + 0x1FF) >> 9;
    gfx_init_bg_sprites();
    g_gfx_saved_video_mode_idx = g_gfx_video_mode_idx;
    g_gfx_vidmode_width = g_gfx_video_mode_table[g_gfx_video_mode_idx].width;
    g_gfx_vidmode_height = g_gfx_video_mode_table[g_gfx_video_mode_idx].height;
    g_gfx_vidmode_crop_left = g_gfx_video_mode_table[g_gfx_video_mode_idx].crop_left;
    g_gfx_vidmode_crop_right = g_gfx_video_mode_table[g_gfx_video_mode_idx].crop_right;
    g_gfx_vidmode_crop_top = g_gfx_video_mode_table[g_gfx_video_mode_idx].crop_top;
    g_gfx_vidmode_crop_bottom = g_gfx_video_mode_table[g_gfx_video_mode_idx].crop_bottom;
    g_gfx_vidmode_hstart_left = g_gfx_video_mode_table[g_gfx_video_mode_idx].hstart_left;
    g_gfx_vidmode_hstart_right = g_gfx_video_mode_table[g_gfx_video_mode_idx].hstart_right;
    g_gfx_vidmode_vstart_top = g_gfx_video_mode_table[g_gfx_video_mode_idx].vstart_top;
    g_gfx_vidmode_vstart_bottom = g_gfx_video_mode_table[g_gfx_video_mode_idx].vstart_bottom;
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
    extern VideoModeCustomParams g_gfx_video_mode_table[];

    VideoModeCustomParams *base = g_gfx_video_mode_table;
    VideoModeCustomParams *temp_v0;

    temp_v0 = &base[g_gfx_video_mode_idx];
    temp_v0->width = g_gfx_vidmode_width;
    temp_v0->height = g_gfx_vidmode_height;
    temp_v0->crop_left = g_gfx_vidmode_crop_left;
    temp_v0->crop_right = g_gfx_vidmode_crop_right;
    temp_v0->crop_top = g_gfx_vidmode_crop_top;
    temp_v0->crop_bottom = g_gfx_vidmode_crop_bottom;
    temp_v0->hstart_left = g_gfx_vidmode_hstart_left;
    temp_v0->hstart_right = g_gfx_vidmode_hstart_right;
    temp_v0->vstart_top = g_gfx_vidmode_vstart_top;
    temp_v0->vstart_bottom = g_gfx_vidmode_vstart_bottom;
    gfx_reload_video_and_bg(base);
}

void gfx_apply_vi_frame_rate(void) {
    n64_sched_set_prof_limit(g_gfx_vi_prof_limit);
}

void gfx_update_rsp_fifo_ptrs(void) {
    extern u32 g_gfx_rsp_fifo_base;
    extern u32 g_gfx_rsp_fifo_end;
    extern GfxTaskFifoView *g_gfx_main_3d_ostask_ptr;
    extern GfxTaskFifoView *g_gfx_overlay_2d_ostask_ptr;
    extern GfxTaskFifoView *g_gfx_bg_color_ostask_ptr;
    extern GfxTaskFifoView *g_gfx_bg_zbuf_ostask_ptr;

    g_gfx_rsp_fifo_end = g_gfx_rsp_fifo_base + g_gfx_rsp_fifo_size;
    g_gfx_main_3d_ostask_ptr->output_buff = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_main_3d_ostask_ptr->output_buff_size = (u64 *)g_gfx_rsp_fifo_end;
    g_gfx_overlay_2d_ostask_ptr->output_buff = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_overlay_2d_ostask_ptr->output_buff_size = (u64 *)g_gfx_rsp_fifo_end;
    g_gfx_bg_zbuf_ostask_ptr->output_buff = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_bg_zbuf_ostask_ptr->output_buff_size = (u64 *)g_gfx_rsp_fifo_end;
    g_gfx_bg_color_ostask_ptr->output_buff = (u64 *)g_gfx_rsp_fifo_base;
    g_gfx_bg_color_ostask_ptr->output_buff_size = (u64 *)g_gfx_rsp_fifo_end;
}

void gfx_submit_pak_cmd_read(void) {
    extern void sipak_send_request_msg(PakReadReqMsg *);
    extern PakReadReqMsg g_gfx_pak_req_msg;

    g_gfx_pak_read_cmd.status = 0;
    g_gfx_pak_req_msg.cmd = 2;
    g_gfx_pak_req_msg.param = &g_gfx_pak_read_cmd;
    g_gfx_pak_read_cmd.port_idx = g_gfx_pak_port_idx;
    sipak_send_request_msg(&g_gfx_pak_req_msg);
}

void gfx_submit_pak_cmd_write(void) {
    extern void sipak_send_request_msg(PakWriteReqMsg *);
    extern PakWriteReqMsg g_gfx_pak_req_msg;

    g_gfx_pak_write_cmd.status = 0;
    g_gfx_pak_req_msg.cmd = 3;
    g_gfx_pak_req_msg.param = &g_gfx_pak_write_cmd;
    g_gfx_pak_write_cmd.port_idx = g_gfx_pak_port_idx;
    sipak_send_request_msg(&g_gfx_pak_req_msg);
}

void gfx_config_bg_fade_slot(u16 arg0, u16 arg1, BgFadeTexDesc *arg2) {
    extern BgFadeSpriteObj g_gfx_bg_color_sprite;
    extern BgFadeSpriteObj g_gfx_bg_zbuf_sprite;

    BgFadeSpriteObj *p;

    if (arg0 != 0) {
        p = &g_gfx_bg_zbuf_sprite;
        g_gfx_bg_alt_tlut_ptr = arg2->tlut_addr;
    } else {
        p = &g_gfx_bg_color_sprite;
        g_gfx_bg_color_tlut_ptr = arg2->tlut_addr;
        g_gfx_active_bg_img_addr = arg2->img_addr;
    }
    p->image_ptr = arg2->img_addr;
    p->image_fmt = arg1;
    if (arg1 == 0) {
        p->image_siz = 2;
    } else if (arg1 == 2) {
        p->image_siz = 1;
    }
    g_gfx_bg_zbuf_sprite.scale_h = 0x400;
    g_gfx_bg_color_sprite.scale_h = 0x400;
    g_gfx_bg_zbuf_sprite.scale_w = 0x400;
    g_gfx_bg_color_sprite.scale_w = 0x400;
    g_gfx_bg_zbuf_sprite.image_y_orig = 0;
    g_gfx_bg_color_sprite.image_y_orig = 0;
    g_gfx_bg_zbuf_sprite.image_w = 0x500;
    g_gfx_bg_color_sprite.image_w = 0x500;
    g_gfx_bg_zbuf_sprite.frame_h = 0x3C0;
    g_gfx_bg_color_sprite.frame_h = 0x3C0;
    g_gfx_bg_zbuf_sprite.image_h = 0x3C0;
    g_gfx_bg_color_sprite.image_h = 0x3C0;
    g_gfx_bg_zbuf_sprite.frame_w = 0x500;
    g_gfx_bg_color_sprite.frame_w = 0x500;
}

void gfx_reset_bg_sprite_format(void) {
    extern BgSpriteResetView g_gfx_bg_color_sprite;
    extern BgSpriteResetView g_gfx_bg_zbuf_sprite;

    g_gfx_bg_zbuf_sprite.image_siz = 2;
    g_gfx_bg_color_sprite.image_siz = 2;
    g_gfx_bg_zbuf_sprite.image_fmt = 0;
    g_gfx_bg_color_sprite.image_fmt = 0;
    gfx_init_bg_sprites();
}

void gfx_set_active_bg_image(s32 arg0) {
    extern s32 g_gfx_bg_zbuf_img_ptr;
    extern BgActiveGameState g_game_state;
    extern s32 g_n64_sched_vi_width;

    g_gfx_active_bg_img_addr = arg0;
    g_gfx_bg_color_img_ptr = arg0 - g_game_state.bg_scroll_y * (g_n64_sched_vi_width << 1);
    g_gfx_bg_zbuf_img_ptr = g_gfx_bg_zbuf_scratch_addr;
}
