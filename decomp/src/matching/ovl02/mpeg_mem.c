/* Merged Pure-C TU: ovl02/ovl02_mod_12 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 g_mpeg_arena_offset;
extern s32 g_mpeg_arena_bank_idx;
extern s32 g_gfx_zbuf_addr;

s32 mpeg_arena_alloc(s32 arg0) {
    extern s32 g_mpeg_arena_banks[];

    s32 ret;
    s32 var_a1;

    var_a1 = arg0;
    if (var_a1 & 0x3F) {
        var_a1 = (var_a1 + 0x40) & ~0xBF;
    }
    if ((u32)(var_a1 + g_mpeg_arena_offset) > 0x25800U) {
        g_mpeg_arena_offset = 0;
        g_mpeg_arena_bank_idx += 1;
    }
    ret = g_mpeg_arena_banks[g_mpeg_arena_bank_idx] + g_mpeg_arena_offset;
    g_mpeg_arena_offset += var_a1;
    return ret;
}

void mpeg_arena_free_noop(void) {

}

void mpeg_arena_init(void) {
    extern s32 g_mpeg_arena_banks;

    u32 var_a2;
    u32 *var_a1;

    var_a2 = 0;
    var_a1 = (u32 *)&g_mpeg_arena_banks;
    g_mpeg_arena_offset = 0;
    g_mpeg_arena_bank_idx = 0;
    g_mpeg_arena_banks = g_gfx_zbuf_addr;
    do {
        u32 v = *var_a1;
        u32 rem = v & 0x3F;
        if (rem != 0) {
            v += 0x40;
            v -= rem;
        }
        *var_a1 = v;
        var_a2 += 1;
        var_a1 += 1;
    } while (var_a2 < 1);
}
