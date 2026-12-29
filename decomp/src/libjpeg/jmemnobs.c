/* libjpeg/jmemnobs.c (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad_00[0x2C];
    s32 max_memory_to_use;
} JpegMemMgr;

typedef struct {
    u8 pad_00[4];
    JpegMemMgr *mem;
} JpegCommonStruct;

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

void jmemnobs_get_small(s32 cinfo, s32 size) {
    jmemnobs_arena_alloc(size);
}

void jmemnobs_free_small(void) {

}

void jmemnobs_get_large(s32 cinfo, s32 size) {
    jmemnobs_arena_alloc(size);
}

void jmemnobs_free_large(void) {

}

s32 jmemnobs_mem_available(JpegCommonStruct *cinfo, s32 min_bytes_needed, s32 max_bytes_needed, s32 already_allocated) {
    return cinfo->mem->max_memory_to_use - already_allocated;
}

void jmemnobs_open_backing_store(void) {

}

s32 jmemnobs_mem_init(void) {
    g_jpeg_mem_arena_offset = 0;
    return 0xF4240;
}

void jmemnobs_mem_term(void) {

}
