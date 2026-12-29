#include "types.h"

s32 func_80004fb4(u8 *dst, u8 *src) {
    u8 *start = dst;
    s8 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u8 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)dst - (s32)start;
}
