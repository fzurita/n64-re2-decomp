#include "common.h"

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1C];
    u32 f19A80;
} GState;

typedef struct {
    u8 pad0[0x4];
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
    u8 pad68[0xE4];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x30];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0xE];
    u16 f1AA;
    u8 pad1AC[0x60];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x4A];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xB];
    s8 f2C1;
} Work;

extern void func_80035b84(Work *);
extern u8 func_80036b2c(void *, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern s32 func_800837ac(void *, s32);
extern void func_80083c14(s32);
extern GState D_800c76b0;
extern s32 D_800e8eb8;
extern s32 D_800e90f8;
extern u8 D_800e9183;

void ovl15_801642d4(Work *arg0) {
    switch (arg0->state.b.b2) {
    case 0:
        func_80035b84(arg0);
        D_800e90f8 = 1;
        D_800c76b0.f19A5C |= 0x10;
        D_800c76b0.f19A60 |= 0x01000000;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f20C = -0x2420;
        arg0->f20E = -0x708;
        arg0->f210 = 0x3CA;
        arg0->state.b.b3 = 0;
        arg0->f26F |= 0x80;
        arg0->f2B4 |= 2;
        arg0->f25C |= 4;
        arg0->state.b.b2++;
    case 1:
        if (D_800c76b0.f19A5C & 0x80) {
            return;
        }
        if (arg0->f2C1 != 0) {
            arg0->f28 = -0x4E9D;
            arg0->f30 = -0x388;
            arg0->f66 = 0x1000;
        }
        D_800c76b0.f19A80 |= 0x80400;
        if ((D_800c76b0.f19A5C & 0x40000000) && func_800837ac(&D_800e8eb8, 0x10) != 0) {
            func_80083c14(0xE);
        } else {
            func_80083c14(7);
        }
        D_800e9183 = 1;
        arg0->state.b.b2++;
    case 2:
        if (arg0->state.b.b3 == 0) {
            arg0->state.b.b3 = func_80036b2c(&arg0->f30, 0, 0x14);
        }
        if (func_80036c68(arg0, 8, 0, 0) != 0) {
            arg0->f1AA |= 0x4000;
            func_80083c14(8);
            D_800e9183 = 1;
            D_800e90f8 = 1;
            D_800c76b0.f19A5C &= ~0x100;
            D_800c76b0.f19A5C &= ~0x10;
            D_800c76b0.f19A60 &= ~0x01000000;
            D_800c76b0.f19A80 &= ~0x80400;
            arg0->state.w = 0x01060000;
            arg0->f190 = -0x7D0;
            arg0->f192 = 0x1B58;
            arg0->f18C = 0x1BEE;
            arg0->f196 = 0x1BEE;
            arg0->f18E = 0x1BEE;
            arg0->f198 = 0x1BEE;
            arg0->f194 = 0;
            arg0->f19A = 0x7D0;
            arg0->f150 = -0x96;
            arg0->f152 = 0x12C0;
            arg0->f154 = 0;
            arg0->f14C = 0x157C;
            arg0->f156 = 0x157C;
            arg0->f15A = 0x7D0;
            arg0->f14E = 0x157C;
            arg0->f158 = 0x157C;
        }
        break;
    }
}
