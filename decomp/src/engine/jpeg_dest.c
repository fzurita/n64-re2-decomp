/* engine/jpeg_dest.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct JpegDecompState JpegDecompState;
typedef struct JpegDestMgr JpegDestMgr;
typedef RE2_PTR_CELL(u8) JpegRowPtrCell;
typedef void *(*JpegAllocSmallFn)(JpegDecompState *, s32, s32);
typedef JpegRowPtrCell *(*JpegAllocSarrayFn)(JpegDecompState *, s32, s32, s32);
typedef s32 (*JpegRequestVirtSarrayFn)(JpegDecompState *, s32, s32, s32, s32);
typedef JpegRowPtrCell *(*JpegAccessVirtSarrayFn)(JpegDecompState *, s32, s32, s32);
typedef void (*JpegStartOutputFn)(void);
typedef void (*JpegPutPixelRowsFn)(JpegDecompState *, JpegDestMgr *);
typedef void (*JpegFinishOutputFn)(JpegDecompState *, JpegDestMgr *);
typedef void (*JpegGenericFn)(void);
typedef struct {
    RE2_FPTR_CELL(JpegGenericFn) progress_monitor;
    s32 pass_counter;
    s32 pass_limit;
    s32 completed_passes;
    s32 total_passes;
    s32 completed_extra_passes;
    s32 total_extra_passes;
} JpegProgressMgr;
typedef struct {
    RE2_FPTR_CELL(JpegAllocSmallFn) alloc_small;
    RE2_FPTR_CELL(JpegGenericFn) alloc_large;
    RE2_FPTR_CELL(JpegAllocSarrayFn) alloc_sarray;
    RE2_FPTR_CELL(JpegGenericFn) alloc_barray;
    RE2_FPTR_CELL(JpegRequestVirtSarrayFn) request_virt_sarray;
    RE2_FPTR_CELL(JpegGenericFn) request_virt_barray;
    RE2_FPTR_CELL(JpegGenericFn) realize_virt_arrays;
    RE2_FPTR_CELL(JpegAccessVirtSarrayFn) access_virt_sarray;
} JpegMemMgr;
struct JpegDecompState {
    RE2_PTR_CELL(void) err;
    RE2_PTR_CELL(JpegMemMgr) mem;
    RE2_PTR_CELL(JpegProgressMgr) progress;
    s32 is_decompressor;
    s32 global_state;
    RE2_PTR_CELL(void) src;
    u32 image_width;
    u32 image_height;
    s32 num_components;
    s32 jpeg_color_space;
    s32 out_color_space;
    u32 scale_num;
    u32 scale_denom;
    f64 output_gamma;
    s32 raw_data_out;
    s32 quantize_colors;
    s32 two_pass_quantize;
    s32 dither_mode;
    s32 desired_number_of_colors;
    s32 dct_method;
    s32 do_fancy_upsampling;
    u32 output_width;
    s32 output_height;
    s32 out_color_components;
    s32 output_components;
};
struct JpegDestMgr {
    RE2_FPTR_CELL(JpegStartOutputFn) start_output;
    RE2_FPTR_CELL(JpegPutPixelRowsFn) put_pixel_rows;
    RE2_FPTR_CELL(JpegFinishOutputFn) finish_output;
    s32 dst_fb_addr;
    RE2_PTR_CELL(JpegRowPtrCell) row_buffer;
    s32 buffer_height;
    s32 is_os2;
    s32 whole_image;
    s32 data_width;
    s32 row_width;
    s32 pad_bytes;
    s32 cur_output_row;
};

extern s32 g_jpeg_dest_scale_blit_enable;
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;

extern void fmvrsp_dispatch_scale_blit(s32, s32, s32, s32, s32, s32, s32);
extern void jpeg_calc_output_dimensions(JpegDecompState *);

void jpeg_dest_put_pixel_rows(JpegDecompState *cinfo, JpegDestMgr *dest_mgr) {
    JpegRowPtrCell *buf;
    u8 *src;
    u8 *dst;
    u32 cnt;
    s32 pad;

    buf = RE2_FPTR_GET(RE2_PTR_GET(cinfo->mem, JpegMemMgr)->access_virt_sarray, JpegAccessVirtSarrayFn)(cinfo, dest_mgr->whole_image, dest_mgr->cur_output_row, 1);
    dest_mgr->cur_output_row++;
    src = RE2_PTR_GET(*RE2_PTR_GET(dest_mgr->row_buffer, JpegRowPtrCell), u8);
    dst = RE2_PTR_GET(*buf, u8);
    for (cnt = cinfo->output_width; cnt > 0; cnt--) {
        dst[2] = *src++;
        dst[1] = *src++;
        dst[0] = *src++;
        dst += 3;
    }
    pad = dest_mgr->pad_bytes;
    while (--pad >= 0) {
        *dst++ = 0;
    }
}

void jpeg_dest_start_output(void) {

}

void jpeg_dest_finish_output(JpegDecompState *cinfo, JpegDestMgr *dest_mgr) {
    s32 dst_fb_addr = dest_mgr->dst_fb_addr;
    s32 width = cinfo->output_width;
    s32 height = cinfo->output_height;
    JpegRowPtrCell *p = RE2_FPTR_GET(RE2_PTR_GET(cinfo->mem, JpegMemMgr)->access_virt_sarray, JpegAccessVirtSarrayFn)(cinfo, dest_mgr->whole_image, 0, 0);

    if (g_jpeg_dest_scale_blit_enable != 0) {
        fmvrsp_dispatch_scale_blit((s32)RE2_PTR_ADDR(RE2_PTR_GET(*p, u8)), dst_fb_addr, width, height, g_n64_sched_vi_width, g_n64_sched_vi_height, g_n64_sched_vi_width);
    }
}

JpegDestMgr *jpeg_dest_init_buffer(JpegDecompState *cinfo, s32 is_os2) {
    s32 row_width;
    JpegDestMgr *dest;
    JpegProgressMgr *progress;

    dest = (JpegDestMgr *)RE2_FPTR_GET(RE2_PTR_GET(cinfo->mem, JpegMemMgr)->alloc_small, JpegAllocSmallFn)(cinfo, 1, sizeof(JpegDestMgr));
    RE2_FPTR_SET(dest->start_output, JpegStartOutputFn, jpeg_dest_start_output);
    RE2_FPTR_SET(dest->finish_output, JpegFinishOutputFn, jpeg_dest_finish_output);
    dest->is_os2 = is_os2;
    RE2_FPTR_SET(dest->put_pixel_rows, JpegPutPixelRowsFn, jpeg_dest_put_pixel_rows);
    jpeg_calc_output_dimensions(cinfo);
    row_width = cinfo->output_width * cinfo->output_components;
    dest->data_width = row_width;
    if (row_width & 3) {
        do {
            row_width += 1;
        } while (row_width & 3);
    }
    dest->row_width = row_width;
    dest->pad_bytes = row_width - dest->data_width;
    dest->whole_image = RE2_FPTR_GET(RE2_PTR_GET(cinfo->mem, JpegMemMgr)->request_virt_sarray, JpegRequestVirtSarrayFn)(cinfo, 1, row_width, cinfo->output_height, 1);
    dest->cur_output_row = 0;
    progress = RE2_PTR_GET(cinfo->progress, JpegProgressMgr);
    if (progress != NULL) {
        progress->total_extra_passes += 1;
    }
    RE2_PTR_SET(dest->row_buffer, JpegRowPtrCell, RE2_FPTR_GET(RE2_PTR_GET(cinfo->mem, JpegMemMgr)->alloc_sarray, JpegAllocSarrayFn)(cinfo, 1, row_width, 1));
    dest->buffer_height = 1;
    return dest;
}
