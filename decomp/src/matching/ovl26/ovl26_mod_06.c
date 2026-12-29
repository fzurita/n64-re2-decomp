/* Merged Pure-C TU: ovl26/ovl26_mod_06 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0;
typedef struct {
    u8 pad0[0x1962];
    u8 unk1962;
} S_800e76b0;

extern S_800c76b0 D_800c76b0;
extern u8 D_800e1130[];
extern S_800e76b0 D_800e76b0;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80033648();
extern s32 func_80089d54();

void ovl26_8016561c(void *arg0) {
    u8 *pl;

    pl = D_800e1130;
    if ((*(u8 *)((s8 *)(arg0) + (0x2DC))) != 0) {
        pl[5] = 2;
        pl[6] = 0;
        pl[7] = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2DC))) = 0U;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xC) << 0x18) + 0x3F00);
    D_800c76b0.f19A78 &= 0xFFBF;
    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 2;
    (*(s32 *)(arg0)) |= 4;
}

void ovl26_801656c0(void *arg0, s32 arg1, s32 arg2) {
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 6;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0x41;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
}

void ovl26_80165770(void *arg0, u32 arg1, u32 arg2) {
    u32 i;
    s32 var_a3;
    u8 *p;
    u16 rot;

    for (i = arg1; i < arg2; i++) {
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + (i * 0x178);
        var_a3 = *(s32 *)p;
        if (D_800e76b0.unk1962 & 8) {
            var_a3 |= 0x4A;
        }
        *(s32 *)p = var_a3 & 0xFFFF7FFF;
        rot = *(u16 *)((s8 *)(arg0) + (0x66));
        *(s16 *)(p + 0x138) = 0;
        *(s16 *)(p + 0x134) = 0x12C;
        *(s16 *)(p + 0x132) = -0x96;
        *(s16 *)(p + 0x136) = 0xA;
        *(s16 *)(p + 0x13C) = -0x64;
        *(s32 *)(p + 0x60) = 0x104010;
        *(u16 *)(p + 0x130) = rot;
    }
}
