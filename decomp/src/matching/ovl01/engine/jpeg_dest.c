/* Merged Pure-C TU: ovl01/game/ovl01_mod_093 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct JpegDecompState JpegDecompState;
typedef struct {
    u8 pad0[0x1C];
    u8 **(*access_virt_sarray)(JpegDecompState *, s32, s32, s32);
} JpegMemMgr;
struct JpegDecompState {
    u8 pad0[4];
    JpegMemMgr *mem;
    u8 pad1[0x5C - 8];
    u32 output_width;
};
typedef struct {
    u8 pad0[0x10];
    u8 **row_buffer;
    u8 pad1[0x1C - 0x14];
    s32 whole_image;
    u8 pad2[0x28 - 0x20];
    s32 pad_bytes;
    s32 cur_output_row;
} JpegDestMgr;
typedef struct JpegFinishDecompState JpegFinishDecompState;
typedef struct {
    u8 pad0[0x1C];
    s32 *(*access_virt_sarray)(JpegFinishDecompState *, s32, s32, s32);
} JpegFinishMemMgr;
struct JpegFinishDecompState {
    u8 pad0[4];
    JpegFinishMemMgr *mem;
    u8 pad1[0x5C - 8];
    s32 output_width;
    s32 output_height;
};
typedef struct {
    u8 pad0[0xC];
    s32 dst_fb_addr;
    u8 pad1[0x1C - 0x10];
    s32 whole_image;
} JpegFinishDestMgr;

extern s32 g_jpeg_dest_scale_blit_enable;
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;

extern void fmvrsp_dispatch_scale_blit(s32, s32, s32, s32, s32, s32, s32);
extern s32 jpeg_calc_output_dimensions();

void jpeg_dest_put_pixel_rows(JpegDecompState *arg0, JpegDestMgr *arg1) {
    u8 **buf;
    u8 *src;
    u8 *dst;
    u32 cnt;
    s32 pad;

    buf = arg0->mem->access_virt_sarray(arg0, arg1->whole_image, arg1->cur_output_row, 1);
    arg1->cur_output_row++;
    src = *arg1->row_buffer;
    dst = *buf;
    for (cnt = arg0->output_width; cnt > 0; cnt--) {
        dst[2] = *src++;
        dst[1] = *src++;
        dst[0] = *src++;
        dst += 3;
    }
    pad = arg1->pad_bytes;
    while (--pad >= 0) {
        *dst++ = 0;
    }
}

void jpeg_dest_start_output(void) {

}

void jpeg_dest_finish_output(JpegFinishDecompState *arg0, JpegFinishDestMgr *arg1) {
    s32 dst_fb_addr = arg1->dst_fb_addr;
    s32 width = arg0->output_width;
    s32 height = arg0->output_height;
    s32 *p = arg0->mem->access_virt_sarray(arg0, arg1->whole_image, 0, 0);

    if (g_jpeg_dest_scale_blit_enable != 0) {
        fmvrsp_dispatch_scale_blit(*p, dst_fb_addr, width, height, g_n64_sched_vi_width, g_n64_sched_vi_height, g_n64_sched_vi_width);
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
