/* Merged Pure-C TU: ovl01/game/ovl01_mod_018 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

s32 func_80028a20(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    void *temp_v1;

    if ((*(s32 *)((s8 *)(arg0) + (0x10))) != 0xCB) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x78))) >= (u32) (*(u32 *)((s8 *)(arg0) + (0x60)))) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6D;
        (*(s32 (**)(s32, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
    }
    temp_v1 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v1 != NULL) {
        (*(u32 *)((s8 *)(temp_v1) + (4))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x78)));
        (*(u32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (8)))) + (8))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x60)));
        (*(s32 (**)(s32))((*(s32 **)((s8 *)(arg0) + (8)))))(arg0);
    }
    sp10 = 0;
    (*(s32 (**)(s32, s32, s32 *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x168)))) + (4)))(arg0, arg1, &sp10, arg2);
    do { (*(u32 *)((s8 *)(arg0) + (0x78))) = (u32) ((*(u32 *)((s8 *)(arg0) + (0x78))) + sp10); } while (0);
    return sp10;
}

u32 func_80028b1c(void *arg0, s32 arg1, u32 arg2) {
    u32 temp_lo;
    u32 temp_v1;
    void *temp_v0;

    if ((*(s32 *)((s8 *)(arg0) + (0x10))) != 0xCC) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    temp_v1 = (*(u32 *)((s8 *)(arg0) + (0x78)));
    if (temp_v1 >= (u32) (*(u32 *)((s8 *)(arg0) + (0x60)))) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6D;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
        return 0U;
    }
    temp_v0 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v0 != NULL) {
        (*(u32 *)((s8 *)(temp_v0) + (4))) = temp_v1;
        (*(u32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (8)))) + (8))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x60)));
        (*(s32 (**)(void *))((*(s32 **)((s8 *)(arg0) + (8)))))(arg0);
    }
    temp_lo = (*(s32 *)((s8 *)(arg0) + (0x108))) * (*(s32 *)((s8 *)(arg0) + (0x10C)));
    if (arg2 < temp_lo) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x10;
        (*(s32 (**)())((*(s32 **)(arg0))))(arg0);
    }
    if ((*(s32 (**)(void *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x16C)))) + (4)))(arg0, arg1) == 0) {
        return 0U;
    }
    (*(u32 *)((s8 *)(arg0) + (0x78))) = (u32) ((*(u32 *)((s8 *)(arg0) + (0x78))) + temp_lo);
    return temp_lo;
}

s32 func_80028c58(void *arg0) {
    extern void func_80028350(void *);

    s32 state;

    state = *(s32 *)((s8 *)arg0 + 0x10);
    if (state == 0xCB || state == 0xCC) {
        if (*(u32 *)((s8 *)arg0 + 0x78) < *(u32 *)((s8 *)arg0 + 0x60)) {
            *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0x3B;
            (*(void (**)())(*(s32 **)arg0))();
        }
        (*(void (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x164)) + 4))(arg0);
        *(s32 *)((s8 *)arg0 + 0x10) = 0xCD;
    } else if (state != 0xCD) {
        *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0xE;
        *(s32 *)((s8 *)(*(s32 **)arg0) + 0x18) = *(s32 *)((s8 *)arg0 + 0x10);
        (*(void (**)(void *))(*(s32 **)arg0))(arg0);
    }
    if (*(s32 *)((s8 *)(*(s32 **)((s8 *)arg0 + 0x164)) + 0xC) == 0) {
        switch ((*(s32 (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x174)) + 4))(arg0)) {
        case 0:
            *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0x1D;
            (*(void (**)(void *))(*(s32 **)arg0))(arg0);
            break;
        case 1:
            break;
        case 2:
            return 0;
        }
    }
    (*(void (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x14)) + 0x18))(arg0);
    func_80028350(arg0);
    return 1;
}

void func_80028d8c(void) {
    extern s32 func_80028350();

    func_80028350();
}
