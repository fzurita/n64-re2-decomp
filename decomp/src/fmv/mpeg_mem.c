/* fmv/mpeg_mem.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MPEG_ARENA_ALIGN       0x40
#define MPEG_ARENA_ALIGN_MASK  BIT_MASK_6
#define MPEG_ARENA_ROUND_MASK  0xBF
#define MPEG_ARENA_BANK_BYTES  0x25800U

extern s32 g_mpeg_arena_offset;
extern s32 g_mpeg_arena_bank_idx;
extern s32 g_gfx_zbuf_addr;
extern RE2_PTR_CELL(u8) g_mpeg_arena_banks[];

void *mpeg_arena_alloc(s32 size) {
    void *ret;
    s32 aligned_size;

    aligned_size = size;
    if (aligned_size & MPEG_ARENA_ALIGN_MASK) {
        aligned_size = (aligned_size + MPEG_ARENA_ALIGN) & ~MPEG_ARENA_ROUND_MASK;
    }
    if ((u32)(aligned_size + g_mpeg_arena_offset) > MPEG_ARENA_BANK_BYTES) {
        g_mpeg_arena_offset = 0;
        g_mpeg_arena_bank_idx += 1;
    }
    ret = RE2_PTR_GET(g_mpeg_arena_banks[g_mpeg_arena_bank_idx], u8) + g_mpeg_arena_offset;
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
    RE2_PTR_SET(g_mpeg_arena_banks[0], u8, RE2_PTR(u8, g_gfx_zbuf_addr));
    do {
        u32 v = *bank_ptr;
        u32 rem = v & MPEG_ARENA_ALIGN_MASK;
        if (rem != 0) {
            v += MPEG_ARENA_ALIGN;
            v -= rem;
        }
        *bank_ptr = v;
        bank_idx += 1;
        bank_ptr += 1;
    } while (bank_idx < 1);
}
