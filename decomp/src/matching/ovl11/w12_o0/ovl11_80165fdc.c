#include "common.h"

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0xDF];
    u8 f2D5;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl11_80165fdc(Work *arg0, s32 arg1, s32 arg2) {
    switch (*((u8 *)&arg0->f04 + 2)) {
    case 0:
        arg0->f1E8 = 0x19000700;
        *((u8 *)&arg0->f04 + 2) = 1;
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        arg0->f1F4 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0xBE);
        if (arg0->f2D5 == 0) {
            func_80077d18(0xA, arg0);
            arg0->f2D5 = 0x96;
        }
        arg0->f1E0 = 0xB;
    case 1:
        if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x140) == 0) {
            arg0->f1F4 = 0;
            *((u8 *)&arg0->f04 + 2) = 2;
        }
        arg0->f66 += arg0->f1F4;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *((u8 *)&arg0->f04 + 2) = 2;
        }
        break;
    case 2:
        arg0->f1E8 = 0x1B000700;
        *((u8 *)&arg0->f04 + 2) = 3;
    case 3:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04 = 0x01010000;
        }
        func_80032b5c(arg0, 0);
        if (*((u8 *)&arg0->f1E8 + 1) == 0x19) {
            arg0->f04 = 0x01010000;
        }
        break;
    }
}
