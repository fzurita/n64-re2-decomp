#include "types.h"

s32 func_80005074(u16 *dst, u16 *src) {
    u16 *start = dst;
    s16 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u16 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)dst - (s32)start;
}
