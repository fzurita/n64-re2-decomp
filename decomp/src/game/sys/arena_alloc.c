/* game/sys/arena_alloc.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

enum ArenaAlignMode {
    ARENA_ALIGN_4BYTE      = 1,
    ARENA_ALIGN_8BYTE      = 2,
    ARENA_ALIGN_CACHE_MASK = 3
};

extern s32 g_rdram_arena_top_addr;
extern s32 g_rdram_arena_bot_addr;
extern u32 g_arena_align_mode;
extern u32 g_arena_top_cursor;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern s32 osSetIntMask();

void arena_set_align_mode(s32 mode) {
    g_arena_align_mode = mode;
}

s32 arena_get_align_mode(void) {
    return g_arena_align_mode;
}

void arena_reset_cursor(void) {
    g_arena_top_cursor = g_rdram_arena_top_addr;
}

s32 arena_alloc_top_down(s32 size) {
    s32 mask;
    s32 ret;

    mask = os_disable_interrupts();
    g_arena_top_cursor -= size;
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
    return g_arena_top_cursor - g_rdram_arena_bot_addr;
}

void arena_free_noop(s32 ptr) {

}

s32 arena_alloc_intsafe(s32 size) {
    s32 addr;
    s32 prev_mask;
    s32 alloc_size;

    alloc_size = size;
    prev_mask = osSetIntMask(1);
    if (alloc_size == 0) {
        alloc_size = 1;
    }
    addr = arena_alloc_top_down(alloc_size);
    osSetIntMask(prev_mask);
    return addr;
}

s32 arena_realloc_stub(s32 ptr, s32 size) {
    return size;
}

void arena_free_intsafe(s32 ptr) {
    s32 prev_mask;

    prev_mask = osSetIntMask(1);
    if (ptr != 0) {
        arena_free_noop(ptr);
    }
    osSetIntMask(prev_mask);
}

void arena_malloc_wrap(s32 size) {
    arena_alloc_intsafe(size);
}

void arena_free_wrap(s32 ptr) {
    arena_free_intsafe(ptr);
}

void arena_shutdown_noop(void) {

}
