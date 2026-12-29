#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 raw[8];
} Entry8;

typedef struct Target {
    u8 pad0[0x66];
    s16 f66;
} Target;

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
    u8 pad34[0x1AC];
    SVECTOR f1E0;
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Target *f2C4;
    u16 f2C8;
    u8 pad2CA[0x1];
    u8 f2CB;
} Work;

extern void func_80032ef4(Work *, s16, s32);
extern void func_80077d18(s32, Work *);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl16_80162ba4(Work *, Entry8 *, s32);
extern void ovl16_80165a84(Work *);
extern Entry8 ovl16_D_801673e8[];

void ovl16_80165bf0(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;

    if (arg0->f26C & 0x20) {
        switch (arg0->state.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 1);
            arg0->f1E0.vx = 0x64;
            arg0->f1E0.vz = 0;
            arg0->f1E0.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->state.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0.vx > 0) {
                arg0->f1E0.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->state.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                ovl16_80165a84(arg0);
            } else {
                arg0->state.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->state.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
            arg0->f1E0.vx = 0x64;
            arg0->f1E0.vz = 0;
            arg0->f1E0.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66 + 0x800, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->state.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0.vx > 0) {
                arg0->f1E0.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->state.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                ovl16_80165a84(arg0);
            } else {
                arg0->state.w = 0x03000000;
            }
            break;
        }
    }
}
