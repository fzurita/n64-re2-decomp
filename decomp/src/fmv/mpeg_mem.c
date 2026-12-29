/* fmv/mpeg_mem.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 g_mpeg_arena_offset;
extern s32 g_mpeg_arena_bank_idx;
extern s32 g_gfx_zbuf_addr;
extern s32 g_mpeg_arena_banks[];

s32 mpeg_arena_alloc(s32 size) {
    s32 ret;
    s32 aligned_size;

    aligned_size = size;
    if (aligned_size & 0x3F) {
        aligned_size = (aligned_size + 0x40) & ~0xBF;
    }
    if ((u32)(aligned_size + g_mpeg_arena_offset) > 0x25800U) {
        g_mpeg_arena_offset = 0;
        g_mpeg_arena_bank_idx += 1;
    }
    ret = g_mpeg_arena_banks[g_mpeg_arena_bank_idx] + g_mpeg_arena_offset;
    g_mpeg_arena_offset += aligned_size;
    return ret;
}

void mpeg_arena_free_noop(void) {

}

void mpeg_arena_init(void) {
    u32 bank_idx;
    u32 *bank_ptr;

    bank_idx = 0;
    bank_ptr = (u32 *)g_mpeg_arena_banks;
    g_mpeg_arena_offset = 0;
    g_mpeg_arena_bank_idx = 0;
    g_mpeg_arena_banks[0] = g_gfx_zbuf_addr;
    do {
        u32 v = *bank_ptr;
        u32 rem = v & 0x3F;
        if (rem != 0) {
            v += 0x40;
            v -= rem;
        }
        *bank_ptr = v;
        bank_idx += 1;
        bank_ptr += 1;
    } while (bank_idx < 1);
}
