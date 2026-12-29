/* Merged Pure-C TU: ovl30/ovl30_mod_04 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad1[0x19C72 - 0x19A40];
    s16 f19C72;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

extern s32 func_80033604(void);
extern s32 ovl30_80164d04();
extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();
extern s32 ovl30_801650e0();
extern s32 ovl30_80165374();
extern s32 ovl30_80167c1c();

void ovl30_80164d9c(void *arg0) {
    u32 var_v1;

    if (D_800c76b0.f19C72 >= 0) {
        var_v1 = 0x1C2;
        if (D_800c76b0.f19A3C & 0x20) {
            var_v1 = 0x177;
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2C7))) == 0) && (ovl30_80164d04(arg0, (u32) (*(s16 *)((s8 *)(arg0) + (0x1F2))) < var_v1) == 0) && ((0x1A0 >> (func_80033604() & 0xF)) & 1)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
}

void ovl30_80164e34(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    u8 *temp_s3 = (u8 *)arg0 + 0x2B4;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x04000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80077d18(0xA, arg0);
        return;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((u8 *)arg0 + 0x214)) & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x26F)) &= 0x7F;
            if (ovl30_80164d04(arg0, 1) == 0) {
                temp_s3[0x1C] = 0;
                (*(s32 *)((u8 *)arg0 + 4)) = 0x01070000;
            } else {
                (*(u16 *)((u8 *)arg0 + 6)) = 0x200;
            }
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
            temp_s3[0x1C] = 0;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}

void ovl30_80164fac(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18();

    u8 *p = (u8 *)arg0 + 0x2B4;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80077d18(0xB, arg0);
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        p[0x1C] = 0;
    }
    func_80032b5c(arg0, 0);
}

void ovl30_80165094(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl30_801650e0();
    } else {
        ovl30_80165374(arg0);
    }
    ovl30_80167c1c(arg0);
}
