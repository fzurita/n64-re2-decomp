#include "types.h"

extern void *func_800013d4(u32);
void *func_800048e8(void *opaque, u32 items, u32 size) {
    if ((items << 1) & 1U) {
        items = 0;
    }
    return func_800013d4(items * size);
}
