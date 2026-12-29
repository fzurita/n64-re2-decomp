/* Merged Pure-C TU: ovl01/game/ovl01_mod_103 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_rdram_arena_top_addr;
extern s32 g_rdram_arena_bot_addr;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern s32 osSetIntMask();

void arena_set_align_mode(s32 arg0) {
    extern s32 g_arena_align_mode;

    g_arena_align_mode = arg0;
}

s32 arena_get_align_mode(void) {
    extern s32 g_arena_align_mode;

    return g_arena_align_mode;
}

void arena_reset_cursor(void) {
    extern s32 g_arena_top_cursor;

    g_arena_top_cursor = g_rdram_arena_top_addr;
}

enum ArenaAlignMode {
    ARENA_ALIGN_4BYTE      = 1,
    ARENA_ALIGN_8BYTE      = 2,
    ARENA_ALIGN_CACHE_MASK = 3
};

s32 arena_alloc_top_down(s32 arg0) {
    extern u32 g_arena_align_mode;
    extern u32 g_arena_top_cursor;

    s32 mask;
    s32 ret;

    mask = os_disable_interrupts();
    g_arena_top_cursor -= arg0;
    switch (g_arena_align_mode) {
    case ARENA_ALIGN_4BYTE:
        g_arena_top_cursor &= ~3U;
        break;
    case ARENA_ALIGN_8BYTE:
        g_arena_top_cursor &= ~7U;
        break;
    case ARENA_ALIGN_CACHE_MASK:
        g_arena_top_cursor &= ~14U;
        break;
    }
    ret = g_arena_top_cursor;
    os_enable_interrupts(mask);
    return ret;
}

s32 arena_get_free_bytes(void) {
    extern s32 g_arena_top_cursor;

    return g_arena_top_cursor - g_rdram_arena_bot_addr;
}

void arena_free_noop(s32 arg0) {

}

s32 arena_alloc_intsafe(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s0;

    var_s0 = arg0;
    temp_s1 = osSetIntMask(1);
    if (var_s0 == 0) {
        var_s0 = 1;
    }
    temp_s0 = arena_alloc_top_down(var_s0);
    osSetIntMask(temp_s1);
    return temp_s0;
}

s32 arena_realloc_stub(s32 arg0, s32 arg1) {
    return arg1;
}

void arena_free_intsafe(s32 arg0) {
    s32 temp_s0;

    temp_s0 = osSetIntMask(1);
    if (arg0 != 0) {
        arena_free_noop(arg0);
    }
    osSetIntMask(temp_s0);
}

void arena_malloc_wrap(s32 arg0) {
    arena_alloc_intsafe(arg0);
}

void arena_free_wrap(s32 arg0) {
    arena_free_intsafe(arg0);
}

void arena_shutdown_noop(void) {

}
