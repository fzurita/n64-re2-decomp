#include "common.h"

typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0xC8];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[3];
    s8 f2B9;
    u8 pad2BA[0xC];
    u16 f2C6;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState;

extern void func_80032bd8(Work *, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern void ovl13_801661d8(Work *, s32);
extern GState D_800c76b0;

void ovl13_801627bc(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 r;

    switch (arg0->f06) {
    case 0:
        r = func_80033604() & 7;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        if (!(func_80033604() & 7)) {
            ovl13_801661d8(arg0, 1);
        }
        arg0->f1E8 = (r << 16) + 0x07000700;
        arg0->f2B9 = 0;
        arg0->f1E0 = (func_80033604() & 0x1F) + 0x64;
        arg0->f1E2 = -10;
        arg0->f2B5 = 9 - r;
        arg0->f2B4 = 1;
        arg0->f06 = 5;
        arg0->f2C6 |= 1;
        goto case_5;
    case 1:
        arg0->f1E2 = -0x50;
        arg0->f2B5 = 6;
        arg0->f2B4 = 2;
        arg0->f06 = 5;
        goto case_5;
    case 2:
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f1E2 = -0x3C;
        arg0->f2B5 = 4;
        arg0->f2B4 = 3;
        arg0->f06 = 5;
        goto case_5;
    case 3:
        arg0->f1E2 = -0x64;
        arg0->f2B5 = 9;
        arg0->f2B4 = 4;
        arg0->f06 = 5;
        goto case_5;
    case 4:
        if (!(func_80033604() & 7)) {
            ovl13_801661d8(arg0, 1);
        }
        arg0->f1E2 = -0x50;
        arg0->f2B5 = 0xFF;
        arg0->f06 = 5;
    case 5:
    case_5:
        if (--arg0->f2B5 == 0) {
            arg0->f06 = arg0->f2B4;
        }
        if (func_80033604() & 1) {
            s32 ax = arg0->f28;
            s32 x = D_800c76b0.f19AA8 - ax;
            s32 az = arg0->f30;
            func_80032dbc(arg0, x, D_800c76b0.f19AB0 - az, 0x20);
        } else {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        }
        func_80032bd8(arg0, 0, 0);
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0++;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            ovl13_80165c68(arg0, 4);
        }
        break;
    }
}
