#include "types.h"

s32 func_80005134(s32 *dst, s32 *src) {
    s32 *start = dst;
    s32 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            s32 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)dst - (s32)start;
}
