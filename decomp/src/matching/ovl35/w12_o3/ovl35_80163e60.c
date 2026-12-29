#include "common.h"

typedef struct Work {
    u8 pad0[0x5];
    s8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    s32 f1AC;
    u8 pad1B0[0x32];
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
    u8 pad2C5[0x1];
    u8 f2C6;
    u8 f2C7;
    u8 pad2C8[0x10];
    s16 f2D8;
} Work;

typedef struct {
    u8 pad0[0x19D3C];
    Work *f19D3C;
} GState;

extern void func_80032bd8(Work *, s32, s32);
extern s16 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 ovl35_80165fb4(Work *, s32, s32, s32);
extern s8 ovl35_80166074(Work *);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl35_80163e60(Work *arg0) {
    Work *target;
    s32 vy;

    if (arg0->f2B4 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    if (arg0->f207 == 0 && arg0->f2C7 != 0) {
        arg0->f66 += func_80032e74(arg0, target->f28, target->f30, 4);
        arg0->f207 = ovl35_80166074(arg0);
        if (arg0->f207 != 0) {
            arg0->f66 += (func_80033604() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->f1E2 += arg0->f1F4;
    func_80032bd8(arg0, 0, 0);
    switch (arg0->f06.b.b1) {
    case 0:
        if (arg0->f1E2 >= 0) {
            arg0->f06.b.b1 = 1;
            arg0->f2D8 = (arg0->f2C - arg0->f25E) >> 1;
        }
        break;
    case 1:
        if (arg0->f2C >= arg0->f2D8) {
            arg0->f06.b.b1 = 2;
            arg0->f1F4 = -arg0->f1F4;
        }
        break;
    case 2:
        if (arg0->f2C + 0xC3 >= arg0->f25E) {
            arg0->f06.s = 0x200;
            return;
        }
        if (arg0->f1E2 <= arg0->f1F4) {
            arg0->f06.b.b1 = 3;
            {
                s32 v = arg0->f1F4;
                if (v < 0) {
                    v = -v;
                }
                arg0->f1E2 = v;
            }
            arg0->f1F4 = 0;
        }
        break;
    case 3:
        if (arg0->f2C + 0xC3 >= arg0->f25E) {
            arg0->f06.s = 0x200;
            return;
        }
        break;
    }
    vy = arg0->f1E2;
    if (vy < 0) {
        vy = -vy;
    }
    if (vy < arg0->f1F4 * 2 && arg0->f06.b.b1 < 2) {
        if (arg0->f2C4 != 0 && (arg0->f1AC & 1)) {
            arg0->f05 = 7;
            arg0->f06.s = 0;
        }
        if (arg0->f2C6 != 0 && ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            target->f26F |= 0x80;
            arg0->f05 = 3;
            arg0->f06.s = 0;
        }
    }
}
