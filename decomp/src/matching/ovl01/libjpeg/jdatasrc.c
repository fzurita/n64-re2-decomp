/* Merged Pure-C TU: ovl01/game/ovl01_mod_019 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct MemMgr28f04 {
    void *(*alloc_small)(void *, s32, u32);
} MemMgr28f04;
typedef struct Sub28f04 {
    s32 f00;
    s32 f04;
    void *f08;
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    s32 f1C;
    void *f20;
} Sub28f04;
typedef struct CInfo28f04 {
    u8 pad0[4];
    MemMgr28f04 *mem;
    u8 pad8[0xC];
    Sub28f04 *f14;
} CInfo28f04;

extern s32 k_str_jpeg_src_empty_tag;

extern s32 rom_archive_load_entry();
extern void jpeg_resync_to_restart(void);

void jdatasrc_init_source(void *arg0) {
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x14)))) + (0x24))) = 1;
}

s32 jdatasrc_fill_input_buffer(void *arg0) {
    s32 var_a0;
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    var_a0 = rom_archive_load_entry((*(s32 *)((s8 *)(temp_s0) + (0x1C))), (*(s32 **)((s8 *)(temp_s0) + (0x20))), 0, &k_str_jpeg_src_empty_tag);
    if (var_a0 == 0) {
        if ((*(s32 *)((s8 *)(temp_s0) + (0x24))) != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x24;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6A;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
        var_a0 = 2;
        (*(u8 *)((*(s32 **)((s8 *)(temp_s0) + (0x20))))) = 0xFF;
        (*(u8 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x20)))) + (1))) = 0xD9;
    }
    (*(s32 *)((s8 *)(temp_s0) + (4))) = var_a0;
    (*(s32 *)((s8 *)(temp_s0) + (0x24))) = 0;
    (*(s32 **)(temp_s0)) = (void *) (*(s32 **)((s8 *)(temp_s0) + (0x20)));
    return 1;
}

void jdatasrc_skip_input_data(void *arg0, s32 arg1) {
    s32 temp_v1;
    s32 var_s0;
    void *temp_s1;

    var_s0 = arg1;
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    if (var_s0 > 0) {
        do {
            temp_v1 = (*(s32 *)((s8 *)(temp_s1) + (4)));
            if (temp_v1 >= var_s0) {
                break;
            }
            var_s0 -= temp_v1;
            jdatasrc_fill_input_buffer(arg0);
        } while (1);
        (*(s32 *)(temp_s1)) = (s32) ((*(s32 *)(temp_s1)) + var_s0);
        (*(s32 *)((s8 *)(temp_s1) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_s1) + (4))) - var_s0);
    }
}

void jdatasrc_term_source(void) {

}

void jpeg_rom_src(CInfo28f04 *arg0, s32 arg1) {
    Sub28f04 *s0;
    if (arg0->f14 == NULL) {
        s0 = (Sub28f04 *)arg0->mem->alloc_small(arg0, 0, 0x28);
        arg0->f14 = s0;
        s0->f20 = arg0->mem->alloc_small(arg0, 0, 0xA000);
    }
    s0 = arg0->f14;
    s0->f08 = jdatasrc_init_source;
    s0->f0C = jdatasrc_fill_input_buffer;
    s0->f10 = jdatasrc_skip_input_data;
    s0->f14 = jpeg_resync_to_restart;
    s0->f18 = jdatasrc_term_source;
    s0->f1C = arg1;
    s0->f04 = 0;
    s0->f00 = 0;
}
