/* Merged Pure-C TU: ovl30/ovl30_mod_06 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 pad[0x2A]; s16 f2A; u8 pad2[6]; s16 f32; u8 pad3[0x1C0]; s16 f1F4; } D_Struct;
typedef struct {
    u8 pad[0x1F4];
    s16 f1F4;
} StructE1130;
typedef struct {
    s8 b[3];
} Arr3;
typedef struct {
    s8 b[15];
} Arr15;
typedef struct {
    u8 pad[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

extern s32 D_800eb290;
extern Arr3 ovl30_D_80167d10;
extern Arr15 ovl30_D_80167d14;
extern s8 ovl30_D_80167d60;
extern s8 ovl30_D_80167d61;
extern s16 ovl30_D_80167d62;
extern s16 ovl30_D_80167d64;
extern s16 ovl30_D_80167d66;
extern s16 ovl30_D_80167d68;
extern s8 ovl30_D_80167d6a;
extern s8 ovl30_D_80167d6b;
extern S_800c76b0 D_800c76b0;

extern s32 func_80032d14();
extern s32 ovl30_8016760c(void);
extern s32 func_800667d4();
extern void func_800341f4(s32, s16, s16, s32);
extern s32 func_80066288();

s32 ovl30_801676cc(void *arg0) {
    extern s32 func_80033144();
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();
    extern s32 func_80059e00();
    extern s32 ovl30_80167598();
    extern s32 ovl30_801675bc();
    extern s32 ovl30_801675ec();
    extern D_Struct D_800e1130;

    void *temp_v0;

    if (ovl30_8016760c() != 0) {
        if (func_80059e00(0x14, 0) != 2) {
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x468;
            D_800e1130.f1F4 = func_80032d14((*(s16 *)((s8 *)(temp_v0) + (0x4E))), (*(s16 *)((s8 *)(temp_v0) + (0x56))), D_800e1130.f2A, D_800e1130.f32);
            if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) == 0) {
                ovl30_801675bc(arg0, 0, func_80033144(arg0, &D_800e1130) & 0xFF);
            } else {
                ovl30_80167598(func_80033144(arg0, &D_800e1130) & 0xFF);
            }
            func_80052bd0(8, 0);
            func_80052c6c(8, 0xFA, 4);
            return 1;
        }
        ovl30_801675ec();
        return -1;
    }
    return 0;
}

s32 ovl30_801677b0(void *arg0, s32 arg1) {
    extern s32 func_80033144(void *, StructE1130 *);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern s32 func_80059e00(s32, s32);
    extern void ovl30_80167598(s32);
    extern void ovl30_801675bc(void *, s32, s32);
    extern void ovl30_801675ec(void);
    extern StructE1130 D_800e1130;

    if (ovl30_8016760c() != 0) {
        if (func_80059e00((arg1 & 2) ? 0xA : 0x14, 0) != 2) {
            StructE1130 *p = &D_800e1130;
            if (arg1 != 0) {
                ovl30_801675bc(arg0, 2, func_80033144(arg0, p) & 0xFF);
            } else {
                ovl30_80167598((func_80033144(arg0, p) + 2) & 0xFF);
            }
            func_80052bd0(8, 0);
            func_80052c6c(8, 0xFA, 4);
            p->f1F4 = arg1 & 1;
            return 1;
        }
        ovl30_801675ec();
        return -1;
    }
    return 0;
}

void ovl30_80167894(void *arg0, s32 arg1, s32 arg2) {
    func_800667d4((*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178) + 0x4C, arg2, 1 << (*(u8 *)((s8 *)(arg0) + (0x1A2))), 0x400);
}

void ovl30_801678e4(s32 arg0, s32 arg1) {
    s16 tmp1 = ovl30_D_80167d66;
    s16 tmp2 = ovl30_D_80167d68;
    Arr3 a3 = ovl30_D_80167d10;
    Arr15 a15 = ovl30_D_80167d14;
    s32 v;

    if (ovl30_D_80167d60 > ovl30_D_80167d6a) {
        ovl30_D_80167d66 = -1;
    }
    if (ovl30_D_80167d60 < ovl30_D_80167d6a) {
        ovl30_D_80167d66 = 1;
    }
    if (ovl30_D_80167d61 > ovl30_D_80167d6b) {
        ovl30_D_80167d68 = -1;
    }
    if (ovl30_D_80167d61 < ovl30_D_80167d6b) {
        ovl30_D_80167d68 = 1;
    }
    if (-ovl30_D_80167d66 == tmp1) {
        ovl30_D_80167d62 = (ovl30_D_80167d62 * 2) / 3;
    }
    if (-ovl30_D_80167d68 == tmp2) {
        ovl30_D_80167d64 = (ovl30_D_80167d64 * 2) / 3;
    }
    if (ovl30_D_80167d60 == ovl30_D_80167d6a) {
        v = ovl30_D_80167d62;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl30_D_80167d60 = ovl30_D_80167d6a;
            ovl30_D_80167d66 = 0;
            ovl30_D_80167d62 = 0;
        }
    }
    if (ovl30_D_80167d61 == ovl30_D_80167d6b) {
        v = ovl30_D_80167d64;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl30_D_80167d61 = ovl30_D_80167d6b;
            ovl30_D_80167d68 = 0;
            ovl30_D_80167d64 = 0;
        }
    }
    tmp1 = ovl30_D_80167d60;
    tmp2 = ovl30_D_80167d61;
    ovl30_D_80167d62 += ovl30_D_80167d66;
    ovl30_D_80167d64 += ovl30_D_80167d68;
    ovl30_D_80167d60 += (s8)ovl30_D_80167d62;
    ovl30_D_80167d61 += (s8)ovl30_D_80167d64;
    if (ovl30_D_80167d60 >= 9) {
        ovl30_D_80167d60 = 8;
    }
    if (ovl30_D_80167d60 < -8) {
        ovl30_D_80167d60 = -8;
    }
    if (ovl30_D_80167d61 >= 9) {
        ovl30_D_80167d61 = 8;
    }
    if (ovl30_D_80167d61 < -8) {
        ovl30_D_80167d61 = -8;
    }
    {
        s16 dx = ovl30_D_80167d60 - tmp1;
        s16 dy = ovl30_D_80167d61 - tmp2;
        func_800341f4(arg1, dy, dx, D_800eb290);
    }
}

s32 ovl30_80167bd8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178);
    (*(s16 *)((s8 *)(((arg2 * 4) + (*(s32 *)((s8 *)(temp_a1) + (0x120))))) + (0xC))) = (s16) arg3;
    return func_80066288(arg0, (s32) temp_a1);
}

void ovl30_80167c1c(s32 arg0) {
    u8 temp_v0;
    void *temp_a1;

    temp_a1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a1) + (0x1A))) != 0) {
        D_800c76b0.f19A5C |= (0x80000000U >> (*(u8 *)((s8 *)(temp_a1) + (0x1B))));
        temp_v0 = (*(u8 *)((s8 *)(temp_a1) + (0x1A))) - 1;
        (*(u8 *)((s8 *)(temp_a1) + (0x1A))) = temp_v0;
        if (!temp_v0) {
            D_800c76b0.f19A5C &= ~8;
            D_800c76b0.f19A5C &= ~4;
        }
    }
}
