#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz;
} VECTOR;

typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x24];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    s16 f1F6;
} Work;

extern void func_80032dbc(void *, s32, s32, s32);
extern s16 func_80036a30(void *, VECTOR *, s32);
extern void func_80036b84(Work *, s32, s32, s32);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern GState D_800c76b0;
extern Work D_800e1130;
extern SVECTOR ovl23_D_80166014;

void ovl23_80164608(Work *arg0) {
    SVECTOR sv = ovl23_D_80166014;
    VECTOR pos;

    func_800837d0(arg0->f66, &sv, &sv);
    pos.vx = arg0->f28 + sv.vx;
    pos.vz = arg0->f30 + sv.vz;
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f00 |= 0xA;
        D_800c76b0.f19A80 |= 0xA;
        arg0->state.b.b2++;
    case 1:
        if (++arg0->f1F4 == 7) {
            arg0->f1F4 = 0;
            arg0->state.b.b2++;
        }
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = func_80036a30(&D_800e1130.f28, &pos, 0x190);
        }
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100);
        func_80032dbc(&D_800e1130, arg0->f28, arg0->f30, 0x100);
        arg0->f1E9 = 0;
        func_80036b84(arg0, 2, 0xF, 0);
        break;
    case 2:
        if (++arg0->f1F4 == 0xF) {
            arg0->state.w = 0x01020000;
        }
        arg0->f1E9 = 0;
        func_80036b84(arg0, 2, 0xF, 0);
        break;
    }
}
