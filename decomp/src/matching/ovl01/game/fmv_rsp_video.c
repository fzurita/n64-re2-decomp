/* Merged Pure-C TU: ovl01/game/ovl01_mod_194 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 w[16];
} Blk64;
typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u8 pad28[0x18];
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
} S_134298;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} S9ec1c;
typedef struct {
    u32 pad0[2];
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
} S_80134318;
typedef struct {
    s32 w[16];
} S_64;
typedef struct {
    u8 pad0[0x215F8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} Sys9EF50;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5C;
    u32 f60;
} Dma9EF50;

extern Blk64 k_fmvrsp_yuv2rgb_16_task_tpl;
extern Blk64 k_fmvrsp_yuv2rgb_32_task_tpl;
extern S_64 k_fmvrsp_fb_blend_16_task_tpl;
extern S_64 k_fmvrsp_fb_blend_32_task_tpl;
extern Sys9EF50 g_game_state;
extern s32 k_fmvrsp_scale_blit_task_tpl;
extern s32 k_fmvrsp_scale_blit_lut;
extern Dma9EF50 g_fmvrsp_scale_blit_params;

extern void osWritebackDCacheAll(void);
extern void n64_sched_submit_custom_task(void *, s32);
extern void osWritebackDCache(void *, s32);
extern u32 asset_tag_lookup_key(s32);

void fmvrsp_config_yuv2rgb(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    extern S_134298 g_fmvrsp_yuv2rgb_params;
    extern u32 g_fmvrsp_fb_center_offset;
    extern Blk64 g_fmvrsp_yuv2rgb_task;

    switch (arg4) {
        case 0:
            g_fmvrsp_yuv2rgb_params.f18 = 4;
            g_fmvrsp_yuv2rgb_params.f1C = arg1 / g_fmvrsp_yuv2rgb_params.f18;
            g_fmvrsp_yuv2rgb_params.f10 = arg0;
            g_fmvrsp_yuv2rgb_params.f14 = arg1;
            {
                u32 t = ((arg2 - arg0) << 21) | 0x3000;
                g_fmvrsp_yuv2rgb_params.f20 = t | (arg0 * 2 - 1);
            }
            g_fmvrsp_yuv2rgb_params.f24 = arg2 << 3;
            g_fmvrsp_yuv2rgb_params.f40 = 0xB3755B69;
            g_fmvrsp_yuv2rgb_params.f44 = 0x2C0DE2D1;
            g_fmvrsp_yuv2rgb_params.f48 = 0x950B1000;
            g_fmvrsp_yuv2rgb_params.f4C = 0x02000080;
            g_fmvrsp_yuv2rgb_params.f50 = 0x40007C00;
            g_fmvrsp_yuv2rgb_params.f54 = 0x00017F80;
            g_fmvrsp_fb_center_offset = (((arg3 - arg1) >> 1) * arg2 + ((arg2 - arg0) >> 1)) * 2;
            g_fmvrsp_yuv2rgb_task = k_fmvrsp_yuv2rgb_16_task_tpl;
            break;
        case 1:
            g_fmvrsp_yuv2rgb_params.f18 = 2;
            g_fmvrsp_yuv2rgb_params.f1C = arg1 / g_fmvrsp_yuv2rgb_params.f18;
            g_fmvrsp_yuv2rgb_params.f10 = arg0;
            g_fmvrsp_yuv2rgb_params.f14 = arg1;
            {
                u32 t = ((arg2 - arg0) << 22) | 0x1000;
                g_fmvrsp_yuv2rgb_params.f20 = t | (arg0 * 4 - 1);
            }
            g_fmvrsp_yuv2rgb_params.f24 = arg2 << 3;
            g_fmvrsp_yuv2rgb_params.f40 = 0xB3755B69;
            g_fmvrsp_yuv2rgb_params.f44 = 0x2C0DE2D1;
            g_fmvrsp_yuv2rgb_params.f48 = 0x950B1000;
            g_fmvrsp_yuv2rgb_params.f4C = 0x02000080;
            g_fmvrsp_yuv2rgb_params.f50 = 0x40007C00;
            g_fmvrsp_yuv2rgb_params.f54 = 0x00017F80;
            g_fmvrsp_fb_center_offset = (((arg3 - arg1) >> 1) * arg2 + ((arg2 - arg0) >> 1)) * 4;
            g_fmvrsp_yuv2rgb_task = k_fmvrsp_yuv2rgb_32_task_tpl;
            break;
    }
}

void fmvrsp_dispatch_yuv2rgb(S9ec1c *arg0, s32 arg1) {
    extern s32 g_fmvplay_rsp_job_kind[1];

    extern S9ec1c g_fmvrsp_yuv2rgb_params;
    extern s32 g_fmvrsp_fb_center_offset;
    extern s32 g_fmvrsp_yuv2rgb_task;

    g_fmvrsp_yuv2rgb_params.f00 = arg0->f00 & 0x0FFFFFFF;
    g_fmvplay_rsp_job_kind[0] = 1;
    g_fmvrsp_yuv2rgb_params.f04 = arg0->f04 & 0x0FFFFFFF;
    g_fmvrsp_yuv2rgb_params.f08 = arg0->f08 & 0x0FFFFFFF;
    g_fmvrsp_yuv2rgb_params.f0c = (arg1 + g_fmvrsp_fb_center_offset) & 0x0FFFFFFF;
    osWritebackDCacheAll();
    n64_sched_submit_custom_task(&g_fmvrsp_yuv2rgb_task, 0);
}

s32 fmvrsp_config_fb_blend(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    extern S_80134318 g_fmvrsp_fb_blend_params;
    extern S_64 g_fmvrsp_fb_blend_task;

    u32 lines;
    u32 q;
    u32 rem;

    switch (arg4) {
    case 0: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 2;
        lines = 0x800U / stride;
        q = arg1 / lines;
        g_fmvrsp_fb_blend_params.fC = lines;
        g_fmvrsp_fb_blend_params.f10 = q;
        rem = arg1 - q * lines;
        g_fmvrsp_fb_blend_params.f14 = rem;
        g_fmvrsp_fb_blend_params.f18 = ((arg2 - arg0) << 21) | (stride - 1);
        g_fmvrsp_fb_blend_params.f20 = 0xF80007C0;
        g_fmvrsp_fb_blend_params.f24 = 0x003E0001;
        g_fmvrsp_fb_blend_params.f28 = 0x80000800;
        g_fmvrsp_fb_blend_params.f2C = 0x00400002;
        line_bytes = lines * 2;
        g_fmvrsp_fb_blend_params.f8 = arg0 * line_bytes;
        g_fmvrsp_fb_blend_params.f1C = arg2 * line_bytes;
        g_fmvrsp_fb_blend_task = k_fmvrsp_fb_blend_16_task_tpl;
        return rem;
    }
    case 1: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 4;
        lines = 0x800U / stride;
        q = arg1 / lines;
        g_fmvrsp_fb_blend_params.fC = lines;
        g_fmvrsp_fb_blend_params.f10 = q;
        rem = arg1 - q * lines;
        g_fmvrsp_fb_blend_params.f14 = rem;
        g_fmvrsp_fb_blend_params.f18 = ((arg2 - arg0) << 22) | (stride - 1);
        g_fmvrsp_fb_blend_params.f20 = 0xF80007C0;
        g_fmvrsp_fb_blend_params.f24 = 0x003E0001;
        g_fmvrsp_fb_blend_params.f28 = 0x80000800;
        g_fmvrsp_fb_blend_params.f2C = 0x00400002;
        line_bytes = lines * 4;
        g_fmvrsp_fb_blend_params.f8 = arg0 * line_bytes;
        g_fmvrsp_fb_blend_params.f1C = arg2 * line_bytes;
        g_fmvrsp_fb_blend_task = k_fmvrsp_fb_blend_32_task_tpl;
        return rem;
    }
    default:
        return 1;
    }
}

void fmvrsp_dispatch_fb_blend(s32 arg0, s32 arg1) {
    extern s32 g_fmvrsp_fb_blend_params[];
    extern s32 g_fmvrsp_fb_center_offset;
    extern s32 g_fmvrsp_fb_blend_task;
    extern volatile s32 g_fmvplay_rsp_job_kind;

    g_fmvrsp_fb_blend_params[0] = (arg0 + g_fmvrsp_fb_center_offset) & 0x0FFFFFFF;
    g_fmvrsp_fb_blend_params[1] = (arg1 + g_fmvrsp_fb_center_offset) & 0x0FFFFFFF;
    osWritebackDCache(g_fmvrsp_fb_blend_params, 0x80);
    g_fmvplay_rsp_job_kind = 4;
    n64_sched_submit_custom_task(&g_fmvrsp_fb_blend_task, 0);
}

void fmvrsp_dispatch_scale_blit(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6) {
    extern volatile s32 g_fmvplay_rsp_job_kind;

    u32 x_step;
    u32 y_step;
    u32 slice_step;
    u32 frac_step;
    u32 whole_step;
    u32 frac_acc;
    u32 i;
    u32 h;

    x_step = (u32)((((f32)arg2 * 65536.0) / (f32)arg4) + 1.0);
    y_step = (u32)((((f32)(arg3 - 1) * 65536.0) / (f32)arg5) + 1.0);

    g_fmvrsp_scale_blit_params.f00 = arg0 & 0x0FFFFFFF;
    g_fmvrsp_scale_blit_params.f04 = arg1 & 0x0FFFFFFF;
    g_fmvrsp_scale_blit_params.f08 = arg4;
    g_fmvrsp_scale_blit_params.f10 = x_step;
    g_fmvrsp_scale_blit_params.f14 = y_step;
    g_fmvrsp_scale_blit_params.f18 = arg6 * 2;
    g_fmvrsp_scale_blit_params.f20 = 0;
    g_fmvrsp_scale_blit_params.f24 = 0;
    g_fmvrsp_scale_blit_params.f40 = 0xFFFF7FFF;
    g_fmvrsp_scale_blit_params.f44 = 0x30004;
    g_fmvrsp_scale_blit_params.f48 = 0x100F8;
    g_fmvrsp_scale_blit_params.f4C = 0x40000008;
    g_fmvrsp_scale_blit_params.f50 = 0x800007;
    g_fmvrsp_scale_blit_params.f54 = 0x800000FF;
    g_fmvrsp_scale_blit_params.f1C = (u32)&k_fmvrsp_scale_blit_lut & 0x0FFFFFFF;
    g_fmvrsp_scale_blit_params.f58 = x_step * 8;
    g_fmvrsp_scale_blit_params.f5C = y_step;
    g_fmvrsp_scale_blit_params.f60 = asset_tag_lookup_key(((g_game_state.f215F8 + 1) << 12) + (g_game_state.f215FA * 16) + g_game_state.f215FC) | 0x03C00000;
    osWritebackDCacheAll();

    slice_step = (u32)((((f32)arg5 * 65536.0) / 6.0) + 1.0);
    frac_step = slice_step & 0xFFFF;
    whole_step = slice_step >> 16;
    frac_acc = 0;
    for (i = 0; i < 6; i++) {
        frac_acc += frac_step;
        h = whole_step;
        if (frac_acc & 0xFFFF0000) {
            frac_acc &= 0xFFFF;
            h++;
        }
        g_fmvrsp_scale_blit_params.f0C = h;
        osWritebackDCache(&g_fmvrsp_scale_blit_params, 0x80);
        g_fmvplay_rsp_job_kind = 2;
        n64_sched_submit_custom_task(&k_fmvrsp_scale_blit_task_tpl, 1);
        while (g_fmvplay_rsp_job_kind != 0) {
        }
        g_fmvrsp_scale_blit_params.f04 += arg6 * (s32)(h << 1);
        g_fmvrsp_scale_blit_params.f24 += h * y_step;
    }
}
