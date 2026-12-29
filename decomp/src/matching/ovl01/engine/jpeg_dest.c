/* ovl01/engine/jpeg_dest.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct JpegDecompState JpegDecompState;
typedef struct JpegDestMgr JpegDestMgr;
typedef struct {
    u8 pad0[0x18];
    s32 total_passes;
} JpegProgressMgr;
typedef struct {
    void *(*alloc_small)(JpegDecompState *, s32, s32);
    u8 pad04[4];
    u8 **(*alloc_sarray)(JpegDecompState *, s32, s32, s32);
    u8 pad0C[4];
    s32 (*request_virt_sarray)(JpegDecompState *, s32, s32, s32, s32);
    u8 pad14[8];
    u8 **(*access_virt_sarray)(JpegDecompState *, s32, s32, s32);
} JpegMemMgr;
struct JpegDecompState {
    u8 pad0[4];
    JpegMemMgr *mem;
    JpegProgressMgr *progress;
    u8 pad1[0x5C - 0x0C];
    u32 output_width;
    s32 output_height;
    u8 pad64[4];
    s32 out_color_components;
};
struct JpegDestMgr {
    void (*start_output)(void);
    void (*put_pixel_rows)(JpegDecompState *, JpegDestMgr *);
    void (*finish_output)(void *, void *);
    s32 dst_fb_addr;
    u8 **row_buffer;
    s32 buffer_height;
    s32 is_os2;
    s32 whole_image;
    s32 data_width;
    s32 row_width;
    s32 pad_bytes;
    s32 cur_output_row;
};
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

JpegDestMgr *jpeg_dest_init_buffer(JpegDecompState *arg0, s32 arg1) {
    s32 row_width;
    JpegDestMgr *dest;
    JpegProgressMgr *progress;

    dest = (JpegDestMgr *)arg0->mem->alloc_small(arg0, 1, sizeof(JpegDestMgr));
    dest->start_output = jpeg_dest_start_output;
    dest->finish_output = (void (*)(void *, void *))jpeg_dest_finish_output;
    dest->is_os2 = arg1;
    dest->put_pixel_rows = jpeg_dest_put_pixel_rows;
    jpeg_calc_output_dimensions(arg0);
    row_width = arg0->output_width * arg0->out_color_components;
    dest->data_width = row_width;
    if (row_width & 3) {
        do {
            row_width += 1;
        } while (row_width & 3);
    }
    dest->row_width = row_width;
    dest->pad_bytes = row_width - dest->data_width;
    dest->whole_image = arg0->mem->request_virt_sarray(arg0, 1, row_width, arg0->output_height, 1);
    dest->cur_output_row = 0;
    progress = arg0->progress;
    if (progress != NULL) {
        progress->total_passes += 1;
    }
    dest->row_buffer = arg0->mem->alloc_sarray(arg0, 1, row_width, 1);
    dest->buffer_height = 1;
    return dest;
}
