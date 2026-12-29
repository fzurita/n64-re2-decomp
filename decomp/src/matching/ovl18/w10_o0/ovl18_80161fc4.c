#include "common.h"

typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
    struct {
        u16 h0;
        u16 h1;
    } h;
} U32Parts;

typedef struct Work {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x20];
    /* 0x028 */ s32 f28;
    /* 0x02C */ s32 f2C;
    /* 0x030 */ s32 f30;
    /* 0x034 */ u8 pad34[0x16E];
    /* 0x1A2 */ u8 f1A2;
    /* 0x1A3 */ u8 pad1A3[0xCC];
    /* 0x26F */ u8 f26F;
    /* 0x270 */ u8 pad270[0x1C];
    /* 0x28C */ s32 f28C;
    /* 0x290 */ s32 f290;
    /* 0x294 */ u8 pad294[0x20];
    /* 0x2B4 */ struct Work *f2B4;
    /* 0x2B8 */ s16 f2B8;
} Work;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x2C0];
    Work *f19D3C;
} GState;

extern GState D_800c76b0;
extern Work D_800e1130;
extern void (*ovl18_D_80162d4c[])(Work *, s32, s32);

extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80089d54(Work *, s32, s32, s32);

void ovl18_80161fc4(Work *arg0, s32 arg1, s32 arg2) {
    Work *target;
    s32 hit;
    s32 near;

    ovl18_D_80162d4c[arg0->f04.b.f2](arg0, arg1, arg2);
    target = arg0->f2B4;
    hit = func_80032e74(arg0, target->f28, target->f30, 0x100);
    if (arg0->f2B8 != 0) {
        arg0->f2B8--;
    }
    if (target == &D_800e1130) {
        near = arg0->f28C < 0x7D0;
    } else {
        near = arg0->f290 < 0x7D0;
    }
    if (near && hit == 0 && arg0->f2B8 == 0 && !(target->f26F & 0x80)) {
        arg0->f04.b.f1 = 3;
        arg0->f04.h.h1 = 0;
    }
    target = &D_800e1130;
    if ((u32)arg0->f28C < 0x1F4U) {
        if ((D_800c76b0.f19A7A & 6) && arg0->f1A2 == target->f1A2) {
            u32 st = target->f04.w & 0xFFFF0000U;
            if (st == 0x01010000U || st == 0x01020000U || st == 0x01030000U || st == 0x01040000U) {
                arg0->f04.w = 0x03000000;
                func_80052bd0(1, 0);
                func_80052c6c(3, 0x50, 0);
            }
        }
    }
    if (D_800c76b0.f19A5C & 0x10000000) {
        target = D_800c76b0.f19D3C;
        if (arg0->f1A2 == target->f1A2 && (u32)(arg0->f290 & 0x3FFFFFFF) < 0x1F4U) {
            u32 st = target->f04.w & 0xFFFF0000U;
            if (st == 0x01010000U || st == 0x01020000U || st == 0x01030000U || st == 0x01040000U) {
                arg0->f04.w = 0x03000000;
            }
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
}
