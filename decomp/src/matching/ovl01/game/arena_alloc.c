/* Merged Pure-C TU: ovl01/game/ovl01_mod_103 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 D_8010b6f0;
extern s32 D_8010b6f4;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern s32 func_8000cd40();

void arena_set_align_mode(s32 arg0) {
    extern s32 D_8012bd80;

    D_8012bd80 = arg0;
}

s32 arena_get_align_mode(void) {
    extern s32 D_8012bd80;

    return D_8012bd80;
}

void arena_reset_cursor(void) {
    extern s32 D_8012bd84;

    D_8012bd84 = D_8010b6f0;
}

s32 arena_alloc_top_down(s32 arg0) {
    extern u32 D_8012bd80;
    extern u32 D_8012bd84;

    s32 mask;
    s32 ret;

    mask = os_disable_interrupts();
    D_8012bd84 -= arg0;
    switch (D_8012bd80) {
    case 1:
        D_8012bd84 &= ~3U;
        break;
    case 2:
        D_8012bd84 &= ~7U;
        break;
    case 3:
        D_8012bd84 &= ~14U;
        break;
    }
    ret = D_8012bd84;
    os_enable_interrupts(mask);
    return ret;
}

s32 arena_get_free_bytes(void) {
    extern s32 D_8012bd84;

    return D_8012bd84 - D_8010b6f4;
}

void arena_free_noop(s32 arg0) {

}

s32 arena_alloc_intsafe(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s0;

    var_s0 = arg0;
    temp_s1 = func_8000cd40(1);
    if (var_s0 == 0) {
        var_s0 = 1;
    }
    temp_s0 = arena_alloc_top_down(var_s0);
    func_8000cd40(temp_s1);
    return temp_s0;
}

s32 arena_realloc_stub(s32 arg0, s32 arg1) {
    return arg1;
}

void arena_free_intsafe(s32 arg0) {
    s32 temp_s0;

    temp_s0 = func_8000cd40(1);
    if (arg0 != 0) {
        arena_free_noop(arg0);
    }
    func_8000cd40(temp_s0);
}

void arena_malloc_wrap(s32 arg0) {
    arena_alloc_intsafe(arg0);
}

void arena_free_wrap(s32 arg0) {
    arena_free_intsafe(arg0);
}

void arena_shutdown_noop(void) {

}
