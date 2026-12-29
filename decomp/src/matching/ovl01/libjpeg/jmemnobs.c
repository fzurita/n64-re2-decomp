/* Merged Pure-C TU: ovl01/game/ovl01_mod_080 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern u8 g_gfx_cur_fb_idx;
extern s32 g_jpeg_mem_arena_offset;
extern s32 g_gfx_fb_addr_1;
extern s32 g_gfx_bg_zbuf_scratch_addr;

void jmemnobs_memset(s32 arg0, s8 arg1, s32 arg2) {
    s32 var_v1;
    s8 *temp_v0;

    var_v1 = arg2 - 1;
    if (arg2 != 0) {
        do {
            temp_v0 = arg0 + var_v1;
            var_v1 -= 1;
            *temp_v0 = arg1;
        } while (var_v1 != -1);
    }
}

s32 jmemnobs_arena_alloc(s32 arg0) {
    s32 var_a0;

    if (g_gfx_cur_fb_idx != 0) {
        var_a0 = g_jpeg_mem_arena_offset + g_gfx_bg_zbuf_scratch_addr;
    } else {
        var_a0 = g_jpeg_mem_arena_offset + g_gfx_fb_addr_1;
    }
    g_jpeg_mem_arena_offset += arg0;
    return var_a0;
}

void jmemnobs_get_small(s32 arg0, s32 arg1) {
    jmemnobs_arena_alloc(arg1);
}

void jmemnobs_free_small(void) {

}

void jmemnobs_get_large(s32 arg0, s32 arg1) {
    jmemnobs_arena_alloc(arg1);
}

void jmemnobs_free_large(void) {

}

s32 jmemnobs_mem_available(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x2C))) - arg3;
}

void jmemnobs_open_backing_store(void) {

}

s32 jmemnobs_mem_init(void) {
    g_jpeg_mem_arena_offset = 0;
    return 0xF4240;
}

void jmemnobs_mem_term(void) {

}
