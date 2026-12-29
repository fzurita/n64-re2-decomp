/* Merged Pure-C TU: ovl01/game/ovl01_mod_093 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct S311d0A S311d0A;
typedef struct {
    u8 pad0[0x1C];
    u8 **(*f1c)(S311d0A *, s32, s32, s32);
} S311d0Mem;
struct S311d0A {
    u8 pad0[4];
    S311d0Mem *f04;
    u8 pad1[0x5C - 8];
    u32 f5c;
};
typedef struct {
    u8 pad0[0x10];
    u8 **f10;
    u8 pad1[0x1C - 0x14];
    s32 f1c;
    u8 pad2[0x28 - 0x20];
    s32 f28;
    s32 f2c;
} S311d0B;
typedef struct S31298A S31298A;
typedef struct {
    u8 pad0[0x1C];
    s32 *(*f1c)(S31298A *, s32, s32, s32);
} S31298Mem;
struct S31298A {
    u8 pad0[4];
    S31298Mem *f04;
    u8 pad1[0x5C - 8];
    s32 f5c;
    s32 f60;
};
typedef struct {
    u8 pad0[0xC];
    s32 f0c;
    u8 pad1[0x1C - 0x10];
    s32 f1c;
} S31298B;

extern s32 g_jpeg_dest_scale_blit_enable;
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;

extern void fmvrsp_dispatch_scale_blit(s32, s32, s32, s32, s32, s32, s32);
extern s32 jpeg_calc_output_dimensions();

void jpeg_dest_put_pixel_rows(S311d0A *arg0, S311d0B *arg1) {
    u8 **buf;
    u8 *src;
    u8 *dst;
    u32 cnt;
    s32 pad;

    buf = arg0->f04->f1c(arg0, arg1->f1c, arg1->f2c, 1);
    arg1->f2c++;
    src = *arg1->f10;
    dst = *buf;
    for (cnt = arg0->f5c; cnt > 0; cnt--) {
        dst[2] = *src++;
        dst[1] = *src++;
        dst[0] = *src++;
        dst += 3;
    }
    pad = arg1->f28;
    while (--pad >= 0) {
        *dst++ = 0;
    }
}

void jpeg_dest_start_output(void) {

}

void jpeg_dest_finish_output(S31298A *arg0, S31298B *arg1) {
    s32 f0c = arg1->f0c;
    s32 f5c = arg0->f5c;
    s32 f60 = arg0->f60;
    s32 *p = arg0->f04->f1c(arg0, arg1->f1c, 0, 0);

    if (g_jpeg_dest_scale_blit_enable != 0) {
        fmvrsp_dispatch_scale_blit(*p, f0c, f5c, f60, g_n64_sched_vi_width, g_n64_sched_vi_height, g_n64_sched_vi_width);
    }
}

s32 jpeg_dest_init_buffer(s32 arg0, s32 arg1) {
    s32 var_s0;
    void *temp_v0;
    void *temp_v1;

    temp_v0 = (*(void *(**)(s32, s32, s32))((*(s32 **)((s8 *)(arg0) + (4)))))(arg0, 1, 0x30);
    (*(void (**)())(temp_v0)) = jpeg_dest_start_output;
    (*(s32 (**)(s32, s32))((s8 *)(temp_v0) + (8))) = jpeg_dest_finish_output;
    (*(s32 *)((s8 *)(temp_v0) + (0x18))) = arg1;
    (*(s32 (**)(s32, s32))((s8 *)(temp_v0) + (4))) = jpeg_dest_put_pixel_rows;
    jpeg_calc_output_dimensions(arg0);
    var_s0 = (*(s32 *)((s8 *)(arg0) + (0x5C))) * (*(s32 *)((s8 *)(arg0) + (0x68)));
    (*(s32 *)((s8 *)(temp_v0) + (0x20))) = var_s0;
    if (var_s0 & 3) {
        do {
            var_s0 += 1;
        } while (var_s0 & 3);
    }
    (*(s32 *)((s8 *)(temp_v0) + (0x24))) = var_s0;
    (*(s32 *)((s8 *)(temp_v0) + (0x28))) = (s32) (var_s0 - (*(s32 *)((s8 *)(temp_v0) + (0x20))));
    (*(s32 *)((s8 *)(temp_v0) + (0x1C))) = (*(s32 (**)(s32, s32, s32, s32, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x10)))(arg0, 1, var_s0, (*(s32 *)((s8 *)(arg0) + (0x60))), 1);
    (*(s32 *)((s8 *)(temp_v0) + (0x2C))) = 0;
    temp_v1 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v1 != NULL) {
        (*(s32 *)((s8 *)(temp_v1) + (0x18))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x18))) + 1);
    }
    (*(s32 *)((s8 *)(temp_v0) + (0x10))) = (*(s32 (**)(s32, s32, s32, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (8)))(arg0, 1, var_s0, 1);
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 1;
    return (s32) temp_v0;
}
