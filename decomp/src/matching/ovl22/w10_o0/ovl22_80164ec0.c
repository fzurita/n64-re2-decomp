#include "common.h"

typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
} U32Parts;

typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x5E];
    /* 0x066 */ u16 f66;
    /* 0x068 */ u8 pad68[0x180];
    /* 0x1E8 */ U32Parts f1E8;
    /* 0x1EC */ u8 pad1EC[0x40];
    /* 0x22C */ s32 f22C;
    /* 0x230 */ s32 f230;
    /* 0x234 */ u8 pad234[0x3C];
    /* 0x270 */ s16 f270;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern s32 func_80089d54(Work *, s32, s32, s32);

void ovl22_80164ec0(Work *arg0) {
    switch (arg0->f04.b.f2) {
    case 0:
        arg0->f270 = 0;
        arg0->f00 |= 0xA;
        arg0->f04.b.f2++;
    case 1:
        if (arg0->f270 != 1) {
            break;
        }
        arg0->f04.b.f2++;
    case 2:
        func_80036c68(arg0, 1, 0xF, 0);
        if (arg0->f270 != 2) {
            break;
        }
        arg0->f04.b.f2++;
    case 3:
        arg0->f04.b.f2 += func_80036c68(arg0, 2, 0xF, 0);
        break;
    case 4:
        if (arg0->f270 != 6) {
            break;
        }
        arg0->f04.b.f2++;
    case 5:
        func_80036c68(arg0, 1, 0xF, 0);
        if (arg0->f270 == 3) {
            arg0->f1E8.w = 0x01000700;
            arg0->f04.b.f2++;
        }
        break;
    case 6:
        arg0->f1E8.b.f0 = 1;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f04.b.f2 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        func_80032b5c(arg0, 0);
    case 7:
        if (arg0->f270 == 4) {
            arg0->f1E8.w = 0x01000000;
            arg0->f66 += 0x800;
            arg0->f04.b.f2++;
            func_80089d54(arg0, arg0->f22C, arg0->f230, 0x1000);
        }
        break;
    case 8:
        func_80036c68(arg0, 1, 0xF, 0);
        if (arg0->f270 != 5) {
            break;
        }
        arg0->f1E8.w = 0x04000000;
        arg0->f04.b.f2++;
    case 9:
        arg0->f1E8.b.f0 = 4;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x1000) != 0) {
            arg0->f1E8.w = 0x000A0000;
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            arg0->f04.b.f2++;
        } else {
            func_80032b5c(arg0, 0);
        }
        break;
    case 10:
        arg0->f66 += 0x400;
        arg0->f04.b.f2++;
    case 11:
        arg0->f1E8.b.f0 = 0;
        func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
        arg0->f04.b.f2 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x1000);
        func_80032b5c(arg0, 0);
        break;
    }
}
