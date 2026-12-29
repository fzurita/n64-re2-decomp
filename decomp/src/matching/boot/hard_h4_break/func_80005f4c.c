#include "types.h"
#include "re2_debug.h"

extern u8 *D_800c52d8;
extern u32 *D_800128ac;

extern void func_800051b8(u16);
extern u32 *func_8000521c(u16, u32 *);
extern u32 *func_80005438(u16, u32 *);

u32 *func_80005f4c(u16 arg0, u32 *arg1) {
    u32 *ptrs1[6];
    u32 *ptrs0[6];
    u32 *dst;
    u32 *base;
    u32 *saved;
    u32 *src;
    s32 total;
    s32 i;
    s32 k;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    D_800128ac = (u32 *)(D_800c52d8 + 0xAF800);
    func_800051b8(arg0);
    dst = arg1;
    base = dst;
    saved = D_800128ac;
    dst++;
    src = saved;
    total = *src++;
    *dst++ = total;
    k = 0;
    i = total;
    while (1) {
        u32 pair;
        u32 val;
        u32 lo;
        if (--i == -1) {
            break;
        }
        D_800128ac = saved;
        pair = *src++;
        val = *src++;
        ptrs0[k] = dst;
        *dst++ = val;
        lo = pair & 0xFFFF;
        dst = func_8000521c((u16)((pair >> 16) + 0x49B), dst);
        ptrs1[k] = dst;
        dst = func_80005438((u16)(lo + 0x49B), dst);
        k++;
    }
    *base = (dst - base) << 2;
    for (i = 0; i < total; i++) {
        *dst++ = (ptrs0[i] - base) << 2;
        *dst++ = (ptrs1[i] - base) << 2;
    }
    if ((u32)D_800128ac < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}
