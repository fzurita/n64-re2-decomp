#include "common.h"

typedef struct Work {
    u8 pad0[0x5];
    s8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0x8];
    u8 f2BD;
    u8 pad2BE[0x1];
    s8 f2BF;
    u8 pad2C0[0x8];
    u8 f2C8;
} Work;

typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad19C74[0xC8];
    Work *f19D3C;
} GState;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80033648(Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl35_801623ac(Work *);
extern s32 ovl35_80165fb4(Work *, s32, s32, s32);
extern GState D_800c76b0;
extern Work D_800e1130;
extern u16 ovl35_D_801666e4[];

void ovl35_80162de0(Work *arg0, s32 arg1, s32 arg2) {
    Work *target;
    s16 turn;

    if (arg0->f2B4 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    turn = func_80032e74(arg0, target->f28, target->f30, 0x30);
    if (target->f1F2 < 0) {
        turn = -turn;
    }
    switch (arg0->f06.b.b0) {
    case 0:
        arg0->f06.b.b0 = 1;
        arg0->f2BF = turn;
        arg0->f1F6 = 0x3C;
        arg0->f64 = 0;
    case 1:
        arg0->f06.b.b0 = 2;
        arg0->f1F4 = (func_80033604() & 0xF) + 0xF;
        arg0->f1E8 = 0x03000F00;
    case 2:
        arg0->f66 += arg0->f2BF;
        arg0->f64 = ovl35_D_801666e4[arg0->f1F4 & 7];
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b0 = 3;
        }
        break;
    case 3:
        arg0->f06.b.b0 = 4;
        arg0->f1E8 = 0xF00;
        arg0->f1F4 = (func_80033604() & 0xF) + 0xF;
        arg0->f64 = 0;
    case 4:
        if (--arg0->f1F4 == 0) {
            arg0->f06.b.b0 = 1;
        }
        break;
    }
    if (--arg0->f1F6 == 0 || turn == 0) {
        if ((arg0->f2BD & 1) && D_800c76b0.f19C72 >= 0) {
            arg0->f05 = 0xB;
        } else {
            arg0->f05 = 9;
        }
        arg0->f06.s = 0;
    }
    if (!(arg0->f2BD & 1) && arg0->f2C8 == 0 && ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
        arg0->f26F |= 0x80;
        target->f26F |= 0x80;
        arg0->f05 = 3;
        arg0->f06.s = 0;
    }
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}
