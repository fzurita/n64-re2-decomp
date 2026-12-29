#include "types.h"
#include "re2_debug.h"

extern u16 *D_800128ac;
extern void func_800051b8(u16);
extern s32 func_80004cfc(s32, void *, s32, s32);

u32 *func_8000521c(u16 arg0, u32 *arg1) {
    u32 *dst;
    u16 *src;
    s32 count;
    u32 stride;

    func_800051b8(arg0);
    dst = arg1;
    {
        u16 *p = D_800128ac;
        u32 a = p[0] | (p[1] << 16);
        p += 2;
        *dst++ = a;
        *dst++ = p[0] | (p[1] << 16);
        p += 2;
        src = p;
    }
    count = *src++;
    stride = *(u16 *)((u8 *)arg1 + 4);

    while (1) {
        u32 idx;
        u32 rep;
        if (--count == -1) {
            break;
        }
        idx = *src++;
        rep = (idx >> 12) + 1;
        idx &= 0xFFF;

        if (idx == 0) {
            s32 n = (u32)(rep * stride) >> 2;
            while (--n != -1) {
                *dst++ = 0;
            }
        } else {
            u32 *start = dst;
            s32 len;

            dst = (u32 *)(((u32)start + 7) & ~7U);
            len = func_80004cfc(idx, dst, 0, 0);
            if (dst != start) {
                s32 n = len >> 2;
                u32 *q = start;
                while (--n != -1) {
                    *q++ = *dst++;
                }
                dst = start + (len >> 2);
            } else {
                dst = dst + (len >> 2);
            }
            if (rep >= 2U) {
                s32 n = (u32)((rep - 1) * len) >> 2;
                while (--n != -1) {
                    *dst++ = *start++;
                }
            }
        }
    }
    if ((u32)D_800128ac < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}
