/* engine/gfx_task.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

/* N64 F3DEX2 / S2DEX GBI display-list opcodes and render state words */
#define GBI_CMD_S2DEX_LOAD_TXTR_W0       0x05000017
#define GBI_CMD_S2DEX_BG_1CYC_W0         0x09000000
#define GBI_CMD_S2DEX_BG_COPY_W0         0x0A000000
#define GBI_CMD_MOVEWORD_SEG0_W0         0xDB060000
#define GBI_CMD_LOAD_UCODE_W0            0xDD0007FF
#define GBI_CMD_DL_PUSH_W0               0xDE000000
#define GBI_CMD_DL_NOPUSH_W0             0xDE010000
#define GBI_CMD_ENDDL_W0                 0xDF000000
#define GBI_CMD_RDPHALF_1_W0             0xE1000000
#define GBI_CMD_SETOTHERMODE_L_RM        0xE200001C
#define GBI_CMD_SETOTHERMODE_H_CYCLETYPE 0xE3000A01
#define GBI_CMD_SETOTHERMODE_H_TEXTLUT   0xE3001001
#define GBI_CMD_RDPPIPESYNC_W0           0xE7000000
#define GBI_CMD_RDPFULLSYNC_W0           0xE9000000
#define GBI_CMD_SETSCISSOR_W0            0xED000000
#define GBI_CMD_FILLRECT_W0              0xF6000000
#define GBI_CMD_SETFILLCOLOR_W0          0xF7000000
#define GBI_CMD_SETPRIMCOLOR_W0          0xFA000000
#define GBI_CMD_SETCOMBINE_FILL_W0       0xFCFFFFFF
#define GBI_CMD_SETCOMBINE_XFADE_W0      0xFCFF97FF
#define GBI_CMD_SETZIMG_W0               0xFE000000
#define GBI_CMD_SETCIMG_RGBA16_W0        0xFF100000
#define GBI_CMD_SETCIMG_RGBA16_W320      0xFF10013F
#define GBI_CMD_SETCIMG_RGBA16_W512      0xFF1001FF

#define GBI_CYCLE_COPY_W1                0x00200000
#define GBI_CYCLE_FILL_W1                0x00300000
#define GBI_TEXTLUT_RGBA16_W1            0x00008000
#define GBI_COMBINE_FILL_W1              0xFFFE793C
#define GBI_COMBINE_XFADE_W1             0xFF2CFE7F
#define GBI_RM_NOOP_FILL_W1              0x0F0A4000
#define GBI_RM_XLU_SURF_W1               0x00504240
#define GBI_ZBUF_CLEAR_INIT_COLOR        0xFFFDFFFD
#define GBI_ZBUF_CLEAR_BG_COLOR          0xFFFCFFFC
#define GBI_SCISSOR_320X240_W1           0x005003C0
#define GBI_SCISSOR_W512_HI              0x00800000
#define GBI_SCISSOR_COORD_MASK           0x0FFF
#define GBI_FILLRECT_COORD_MASK          0x03FF

/* Crossfade, image format, RSP OSTask, arena, S2DEX, and Controller Pak constants */
#define GFX_FADE_MIN_LEVEL               (-32768)
#define GFX_FADE_MAX_LEVEL               32767
#define GFX_FADE_FULL_OPAQUE_LEVEL       (-256)
#define GFX_FADE_MAX_ALPHA               0xFE
#define GFX_IMG_FMT_RGBA                 0
#define GFX_IMG_FMT_CI                   2
#define GFX_IMG_SIZ_8B                   1
#define GFX_IMG_SIZ_16B                  2

#define GFX_OSTASK_TYPE_GFX              1
#define GFX_OSTASK_FLAGS_DEFAULT         6
#define RSP_UCODE_TEXT_SIZE              0x1000
#define RSP_UCODE_DATA_SIZE              0x0800
#define RSP_DRAM_STACK_SIZE              0x0400

#define GFX_INIT_VIDEO_MODE_IDX          12
#define GFX_RSP_FIFO_INIT_SIZE           0x3A98
#define GFX_ARENA_ROOM_SCRATCH_SIZE      0xAF800
#define GFX_ARENA_ASSET_WORK_SIZE        0x5C000
#define S2DEX_BG_STRIP_WIDTH_Q10_2       0x0800
#define S2DEX_BG_STRIP_ROUND_MASK        0x01FF
#define S2DEX_SCALE_UNITY_Q5_10          0x0400
#define S2DEX_SCREEN_W_Q10_2             0x0500
#define S2DEX_SCREEN_H_Q10_2             0x03C0
#define SIPAK_CMD_READ                   2
#define SIPAK_CMD_WRITE                  3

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
    F5_PTR_CELL(void) ucode;
    u8 pad14[4];
    F5_PTR_CELL(void) ucode_data;
    u8 pad1c[0x14];
    F5_PTR_CELL(Gfx) data_ptr;
    s32 data_size;
} Main3dOsTask;
typedef struct {
    u8 pad0[0x10];
    Gfx dl[0x2FFE];
    u8 pad18000[0x200];
    F5_PTR_CELL(Gfx) dl_head;
} Main3dGameState;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[8];
    F5_PTR_CELL(void) ucode;
    u8 pad14[4];
    F5_PTR_CELL(void) ucode_data;
    u8 pad1C[0x14];
    F5_PTR_CELL(Gfx) data_ptr;
    s32 data_size;
} Overlay2dOsTask;
typedef struct {
    u8 pad0[0x18204];
    F5_PTR_CELL(Gfx) dl_ovl_a_head;
    F5_PTR_CELL(Gfx) dl_ovl_b_head;
} Overlay2dGameState;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[0x28];
    F5_PTR_CELL(Gfx) data_ptr;
    s32 data_size;
} BgZbufOsTask;
typedef struct {
    u32 type;
    u32 flags;
    F5_PTR_CELL(u64) ucode_boot;
    u32 ucode_boot_size;
    F5_PTR_CELL(u64) ucode;
    u32 ucode_size;
    F5_PTR_CELL(u64) ucode_data;
    u32 ucode_data_size;
    F5_PTR_CELL(u64) dram_stack;
    u32 dram_stack_size;
    F5_PTR_CELL(u64) output_buff;
    F5_PTR_CELL(u64) output_buff_size;
    F5_PTR_CELL(u64) data_ptr;
    u32 data_size;
    F5_PTR_CELL(u64) yield_data_ptr;
    u32 yield_data_size;
} GfxOsTask;
typedef struct {
    s32 type;
    s32 flags;
    F5_PTR_CELL(void) ucode_boot;
    s32 ucode_boot_size;
    s32 ucode;
    s32 ucode_size;
    s32 ucode_data;
    s32 ucode_data_size;
    F5_PTR_CELL(void) dram_stack;
    s32 dram_stack_size;
    s32 output_buff;
    s32 output_buff_size;
    F5_PTR_CELL(void) data_ptr;
    s32 data_size;
    s32 yield_data_ptr;
    s32 yield_data_size;
} Overlay2dTaskInit;
typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad08[0x28];
    F5_PTR_CELL(Gfx) data_ptr;
    s32 data_size;
} BgColorOsTask;
typedef struct {
    s32 type;
    s32 flags;
    F5_PTR_CELL(void) ucode_boot;
    s32 ucode_boot_size;
    F5_PTR_CELL(void) ucode;
    s32 ucode_size;
    F5_PTR_CELL(void) ucode_data;
    s32 ucode_data_size;
    s32 dram_stack;
    s32 dram_stack_size;
    s32 output_buff;
    s32 output_buff_size;
    F5_PTR_CELL(void) data_ptr;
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
    F5_PTR_CELL(u64) output_buff;
    F5_PTR_CELL(u64) output_buff_size;
} GfxTaskFifoView;
typedef struct {
    s32 port_idx;
    s32 buf_ptr;
    s32 status;
} PakReadCmdParam;
typedef struct {
    s32 cmd;
    F5_PTR_CELL(PakReadCmdParam) param;
} PakReadReqMsg;
typedef struct { s32 port_idx; u8 pad[0x10]; s32 status; } PakWriteCmdParam;
typedef struct { s32 cmd; F5_PTR_CELL(PakWriteCmdParam) param; } PakWriteReqMsg;
typedef struct { s32 cmd; F5_PTR_CELL(void) param; } PakReqMsg;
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
extern u8 g_game_state[];
extern u32 g_n64_sched_vi_width;
extern u32 g_gfx_fb_addr_0;
extern u32 g_gfx_fb_addr_1;
extern u32 g_gfx_fb_width;
extern u32 g_gfx_fb_height;
extern u32 g_gfx_bg_zbuf_img_ptr[1];
extern BgFadeSpriteObj g_gfx_bg_color_sprite;
extern BgFadeSpriteObj g_gfx_bg_zbuf_sprite;
extern u64 k_rsp_ucode_main3d_text[];
extern u64 k_rsp_ucode_main3d_data[];
extern Gfx k_gfx_dl_rdp_init_3d[];
extern Gfx k_gfx_dl_rsp_init_3d[];
extern F5_PTR_CELL(GfxOsTask) g_gfx_main_3d_ostask_ptr;
extern F5_PTR_CELL(GfxOsTask) g_gfx_overlay_2d_ostask_ptr;
extern F5_PTR_CELL(GfxOsTask) g_gfx_bg_zbuf_ostask_ptr;
extern F5_PTR_CELL(GfxOsTask) g_gfx_bg_color_ostask_ptr;
extern u32 g_gfx_rsp_fifo_base;
extern u32 g_gfx_rsp_fifo_end;
extern u64 g_gfx_rsp_dram_stack[];
extern VideoModeParams g_gfx_video_mode_table[];
extern PakReqMsg g_gfx_pak_req_msg;

extern void rom_archive_init(void);
extern void n64_sched_apply_vi_features(void);
extern void osViBlack(s32);
extern void arena_set_align_mode(s32);
extern void *arena_malloc_wrap(s32);
extern void t64rq_init_bucket_pool(void);
extern void *arena_alloc_intsafe(s32);
extern s32 pad_ring_init_all(s32);
extern void *arena_alloc_top_down(s32);
extern void guS2DInitBg(BgSpriteObj *);
extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gfx_cam_update_viewport(void);
extern void main_queue_bg_image(s32);
extern void main_request_bg_zbuf_clear(void);
extern void n64_sched_set_prof_limit(s32);
extern void main_queue_video_mode(s32);
extern void sipak_send_request_msg(void *);
void gfx_set_video_mode(s32 mode_idx);

Gfx *gfx_clear_framebuffers(Gfx *gdl) {
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W0 | ((g_gfx_fb_width - 1) & GBI_SCISSOR_COORD_MASK);
        _g->w1 = g_gfx_fb_addr_0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_gfx_fb_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_gfx_fb_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETOTHERMODE_H_CYCLETYPE;
        _g->w1 = GBI_CYCLE_FILL_W1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETCOMBINE_FILL_W0;
        _g->w1 = GBI_COMBINE_FILL_W1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETOTHERMODE_L_RM;
        _g->w1 = GBI_RM_NOOP_FILL_W1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETFILLCOLOR_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_FILLRECT_W0 | (((g_gfx_fb_width - 1) & GBI_FILLRECT_COORD_MASK) << 14) | (((g_gfx_fb_height - 1) & GBI_FILLRECT_COORD_MASK) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W0 | ((g_gfx_fb_width - 1) & GBI_SCISSOR_COORD_MASK);
        _g->w1 = g_gfx_fb_addr_1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_FILLRECT_W0 | (((g_gfx_fb_width - 1) & GBI_FILLRECT_COORD_MASK) << 14) | (((g_gfx_fb_height - 1) & GBI_FILLRECT_COORD_MASK) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    return gdl;
}

Gfx *gfx_clear_zbuffer(Gfx *g) {
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W0 | ((g_n64_sched_vi_width - 1) & GBI_SCISSOR_COORD_MASK);
        _g->w1 = g_gfx_bg_zbuf_img_ptr[0];
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETOTHERMODE_H_CYCLETYPE;
        _g->w1 = GBI_CYCLE_FILL_W1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCOMBINE_FILL_W0;
        _g->w1 = GBI_COMBINE_FILL_W1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETOTHERMODE_L_RM;
        _g->w1 = GBI_RM_NOOP_FILL_W1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETFILLCOLOR_W0;
        _g->w1 = GBI_ZBUF_CLEAR_INIT_COLOR;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_FILLRECT_W0 | (((g_n64_sched_vi_width - 1) & GBI_FILLRECT_COORD_MASK) << 14) | (((g_n64_sched_vi_height - 1) & GBI_FILLRECT_COORD_MASK) << 2);
        _g->w1 = 0;
    }
    return g;
}

Gfx *gfx_draw_bg_zbuffer(Gfx *gdl) {
    switch (g_bg_clear_mode) {
        case GFX_BG_MODE_SPRITE_ZBUF:
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETOTHERMODE_H_TEXTLUT;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETOTHERMODE_L_RM;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETOTHERMODE_H_CYCLETYPE;
                _g->w1 = GBI_CYCLE_COPY_W1;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_S2DEX_BG_COPY_W0;
                _g->w1 = F5_PTR_ADDR(&g_gfx_bg_zbuf_sprite);
            }
            break;
        case GFX_BG_MODE_CLEAR_ZBUF_SPRITE:
        case GFX_BG_MODE_CLEAR_ZBUF_FILL:
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETCIMG_RGBA16_W0 | ((g_n64_sched_vi_width - 1) & GBI_SCISSOR_COORD_MASK);
                _g->w1 = g_gfx_zbuf_addr;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETSCISSOR_W0;
                _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) |
                         ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETOTHERMODE_H_CYCLETYPE;
                _g->w1 = GBI_CYCLE_FILL_W1;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETCOMBINE_FILL_W0;
                _g->w1 = GBI_COMBINE_FILL_W1;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETOTHERMODE_L_RM;
                _g->w1 = GBI_RM_NOOP_FILL_W1;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_SETFILLCOLOR_W0;
                _g->w1 = GBI_ZBUF_CLEAR_BG_COLOR;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = GBI_CMD_FILLRECT_W0 | (((g_n64_sched_vi_width - 1) & GBI_FILLRECT_COORD_MASK) << 14) |
                         (((g_n64_sched_vi_height - 1) & GBI_FILLRECT_COORD_MASK) << 2);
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
Gfx *gfx_draw_bg_color(Gfx *gdl, u32 fb_addr) {
    g_gfx_bg_color_img_ptr = g_gfx_active_bg_img_addr - (((BgScrollGameState *)g_game_state)->bg_scroll_y * (s32)(g_n64_sched_vi_width << 1));
    switch (g_bg_clear_mode) {
    case GFX_BG_MODE_SOLID_FILL:
    case GFX_BG_MODE_CLEAR_ZBUF_FILL:
        GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
        GBI(gdl++, GBI_CMD_SETCIMG_RGBA16_W0 | ((g_n64_sched_vi_width - 1) & GBI_SCISSOR_COORD_MASK), fb_addr);
        GBI(gdl++, GBI_CMD_SETSCISSOR_W0, (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK));
        GBI(gdl++, GBI_CMD_SETOTHERMODE_H_CYCLETYPE, GBI_CYCLE_FILL_W1);
        GBI(gdl++, GBI_CMD_SETCOMBINE_FILL_W0, GBI_COMBINE_FILL_W1);
        GBI(gdl++, GBI_CMD_SETOTHERMODE_L_RM, GBI_RM_NOOP_FILL_W1);
        GBI(gdl++, GBI_CMD_SETFILLCOLOR_W0, (g_bg_clear_color_rgba5551.v << 16) | g_bg_clear_color_rgba5551.v);
        GBI(gdl++, GBI_CMD_FILLRECT_W0 | (((g_n64_sched_vi_width - 1) & GBI_FILLRECT_COORD_MASK) << 14) | (((g_n64_sched_vi_height - 1) & GBI_FILLRECT_COORD_MASK) << 2), 0);
        break;
    case GFX_BG_MODE_SPRITE_ZBUF:
    case GFX_BG_MODE_CLEAR_ZBUF_SPRITE:
        GBI(gdl++, GBI_CMD_SETOTHERMODE_L_RM, 0);
        GBI(gdl++, GBI_CMD_SETOTHERMODE_H_CYCLETYPE, GBI_CYCLE_COPY_W1);
        GBI(gdl++, GBI_CMD_S2DEX_BG_COPY_W0, F5_PTR_ADDR(&g_gfx_bg_color_sprite));
        break;
    case GFX_BG_MODE_CROSSFADE:
        GBI(gdl++, GBI_CMD_SETSCISSOR_W0, GBI_SCISSOR_320X240_W1);
        GBI(gdl++, GBI_CMD_SETCIMG_RGBA16_W320, fb_addr);
        GBI(gdl++, GBI_CMD_SETOTHERMODE_H_CYCLETYPE, GBI_CYCLE_FILL_W1);
        GBI(gdl++, GBI_CMD_SETCOMBINE_FILL_W0, GBI_COMBINE_FILL_W1);
        GBI(gdl++, GBI_CMD_SETOTHERMODE_L_RM, GBI_RM_NOOP_FILL_W1);
        GBI(gdl++, GBI_CMD_SETFILLCOLOR_W0, 0);
        GBI(gdl++, GBI_CMD_FILLRECT_W0 | (((g_n64_sched_vi_width - 1) & GBI_FILLRECT_COORD_MASK) << 14) | (((g_n64_sched_vi_height - 1) & GBI_FILLRECT_COORD_MASK) << 2), 0);
        GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
        GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
        GBI(gdl++, GBI_CMD_SETOTHERMODE_L_RM, GBI_RM_XLU_SURF_W1);
        GBI(gdl++, GBI_CMD_SETCOMBINE_XFADE_W0, GBI_COMBINE_XFADE_W1);
        GBI(gdl++, GBI_CMD_SETOTHERMODE_H_CYCLETYPE, 0);
        if (g_screen_fade_ctrl.bg_ch0_level != GFX_FADE_MIN_LEVEL && g_screen_fade_ctrl.bg_ch0_level != GFX_FADE_MAX_LEVEL) {
            if (g_screen_fade_ctrl.bg_ch0_level == GFX_FADE_FULL_OPAQUE_LEVEL) {
                GBI(gdl++, GBI_CMD_SETPRIMCOLOR_W0, GFX_FADE_MAX_ALPHA);
            } else {
                GBI(gdl++, GBI_CMD_SETPRIMCOLOR_W0, (GFX_FADE_MAX_ALPHA - (g_screen_fade_ctrl.bg_ch0_level >> 7)) & BYTE_MASK);
            }
            if (((BgSpriteFormat *)&g_gfx_bg_color_sprite)->img_fmt == GFX_IMG_FMT_CI) {
                GBI(gdl++, GBI_CMD_SETOTHERMODE_H_TEXTLUT, GBI_TEXTLUT_RGBA16_W1);
                GBI(gdl++, GBI_CMD_S2DEX_LOAD_TXTR_W0, F5_PTR_ADDR(&g_gfx_bg_color_tlut_cmd));
                GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
            }
            GBI(gdl++, GBI_CMD_S2DEX_BG_1CYC_W0, F5_PTR_ADDR(&g_gfx_bg_color_sprite));
        }
        GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
        if (g_screen_fade_ctrl.bg_ch3_level != GFX_FADE_MIN_LEVEL && g_screen_fade_ctrl.bg_ch3_level != GFX_FADE_MAX_LEVEL) {
            if (g_screen_fade_ctrl.bg_ch3_level == GFX_FADE_FULL_OPAQUE_LEVEL) {
                GBI(gdl++, GBI_CMD_SETPRIMCOLOR_W0, GFX_FADE_MAX_ALPHA);
            } else {
                GBI(gdl++, GBI_CMD_SETPRIMCOLOR_W0, (GFX_FADE_MAX_ALPHA - (g_screen_fade_ctrl.bg_ch3_level >> 7)) & BYTE_MASK);
            }
            if (((BgSpriteFormat *)&g_gfx_bg_zbuf_sprite)->img_fmt == GFX_IMG_FMT_CI) {
                GBI(gdl++, GBI_CMD_SETOTHERMODE_H_TEXTLUT, GBI_TEXTLUT_RGBA16_W1);
                GBI(gdl++, GBI_CMD_S2DEX_LOAD_TXTR_W0, F5_PTR_ADDR(&g_gfx_bg_alt_tlut_cmd));
                GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
            }
            GBI(gdl++, GBI_CMD_S2DEX_BG_1CYC_W0, F5_PTR_ADDR(&g_gfx_bg_zbuf_sprite));
        }
        GBI(gdl++, GBI_CMD_RDPPIPESYNC_W0, 0);
        break;
    }
    return gdl;
}

void gfx_build_main_3d_task(void) {
    Gfx *g;
    u32 fb;

    F5_PTR_SET(F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->ucode, u64, k_rsp_ucode_main3d_text);
    F5_PTR_SET(F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->ucode_data, u64, k_rsp_ucode_main3d_data);
    g = (Gfx *)F5_PTR_GET(F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->data_ptr, u64);
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_MOVEWORD_SEG0_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rdp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rsp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W512;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = GBI_SCISSOR_W512_HI | ((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    if (g_gfx_bg_redraw_flag != 0) {
        g = gfx_draw_bg_zbuffer(g);
        {
            Gfx *_g = g++;
            _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
            _g->w1 = 0;
        }
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W512;
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_0 : g_gfx_fb_addr_1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = GBI_SCISSOR_W512_HI | ((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    if (g_gfx_bg_redraw_flag != 0 || g_bg_clear_mode == GFX_BG_MODE_SOLID_FILL || g_bg_clear_mode == GFX_BG_MODE_CLEAR_ZBUF_SPRITE) {
        if (g_gfx_cur_fb_idx == 0) {
            fb = g_gfx_fb_addr_1;
        } else {
            fb = g_gfx_fb_addr_0;
        }
        g = gfx_draw_bg_color(g, fb);
        {
            Gfx *_g = g++;
            _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
            _g->w1 = 0;
        }
        g_gfx_bg_redraw_flag = 0;
        g_gfx_bg_clear_pending = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W0 | ((g_n64_sched_vi_width - 1) & GBI_SCISSOR_COORD_MASK);
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_0 : g_gfx_fb_addr_1;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_RDPHALF_1_W0;
        _g->w1 = F5_PTR_ADDR(&k_rsp_ucode_overlay2d_data_phys);
        _g = g++;
        _g->w0 = GBI_CMD_LOAD_UCODE_W0;
        _g->w1 = F5_PTR_ADDR(&k_rsp_ucode_overlay2d_text_phys);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_MOVEWORD_SEG0_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rdp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETZIMG_W0;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_NOPUSH_W0;
        _g->w1 = F5_PTR_ADDR(((Main3dGameState *)g_game_state)->dl);
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Main3dGameState *)g_game_state)->dl_head, Gfx);
        _g->w0 = GBI_CMD_RDPFULLSYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Main3dGameState *)g_game_state)->dl_head, Gfx);
        _g->w0 = GBI_CMD_ENDDL_W0;
        _g->w1 = 0;
    }
    F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->flags = GFX_OSTASK_FLAGS_DEFAULT;
    F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->data_size = 0;
}

void gfx_build_overlay_2d_task(void) {
    Gfx *g;

    F5_PTR_SET(F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->ucode, u64, (u64 *)&k_rsp_ucode_overlay2d_text);
    F5_PTR_SET(F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->ucode_data, u64, (u64 *)&k_rsp_ucode_overlay2d_data);
    g = (Gfx *)F5_PTR_GET(F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->data_ptr, u64);

    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_MOVEWORD_SEG0_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(&k_gfx_dl_rdp_init_2d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETZIMG_W0;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_NOPUSH_W0;
        _g->w1 = F5_PTR_ADDR(&g_gfx_overlay_dl_buf_a);
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Overlay2dGameState *)g_game_state)->dl_ovl_a_head, Gfx);
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rdp_init_3d);
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Overlay2dGameState *)g_game_state)->dl_ovl_a_head, Gfx);
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Overlay2dGameState *)g_game_state)->dl_ovl_a_head, Gfx);
        _g->w0 = GBI_CMD_DL_NOPUSH_W0;
        _g->w1 = F5_PTR_ADDR(&g_gfx_overlay_dl_buf_b);
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Overlay2dGameState *)g_game_state)->dl_ovl_b_head, Gfx);
        _g->w0 = GBI_CMD_RDPFULLSYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = F5_PTR_POSTINC(((Overlay2dGameState *)g_game_state)->dl_ovl_b_head, Gfx);
        _g->w0 = GBI_CMD_ENDDL_W0;
        _g->w1 = 0;
    }

    F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->flags = GFX_OSTASK_FLAGS_DEFAULT;
    F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->data_size = 0;
}

void gfx_build_bg_zbuf_task(void) {
    Gfx *g = (Gfx *)F5_PTR_GET(F5_PTR_GET(g_gfx_bg_zbuf_ostask_ptr, GfxOsTask)->data_ptr, u64);

    {
        Gfx *_g = g;
        _g->w0 = GBI_CMD_MOVEWORD_SEG0_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rdp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rsp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W512;
        _g->w1 = g_gfx_zbuf_addr;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & GBI_SCISSOR_COORD_MASK) | GBI_SCISSOR_W512_HI);
    }

    if (g_fmvplay_display_mode == 0) {
        g = gfx_draw_bg_zbuffer(g);
    }

    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_RDPFULLSYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_ENDDL_W0;
        _g->w1 = 0;
    }

    F5_PTR_GET(g_gfx_bg_zbuf_ostask_ptr, GfxOsTask)->flags = GFX_OSTASK_FLAGS_DEFAULT;
    F5_PTR_GET(g_gfx_bg_zbuf_ostask_ptr, GfxOsTask)->data_size = 0;
}

void gfx_init_main_3d_ostask(GfxOsTask *task) {
    F5_PTR_SET(g_gfx_main_3d_ostask_ptr, GfxOsTask, task);
    task->type = GFX_OSTASK_TYPE_GFX;
    F5_PTR_SET(task->ucode_boot, u64, (u64 *)k_rsp_boot_ucode_start);
    task->ucode_boot_size = (u32)(k_rsp_boot_ucode_end - k_rsp_boot_ucode_start);
    task->ucode_size = RSP_UCODE_TEXT_SIZE;
    task->ucode_data_size = RSP_UCODE_DATA_SIZE;
    F5_PTR_SET(task->dram_stack, u64, g_gfx_rsp_dram_stack);
    task->dram_stack_size = RSP_DRAM_STACK_SIZE;
    F5_PTR_SET(task->output_buff, u64, F5_PTR(u64, g_gfx_rsp_fifo_base));
    F5_PTR_SET(task->output_buff_size, u64, F5_PTR(u64, g_gfx_rsp_fifo_end));
    F5_PTR_SET(task->data_ptr, u64, g_gfx_main_3d_dl_buf);
    F5_PTR_SET(task->yield_data_ptr, u64, NULL);
    task->yield_data_size = 0;
}

void gfx_init_overlay_2d_ostask(Overlay2dTaskInit *task) {
    u8 *p = k_rsp_boot_ucode_start;
    F5_PTR_SET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask, (GfxOsTask *)task);
    task->type = GFX_OSTASK_TYPE_GFX;
    task->ucode_boot_size = k_rsp_boot_ucode_end - p;
    task->ucode_size = RSP_UCODE_TEXT_SIZE;
    task->ucode_data_size = RSP_UCODE_DATA_SIZE;
    F5_PTR_SET(task->dram_stack, void, g_gfx_rsp_dram_stack);
    F5_PTR_SET(task->ucode_boot, void, p);
    task->dram_stack_size = RSP_DRAM_STACK_SIZE;
    task->output_buff = g_gfx_rsp_fifo_base;
    task->output_buff_size = g_gfx_rsp_fifo_end;
    F5_PTR_SET(task->data_ptr, void, &g_gfx_overlay_2d_dl_buf);
    task->yield_data_ptr = 0;
    task->yield_data_size = 0;
}

void gfx_init_bg_zbuf_ostask(GfxOsTask *task) {
    F5_PTR_SET(g_gfx_bg_zbuf_ostask_ptr, GfxOsTask, task);
    task->type = GFX_OSTASK_TYPE_GFX;
    F5_PTR_SET(task->ucode_boot, u64, (u64 *)k_rsp_boot_ucode_start);
    task->ucode_boot_size = (u32)(k_rsp_boot_ucode_end - k_rsp_boot_ucode_start);
    task->ucode_size = RSP_UCODE_TEXT_SIZE;
    task->ucode_data_size = RSP_UCODE_DATA_SIZE;
    F5_PTR_SET(task->ucode, u64, k_rsp_ucode_main3d_text);
    F5_PTR_SET(task->ucode_data, u64, k_rsp_ucode_main3d_data);
    F5_PTR_SET(task->dram_stack, u64, NULL);
    task->dram_stack_size = 0;
    F5_PTR_SET(task->output_buff, u64, F5_PTR(u64, g_gfx_rsp_fifo_base));
    F5_PTR_SET(task->output_buff_size, u64, F5_PTR(u64, g_gfx_rsp_fifo_end));
    F5_PTR_SET(task->data_ptr, u64, g_gfx_bg_zbuf_dl_buf);
    F5_PTR_SET(task->yield_data_ptr, u64, NULL);
    task->yield_data_size = 0;
}

void gfx_build_bg_color_task(void) {
    Gfx *g = (Gfx *)F5_PTR_GET(F5_PTR_GET(g_gfx_bg_color_ostask_ptr, GfxOsTask)->data_ptr, u64);
    u32 fb;

    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_MOVEWORD_SEG0_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rdp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_DL_PUSH_W0;
        _g->w1 = F5_PTR_ADDR(k_gfx_dl_rsp_init_3d);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W512;
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_1 : g_gfx_fb_addr_0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = GBI_SCISSOR_W512_HI | ((s32)((f32)g_gfx_bg_strip_rows * 4.0f) & GBI_SCISSOR_COORD_MASK);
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
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETSCISSOR_W0;
        _g->w1 = (((s32)((f32)g_n64_sched_vi_width * 4.0f) & GBI_SCISSOR_COORD_MASK) << 12) | ((s32)((f32)g_n64_sched_vi_height * 4.0f) & GBI_SCISSOR_COORD_MASK);
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_SETCIMG_RGBA16_W0 | ((g_n64_sched_vi_width - 1) & GBI_SCISSOR_COORD_MASK);
        _g->w1 = g_gfx_cur_fb_idx ? g_gfx_fb_addr_1 : g_gfx_fb_addr_0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_RDPFULLSYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = GBI_CMD_ENDDL_W0;
        _g->w1 = 0;
    }
    F5_PTR_GET(g_gfx_bg_color_ostask_ptr, GfxOsTask)->flags = GFX_OSTASK_FLAGS_DEFAULT;
    F5_PTR_GET(g_gfx_bg_color_ostask_ptr, GfxOsTask)->data_size = 0;
}

void gfx_init_bg_color_ostask(BgColorTaskInit *task) {
    u8 *p = k_rsp_boot_ucode_start;
    F5_PTR_SET(g_gfx_bg_color_ostask_ptr, GfxOsTask, (GfxOsTask *)task);
    task->type = GFX_OSTASK_TYPE_GFX;
    task->ucode_boot_size = k_rsp_boot_ucode_end - p;
    task->ucode_size = RSP_UCODE_TEXT_SIZE;
    task->ucode_data_size = RSP_UCODE_DATA_SIZE;
    F5_PTR_SET(task->ucode, void, k_rsp_ucode_main3d_text);
    F5_PTR_SET(task->ucode_boot, void, p);
    F5_PTR_SET(task->ucode_data, void, k_rsp_ucode_main3d_data);
    task->output_buff = g_gfx_rsp_fifo_base;
    task->output_buff_size = g_gfx_rsp_fifo_end;
    task->dram_stack = 0;
    task->dram_stack_size = 0;
    F5_PTR_SET(task->data_ptr, void, &g_gfx_bg_color_dl_buf);
    task->yield_data_ptr = 0;
    task->yield_data_size = 0;
}

void gfx_task_system_init(GfxOsTask *main_3d_task, Overlay2dTaskInit *overlay_2d_task, GfxOsTask *bg_zbuf_task, BgColorTaskInit *bg_color_task) {
    s32 i;
    s16 *p;
    s32 tmp;

    rom_archive_init();
    main_queue_video_mode(GFX_INIT_VIDEO_MODE_IDX);
    g_main_queued_video_mode = -1;
    g_gfx_active_bg_img_addr = g_gfx_bg_color_buf_0;
    gfx_set_video_mode(GFX_INIT_VIDEO_MODE_IDX);
    n64_sched_apply_vi_features();
    osViBlack(1);

    i = g_gfx_fb_width * g_gfx_fb_height * 2;
    if (g_gfx_fb_addr_0 > g_gfx_fb_addr_1) p = F5_PTR(s16, g_gfx_fb_addr_1); else p = F5_PTR(s16, g_gfx_fb_addr_0);
    while (--i != -1) {
        *p++ = 0;
    }

    arena_set_align_mode(3);
    tmp = F5_PTR_ADDR(arena_malloc_wrap(GFX_RSP_FIFO_INIT_SIZE));
    g_gfx_rsp_fifo_base = tmp;
    g_gfx_rsp_fifo_end = tmp + GFX_RSP_FIFO_INIT_SIZE;
    arena_set_align_mode(1);
    gfx_init_main_3d_ostask(main_3d_task);
    gfx_init_overlay_2d_ostask(overlay_2d_task);
    gfx_init_bg_zbuf_ostask(bg_zbuf_task);
    gfx_init_bg_color_ostask(bg_color_task);
    t64rq_init_bucket_pool();
    g_pad_ring_mgr = pad_ring_init_all(F5_PTR_ADDR(arena_alloc_intsafe(1)));
    arena_set_align_mode(3);
    g_arena_room_scratch_buf = F5_PTR_ADDR(arena_alloc_top_down(GFX_ARENA_ROOM_SCRATCH_SIZE));
    g_arena_asset_work_buf = F5_PTR_ADDR(arena_alloc_top_down(GFX_ARENA_ASSET_WORK_SIZE));
    arena_set_align_mode(1);
}

void gfx_init_bg_sprites(void) {
    s16 v;

    g_gfx_bg_color_sprite.image_w = S2DEX_BG_STRIP_WIDTH_Q10_2;
    g_gfx_bg_color_sprite.frame_w = S2DEX_BG_STRIP_WIDTH_Q10_2;
    g_gfx_bg_zbuf_sprite.image_w = S2DEX_BG_STRIP_WIDTH_Q10_2;
    g_gfx_bg_zbuf_sprite.frame_w = S2DEX_BG_STRIP_WIDTH_Q10_2;
    g_gfx_bg_zbuf_sprite.image_ptr = g_gfx_bg_zbuf_scratch_addr;
    g_gfx_bg_color_sprite.image_ptr = g_gfx_active_bg_img_addr - (((BgSpriteGameState *)g_game_state)->bg_scroll_y * (s32)(g_n64_sched_vi_width << 1));
    v = g_gfx_bg_strip_rows_u16 << 2;
    g_gfx_bg_color_sprite.image_h = v;
    g_gfx_bg_color_sprite.frame_h = v;
    g_gfx_bg_zbuf_sprite.image_h = v;
    g_gfx_bg_zbuf_sprite.frame_h = v;
    guS2DInitBg((BgSpriteObj *)&g_gfx_bg_color_sprite);
    guS2DInitBg((BgSpriteObj *)&g_gfx_bg_zbuf_sprite);
}

s32 gfx_get_video_mode_idx(void) {
    return g_gfx_video_mode_idx;
}

void gfx_apply_video_mode_entry(s32 mode_idx) {
    n64_sched_vi_configure_mode(
        g_gfx_video_mode_table[mode_idx].width,
        g_gfx_video_mode_table[mode_idx].height,
        g_gfx_video_mode_table[mode_idx].crop_left,
        g_gfx_video_mode_table[mode_idx].crop_right,
        g_gfx_video_mode_table[mode_idx].crop_top,
        g_gfx_video_mode_table[mode_idx].crop_bottom,
        g_gfx_video_mode_table[mode_idx].hstart_left,
        g_gfx_video_mode_table[mode_idx].hstart_right,
        g_gfx_video_mode_table[mode_idx].vstart_top,
        g_gfx_video_mode_table[mode_idx].vstart_bottom,
        g_gfx_vi_aa_mode,
        g_gfx_vi_filter_mode
    );
}

void gfx_set_video_mode(s32 mode_idx) {
    u32 area;
    VideoModeParams *p;

    area = g_gfx_fb_width * g_gfx_fb_height;
    while (area < (u32)((g_gfx_video_mode_table[mode_idx].width - g_gfx_video_mode_table[mode_idx].crop_right - g_gfx_video_mode_table[mode_idx].crop_left) *
                        (g_gfx_video_mode_table[mode_idx].height - g_gfx_video_mode_table[mode_idx].crop_bottom - g_gfx_video_mode_table[mode_idx].crop_top))) {
        mode_idx--;
    }
    g_gfx_video_mode_idx = mode_idx;
    gfx_apply_video_mode_entry(mode_idx);
    gfx_cam_update_viewport();
    g_gfx_bg_redraw_flag = 1;
    g_gfx_bg_strip_rows = ((g_n64_sched_vi_width * g_n64_sched_vi_height) + S2DEX_BG_STRIP_ROUND_MASK) >> 9;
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

void gfx_reload_video_and_bg(void *unused_param) {
    main_queue_video_mode(g_gfx_saved_video_mode_idx);
    main_queue_bg_image(g_main_active_bg_id);
    main_request_bg_zbuf_clear();
}

void gfx_commit_custom_video_mode(void) {
    VideoModeParams *base = g_gfx_video_mode_table;
    VideoModeParams *entry;

    entry = &base[g_gfx_video_mode_idx];
    entry->width = g_gfx_vidmode_width;
    entry->height = g_gfx_vidmode_height;
    entry->crop_left = g_gfx_vidmode_crop_left;
    entry->crop_right = g_gfx_vidmode_crop_right;
    entry->crop_top = g_gfx_vidmode_crop_top;
    entry->crop_bottom = g_gfx_vidmode_crop_bottom;
    entry->hstart_left = g_gfx_vidmode_hstart_left;
    entry->hstart_right = g_gfx_vidmode_hstart_right;
    entry->vstart_top = g_gfx_vidmode_vstart_top;
    entry->vstart_bottom = g_gfx_vidmode_vstart_bottom;
    gfx_reload_video_and_bg(base);
}

void gfx_apply_vi_frame_rate(void) {
    n64_sched_set_prof_limit(g_gfx_vi_prof_limit);
}

void gfx_update_rsp_fifo_ptrs(void) {
    g_gfx_rsp_fifo_end = g_gfx_rsp_fifo_base + g_gfx_rsp_fifo_size;
    F5_PTR_SET(F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->output_buff, u64, F5_PTR(u64, g_gfx_rsp_fifo_base));
    F5_PTR_SET(F5_PTR_GET(g_gfx_main_3d_ostask_ptr, GfxOsTask)->output_buff_size, u64, F5_PTR(u64, g_gfx_rsp_fifo_end));
    F5_PTR_SET(F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->output_buff, u64, F5_PTR(u64, g_gfx_rsp_fifo_base));
    F5_PTR_SET(F5_PTR_GET(g_gfx_overlay_2d_ostask_ptr, GfxOsTask)->output_buff_size, u64, F5_PTR(u64, g_gfx_rsp_fifo_end));
    F5_PTR_SET(F5_PTR_GET(g_gfx_bg_zbuf_ostask_ptr, GfxOsTask)->output_buff, u64, F5_PTR(u64, g_gfx_rsp_fifo_base));
    F5_PTR_SET(F5_PTR_GET(g_gfx_bg_zbuf_ostask_ptr, GfxOsTask)->output_buff_size, u64, F5_PTR(u64, g_gfx_rsp_fifo_end));
    F5_PTR_SET(F5_PTR_GET(g_gfx_bg_color_ostask_ptr, GfxOsTask)->output_buff, u64, F5_PTR(u64, g_gfx_rsp_fifo_base));
    F5_PTR_SET(F5_PTR_GET(g_gfx_bg_color_ostask_ptr, GfxOsTask)->output_buff_size, u64, F5_PTR(u64, g_gfx_rsp_fifo_end));
}

void gfx_submit_pak_cmd_read(void) {
    g_gfx_pak_read_cmd.status = 0;
    g_gfx_pak_req_msg.cmd = SIPAK_CMD_READ;
    F5_PTR_SET(g_gfx_pak_req_msg.param, void, &g_gfx_pak_read_cmd);
    g_gfx_pak_read_cmd.port_idx = g_gfx_pak_port_idx;
    sipak_send_request_msg(&g_gfx_pak_req_msg);
}

void gfx_submit_pak_cmd_write(void) {
    g_gfx_pak_write_cmd.status = 0;
    g_gfx_pak_req_msg.cmd = SIPAK_CMD_WRITE;
    F5_PTR_SET(g_gfx_pak_req_msg.param, void, &g_gfx_pak_write_cmd);
    g_gfx_pak_write_cmd.port_idx = g_gfx_pak_port_idx;
    sipak_send_request_msg(&g_gfx_pak_req_msg);
}

void gfx_config_bg_fade_slot(u16 use_alt_slot, u16 img_fmt, BgFadeTexDesc *tex_desc) {
    BgFadeSpriteObj *p;

    if (use_alt_slot != 0) {
        p = &g_gfx_bg_zbuf_sprite;
        g_gfx_bg_alt_tlut_ptr = tex_desc->tlut_addr;
    } else {
        p = &g_gfx_bg_color_sprite;
        g_gfx_bg_color_tlut_ptr = tex_desc->tlut_addr;
        g_gfx_active_bg_img_addr = tex_desc->img_addr;
    }
    p->image_ptr = tex_desc->img_addr;
    p->image_fmt = img_fmt;
    if (img_fmt == GFX_IMG_FMT_RGBA) {
        p->image_siz = GFX_IMG_SIZ_16B;
    } else if (img_fmt == GFX_IMG_FMT_CI) {
        p->image_siz = GFX_IMG_SIZ_8B;
    }
    g_gfx_bg_zbuf_sprite.scale_h = S2DEX_SCALE_UNITY_Q5_10;
    g_gfx_bg_color_sprite.scale_h = S2DEX_SCALE_UNITY_Q5_10;
    g_gfx_bg_zbuf_sprite.scale_w = S2DEX_SCALE_UNITY_Q5_10;
    g_gfx_bg_color_sprite.scale_w = S2DEX_SCALE_UNITY_Q5_10;
    g_gfx_bg_zbuf_sprite.image_y_orig = 0;
    g_gfx_bg_color_sprite.image_y_orig = 0;
    g_gfx_bg_zbuf_sprite.image_w = S2DEX_SCREEN_W_Q10_2;
    g_gfx_bg_color_sprite.image_w = S2DEX_SCREEN_W_Q10_2;
    g_gfx_bg_zbuf_sprite.frame_h = S2DEX_SCREEN_H_Q10_2;
    g_gfx_bg_color_sprite.frame_h = S2DEX_SCREEN_H_Q10_2;
    g_gfx_bg_zbuf_sprite.image_h = S2DEX_SCREEN_H_Q10_2;
    g_gfx_bg_color_sprite.image_h = S2DEX_SCREEN_H_Q10_2;
    g_gfx_bg_zbuf_sprite.frame_w = S2DEX_SCREEN_W_Q10_2;
    g_gfx_bg_color_sprite.frame_w = S2DEX_SCREEN_W_Q10_2;
}

void gfx_reset_bg_sprite_format(void) {
    g_gfx_bg_zbuf_sprite.image_siz = GFX_IMG_SIZ_16B;
    g_gfx_bg_color_sprite.image_siz = GFX_IMG_SIZ_16B;
    g_gfx_bg_zbuf_sprite.image_fmt = GFX_IMG_FMT_RGBA;
    g_gfx_bg_color_sprite.image_fmt = GFX_IMG_FMT_RGBA;
    gfx_init_bg_sprites();
}

void gfx_set_active_bg_image(s32 img_addr) {
    g_gfx_active_bg_img_addr = img_addr;
    g_gfx_bg_color_img_ptr = img_addr - ((BgActiveGameState *)g_game_state)->bg_scroll_y * (s32)(g_n64_sched_vi_width << 1);
    g_gfx_bg_zbuf_img_ptr[0] = g_gfx_bg_zbuf_scratch_addr;
}
