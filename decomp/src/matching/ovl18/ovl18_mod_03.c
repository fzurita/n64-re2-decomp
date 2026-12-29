/* Merged Pure-C TU: ovl18/ovl18_mod_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 func_80074d64(s32, s32);

void ovl18_80162c6c(void *arg0, s8 arg1) {
    (*(s8 *)((s8 *)(arg0) + (4))) = 2;
    (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
}

s32 ovl18_80162c90(void *arg0) {
    s32 ret = func_80074d64(*(s32 *)((s8 *)arg0 + 0x28), *(s32 *)((s8 *)arg0 + 0x30));
    s32 y10, c;
    if (*(s16 *)((s8 *)arg0 + 0x25E) > *(s32 *)((s8 *)arg0 + 0x2C)) {
        y10 = *(s32 *)((s8 *)arg0 + 0x2C) - 10;
        c = (y10 < ret);
        if (c) {
            return 0;
        }
    } else {
        return 1;
    }
    if ((((u32)arg0) << 1) & 1U) {
        s32 k = *(s32 *)((s8 *)arg0 + 0x28);
        c = *(s32 *)((s8 *)arg0 + 0x30);
        y10 = *(s32 *)((s8 *)arg0 + 0x2C);
        *(s32 *)((s8 *)arg0 + 0x28) = k + c + y10;
    }
}
