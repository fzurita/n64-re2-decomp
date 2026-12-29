#include "common.h"

typedef struct {
    u8 pad0[0x2];
    s16 f02;
    u8 pad4[0x2];
    u8 f06;
    u8 pad7[0x8];
    u8 f0F;
} SubWork;

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 pad50[0x128];
} Part;

typedef struct Work {
    u32 f00;
    u8 pad04[0x2];
    s16 f06;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    u8 pad1E2[0x10];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x2FC];
    Work *f19D3C;
} GState;

extern s32 func_80033024(void *, void *, s32);
extern u8 func_80033144(Work *, Work *);
extern s32 func_80059e00(s32, s32);
extern s32 func_80080e00(Work *, s32, s32);
extern void ovl12_80166ac8(s32, s32);
extern void ovl12_80166b1c(s32);
extern GState D_800c76b0;
extern Work D_800e1130;

u8 ovl12_801666f8(Work *arg0, s32 arg1) {
    Part *part;
    SubWork *sub = &arg0->sub;
    Work *target;
    s32 dist;
    s32 res;

    part = arg0->f234;
    part += 4;

    if (arg1 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    dist = 0x2BC;
    if (target->f1F2 >= 0x15) {
        dist = 0x3E8;
    }
    if (sub->f06 == 0) {
        if (!(target->f26F & 0x80) &&
            func_80033024(&target->f28, &part->f4C, dist) != 0 &&
            (arg0->f25E - 0x708) < arg0->f2C &&
            target->f1A2 == arg0->f1A2) {
            sub->f02 = 0;
            if (arg1 == 0) {
                res = func_80059e00(0x14, 0);
            } else {
                res = func_80080e00(arg0, 0x14, 0);
            }
            if (res == 2 && !func_80033144(arg0, target) && sub->f0F == 0 && target->f08 != 0xF) {
                sub->f06 = res;
                arg0->f1E0 = 0;
                target->f26F = 0xFF;
                target->f00 |= 0xA;
                target->f66 = arg0->f66 + 0x800;
                D_800c76b0.f19A3C &= ~0x04000000;
                arg0->f26F |= 0x80;
            } else {
                arg0->f06 = 0x300;
                sub->f06 = 1;
                if (target->f1F2 >= 0) {
                    ovl12_80166ac8(arg1, func_80033144(arg0, target));
                } else {
                    ovl12_80166b1c(arg1);
                    arg0->f00 |= 2;
                }
            }
        }
    }
    return sub->f06;
}
