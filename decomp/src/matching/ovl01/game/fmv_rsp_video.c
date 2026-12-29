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

extern Blk64 D_80133150;
extern Blk64 D_80133190;
extern S_64 D_801331d0;
extern S_64 D_80133210;
extern Sys9EF50 D_800c76b0;
extern s32 D_80133250;
extern s32 D_80133290;
extern Dma9EF50 D_80134398;

extern void osWritebackDCacheAll(void);
extern void n64_sched_submit_custom_task(void *, s32);
extern void osWritebackDCache(void *, s32);
extern u32 asset_tag_lookup_key(s32);

void fmvrsp_config_yuv2rgb(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    extern S_134298 D_80134298;
    extern u32 D_80134420;
    extern Blk64 D_80134428;

    switch (arg4) {
        case 0:
            D_80134298.f18 = 4;
            D_80134298.f1C = arg1 / D_80134298.f18;
            D_80134298.f10 = arg0;
            D_80134298.f14 = arg1;
            {
                u32 t = ((arg2 - arg0) << 21) | 0x3000;
                D_80134298.f20 = t | (arg0 * 2 - 1);
            }
            D_80134298.f24 = arg2 << 3;
            D_80134298.f40 = 0xB3755B69;
            D_80134298.f44 = 0x2C0DE2D1;
            D_80134298.f48 = 0x950B1000;
            D_80134298.f4C = 0x02000080;
            D_80134298.f50 = 0x40007C00;
            D_80134298.f54 = 0x00017F80;
            D_80134420 = (((arg3 - arg1) >> 1) * arg2 + ((arg2 - arg0) >> 1)) * 2;
            D_80134428 = D_80133150;
            break;
        case 1:
            D_80134298.f18 = 2;
            D_80134298.f1C = arg1 / D_80134298.f18;
            D_80134298.f10 = arg0;
            D_80134298.f14 = arg1;
            {
                u32 t = ((arg2 - arg0) << 22) | 0x1000;
                D_80134298.f20 = t | (arg0 * 4 - 1);
            }
            D_80134298.f24 = arg2 << 3;
            D_80134298.f40 = 0xB3755B69;
            D_80134298.f44 = 0x2C0DE2D1;
            D_80134298.f48 = 0x950B1000;
            D_80134298.f4C = 0x02000080;
            D_80134298.f50 = 0x40007C00;
            D_80134298.f54 = 0x00017F80;
            D_80134420 = (((arg3 - arg1) >> 1) * arg2 + ((arg2 - arg0) >> 1)) * 4;
            D_80134428 = D_80133190;
            break;
    }
}

void fmvrsp_dispatch_yuv2rgb(S9ec1c *arg0, s32 arg1) {
    extern s32 D_801344f4[1];

    extern S9ec1c D_80134298;
    extern s32 D_80134420;
    extern s32 D_80134428;

    D_80134298.f00 = arg0->f00 & 0x0FFFFFFF;
    D_801344f4[0] = 1;
    D_80134298.f04 = arg0->f04 & 0x0FFFFFFF;
    D_80134298.f08 = arg0->f08 & 0x0FFFFFFF;
    D_80134298.f0c = (arg1 + D_80134420) & 0x0FFFFFFF;
    osWritebackDCacheAll();
    n64_sched_submit_custom_task(&D_80134428, 0);
}

s32 fmvrsp_config_fb_blend(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    extern S_80134318 D_80134318;
    extern S_64 D_80134468;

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
        D_80134318.fC = lines;
        D_80134318.f10 = q;
        rem = arg1 - q * lines;
        D_80134318.f14 = rem;
        D_80134318.f18 = ((arg2 - arg0) << 21) | (stride - 1);
        D_80134318.f20 = 0xF80007C0;
        D_80134318.f24 = 0x003E0001;
        D_80134318.f28 = 0x80000800;
        D_80134318.f2C = 0x00400002;
        line_bytes = lines * 2;
        D_80134318.f8 = arg0 * line_bytes;
        D_80134318.f1C = arg2 * line_bytes;
        D_80134468 = D_801331d0;
        return rem;
    }
    case 1: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 4;
        lines = 0x800U / stride;
        q = arg1 / lines;
        D_80134318.fC = lines;
        D_80134318.f10 = q;
        rem = arg1 - q * lines;
        D_80134318.f14 = rem;
        D_80134318.f18 = ((arg2 - arg0) << 22) | (stride - 1);
        D_80134318.f20 = 0xF80007C0;
        D_80134318.f24 = 0x003E0001;
        D_80134318.f28 = 0x80000800;
        D_80134318.f2C = 0x00400002;
        line_bytes = lines * 4;
        D_80134318.f8 = arg0 * line_bytes;
        D_80134318.f1C = arg2 * line_bytes;
        D_80134468 = D_80133210;
        return rem;
    }
    default:
        return 1;
    }
}

void fmvrsp_dispatch_fb_blend(s32 arg0, s32 arg1) {
    extern s32 D_80134318[];
    extern s32 D_80134420;
    extern s32 D_80134468;
    extern volatile s32 D_801344f4;

    D_80134318[0] = (arg0 + D_80134420) & 0x0FFFFFFF;
    D_80134318[1] = (arg1 + D_80134420) & 0x0FFFFFFF;
    osWritebackDCache(D_80134318, 0x80);
    D_801344f4 = 4;
    n64_sched_submit_custom_task(&D_80134468, 0);
}

void fmvrsp_dispatch_scale_blit(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6) {
    extern volatile s32 D_801344f4;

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

    D_80134398.f00 = arg0 & 0x0FFFFFFF;
    D_80134398.f04 = arg1 & 0x0FFFFFFF;
    D_80134398.f08 = arg4;
    D_80134398.f10 = x_step;
    D_80134398.f14 = y_step;
    D_80134398.f18 = arg6 * 2;
    D_80134398.f20 = 0;
    D_80134398.f24 = 0;
    D_80134398.f40 = 0xFFFF7FFF;
    D_80134398.f44 = 0x30004;
    D_80134398.f48 = 0x100F8;
    D_80134398.f4C = 0x40000008;
    D_80134398.f50 = 0x800007;
    D_80134398.f54 = 0x800000FF;
    D_80134398.f1C = (u32)&D_80133290 & 0x0FFFFFFF;
    D_80134398.f58 = x_step * 8;
    D_80134398.f5C = y_step;
    D_80134398.f60 = asset_tag_lookup_key(((D_800c76b0.f215F8 + 1) << 12) + (D_800c76b0.f215FA * 16) + D_800c76b0.f215FC) | 0x03C00000;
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
        D_80134398.f0C = h;
        osWritebackDCache(&D_80134398, 0x80);
        D_801344f4 = 2;
        n64_sched_submit_custom_task(&D_80133250, 1);
        while (D_801344f4 != 0) {
        }
        D_80134398.f04 += arg6 * (s32)(h << 1);
        D_80134398.f24 += h * y_step;
    }
}
