/* Merged Pure-C TU: ovl17/ovl17_mod_06 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl17_D_80167fd0;
extern s32 ovl17_D_80167fe0;

extern s32 func_80033604();
extern s32 func_80089d54();
extern s32 ovl17_8016703c();
extern s32 ovl17_80167688();
extern s32 ovl17_801661b8();
extern s32 ovl17_80166248();
extern s32 ovl17_801658fc();

s32 ovl17_80165e40(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0;

    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
    ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 1);
    ovl17_8016703c(arg0, 0, 0);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    var_v0 = (*(s32 *)(arg0)) | 0x42;
    (*(s32 *)(arg0)) = var_v0;
    if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
        var_v0 = (*(s16 *)((s8 *)(arg0) + (0x1A8))) + 0x46;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = var_v0;
    }
    return var_v0;
}

void ovl17_80165ec8(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ((s32 (*)()) (&ovl17_D_80167fd0)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])();
        return;
    }
    ovl17_801661b8();
}

void ovl17_80165f14(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000700;
        (*(s32 *)(arg0)) |= 2;
        ovl17_8016703c(arg0, 0x13, 1);
        ovl17_80166248(arg0);
        ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 6);
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
            temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2D8)));
            if ((temp_v1 >= 9) && ((temp_v1 < 0xB) || (temp_v1 == 0x10))) {
                ovl17_8016703c(arg0, 0, 7);
            }
            (*(s8 *)((s8 *)(arg0) + (0x2D6))) = -1;
            if ((*(u8 *)((s8 *)(arg0) + (0x2DA))) == 0) {
                (*(u8 *)((s8 *)(arg0) + (0x2DA))) = 3U;
                (*(s8 *)((s8 *)(arg0) + (0x2DB))) = 1;
            }
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ovl17_80166038(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_8016703c(arg0, 0x13, 1);
        ovl17_80166248(arg0);
        ovl17_80167688(arg0, 0x2004, (func_80033604() & 3) + 6);
    }
    ovl17_801658fc(arg0, arg1, arg2);
}

void ovl17_801660b8(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167fe0)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 ovl17_801660ec(s32 arg0, s32 arg1, s32 arg2) {
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01090000;
    func_80089d54(arg0, arg1, arg2, 0x400);
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x2B6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (s16) (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) - (*(u16 *)((s8 *)(arg0) + (0x66))));
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) -(s16) (*(u16 *)((s8 *)(arg0) + (0x64)));
    }
    ovl17_80166248(arg0);
    ovl17_8016703c(arg0, 0x13, 1);
    return ovl17_80167688(arg0, 0x2004, (func_80033604() & 3) + 6);
}
