/* libjpeg/jmemnobs.c (10 TUs, profile=gcc281_o2_asn64) */
#define JPEG_INTERNALS
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"
#include "ijg_v5/jmemsys.h"

extern u8 g_gfx_cur_fb_idx;
extern s32 g_jpeg_mem_arena_offset;
extern s32 g_gfx_fb_addr_1;
extern s32 g_gfx_bg_zbuf_scratch_addr;

void jmemnobs_memset(s32 dst_addr, s8 fill_val, s32 len) {
    s32 idx;
    s8 *dst_ptr;

    idx = len - 1;
    if (len != 0) {
        do {
            dst_ptr = dst_addr + idx;
            idx -= 1;
            *dst_ptr = fill_val;
        } while (idx != -1);
    }
}

s32 jmemnobs_arena_alloc(s32 size) {
    s32 alloc_addr;

    if (g_gfx_cur_fb_idx != 0) {
        alloc_addr = g_jpeg_mem_arena_offset + g_gfx_bg_zbuf_scratch_addr;
    } else {
        alloc_addr = g_jpeg_mem_arena_offset + g_gfx_fb_addr_1;
    }
    g_jpeg_mem_arena_offset += size;
    return alloc_addr;
}

void *jpeg_get_small(j_common_ptr cinfo, size_t sizeofobject) {
    return (void *)jmemnobs_arena_alloc((s32)sizeofobject);
}

void jpeg_free_small(j_common_ptr cinfo, void *object, size_t sizeofobject) {

}

void *jpeg_get_large(j_common_ptr cinfo, size_t sizeofobject) {
    return (void *)jmemnobs_arena_alloc((s32)sizeofobject);
}

void jpeg_free_large(j_common_ptr cinfo, void *object, size_t sizeofobject) {

}

long jpeg_mem_available(j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed, long already_allocated) {
    return cinfo->mem->max_memory_to_use - already_allocated;
}

void jpeg_open_backing_store(j_common_ptr cinfo, backing_store_ptr info, long total_bytes_needed) {

}

long jpeg_mem_init(j_common_ptr cinfo) {
    g_jpeg_mem_arena_offset = 0;
    return 0xF4240;
}

void jpeg_mem_term(j_common_ptr cinfo) {

}
