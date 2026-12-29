#include "common.h"

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

typedef struct {
    u8 pad0[0x5];
    u8 f05;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0x28];
    s32 *f214;
    u8 pad218[0x44];
    u8 f25C;
    u8 pad25D[0x57];
    s8 f2B4;
    u8 pad2B5[0x1];
    u16 f2B6;
    s8 f2B8;
    u8 pad2B9[0x14];
    s8 f2CD;
} Work;

extern void func_80032b5c(Work *, s32);
extern u16 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80033648(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern s32 ovl30_801677b0(Work *, s32);
extern GState D_800c76b0;

void ovl30_80163894(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f06.b.b1) {
    case 0:
        arg0->f06.b.b1 = 1;
        arg0->f1E8 = 0x09000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f2B6 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        arg0->f2CD = 0;
        arg0->f25C |= 1;
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        arg0->f66 += arg0->f2B6;
        if ((*arg0->f214 & 0x70000) && ovl30_801677b0(arg0, 3) != 0) {
            func_80077d18(0xD, arg0);
            arg0->f06.s = 0x100;
        } else if (*arg0->f214 & 0x80000) {
            arg0->f06.b.b1 = 2;
            arg0->f1E8 = 0x0C000F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f05 = 2;
            arg0->f06.s = 0;
            arg0->f2B4 = 0;
            arg0->f2B8 = 0x1E;
            func_80077d18(0xA, arg0);
        }
        func_80032b5c(arg0, 0);
        break;
    }
    func_80033648(arg0);
}
