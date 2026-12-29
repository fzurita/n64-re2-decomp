/* Merged Pure-C TU: ovl01/game/ovl01_mod_147 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x38];
    union {
        u64 all;
        struct { s32 hi; s32 lo; } s;
    } u;
} S_4d320;

extern u32 D_80000318;
extern u32 D_8010b6e0;
extern u32 D_8010b6e4;
extern u32 D_8010b6e8;
extern u32 D_8010b6ec;
extern u32 D_8010b6f0;
extern u32 D_8010b6f4;
extern u32 D_8010b6f8;
extern u32 D_8010b6fc;
extern s32 D_801137f0;
extern s32 D_801137f4;
extern u8 D_801899f0[];
extern s32 D_800c36a0;

extern void boot_init_fpu_asm(void);
extern void n64_sched_init_and_start(void);
extern void romdma_start_manager_thread(void);
extern void arena_reset_cursor(void);
extern s32 osCreateThread();
extern s32 osStartThread();

void rdram_init_thread_entry(void) {
    u32 sz;

    if (D_80000318 > 0x400000U) {
        D_801137f0 = 640;
        D_801137f4 = 480;
        D_8010b6e0 = 0x8076A000;
        D_8010b6f8 = 0x806D4000;
        D_8010b6e4 = 0x8063E000;
        D_8010b6f0 = 0x8063E000;
        D_8010b6fc = (u32)D_801899f0;
        if (D_8010b6fc & 0x3F) {
            D_8010b6fc = (D_8010b6fc + 0x3F) & ~0x3F;
        }
        D_8010b6e8 = D_8010b6fc + 0x96000;
        D_8010b6ec = D_8010b6e8 + 0x96000;
        D_8010b6f4 = D_8010b6ec + 0x96000;
    } else {
        sz = 0x25800;
        D_801137f0 = 320;
        D_801137f4 = 240;
        D_8010b6e0 = 0x803DA800;
        D_8010b6f8 = 0x803B5000;
        D_8010b6e4 = 0x8038F800;
        D_8010b6f0 = 0x8038F800;
        D_8010b6fc = (u32)D_801899f0;
        if (D_8010b6fc & 0x3F) {
            D_8010b6fc = (D_8010b6fc + 0x3F) & ~0x3F;
        }
        D_8010b6ec = 0;
        D_8010b6e8 = D_8010b6fc + sz;
        D_8010b6f4 = D_8010b6e8 + sz;
    }
    arena_reset_cursor();
    romdma_start_manager_thread();
    n64_sched_init_and_start();
    boot_init_fpu_asm();
}

s32 rdram_consume_thread_token(void) {
    extern S_4d320 D_8010b700;

    s32 ret = D_8010b700.u.s.lo;
    D_8010b700.u.all = 0;
    return ret;
}

void rdram_start_init_thread(void) {
    extern s32 D_8010b700;

    osCreateThread(&D_8010b700, 7, &rdram_init_thread_entry, 0, &D_800c36a0, 0);
    osStartThread(&D_8010b700);
}
