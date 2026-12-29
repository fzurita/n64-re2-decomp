#include "types.h"

typedef struct { s32 off; s32 len; } Entry4c9c;
extern void func_800888ec(s32, void *, s32);
extern Entry4c9c *D_80012874;
extern s32 D_800128a8;
s32 func_80004c9c(s32 arg0) {
    s32 buf[2];
    Entry4c9c *e = (Entry4c9c *)((u32)(arg0 * 8) + (u32)D_80012874);
    s32 base = D_800128a8 + e->off;
    s32 len = e->len;
    if (len == 0) return 0;
    if (len & 1) len++;
    func_800888ec(base + len, buf, 8);
    return buf[1];
}
