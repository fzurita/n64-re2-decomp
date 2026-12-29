/* game/sys/fmv_rsp_video.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define FMVRSP_PHYS_ADDR_MASK        0x0FFFFFFF
#define FMVRSP_YUV_DMA_CTRL_4ROWS    0x3000
#define FMVRSP_YUV_DMA_CTRL_2ROWS    0x1000
#define FMVRSP_YUV_COEFF_0           0xB3755B69
#define FMVRSP_YUV_COEFF_1           0x2C0DE2D1
#define FMVRSP_YUV_COEFF_2           0x950B1000
#define FMVRSP_YUV_COEFF_3           0x02000080
#define FMVRSP_YUV_COEFF_4           0x40007C00
#define FMVRSP_YUV_COEFF_5           0x00017F80

#define FMVRSP_BLEND_DMEM_SLICE_U    0x800U
#define FMVRSP_BLEND_MASK_0          0xF80007C0
#define FMVRSP_BLEND_MASK_1          0x003E0001
#define FMVRSP_BLEND_MASK_2          0x80000800
#define FMVRSP_BLEND_MASK_3          0x00400002
#define FMVRSP_PARAMS_CACHE_BYTES    0x80

#define FMVRSP_SCALE_CONST_0         0xFFFF7FFF
#define FMVRSP_SCALE_CONST_1         0x00030004
#define FMVRSP_SCALE_CONST_2         0x000100F8
#define FMVRSP_SCALE_CONST_3         0x40000008
#define FMVRSP_SCALE_CONST_4         0x00800007
#define FMVRSP_SCALE_CONST_5         0x800000FF
#define FMVRSP_ASSET_KEY_FLAG        0x03C00000
#define FMVRSP_CUT_SLOTS_PER_ROOM    16
#define FMVRSP_FIXED16_SCALE_D       65536.0
#define FMVRSP_FIXED16_INT_MASK      0xFFFF0000
#define FMVRSP_SCALE_SLICE_COUNT     6
#define FMVRSP_SCALE_SLICE_COUNT_D   6.0

#define FMVRSP_JOB_YUV2RGB           1
#define FMVRSP_JOB_SCALE_BLIT        2
#define FMVRSP_JOB_FB_BLEND          4

enum FmvRspPixelFormat {
    FMVRSP_FMT_RGBA16 = 0,
    FMVRSP_FMT_RGBA32 = 1
};

typedef struct {
    u32 w[16];
} RspTaskBlock;
typedef struct {
    s32 y_addr;
    s32 u_addr;
    s32 v_addr;
    s32 fb_addr;
    u32 src_width;
    u32 src_height;
    u32 rows_per_slice;
    u32 slice_count;
    u32 dma_ctrl;
    u32 dst_stride;
    u8 pad28[0x18];
    u32 coeff_0;
    u32 coeff_1;
    u32 coeff_2;
    u32 coeff_3;
    u32 coeff_4;
    u32 coeff_5;
} FmvRspYuv2RgbParams;
typedef struct {
    s32 y_addr;
    s32 u_addr;
    s32 v_addr;
    s32 fb_addr;
} FmvRspYuvPlanes;
typedef struct {
    u32 pad0[2];
    u32 src_slice_bytes;
    u32 lines_per_slice;
    u32 slice_count;
    u32 rem_lines;
    u32 dma_ctrl;
    u32 dst_slice_bytes;
    u32 mask_0;
    u32 mask_1;
    u32 mask_2;
    u32 mask_3;
} FmvRspFbBlendParams;
typedef struct {
    s32 w[16];
} RspTaskBlockSigned;
typedef struct {
    u8 pad0[0x215F8];
    s16 stage_no;
    s16 room_no;
    s16 cut_no;
} GameState;
typedef struct {
    u32 src_addr;
    u32 dst_addr;
    u32 dst_width;
    u32 slice_height;
    u32 x_step;
    u32 y_step;
    u32 dst_pitch;
    u32 lut_addr;
    u32 src_x_acc;
    u32 src_y_acc;
    u32 reserved_28;
    u32 reserved_2c;
    u32 reserved_30;
    u32 reserved_34;
    u32 reserved_38;
    u32 reserved_3c;
    u32 rsp_const_0;
    u32 rsp_const_1;
    u32 rsp_const_2;
    u32 rsp_const_3;
    u32 rsp_const_4;
    u32 rsp_const_5;
    u32 x_step_8;
    u32 y_step_copy;
    u32 asset_key;
} FmvRspScaleBlitParams;

extern RspTaskBlock k_fmvrsp_yuv2rgb_16_task_tpl;
extern RspTaskBlock k_fmvrsp_yuv2rgb_32_task_tpl;
extern RspTaskBlockSigned k_fmvrsp_fb_blend_16_task_tpl;
extern RspTaskBlockSigned k_fmvrsp_fb_blend_32_task_tpl;
extern GameState g_game_state;
extern s32 k_fmvrsp_scale_blit_task_tpl;
extern s32 k_fmvrsp_scale_blit_lut;
extern FmvRspScaleBlitParams g_fmvrsp_scale_blit_params;
extern FmvRspYuv2RgbParams g_fmvrsp_yuv2rgb_params;
extern u32 g_fmvrsp_fb_center_offset;
extern RspTaskBlock g_fmvrsp_yuv2rgb_task;
extern FmvRspFbBlendParams g_fmvrsp_fb_blend_params;
extern RspTaskBlockSigned g_fmvrsp_fb_blend_task;
extern volatile s32 g_fmvplay_rsp_job_kind[1];

extern void osWritebackDCacheAll(void);
extern void n64_sched_submit_custom_task(void *, s32);
extern void osWritebackDCache(void *, s32);
extern u32 asset_tag_lookup_key(s32);

void fmvrsp_config_yuv2rgb(u32 src_width, u32 src_height, u32 fb_width, u32 fb_height, s32 pixel_fmt) {
    switch (pixel_fmt) {
        case FMVRSP_FMT_RGBA16:
            g_fmvrsp_yuv2rgb_params.rows_per_slice = 4;
            g_fmvrsp_yuv2rgb_params.slice_count = src_height / g_fmvrsp_yuv2rgb_params.rows_per_slice;
            g_fmvrsp_yuv2rgb_params.src_width = src_width;
            g_fmvrsp_yuv2rgb_params.src_height = src_height;
            {
                u32 t = ((fb_width - src_width) << 21) | FMVRSP_YUV_DMA_CTRL_4ROWS;
                g_fmvrsp_yuv2rgb_params.dma_ctrl = t | (src_width * 2 - 1);
            }
            g_fmvrsp_yuv2rgb_params.dst_stride = fb_width << 3;
            g_fmvrsp_yuv2rgb_params.coeff_0 = FMVRSP_YUV_COEFF_0;
            g_fmvrsp_yuv2rgb_params.coeff_1 = FMVRSP_YUV_COEFF_1;
            g_fmvrsp_yuv2rgb_params.coeff_2 = FMVRSP_YUV_COEFF_2;
            g_fmvrsp_yuv2rgb_params.coeff_3 = FMVRSP_YUV_COEFF_3;
            g_fmvrsp_yuv2rgb_params.coeff_4 = FMVRSP_YUV_COEFF_4;
            g_fmvrsp_yuv2rgb_params.coeff_5 = FMVRSP_YUV_COEFF_5;
            g_fmvrsp_fb_center_offset = (((fb_height - src_height) >> 1) * fb_width + ((fb_width - src_width) >> 1)) * 2;
            g_fmvrsp_yuv2rgb_task = k_fmvrsp_yuv2rgb_16_task_tpl;
            break;
        case FMVRSP_FMT_RGBA32:
            g_fmvrsp_yuv2rgb_params.rows_per_slice = 2;
            g_fmvrsp_yuv2rgb_params.slice_count = src_height / g_fmvrsp_yuv2rgb_params.rows_per_slice;
            g_fmvrsp_yuv2rgb_params.src_width = src_width;
            g_fmvrsp_yuv2rgb_params.src_height = src_height;
            {
                u32 t = ((fb_width - src_width) << 22) | FMVRSP_YUV_DMA_CTRL_2ROWS;
                g_fmvrsp_yuv2rgb_params.dma_ctrl = t | (src_width * 4 - 1);
            }
            g_fmvrsp_yuv2rgb_params.dst_stride = fb_width << 3;
            g_fmvrsp_yuv2rgb_params.coeff_0 = FMVRSP_YUV_COEFF_0;
            g_fmvrsp_yuv2rgb_params.coeff_1 = FMVRSP_YUV_COEFF_1;
            g_fmvrsp_yuv2rgb_params.coeff_2 = FMVRSP_YUV_COEFF_2;
            g_fmvrsp_yuv2rgb_params.coeff_3 = FMVRSP_YUV_COEFF_3;
            g_fmvrsp_yuv2rgb_params.coeff_4 = FMVRSP_YUV_COEFF_4;
            g_fmvrsp_yuv2rgb_params.coeff_5 = FMVRSP_YUV_COEFF_5;
            g_fmvrsp_fb_center_offset = (((fb_height - src_height) >> 1) * fb_width + ((fb_width - src_width) >> 1)) * 4;
            g_fmvrsp_yuv2rgb_task = k_fmvrsp_yuv2rgb_32_task_tpl;
            break;
    }
}

void fmvrsp_dispatch_yuv2rgb(FmvRspYuvPlanes *planes, s32 fb_addr) {
    g_fmvrsp_yuv2rgb_params.y_addr = planes->y_addr & FMVRSP_PHYS_ADDR_MASK;
    g_fmvplay_rsp_job_kind[0] = FMVRSP_JOB_YUV2RGB;
    g_fmvrsp_yuv2rgb_params.u_addr = planes->u_addr & FMVRSP_PHYS_ADDR_MASK;
    g_fmvrsp_yuv2rgb_params.v_addr = planes->v_addr & FMVRSP_PHYS_ADDR_MASK;
    g_fmvrsp_yuv2rgb_params.fb_addr = (fb_addr + g_fmvrsp_fb_center_offset) & FMVRSP_PHYS_ADDR_MASK;
    osWritebackDCacheAll();
    n64_sched_submit_custom_task(&g_fmvrsp_yuv2rgb_task, 0);
}

s32 fmvrsp_config_fb_blend(u32 src_width, u32 src_height, u32 fb_width, s32 fb_height, s32 pixel_fmt) {
    u32 lines;
    u32 q;
    u32 rem;

    switch (pixel_fmt) {
    case FMVRSP_FMT_RGBA16: {
        u32 stride;
        u32 line_bytes;
        stride = src_width * 2;
        lines = FMVRSP_BLEND_DMEM_SLICE_U / stride;
        q = src_height / lines;
        g_fmvrsp_fb_blend_params.lines_per_slice = lines;
        g_fmvrsp_fb_blend_params.slice_count = q;
        rem = src_height - q * lines;
        g_fmvrsp_fb_blend_params.rem_lines = rem;
        g_fmvrsp_fb_blend_params.dma_ctrl = ((fb_width - src_width) << 21) | (stride - 1);
        g_fmvrsp_fb_blend_params.mask_0 = FMVRSP_BLEND_MASK_0;
        g_fmvrsp_fb_blend_params.mask_1 = FMVRSP_BLEND_MASK_1;
        g_fmvrsp_fb_blend_params.mask_2 = FMVRSP_BLEND_MASK_2;
        g_fmvrsp_fb_blend_params.mask_3 = FMVRSP_BLEND_MASK_3;
        line_bytes = lines * 2;
        g_fmvrsp_fb_blend_params.src_slice_bytes = src_width * line_bytes;
        g_fmvrsp_fb_blend_params.dst_slice_bytes = fb_width * line_bytes;
        g_fmvrsp_fb_blend_task = k_fmvrsp_fb_blend_16_task_tpl;
        return rem;
    }
    case FMVRSP_FMT_RGBA32: {
        u32 stride;
        u32 line_bytes;
        stride = src_width * 4;
        lines = FMVRSP_BLEND_DMEM_SLICE_U / stride;
        q = src_height / lines;
        g_fmvrsp_fb_blend_params.lines_per_slice = lines;
        g_fmvrsp_fb_blend_params.slice_count = q;
        rem = src_height - q * lines;
        g_fmvrsp_fb_blend_params.rem_lines = rem;
        g_fmvrsp_fb_blend_params.dma_ctrl = ((fb_width - src_width) << 22) | (stride - 1);
        g_fmvrsp_fb_blend_params.mask_0 = FMVRSP_BLEND_MASK_0;
        g_fmvrsp_fb_blend_params.mask_1 = FMVRSP_BLEND_MASK_1;
        g_fmvrsp_fb_blend_params.mask_2 = FMVRSP_BLEND_MASK_2;
        g_fmvrsp_fb_blend_params.mask_3 = FMVRSP_BLEND_MASK_3;
        line_bytes = lines * 4;
        g_fmvrsp_fb_blend_params.src_slice_bytes = src_width * line_bytes;
        g_fmvrsp_fb_blend_params.dst_slice_bytes = fb_width * line_bytes;
        g_fmvrsp_fb_blend_task = k_fmvrsp_fb_blend_32_task_tpl;
        return rem;
    }
    default:
        return 1;
    }
}

void fmvrsp_dispatch_fb_blend(s32 src_fb_addr, s32 dst_fb_addr) {
    ((s32 *)&g_fmvrsp_fb_blend_params)[0] = (src_fb_addr + g_fmvrsp_fb_center_offset) & FMVRSP_PHYS_ADDR_MASK;
    ((s32 *)&g_fmvrsp_fb_blend_params)[1] = (dst_fb_addr + g_fmvrsp_fb_center_offset) & FMVRSP_PHYS_ADDR_MASK;
    osWritebackDCache(&g_fmvrsp_fb_blend_params, FMVRSP_PARAMS_CACHE_BYTES);
    g_fmvplay_rsp_job_kind[0] = FMVRSP_JOB_FB_BLEND;
    n64_sched_submit_custom_task(&g_fmvrsp_fb_blend_task, 0);
}

void fmvrsp_dispatch_scale_blit(u32 src_addr, u32 dst_addr, u32 src_width, u32 src_height, u32 dst_width, u32 dst_height, s32 dst_stride) {
    u32 x_step;
    u32 y_step;
    u32 slice_step;
    u32 frac_step;
    u32 whole_step;
    u32 frac_acc;
    u32 i;
    u32 h;

    x_step = (u32)((((f32)src_width * FMVRSP_FIXED16_SCALE_D) / (f32)dst_width) + 1.0);
    y_step = (u32)((((f32)(src_height - 1) * FMVRSP_FIXED16_SCALE_D) / (f32)dst_height) + 1.0);

    g_fmvrsp_scale_blit_params.src_addr = src_addr & FMVRSP_PHYS_ADDR_MASK;
    g_fmvrsp_scale_blit_params.dst_addr = dst_addr & FMVRSP_PHYS_ADDR_MASK;
    g_fmvrsp_scale_blit_params.dst_width = dst_width;
    g_fmvrsp_scale_blit_params.x_step = x_step;
    g_fmvrsp_scale_blit_params.y_step = y_step;
    g_fmvrsp_scale_blit_params.dst_pitch = dst_stride * 2;
    g_fmvrsp_scale_blit_params.src_x_acc = 0;
    g_fmvrsp_scale_blit_params.src_y_acc = 0;
    g_fmvrsp_scale_blit_params.rsp_const_0 = FMVRSP_SCALE_CONST_0;
    g_fmvrsp_scale_blit_params.rsp_const_1 = FMVRSP_SCALE_CONST_1;
    g_fmvrsp_scale_blit_params.rsp_const_2 = FMVRSP_SCALE_CONST_2;
    g_fmvrsp_scale_blit_params.rsp_const_3 = FMVRSP_SCALE_CONST_3;
    g_fmvrsp_scale_blit_params.rsp_const_4 = FMVRSP_SCALE_CONST_4;
    g_fmvrsp_scale_blit_params.rsp_const_5 = FMVRSP_SCALE_CONST_5;
    g_fmvrsp_scale_blit_params.lut_addr = F5_PTR_ADDR(&k_fmvrsp_scale_blit_lut) & FMVRSP_PHYS_ADDR_MASK;
    g_fmvrsp_scale_blit_params.x_step_8 = x_step * 8;
    g_fmvrsp_scale_blit_params.y_step_copy = y_step;
    g_fmvrsp_scale_blit_params.asset_key = asset_tag_lookup_key(((g_game_state.stage_no + 1) << 12) + (g_game_state.room_no * FMVRSP_CUT_SLOTS_PER_ROOM) + g_game_state.cut_no) | FMVRSP_ASSET_KEY_FLAG;
    osWritebackDCacheAll();

    slice_step = (u32)((((f32)dst_height * FMVRSP_FIXED16_SCALE_D) / FMVRSP_SCALE_SLICE_COUNT_D) + 1.0);
    frac_step = slice_step & HALFWORD_MASK;
    whole_step = slice_step >> 16;
    frac_acc = 0;
    for (i = 0; i < FMVRSP_SCALE_SLICE_COUNT; i++) {
        frac_acc += frac_step;
        h = whole_step;
        if (frac_acc & FMVRSP_FIXED16_INT_MASK) {
            frac_acc &= HALFWORD_MASK;
            h++;
        }
        g_fmvrsp_scale_blit_params.slice_height = h;
        osWritebackDCache(&g_fmvrsp_scale_blit_params, FMVRSP_PARAMS_CACHE_BYTES);
        g_fmvplay_rsp_job_kind[0] = FMVRSP_JOB_SCALE_BLIT;
        n64_sched_submit_custom_task(&k_fmvrsp_scale_blit_task_tpl, 1);
        while (g_fmvplay_rsp_job_kind[0] != 0) {
        }
        g_fmvrsp_scale_blit_params.dst_addr += dst_stride * (s32)(h << 1);
        g_fmvrsp_scale_blit_params.src_y_acc += h * y_step;
    }
}
